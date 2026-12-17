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
 * Unit tests for the EVMVersion class.
 */

#include <liblangutil/EVMVersion.h>
#include <libevmasm/Instruction.h>

#include <test/Common.h>

#include <boost/test/unit_test.hpp>

#include <map>

using namespace solidity::evmasm;

namespace solidity::langutil::test
{

BOOST_AUTO_TEST_SUITE(EVMVersionTest)

BOOST_AUTO_TEST_CASE(has_opcode)
{
	// Opcodes introduced after the oldest supported EVM version, mapped to the version that introduced them.
	std::map<Instruction, EVMVersion> const introducedIn{
		{Instruction::CHAINID, EVMVersion::istanbul()},
		{Instruction::SELFBALANCE, EVMVersion::istanbul()},
		{Instruction::BASEFEE, EVMVersion::london()},
		{Instruction::PUSH0, EVMVersion::shanghai()},
		{Instruction::MCOPY, EVMVersion::cancun()},
		{Instruction::TLOAD, EVMVersion::cancun()},
		{Instruction::TSTORE, EVMVersion::cancun()},
		{Instruction::BLOBHASH, EVMVersion::cancun()},
		{Instruction::BLOBBASEFEE, EVMVersion::cancun()},
		{Instruction::CLZ, EVMVersion::osaka()},
		{Instruction::SLOTNUM, EVMVersion::amsterdam()},
		{Instruction::DUPN, EVMVersion::amsterdam()},
		{Instruction::SWAPN, EVMVersion::amsterdam()},
		{Instruction::APPROVE, EVMVersion::future()},
		{Instruction::TXPARAM, EVMVersion::future()},
		{Instruction::FRAMEDATALOAD, EVMVersion::future()},
		{Instruction::FRAMEDATACOPY, EVMVersion::future()},
		{Instruction::FRAMEPARAM, EVMVersion::future()},
		{Instruction::HASCLAIM, EVMVersion::future()},
	};

	for (EVMVersion const& version: EVMVersion::allVersions())
		for (auto const& [name, instruction]: c_instructions)
		{
			auto const it = introducedIn.find(instruction);
			bool const expected = it == introducedIn.end() || version >= it->second;
			BOOST_CHECK_MESSAGE(
				version.hasOpcode(instruction) == expected,
				name << " on " << version.name() << ": expected " << (expected ? "available" : "unavailable")
			);
		}
}

BOOST_AUTO_TEST_SUITE_END()

}
