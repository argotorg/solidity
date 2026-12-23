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
 * @author Christian <c@ethdev.com>
 * @date 2016
 * Framework for executing contracts and testing them using RPC.
 */

#include <test/ExecutionFramework.h>

#include <test/libsolidity/util/SoltestTypes.h>

#include <test/state/system_contracts.hpp>

#include <libevmasm/GasMeter.h>

#include <libsolutil/CommonIO.h>

#include <liblangutil/Exceptions.h>

#include <boost/test/framework.hpp>
#include <boost/algorithm/string/replace.hpp>
#include <range/v3/range.hpp>
#include <range/v3/view/transform.hpp>

#include <cstdlib>
#include <limits>

using namespace solidity;
using namespace solidity::util;
using namespace solidity::test;
using namespace solidity::frontend::test;

ExecutionFramework::ExecutionFramework():
	ExecutionFramework(solidity::test::CommonOptions::get().evmVersion())
{
}

ExecutionFramework::ExecutionFramework(langutil::EVMVersion _evmVersion):
	m_evmVersion(_evmVersion),
	m_optimiserSettings(solidity::frontend::OptimiserSettings::minimal()),
	m_showMessages(solidity::test::CommonOptions::get().showMessages)
{
	if (solidity::test::CommonOptions::get().optimize)
		m_optimiserSettings = solidity::frontend::OptimiserSettings::standard();
	selectVM();
}

void ExecutionFramework::selectVM()
{
	m_stateDriver = std::make_unique<EVMTransactionDriver>(m_evmVersion);
	reset();
}

void ExecutionFramework::reset()
{
	m_stateDriver->reset();
	for (size_t i = 0; i < 10; i++)
	{
		EVMAccount& account = m_stateDriver->state().accounts()[toEvmone(this->account(i))];
		account.balance = toEvmoneUint256(u256(1) << 100);
		// Nonce 1 keeps the addresses of the created contracts as the tests expect.
		account.nonce = 1;
	}
	// Precompiles exist as accounts on Mainnet, because 1 wei was sent to each of them. Without
	// a balance they would be empty accounts, i.e. nonexistent (EIP-161).
	for (unsigned precompile = 1; precompile <= 8; ++precompile)
		m_stateDriver->state().accounts()[toEvmone(h160(precompile))].balance = 1;
}

std::pair<bool, std::string> ExecutionFramework::compareAndCreateMessage(
	bytes const& _result,
	bytes const& _expectation
)
{
	if (_result == _expectation)
		return std::make_pair(true, std::string{});
	std::string message =
			"Invalid encoded data\n"
			"   Result                                                           Expectation\n";
	auto resultHex = boost::replace_all_copy(util::toHex(_result), "0", ".");
	auto expectedHex = boost::replace_all_copy(util::toHex(_expectation), "0", ".");
	for (size_t i = 0; i < std::max(resultHex.size(), expectedHex.size()); i += 0x40)
	{
		std::string result{i >= resultHex.size() ? std::string{} : resultHex.substr(i, 0x40)};
		std::string expected{i > expectedHex.size() ? std::string{} : expectedHex.substr(i, 0x40)};
		message +=
			(result == expected ? "   " : " X ") +
			result +
			std::string(0x41 - result.size(), ' ') +
			expected +
			"\n";
	}
	return make_pair(false, message);
}

bytes ExecutionFramework::panicData(util::PanicCode _code)
{
	return toCompactBigEndian(selectorFromSignatureU32("Panic(uint256)"), 4) + encode(u256(static_cast<unsigned>(_code)));
}

u256 ExecutionFramework::gasLimit() const
{
	return u256(m_stateDriver->blockInfo().gas_limit);
}

u256 ExecutionFramework::gasPrice() const
{
	// here and below we use "return u256{....}" instead of just "return {....}"
	// to please MSVC and avoid unexpected
	// warning C4927 : illegal conversion; more than one user - defined conversion has been implicitly applied
	return fromEvmoneUint256(m_stateDriver->gasPrice());
}

u256 ExecutionFramework::blockHash(u256 const& _number) const
{
	int64_t const number = static_cast<int64_t>(_number & std::numeric_limits<uint64_t>::max());
	return u256{fromEvmone(EVMBlockHashes{}.get_block_hash(number))};
}

