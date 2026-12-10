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
 * Folds conditional jumps with a compile-time-constant condition into unconditional jumps.
 */
#pragma once

#include <libyul/backends/evm/ssa/SSACFGTypes.h>

namespace solidity::yul::ssa
{

class SSACFG;

namespace transform
{
class UseCounts;

/// Rewrites every ConditionalJump whose condition is a compile-time constant into an unconditional
/// Jump to the taken successor and detaches the edge to the dropped successor.
void foldConstantConditions(SSACFG& _cfg);

/// Turns the ConditionalJump exit of `_block` into a Jump to `_jumpTarget` and detaches the other edge.
void foldConditionalJump(
	SSACFG& _cfg,
	BlockId _block,
	BlockId _jumpTarget,
	UseCounts const& _useCounts
);
}

}
