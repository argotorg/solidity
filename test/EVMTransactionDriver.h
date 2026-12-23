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
 * Executes transactions with the state transition of evmone and keeps the resulting state.
 */

#pragma once

#include <test/EVMState.h>

#include <test/state/state.hpp>

#include <evmone/evmone.hpp>

#include <liblangutil/EVMVersion.h>

#include <libsolutil/Common.h>

namespace solidity::test
{

class EVMTransactionDriver
{
public:
	explicit EVMTransactionDriver(langutil::EVMVersion _evmVersion);

	/// Executes @a _tx and updates the state.
	/// Throws std::runtime_error if the transaction is not valid, e.g. its gas limit is too high.
	evmone::state::TransactionReceipt run(evmone::state::Transaction const& _tx);

	/// Increases the block number and timestamp.
	void newBlock();

	/// Removes all accounts. Does not change the block info.
	void reset();

	EVMState& state() { return m_state; }
	EVMState const& state() const { return m_state; }

	evmone::state::BlockInfo& blockInfo() { return m_block; }
	evmone::state::BlockInfo const& blockInfo() const { return m_block; }

	/// The gas price to use in the transactions.
	evmone::state::uint256 const& gasPrice() const { return m_gasPrice; }

	/// The address of the most recent run()'s top-level call or creation.
	evmone::Address lastRecipient() const { return m_lastRecipient; }

	/// The total size of the code deposited by all contract creations in the most recent run(),
	/// including the contracts missing from the final state because their creation was reverted
	/// or because they self-destructed.
	size_t lastDepositedCodeSize() const { return m_lastDepositedCodeSize; }

private:
	evmone::VMPtr m_vm = evmone::create_vm();
	evmone::VMContextPtr m_vmContext = evmone::create_vm_context();
	evmone::Revision m_revision;
	EVMState m_state;
	EVMBlockHashes m_blockHashes;
	evmone::state::BlockInfo m_block;
	evmone::state::uint256 m_gasPrice;
	evmone::Address m_lastRecipient{};
	size_t m_lastDepositedCodeSize = 0;
};

}
