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
/** @file GasMeter.cpp
 * @author Christian <c@ethdev.com>
 * @date 2015
 *
 * Utilities for tracking gas costs.
 *
 * With respect to EIP-2929, we do not track warm accounts or storage slots and they are always
 * charged the worst-case, i.e., cold-access.
 *
 * With respect to EIP-8037, execution gas and state gas are not distinguished. The costs are the sum of both,
 * which is what the transaction pays for.
 */

#pragma once

#include <libevmasm/ExpressionClasses.h>
#include <libevmasm/AssemblyItem.h>

#include <liblangutil/EVMVersion.h>

#include <ostream>
#include <tuple>
#include <utility>

namespace solidity::evmasm
{

class KnownState;

namespace GasCosts
{
	/// NOTE: The GAS_... constants referenced by comments are defined for each EVM version in the Execution Specs:
	/// https://ethereum.github.io/execution-specs/autoapi/ethereum/<evm version>/vm/gas/index.html

	static unsigned const stackLimit = 1024;
	static unsigned const tier0Gas = 0;                       // GAS_ZERO (in Execution Specs)
	static unsigned const tier1Gas = 2;                       // GAS_BASE
	static unsigned const tier2Gas = 3;                       // GAS_VERY_LOW
	static unsigned const tier3Gas = 5;                       // GAS_LOW / GAS_FAST_STEP
	static unsigned const tier4Gas = 8;                       // GAS_MID
	static unsigned const tier5Gas = 10;                      // GAS_HIGH
	static unsigned const tier6Gas = 20;                      // GAS_BLOCK_HASH
	static unsigned const expGas = 10;                        // GAS_EXPONENTIATION
	static unsigned const expByteGas = 50;                    // GAS_EXPONENTIATION_PER_BYTE
	static unsigned const keccak256Gas = 30;                  // GAS_KECCAK256
	static unsigned const keccak256WordGas = 6;               // GAS_KECCAK256_WORD
	/// Corresponds to COLD_SLOAD_COST from EIP-2929
	static unsigned const coldSloadCost = 2100;               // GAS_COLD_SLOAD
	/// Corresponds to COLD_ACCOUNT_ACCESS_COST from EIP-2929 and COLD_ACCOUNT_ACCESS from EIP-8038
	inline unsigned coldAccountAccessCost(langutil::EVMVersion _evmVersion) // GAS_COLD_ACCOUNT_ACCESS
	{
		return _evmVersion >= langutil::EVMVersion::amsterdam() ? 3000 : 2600;
	}
	/// Corresponds to WARM_STORAGE_READ_COST from EIP-2929
	static unsigned const warmStorageReadCost = 100;          // GAS_WARM_ACCESS
	/// Corresponds to ACCOUNT_WRITE from EIP-8038. Only charged separately since Amsterdam.
	static unsigned const accountWriteCost = 9000;
	/// Corresponds to STORAGE_WRITE from EIP-8038. Only charged separately since Amsterdam.
	static unsigned const storageWriteCost = 10000;
	/// Corresponds to ACCESS_LIST_ADDRESS_COST from EIP-2930
	inline unsigned accessListAddressCost(langutil::EVMVersion _evmVersion)
	{
		// Changes from EIP-8038
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return coldAccountAccessCost(_evmVersion) - warmStorageReadCost;
		else
			return 2400;
	}
	/// Corresponds to ACCESS_LIST_STORAGE_KEY_COST from EIP-2930
	inline unsigned accessListStorageKeyCost(langutil::EVMVersion _evmVersion)
	{
		// Changes from EIP-8038
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return coldSloadCost - warmStorageReadCost;
		else
			return 1900;
	}
	inline unsigned sloadGas(langutil::EVMVersion _evmVersion)
	{
		if (_evmVersion >= langutil::EVMVersion::berlin())
			return coldSloadCost;
		else if (_evmVersion >= langutil::EVMVersion::istanbul())
			return 800;
		else
			return 200;
	}
	/// Corresponds to CPSB (cost per state byte) from EIP-8037. Only charged since Amsterdam.
	static unsigned const stateByteCost = 1530;
	/// Corresponds to SSTORE_SET_GAS
	inline unsigned sstoreSetGas(langutil::EVMVersion _evmVersion) // GAS_STORAGE_SET
	{
		// Changes from EIP-8037: STATE_BYTES_PER_STORAGE_SET * CPSB
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return 64 * stateByteCost;
		else
			return 20000;
	}
	/// Corresponds to SSTORE_RESET_GAS from EIP-2929. Replaced by storageWriteCost since Amsterdam.
	static unsigned const sstoreResetGas = 5000 - coldSloadCost;
	/// Corresponds to SSTORE_CLEARS_SCHEDULE from EIP-2200 and STORAGE_CLEAR_REFUND from EIP-8038
	inline static unsigned sstoreClearsSchedule(langutil::EVMVersion _evmVersion)
	{
		// Changes from EIP-8038
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return (storageWriteCost + coldSloadCost) * 4800 / 5000;
		// Changes from EIP-3529
		else if (_evmVersion >= langutil::EVMVersion::london())
			return sstoreResetGas + accessListStorageKeyCost(_evmVersion);
		else
			return 15000;
	}
	inline static unsigned totalSstoreSetGas(langutil::EVMVersion _evmVersion)
	{
		// Since EIP-8038 the write is charged on top of the state creation cost.
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return sstoreSetGas(_evmVersion) + storageWriteCost + coldSloadCost;
		else if (_evmVersion >= langutil::EVMVersion::berlin())
			return sstoreSetGas(_evmVersion) + coldSloadCost;
		else
			return sstoreSetGas(_evmVersion);
	}
	/// Corresponds to SSTORE_RESET_GAS from EIP-2929
	/// For Berlin, the maximum is SSTORE_RESET_GAS + COLD_SLOAD_COST = 5000
	/// For previous versions, it's a fixed 5000
	/// Since Amsterdam (EIP-8038), it is STORAGE_WRITE + COLD_STORAGE_ACCESS = 12100
	inline unsigned totalSstoreResetGas(langutil::EVMVersion _evmVersion)
	{
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return storageWriteCost + coldSloadCost;
		else if (_evmVersion >= langutil::EVMVersion::berlin())
			return sstoreResetGas + coldSloadCost;
		else
			return 5000;
	}
	inline unsigned extCodeGas(langutil::EVMVersion _evmVersion)
	{
		// EIP-8038 additionally charges for the second database read (code size or code).
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return coldAccountAccessCost(_evmVersion) + warmStorageReadCost;
		else if (_evmVersion >= langutil::EVMVersion::berlin())
			return coldAccountAccessCost(_evmVersion);
		else
			return 700;
	}
	inline unsigned balanceGas(langutil::EVMVersion _evmVersion)
	{
		if (_evmVersion >= langutil::EVMVersion::berlin())
			return coldAccountAccessCost(_evmVersion);
		else if (_evmVersion >= langutil::EVMVersion::istanbul())
			return 700;
		else
			return 400;
	}
	static unsigned const jumpdestGas = 1;                    // GAS_JUMPDEST
	static unsigned const logGas = 375;                       // GAS_LOG
	static unsigned const logDataGas = 8;                     // GAS_LOG_DATA
	static unsigned const logTopicGas = 375;                  // GAS_LOG_TOPIC
	inline unsigned callGas(langutil::EVMVersion _evmVersion)
	{
		if (_evmVersion >= langutil::EVMVersion::berlin())
			return coldAccountAccessCost(_evmVersion);
		else
			return 700;
	}
	static unsigned const callStipend = 2300;                  // GAS_CALL_STIPEND
	inline unsigned callValueTransferGas(langutil::EVMVersion _evmVersion) // GAS_CALL_VALUE
	{
		// Changes from EIP-8038
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return accountWriteCost + callStipend;
		else
			return 9000;
	}
	inline unsigned callNewAccountGas(langutil::EVMVersion _evmVersion) // GAS_NEW_ACCOUNT / GAS_SELF_DESTRUCT_NEW_ACCOUNT
	{
		// Changes from EIP-8037: STATE_BYTES_PER_NEW_ACCOUNT * CPSB
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return 120 * stateByteCost;
		else
			return 25000;
	}
	inline unsigned createGas(langutil::EVMVersion _evmVersion) // GAS_CREATE
	{
		// EIP-8038 splits the flat cost into CREATE_ACCESS and the cost of creating the account.
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return accountWriteCost + coldAccountAccessCost(_evmVersion) + callNewAccountGas(_evmVersion);
		else
			return 32000;
	}
	/// Does not include the cost of creating the beneficiary account (callNewAccountGas).
	inline unsigned selfdestructGas(langutil::EVMVersion _evmVersion) // GAS_SELF_DESTRUCT
	{
		// Base cost, access and, since EIP-8038, the write to the beneficiary, assuming that it is a dead account.
		if (_evmVersion >= langutil::EVMVersion::amsterdam())
			return 5000 + coldAccountAccessCost(_evmVersion) + accountWriteCost;
		// TODO: This is missing the base cost of 5000.
		else if (_evmVersion >= langutil::EVMVersion::berlin())
			return coldAccountAccessCost(_evmVersion);
		else
			return 5000;
	}
	inline unsigned selfdestructRefundGas(langutil::EVMVersion _evmVersion)
	{
		// Changes from EIP-3529
		if (_evmVersion >= langutil::EVMVersion::london())
			return 0;
		else
			return 24000;
	}
	static unsigned const memoryGas = 3;                       // GAS_MEMORY / GAS_COPY / GAS_RETURN_DATA_COPY
	static unsigned const quadCoeffDiv = 512;
	/// Cost of a single byte of the deployed code. Does not include the cost of hashing it, see GasMeter::codeDepositGas().
	inline unsigned createDataGas(langutil::EVMVersion _evmVersion) // GAS_CODE_DEPOSIT
	{
		// Changes from EIP-8037
		return _evmVersion >= langutil::EVMVersion::amsterdam() ? stateByteCost : 200;
	}
	static unsigned const txGas = 21000;
	static unsigned const txCreateGas = 53000;
	static unsigned const txDataZeroGas = 4;
	inline unsigned txDataNonZeroGas(langutil::EVMVersion _evmVersion)
	{
		return _evmVersion >= langutil::EVMVersion::istanbul() ? 16 : 68;
	}
	static unsigned const copyGas = 3;
	static unsigned const rjumpiGas = 4;
}

/**
 * Class that helps computing the maximum gas consumption for instructions.
 * Has to be initialized with a certain known state that will be automatically updated for
 * each call to estimateMax. These calls have to supply strictly subsequent AssemblyItems.
 * A new gas meter has to be constructed (with a new state) for control flow changes.
 */
class GasMeter
{
public:
	struct GasConsumption
	{
		GasConsumption(unsigned _value = 0, bool _infinite = false): value(_value), isInfinite(_infinite) {}
		GasConsumption(u256 _value, bool _infinite = false): value(std::move(_value)), isInfinite(_infinite) {}
		static GasConsumption infinite() { return GasConsumption(0, true); }

