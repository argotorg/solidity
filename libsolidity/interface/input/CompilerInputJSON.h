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
 * Maps `solidity::frontend::input::CompilerInput` and its member types to solc's JSON input encoding
 * (solc's `--standard-json` interface) via nlohmann's ADL `to_json` convention.
 */
#pragma once

#include <libsolidity/interface/MetadataHash.h>
#include <libsolidity/interface/input/CompilerInput.h>

#include <libsolutil/JSON.h>

namespace solidity::frontend::input
{

inline void to_json(Json& _json, YulOptimizerDetails const& _details)
{
	if (_details.stackAllocation)
		_json["stackAllocation"] = *_details.stackAllocation;
	if (_details.optimizerSteps)
		_json["optimizerSteps"] = *_details.optimizerSteps;
}

inline void to_json(Json& _json, OptimizerDetails const& _details)
{
	if (_details.peephole)
		_json["peephole"] = *_details.peephole;
	if (_details.orderLiterals)
		_json["orderLiterals"] = *_details.orderLiterals;
	if (_details.inliner)
		_json["inliner"] = *_details.inliner;
	if (_details.jumpdestRemover)
		_json["jumpdestRemover"] = *_details.jumpdestRemover;
	if (_details.deduplicate)
		_json["deduplicate"] = *_details.deduplicate;
	if (_details.cse)
		_json["cse"] = *_details.cse;
	if (_details.constantOptimizer)
		_json["constantOptimizer"] = *_details.constantOptimizer;
	if (_details.simpleCounterForLoopUncheckedIncrement)
		_json["simpleCounterForLoopUncheckedIncrement"] = *_details.simpleCounterForLoopUncheckedIncrement;
	if (_details.yul)
		_json["yul"] = *_details.yul;
	if (_details.yulDetails)
		_json["yulDetails"] = *_details.yulDetails;
}

inline void to_json(Json& _json, Optimizer const& _optimizer)
{
	if (_optimizer.enabled)
		_json["enabled"] = *_optimizer.enabled;
	if (_optimizer.runs)
		_json["runs"] = *_optimizer.runs;
	if (_optimizer.details)
		_json["details"] = *_optimizer.details;
}

inline void to_json(Json& _json, Debug const& _debug)
{
	if (_debug.revertStrings)
		_json["revertStrings"] = revertStringsToString(_debug.revertStrings.value());
	if (_debug.debugInfo)
		_json["debugInfo"] = *_debug.debugInfo;
}

inline void to_json(Json& _json, Metadata const& _metadata)
{
	if (_metadata.appendCBOR)
		_json["appendCBOR"] = *_metadata.appendCBOR;
	if (_metadata.bytecodeHash)
		_json["bytecodeHash"] = metadataHashToString(*_metadata.bytecodeHash);
	if (_metadata.useLiteralContent)
		_json["useLiteralContent"] = *_metadata.useLiteralContent;
}

inline void to_json(Json& _json, ModelChecker const& _modelChecker)
{
	if (_modelChecker.contracts)
		for (auto const& [source, contracts] : *_modelChecker.contracts)
			for (auto const& contract: contracts)
				_json["contracts"][source.value].push_back(contract.value);
	if (_modelChecker.divModNoSlacks)
		_json["divModNoSlacks"] = *_modelChecker.divModNoSlacks;
	if (_modelChecker.engine)
		_json["engine"] = util::enums::toString(*_modelChecker.engine, ModelChecker::engineStrings);
	if (_modelChecker.extCalls)
		_json["extCalls"] = util::enums::toString(*_modelChecker.extCalls, ModelChecker::extCallsStrings);
	if (_modelChecker.invariants)
		_json["invariants"] = *_modelChecker.invariants;
	if (_modelChecker.showProvedSafe)
		_json["showProvedSafe"] = *_modelChecker.showProvedSafe;
	if (_modelChecker.showUnproved)
		_json["showUnproved"] = *_modelChecker.showUnproved;
	if (_modelChecker.showUnsupported)
		_json["showUnsupported"] = *_modelChecker.showUnsupported;
	if (_modelChecker.solvers)
		for (auto const& solver: *_modelChecker.solvers)
			_json["solvers"].push_back(util::enums::toString(solver, ModelChecker::solverKindStrings));
	if (_modelChecker.targets)
		_json["targets"] = *_modelChecker.targets;
	if (_modelChecker.timeout)
		_json["timeout"] = *_modelChecker.timeout;
	if (_modelChecker.bmcLoopIterations)
		_json["bmcLoopIterations"] = *_modelChecker.bmcLoopIterations;
}

inline void to_json(Json& _json, Settings const& _settings)
{
	if (_settings.stopAfter)
		_json["stopAfter"] = util::enums::toString(*_settings.stopAfter, Settings::stopAfterStrings);
	if (_settings.remappings)
		_json["remappings"] = *_settings.remappings;
	if (_settings.experimental)
		_json["experimental"] = *_settings.experimental;
	if (_settings.optimizer)
		_json["optimizer"] = *_settings.optimizer;
	if (_settings.evmVersion)
		_json["evmVersion"] = (*_settings.evmVersion).name();
	if (_settings.viaIR)
		_json["viaIR"] = *_settings.viaIR;
	if (_settings.viaSSACFG)
		_json["viaSSACFG"] = *_settings.viaSSACFG;
	if (_settings.debug)
		_json["debug"] = *_settings.debug;
	if (_settings.metadata)
		_json["metadata"] = *_settings.metadata;
	if (_settings.libraries)
		for (auto const& [source, addresses] : *_settings.libraries)
			for (auto const& [library, address] : addresses)
				_json["libraries"][source.value][library.value] = address;
	if (_settings.modelChecker)
		_json["modelChecker"] = *_settings.modelChecker;
	if (_settings.outputSelection)
		for (auto const& [source, outputs] : *_settings.outputSelection)
			for (auto const& [contract, names] : outputs)
				_json["outputSelection"][source.value][contract.value] = names;
}

inline void to_json(Json& _json, Source const& _source)
{
	if (_source.content)
		_json["content"] = *_source.content;
	if (_source.keccak256)
		_json["keccak256"] = *_source.keccak256;
	if (_source.urls)
		_json["urls"] = *_source.urls;
	if (_source.ast)
		_json["ast"] = *_source.ast;
	if (_source.assemblyJson)
		_json["assemblyJson"] = *_source.assemblyJson;
}

inline void to_json(Json& _json, CompilerInput const& _input)
{
	_json["language"] = util::enums::toString(_input.language, CompilerInput::languageStrings);

	for (auto const& [name, source] : _input.sources)
		_json["sources"][name.value] = source;

	if (_input.settings)
		_json["settings"] = *_input.settings;
}

}
