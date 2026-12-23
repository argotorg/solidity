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

#include <test/EVMTransactionDriver.h>

#include <test/libsolidity/util/SoltestErrors.h>

#include <evmone/constants.hpp>
#include <evmone/create_address.hpp>
#include <evmone/tracing.hpp>
#include <evmone/vm.hpp>

#include <libevmasm/GasMeter.h>

#include <libsolutil/Exceptions.h>

#include <boost/throw_exception.hpp>

#include <stdexcept>
#include <variant>

using namespace solidity;
using namespace solidity::test;
using namespace evmone::state;

namespace
{

/// Maps langutil::EVMVersion to evmone::Revision.
evmone::Revision toRevision(langutil::EVMVersion _evmVersion)
{
	using langutil::EVMVersion;
	if (_evmVersion == EVMVersion::constantinople())
		return evmone::Revision::PETERSBURG; // Constantinople is not supported.
	else if (_evmVersion == EVMVersion::petersburg())
		return evmone::Revision::PETERSBURG;
	else if (_evmVersion == EVMVersion::istanbul())
		return evmone::Revision::ISTANBUL;
	else if (_evmVersion == EVMVersion::berlin())
		return evmone::Revision::BERLIN;
	else if (_evmVersion == EVMVersion::london())
		return evmone::Revision::LONDON;
	else if (_evmVersion == EVMVersion::paris())
		return evmone::Revision::PARIS;
	else if (_evmVersion == EVMVersion::shanghai())
		return evmone::Revision::SHANGHAI;
	else if (_evmVersion == EVMVersion::cancun())
		return evmone::Revision::CANCUN;
	else if (_evmVersion == EVMVersion::prague())
		return evmone::Revision::PRAGUE;
	else if (_evmVersion == EVMVersion::osaka())
		return evmone::Revision::OSAKA;
	else if (_evmVersion == EVMVersion::amsterdam())
		return evmone::Revision::AMSTERDAM;
	else if (_evmVersion == EVMVersion::future())
		return evmone::Revision::MAX;

	solThrow(util::Exception, "Unsupported EVM version");
}

/// Sums up the size of the code deposited by every contract creation. The state diff is not enough
/// for this, because it only has the contracts which still exist at the end of the transaction.
class CodeDepositTracer: public evmone::Tracer
{
public:
	explicit CodeDepositTracer(size_t& _depositedCodeSize): m_depositedCodeSize(_depositedCodeSize) {}

private:
	void on_execution_start(evmone::Revision _revision, evmc_message const& _message, evmone::bytes_view) noexcept override
	{
		m_revision = _revision;
		m_isCreation.push_back(_message.kind == EVMC_CREATE || _message.kind == EVMC_CREATE2);
	}

	void on_instruction_start(uint32_t, intx::uint256 const*, int, int64_t, evmone::ExecutionState const&) noexcept override {}

	void on_execution_end(evmc_result const& _result) noexcept override
	{
		bool const isCreation = m_isCreation.back();
		m_isCreation.pop_back();
		if (!isCreation || _result.status_code != EVMC_SUCCESS)
			return;

		// The deposit happens only after the init code is done, and it can still fail.
		size_t const maxCodeSize = m_revision >= evmone::Revision::AMSTERDAM ? evmone::MAX_CODE_SIZE_AMSTERDAM : evmone::MAX_CODE_SIZE;
		bool const tooLarge = _result.output_size > maxCodeSize;
		bool const invalidPrefix = m_revision >= evmone::Revision::LONDON && _result.output_size > 0 && _result.output_data[0] == 0xEF;
		bool const outOfGas =
			m_revision < evmone::Revision::AMSTERDAM &&
			u256(_result.output_size) * evmasm::GasCosts::createDataGas(langutil::EVMVersion::osaka()) > u256(_result.gas_left);
		if (!tooLarge && !invalidPrefix && !outOfGas)
			m_depositedCodeSize += _result.output_size;
	}

	size_t& m_depositedCodeSize;
	evmone::Revision m_revision{};
	std::vector<bool> m_isCreation;
};

}

EVMTransactionDriver::EVMTransactionDriver(langutil::EVMVersion _evmVersion):
	m_revision(toRevision(_evmVersion))
{
	m_vm->add_tracer(std::make_unique<CodeDepositTracer>(m_lastDepositedCodeSize));

	m_block.gas_limit = 20000000;
	m_block.coinbase = toEvmone(util::h160("0x7878787878787878787878787878787878787878"));
	m_block.chain_id = 1; // Mainnet according to EIP-155.
	m_block.base_fee = 7; // The minimum value of basefee.
	m_block.blob_base_fee = evmone::state::uint256{1}; // The minimum value of blobbasefee.
	m_block.slot_number = 0xaaaaaaaa;
	m_block.prev_randao = (m_revision >= evmone::Revision::PARIS) ?
		toEvmone(util::h256("0xa86c2e601b6c44eb4848f7d23d9df3113fbcac42041c49cbed5000cb4f118777")) :
		intx::be::store<evmone::Bytes32>(evmone::state::uint256{200000000});

	m_gasPrice = evmone::state::uint256{3000000000};
}

void EVMTransactionDriver::newBlock()
{
	++m_block.number;
	m_block.timestamp += 15;
}

void EVMTransactionDriver::reset()
{
	m_state.accounts().clear();
}

evmone::state::TransactionReceipt EVMTransactionDriver::run(evmone::state::Transaction const& _tx)
{
	m_lastDepositedCodeSize = 0;
	m_lastRecipient = _tx.to.value_or(evmone::compute_create_address(_tx.sender, _tx.nonce));
	// Before Osaka the transaction gas is not capped (EIP-7825) and the tests may use more than fits in a block.
	int64_t blockGasLeft = m_block.gas_limit;
	if (m_revision < evmone::Revision::OSAKA)
		blockGasLeft = std::max(blockGasLeft, _tx.gas_limit);
	// Since Amsterdam the gas above the cap pays for the state growth, which has a separate block limit (EIP-8037).
	int64_t blockStateGasLeft = m_block.gas_limit;
	if (m_revision >= evmone::Revision::AMSTERDAM)
		blockStateGasLeft = std::max(blockStateGasLeft, _tx.gas_limit);
	std::variant<evmone::state::TransactionProperties, std::error_code> const properties = evmone::state::validate_transaction(
		m_state, m_block, _tx, m_revision, blockGasLeft, blockStateGasLeft, /* blob_gas_left */ 0
	);
	if (std::error_code const* error = std::get_if<std::error_code>(&properties))
		BOOST_THROW_EXCEPTION(std::runtime_error(
			"evmone::state::validate_transaction rejected the transaction: " + error->message()
		));
	evmone::state::TransactionReceipt receipt = evmone::state::transition(
		m_state, m_block, m_blockHashes, _tx, m_revision, *m_vm, *m_vmContext,
		std::get<evmone::state::TransactionProperties>(properties)
	);
	m_state.apply(receipt.state_diff);
	return receipt;
}
