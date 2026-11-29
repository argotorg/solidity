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
 * @date 2017
 * Enums for AST classes.
 */

#pragma once

#include <liblangutil/Exceptions.h>
#include <libsolutil/EnumStrings.h>

#include <libsolidity/ast/ASTForward.h>

#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace solidity::frontend
{

/// Possible lookups for function resolving
enum class VirtualLookup { Static, Virtual, Super };

/// Visibility ordered from restricted to unrestricted.
enum class Visibility { Default, Private, Internal, Public, External };

enum class Arithmetic { Checked, Wrapping };

// How a function can mutate the EVM state.
enum class StateMutability { Pure, View, NonPayable, Payable };

/// Map from `StateMutability` enum values to their ABI string values.
inline constexpr auto stateMutabilities = util::enums::validated(
	std::array<std::pair<StateMutability, std::string_view>, 4>{{
		{StateMutability::Pure, "pure"},
		{StateMutability::View, "view"},
		{StateMutability::NonPayable, "nonpayable"},
		{StateMutability::Payable, "payable"},
	}}
);

/// @param _value The state mutability string value to convert.
/// @return The StateMutability enum value, or std::nullopt for unknown string values.
/// Only the ABI string values parse; the grammar parses keywords via `Token`s.
inline constexpr std::optional<StateMutability> stateMutabilityFromABIString(std::string_view _value)
{
	return util::enums::fromString<StateMutability>(_value, stateMutabilities);
}

/// @param _stateMutability The state mutability enum value to convert.
/// @return The ABI string value, also mandated by the AST JSON interchange format and
/// canonical type identifiers.
inline constexpr std::string stateMutabilityToABIString(StateMutability _stateMutability)
{
	return std::string{util::enums::toString(_stateMutability, stateMutabilities)};
}

/// @param _stateMutability The state mutability enum value to convert.
/// @return The keyword string value used by the source grammar; non-payability has no
/// keyword and must not be asked for here.
inline constexpr std::string stateMutabilityToString(StateMutability _stateMutability)
{
	solAssert(_stateMutability != StateMutability::NonPayable, "Non-payability has no keyword");
	return std::string{util::enums::toString(_stateMutability, stateMutabilities)};
}


class Type;

/// Container for function call parameter types & names
struct FuncCallArguments
{
	/// Types of arguments
	std::vector<Type const*> types;
	/// Names of the arguments if given, otherwise unset
	std::vector<ASTPointer<ASTString>> names;

	size_t numArguments() const { return types.size(); }
	size_t numNames() const { return names.size(); }
	bool hasNamedArguments() const { return !names.empty(); }
};

enum class ContractKind { Interface, Contract, Library };

}
