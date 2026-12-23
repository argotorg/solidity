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
 * Unit tests for the gas meter.
 */

#include <libevmasm/AssemblyItem.h>
#include <libevmasm/GasMeter.h>
#include <libevmasm/KnownState.h>

#include <liblangutil/EVMVersion.h>
#include <liblangutil/Exceptions.h>

#include <boost/test/unit_test.hpp>

#include <memory>

using namespace solidity::langutil;

namespace solidity::evmasm::test
{

BOOST_AUTO_TEST_SUITE(GasMeter)

BOOST_AUTO_TEST_CASE(dupn_swapn_gas)
{
	// DUPN and SWAPN cost 3 gas, the same as DUP1-16 and SWAP1-16 (EIP-8024).
	EVMVersion const amsterdam = EVMVersion::amsterdam();
	for (size_t depth: {1u, 16u, 17u, 100u, 235u})
	{
		BOOST_CHECK_EQUAL(evmasm::GasMeter::dupGas(depth, amsterdam), 3);
		BOOST_CHECK_EQUAL(evmasm::GasMeter::swapGas(depth, amsterdam), 3);
	}

	// Depths that cannot be encoded.
	BOOST_CHECK_THROW(evmasm::GasMeter::dupGas(236, amsterdam), InternalCompilerError);
	BOOST_CHECK_THROW(evmasm::GasMeter::swapGas(236, amsterdam), InternalCompilerError);
	// Depths above 16 are not available before Amsterdam.
	BOOST_CHECK_THROW(evmasm::GasMeter::dupGas(17, EVMVersion::osaka()), InternalCompilerError);
	BOOST_CHECK_THROW(evmasm::GasMeter::swapGas(17, EVMVersion::osaka()), InternalCompilerError);

	evmasm::GasMeter meter(std::make_shared<KnownState>(), amsterdam);
	for (AssemblyItem const& item: {AssemblyItem::dup(17), AssemblyItem::swap(17), AssemblyItem::dup(235), AssemblyItem::swap(235), AssemblyItem::exchange(1, 29)})
	{
		evmasm::GasMeter::GasConsumption const gas = meter.estimateMax(item);
		BOOST_CHECK(!gas.isInfinite);
		BOOST_CHECK_EQUAL(gas.value, 3);
	}
}

BOOST_AUTO_TEST_SUITE_END()

}
