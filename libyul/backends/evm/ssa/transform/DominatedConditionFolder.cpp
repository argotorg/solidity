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

#include <libyul/backends/evm/ssa/transform/DominatedConditionFolder.h>

#include <libyul/backends/evm/ssa/transform/ConstantConditionFolder.h>
#include <libyul/backends/evm/ssa/transform/UseCounts.h>

#include <libyul/backends/evm/ssa/analysis/DepthFirstSpanningTree.h>
#include <libyul/backends/evm/ssa/analysis/DominatorTree.h>
#include <libyul/backends/evm/ssa/SSACFG.h>

#include <libyul/Exceptions.h>

#include <map>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

using namespace solidity;
using namespace solidity::yul;
using namespace solidity::yul::ssa;

namespace
{

/// The only edge into `successor`, from `branch`: the base is nonzero (or zero) wherever `successor` dominates
struct DecidingEdge
{
	BlockId branch;
	BlockId successor;
	bool nonZero;
};

/// Peels `iszero` off `_condition`, returns the base left and whether it peeled an odd number
std::pair<InstId, bool> peelNegations(
	SSACFG const& _cfg,
	BuiltinHandle const& _iszero,
	InstId _condition
)
{
	bool negated = false;
	while (
		_cfg.kindOf(_condition) == InstOpcode::BuiltinCall &&
		_cfg.builtinPayload(_condition).builtin == _iszero
	)
	{
		_condition = _cfg.inst(_condition).inputs.front();
		negated = !negated;
	}
	return {_condition, negated};
}

}

void transform::foldDominatedConditions(SSACFG& _cfg)
{
	std::optional<BuiltinHandle> const iszero = _cfg.evmDialect.booleanNegationFunctionHandle();
	yulAssert(iszero.has_value());

	std::map<InstId, std::vector<DecidingEdge>> decidingEdges;
	for (BlockId const blockId: _cfg.liveBlocks())
	{
		auto const& block = _cfg.block(blockId);
		auto const* conditionalJump = std::get_if<SSACFG::BasicBlock::ConditionalJump>(&block.exit);
		if (!conditionalJump)
			continue;
		// A jump with both edges into the same block decides nothing
		if (conditionalJump->nonZero == conditionalJump->zero)
			continue;
		auto const [base, negated] = peelNegations(_cfg, *iszero, conditionalJump->condition);
		for (BlockId const successor: {conditionalJump->nonZero, conditionalJump->zero})
			if (_cfg.block(successor).entries.size() == 1)
			{
				bool const nonZero = (successor == conditionalJump->nonZero) != negated;
				decidingEdges[base].push_back({.branch = blockId, .successor = successor, .nonZero = nonZero});
			}
	}

	// Folding only removes edges, so the deciding edges and dominance stay valid in reachable blocks
	UseCounts const useCounts(_cfg);
	std::optional<analysis::DominatorTree> dominatorTree;
	for (BlockId const blockId: _cfg.liveBlocks())
	{
		auto const& block = _cfg.block(blockId);
		auto const* conditionalJump = std::get_if<SSACFG::BasicBlock::ConditionalJump>(&block.exit);
		if (!conditionalJump)
			continue;
		auto const [base, negated] = peelNegations(_cfg, *iszero, conditionalJump->condition);
		auto const edgesOfBase = decidingEdges.find(base);
		if (edgesOfBase == decidingEdges.end())
			continue;
		for (DecidingEdge const& edge: edgesOfBase->second)
		{
			// A block's own edges never decide its jump; skipping them avoids most tree builds
			if (edge.branch == blockId)
				continue;
			// Built on first use, i.e., before the first fold
			if (!dominatorTree)
				dominatorTree.emplace(analysis::DepthFirstSpanningTree(_cfg));
			if (!dominatorTree->dominates(edge.successor, blockId))
				continue;
			// The base is defined in a strict dominator, so the fold can only nop a peeled iszero
			yulAssert(_cfg.inst(base).block != blockId);
			BlockId const jumpTarget = edge.nonZero != negated ? conditionalJump->nonZero : conditionalJump->zero;
			foldConditionalJump(_cfg, blockId, jumpTarget, useCounts);
			break;
		}
	}
}
