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
/** Solidity members for the frame transaction and transaction trace instructions. */

#include <libsolidity/ast/Types.h>

#include <libsolidity/ast/AST.h>
#include <libsolidity/ast/ASTUtils.h>

#include <libevmasm/FrameTransactionParams.h>
#include <libevmasm/Instruction.h>

#include <libsolutil/UnorderedContainers.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace solidity;
using namespace solidity::frontend;

std::vector<MagicType::TransactionMember> const& MagicType::transactionMembers()
{
	using namespace evmasm;
	// Keep the members in selector order within each proposal.
	static std::vector<TransactionMember> const members = []
	{
		std::vector<TransactionMember> result;
		auto value = [&](
			std::string _name,
			std::string _type,
			Instruction _instruction,
			unsigned _parameter
		)
		{
			result.push_back(TransactionMember{
				std::move(_name),
				std::nullopt,
				{},
				std::move(_type),
				StateMutability::View,
				_instruction,
				_parameter
			});
		};
		auto txValue = [&](std::string _name, std::string _type, TxParam _parameter)
		{
			value(
				std::move(_name),
				std::move(_type),
				Instruction::TXPARAM,
				static_cast<unsigned>(_parameter)
			);
		};
		auto function = [&](
			std::string _name,
			FunctionType::Kind _kind,
			std::vector<std::string> _parameterTypes,
			std::string _resultType,
			StateMutability _mutability,
			Instruction _instruction,
			u256 _parameter = 0
		)
		{
			result.push_back(TransactionMember{
				std::move(_name),
				_kind,
				std::move(_parameterTypes),
				std::move(_resultType),
				_mutability,
				_instruction,
				std::move(_parameter)
			});
		};
		auto frameParam = [&](std::string _name, std::string _type, FrameParam _parameter)
		{
			function(
				std::move(_name),
				FunctionType::Kind::TxFrameParam,
				{"uint256"},
				std::move(_type),
				StateMutability::View,
				Instruction::FRAMEPARAM,
				static_cast<unsigned>(_parameter)
			);
		};

		txValue("txtype", "uint256", TxParam::Type);
		txValue("nonce", "uint256", TxParam::Nonce);
		txValue("sender", "address", TxParam::Sender);
		txValue("maxpriorityfee", "uint256", TxParam::MaxPriorityFee);
		txValue("maxfee", "uint256", TxParam::MaxFee);
		txValue("blobcount", "uint256", TxParam::BlobCount);
		txValue("sighash", "bytes32", TxParam::SigHash);
		txValue("framecount", "uint256", TxParam::FrameCount);
		txValue("frameindex", "uint256", TxParam::FrameIndex);
		txValue("stategasleft", "uint256", TxParam::StateGasLeft);

		frameParam("frametarget", "address", FrameParam::Target);
		frameParam("framegaslimit", "uint256", FrameParam::GasLimit);
		frameParam("framemode", "uint256", FrameParam::Mode);
		frameParam("frameflags", "uint256", FrameParam::Flags);
		frameParam("framedatalength", "uint256", FrameParam::DataLength);
		frameParam("framestatus", "uint256", FrameParam::Status);
		frameParam("framescope", "uint256", FrameParam::Scope);
		frameParam("frameatomic", "bool", FrameParam::Atomic);
		frameParam("framevalue", "uint256", FrameParam::Value);
		frameParam("framestategaslimit", "uint256", FrameParam::StateGasLimit);
		frameParam("framegasused", "uint256", FrameParam::GasUsed);
		frameParam("framestategasused", "uint256", FrameParam::StateGasUsed);

		function(
			"framedataword",
			FunctionType::Kind::TxFrameDataWord,
			{"uint256", "uint256"},
			"bytes32",
			StateMutability::View,
			Instruction::FRAMEDATALOAD
		);
		function(
			"framedata",
			FunctionType::Kind::TxFrameData,
			{"uint256"},
			"bytes memory",
			StateMutability::View,
			Instruction::FRAMEDATACOPY
		);
		function(
			"hasclaim",
			FunctionType::Kind::TxHasClaim,
			{"address", "bytes32", "bytes32"},
			"bool",
			StateMutability::View,
			Instruction::HASCLAIM
		);
		function(
			"approve",
			FunctionType::Kind::TxApprove,
			{"uint256"},
			"",
			StateMutability::NonPayable,
			Instruction::APPROVE
		);
		function(
			"approve",
			FunctionType::Kind::TxApprove,
			{"uint256", "bytes memory"},
			"",
			StateMutability::NonPayable,
			Instruction::APPROVE
		);

		// The transaction trace (EIP-7906) uses index zero for selectors without a list.
		auto traceValue = [&](std::string _name, std::string _type, TxTraceParam _parameter)
		{
			value(
				std::move(_name),
				std::move(_type),
				Instruction::TXTRACE,
				static_cast<unsigned>(_parameter)
			);
		};
		auto trace = [&](std::string _name, std::string _type, TxTraceParam _parameter)
		{
			function(
				std::move(_name),
				FunctionType::Kind::TxTrace,
				{"uint256"},
				std::move(_type),
				StateMutability::View,
				Instruction::TXTRACE,
				static_cast<unsigned>(_parameter)
			);
		};
		traceValue("balancechanges", "uint256", TxTraceParam::BalanceChanges);
		traceValue("slotchanges", "uint256", TxTraceParam::SlotChanges);
		traceValue("codechanges", "uint256", TxTraceParam::CodeChanges);
		traceValue("noncechanges", "uint256", TxTraceParam::NonceChanges);
		trace("balanceaddress", "address", TxTraceParam::BalanceAddress);
		trace("balancebefore", "uint256", TxTraceParam::BalanceBefore);
		trace("balanceafter", "uint256", TxTraceParam::BalanceAfter);
		trace("slotaddress", "address", TxTraceParam::SlotAddress);
		trace("slotbefore", "bytes32", TxTraceParam::SlotBefore);
		trace("slotafter", "bytes32", TxTraceParam::SlotAfter);
		trace("slotkey", "bytes32", TxTraceParam::SlotKey);
		trace("codeaddress", "address", TxTraceParam::CodeAddress);
		trace("codebefore", "bytes32", TxTraceParam::CodeBefore);
		trace("codeafter", "bytes32", TxTraceParam::CodeAfter);
		trace("nonceaddress", "address", TxTraceParam::NonceAddress);
		trace("noncebefore", "uint256", TxTraceParam::NonceBefore);
		trace("nonceafter", "uint256", TxTraceParam::NonceAfter);
		traceValue("eventcount", "uint256", TxTraceParam::EventCount);
		trace("eventaddress", "address", TxTraceParam::EventAddress);
		trace("eventtopiccount", "uint256", TxTraceParam::EventTopicCount);
		trace("eventtopic0", "bytes32", TxTraceParam::EventTopic0);
		trace("eventtopic1", "bytes32", TxTraceParam::EventTopic1);
		trace("eventtopic2", "bytes32", TxTraceParam::EventTopic2);
		trace("eventtopic3", "bytes32", TxTraceParam::EventTopic3);
		trace("eventdatalength", "uint256", TxTraceParam::EventDataLength);
		traceValue("gasprecharge", "uint256", TxTraceParam::GasPrecharge);
		traceValue("gaspayer", "address", TxTraceParam::GasPayer);
		function(
			"eventdata",
			FunctionType::Kind::TxEventData,
			{"uint256"},
			"bytes memory",
			StateMutability::View,
			Instruction::EVENTDATACOPY
		);
		return result;
	}();
	return members;
}

MagicType::TransactionMember const* MagicType::transactionMember(std::string const& _name)
{
	static util::unordered_flat_map<std::string_view, TransactionMember const*> const byName = []
	{
		util::unordered_flat_map<std::string_view, TransactionMember const*> result;
		for (TransactionMember const& member: transactionMembers())
			result.try_emplace(member.name, &member);
		return result;
	}();
	auto const member = byName.find(_name);
	return member == byName.end() ? nullptr : member->second;
}

MagicType::TransactionMember const& MagicType::calledTransactionMember(FunctionCall const& _call)
{
	auto const* memberAccess =
		dynamic_cast<MemberAccess const*>(resolveOuterUnaryTuples(&_call.expression()));
	solAssert(memberAccess, "");
	auto const* magicType =
		dynamic_cast<MagicType const*>(memberAccess->expression().annotation().type);
	solAssert(magicType && magicType->kind() == Kind::Transaction, "");
	TransactionMember const* member = transactionMember(memberAccess->memberName());
	solAssert(member, "");
	return *member;
}