u256 ExecutionFramework::blockNumber() const
{
	return u256(m_stateDriver->blockInfo().number);
}

u256 ExecutionFramework::transactionGasLimit() const
{
	// Osaka caps the transaction gas at MAX_TX_GAS_LIMIT (EIP-7825). Since Amsterdam the gas above
	// the cap is allowed, but it can only be spent on state growth (EIP-8037).
	if (m_evmVersion == langutil::EVMVersion::osaka())
		return std::min(InitialGas, u256(evmone::state::MAX_TX_GAS_LIMIT));
	return InitialGas;
}

evmone::state::Transaction ExecutionFramework::buildStateTransaction(
	std::optional<evmone::Address> const& _to,
	bytes const& _data,
	u256 const& _value
) const
{
	evmone::state::Transaction tx;
	tx.sender = toEvmone(m_sender);
	tx.to = _to;
	tx.data = evmone::state::bytes(_data.begin(), _data.end());
	tx.value = toEvmoneUint256(_value);
	tx.gas_limit = transactionGasLimit().convert_to<int64_t>();
	tx.max_gas_price = m_stateDriver->gasPrice();
	tx.max_priority_gas_price = m_stateDriver->gasPrice();
	tx.chain_id = m_stateDriver->blockInfo().chain_id;
	// Not a blob transaction, because these cannot create contracts. BLOBHASH works regardless of the type.
	tx.blob_hashes = {
		evmone::Hash{toEvmone(h256("0x0100000000000000000000000000000000000000000000000000000000000001"))},
		evmone::Hash{toEvmone(h256("0x0100000000000000000000000000000000000000000000000000000000000002"))}
	};
	if (std::optional<EVMState::Account> const account = m_stateDriver->state().get_account(tx.sender))
		tx.nonce = account->nonce;
	return tx;
}

evmone::state::TransactionReceipt ExecutionFramework::runFreeOfCharge(evmone::state::Transaction const& _tx)
{
	// The whole gas limit is deducted upfront, so during the execution the balance is as if gas was free.
	m_stateDriver->state().accounts()[_tx.sender].balance += _tx.gas_limit * _tx.max_gas_price;
	evmone::state::TransactionReceipt receipt = m_stateDriver->run(_tx);
	m_stateDriver->state().accounts()[_tx.sender].balance -= (_tx.gas_limit - receipt.gas_used) * _tx.max_gas_price;
	return receipt;
}

void ExecutionFramework::sendMessage(bytes const& _bytecode, bytes const& _arguments, bool _isCreation, u256 const& _value)
{
	m_stateDriver->newBlock();

	auto const data = _bytecode + _arguments;

	if (m_showMessages)
	{
		if (_isCreation)
			std::cout << "CREATE " << m_sender.hex() << ":" << std::endl;
		else
			std::cout << "CALL   " << m_sender.hex() << " -> " << m_contractAddress.hex() << ":" << std::endl;
		if (_value > 0)
			std::cout << " value: " << _value << std::endl;
		std::cout << " in:      " << util::toHex(data) << std::endl;
	}

	evmone::state::Transaction const tx = buildStateTransaction(
		_isCreation ? std::nullopt : std::optional<evmone::Address>(toEvmone(m_contractAddress)),
		data,
		_value
	);

	m_lastStateReceipt = runFreeOfCharge(tx);
	// Since Amsterdam every Ether transfer emits a log (EIP-7708). It does not come from the tested
	// contract and the expectations are shared by all EVM versions.
	std::erase_if(m_lastStateReceipt.logs, [](evmone::state::Log const& _log) {
		return _log.addr == evmone::state::SYSTEM_ADDRESS;
	});

	if (_isCreation)
	{
		m_contractAddress = fromEvmone(m_stateDriver->lastRecipient());
		// A successful creation's output is the deployed code, as the tests expect; the receipt
		// has no output on success, so read the code from the state.
		if (m_lastStateReceipt.status == EVMC_SUCCESS)
		{
			evmone::state::bytes const code = m_stateDriver->state().get_account_code(m_stateDriver->lastRecipient());
			m_output = bytes(code.begin(), code.end());
		}
		else
			m_output = bytes(m_lastStateReceipt.output.begin(), m_lastStateReceipt.output.end());
	}
	else
		m_output = bytes(m_lastStateReceipt.output.begin(), m_lastStateReceipt.output.end());

	// The receipt's gas_used is net of the refund and floored at the EIP-7623 minimum.
	m_gasUsed = u256(m_lastStateReceipt.gas_used);
	m_gasUsedForCodeDeposit = u256(m_stateDriver->lastDepositedCodeSize()) * evmasm::GasCosts::createDataGas(m_evmVersion);
	m_transactionSuccessful = (m_lastStateReceipt.status == EVMC_SUCCESS);

	if (m_showMessages)
	{
		std::cout << " out:                       " << util::toHex(m_output) << std::endl;
		std::cout << " result:                    " << static_cast<size_t>(m_lastStateReceipt.status) << std::endl;
		std::cout << " gas used:                  " << m_gasUsed.str() << std::endl;
		std::cout << "     code deposits only:    " << m_gasUsedForCodeDeposit.str() << std::endl;
	}
}