		GasConsumption& operator+=(GasConsumption const& _other);
		GasConsumption operator+(GasConsumption const& _other) const
		{
			GasConsumption result = *this;
			result += _other;
			return result;
		}
		bool operator<(GasConsumption const& _other) const
		{
			return std::make_pair(isInfinite, value) < std::make_pair(_other.isInfinite, _other.value);
		}

		u256 value;
		bool isInfinite;
	};

	/// Constructs a new gas meter given the current state.
	GasMeter(std::shared_ptr<KnownState>  _state, langutil::EVMVersion _evmVersion, u256  _largestMemoryAccess = 0):
		m_state(std::move(_state)), m_evmVersion(_evmVersion), m_largestMemoryAccess(std::move(_largestMemoryAccess)) {}

	/// @returns an upper bound on the gas consumed by the given instruction and updates
	/// the state.
	/// @param _includeExternalCosts if true, include costs caused by other contracts in calls.
	GasConsumption estimateMax(AssemblyItem const& _item, bool _includeExternalCosts = true);

	u256 const& largestMemoryAccess() const { return m_largestMemoryAccess; }

	/// @returns gas costs for simple instructions with constant gas costs (that do not
	/// change with EVM versions)
	static unsigned runGas(Instruction _instruction, langutil::EVMVersion _evmVersion);

