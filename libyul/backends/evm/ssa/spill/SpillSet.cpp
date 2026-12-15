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

#include <libyul/backends/evm/ssa/spill/SpillSet.h>

#include <libyul/backends/evm/ssa/stack/Shuffler.h>

#include <libyul/backends/evm/ssa/Stack.h>
#include <libyul/backends/evm/ssa/StackLayout.h>
#include <libyul/backends/evm/ssa/StackUtils.h>

#include <range/v3/algorithm/sort.hpp>
#include <range/v3/view/zip.hpp>

using namespace solidity::yul::ssa;
using namespace solidity::yul::ssa::spill;

namespace
{

/// Build the symbolic stack right after the Inst `_producer` completes by replaying the recorded shuffles
/// and operation effects from the block's `stackIn`
StackData computeOperationOut(
	SSACFG const& _cfg,
	SSACFGStackLayout const& _layout,
	InstId const _producer
)
{
	SSACFG::BlockId const block = _cfg.inst(_producer).block;
	auto const& blockLayout = _layout[block];
	yulAssert(blockLayout, fmt::format("producer {}'s block has no layout", _producer));

	auto const& instructions = _cfg.block(block).instructions;
	yulAssert(blockLayout->operationShuffles.size() == instructions.size());
	StackData opOutStack = blockLayout->stackIn;
	for (auto const& [id, shuffle]: ranges::views::zip(instructions, blockLayout->operationShuffles))
	{
		replay(opOutStack, shuffle);
		if (_cfg.isOperation(id))
			applyOperation(_cfg, id, opOutStack);

		if (id == _producer)
			return opOutStack;
	}
	yulAssert(false, fmt::format("producer {} not found in its block's instructions", _producer));
	solidity::util::unreachable();
}

/// The Inst behind which the value `_value` is stored (see `SpillStoreSite`)
InstId storeSiteOf(SSACFG const& _cfg, InstId const _value)
{
	// all arguments are on the stack on entry; sharing a site lets them be stored topmost first
	if (_cfg.isFunctionArg(_value))
		return _cfg.arguments.back();
	return _cfg.isProjection(_value) ? _cfg.inst(_value).inputs.front() : _value;
}

/// The spilled variables by the site at which they are stored
std::map<SpillStoreSite, std::vector<SpillKey>> keysByStoreSite(
	SSACFG const& _cfg,
	SSACFGStackLayout const& _layout,
	SpillSet const& _spillSet
)
{
	std::map<SpillStoreSite, std::vector<SpillKey>> keysBySite;
	for (SpillKey const key: _spillSet.spilledValues())
		if (key.isValue())
			keysBySite[storeSiteOf(_cfg, key.value())].push_back(key);

	for (SSACFG::BlockId const blockId: _cfg.liveBlocks())
		if (_layout[blockId])
			_cfg.forEachUpsilon(_cfg.block(blockId), [&](InstId const _upsilon, SSACFG::Inst const&) {
				StackSlot const shadowSlot = StackSlot::makeShadow(_cfg, _cfg.upsilonPhi(_upsilon));
				if (_spillSet.isSpilled(shadowSlot))
					keysBySite[_upsilon].push_back(shadowSlot);
			});
	return keysBySite;
}

}

SpillStoreTraces SpillSet::planStores(SSACFG const& _cfg, SSACFGStackLayout const& _layout, std::size_t const _reachableStackDepth)
{
	SpillStoreTraces traces;
	// What a store may drop and reload: the spilled variables, less those of its site that are not stored yet. The
	// shuffler adds what it has to spill.
	SpillSet inMemory = *this;
	for (auto& [site, keys]: keysByStoreSite(_cfg, _layout, *this))
	{
		StackData stack = computeOperationOut(_cfg, _layout, site);
		// Topmost first: reaching a variable drops what lies above it, and a variable of this site can be reloaded
		// only once it is stored.
		ranges::sort(keys, {}, [&](SpillKey const& _key) {
			auto const depth = Stack(stack, _reachableStackDepth).findSlotDepth(_key);
			yulAssert(depth, fmt::format("{} is not on the stack where it is stored", _key));
			return *depth;
		});
		for (SpillKey const key: keys)
			inMemory.m_values.erase(key);

		ShuffleTrace& trace = traces[site];
		for (SpillKey const key: keys)
		{
			// [... stack ..., key]
			StackData target = stack;
			target.push_back(key);
			stack::ShuffleResult const result = stack::shuffle(stack, target, inMemory, true, _reachableStackDepth);
			yulAssert(
				result.status == stack::ShuffleResult::Status::Admissible,
				fmt::format("store of {} infeasible (status={})", key, static_cast<int>(result.status))
			);
			// neither its own store nor that of a variable above it may have spilled `key`, as it is not in memory yet
			yulAssert(!inMemory.isSpilled(key), fmt::format("{} was spilled before its store", key));

			trace.insert(trace.end(), result.trace.begin(), result.trace.end());
			// the `mstore` consumes the variable from the top
			trace.push_back(ShuffleOp::store(key));
			stack.pop_back();
			inMemory.add(key);
		}
	}
	*this = std::move(inMemory);
	return traces;
}
