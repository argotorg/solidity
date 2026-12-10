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
/** Selector enums for frame transaction and transaction trace instructions. */

#pragma once

namespace solidity::evmasm
{

/// Selectors for TXPARAM (EIP-8141).
enum class TxParam: unsigned
{
	Type = 0x00,
	Nonce = 0x01,
	Sender = 0x02,
	MaxPriorityFee = 0x03,
	MaxFee = 0x04,
	BlobCount = 0x07,
	SigHash = 0x08,
	FrameCount = 0x09,
	FrameIndex = 0x0a,
	StateGasLeft = 0x0b,
};

/// Selectors for FRAMEPARAM (EIP-8141).
enum class FrameParam: unsigned
{
	Target = 0x00,
	GasLimit = 0x01,
	Mode = 0x02,
	Flags = 0x03,
	DataLength = 0x04,
	Status = 0x05,
	Scope = 0x06,
	Atomic = 0x07,
	Value = 0x08,
	StateGasLimit = 0x09,
	GasUsed = 0x0a,
	StateGasUsed = 0x0b,
};

/// Selectors for TXTRACE (EIP-7906).
enum class TxTraceParam: unsigned
{
	BalanceChanges = 0x00,
	SlotChanges = 0x01,
	CodeChanges = 0x02,
	NonceChanges = 0x03,
	BalanceAddress = 0x04,
	BalanceBefore = 0x05,
	BalanceAfter = 0x06,
	SlotAddress = 0x07,
	SlotBefore = 0x08,
	SlotAfter = 0x09,
	SlotKey = 0x0a,
	CodeAddress = 0x0b,
	CodeBefore = 0x0c,
	CodeAfter = 0x0d,
	NonceAddress = 0x0e,
	NonceBefore = 0x0f,
	NonceAfter = 0x10,
	EventCount = 0x11,
	EventAddress = 0x12,
	EventTopicCount = 0x13,
	EventTopic0 = 0x14,
	EventTopic1 = 0x15,
	EventTopic2 = 0x16,
	EventTopic3 = 0x17,
	EventDataLength = 0x18,
	GasPrecharge = 0x19,
	GasPayer = 0x1a,
};

}
