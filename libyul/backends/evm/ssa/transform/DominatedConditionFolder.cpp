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

/// Following a conditional jump from `predecessor`, the only edge into `successor`
struct KnownConditionEdge
{
	BlockId predecessor;
	BlockId successor;
	bool conditionBaseNegated;  // true if the base of the condition is zero on this edge, false if it is nonzero
};

/// Unravels the condition if it is negated (multiple times).
/// - iszero(iszero(base)) becomes cond with negated false
/// - iszero(iszero(iszero(base))) becomes cond with negated true
std::pair<InstId, bool> unravelNegations(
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

	std::map<InstId, std::vector<KnownConditionEdge>> knownConditionEdges;
	for (BlockId const blockId: _cfg.liveBlocks())
	{
		auto const& block = _cfg.block(blockId);
		auto const* conditionalJump = std::get_if<SSACFG::BasicBlock::ConditionalJump>(&block.exit);
		if (!conditionalJump)
			continue;
		// a jump with both edges into the same block decides nothing
		if (conditionalJump->nonZero == conditionalJump->zero)
			continue;
		auto const [base, negated] = unravelNegations(_cfg, *iszero, conditionalJump->condition);
		for (BlockId const successor: {conditionalJump->nonZero, conditionalJump->zero})
			// with a single entry, what holds on the edge holds in the whole successor and all it dominates
			if (_cfg.block(successor).entries.size() == 1)
			{
				// on the nonzero edge the base is negated iff the condition is, on the zero edge the other way round
				bool const conditionBaseNegated = negated != (successor == conditionalJump->zero);
				knownConditionEdges[base].push_back({
					.predecessor = blockId,
					.successor = successor,
					.conditionBaseNegated = conditionBaseNegated
				});
			}
	}

	// Fold away conditional jumps into regular jumps if the to-be-folded subgraph has become impossible under
	// the base condition (e.g., if (cond) {... if (!cond) { ... } ... } folding the inner if).
	// Recorded edges and dominance stay valid in reachable blocks after folding.
	UseCounts const useCounts(_cfg);
	std::optional<analysis::DominatorTree> dominatorTree;
	for (BlockId const blockId: _cfg.liveBlocks())
	{
		auto const* conditionalJump = std::get_if<SSACFG::BasicBlock::ConditionalJump>(&_cfg.block(blockId).exit);
		if (!conditionalJump)
			continue;
		auto const [base, baseNegated] = unravelNegations(_cfg, *iszero, conditionalJump->condition);
		auto const edgesOfBase = knownConditionEdges.find(base);
		if (edgesOfBase == knownConditionEdges.end())
			continue;
		// every edge that is a conditional jump exit edge depending on base, possibly negated
		for (KnownConditionEdge const& edge: edgesOfBase->second)
		{
			// a block's own edges never decide its jump, can be skipped
			if (edge.predecessor == blockId)
				continue;
			if (!dominatorTree)
				dominatorTree.emplace(analysis::DepthFirstSpanningTree(_cfg));

			// the current block must be dominated by the target of the edge with the known condition
			if (!dominatorTree->dominates(edge.successor, blockId))
				continue;
			// the base is defined in a strict dominator, so the fold can only nop an unraveled iszero
			yulAssert(_cfg.inst(base).block != blockId);

			// the jump's condition holds if it is negated the same way as what is known on the edge
			BlockId const jumpTarget = edge.conditionBaseNegated == baseNegated ? conditionalJump->nonZero : conditionalJump->zero;
			foldConditionalJump(_cfg, blockId, jumpTarget, useCounts);
			break;
		}
	}
}
