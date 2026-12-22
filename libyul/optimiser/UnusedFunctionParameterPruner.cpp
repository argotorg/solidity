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
 * UnusedFunctionParameterPruner: Optimiser step that removes unused parameters from function
 * definition.
 */

#include <libyul/optimiser/UnusedFunctionParameterPruner.h>
#include <libyul/optimiser/UnusedFunctionsCommon.h>
#include <libyul/optimiser/OptimiserStep.h>
#include <libyul/optimiser/ASTWalker.h>
#include <libyul/optimiser/NameCollector.h>
#include <libyul/optimiser/NameDispenser.h>
#include <libyul/YulName.h>
#include <libyul/AST.h>

#include <libsolutil/CommonData.h>

#include <range/v3/algorithm/all_of.hpp>

#include <optional>
#include <variant>

using namespace solidity::util;
using namespace solidity::yul;
using namespace solidity::yul::unusedFunctionsCommon;

void UnusedFunctionParameterPruner::run(OptimiserStepContext& _context, Block& _ast)
{
	std::map<YulName, size_t> references = VariableReferencesCounter::countReferences(_ast);
	auto used = [&](auto v) -> bool { return references.count(v.name); };

	// Function name and a pair of boolean masks, the first corresponds to parameters and the second
	// corresponds to returnVariables.
	//
	// For the first vector in the pair, a value `false` at index `i` indicates that the function
	// argument at index `i` in `FunctionDefinition::parameters` is unused inside the function body.
	//
	// Similarly for the second vector in the pair, a value `false` at index `i` indicates that the
	// return parameter at index `i` in `FunctionDefinition::returnVariables` is unused inside
	// function body.
	std::map<YulName, std::pair<std::vector<bool>, std::vector<bool>>> usedParametersAndReturnVariables;
	// Function name and the name of its linking function.
	std::map<YulName, YulName> linkingFunctionNames;

	// Step 1 of UnusedFunctionParameterPruner: Find functions whose parameters (both arguments and
	// return-parameters) are not used in its body, and choose a name for their linking functions.
	for (auto const& statement: _ast.statements)
		if (std::holds_alternative<FunctionDefinition>(statement))
		{
			FunctionDefinition const& f = std::get<FunctionDefinition>(statement);

			if (tooSimpleToBePruned(f) || ranges::all_of(f.parameters + f.returnVariables, used))
				continue;

			usedParametersAndReturnVariables[f.name] = {
				applyMap(f.parameters, used),
				applyMap(f.returnVariables, used)
			};
			linkingFunctionNames[f.name] = _context.dispenser.newName(f.name);
		}

	// Step 2 of UnusedFunctionParameterPruner: Replace all calls to such a function, say `f`, by
	// calls to its linking function, say `f_1`.
	forEach<FunctionCall>(_ast, [&](FunctionCall& _call) {
		if (auto* identifier = std::get_if<Identifier>(&_call.functionName))
			if (auto it = linkingFunctionNames.find(identifier->name); it != linkingFunctionNames.end())
				identifier->name = it->second;
	});

	// Step 3 of UnusedFunctionParameterPruner: Remove the unused parameters from the function and
	// add the linking function, which has all the original parameters and calls the function.
	//
	// For example, `function f(x) -> y { y := 1 }` becomes `function f() -> y { y := 1 }` and
	// `function f_1(x_2) -> y_3 { y_3 := f() }`.
	iterateReplacing(_ast.statements, [&](Statement& _s) -> std::optional<std::vector<Statement>> {
		if (std::holds_alternative<FunctionDefinition>(_s))
		{
			FunctionDefinition& originalFunction = std::get<FunctionDefinition>(_s);
			if (linkingFunctionNames.count(originalFunction.name))
			{
				std::pair<std::vector<bool>, std::vector<bool>> used =
					usedParametersAndReturnVariables.at(originalFunction.name);

				FunctionDefinition linkingFunction = createLinkingFunction(
					originalFunction,
					used,
					originalFunction.name,
					linkingFunctionNames.at(originalFunction.name),
					_context.dispenser
				);

				originalFunction.parameters =
					filter(originalFunction.parameters, used.first);
				originalFunction.returnVariables =
					filter(originalFunction.returnVariables, used.second);

				return make_vector<Statement>(std::move(originalFunction), std::move(linkingFunction));
			}
		}

		return std::nullopt;
	});
}
