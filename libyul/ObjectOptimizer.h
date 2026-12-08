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

#include <libyul/ASTForward.h>
#include <libyul/Object.h>

#include <liblangutil/EVMVersion.h>

#include <memory>
#include <optional>

namespace solidity::yul
{

/// Encapsulates logic for applying @a yul::OptimiserSuite to a whole hierarchy of Yul objects.
class ObjectOptimizer
{
public:
	/// Optimization settings and context information.
	struct Settings
	{
		langutil::EVMVersion evmVersion;
		bool optimizeStackAllocation;
		std::string yulOptimiserSteps;
		std::string yulOptimiserCleanupSteps;
		std::uint64_t expectedExecutionsPerDeployment;
		bool viaSSACFG;
	};

	/// Recursively optimizes a Yul object with given settings. The object is modified in-place.
	/// Automatically accounts for the difference between creation and deployed objects.
	/// Referenced objects (@a ObjectReference) are not optimized.
	/// @warning Does not ensure that nativeLocations in the resulting AST match the optimized code.
	static void optimize(Object& _object, Settings const& _settings);

private:
	static void optimize(Object& _object, Settings const& _settings, bool _isCreation);
};

}
