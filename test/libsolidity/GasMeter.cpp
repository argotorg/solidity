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
 * @date 2015
 * Unit tests for the gas estimator.
 */

#include <test/libsolidity/SolidityExecutionFramework.h>
#include <libevmasm/Assembly.h>
#include <libevmasm/GasMeter.h>
#include <libevmasm/KnownState.h>
#include <libevmasm/PathGasMeter.h>
#include <libsolidity/ast/AST.h>
#include <libsolidity/interface/GasEstimator.h>

using namespace solidity::langutil;
using namespace solidity::evmasm;
using namespace solidity::frontend;
using namespace solidity::frontend::test;
using namespace solidity::test;

namespace solidity::frontend::test
{

class GasMeterTestFramework: public SolidityExecutionFramework
{
public:
	void compile(std::string const& _sourceCode)
	{
		m_compiler.reset();
		m_compiler.setSources({{"", "pragma solidity >=0.0;\n"
				"// SPDX-License-Identifier: GPL-3.0\n" + _sourceCode}});
		m_compiler.setOptimiserSettings(solidity::test::CommonOptions::get().optimize);
		m_compiler.setEVMVersion(m_evmVersion);
		BOOST_REQUIRE_MESSAGE(m_compiler.compile(), "Compiling contract failed");
	}

	void testCreationTimeGas(std::string const& _sourceCode, u256 const& _tolerance = u256(0))
	{
		compileAndRun(_sourceCode);
		auto state = std::make_shared<KnownState>();
		PathGasMeter meter(*m_compiler.assemblyItems(m_compiler.lastContractName()), solidity::test::CommonOptions::get().evmVersion());
		GasMeter::GasConsumption gas = meter.estimateMax(0, state);
		u256 bytecodeSize(m_compiler.runtimeObject(m_compiler.lastContractName()).bytecode.size());
		// costs for deployment
		gas += GasMeter::codeDepositGas(static_cast<uint64_t>(bytecodeSize), solidity::test::CommonOptions::get().evmVersion());
		// costs for transaction
		gas += gasForTransaction(m_compiler.object(m_compiler.lastContractName()).bytecode, true);

		BOOST_REQUIRE(!gas.isInfinite);
		BOOST_CHECK_LE(m_gasUsed, gas.value);
		BOOST_CHECK_LE(gas.value - _tolerance, m_gasUsed);
	}

	/// Compares the gas computed by PathGasMeter for the given signature (but unknown arguments)
	/// against the actual gas usage computed by the VM on the given set of argument variants.
	void testRunTimeGas(std::string const& _sig, std::vector<bytes> _argumentVariants, u256 const& _tolerance = u256(0))
	{
		u256 gasUsed = 0;
		GasMeter::GasConsumption gas;
		util::FixedHash<4> hash = util::selectorFromSignatureH32(_sig);
		for (bytes const& arguments: _argumentVariants)
		{
			sendMessage(hash.asBytes(), arguments, false, 0);
			BOOST_CHECK(m_transactionSuccessful);
			gasUsed = std::max(gasUsed, m_gasUsed);
			gas = std::max(gas, gasForTransaction(hash.asBytes() + arguments, false));
		}

		gas += GasEstimator(solidity::test::CommonOptions::get().evmVersion()).functionalEstimation(
			*m_compiler.runtimeAssemblyItems(m_compiler.lastContractName()),
			_sig
		);
		for (bytes const& arguments: _argumentVariants)
			gas = std::max(gas, calldataFloor(hash.asBytes() + arguments));
		BOOST_REQUIRE(!gas.isInfinite);
		BOOST_CHECK_LE(m_gasUsed, gas.value);
		BOOST_CHECK_LE(gas.value - _tolerance, m_gasUsed);
	}

	/// @returns the cost of a transaction without value, excluding its data.
	static u256 transactionBaseGas(bool _isCreation)
	{
		auto evmVersion = solidity::test::CommonOptions::get().evmVersion();
		if (evmVersion < EVMVersion::amsterdam())
			return _isCreation ? GasCosts::txCreateGas : GasCosts::txGas;
		// EIP-2780: TX_BASE_COST and the access to the recipient or the creation of the contract.
		return 12000 + (_isCreation ? GasCosts::createGas(evmVersion) : GasCosts::coldAccountAccessCost(evmVersion));
	}