void ExecutionFramework::sendEther(h160 const& _addr, u256 const& _amount)
{
	m_stateDriver->newBlock();
	if (m_showMessages)
	{
		std::cout << "SEND_ETHER   " << m_sender.hex() << " -> " << _addr.hex() << ":" << std::endl;
		if (_amount > 0)
			std::cout << " value: " << _amount << std::endl;
	}
	evmone::state::Transaction const tx = buildStateTransaction(toEvmone(_addr), bytes(), _amount);
	runFreeOfCharge(tx);
}

size_t ExecutionFramework::currentTimestamp()
{
	return static_cast<size_t>(m_stateDriver->blockInfo().timestamp);
}

size_t ExecutionFramework::blockTimestamp(u256 _block)
{
	if (_block > blockNumber())
		return 0;
	else
		return static_cast<size_t>((currentTimestamp() / blockNumber()) * _block);
}

h160 ExecutionFramework::account(size_t _idx)
{
	return h160(h256(u256{"0x1212121212121212121212121212120000000012"} + _idx * 0x1000), h160::AlignRight);
}

bool ExecutionFramework::addressHasCode(h160 const& _addr) const
{
	return !m_stateDriver->state().get_account_code(toEvmone(_addr)).empty();
}

size_t ExecutionFramework::numLogs() const
{
	return m_lastStateReceipt.logs.size();
}

size_t ExecutionFramework::numLogTopics(size_t _logIdx) const
{
	return m_lastStateReceipt.logs.at(_logIdx).topics.size();
}

h256 ExecutionFramework::logTopic(size_t _logIdx, size_t _topicIdx) const
{
	return fromEvmone(m_lastStateReceipt.logs.at(_logIdx).topics.at(_topicIdx));
}

h160 ExecutionFramework::logAddress(size_t _logIdx) const
{
	return fromEvmone(m_lastStateReceipt.logs.at(_logIdx).addr);
}

bytes ExecutionFramework::logData(size_t _logIdx) const
{
	// TODO: Return a copy of log data, because this is expected from REQUIRE_LOG_DATA(),
	//       but reference type like string_view would be preferable.
	evmone::state::bytes const& data = m_lastStateReceipt.logs.at(_logIdx).data;
	return {data.begin(), data.end()};
}

u256 ExecutionFramework::balanceAt(h160 const& _addr) const
{
	EVMState::Accounts const& accounts = m_stateDriver->state().accounts();
	EVMState::Accounts::const_iterator const it = accounts.find(toEvmone(_addr));
	return it == accounts.end() ? u256(0) : fromEvmoneUint256(it->second.balance);
}

bool ExecutionFramework::storageEmpty(h160 const& _addr) const
{
	EVMState::Accounts const& accounts = m_stateDriver->state().accounts();
	EVMState::Accounts::const_iterator const it = accounts.find(toEvmone(_addr));
	return it == accounts.end() || it->second.storage.empty();
}

std::vector<solidity::frontend::test::LogRecord> ExecutionFramework::recordedLogs() const
{
	std::vector<LogRecord> logs;
	for (evmone::state::Log const& log: m_lastStateReceipt.logs)
		logs.emplace_back(
			fromEvmone(log.addr),
			bytes{log.data.begin(), log.data.end()},
			log.topics | ranges::views::transform([](evmone::Bytes32 const& _bytes) { return fromEvmone(_bytes); }) | ranges::to<std::vector>
		);
	return logs;
}
