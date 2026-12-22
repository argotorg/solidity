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
 * The state and the block hashes used by evmone in the tests, and conversions between our types and
 * the types of evmone.
 */

#pragma once

#include <test/state/account.hpp>
#include <test/state/state_diff.hpp>
#include <test/state/state_view.hpp>

#include <libsolutil/FixedHash.h>
#include <libsolutil/Numeric.h>

#include <map>
#include <optional>

namespace solidity::test
{

using Address = util::h160;

evmone::Address toEvmone(util::h160 const& _addr);
util::h160 fromEvmone(evmone::Address const& _addr);
evmone::Bytes32 toEvmone(util::h256 const& _data);
util::h256 fromEvmone(evmone::Bytes32 const& _data);

evmone::state::uint256 toEvmoneUint256(u256 const& _value);
u256 fromEvmoneUint256(evmone::state::uint256 const& _value);

struct EVMAccount
{
	uint64_t nonce = 0;
	evmone::state::uint256 balance;
	std::map<evmone::Bytes32, evmone::Bytes32> storage;
	evmone::state::bytes code;
	evmone::Hash codeHash = evmone::state::Account::EMPTY_CODE_HASH;
};

/// Keeps all accounts in memory. evmone only reads it when executing a transaction and returns
/// the changes to apply().
class EVMState: public evmone::state::StateView
{
public:
	using Accounts = std::map<evmone::Address, EVMAccount>;

	std::optional<Account> get_account(evmone::Address const& _addr) const noexcept override;
	evmone::state::bytes get_account_code(evmone::Address const& _addr) const noexcept override;
	evmone::Bytes32 get_storage(evmone::Address const& _addr, evmone::Bytes32 const& _key) const noexcept override;

	void apply(evmone::state::StateDiff const& _diff);

	Accounts& accounts() { return m_accounts; }
	Accounts const& accounts() const { return m_accounts; }

private:
	Accounts m_accounts;
};

/// Provides an artificial hash for every block number.
class EVMBlockHashes: public evmone::state::BlockHashes
{
public:
	evmone::Hash get_block_hash(int64_t _number) const noexcept override;
};

}