	/// @returns the least gas a call with the given data can use (EIP-7623).
	static GasMeter::GasConsumption calldataFloor(bytes const& _data)
	{
		auto evmVersion = solidity::test::CommonOptions::get().evmVersion();
		if (evmVersion < EVMVersion::prague())
			return u256(0);
		// EIP-7976: zero and non-zero bytes have the same cost.
		if (evmVersion >= EVMVersion::amsterdam())
			return transactionBaseGas(false) + 64 * u256(_data.size());
		u256 tokens = 0;
		for (uint8_t i: _data)
			tokens += i != 0 ? 4 : 1;
		return transactionBaseGas(false) + 10 * tokens;
	}

	static GasMeter::GasConsumption gasForTransaction(bytes const& _data, bool _isCreation)
	{
		auto evmVersion = solidity::test::CommonOptions::get().evmVersion();
		GasMeter::GasConsumption gas = transactionBaseGas(_isCreation);
		for (auto i: _data)
			gas += i != 0 ? GasCosts::txDataNonZeroGas(evmVersion) : GasCosts::txDataZeroGas;
		// EIP-3860: init code costs 2 gas per word since Shanghai.
		if (_isCreation && evmVersion >= EVMVersion::shanghai())
			gas += u256(2) * ((_data.size() + 31) / 32);
		return gas;
	}
};

BOOST_FIXTURE_TEST_SUITE(GasMeterTests, GasMeterTestFramework)

BOOST_AUTO_TEST_CASE(simple_contract)
{
	// Tests a simple "deploy contract" code without constructor. The actual contract is not relevant.
	char const* sourceCode = R"(
		contract test {
			bytes32 public shaValue;
			function f(uint a) public {
				shaValue = keccak256(abi.encodePacked(a));
			}
		}
	)";
	testCreationTimeGas(sourceCode);
}

BOOST_AUTO_TEST_CASE(store_keccak256)
{
	char const* sourceCode = R"(
		contract test {
			bytes32 public shaValue;
			constructor() {
				shaValue = keccak256(abi.encodePacked(address(this)));
			}
		}
	)";
	testCreationTimeGas(sourceCode);
}

BOOST_AUTO_TEST_CASE(updating_store)
{
	char const* sourceCode = R"(
		contract test {
			uint data;
			uint data2;
			constructor() {
				data = 1;
				data = 2;
				data2 = 0;
			}
		}
	)";
	// GasMeter always assumes that the slot is cold and that its value changes. Since Amsterdam (EIP-8038),
	// this overestimates the second write to data by 12000 and the write to data2 by 10000.
	testCreationTimeGas(sourceCode, m_evmVersion < EVMVersion::amsterdam() ? u256(9600) : u256(22000));
}

BOOST_AUTO_TEST_CASE(branches)
{
	char const* sourceCode = R"(
		contract test {
			uint data;
			uint data2;
			function f(uint x) public {
				if (x > 7)
					data2 = 1;
				else
					data = 1;
			}
		}
	)";
	testCreationTimeGas(sourceCode, 1);
	testRunTimeGas("f(uint256)", std::vector<bytes>{encodeArgs(2), encodeArgs(8)}, 1);
}

