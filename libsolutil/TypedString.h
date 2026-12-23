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

#include <string>
#include <utility>

namespace solidity::util
{

/**
 * A strongly-typed wrapper for domain strings: each instantiation is its own C++
 * type, so semantically distinct names never mix nor convert silently. The tag can
 * stay incomplete: `using SourceName = TypedString<struct SourceNameTag>`;
 *
 * Construction does not validate the wrapped value: whether a value is
 * legitimate is defined by the type using it. Defaulted <=> makes the type usable
 * as a key of ordered associative containers.
 */
template<typename Tag>
struct TypedString
{
	TypedString() = default;

	/// @param _value The value to construct from; explicit, to preserve opacity.
	explicit TypedString(std::string _value): value{std::move(_value)} {}

	/// Compares by the underlying values; synthesizes all comparison operators.
	auto operator<=>(TypedString const& _other) const = default;

	/// The underlying value, value-initialized when default-constructed.
	std::string value{};
};

}
