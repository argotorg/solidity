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

/// Property test: the stores the UnusedStoreEliminator removes are unobservable
///
/// Runs a random step sequence P on a generated program and compares executing the result with executing the
/// result of P followed by the UnusedStoreEliminator.
///
/// Besides how the run ended and the final storage, it compares the values of all mload, sload and keccak256 in
/// the order they run. Only stores are removed, so these values differ only if a load reads where a wrongly
/// removed store would have written.
///
/// Limitations of the check:
///   - Only the paths that execute are checked, and each program runs with four calldata inputs.
///   - A wrongly removed store goes unnoticed if what it wrote is never loaded, left in storage at the end or
///     returned. It also goes unnoticed if it wrote the value that was already there.
///   - Only soundness is checked: a store that could be removed but is kept goes unnoticed.
///   - The eliminator runs only once, as the last step. Bugs that need it to run again, or to feed its output to
///     later steps, are not covered.
///   - Runs that the interpreter cuts short because of its step limit are skipped.

#include <test/fuzztest/libyul/OptimizerStepSequence.h>
#include <test/fuzztest/libyul/YulProgramGenerator.h>

#include <test/tools/yulInterpreter/Interpreter.h>

#include <libyul/AST.h>
#include <libyul/AsmPrinter.h>
#include <libyul/Dialect.h>
#include <libyul/Object.h>
#include <libyul/YulStack.h>

#include <libsolutil/CommonData.h>
#include <libsolutil/Numeric.h>

#include <boost/exception/diagnostic_information.hpp>

#include <fuzztest/fuzztest.h>
#include <gtest/gtest.h>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <cstddef>
#include <cstdio>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace solidity;
using namespace solidity::yul;

namespace solidity::yul::test
{

namespace
{

std::size_t constexpr maxRandomSteps = 8;
std::size_t constexpr runsPerProgram = 4;
std::size_t constexpr maxInterpreterSteps = 2000000;

/// x = ExpressionSplitter, without which few stores have only identifiers and literals as arguments
/// c = CommonSubexpressionEliminator, s = ExpressionSimplifier, L = LoadResolver, r = UnusedAssignEliminator
/// a = SSATransform
std::vector<std::string> const preparationSequences{"", "x", "x", "x", "x", "xc", "xs", "xcs", "xL", "xr", "xa"};

struct Statistics: testing::Environment
{
	std::size_t programs = 0;
	std::size_t programsWithStoresRemoved = 0;
	std::size_t runsCutShort = 0;
	GeneratorStatistics generator;

	void TearDown() override
	{
		generator.print();
		if (programs == 0)
			return;
		fmt::print(stderr, "\n== UnusedStoreEliminator statistics ==\n");
		fmt::print(
			stderr,
			"programs: {}, with stores removed: {:.1f}%, runs cut short: {}\n",
			programs,
			100.0 * static_cast<double>(programsWithStoresRemoved) / static_cast<double>(programs),
			runsCutShort
		);
	}
};

Statistics& statistics = *static_cast<Statistics*>(testing::AddGlobalTestEnvironment(new Statistics));

struct Outcome
{
	bool reverted = false;
	bytes returndata;
	std::map<util::h256, util::h256> nonZeroStorage;
	std::vector<u256> loadedValues;

