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
 * Converts enum values with explicit string mappings: both conversion
 * directions pass the mapping, a constexpr array of pairs pairing every
 * enum value with its string representation, at the call site.
 *
 * Build mappings through `util::enums::validated(...)`: a `consteval` wrapper
 * whose entries are exactly pairs of an enum value and its string
 * representation, and which is injective in both directions (every enum
 * value and every string representation mapped at most once). Validation
 * happens at construction, making a broken table a compile error at its own
 * definition.
 *
 * @example
 * @code
 *
 * enum class Arithmetic
 * {
 *     Checked,
 *     Unchecked,
 * };
 *
 * constexpr auto arithmeticStrings = util::enums::validated(
 *     std::array<std::pair<Arithmetic, std::string_view>, 2>{{
 *         std::pair{Arithmetic::Checked, "checked"},
 *         std::pair{Arithmetic::Unchecked, "unchecked"},
 *     }}
 * );
 *
 * auto formatted = util::enums::toString(Arithmetic::Checked, arithmeticStrings);
 * auto parsed = util::enums::fromString(formatted, arithmeticStrings);
 *
 * @endcode
 */
#pragma once

#include <liblangutil/Exceptions.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <string_view>
#include <type_traits>

namespace solidity::util
{

namespace detail
{

/// Checks whether every enum value and every string representation is
/// mapped at most once by @p _entries, i.e. whether the entries are
/// injective in both directions.
/// @note usable in static_asserts and runtime checks alike; a failing table
/// is diagnosed by whichever uses it.
template<typename Enum, size_t N>
constexpr bool isInjective(std::array<std::pair<Enum, std::string_view>, N> const& _entries)
{
	auto const getEnum = [](auto const& _entry) { return std::to_underlying(_entry.first); };
	auto const getString = [](auto const& _entry) { return std::string_view{_entry.second}; };

	auto sortedEnums{_entries};
	std::ranges::sort(sortedEnums, {}, getEnum);

	auto sortedStrings{_entries};
	std::ranges::sort(sortedStrings, {}, getString);

	return
		std::ranges::adjacent_find(sortedEnums, {}, getEnum) == sortedEnums.end() &&
		std::ranges::adjacent_find(sortedStrings, {}, getString) == sortedStrings.end();
}

}

namespace enums
{

/// An enum-to-string mapping whose entries are exactly pairs of an enum
/// value and its string representation, and which is injective in both
/// directions: every enum value and every string representation mapped at
/// most once, validated at construction. Build one with validated(). The
/// conversions accept only this type, so unvalidated tables cannot reach them.
template<typename Enum, size_t N>
struct ValidatedMapping
{
	std::array<std::pair<Enum, std::string_view>, N> entries;

	consteval explicit ValidatedMapping(std::array<std::pair<Enum, std::string_view>, N> _entries)
		requires std::is_enum_v<Enum>
		: entries(std::move(_entries))
	{
		solAssert(detail::isInjective(entries), "Enum string mapping is not injective");
	}
};

/// Wraps pairs of enum values and string representations in a ValidatedMapping
/// after validating that every enum value and every string representation is
/// mapped at most once.
template<typename Enum, size_t N>
	requires std::is_enum_v<Enum>
consteval ValidatedMapping<Enum, N> validated(std::array<std::pair<Enum, std::string_view>, N> _entries)
{
	return ValidatedMapping{std::move(_entries)};
}

/// Converts @p _value to its string representation per @p _mapping.
/// @param _value the enum value to convert.
/// @param _mapping the validated mapping to use.
/// @returns a view of the string representation of @p _value per
/// @p _mapping, asserting on uncovered enum values. The view borrows from
/// @p _mapping.
template<typename Enum, size_t N>
constexpr std::string_view toString(Enum _value, ValidatedMapping<Enum, N> const& _mapping)
{
	auto const it = std::ranges::find_if(_mapping.entries, [&](auto const& _entry) {
		return _entry.first == _value;
	});
	solAssert(it != _mapping.entries.end(), "");
	return it->second;
}

/// Parses @p _value into the enum served by @p _mapping: the enum type is
/// deduced from the mapping, so tables only convert to their own enum.
/// @param _value the string representation to parse.
/// @param _mapping the validated mapping to use.
/// @returns the enum value, or std::nullopt for an unknown string
/// representation.
template<typename Enum, size_t N>
constexpr std::optional<Enum> fromString(std::string_view _value, ValidatedMapping<Enum, N> const& _mapping)
{
	auto const it = std::ranges::find_if(_mapping.entries, [&](auto const& _entry) {
		return _entry.second == _value;
	});
	return it != _mapping.entries.end() ? std::optional{it->first} : std::nullopt;
}

}

}