BOOST_AUTO_TEST_CASE(function_calls)
{
	char const* sourceCode = R"(
		contract test {
			uint data;
			uint data2;
			function f(uint x) public {
				if (x > 7)
					{ unchecked { data2 = g(x**8) + 1; } }
				else
					data = 1;
			}
			function g(uint x) internal returns (uint) {
				return data2;
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	// In f, data2 is accessed twice, so there is a reduction of 2200 to 100 in actual costs.
	// However, GasMeter always assumes cold costs.
	testRunTimeGas(
		"f(uint256)",
		std::vector<bytes>{encodeArgs(2), encodeArgs(8)},
		m_evmVersion < EVMVersion::berlin() ?
		u256(0) :
		u256(2100)
	);
}

BOOST_AUTO_TEST_CASE(multiple_external_functions)
{
	char const* sourceCode = R"(
		// The return type differs from the parameter type because PathGasMeter reports infinite gas
		// when the same ABI coder helper is entered twice on one path.
		contract test {
			uint data;
			uint data2;
			function f(uint x) public {
				if (x > 7)
					{ unchecked { data2 = g(x**8) + 1; } }
				else
					data = 1;
			}
			function g(uint x) public returns (uint128) {
				return uint128(data2);
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	// In f, data2 is accessed twice, so there is a reduction of 2200 to 100 in actual costs.
	// However, GasMeter always assumes cold costs.
	testRunTimeGas(
		"f(uint256)",
		std::vector<bytes>{encodeArgs(2), encodeArgs(8)},
		m_evmVersion < EVMVersion::berlin() ?
		u256(0) :
		u256(2100)
	);

	testRunTimeGas("g(uint256)", std::vector<bytes>{encodeArgs(2)});
}

BOOST_AUTO_TEST_CASE(exponent_size)
{
	char const* sourceCode = R"(
		// The return type differs from the parameter type because PathGasMeter reports infinite gas
		// when the same ABI coder helper is entered twice on one path.
		contract A {
			function f(uint x) public returns (uint128) {
				unchecked { return uint128(x ** 0); }
			}
			function g(uint x) public returns (uint128) {
				unchecked { return uint128(x ** 0x100); }
			}
			function h(uint x) public returns (uint128) {
				unchecked { return uint128(x ** 0x10000); }
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("f(uint256)", std::vector<bytes>{encodeArgs(2)});
	testRunTimeGas("g(uint256)", std::vector<bytes>{encodeArgs(2)});
	testRunTimeGas("h(uint256)", std::vector<bytes>{encodeArgs(2)});
}

BOOST_AUTO_TEST_CASE(balance_gas)
{
	char const* sourceCode = R"(
		contract A {
			function lookup_balance(address a) public returns (uint) {
				return a.balance;
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("lookup_balance(address)", std::vector<bytes>{encodeArgs(2), encodeArgs(100)});
}

BOOST_AUTO_TEST_CASE(extcodesize_gas)
{
	char const* sourceCode = R"(
		contract A {
			function f() public returns (uint _s) {
				assembly {
					_s := extcodesize(0x30)
				}
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("f()", std::vector<bytes>{encodeArgs()});
}

BOOST_AUTO_TEST_CASE(regular_functions_exclude_fallback)
{
	// A bug in the estimator caused the costs for a specific function
	// to always include the costs for the fallback.
	char const* sourceCode = R"(
		contract A {
			uint public x;
			fallback() external { x = 2; }
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("x()", std::vector<bytes>{encodeArgs()});
}

BOOST_AUTO_TEST_CASE(complex_control_flow)
{
	// This crashed the gas estimator previously (or took a very long time).
	// Now we do not follow branches if they start out with lower gas costs than the ones
	// we previously considered. This of course reduces accuracy.
	char const* sourceCode = R"(
		// The return type differs from the parameter type because PathGasMeter reports infinite gas
		// when the same ABI coder helper is entered twice on one path.
		contract log {
			function ln(int128 x) public pure returns (int256 result) {
				unchecked {
					int128 t = x / 256;
					int128 y = 5545177;
					x = t;
					t = x * 16; if (t <= 1000000) { x = t; y = y - 2772588; }
					t = x * 4; if (t <= 1000000) { x = t; y = y - 1386294; }
					t = x * 2; if (t <= 1000000) { x = t; y = y - 693147; }
					t = x + x / 2; if (t <= 1000000) { x = t; y = y - 405465; }
					t = x + x / 4; if (t <= 1000000) { x = t; y = y - 223144; }
					t = x + x / 8; if (t <= 1000000) { x = t; y = y - 117783; }
					t = x + x / 16; if (t <= 1000000) { x = t; y = y - 60624; }
					t = x + x / 32; if (t <= 1000000) { x = t; y = y - 30771; }
					t = x + x / 64; if (t <= 1000000) { x = t; y = y - 15504; }
					t = x + x / 128; if (t <= 1000000) { x = t; y = y - 7782; }
					t = x + x / 256; if (t <= 1000000) { x = t; y = y - 3898; }
					t = x + x / 512; if (t <= 1000000) { x = t; y = y - 1951; }
					t = x + x / 1024; if (t <= 1000000) { x = t; y = y - 976; }
					t = x + x / 2048; if (t <= 1000000) { x = t; y = y - 488; }
					t = x + x / 4096; if (t <= 1000000) { x = t; y = y - 244; }
					t = x + x / 8192; if (t <= 1000000) { x = t; y = y - 122; }
					t = x + x / 16384; if (t <= 1000000) { x = t; y = y - 61; }
					t = x + x / 32768; if (t <= 1000000) { x = t; y = y - 31; }
					t = x + x / 65536; if (t <= 1000000) { y = y - 15; }
					return y;
				}
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	// max gas is used for small x
	testRunTimeGas("ln(int128)", std::vector<bytes>{encodeArgs(0), encodeArgs(10), encodeArgs(105), encodeArgs(30000)});
}

BOOST_AUTO_TEST_CASE(
	mcopy_memory_expansion_gas,
	*boost::unit_test::precondition(minEVMVersionCheck(EVMVersion::cancun()))
)
{
	char const* sourceCode = R"(
		contract C {
			function no_expansion() public {
				assembly {
					mstore(0xffe0, 1) // expand memory before using mcopy
					mcopy(0, 0xffff, 1)
					return(0, 1)
				}
			}

			function expansion_on_write() public {
				assembly {
					mcopy(0xffff, 0, 1)
					return(0xffff, 1)
				}
			}

			function expansion_on_read() public {
				assembly {
					mcopy(0, 0xffff, 1)
					return(0, 1)
				}
			}

			function expansion_on_read_write() public {
				assembly {
					mcopy(0xffff, 0xffff, 1)
					return(0, 1)
				}
			}

			function expansion_on_zero_size() public {
				assembly {
					mcopy(0xffff, 0xffff, 0)
					return(0, 1)
				}
			}

			function expansion_on_0_0_0() public {
				assembly {
					mcopy(0, 0, 0)
					return(0, 1)
				}
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("no_expansion()", {encodeArgs()});
	testRunTimeGas("expansion_on_write()", {encodeArgs()});
	testRunTimeGas("expansion_on_read()", {encodeArgs()});
	testRunTimeGas("expansion_on_read_write()", {encodeArgs()});
	testRunTimeGas("expansion_on_zero_size()", {encodeArgs()});
	testRunTimeGas("expansion_on_0_0_0()", {encodeArgs()});
}

BOOST_AUTO_TEST_CASE(
	mcopy_word_gas,
	*boost::unit_test::precondition(minEVMVersionCheck(EVMVersion::cancun()))
)
{
	char const* sourceCode = R"(
		contract C {
			function no_overlap() public {
				assembly {
					mstore(0xffe0, 1) // expand memory before using mcopy
					mcopy(0x4000, 0x2000, 0x2000)
					return(0, 0x10000)
				}
			}

			function overlap_right() public {
				assembly {
					mstore(0xffe0, 1) // expand memory before using mcopy
					mcopy(0x3000, 0x2000, 0x2000)
					return(0, 0x10000)
				}
			}

			function overlap_left() public {
				assembly {
					mstore(0xffe0, 1) // expand memory before using mcopy
					mcopy(0x1000, 0x2000, 0x2000)
					return(0, 0x10000)
				}
			}

			function overlap_full() public {
				assembly {
					mstore(0xffe0, 1) // expand memory before using mcopy
					mcopy(0x2000, 0x2000, 0x2000)
					return(0, 0x10000)
				}
			}
		}
	)";
	testCreationTimeGas(sourceCode);
	testRunTimeGas("no_overlap()", {encodeArgs()});
	testRunTimeGas("overlap_right()", {encodeArgs()});
	testRunTimeGas("overlap_left()", {encodeArgs()});
	testRunTimeGas("overlap_full()", {encodeArgs()});
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_FIXTURE_TEST_SUITE(
	StateAccessGasMeterTests,
	GasMeterTestFramework,
	*boost::unit_test::precondition(minEVMVersionCheck(EVMVersion::amsterdam()))
)

BOOST_AUTO_TEST_CASE(single_instructions)
{
	// Compares the estimated cost of single instructions with the cost charged by the VM.
	// The execution gas (EIP-8038) is measured using GAS, which does not include the state gas (EIP-8037),
	// because the transaction gas above the EIP-7825 cap covers it. The state gas is taken from the receipt.
	auto const check = [&](
		Instruction _instruction,
		std::vector<u256> const& _arguments,
		u256 const& _stateGas = 0,
		u256 const& _returnedGas = 0
	)
	{
		// The first argument is on the top of the stack.
		AssemblyItems items;
		for (auto argument = _arguments.rbegin(); argument != _arguments.rend(); ++argument)
			items.emplace_back(*argument);
		items.emplace_back(_instruction);
		if (instructionInfo(_instruction, m_evmVersion).ret > 0)
			items.emplace_back(Instruction::POP);
		items.emplace_back(Instruction::GAS);

		evmasm::GasMeter meter(std::make_shared<KnownState>(), m_evmVersion);
		GasMeter::GasConsumption estimate;
		for (AssemblyItem const& item: items)
			estimate += meter.estimateMax(item, false /* _includeExternalCosts */);

		// Run it as init code that returns the measured gas as the deployed code.
		Assembly assembly{m_evmVersion, true, {}};
		assembly.append(Instruction::GAS);
		for (AssemblyItem const& item: items)
			assembly.append(item);
		for (AssemblyItem const& item: AssemblyItems{
			Instruction::SWAP1, Instruction::SUB, u256(0), Instruction::MSTORE, u256(32), u256(0), Instruction::RETURN
		})
			assembly.append(item);
		sendMessage(assembly.assemble().bytecode, {}, true /* _isCreation */, 1 /* _value */);

		BOOST_TEST_CONTEXT(instructionInfo(_instruction, m_evmVersion).name)
		{
			BOOST_REQUIRE(m_transactionSuccessful);
			BOOST_REQUIRE_EQUAL(m_output.size(), 32);
			BOOST_REQUIRE(!estimate.isInfinite);
			BOOST_CHECK_EQUAL(estimate.value - _stateGas - _returnedGas, fromBigEndian<u256>(m_output));
			// The transaction itself creates an account and deploys the output as its code.
			u256 const deploymentStateGas =
				GasCosts::callNewAccountGas(m_evmVersion) +
				m_output.size() * GasCosts::createDataGas(m_evmVersion);
			BOOST_CHECK_EQUAL(u256(m_lastStateReceipt.state_gas_used) - deploymentStateGas, _stateGas);
		}
	};

	u256 const newAccount = 0x123456;
	u256 const newAccountGas = GasCosts::callNewAccountGas(m_evmVersion);

	check(Instruction::SLOAD, {0});
	check(Instruction::SSTORE, {0, 1}, GasCosts::sstoreSetGas(m_evmVersion));

	check(Instruction::BALANCE, {newAccount});
	check(Instruction::EXTCODEHASH, {newAccount});
	check(Instruction::EXTCODESIZE, {newAccount});
	check(Instruction::EXTCODECOPY, {newAccount, 0, 0, 0});

	check(Instruction::STATICCALL, {0, newAccount, 0, 0, 0, 0});
	check(Instruction::DELEGATECALL, {0, newAccount, 0, 0, 0, 0});
	check(Instruction::CALLCODE, {0, newAccount, 0, 0, 0, 0, 0});
	check(Instruction::CALL, {0, newAccount, 0, 0, 0, 0, 0});
	// The called account has no code, so the whole stipend is returned.
	check(Instruction::CALLCODE, {0, newAccount, 1, 0, 0, 0, 0}, 0, GasCosts::callStipend);
	check(Instruction::CALL, {0, newAccount, 1, 0, 0, 0, 0}, newAccountGas, GasCosts::callStipend);

	check(Instruction::CREATE, {0, 0, 0}, newAccountGas);
	check(Instruction::CREATE2, {0, 0, 0, 0}, newAccountGas);
}

BOOST_AUTO_TEST_SUITE_END()

}
