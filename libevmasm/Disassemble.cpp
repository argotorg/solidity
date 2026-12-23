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

			if (instr == Instruction::DUPN || instr == Instruction::SWAPN)
			{
				// Code beyond its end is read as zeros.
				uint8_t const immediate = std::next(it) < _mem.end() ? *std::next(it) : 0;
				if (isValidDupSwapNImmediate(immediate))
				{
					if (std::next(it) < _mem.end())
						++it;
					ret << info.name << " " << std::dec << decodeDupSwapNImmediate(immediate) << _delimiter;
				}
				else
					// EIP-8024 disallows immediates in [0x5b, 0x7f] (JUMPDEST, PUSH*) so that JUMPDEST
					// analysis stays unchanged. The immediate is not consumed and gets decoded as the next
					// instruction, e.g. `e65b` -> `INVALID_DUPN JUMPDEST`, `e6605b` -> `INVALID_DUPN PUSH1 0x5B`.
					ret << "INVALID_" << info.name << _delimiter;
				continue;
			}

			if (instr == Instruction::EXCHANGE)
			{
				// Same rules as for DUPN and SWAPN above, except that the range of disallowed immediates is larger.
				uint8_t const immediate = std::next(it) < _mem.end() ? *std::next(it) : 0;
				if (isValidExchangeImmediate(immediate))
				{
					if (std::next(it) < _mem.end())
						++it;
					auto const [n, m] = decodeExchangeImmediate(immediate);
					ret << info.name << " " << std::dec << n << " " << m << _delimiter;
				}
				else
					ret << "INVALID_" << info.name << _delimiter;
				continue;
			}

			u256 data{};

			// fill the data with the additional data bytes from the instruction stream
			int additional = info.additional;
			while (additional > 0 && std::next(it) < _mem.end())
			{
				data <<= 8;
				data |= *++it;
				--additional;
			}

			// pad the remaining number of additional octets with zeros
			data <<= 8 * additional;

			ret << info.name;
			if (info.additional)
				ret << " 0x" << std::uppercase << std::hex << data;
			ret << _delimiter;
		}
		else
			ret << "0x" << std::uppercase << std::hex << static_cast<int>(instr) << _delimiter;
	}

	return ret.str();
}
