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
 * Tests running transactions directly with EVMTransactionDriver.
 */

#include <test/libsolidity/SolidityExecutionFramework.h>

#include <test/EVMState.h>
#include <test/EVMTransactionDriver.h>

#include <libsolutil/FunctionSelector.h>
#include <libsolutil/Numeric.h>

#include <boost/test/unit_test.hpp>

using namespace solidity;
using namespace solidity::util;
using namespace solidity::test;

namespace solidity::frontend::test
{

BOOST_FIXTURE_TEST_SUITE(EVMTransactionDriverTest, SolidityExecutionFramework)

BOOST_AUTO_TEST_CASE(deploy_and_call_a_getter)
{
	bytes const bytecode = compileContract(R"(
		contract Getter {
			uint256 private storedValue;
			constructor() {
				storedValue = 42;
			}
			function get() public view returns (uint256) {
				return storedValue;
			}
		}
	)");
	BOOST_REQUIRE(!bytecode.empty());

	EVMTransactionDriver driver(m_evmVersion);
	BOOST_REQUIRE(driver.state().accounts().empty());

	evmone::Address const sender = toEvmone(account(0));
	driver.state().accounts()[sender].balance = toEvmoneUint256(u256(1) << 100);
	driver.state().accounts()[sender].nonce = 1;

	evmone::state::Transaction creation;
	creation.sender = sender;
	creation.data = evmone::state::bytes(bytecode.begin(), bytecode.end());
	creation.gas_limit = static_cast<int64_t>(evmone::state::MAX_TX_GAS_LIMIT);
	creation.max_gas_price = driver.gasPrice();
	creation.max_priority_gas_price = driver.gasPrice();
	creation.nonce = driver.state().accounts().at(sender).nonce;

	driver.newBlock();
	evmone::state::TransactionReceipt const creationReceipt = driver.run(creation);
	BOOST_REQUIRE(creationReceipt.status == EVMC_SUCCESS);

	evmone::Address const contractAddress = driver.lastRecipient();
	BOOST_REQUIRE(!driver.state().get_account_code(contractAddress).empty());

	bytes const selector = selectorFromSignatureH32("get()").asBytes();

	evmone::state::Transaction call;
	call.sender = sender;
	call.to = contractAddress;
	call.data = evmone::state::bytes(selector.begin(), selector.end());
	call.gas_limit = static_cast<int64_t>(evmone::state::MAX_TX_GAS_LIMIT);
	call.max_gas_price = driver.gasPrice();
	call.max_priority_gas_price = driver.gasPrice();
	call.nonce = driver.state().accounts().at(sender).nonce;

	driver.newBlock();
	evmone::state::TransactionReceipt const callReceipt = driver.run(call);
	BOOST_REQUIRE(callReceipt.status == EVMC_SUCCESS);
	BOOST_CHECK_EQUAL(util::toHex(bytes(callReceipt.output.begin(), callReceipt.output.end())), util::toHex(toBigEndian(u256(42))));
}

BOOST_AUTO_TEST_CASE(create_that_reverts)
{
	bytes const bytecode = compileContract(R"(
		contract Reverter {
			constructor() {
				revert("nope");
			}
		}
	)");
	BOOST_REQUIRE(!bytecode.empty());

	EVMTransactionDriver driver(m_evmVersion);

	evmone::Address const sender = toEvmone(account(0));
	driver.state().accounts()[sender].balance = toEvmoneUint256(u256(1) << 100);
	driver.state().accounts()[sender].nonce = 1;

	evmone::state::Transaction creation;
	creation.sender = sender;
	creation.data = evmone::state::bytes(bytecode.begin(), bytecode.end());
	creation.gas_limit = static_cast<int64_t>(evmone::state::MAX_TX_GAS_LIMIT);
	creation.max_gas_price = driver.gasPrice();
	creation.max_priority_gas_price = driver.gasPrice();
	creation.nonce = driver.state().accounts().at(sender).nonce;

	driver.newBlock();
	evmone::state::TransactionReceipt const receipt = driver.run(creation);
	BOOST_CHECK(receipt.status == EVMC_REVERT);

	evmone::Address const contractAddress = driver.lastRecipient();
	BOOST_CHECK(driver.state().get_account_code(contractAddress).empty());
	BOOST_CHECK(!bytes(receipt.output.begin(), receipt.output.end()).empty()); // The ABI-encoded Error(string) revert reason.
}

BOOST_AUTO_TEST_SUITE_END()

}
