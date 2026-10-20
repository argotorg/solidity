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

#include <libevmasm/Disassemble.h>

#include <libsolutil/Common.h>
#include <libsolutil/CommonIO.h>

using namespace solidity;
using namespace solidity::util;
using namespace solidity::evmasm;


std::string solidity::evmasm::disassemble(bytes const& _mem, langutil::EVMVersion _evmVersion, std::string const& _delimiter)
{
	std::stringstream ret;
	for (auto it = _mem.begin(); it < _mem.end(); ++it)
	{
		Instruction const instr{*it};
		if (isValidInstruction(instr) && _evmVersion.hasOpcode(instr))
		{
			InstructionInfo info = instructionInfo(instr, _evmVersion);
			u256 data{};

			auto immediateIt = it;
			// fill the data with the additional data bytes from the instruction stream
			int additional = info.additional;
			while (additional > 0 && std::next(immediateIt) < _mem.end())
			{
				data <<= 8;
				data |= *++immediateIt;
				--additional;
			}

			// pad the remaining number of additional octets with zeros
			data <<= 8 * additional;

			if (!isValidImmediateData(instr, data))
			{
				// This currently only happens for DUPN/SWAPN when an immediate is in [0x5b, 0x7f] (JUMPDEST, PUSH*).
				// EIP-8024 disallows these values so that JUMPDEST analysis stays unchanged
				// (https://eips.ethereum.org/EIPS/eip-8024#disallowed-immediate-range).
				// The immediate byte is not consumed and gets decoded as the next instruction,
				// e.g. `e65b` -> `INVALID_DUPN JUMPDEST`, `e6605b` -> `INVALID_DUPN PUSH1 0x5B`
				// (see https://eips.ethereum.org/EIPS/eip-8024#assemblydisassembly).
				ret << "INVALID_" << info.name << _delimiter;
				continue;
			}
			it = immediateIt;

			ret << info.name;
			if (instr == Instruction::DUPN || instr == Instruction::SWAPN)
				ret << " " << std::dec << decodeDupSwapNImmediate(static_cast<uint8_t>(data));
			else if (info.additional)
				ret << " 0x" << std::uppercase << std::hex << data;
			ret << _delimiter;
		}
		else
			ret << "0x" << std::uppercase << std::hex << static_cast<int>(instr) << _delimiter;
	}

	return ret.str();
}
