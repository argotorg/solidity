/*
	This file is part of solidity.

	solidity is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	solidity is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with solidity.  If not, see <http://www.gnu.org/licenses/>.
*/
// SPDX-License-Identifier: GPL-3.0
/**
 * Checks that every code generation pipeline uses DUPN/SWAPN (EIP-8024) to reach stack slots
 * deeper than 16 when compiling for Amsterdam, and does not use them for older EVM versions.
 */

#include <test/Metadata.h>
#include <test/libsolidity/util/Common.h>

#include <libsolidity/interface/CompilerStack.h>
#include <libsolidity/interface/OptimiserSettings.h>

#include <liblangutil/Exceptions.h>

#include <libyul/Exceptions.h>

#include <libevmasm/AssemblyItem.h>
#include <libevmasm/Instruction.h>

#include <boost/test/unit_test.hpp>

#include <fmt/format.h>

#include <memory>
#include <string>
#include <vector>

using namespace solidity::evmasm;
using namespace solidity::langutil;
using namespace solidity::test;

namespace solidity::frontend::test
{

namespace
{

/// @returns a contract that needs stack slots deeper than 16 (`gasleft()` keeps the optimizer from avoiding it).
/// @a _useMSize makes unoptimized via-IR use EVMCodeTransform.
std::string deepStackSource(bool _useMSize)
{
	size_t constexpr numVariables = 24;
	std::string declarations;
	std::string result;
	for (size_t i = 1; i <= numVariables; ++i)
	{
		declarations += fmt::format("\t\tuint a{} = gasleft();\n", i);
		result += fmt::format("{}a{}", i == 1 ? "" : " ^ ", i);
	}
	return fmt::format(
		"// SPDX-License-Identifier: GPL-3.0\n"
		"pragma solidity >=0.0;\n"
		"contract C {{\n"
		"\tfunction f() public view returns (uint) {{\n"
		"{}"
		"{}"
		"\t\treturn {};\n"
		"\t}}\n"
		"}}\n",
		declarations,
		_useMSize ? "\t\tassembly { pop(msize()) }\n" : "",
		result
	);
}

struct Pipeline
{
	std::string name;
	bool viaIR;
	bool viaSSACFG;
	bool useMSize;
	OptimiserSettings optimiserSettings;
	/// Whether the code compiles before Amsterdam (the other pipelines fail with stack too deep).
	bool compilesPreAmsterdam;
};

std::vector<Pipeline> pipelines()
{
	return {
		{"legacy", false, false, false, OptimiserSettings::minimal(), false},
		{"legacy optimized", false, false, false, OptimiserSettings::standard(), false},
		{"via-IR, EVMCodeTransform", true, false, true, OptimiserSettings::minimal(), false},
		{"via-IR, OptimizedEVMCodeTransform", true, false, false, OptimiserSettings::minimal(), true},
		{"via-IR optimized, OptimizedEVMCodeTransform", true, false, false, OptimiserSettings::standard(), true},
		{"via-IR optimized, SSA-CFG", true, true, false, OptimiserSettings::standard(), true},
	};
}

/// @returns the compiler stack if compilation succeeded, nullptr otherwise.
std::unique_ptr<CompilerStack> compile(Pipeline const& _pipeline, EVMVersion _evmVersion)
{
	auto compiler = std::make_unique<CompilerStack>();
	compiler->setSources({{"", deepStackSource(_pipeline.useMSize)}});
	compiler->setEVMVersion(_evmVersion);
	compiler->setExperimental(true);
	compiler->setViaIR(_pipeline.viaIR);
	compiler->setViaSSACFG(_pipeline.viaSSACFG);
	compiler->setOptimiserSettings(_pipeline.optimiserSettings);
	try
	{
		if (!compiler->compile())
			return nullptr;
	}
	catch (langutil::StackTooDeepError const&)
	{
		// The legacy code generator reports stack too deep by throwing.
		return nullptr;
	}
	catch (yul::StackTooDeepError const&)
	{
		// So does EVMCodeTransform.
		return nullptr;
	}
	return compiler;
}

struct DupSwapCounts
{
	size_t dupN = 0;
	size_t swapN = 0;
};

DupSwapCounts countInItems(AssemblyItems const& _items)
{
	DupSwapCounts counts;
	for (AssemblyItem const& item: _items)
		if (item.type() == DupN || item.type() == SwapN)
		{
			BOOST_CHECK(isValidDupSwapNDepth(static_cast<unsigned>(item.data())));
			(item.type() == DupN ? counts.dupN : counts.swapN)++;
		}
	return counts;
}

DupSwapCounts countInBytecode(bytes const& _bytecode, EVMVersion _evmVersion)
{
	DupSwapCounts counts;
	eachInstruction(_bytecode, _evmVersion, [&](Instruction _instruction) {
		if (_instruction == Instruction::DUPN)
			counts.dupN++;
		else if (_instruction == Instruction::SWAPN)
			counts.swapN++;
	});
	return counts;
}

}

BOOST_AUTO_TEST_SUITE(DupNSwapNCodegen)

BOOST_AUTO_TEST_CASE(deep_stack_access_uses_dupn_swapn_post_amsterdam)
{
	for (Pipeline const& pipeline: pipelines())
		BOOST_TEST_CONTEXT(pipeline.name)
		{
			std::unique_ptr<CompilerStack> compiler = compile(pipeline, EVMVersion::amsterdam());
			BOOST_REQUIRE(compiler);

			AssemblyItems const* items = compiler->runtimeAssemblyItems("C");
			BOOST_REQUIRE(items);
			DupSwapCounts const inItems = countInItems(*items);
			BOOST_CHECK(inItems.dupN + inItems.swapN > 0);

			bytes const code = bytecodeSansMetadata(compiler->runtimeObject("C").bytecode);
			BOOST_REQUIRE(!code.empty());
			DupSwapCounts const inBytecode = countInBytecode(code, EVMVersion::amsterdam());
			BOOST_CHECK_EQUAL(inBytecode.dupN, inItems.dupN);
			BOOST_CHECK_EQUAL(inBytecode.swapN, inItems.swapN);
		}
}

BOOST_AUTO_TEST_CASE(no_dupn_swapn_pre_amsterdam)
{
	// Before Amsterdam the code either fails with stack too deep or works around it
	// by moving variables to memory, but never uses DUPN/SWAPN.
	for (Pipeline const& pipeline: pipelines())
		BOOST_TEST_CONTEXT(pipeline.name)
		{
			std::unique_ptr<CompilerStack> compiler = compile(pipeline, EVMVersion::osaka());
			BOOST_REQUIRE_EQUAL(compiler != nullptr, pipeline.compilesPreAmsterdam);
			if (!compiler)
				continue;

			AssemblyItems const* items = compiler->runtimeAssemblyItems("C");
			BOOST_REQUIRE(items);
			DupSwapCounts const inItems = countInItems(*items);
			BOOST_CHECK_EQUAL(inItems.dupN, 0);
			BOOST_CHECK_EQUAL(inItems.swapN, 0);
		}
}

BOOST_AUTO_TEST_SUITE_END()

}
