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

#pragma once

#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace solidity::frontend::test
{

/// The string-like types acceptable for contract names: anything implicitly
/// convertible to a string view (literals, strings, string views, ...).
template<typename T>
concept StringLike = std::convertible_to<T, std::string_view>;

/**
 * Helper for contract lookups. A `ContractLookupName` can be initialized from
 * either an unqualified contract name like "C" or a qualified name
 * like ":C" or "lib.sol:C".
 */
struct ContractLookupName
{
	/// Construct an empty, unqualified contract name.
	ContractLookupName() = default;

	/// Construct a qualified contract name.
	/// @param _source the source name (may be empty)
	/// @param _contract the contract name
	ContractLookupName(std::string _source, std::string _contract):
		source(std::move(_source)),
		contract(std::move(_contract))
	{}

	/// Support implicit conversion from any @ref StringLike type. The argument
	/// is taken by reference and converted to its string view inside the
	/// constructor, so that a single user-defined conversion suffices for the
	/// caller.
	/// The name is decomposed into source and contract, splitting qualified names
	/// at the last colon, mirroring solc's qualified-name handling.
	/// @param _name the unqualified or qualified contract name to decompose
	template<StringLike T>
	ContractLookupName(T const& _name)
	{
		auto const name = std::string_view{_name};

		auto const pos = name.rfind(':');
		if (pos == std::string::npos)
		{
			contract = name;
			return;
		}

		source = std::string{name.substr(0, pos)};
		contract = name.substr(pos + 1);
	}

	/// @returns true if both names are value-equal, i.e. source and contract match.
	bool operator==(ContractLookupName const& _other) const = default;

	/// @returns true if this was initialized from an unqualified contract name
	/// like "C", i.e. if no source was specified.
	bool isUnqualified() const
	{
		return !source.has_value();
	}

	/// @returns true if this name matches @p _other leniently: by contract name
	/// or by fully-qualified rendering. A matching relation for test lookups, not
	/// value equality.
	/// @param _other The name to match against.
	bool matches(ContractLookupName const& _other) const
	{
		return contract == _other.contract ||
			source.value_or("") + ":" + contract == _other.source.value_or("") + ":" + _other.contract;
	}

	/// The source name. A non-set optional encodes an unqualified name, a set
	/// optional (possibly empty) a qualified one.
	std::optional<std::string> source = std::nullopt;
	/// The contract name. Can be empty.
	std::string contract;
};

} // namespace solidity::frontend::test