	bool operator==(Outcome const&) const = default;
};

std::string format_as(Outcome const& _outcome)
{
	std::string result = fmt::format(
		"{} with data {}\nstorage:\n",
		_outcome.reverted ? "revert" : "return",
		util::toHex(_outcome.returndata)
	);
	for (auto const& [slot, value]: _outcome.nonZeroStorage)
		result += fmt::format("  {}: {}\n", slot.hex(), value.hex());
	result += "loaded values:\n";
	for (u256 const& value: _outcome.loadedValues)
		result += fmt::format("  {}\n", formatNumber(value));
	return result;
}

/// @returns nothing if a limit of the interpreter cut the run short.
std::optional<Outcome> interpret(AST const& _ast, bytes const& _calldata)
{
	InterpreterState state;
	state.calldata = _calldata;
	state.maxSteps = maxInterpreterSteps;
	state.maxTraceSize = maxInterpreterSteps;
	state.loadedValues.emplace();
	Outcome outcome;
	try
	{
		Interpreter::run(state, _ast, /*disableExternalCalls=*/true, /*disableMemoryTracing=*/true);
	}
	catch (ExplicitlyTerminatedWithRevert const&)
	{
		outcome.reverted = true;
	}
	catch (ExplicitlyTerminated const&)
	{
	}
	catch (InterpreterTerminatedGeneric const&)
	{
		return std::nullopt;
	}
	outcome.returndata = state.returndata;
	outcome.loadedValues = std::move(*state.loadedValues);
	for (auto const& [slot, value]: state.storage)
		if (value != util::h256{})
			outcome.nonZeroStorage[slot] = value;
	return outcome;
}

void checkRemovedStoresUnobservable(
	std::string const& _source,
	std::string const& _steps,
	std::vector<CalldataWords> const& _calldataWordsPerRun
)
{
	YulStack stack{langutil::EVMVersion::current(), frontend::OptimiserSettings::none(), langutil::DebugInfoSelection::Default()};
	ASSERT_TRUE(stack.parseAndAnalyze("source", _source)) << _source;
	std::shared_ptr<Object const> const object = stack.parserResult();
	ASSERT_TRUE(object && object->hasCode() && object->analysisInfo) << _source;
	Dialect const& dialect = *object->dialect();

	std::string const referenceSteps = prerequisitesOf(_steps + "S") + _steps;
	AST const reference(dialect, runSteps(*object, referenceSteps));
	AST const eliminated(dialect, runSteps(*object, referenceSteps + "S"));

	std::string const referenceCode = AsmPrinter{dialect}(reference.root());
	std::string const eliminatedCode = AsmPrinter{dialect}(eliminated.root());
	++statistics.programs;
	if (referenceCode == eliminatedCode)
		return;
	++statistics.programsWithStoresRemoved;

	for (CalldataWords const& calldataWords: _calldataWordsPerRun)
	{
		bytes const calldata = toCalldata(calldataWords);
		std::optional<Outcome> const before = interpret(reference, calldata);
		std::optional<Outcome> const after = interpret(eliminated, calldata);
		if (!before || !after)
		{
			++statistics.runsCutShort;
			continue;
		}
		ASSERT_TRUE(*before == *after) << fmt::format(
			"Removing stores changed the outcome.\n"
			"calldata: {}\n"
			"steps: {}\n"
			"before UnusedStoreEliminator: {}\n"
			"after UnusedStoreEliminator: {}\n"
			"code before UnusedStoreEliminator:\n{}\n"
			"code after UnusedStoreEliminator:\n{}\n"
			"source:\n{}",
			util::toHex(calldata),
			referenceSteps,
			format_as(*before),
			format_as(*after),
			referenceCode,
			eliminatedCode,
			_source
		);
	}
}

struct FuzzInput
{
	std::vector<Instruction> instructions;
	std::vector<CalldataWords> calldataWordsPerRun;
	std::string preparationSteps;
	std::string randomSteps;
	bool addressThroughVariables;
};

fuzztest::Domain<std::vector<Instruction>> instructionsDomainWith(std::map<Operation, std::size_t> const& _weights)
{
	std::vector<Operation> operations;
	for (auto const& [operation, weight]: _weights)
		operations.insert(operations.end(), weight, operation);
	return fuzztest::VectorOf(
		fuzztest::StructOf<Instruction>(
			fuzztest::ElementOf(operations),
			fuzztest::Arbitrary<std::array<std::uint8_t, randomBytesPerInstruction>>()
		)
	).WithMinSize(24).WithMaxSize(60);
}

/// Mostly derives locations, reassigns them and accesses storage and memory through them, which is what the
/// eliminator can get wrong. Calls and hashes are left out: they read everything and keep all stores alive.
fuzztest::Domain<std::vector<Instruction>> straightLineInstructionsDomain()
{
	return instructionsDomainWith({
		{Operation::DeclareLocation, 4},
		{Operation::DeclareDerivedLocation, 24},
		{Operation::Reassign, 18},
		{Operation::StorageStore, 24},
		{Operation::MemoryStore, 8},
		{Operation::Load, 18},
		{Operation::OpenIf, 2},
		{Operation::OpenSwitch, 1},
		{Operation::OpenLoop, 1}
	});
}

/// Loops that derive locations from the copy of the loop counter and access storage through them, so that a store
/// in one iteration and an access in the next one are at the same slot.
fuzztest::Domain<std::vector<Instruction>> loopInstructionsDomain()
{
	return instructionsDomainWith({
		{Operation::DeclareLocation, 2},
		{Operation::DeclareDerivedLocation, 30},
		{Operation::Reassign, 4},
		{Operation::StorageStore, 20},
		{Operation::MemoryStore, 4},
		{Operation::Load, 20},
		{Operation::OpenLoop, 20}
	});
}

auto inputDomain()
{
	return fuzztest::StructOf<FuzzInput>(
		fuzztest::OneOf(straightLineInstructionsDomain(), loopInstructionsDomain(), instructionsDomain()),
		fuzztest::VectorOf(calldataWordsDomain()).WithSize(runsPerProgram),
		fuzztest::ElementOf(preparationSequences),
		stepsDomain(maxRandomSteps),
		fuzztest::ElementOf({true, true, true, false})
	);
}

/// Only the code most likely to relate a store wrongly to a later access.
auto storeHeavyInputDomain()
{
	return fuzztest::StructOf<FuzzInput>(
		fuzztest::OneOf(straightLineInstructionsDomain(), loopInstructionsDomain()),
		fuzztest::VectorOf(calldataWordsDomain()).WithSize(runsPerProgram),
		fuzztest::ElementOf<std::string>({"x", "x", "x", "xc"}),
		fuzztest::Just(std::string{}),
		fuzztest::Just(true)
	);
}

}

static void RemovedStoresAreUnobservable(FuzzInput const& _input)
{
	std::string const source = buildProgram(
		_input.instructions,
		&statistics.generator,
		GeneratorOptions{.addressThroughVariables = _input.addressThroughVariables}
	);
	std::string const steps = _input.preparationSteps + _input.randomSteps;
	try
	{
		checkRemovedStoresUnobservable(source, steps, _input.calldataWordsPerRun);
	}
	catch (...)
	{
		FAIL() << fmt::format(
			"Exception: {}\nsteps: {}\ncalldata words: {}\nsource:\n{}",
			boost::current_exception_diagnostic_information(),
			steps,
			_input.calldataWordsPerRun,
			source
		);
	}
}

static void RemovedStoresAreUnobservableInStoreHeavyCode(FuzzInput const& _input)
{
	RemovedStoresAreUnobservable(_input);
}

FUZZ_TEST(UnusedStoreEliminatorProperty, RemovedStoresAreUnobservable)
	.WithDomains(inputDomain());

FUZZ_TEST(UnusedStoreEliminatorProperty, RemovedStoresAreUnobservableInStoreHeavyCode)
	.WithDomains(storeHeavyInputDomain());

}
