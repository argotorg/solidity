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

#include <test/EVMState.h>

using namespace solidity;
using namespace solidity::util;
using namespace solidity::test;

evmone::Address solidity::test::toEvmone(h160 const& _addr)
{
	evmone::Address result;
	std::copy_n(_addr.data(), sizeof(result.bytes), result.bytes);
	return result;
}

h160 solidity::test::fromEvmone(evmone::Address const& _addr)
{
	return h160(bytes(std::begin(_addr.bytes), std::end(_addr.bytes)));
}

evmone::Bytes32 solidity::test::toEvmone(h256 const& _data)
{
	evmone::Bytes32 result;
	std::copy_n(_data.data(), sizeof(result.bytes), result.bytes);
	return result;
}

h256 solidity::test::fromEvmone(evmone::Bytes32 const& _data)
{
	return h256(bytes(std::begin(_data.bytes), std::end(_data.bytes)));
}

evmone::state::uint256 solidity::test::toEvmoneUint256(u256 const& _value)
{
	return intx::be::load<intx::uint256>(toEvmone(h256(_value)));
}

u256 solidity::test::fromEvmoneUint256(evmone::state::uint256 const& _value)
{
	return u256(fromEvmone(intx::be::store<evmone::Bytes32>(_value)));
}

std::optional<EVMState::Account> EVMState::get_account(evmone::Address const& _addr) const noexcept
{
	Accounts::const_iterator const it = m_accounts.find(_addr);
	if (it == m_accounts.end())
		return std::nullopt;
	EVMAccount const& account = it->second;
	return Account{account.nonce, account.balance, account.codeHash, !account.storage.empty()};
}

evmone::state::bytes EVMState::get_account_code(evmone::Address const& _addr) const noexcept
{
	Accounts::const_iterator const it = m_accounts.find(_addr);
	return it == m_accounts.end() ? evmone::state::bytes{} : it->second.code;
}

evmone::Bytes32 EVMState::get_storage(evmone::Address const& _addr, evmone::Bytes32 const& _key) const noexcept
{
	Accounts::const_iterator const account = m_accounts.find(_addr);
	if (account == m_accounts.end())
		return {};
	std::map<evmone::Bytes32, evmone::Bytes32>::const_iterator const slot = account->second.storage.find(_key);
	return slot == account->second.storage.end() ? evmone::Bytes32{} : slot->second;
}

void EVMState::apply(evmone::state::StateDiff const& _diff)
{
	for (evmone::state::StateDiff::Entry const& modified: _diff.modified_accounts)
	{
		EVMAccount& account = m_accounts[modified.addr];
		account.nonce = modified.nonce;
		account.balance = modified.balance;
		if (modified.code)
		{
			account.code = *modified.code;
			account.codeHash = evmone::keccak256(account.code);
		}
		for (auto const& [key, value]: modified.modified_storage)
			// Slots with zero do not exist.
			if (value == evmone::Bytes32{})
				account.storage.erase(key);
			else
				account.storage[key] = value;
	}
	for (evmone::Address const& addr: _diff.deleted_accounts)
		m_accounts.erase(addr);
}

evmone::Hash EVMBlockHashes::get_block_hash(int64_t _number) const noexcept
{
	return evmone::Hash{toEvmone(h256(u256("0x3737373737373737373737373737373737373737373737373737373737373737") + _number))};
}
