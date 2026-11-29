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
 * Deserializes solc's JSON output encoding into `solidity::frontend::output::CompilerOutput` and its member
 * types (solc's `--standard-json` interface) via nlohmann's ADL `from_json` convention.
 */

#pragma once

#include <libsolidity/interface/output/CompilerOutput.h>

#include <libsolutil/JSON.h>
#include <libsolutil/StringUtils.h>

#include <charconv>
#include <concepts>
#include <string_view>
#include <utility>
#include <vector>

namespace solidity::frontend::output
{

/// Concept for a parser that bridges raw input documents and the from_json conversion layer.
///
/// Mirrors nlohmann's ADL pattern: a parser exposes the representation of a parsed document
/// (its SubDocument type) and hands out sub-documents via parse(). The actual conversion of a
/// sub-document into an output type is performed by the from_json free functions found via ADL.
template<typename P>
concept JsonParser =
	requires { typename P::SubDocument; } &&
	requires(P _parser, std::string_view _raw) {
		{ _parser.parse(_raw) } -> std::same_as<typename P::SubDocument>;
	};

/// Converts a sub-document of a parser of type @p P into T by invoking the ADL-found from_json overload.
/// @param _sub The sub-document to convert.
/// @returns The converted value of type @p T.
template<typename T, typename P>
	requires JsonParser<P>
T extract(typename P::SubDocument const& _sub)
{
	T result;
	from_json(_sub, result);
	return result;
}

/// Parses @p _raw via @p _parser and converts the resulting sub-document into T.
/// @param _parser The parser to obtain the sub-document from.
/// @param _raw The raw document to parse.
/// @returns The converted value of type @p T.
template<typename T, typename P>
	requires JsonParser<P>
T extract(P& _parser, std::string_view _raw)
{
	return extract<T, P>(_parser.parse(_raw));
}

/// A JsonParser that parses raw input into `nlohmann::json` documents.
struct NlohmannParser
{
	using SubDocument = nlohmann::json;

	/// Parses the raw input into a sub-document.
	/// @param _raw The raw document to parse.
	/// @returns The parsed sub-document.
	/// @throws nlohmann::json::parse_error when _raw is not valid JSON.
	SubDocument parse(std::string_view _raw)
	{
		return nlohmann::json::parse(_raw);
	}
};

namespace detail
{
/// Reads an optional value stored under _key from _json.
/// @param _json The (sub)document to read from.
/// @param _key The key to look up.
/// @returns that value, or std::nullopt if _key is not present.
template <typename T>
std::optional<T> getOptional(solidity::Json const& _json, std::string_view _key)
{
	auto it = _json.find(_key);
	if (it == _json.end())
		return std::nullopt;
	return it->get<T>();
}

/// Parses an error severity string ("info", "warning" or "error").
/// @param _severity The severity string to parse.
/// @returns The parsed severity.
inline langutil::Error::Severity parseSeverity(std::string const& _severity)
{
	if (_severity == "info")
		return langutil::Error::Severity::Info;
	if (_severity == "warning")
		return langutil::Error::Severity::Warning;
	solAssert(_severity == "error", "Invalid error severity: \"" + _severity + "\"");
	return langutil::Error::Severity::Error;
}

} // namespace detail

inline void from_json(Json const& _json, SourceLocation& _sourceLocation)
{
	_sourceLocation = SourceLocation{
		SourceName{_json["file"].get<std::string>()},
		_json["start"].get<int>(),
		_json["end"].get<int>(),
		detail::getOptional<std::string>(_json, "message")
	};
}

inline void from_json(Json const& _json, Error& _error)
{
	_error.sourceLocation = detail::getOptional<SourceLocation>(_json, "sourceLocation");
	_error.secondarySourceLocations = detail::getOptional<std::vector<SourceLocation>>(_json, "secondarySourceLocations");

	if (auto errorCode = detail::getOptional<std::string>(_json, "errorCode"))
	{
		auto const parsed = util::parseArithmetic<unsigned long long>(*errorCode);
		solAssert(parsed.has_value(), "Invalid errorCode: \"" + *errorCode + "\" (expected a plain decimal-encoded unsigned integer)");
		_error.errorCode = langutil::ErrorId{*parsed};
	}

	auto type = langutil::Error::parseErrorType(_json.at("type").get<std::string>());
	solAssert(type);
	_error.type = type.value();
	_error.component = _json.at("component").get<std::string>();
	_error.severity = detail::parseSeverity(_json.at("severity").get<std::string>());
	_error.message = _json.at("message").get<std::string>();
}

inline void from_json(Json const& _json, Source& _source)
{
	_source.id = SourceId{_json.at("id").get<size_t>()};
	_source.ast = detail::getOptional<AST>(_json, "ast");
}

inline void from_json(Json const& _json, ABIParameter& _param)
{
	_param.name = _json.at("name").get<std::string>();
	_param.type = _json.at("type").get<std::string>();
	_param.internalType = detail::getOptional<std::string>(_json, "internalType");
	_param.indexed = detail::getOptional<bool>(_json, "indexed");
	_param.components = detail::getOptional<std::vector<ABIParameter>>(_json, "components");
}

inline void from_json(Json const& _json, ABIConstructor& _constructor)
{
	auto mutability = stateMutabilityFromABIString(_json.at("stateMutability").get<std::string>());
	solAssert(mutability, "Invalid state mutability");
	_constructor.stateMutability = *mutability;
	_constructor.inputs = _json.at("inputs").get<std::vector<ABIParameter>>();
}

inline void from_json(Json const& _json, ABIFunction& _function)
{
	_function.name = _json.at("name").get<std::string>();
	auto mutability = stateMutabilityFromABIString(_json.at("stateMutability").get<std::string>());
	solAssert(mutability, "Invalid state mutability");
	_function.stateMutability = *mutability;
	_function.inputs = _json.at("inputs").get<std::vector<ABIParameter>>();
	_function.outputs = _json.at("outputs").get<std::vector<ABIParameter>>();
}

inline void from_json(Json const& _json, ABIFallback& _fallback)
{
	auto mutability = stateMutabilityFromABIString(_json.at("stateMutability").get<std::string>());
	solAssert(mutability, "Invalid state mutability");
	_fallback.stateMutability = *mutability;
}

inline void from_json(Json const& _json, ABIReceive& _receive)
{
	auto mutability = stateMutabilityFromABIString(_json.at("stateMutability").get<std::string>());
	solAssert(mutability, "Invalid state mutability");
	_receive.stateMutability = *mutability;
}

inline void from_json(Json const& _json, ABIEvent& _event)
{
	_event.name = _json.at("name").get<std::string>();
	_event.anonymous = _json.at("anonymous").get<bool>();
	_event.inputs = _json.at("inputs").get<std::vector<ABIParameter>>();
}

inline void from_json(Json const& _json, ABIError& _error)
{
	_error.name = _json.at("name").get<std::string>();
	_error.inputs = _json.at("inputs").get<std::vector<ABIParameter>>();
}

inline void from_json(Json const& _json, ABIEntry& _entry)
{
	auto const type = _json.at("type").get<std::string>();
	if (type == "constructor")
		_entry = _json.get<ABIConstructor>();
	else if (type == "function")
		_entry = _json.get<ABIFunction>();
	else if (type == "fallback")
		_entry = _json.get<ABIFallback>();
	else if (type == "receive")
		_entry = _json.get<ABIReceive>();
	else if (type == "event")
		_entry = _json.get<ABIEvent>();
	else if (type == "error")
		_entry = _json.get<ABIError>();
	else
		solAssert(false, "Unknown ABI entry type: " + type);
}

inline void from_json(Json const& _json, ByteOffset& _byteOffset)
{
	_byteOffset.start = _json.at("start").get<size_t>();
	_byteOffset.length = _json.at("length").get<size_t>();
}

inline void from_json(Json const& _json, SourceName& _sourceName)
{
	_sourceName = SourceName{_json.get<std::string>()};
}

inline void from_json(Json const& _json, LibraryName& _libraryName)
{
	_libraryName = LibraryName{_json.get<std::string>()};
}

inline void from_json(Json const& _json, FunctionSignature& _functionSignature)
{
	_functionSignature = FunctionSignature{_json.get<std::string>()};
}

inline void from_json(Json const& _json, DeclarationId& _declarationId)
{
	auto const digits = _json.get<std::string>();
	auto const parsedId = util::parseArithmetic<unsigned long long>(digits);
	solAssert(parsedId.has_value(), "Invalid declaration id: \"" + digits + "\" (expected a plain decimal-encoded unsigned integer)");
	_declarationId = DeclarationId{*parsedId};
}

inline void from_json(Json const& _json, LibraryPlaceholders& _references)
{
	for (auto const& [library, offsetsJson] : _json.items())
		_references[LibraryName{library}] = offsetsJson.get<std::vector<ByteOffset>>();
}

inline void from_json(Json const& _json, LinkReferences& _linkReferences)
{
	for (auto const& [source, referencesJson] : _json.items())
		_linkReferences[SourceName{source}] = referencesJson.get<LibraryPlaceholders>();
}

inline void from_json(Json const& _json, ImmutableReferences& _references)
{
	for (auto const& [id, offsetsJson] : _json.items())
	{
		auto const parsedId = util::parseArithmetic<unsigned long long>(id);
		solAssert(parsedId.has_value(), "Invalid declaration id: \"" + id + "\" (expected a plain decimal-encoded unsigned integer)");
		_references[DeclarationId{*parsedId}] = offsetsJson.get<std::vector<ByteOffset>>();
	}
}

inline void from_json(Json const& _json, Sources& _sources)
{
	for (auto const& [source, sourceJson] : _json.items())
		_sources[SourceName{source}] = sourceJson.get<Source>();
}

inline void from_json(Json const& _json, MethodIdentifiers& _identifiers)
{
	for (auto const& [signature, selectorJson] : _json.items())
	{
		auto const value = selectorJson.get<std::string>();
		auto const bytes = util::fromHex(value, util::WhenError::Throw);
		// fromHex throws BadHexCharacter on undecodable characters; FixedHash's
		// FailIfDifferent mode zero-fills on byte-count mismatch, so the
		// four-byte length is asserted explicitly.
		solAssert(bytes.size() == 4, "Invalid method selector: \"" + value + "\" (expected four-byte selector)");
		_identifiers[FunctionSignature{signature}] = MethodSelector{bytes};
	}
}

inline void from_json(Json const& _json, Bytecode& _bytecode)
{
	// NOTE: linkReferences emptiness selects the representation of Bytecode::object:
	// unlinked contracts keep the raw hex text, linked ones are parsed strictly.
	_bytecode.linkReferences = _json.at("linkReferences").get<LinkReferences>();

	auto const object = _json.at("object").get<std::string>();
	if (_bytecode.linkReferences.empty())
		_bytecode.object = solidity::util::fromHex(object, solidity::util::WhenError::Throw);
	else
		_bytecode.object = object;
	_bytecode.immutableReferences = detail::getOptional<ImmutableReferences>(_json, "immutableReferences");
}

inline void from_json(Json const& _json, EVM& _evm)
{
	_evm.bytecode = _json.at("bytecode").get<Bytecode>();
	_evm.deployedBytecode = detail::getOptional<Bytecode>(_json, "deployedBytecode");
	_evm.methodIdentifiers =
		_json.at("methodIdentifiers").get<MethodIdentifiers>();
}

inline void from_json(Json const& _json, Contract& _contract)
{
	_contract.abi = _json.at("abi").get<ABI>();
	_contract.evm = _json.at("evm").get<EVM>();
	_contract.metadata = _json.at("metadata").get<std::string>();
}

inline void from_json(Json const& _json, Contracts& _contracts)
{
	for (auto const& [source, contractsJson] : _json.items())
		for (auto const& [name, contractJson] : contractsJson.items())
		{
			auto contract = contractJson.get<Contract>();
			contract.name = ContractName{name};
			_contracts[SourceName{source}].insert({ContractName{name}, std::move(contract)});
		}
}

inline void from_json(Json const& _json, CompilerOutput& _output)
{
	if (_json.contains("errors"))
		_output.errors = _json.at("errors").get<Errors>();
	if (_json.contains("sources"))
		_output.sources = _json.at("sources").get<Sources>();
	if (_json.contains("contracts"))
		_output.contracts = _json.at("contracts").get<Contracts>();
}

}