	/// @returns gas costs for the cheapest push instructions for the given @a _value
	/// (may change depending on EVM version)
	static unsigned pushGas(u256 _value, langutil::EVMVersion _evmVersion);

	/// @returns gas costs for the cheapest swap instructions for the given @a _depth
	/// (may change depending on EVM version)
	static unsigned swapGas(size_t _depth, langutil::EVMVersion _evmVersion);

	/// @returns gas costs for the cheapest dup instructions for the given @a _depth
	/// (may change depending on EVM version)
	static unsigned dupGas(size_t _depth, langutil::EVMVersion _evmVersion);

	/// @returns the gas cost of the supplied data, depending whether it is in creation code, or not.
	/// In case of @a _inCreation, the data is only sent as a transaction and is not stored, whereas
	/// otherwise code will be stored and have to pay "createDataGas" cost.
	static u256 dataGas(bytes const& _data, bool _inCreation, langutil::EVMVersion _evmVersion);

	/// @returns the gas cost of non-zero data of the supplied length, depending whether it is in creation code, or not.
	/// In case of @a _inCreation, the data is only sent as a transaction and is not stored, whereas
	/// otherwise code will be stored and have to pay "createDataGas" cost.
	static u256 dataGas(uint64_t _length, bool _inCreation, langutil::EVMVersion _evmVersion);

	/// @returns the gas cost of deploying a contract with runtime code of the given size. Unlike @a dataGas,
	/// it includes the cost of hashing the code (charged since Amsterdam), which only makes sense for the whole code.
	static u256 codeDepositGas(uint64_t _codeSize, langutil::EVMVersion _evmVersion);

private:
	/// @returns _multiplier * (_value + 31) / 32, if _value is a known constant and infinite otherwise.
	GasConsumption wordGas(u256 const& _multiplier, ExpressionClasses::Id _value);
	/// @returns the gas needed to access the given memory position.
	/// @todo this assumes that memory was never accessed before and thus over-estimates gas usage.
	GasConsumption memoryGas(ExpressionClasses::Id _position);
	/// @returns the memory gas for accessing the memory at a specific offset for a number of bytes
	/// given as values on the stack at the given relative positions.
	GasConsumption memoryGas(int _stackPosOffset, int _stackPosSize);

	std::shared_ptr<KnownState> m_state;
	langutil::EVMVersion m_evmVersion;
	/// Largest point where memory was accessed since the creation of this object.
	u256 m_largestMemoryAccess;
};

inline std::ostream& operator<<(std::ostream& _str, GasMeter::GasConsumption const& _consumption)
{
	if (_consumption.isInfinite)
		return _str << "[???]";
	else
		return _str << std::dec << _consumption.value;
}

}
