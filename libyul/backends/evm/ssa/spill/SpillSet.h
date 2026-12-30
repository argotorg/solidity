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

#pragma once

#include <libyul/backends/evm/ssa/SSACFGTypes.h>
#include <libyul/backends/evm/ssa/ShuffleTrace.h>
#include <libyul/backends/evm/ssa/StackSlot.h>

#include <libyul/Exceptions.h>

#include <cstdint>
#include <map>
#include <set>

namespace solidity::yul::ssa::spill
{

/// The Inst behind which a spilled variable is stored:
/// - a value behind its defining Inst (a projection behind its operation, a function argument behind the last one), or
/// - a shadow slot behind every upsilon that writes it
using SpillStoreSite = InstId;

/// Per store site, the trace that brings each spilled variable of the site to the top and `mstore`s it, topmost first
using SpillStoreTraces = std::map<SpillStoreSite, ShuffleTrace>;

/// Per-CFG set of variables spilled to memory
class SpillSet
{
public:
	void add(SpillKey const _key)
	{
		yulAssert(_key.isVariable(), fmt::format("only variables can be spilled, not {}", _key));
		bool const inserted = m_values.insert(_key).second;
		yulAssert(inserted, fmt::format("can't spill a variable ({}) twice", _key));
	}

	bool isSpilled(SpillKey const _key) const { return m_values.contains(_key); }

	std::size_t numSpilled() const { return m_values.size(); }

	std::set<SpillKey> const& spilledValues() const { return m_values; }

	/// Plans the `mstore` of every spilled variable at its store site in `_layout`. Spills what blocks a variable that
	/// is out of reach there; if this spilled anything, `_layout` and the returned traces are outdated.
	[[nodiscard]] SpillStoreTraces planStores(SSACFG const& _cfg, SSACFGStackLayout const& _layout, std::size_t _reachableStackDepth);

private:
	std::set<SpillKey> m_values;
};

}
