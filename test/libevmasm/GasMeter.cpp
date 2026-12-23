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

#include <range/v3/view/reverse.hpp>

#include <memory>
#include <vector>

using namespace solidity::langutil;

namespace solidity::evmasm::test
{

namespace
{

/// @returns the estimated cost of @a _instruction, excluding external costs, after pushing @a _arguments
/// on the stack. The first argument ends up on the top of the stack.
u256 instructionGas(Instruction _instruction, std::vector<u256> const& _arguments, EVMVersion _evmVersion)
{
	// KnownState only stores pointers to the items, so they have to outlive the meter.
	AssemblyItems items;
	for (u256 const& argument: _arguments | ranges::views::reverse)
		items.emplace_back(argument);
	items.emplace_back(_instruction);

	evmasm::GasMeter meter(std::make_shared<KnownState>(), _evmVersion);
	evmasm::GasMeter::GasConsumption gas;
	for (AssemblyItem const& item: items)
		gas = meter.estimateMax(item, false /* _includeExternalCosts */);
	BOOST_REQUIRE(!gas.isInfinite);
	return gas.value;
}

}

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
	for (AssemblyItem const& item: {AssemblyItem::dup(17), AssemblyItem::swap(17), AssemblyItem::dup(235), AssemblyItem::swap(235)})
	{
		evmasm::GasMeter::GasConsumption const gas = meter.estimateMax(item);
		BOOST_CHECK(!gas.isInfinite);
		BOOST_CHECK_EQUAL(gas.value, 3);
	}
}

BOOST_AUTO_TEST_CASE(state_access_gas)
{
	auto const check = [](Instruction _instruction, std::vector<u256> const& _arguments, u256 _osaka, u256 _amsterdam)
	{
		BOOST_TEST_CONTEXT(instructionInfo(_instruction, EVMVersion::amsterdam()).name)
		{
			BOOST_CHECK_EQUAL(instructionGas(_instruction, _arguments, EVMVersion::osaka()), _osaka);
			// Repriced by EIP-8038 and EIP-8037.
			BOOST_CHECK_EQUAL(instructionGas(_instruction, _arguments, EVMVersion::amsterdam()), _amsterdam);
			BOOST_CHECK_EQUAL(instructionGas(_instruction, _arguments, EVMVersion::future()), _amsterdam);
		}
	};

	check(Instruction::SLOAD, {0}, 2100, 2100);
	// New slot: 2100 (access) + 10000 (write) + 64 * 1530 (state creation)
	check(Instruction::SSTORE, {0, 1}, 22100, 110020);
	// Cleared slot: 2100 (access) + 10000 (write)
	check(Instruction::SSTORE, {0, 0}, 5000, 12100);

	check(Instruction::BALANCE, {0x30}, 2600, 3000);
	check(Instruction::EXTCODEHASH, {0x30}, 2600, 3000);
	// 3000 (access) + 100 (second read)
	check(Instruction::EXTCODESIZE, {0x30}, 2600, 3100);
	check(Instruction::EXTCODECOPY, {0x30, 0, 0, 0}, 2600, 3100);

	check(Instruction::STATICCALL, {0, 0x30, 0, 0, 0, 0}, 2600, 3000);
	check(Instruction::DELEGATECALL, {0, 0x30, 0, 0, 0, 0}, 2600, 3000);
	check(Instruction::CALLCODE, {0, 0x30, 0, 0, 0, 0, 0}, 2600, 3000);
	// 3000 (access) + 9000 (write) + 2300 (stipend)
	check(Instruction::CALLCODE, {0, 0x30, 1, 0, 0, 0, 0}, 11600, 14300);
	// Without value, the cost of creating the account is included only before Amsterdam.
	check(Instruction::CALL, {0, 0x30, 0, 0, 0, 0, 0}, 27600, 3000);
	// CALL with value additionally includes 120 * 1530 (state creation)
	check(Instruction::CALL, {0, 0x30, 1, 0, 0, 0, 0}, 36600, 197900);

	// 3000 (access) + 9000 (write) + 120 * 1530 (state creation)
	check(Instruction::CREATE, {0, 0, 0}, 32000, 195600);
	check(Instruction::CREATE2, {0, 0, 0, 0}, 32000, 195600);
	// 5000 (base) + 3000 (access) + 9000 (write) + 120 * 1530 (state creation)
	check(Instruction::SELFDESTRUCT, {0x30}, 27600, 200600);
}

BOOST_AUTO_TEST_CASE(state_access_refund_and_access_list_costs)
{
	BOOST_CHECK_EQUAL(GasCosts::sstoreClearsSchedule(EVMVersion::osaka()), 4800);
	BOOST_CHECK_EQUAL(GasCosts::sstoreClearsSchedule(EVMVersion::amsterdam()), 11616);
	BOOST_CHECK_EQUAL(GasCosts::accessListAddressCost(EVMVersion::osaka()), 2400);
	BOOST_CHECK_EQUAL(GasCosts::accessListAddressCost(EVMVersion::amsterdam()), 2900);
	BOOST_CHECK_EQUAL(GasCosts::accessListStorageKeyCost(EVMVersion::osaka()), 1900);
	BOOST_CHECK_EQUAL(GasCosts::accessListStorageKeyCost(EVMVersion::amsterdam()), 2000);
}

BOOST_AUTO_TEST_CASE(code_deposit_gas)
{
	BOOST_CHECK_EQUAL(evmasm::GasMeter::codeDepositGas(0, EVMVersion::amsterdam()), 0);
	BOOST_CHECK_EQUAL(evmasm::GasMeter::codeDepositGas(33, EVMVersion::osaka()), 33 * 200);
	// EIP-8037: 1530 per byte and 6 per word for hashing.
	BOOST_CHECK_EQUAL(evmasm::GasMeter::codeDepositGas(33, EVMVersion::amsterdam()), 33 * 1530 + 2 * 6);
	// The cost of a part of the code does not include hashing.
	BOOST_CHECK_EQUAL(evmasm::GasMeter::dataGas(33, false, EVMVersion::amsterdam()), 33 * 1530);
}

BOOST_AUTO_TEST_SUITE_END()

}
