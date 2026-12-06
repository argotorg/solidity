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
 * Folds conditional jumps whose outcome a dominating conditional jump decides.
 */
#pragma once

namespace solidity::yul::ssa
{

class SSACFG;

namespace transform
{
/// Rewrites every ConditionalJump whose condition, up to `iszero`, is decided by the only edge into a
/// dominating block into a Jump to the remaining successor, and detaches the other edge.
///
/// Preconditions:
///		- The graph has no unreachable blocks (unreachable block cleaning has run)
void foldDominatedConditions(SSACFG& _cfg);
}

}
