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
 * Structurally mirrors the standard-JSON output contract (the compiler's only JSON
 * I/O format, referred to simply as "JSON" below) in native C++ types, modeling
 * the subset of artifacts consumed by in-repo consumers. The JSON mapping is confined
 * to CompilerOutputJSON.h. The JSON contract is documented in the compiler's JSON I/O
 * description:
 * https://docs.soliditylang.org/en/latest/using-the-compiler.html#compiler-input-and-output-json-description
 */

#pragma once

#include <liblangutil/Exceptions.h>
#include <liblangutil/SourceLocation.h>

#include <libsolutil/CommonData.h>
#include <libsolutil/FixedHash.h>
#include <libsolutil/JSON.h>
#include <libsolutil/TypedString.h>

#include <libsolidity/ast/ASTEnums.h>

#include <range/v3/algorithm.hpp>
#include <range/v3/view/filter.hpp>
#include <range/v3/view/join.hpp>
#include <range/v3/view/map.hpp>
#include <range/v3/view/split.hpp>
#include <range/v3/view/transform.hpp>
#include <range/v3/range/conversion.hpp>

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace solidity::frontend::output
{

/// The name of a library, as referenced from the source unit.
using LibraryName = util::TypedString<struct LibraryNameTag>;
/// The name of a source unit, e.g. "file.sol".
using SourceName = util::TypedString<struct SourceNameTag>;
/// The name of a contract, as referenced per source unit.
using ContractName = util::TypedString<struct ContractNameTag>;
/// A function's canonical ABI signature, e.g. "transfer(address,uint256)".
using FunctionSignature = util::TypedString<struct FunctionSignatureTag>;
/// A function's selector, stored as its four bytes. From JSON, any decodable
/// representation is accepted and the length is asserted to be exactly four bytes.
using MethodSelector = util::FixedHash<4>;
/// An identifier of a source unit within a compilation, e.g. referenced from deployed
/// code's source maps.
enum class SourceId : size_t {};

struct SourceLocation
{
	/// @returns this source location converted to the compiler's internal type.
	langutil::SourceLocation toInternalSourceLocation() const
	{
		return langutil::SourceLocation{start, end, std::make_shared<std::string>(file.value)};
	}

	/// The name of the source file.
	SourceName file;
	/// The start of the source position.
	int start;
	/// The end of the source position.
	int end;
	/// If this is a secondary source location, a message should exist.
	std::optional<std::string> message = std::nullopt;
};

struct Error
{
	/// @returns this error converted to the compiler's internal type.
	langutil::Error toInternalError() const
	{
		auto locations = secondarySourceLocations.value_or(std::vector<SourceLocation>{});
		return {
			errorCode.value_or(langutil::ErrorId{}),
			type,
			message.value_or(std::string{}),
			sourceLocation.value_or(SourceLocation{}).toInternalSourceLocation(),
			langutil::SecondarySourceLocation{
				locations | ranges::views::filter([](auto const& s) {
					return s.message.has_value();
				}) | ranges::views::transform([](auto const& s) {
					return std::pair{s.message.value(), s.toInternalSourceLocation()};
				}) | ranges::to<std::vector>()
			}
		};
	}

	/// Location within the source file.
	std::optional<SourceLocation> sourceLocation = std::nullopt;
	/// Further locations (e.g. places of conflicting declarations).
	std::optional<std::vector<SourceLocation>> secondarySourceLocations = std::nullopt;
	/// Unique code for the cause of the error.
	std::optional<langutil::ErrorId> errorCode = std::nullopt;
	/// The error type.
	langutil::Error::Type type;
	/// The component where the error originated, e.g. "general".
	std::string component;
	/// How severe the error is: "error", "warning" or "info".
	langutil::Error::Severity severity;
	/// The error message.
	std::optional<std::string> message = std::nullopt;
};

/// The AST of a source unit, in the same format as the `ast` output.
using AST = Json;

struct Source
{
	/// Identifier of the source (used in source maps)
	SourceId id;
	/// The AST of the source. Only present if requested via the output selection.
	std::optional<AST> ast = std::nullopt;
};

struct ABIParameter
{
	/// The parameter name.
	std::string name;
	/// The ABI-level type, e.g. "address", "uint256", "tuple"
	std::string type;
	/// The Solidity-level type, may differ for e.g. enums or user-defined value types.
	std::optional<std::string> internalType = std::nullopt;
	/// Whether this parameter is indexed. Only present for event inputs.
	std::optional<bool> indexed = std::nullopt;
	/// Component parameters, only present when type == "tuple"
	std::optional<std::vector<ABIParameter>> components = std::nullopt;
};

struct ABIConstructor
{
	/// The constructor's input parameters.
	std::vector<ABIParameter> inputs;
	/// The state mutability of the constructor.
	StateMutability stateMutability;
};

struct ABIFunction
{
	/// The name of the function.
	std::string name;
	/// The function's input parameters.
	std::vector<ABIParameter> inputs;
	/// The function's output parameters.
	std::vector<ABIParameter> outputs;
	/// The state mutability of the function.
	StateMutability stateMutability;
};

struct ABIFallback
{
	/// State mutability of the fallback function.
	StateMutability stateMutability;
};

struct ABIReceive
{
	/// State mutability of the receive function.
	StateMutability stateMutability;
};

struct ABIEvent
{
	/// The name of the event.
	std::string name;
	/// The event's parameters.
	std::vector<ABIParameter> inputs;
	/// Whether the event is anonymous. Anonymous events do not have their
	/// signature included in the topic list.
	bool anonymous;
};

struct ABIError
{
	/// The name of the error.
	std::string name;
	/// The error's parameters.
	std::vector<ABIParameter> inputs;
};

/// A single entry in the contract ABI (constructor, function, fallback, receive, event or error).
using ABIEntry = std::variant<ABIConstructor, ABIFunction, ABIFallback, ABIReceive, ABIEvent, ABIError>;
/// The list of entries that form the contract ABI.
using ABI = std::vector<ABIEntry>;

struct ByteOffset
{
	/// The start of the bytes to replace.
	size_t start;
	/// The length of the bytes to replace.
	size_t length;
};

/// The AST ID of a declaration (decimal digits in JSON), e.g. of an immutable,
/// referenced by `immutableReferences`. Validated on deserialization.
enum class DeclarationId : size_t {};
/// The byte ranges of immutable references per AST ID of the declaration, each to be
/// filled with the immutable's 32-byte assigned value at deployment time.
using ImmutableReferences = std::map<DeclarationId, std::vector<ByteOffset>>;
/// The linker placeholder byte ranges in one source unit's bytecode, indexed by library name.
using LibraryPlaceholders = std::map<LibraryName, std::vector<ByteOffset>>;
/// Linker placeholder regions per source unit and library. Mirrors the JSON `linkReferences` object.
using LinkReferences = std::map<SourceName, LibraryPlaceholders>;
/// The strictly parsed bytecode of a linked contract.
using LinkedBytecode = solidity::bytes;
/// The raw hex text of an unlinked contract, embedding "__$<id>$__" linker placeholders.
using UnlinkedBytecode = std::string;

struct Bytecode
{
	/// `LinkedBytecode` for linked contracts, `UnlinkedBytecode` for unlinked ones.
	/// `std::get_if<LinkedBytecode>` succeeds if and only if the contract is linked.
	std::variant<LinkedBytecode, UnlinkedBytecode> object;
	/// To be filled with the library's runtime address at each recorded offset.
	/// If not empty, the contract is unlinked.
	LinkReferences linkReferences;
	/// The byte ranges of immutable references. Only present in deployed bytecode, where
	/// they are filled with the immutable's 32-byte assigned value at deployment time.
	std::optional<ImmutableReferences> immutableReferences = std::nullopt;
};

/// Method selectors indexed by canonical ABI signature: mirrors the JSON `evm.methodIdentifiers` object.
using MethodIdentifiers = std::map<FunctionSignature, MethodSelector>;

struct EVM
{
	/// The bytecode and link references.
	Bytecode bytecode;
	/// The deployed runtime bytecode, its link references and immutable references.
	/// Only present if requested via the output selection.
	std::optional<Bytecode> deployedBytecode = std::nullopt;
	/// The method selectors per canonical function signature.
	MethodIdentifiers methodIdentifiers;
};

struct Contract
{
	/// The contract name.
	ContractName name;
	/// The Ethereum Contract ABI.
	ABI abi;
	/// EVM-related outputs (bytecode, function hashes, etc.).
	EVM evm;
	/// The contract metadata as a serialized JSON string.
	std::string metadata;
};

/// Compilation errors, warnings, and infos. Mirrors the JSON `errors` array.
using Errors = std::vector<Error>;
/// File-level outputs per source unit. Mirrors the JSON `sources` object.
using Sources = std::map<SourceName, Source>;
/// Contract-level outputs per source unit and contract. Mirrors the JSON `contracts` object.
using Contracts = std::map<SourceName, std::map<ContractName, Contract>>;

/**
 * Compilation output that can be deserialized from JSON. Mirrors solc's standard-JSON
 * output contract (`--standard-json`): errors, sources and contracts.
 */
struct CompilerOutput
{
	/// Compilation errors, warnings, and infos (optional in the JSON output; empty if none were encountered).
	Errors errors;
	/// File-level outputs, indexed by source file name.
	Sources sources;
	/// Contract-level outputs, indexed by source file name, then by contract name.
	Contracts contracts;
};

}
