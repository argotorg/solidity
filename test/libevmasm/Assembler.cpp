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
 * @author Alex Beregszaszi
 * @date 2018
 * Tests for the assembler.
 */
#include <test/Common.h>

#include <libevmasm/Assembly.h>
#include <libsolutil/JSON.h>
#include <libevmasm/Disassemble.h>
#include <libevmasm/Ethdebug.h>
#include <libyul/Exceptions.h>

#include <test/Common.h>
#include <test/libsolidity/util/Common.h>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>

using namespace solidity::langutil;
using namespace solidity::evmasm;
using namespace solidity::test;
using namespace std::string_literals;

namespace solidity::frontend::test
{

namespace
{
	void checkCompilation(evmasm::Assembly const& _assembly)
	{
		LinkerObject output = _assembly.assemble();
		BOOST_CHECK(output.bytecode.size() > 0);
		BOOST_CHECK(output.toHex().length() > 0);
	}
}

BOOST_AUTO_TEST_SUITE(Assembler)

BOOST_AUTO_TEST_CASE(disassembly_opcodes_unavailable_in_evm_version)
{
	// Opcodes which are not available in the selected EVM version are printed as raw bytes.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("5f"), EVMVersion::paris()), "0x5F ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("5f"), EVMVersion::shanghai()), "PUSH0 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("5e"), EVMVersion::shanghai()), "0x5E ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("5e"), EVMVersion::cancun()), "MCOPY ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("1e"), EVMVersion::prague()), "0x1E ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("1e"), EVMVersion::osaka()), "CLZ ");
}

BOOST_AUTO_TEST_CASE(disassembly_difficulty_prevrandao)
{
	// Opcode 0x44 is DIFFICULTY before "paris" and PREVRANDAO starting from "paris".
	for (EVMVersion const evmVersion: EVMVersion::allVersions())
		BOOST_CHECK_EQUAL(
			disassemble(util::fromHex("44"), evmVersion),
			evmVersion.hasPrevRandao() ? "PREVRANDAO " : "DIFFICULTY "
		);
}

BOOST_AUTO_TEST_CASE(disassembly_truncated_push_immediate)
{
	// Missing immediate bytes at the end of the code are read as zeros.
	for (EVMVersion const evmVersion: EVMVersion::allVersions())
	{
		BOOST_CHECK_EQUAL(disassemble(util::fromHex("61ff"), evmVersion), "PUSH2 0xFF00 ");
		BOOST_CHECK_EQUAL(disassemble(util::fromHex("600161ff"), evmVersion), "PUSH1 0x1 PUSH2 0xFF00 ");
	}
}

BOOST_AUTO_TEST_CASE(each_instruction_skips_immediates)
{
	auto instructions = [](std::string const& _hex, EVMVersion _evmVersion) {
		std::vector<Instruction> result;
		eachInstruction(util::fromHex(_hex), _evmVersion, [&](Instruction _instr) { result.push_back(_instr); });
		return result;
	};
	auto const check = [&](std::string const& _hex, std::vector<Instruction> const& _expected) {
		std::vector<Instruction> const obtained = instructions(_hex, EVMVersion{});
		BOOST_CHECK_EQUAL_COLLECTIONS(obtained.begin(), obtained.end(), _expected.begin(), _expected.end());
	};

	check("600101", {Instruction::PUSH1, Instruction::ADD});
	// Unknown bytes are reported as well.
	check("0c01", {Instruction{0x0c}, Instruction::ADD});
	// A truncated immediate at the end of the code is skipped without reading past the end.
	check("61ff", {Instruction::PUSH2});
	check("600161ff", {Instruction::PUSH1, Instruction::PUSH2});
	check("60", {Instruction::PUSH1});
}

BOOST_AUTO_TEST_CASE(dupn_swapn_encoding_boundaries_and_wraparound)
{
	Assembly assembly{EVMVersion::amsterdam(), false, {}};

	assembly.append(AssemblyItem::dup(17));
	assembly.append(AssemblyItem::dup(144));
	assembly.append(AssemblyItem::dup(145));
	assembly.append(AssemblyItem::dup(235));
	assembly.append(AssemblyItem::swap(17));
	assembly.append(AssemblyItem::swap(144));
	assembly.append(AssemblyItem::swap(145));
	assembly.append(AssemblyItem::swap(235));

	BOOST_CHECK_EQUAL(assembly.assemble().toHex(), "e680e6ffe600e65ae780e7ffe700e75a");
}

BOOST_AUTO_TEST_CASE(dup_swap_factories_dispatch_on_depth)
{
	BOOST_CHECK(AssemblyItem::dup(1) == Instruction::DUP1);
	BOOST_CHECK(AssemblyItem::dup(16) == Instruction::DUP16);
	BOOST_CHECK_EQUAL(AssemblyItem::dup(17).type(), DupN);
	BOOST_CHECK_EQUAL(AssemblyItem::dup(17).data(), 17);
	BOOST_CHECK_EQUAL(AssemblyItem::dup(235).type(), DupN);
	BOOST_CHECK_EQUAL(AssemblyItem::dup(235).data(), 235);
	BOOST_CHECK(AssemblyItem::swap(1) == Instruction::SWAP1);
	BOOST_CHECK(AssemblyItem::swap(16) == Instruction::SWAP16);
	BOOST_CHECK_EQUAL(AssemblyItem::swap(17).type(), SwapN);
	BOOST_CHECK_EQUAL(AssemblyItem::swap(17).data(), 17);
	BOOST_CHECK_EQUAL(AssemblyItem::swap(235).type(), SwapN);
	BOOST_CHECK_EQUAL(AssemblyItem::swap(235).data(), 235);

	BOOST_CHECK_THROW(AssemblyItem::dup(0), InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem::dup(236), InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem::dup(256), InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem::swap(0), InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem::swap(236), InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem::swap(256), InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(dupn_swapn_only_via_factories)
{
	// SWAPN and DUPN items can only be created via AssemblyItem::swap() and AssemblyItem::dup().
	BOOST_CHECK_THROW(AssemblyItem{Instruction::SWAPN}, InternalCompilerError);
	BOOST_CHECK_THROW(AssemblyItem{Instruction::DUPN}, InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{Operation, static_cast<uint8_t>(Instruction::SWAPN)}), InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{Operation, static_cast<uint8_t>(Instruction::DUPN)}), InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{SwapN, 17}), InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{DupN, 17}), InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(dup_swap_arguments_and_return_values)
{
	// DUPN/SWAPN report their stack access like DUP1-16/SWAP1-16: DUP<n> n -> n+1, SWAP<n> n+1 -> n+1.
	for (unsigned depth: {1u, 16u, 17u, 100u, 235u})
	{
		AssemblyItem const dup = AssemblyItem::dup(depth);
		BOOST_CHECK_EQUAL(dup.arguments(), depth);
		BOOST_CHECK_EQUAL(dup.returnValues(), depth + 1);
		BOOST_CHECK_EQUAL(dup.deposit(), 1);

		AssemblyItem const swap = AssemblyItem::swap(depth);
		BOOST_CHECK_EQUAL(swap.arguments(), depth + 1);
		BOOST_CHECK_EQUAL(swap.returnValues(), depth + 1);
		BOOST_CHECK_EQUAL(swap.deposit(), 0);
	}
}

BOOST_AUTO_TEST_CASE(dupn_swapn_rejected_before_amsterdam)
{
	auto assembleSingleItem = [](AssemblyItem const& _item)
	{
		Assembly assembly{EVMVersion::prague(), false, {}};
		assembly.append(_item);
		assembly.assemble();
	};

	BOOST_CHECK_THROW(assembleSingleItem(AssemblyItem::dup(20)), InternalCompilerError);
	BOOST_CHECK_THROW(assembleSingleItem(AssemblyItem::swap(20)), InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(dupn_swapn_disassembly_spec_vectors)
{
	// Test vectors from EIP-8024.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e680"), EVMVersion::amsterdam()), "DUPN 17 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e7db"), EVMVersion::amsterdam()), "SWAPN 108 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e6805b"), EVMVersion::amsterdam()), "DUPN 17 JUMPDEST ");
	// Invalid immediates are not consumed and are decoded as the following instructions.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e75b"), EVMVersion::amsterdam()), "INVALID_SWAPN JUMPDEST ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e6605b"), EVMVersion::amsterdam()), "INVALID_DUPN PUSH1 0x5B ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e7610000"), EVMVersion::amsterdam()), "INVALID_SWAPN PUSH2 0x0 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e65f"), EVMVersion::amsterdam()), "INVALID_DUPN PUSH0 ");
}

BOOST_AUTO_TEST_CASE(dupn_swapn_disassembly_implicit_zero_immediate)
{
	// The EVM reads code beyond its end as zeros, and zero is a valid immediate (depth 145).
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e6"), EVMVersion::amsterdam()), "DUPN 145 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e7"), EVMVersion::amsterdam()), "SWAPN 145 ");
}

BOOST_AUTO_TEST_CASE(exchange_immediate_round_trip)
{
	size_t numValidImmediates = 0;
	for (unsigned immediate = 0; immediate < 256; ++immediate)
	{
		uint8_t const encoded = static_cast<uint8_t>(immediate);
		// The range that is not allowed includes JUMPDEST and PUSH1-32.
		BOOST_CHECK_EQUAL(isValidExchangeImmediate(encoded), immediate < 0x52 || immediate > 0x7f);
		if (!isValidExchangeImmediate(encoded))
			continue;
		++numValidImmediates;
		std::pair<size_t, size_t> const depths = decodeExchangeImmediate(encoded);
		BOOST_REQUIRE(isValidExchangeDepths(depths.first, depths.second));
		BOOST_CHECK_EQUAL(encodeExchangeImmediate(depths.first, depths.second), encoded);
	}

	size_t numValidDepths = 0;
	for (size_t n = 0; n <= 32; ++n)
		for (size_t m = 0; m <= 32; ++m)
			if (isValidExchangeDepths(n, m))
				++numValidDepths;
	BOOST_CHECK_EQUAL(numValidImmediates, 210);
	BOOST_CHECK_EQUAL(numValidDepths, 210);
}

BOOST_AUTO_TEST_CASE(exchange_encoding_spec_vectors)
{
	// Test vectors from EIP-8024.
	Assembly assembly{EVMVersion::amsterdam(), false, {}};
	assembly.append(AssemblyItem::exchange(2, 3));
	assembly.append(AssemblyItem::exchange(1, 19));
	assembly.append(AssemblyItem::exchange(14, 16));
	assembly.append(AssemblyItem::exchange(14, 15));
	BOOST_CHECK_EQUAL(assembly.assemble().toHex(), "e89de82fe850e851");
}

BOOST_AUTO_TEST_CASE(exchange_disassembly_spec_vectors)
{
	// Test vectors from EIP-8024.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e89d"), EVMVersion::amsterdam()), "EXCHANGE 2 3 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e82f"), EVMVersion::amsterdam()), "EXCHANGE 1 19 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e850"), EVMVersion::amsterdam()), "EXCHANGE 14 16 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e851"), EVMVersion::amsterdam()), "EXCHANGE 14 15 ");
	// Invalid immediates are not consumed and are decoded as the following instructions.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e852"), EVMVersion::amsterdam()), "INVALID_EXCHANGE MSTORE ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e85b"), EVMVersion::amsterdam()), "INVALID_EXCHANGE JUMPDEST ");
	// The EVM reads code beyond its end as zeros.
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e8"), EVMVersion::amsterdam()), "EXCHANGE 9 16 ");
	BOOST_CHECK_EQUAL(disassemble(util::fromHex("e8"), EVMVersion::osaka()), "0xE8 ");
}

BOOST_AUTO_TEST_CASE(exchange_item)
{
	AssemblyItem const item = AssemblyItem::exchange(3, 20);
	BOOST_CHECK_EQUAL(item.type(), Exchange);
	BOOST_CHECK(item == Instruction::EXCHANGE);
	BOOST_CHECK_EQUAL(item.exchangeDepths().first, 3);
	BOOST_CHECK_EQUAL(item.exchangeDepths().second, 20);
	BOOST_CHECK_EQUAL(item.arguments(), 21);
	BOOST_CHECK_EQUAL(item.returnValues(), 21);
	BOOST_CHECK_EQUAL(item.deposit(), 0);
	BOOST_CHECK(item != AssemblyItem::exchange(3, 21));
	BOOST_CHECK(item != AssemblyItem::exchange(4, 20));

	for (auto const& [n, m]: std::vector<std::pair<size_t, size_t>>{{0, 1}, {2, 2}, {3, 2}, {15, 16}, {1, 30}, {14, 17}})
		BOOST_CHECK_THROW(AssemblyItem::exchange(n, m), InternalCompilerError);

	// EXCHANGE items can only be created via AssemblyItem::exchange().
	BOOST_CHECK_THROW(AssemblyItem{Instruction::EXCHANGE}, InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{Operation, static_cast<uint8_t>(Instruction::EXCHANGE)}), InternalCompilerError);
	BOOST_CHECK_THROW((AssemblyItem{Exchange, 0x0102}), InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(exchange_rejected_before_amsterdam)
{
	Assembly assembly{EVMVersion::osaka(), false, {}};
	BOOST_CHECK_THROW(assembly.append(AssemblyItem::exchange(1, 2)), InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(all_assembly_items)
{
	std::map<std::string, unsigned> indices = {
		{ "root.asm", 0 },
		{ "sub.asm", 1 },
		{ "verbatim.asm", 2 }
	};
	EVMVersion evmVersion = solidity::test::CommonOptions::get().evmVersion();
	Assembly _assembly{evmVersion, false, {}};
	auto root_asm = std::make_shared<std::string>("root.asm");
	_assembly.setSourceLocation({1, 3, root_asm});

	Assembly _subAsm{evmVersion, false, {}};
	auto sub_asm = std::make_shared<std::string>("sub.asm");
	_subAsm.setSourceLocation({6, 8, sub_asm});

	Assembly _verbatimAsm(evmVersion, true, "");
	auto verbatim_asm = std::make_shared<std::string>("verbatim.asm");
	_verbatimAsm.setSourceLocation({8, 18, verbatim_asm});

	// PushImmutable
	_subAsm.appendImmutable("someImmutable");
	_subAsm.append(AssemblyItem(PushTag, 0));
	_subAsm.append(Instruction::INVALID);
	std::shared_ptr<Assembly> _subAsmPtr = std::make_shared<Assembly>(_subAsm);

	_verbatimAsm.appendVerbatim({0xff,0xff}, 0, 0);
	_verbatimAsm.appendVerbatim({0x74, 0x65, 0x73, 0x74}, 0, 1);
	_verbatimAsm.append(Instruction::MSTORE);
	std::shared_ptr<Assembly> _verbatimAsmPtr = std::make_shared<Assembly>(_verbatimAsm);

	// Tag
	auto tag = _assembly.newTag();
	_assembly.append(tag);
	// Operation
	_assembly.append(u256(1));
	_assembly.append(u256(2));
	// Push
	auto keccak256 = AssemblyItem(Instruction::KECCAK256);
	_assembly.m_currentModifierDepth = 1;
	_assembly.append(keccak256);
	_assembly.m_currentModifierDepth = 0;
	// PushProgramSize
	_assembly.appendProgramSize();
	// PushLibraryAddress
	_assembly.appendLibraryAddress("someLibrary");
	// PushTag + Operation
	_assembly.appendJump(tag);
	// PushData
	_assembly.append(bytes{0x1, 0x2, 0x3, 0x4});
	// PushSubSize
	auto sub = _assembly.appendSubroutine(_subAsmPtr);
	// PushSub
	_assembly.pushSubroutineOffset(SubAssemblyID(sub.data()));
	// PushSubSize
	auto verbatim_sub = _assembly.appendSubroutine(_verbatimAsmPtr);
	// PushSub
	_assembly.pushSubroutineOffset(SubAssemblyID(verbatim_sub.data()));
	// PushDeployTimeAddress
	_assembly.append(PushDeployTimeAddress);
	// AssignImmutable.
	// Note that since there is no reference to "someOtherImmutable", this will just compile to two POPs in the hex output.
	_assembly.appendImmutableAssignment("someOtherImmutable");
	_assembly.append(u256(2));
	_assembly.appendImmutableAssignment("someImmutable");
	// Operation
	_assembly.append(Instruction::STOP);
	_assembly.appendToAuxiliaryData(bytes{0x42, 0x66});
	_assembly.appendToAuxiliaryData(bytes{0xee, 0xaa});

	_assembly.m_currentModifierDepth = 2;
	_assembly.appendJump(tag);
	_assembly.m_currentModifierDepth = 0;

	checkCompilation(_assembly);

	BOOST_CHECK_EQUAL(
		_assembly.assemble().toHex(),
		"5b6001600220607f73__$bf005014d9d0f534b8fcb268bd84c491a2$__"
		"60005660776024604c600760707300000000000000000000000000000000000000005050"
		"600260010152"
		"006000"
		"56fe"
		"7f0000000000000000000000000000000000000000000000000000000000000000"
		"6000feffff7465737452010203044266eeaa"
	);
	BOOST_CHECK_EQUAL(
		_assembly.assemblyString(),
		"    /* \"root.asm\":1:3   */\n"
		"tag_1:\n"
		"  keccak256(0x02, 0x01)\n"
		"  bytecodeSize\n"
		"  linkerSymbol(\"bf005014d9d0f534b8fcb268bd84c491a2380f4acd260d1ccfe9cd8201f7e994\")\n"
		"  jump(tag_1)\n"
		"  data_a6885b3731702da62e8e4a8f584ac46a7f6822f4e2ba50fba902f67b1588d23b\n"
		"  dataSize(sub_0)\n"
		"  dataOffset(sub_0)\n"
		"  dataSize(sub_1)\n"
		"  dataOffset(sub_1)\n"
		"  deployTimeAddress()\n"
		"  assignImmutable(\"0xc3978657661c4d8e32e3d5f42597c009f0d3859e9f9d0d94325268f9799e2bfb\")\n"
		"  0x02\n"
		"  assignImmutable(\"0x26f2c0195e9d408feff3abd77d83f2971f3c9a18d1e8a9437c7835ae4211fc9f\")\n"
		"  stop\n"
		"  jump(tag_1)\n"
		"stop\n"
		"data_a6885b3731702da62e8e4a8f584ac46a7f6822f4e2ba50fba902f67b1588d23b 01020304\n"
		"\n"
		"sub_0: assembly {\n"
		"        /* \"sub.asm\":6:8   */\n"
		"      immutable(\"0x26f2c0195e9d408feff3abd77d83f2971f3c9a18d1e8a9437c7835ae4211fc9f\")\n"
		"      tag_0\n"
		"      invalid\n"
		"}\n"
		"\n"
		"sub_1: assembly {\n"
		"        /* \"verbatim.asm\":8:18   */\n"
		"      verbatimbytecode_ffff\n"
		"      verbatimbytecode_74657374\n"
		"      mstore\n"
		"}\n"
		"\n"
		"auxdata: 0x4266eeaa\n"
	);
	std::string json{
		"{\".auxdata\":\"4266eeaa\",\".code\":["
		"{\"begin\":1,\"end\":3,\"name\":\"tag\",\"source\":0,\"value\":\"1\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"JUMPDEST\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"1\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"2\"},"
		"{\"begin\":1,\"end\":3,\"modifierDepth\":1,\"name\":\"KECCAK256\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSHSIZE\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSHLIB\",\"source\":0,\"value\":\"someLibrary\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH [tag]\",\"source\":0,\"value\":\"1\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"JUMP\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH data\",\"source\":0,\"value\":\"A6885B3731702DA62E8E4A8F584AC46A7F6822F4E2BA50FBA902F67B1588D23B\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH #[$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000000\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH [$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000000\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH #[$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000001\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH [$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000001\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSHDEPLOYADDRESS\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"name\":\"ASSIGNIMMUTABLE\",\"source\":0,\"value\":\"someOtherImmutable\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"2\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"ASSIGNIMMUTABLE\",\"source\":0,\"value\":\"someImmutable\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"STOP\",\"source\":0},"
		"{\"begin\":1,\"end\":3,\"modifierDepth\":2,\"name\":\"PUSH [tag]\",\"source\":0,\"value\":\"1\"},{\"begin\":1,\"end\":3,\"modifierDepth\":2,\"name\":\"JUMP\",\"source\":0}"
		"],\".data\":{\"0\":{\".code\":["
		"{\"begin\":6,\"end\":8,\"name\":\"PUSHIMMUTABLE\",\"source\":1,\"value\":\"someImmutable\"},"
		"{\"begin\":6,\"end\":8,\"name\":\"PUSH [ErrorTag]\",\"source\":1},"
		"{\"begin\":6,\"end\":8,\"name\":\"INVALID\",\"source\":1}"
		"]},"
		"\"1\":{\".code\":["
		"{\"begin\":8,\"end\":18,\"name\":\"VERBATIM\",\"source\":2,\"value\":\"ffff\"},"
		"{\"begin\":8,\"end\":18,\"name\":\"VERBATIM\",\"source\":2,\"value\":\"74657374\"},"
		"{\"begin\":8,\"end\":18,\"name\":\"MSTORE\",\"source\":2}"
		"]},\"A6885B3731702DA62E8E4A8F584AC46A7F6822F4E2BA50FBA902F67B1588D23B\":\"01020304\"},\"sourceList\":[\"root.asm\",\"sub.asm\",\"verbatim.asm\"]}"
	};
	Json jsonValue;
	BOOST_CHECK(util::jsonParseStrict(json, jsonValue));
	BOOST_CHECK_EQUAL(util::jsonCompactPrint(_assembly.assemblyJSON(indices)), util::jsonCompactPrint(jsonValue));
}

BOOST_AUTO_TEST_CASE(immutables_and_its_source_maps)
{
	EVMVersion evmVersion = solidity::test::CommonOptions::get().evmVersion();
	// Tests for 1, 2, 3 number of immutables.
	for (int numImmutables = 1; numImmutables <= 3; ++numImmutables)
	{
		BOOST_TEST_MESSAGE("NumImmutables: "s + std::to_string(numImmutables));
		// Tests for the cases 1, 2, 3 occurrences of an immutable reference.
		for (int numActualRefs = 1; numActualRefs <= 3; ++numActualRefs)
		{
			BOOST_TEST_MESSAGE("NumActualRefs: "s + std::to_string(numActualRefs));
			auto const NumExpectedMappings =
				(
					2 +                        // PUSH <a> PUSH <b>
					(numActualRefs - 1) * 5 +  // DUP DUP PUSH <n> ADD MSTORE
					3                          // PUSH <n> ADD MSTORE
				) * numImmutables;

			auto constexpr NumSubs = 1;
			auto constexpr NumOpcodesWithoutMappings =
				NumSubs +                  // PUSH <addr> for every sub assembly
				1;                         // INVALID

			auto assemblyName = std::make_shared<std::string>("root.asm");
			auto subName = std::make_shared<std::string>("sub.asm");

			std::map<std::string, unsigned> indices = {
				{ *assemblyName, 0 },
				{ *subName, 1 }
			};

			auto subAsm = std::make_shared<Assembly>(evmVersion, false, std::string{});
			for (char i = 0; i < numImmutables; ++i)
			{
				for (int r = 0; r < numActualRefs; ++r)
				{
					subAsm->setSourceLocation(SourceLocation{10*i, 10*i + 6 + r, subName});
					subAsm->appendImmutable(std::string(1, char('a' + i))); // "a", "b", ...
				}
			}

			Assembly assembly{evmVersion, true, {}};
			for (char i = 1; i <= numImmutables; ++i)
			{
				assembly.setSourceLocation({10*i, 10*i + 3+i, assemblyName});
				assembly.append(u256(0x71));              // immutble value
				assembly.append(u256(0));                 // target... modules?
				assembly.appendImmutableAssignment(std::string(1, char('a' + i - 1)));
			}

			assembly.appendSubroutine(subAsm);

			checkCompilation(assembly);

			std::string const sourceMappings = AssemblyItem::computeSourceMapping(assembly.items(), indices);
			auto const numberOfMappings = std::count(sourceMappings.begin(), sourceMappings.end(), ';');

			LinkerObject const& obj = assembly.assemble();
			std::string const disassembly = disassemble(obj.bytecode, evmVersion, "\n");
			auto const numberOfOpcodes = std::count(disassembly.begin(), disassembly.end(), '\n');

			#if 0 // {{{ debug prints
			{
				LinkerObject const& subObj = assembly.sub(0).assemble();
				std::string const subDisassembly = disassemble(subObj.bytecode, "\n");
				std::cout << '\n';
				std::cout << "### immutables: " << numImmutables << ", refs: " << numActualRefs << '\n';
				std::cout << " - srcmap: \"" << sourceMappings << "\"\n";
				std::cout << " - src mappings: " << numberOfMappings << '\n';
				std::cout << " - opcodes: " << numberOfOpcodes << '\n';
				std::cout << " - subs: " << assembly.numSubs() << '\n';
				std::cout << " - sub opcodes " << std::count(subDisassembly.begin(), subDisassembly.end(), '\n') << '\n';
				std::cout << " - sub srcmaps " << AssemblyItem::computeSourceMapping(subAsm->items(), indices) << '\n';
				std::cout << " - main bytecode:\n\t" << disassemble(obj.bytecode, "\n\t");
				std::cout << "\r - sub bytecode:\n\t" << disassemble(subObj.bytecode, "\n\t");
			}
			#endif // }}}

			BOOST_REQUIRE_EQUAL(NumExpectedMappings, numberOfMappings);
			BOOST_REQUIRE_EQUAL(NumExpectedMappings, numberOfOpcodes - NumOpcodesWithoutMappings);
		}
	}
}

BOOST_AUTO_TEST_CASE(immutable)
{
	std::map<std::string, unsigned> indices = {
		{ "root.asm", 0 },
		{ "sub.asm", 1 }
	};
	EVMVersion evmVersion = solidity::test::CommonOptions::get().evmVersion();
	Assembly _assembly{evmVersion, true, {}};
	auto root_asm = std::make_shared<std::string>("root.asm");
	_assembly.setSourceLocation({1, 3, root_asm});

	Assembly _subAsm{evmVersion, false, {}};
	auto sub_asm = std::make_shared<std::string>("sub.asm");
	_subAsm.setSourceLocation({6, 8, sub_asm});
	_subAsm.appendImmutable("someImmutable");
	_subAsm.appendImmutable("someOtherImmutable");
	_subAsm.appendImmutable("someImmutable");
	std::shared_ptr<Assembly> _subAsmPtr = std::make_shared<Assembly>(_subAsm);

	_assembly.append(u256(42));
	_assembly.append(u256(0));
	_assembly.appendImmutableAssignment("someImmutable");
	_assembly.append(u256(23));
	_assembly.append(u256(0));
	_assembly.appendImmutableAssignment("someOtherImmutable");

	auto sub = _assembly.appendSubroutine(_subAsmPtr);
	_assembly.pushSubroutineOffset(SubAssemblyID(sub.data()));

	checkCompilation(_assembly);

	std::string genericPush0 = evmVersion.hasPush0() ? "5f" : "6000";
	// PUSH1 0x1b v/s PUSH1 0x19
	std::string dataOffset = evmVersion.hasPush0() ? "6019" : "601b" ;

	BOOST_CHECK_EQUAL(
		_assembly.assemble().toHex(),
		// root.asm
		// assign "someImmutable"
		"602a" + // PUSH1 42 - value for someImmutable
		genericPush0 + // PUSH1 0 - offset of code into which to insert the immutable
		"8181" // DUP2 DUP2
		"6001" // PUSH1 1 - offset of first someImmutable in sub_0
		"01" // ADD - add offset of immutable to offset of code
		"52" // MSTORE
		"6043" // PUSH1 67 - offset of second someImmutable in sub_0
		"01" // ADD - add offset of immutable to offset of code
		"52" // MSTORE
		// assign "someOtherImmutable"
		"6017" + // PUSH1 23 - value for someOtherImmutable
		genericPush0 + // PUSH1 0 - offset of code into which to insert the immutable
		"6022" // PUSH1 34 - offset of someOtherImmutable in sub_0
		"01" // ADD - add offset of immutable to offset of code
		"52" // MSTORE
		"6063" + // PUSH1 0x63 - dataSize(sub_0)
		dataOffset +  // PUSH1 0x23 - dataOffset(sub_0)
		"fe" // INVALID
		// end of root.asm
		// sub.asm
		"7f0000000000000000000000000000000000000000000000000000000000000000" // PUSHIMMUTABLE someImmutable - data at offset 1
		"7f0000000000000000000000000000000000000000000000000000000000000000" // PUSHIMMUTABLE someOtherImmutable - data at offset 34
		"7f0000000000000000000000000000000000000000000000000000000000000000" // PUSHIMMUTABLE someImmutable - data at offset 67
	);
	BOOST_CHECK_EQUAL(
		_assembly.assemblyString(),
		"    /* \"root.asm\":1:3   */\n"
		"  0x2a\n"
		"  0x00\n"
		"  assignImmutable(\"0x26f2c0195e9d408feff3abd77d83f2971f3c9a18d1e8a9437c7835ae4211fc9f\")\n"
		"  0x17\n"
		"  0x00\n"
		"  assignImmutable(\"0xc3978657661c4d8e32e3d5f42597c009f0d3859e9f9d0d94325268f9799e2bfb\")\n"
		"  dataSize(sub_0)\n"
		"  dataOffset(sub_0)\n"
		"stop\n"
		"\n"
		"sub_0: assembly {\n"
		"        /* \"sub.asm\":6:8   */\n"
		"      immutable(\"0x26f2c0195e9d408feff3abd77d83f2971f3c9a18d1e8a9437c7835ae4211fc9f\")\n"
		"      immutable(\"0xc3978657661c4d8e32e3d5f42597c009f0d3859e9f9d0d94325268f9799e2bfb\")\n"
		"      immutable(\"0x26f2c0195e9d408feff3abd77d83f2971f3c9a18d1e8a9437c7835ae4211fc9f\")\n"
		"}\n"
	);
	BOOST_CHECK_EQUAL(
		util::jsonCompactPrint(_assembly.assemblyJSON(indices)),
		"{\".code\":["
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"2A\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"0\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"ASSIGNIMMUTABLE\",\"source\":0,\"value\":\"someImmutable\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"17\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH\",\"source\":0,\"value\":\"0\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"ASSIGNIMMUTABLE\",\"source\":0,\"value\":\"someOtherImmutable\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH #[$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000000\"},"
		"{\"begin\":1,\"end\":3,\"name\":\"PUSH [$]\",\"source\":0,\"value\":\"0000000000000000000000000000000000000000000000000000000000000000\"}"
		"],\".data\":{\"0\":{\".code\":["
		"{\"begin\":6,\"end\":8,\"name\":\"PUSHIMMUTABLE\",\"source\":1,\"value\":\"someImmutable\"},"
		"{\"begin\":6,\"end\":8,\"name\":\"PUSHIMMUTABLE\",\"source\":1,\"value\":\"someOtherImmutable\"},"
		"{\"begin\":6,\"end\":8,\"name\":\"PUSHIMMUTABLE\",\"source\":1,\"value\":\"someImmutable\"}"
		"]}},\"sourceList\":[\"root.asm\",\"sub.asm\"]}"
	);
}

BOOST_AUTO_TEST_CASE(subobject_encode_decode)
{
	EVMVersion evmVersion = solidity::test::CommonOptions::get().evmVersion();
	Assembly assembly{evmVersion, true, {}};

	std::shared_ptr<Assembly> subAsmPtr = std::make_shared<Assembly>(evmVersion, false, std::string{});
	std::shared_ptr<Assembly> subSubAsmPtr = std::make_shared<Assembly>(evmVersion, false, std::string{});

	assembly.appendSubroutine(subAsmPtr);
	subAsmPtr->appendSubroutine(subSubAsmPtr);

	BOOST_CHECK(assembly.encodeSubPath({SubAssemblyID{0}}).value == 0);
	BOOST_REQUIRE_THROW(assembly.encodeSubPath({SubAssemblyID{1}}), solidity::langutil::InternalCompilerError);
	BOOST_REQUIRE_THROW(assembly.decodeSubPath(SubAssemblyID{1}), solidity::evmasm::AssemblyException);

	std::vector<SubAssemblyID> subPath{{0}, {0}};
	BOOST_CHECK(assembly.decodeSubPath(assembly.encodeSubPath(subPath)) == subPath);
}

BOOST_AUTO_TEST_CASE(ethdebug_program_last_instruction_with_immediate_arguments)
{
	EVMVersion evmVersion = solidity::test::CommonOptions::get().evmVersion();
	{
		Assembly assembly{evmVersion, true, {}};
		assembly.append(AssemblyItem{0x11223344});
		LinkerObject output = assembly.assemble();

		Json const program = evmasm::ethdebug::program("", 0, assembly, output, {});
		BOOST_REQUIRE(program["instructions"].size() == 1);
		BOOST_REQUIRE(program["instructions"][0]["operation"]["mnemonic"] == "PUSH4");
		BOOST_REQUIRE(program["instructions"][0]["operation"]["arguments"][0] == "0x11223344");
	}
	{
		Assembly assembly{evmVersion, true, {}};
		assembly.append(AssemblyItem{Instruction::PUSH0});
		assembly.append(AssemblyItem{0x1122334455});
		LinkerObject output = assembly.assemble();

		Json const program = evmasm::ethdebug::program("", 0, assembly, output, {});
		BOOST_REQUIRE(program["instructions"].size() == 2);
		BOOST_REQUIRE(program["instructions"][0]["operation"]["mnemonic"] == "PUSH0");
		BOOST_REQUIRE(!program["instructions"][0]["operation"].contains("arguments"));
		BOOST_REQUIRE(program["instructions"][1]["operation"]["mnemonic"] == "PUSH5");
		BOOST_REQUIRE(program["instructions"][1]["operation"]["arguments"][0] == "0x1122334455");
	}
}

BOOST_AUTO_TEST_CASE(ethdebug_source_references)
{
	EVMVersion evmVersion = CommonOptions::get().evmVersion();
	Json const contractSourceReference = {{"id", 7}, {"type", "source"}};
	Json const instructionSourceReference = {{"id", 9}, {"type", "source"}};
	std::map<std::string, unsigned> const sourceIndices{
		{"contract.sol", 7},
		{"source.sol", 9},
	};
	for (bool isCreation: {true, false})
	{
		Assembly assembly{evmVersion, isCreation, {}};
		assembly.setSourceLocation({1, 3, std::make_shared<std::string>("source.sol")});
		assembly.append(AssemblyItem{Instruction::STOP});
		LinkerObject const output = assembly.assemble();

		Json const program = evmasm::ethdebug::program("C", 7, assembly, output, sourceIndices);
		BOOST_CHECK(program["contract"]["definition"]["source"] == contractSourceReference);
		BOOST_REQUIRE_EQUAL(program["instructions"].size(), 1);
		BOOST_CHECK(program["instructions"][0]["context"]["code"]["source"] == instructionSourceReference);
	}
}

BOOST_AUTO_TEST_CASE(ethdebug_type_specifier_unique_ownership)
{
	using Type = langutil::ethdebug::schema::Type;
	static_assert(!std::is_copy_constructible_v<Type>);
	static_assert(!std::is_copy_constructible_v<Type::Specifier>);
	static_assert(std::is_move_constructible_v<Type>);
	static_assert(std::is_move_constructible_v<Type::Specifier>);

	auto inlineType = std::make_unique<Type const>(Type{Type::Array{
		.contains = {
			.name = std::nullopt,
			.type = Type::Specifier{std::make_unique<Type const>(Type{Type::UInt{128}})},
		},
		.count = std::nullopt,
	}});
	Type const* inlineTypeAddress = inlineType.get();
	Type::Specifier originalSpecifier{std::move(inlineType)};
	BOOST_CHECK(inlineType == nullptr);
	Type::Specifier const movedSpecifier = std::move(originalSpecifier);
	BOOST_CHECK(std::get<std::unique_ptr<Type const>>(originalSpecifier.value) == nullptr);
	BOOST_CHECK(std::get<std::unique_ptr<Type const>>(movedSpecifier.value).get() == inlineTypeAddress);
	BOOST_CHECK_EQUAL(
		Json(movedSpecifier).dump(),
		R"({"contains":{"type":{"bits":128,"kind":"uint"}},"kind":"array"})"
	);
	Type::Specifier const referenceSpecifier{Type::Reference{langutil::ethdebug::schema::materials::ID{"t_uint128"}}};
	BOOST_CHECK_EQUAL(Json(referenceSpecifier).dump(), R"({"id":"t_uint128"})");
}

BOOST_AUTO_TEST_CASE(ethdebug_pointer_unique_ownership)
{
	using Pointer = langutil::ethdebug::schema::Pointer;
	static_assert(!std::is_copy_constructible_v<Pointer>);
	static_assert(!std::is_copy_constructible_v<Pointer::Expression>);
	static_assert(!std::is_copy_constructible_v<Pointer::Template>);
	static_assert(std::is_move_constructible_v<Pointer>);
	static_assert(std::is_move_constructible_v<Pointer::Expression>);
	static_assert(std::is_move_constructible_v<Pointer::Template>);

	auto child = std::make_unique<Pointer const>(Pointer{Pointer::Region{
		"value",
		Pointer::Location::Storage,
		Pointer::Expression{Pointer::Variable{"slot"}},
	}});
	Pointer const* childAddress = child.get();
	Pointer originalPointer{Pointer::List{
		Pointer::Expression{Pointer::Variable{"count"}},
		"index",
		std::move(child),
	}};
	BOOST_CHECK(!child);
	Json const expected = originalPointer;
	Pointer const movedPointer = std::move(originalPointer);
	BOOST_CHECK(!std::get<Pointer::List>(originalPointer.value).is);
	BOOST_CHECK(std::get<Pointer::List>(movedPointer.value).is.get() == childAddress);
	BOOST_CHECK_EQUAL(Json(movedPointer).dump(), expected.dump());
}

BOOST_AUTO_TEST_CASE(ethdebug_pointer_resize_width)
{
	using Pointer = langutil::ethdebug::schema::Pointer;
	auto const makeOperand = [] {
		return std::make_unique<Pointer::Expression const>(Pointer::Expression{Pointer::Variable{"slot"}});
	};
	BOOST_CHECK_EQUAL(Json(Pointer::Expression{Pointer::Resize{std::nullopt, makeOperand()}}).dump(), R"({"~wordsized":"slot"})");
	BOOST_CHECK_EQUAL(Json(Pointer::Expression{Pointer::Resize{1, makeOperand()}}).dump(), R"({"~sized1":"slot"})");
	std::uint64_t const maximumWidth = std::numeric_limits<std::uint64_t>::max();
	BOOST_CHECK_EQUAL(
		Json(Pointer::Expression{Pointer::Resize{maximumWidth, makeOperand()}}).dump(),
		R"({"~sized18446744073709551615":"slot"})"
	);
}

BOOST_AUTO_TEST_CASE(can_be_functional)
{
	// Non-ordinary jump type → false regardless of item type.
	for (auto jumpType: {AssemblyItem::JumpType::IntoFunction, AssemblyItem::JumpType::OutOfFunction})
	{
		auto item = AssemblyItem(Instruction::JUMP);
		item.setJumpType(jumpType);
		BOOST_CHECK(!item.canBeFunctional());
	}

	// Operation: regular instructions → true.
	BOOST_CHECK(AssemblyItem(Instruction::ADD).canBeFunctional());
	BOOST_CHECK(AssemblyItem(Instruction::MUL).canBeFunctional());
	BOOST_CHECK(AssemblyItem(Instruction::STOP).canBeFunctional());

	// Operation: DUP/SWAP → false.
	for (unsigned n = 1; n <= 16; ++n)
	{
		BOOST_CHECK(!AssemblyItem(dupInstruction(n)).canBeFunctional());
		BOOST_CHECK(!AssemblyItem(swapInstruction(n)).canBeFunctional());
	}

	// Push variants → true.
	BOOST_CHECK(AssemblyItem(Push, 42).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushTag, 0).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushData, 0).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushSub, 0).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushSubSize, 0).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushProgramSize).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushLibraryAddress, 0).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushDeployTimeAddress).canBeFunctional());
	BOOST_CHECK(AssemblyItem(PushImmutable, 0).canBeFunctional());

	// Types that cannot be functional → false.
	BOOST_CHECK(!AssemblyItem(Tag, 0).canBeFunctional());
	BOOST_CHECK(!AssemblyItem(AssignImmutable, 0).canBeFunctional());
	BOOST_CHECK(!AssemblyItem(bytes{0x60, 0x00}, 0, 1).canBeFunctional());  // VerbatimBytecode
	BOOST_CHECK(!AssemblyItem(UndefinedItem).canBeFunctional());
	BOOST_CHECK(!AssemblyItem::swap(17).canBeFunctional());
	BOOST_CHECK(!AssemblyItem::dup(17).canBeFunctional());
	BOOST_CHECK(!AssemblyItem::exchange(1, 2).canBeFunctional());
}

BOOST_AUTO_TEST_SUITE_END()

} // end namespaces
