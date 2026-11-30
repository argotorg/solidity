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
 * @date 2017
 * Helper class for optimiser settings.
 */

#pragma once

#include <libsolutil/Assertions.h>

#include <string>
#include <string_view>
#include <utility>

namespace solidity::frontend
{

enum class OptimisationPreset
{
	None,
	Minimal,
	Standard,
	Full,
};

struct OptimiserSettings
{
	static char constexpr DefaultYulOptimiserSteps[] =
		"dfDvulfnTUtnIf"               // None of these can make stack problems worse

		"xa[r]EscLM"                   // Turn into SSA and simplify
		"Vcul [j]"                     // Reverse SSA

		// should have good "compilability" property here.

		"Trpeul"                       // Run functional expression inliner
		"xa[r]cL"                      // Turn into SSA again and simplify
		"vifM"                         // Run full inliner
		"CTUca[r]LSsTFOtfDnca[r]Iulc"  // SSA plus simplify

		"scCTUt"
		"vifM"                         // Run full inliner
		"x[scCTUt] TOntnfDIul"         // Perform structural simplification
		"vifM"                         // Run full inliner

		"jmul[jul] VcTOcul jmul";      // Make source short and pretty

	static char constexpr DefaultYulOptimiserCleanupSteps[] = "fDnTOcmuO";

	/// Step sequence of the Yul optimiser.
	class YulOptimiserSequence
	{
	public:
		/// The default sequence.
		YulOptimiserSequence():
			YulOptimiserSequence(DefaultYulOptimiserSteps, DefaultYulOptimiserCleanupSteps)
		{}
		YulOptimiserSequence(std::string _steps, std::string _cleanupSteps):
			m_steps(std::move(_steps)),
			m_cleanupSteps(std::move(_cleanupSteps))
		{}
		/// Parses "<steps>:<cleanup steps>". Without the delimiter the cleanup steps are default.
		static YulOptimiserSequence parse(std::string_view _sequence)
		{
			std::size_t const delimiterPos = _sequence.find(':');
			if (delimiterPos == std::string_view::npos)
				return {std::string(_sequence), DefaultYulOptimiserCleanupSteps};
			return {std::string(_sequence.substr(0, delimiterPos)), std::string(_sequence.substr(delimiterPos + 1))};
		}

		bool isDefault() const { return *this == YulOptimiserSequence{}; }

		/// Sequence of optimization steps to be performed by Yul optimiser.
		/// Note that there are some hard-coded steps in the optimizer that cannot be disabled
		/// by setting this to an empty string. Set @a OptimiserSettings::runYulOptimiser to false if you want
		/// no optimizations.
		std::string_view steps() const { return m_steps; }

		/// Sequence of clean-up optimization steps after @a steps are run. Note that if the string
		/// is left empty, there will still be hard-coded optimization steps that will run regardless.
		/// Set @a OptimiserSettings::runYulOptimiser to false if you want no optimizations.
		std::string_view cleanupSteps() const { return m_cleanupSteps; }

		/// Combined steps "<steps>:<cleanup steps>".
		std::string toString() const { return m_steps + ":" + m_cleanupSteps; }

		bool operator==(YulOptimiserSequence const& _other) const = default;

	private:
		std::string m_steps;
		std::string m_cleanupSteps;
	};

	/// No optimisations at all - not recommended.
	static OptimiserSettings none()
	{
		return {};
	}
	/// Minimal optimisations: Peephole and jumpdest remover
	static OptimiserSettings minimal()
	{
		OptimiserSettings s = none();
		s.runJumpdestRemover = true;
		s.runPeephole = true;
		s.simpleCounterForLoopUncheckedIncrement = true;
		return s;
	}
	/// Standard optimisations.
	static OptimiserSettings standard()
	{
		OptimiserSettings s;
		s.runOrderLiterals = true;
		s.runInliner = true;
		s.runJumpdestRemover = true;
		s.runPeephole = true;
		s.runDeduplicate = true;
		s.runCSE = true;
		s.runConstantOptimiser = true;
		s.simpleCounterForLoopUncheckedIncrement = true;
		s.runYulOptimiser = true;
		s.optimizeStackAllocation = true;
		return s;
	}
	/// Full optimisations. Currently an alias for standard optimisations.
	static OptimiserSettings full()
	{
		return standard();
	}

	static OptimiserSettings preset(OptimisationPreset _preset)
	{
		switch (_preset)
		{
			case OptimisationPreset::None: return none();
			case OptimisationPreset::Minimal: return minimal();
			case OptimisationPreset::Standard: return standard();
			case OptimisationPreset::Full: return full();
		}
		util::unreachable();
	}

	bool operator==(OptimiserSettings const& _other) const = default;
	bool operator!=(OptimiserSettings const& _other) const = default;

	/// Move literals to the right of commutative binary operators during code generation.
	/// This helps exploiting associativity.
	bool runOrderLiterals = false;
	/// Inliner
	bool runInliner = false;
	/// Non-referenced jump destination remover.
	bool runJumpdestRemover = false;
	/// Peephole optimizer
	bool runPeephole = false;
	/// Assembly block deduplicator
	bool runDeduplicate = false;
	/// Common subexpression eliminator based on assembly items.
	bool runCSE = false;
	/// Constant optimizer, which tries to find better representations that satisfy the given
	/// size/cost-trade-off.
	bool runConstantOptimiser = false;
	/// Allow unchecked arithmetic when incrementing the counter of certain kinds of 'for' loop
	bool simpleCounterForLoopUncheckedIncrement = false;
	/// Perform more efficient stack allocation for variables during code generation from Yul to bytecode.
	bool optimizeStackAllocation = false;
	/// Yul optimiser with default settings. Will only run on certain parts of the code for now.
	bool runYulOptimiser = false;
	/// Sequence of optimisation steps and clean-up steps to be performed by Yul optimiser.
	YulOptimiserSequence yulOptimiserSequence;

	using ExecutionCount = std::uint64_t;
	/// This specifies an estimate on how often each opcode in this assembly will be executed,
	/// i.e. use a small value to optimise for size and a large value to optimise for runtime gas usage.
	ExecutionCount expectedExecutionsPerDeployment = 200;
};

}
