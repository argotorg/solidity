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

#include <libyul/ObjectOptimizer.h>

#include <libyul/AST.h>
#include <libyul/Exceptions.h>
#include <libyul/backends/evm/EVMDialect.h>
#include <libyul/backends/evm/EVMMetrics.h>
#include <libyul/optimiser/Suite.h>

#include <boost/algorithm/string.hpp>

#include <limits>
#include <numeric>

using namespace solidity;
using namespace solidity::langutil;
using namespace solidity::util;
using namespace solidity::yul;


void ObjectOptimizer::optimize(Object& _object, Settings const& _settings)
{
	yulAssert(_object.subId.empty(), "Not a top-level object.");

	optimize(_object, _settings, true /* _isCreation */);
}

void ObjectOptimizer::optimize(Object& _object, Settings const& _settings, bool _isCreation)
{
	yulAssert(_object.code());
	yulAssert(_object.debugData);

	for (auto& subNode: _object.subObjects)
		if (auto subObject = dynamic_cast<Object*>(subNode.get()))
		{
			bool isCreation = !boost::ends_with(subObject->name, "_deployed");
			optimize(
				*subObject,
				_settings,
				isCreation
			);
		}

	EVMDialect const& dialect = EVMDialect::strictAssemblyForEVMObjects(_settings.evmVersion);
	GasMeter const meter(dialect, _isCreation, _settings.expectedExecutionsPerDeployment);

	OptimiserSuite::run(
		&meter,
		_object,
		_settings.optimizeStackAllocation,
		_settings.yulOptimiserSteps,
		_settings.yulOptimiserCleanupSteps,
		_isCreation ? std::nullopt : std::make_optional(_settings.expectedExecutionsPerDeployment),
		{},
		_settings.viaSSACFG
	);
}
