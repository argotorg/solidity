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
 * Unit tests for the EnumStrings utilities.
 */

#include <libsolutil/EnumStrings.h>

#include <liblangutil/Exceptions.h>

#include <boost/test/unit_test.hpp>

#include <array>
#include <optional>
#include <string_view>
#include <utility>

namespace solidity::util::test
{

enum class Arithmetic
{
	Checked,
	Unchecked,
};

enum class Other
{
	A,
};

// An enum value left uncovered by the table below, for the assertion tests.
enum class Color
{
	Red,
	Green,
	Blue,
};

constexpr auto arithmeticStrings = enums::validated(
	std::array<std::pair<Arithmetic, std::string_view>, 2>{{
		std::pair{Arithmetic::Checked, "checked"},
		std::pair{Arithmetic::Unchecked, "unchecked"},
	}}
);

// Green and Blue are not mapped: toString asserts when given either.
constexpr auto partialColorStrings = enums::validated(
	std::array<std::pair<Color, std::string_view>, 1>{{
		std::pair{Color::Red, "red"},
	}}
);

// Callability probes through a template, as constraint/deduction exclusion is
// not SFINAE-probeable via a direct call in a non-template requires-expression
// on GCC.
template<typename Enum, typename Mapping>
concept CallableToString = requires(Enum _value, Mapping const& _mapping) {
	enums::toString(_value, _mapping);
};
template<typename String, typename Mapping>
concept CallableFromString = requires(String _value, Mapping const& _mapping) {
	enums::fromString(_value, _mapping);
};
template<typename Table>
concept Wrappable = requires(Table const& _table) { enums::validated(_table); };

using RawTable = std::array<std::pair<Arithmetic, std::string_view>, 2>;

BOOST_AUTO_TEST_SUITE(EnumStrings)

BOOST_AUTO_TEST_CASE(isInjective)
{
	constexpr RawTable valid{{
		std::pair{Arithmetic::Checked, "checked"},
		std::pair{Arithmetic::Unchecked, "unchecked"},
	}};
	constexpr std::array<std::pair<Arithmetic, std::string_view>, 2> duplicateEnum{{
		std::pair{Arithmetic::Checked, "one"},
		std::pair{Arithmetic::Checked, "two"},
	}};
	constexpr std::array<std::pair<Arithmetic, std::string_view>, 2> duplicateString{{
		std::pair{Arithmetic::Checked, "same"},
		std::pair{Arithmetic::Unchecked, "same"},
	}};

	BOOST_CHECK(detail::isInjective(valid));
	BOOST_CHECK(detail::isInjective(std::array<std::pair<Arithmetic, std::string_view>, 0>{}));
	BOOST_CHECK(!detail::isInjective(duplicateEnum));
	BOOST_CHECK(!detail::isInjective(duplicateString));
}

BOOST_AUTO_TEST_CASE(validatedConstruction)
{
	static_assert(std::is_same_v<
		std::remove_cvref_t<decltype(arithmeticStrings)>,
		enums::ValidatedMapping<Arithmetic, 2>
	>);
	BOOST_CHECK(arithmeticStrings.entries.size() == 2);
	BOOST_CHECK(arithmeticStrings.entries.at(0).first == Arithmetic::Checked);
	BOOST_CHECK(arithmeticStrings.entries.at(0).second == "checked");
	BOOST_CHECK(arithmeticStrings.entries.at(1).second == "unchecked");
}

BOOST_AUTO_TEST_CASE(validatedBuildability)
{
	// Only tables of (enum value, string representation) pairs can be wrapped.
	static_assert(Wrappable<RawTable>);
	static_assert(!Wrappable<std::array<std::pair<int, std::string_view>, 2>>);
	static_assert(!Wrappable<std::array<std::pair<Arithmetic, const char*>, 2>>);
	static_assert(!Wrappable<int>);
}

BOOST_AUTO_TEST_CASE(toString)
{
	static_assert(std::is_same_v<
		decltype(enums::toString(Arithmetic::Checked, arithmeticStrings)),
		std::string_view
	>);
	BOOST_CHECK(enums::toString(Arithmetic::Checked, arithmeticStrings) == "checked");
	BOOST_CHECK(enums::toString(Arithmetic::Unchecked, arithmeticStrings) == "unchecked");

	BOOST_CHECK_THROW(
		enums::toString(Color::Green, partialColorStrings),
		langutil::InternalCompilerError
	);
	BOOST_CHECK_THROW(
		enums::toString(Color::Blue, partialColorStrings),
		langutil::InternalCompilerError
	);
}

BOOST_AUTO_TEST_CASE(fromString)
{
	static_assert(std::is_same_v<
		decltype(enums::fromString("checked", arithmeticStrings)),
		std::optional<Arithmetic>
	>);
	BOOST_CHECK(enums::fromString("checked", arithmeticStrings) == Arithmetic::Checked);
	BOOST_CHECK(enums::fromString("unchecked", arithmeticStrings) == Arithmetic::Unchecked);
	BOOST_CHECK(enums::fromString("other", arithmeticStrings) == std::nullopt);
	BOOST_CHECK(enums::fromString("", arithmeticStrings) == std::nullopt);
	BOOST_CHECK(enums::fromString("red", partialColorStrings) == Color::Red);

	// Round trip for every mapped enum value.
	BOOST_CHECK(enums::fromString(
		enums::toString(Arithmetic::Checked, arithmeticStrings), arithmeticStrings
	) == Arithmetic::Checked);
	BOOST_CHECK(enums::fromString(
		enums::toString(Arithmetic::Unchecked, arithmeticStrings), arithmeticStrings
	) == Arithmetic::Unchecked);

	// The enum type is deduced from the mapping: other enums cannot be
	// converted, and unvalidated tables are not callable at the conversions.
	static_assert(!CallableToString<Other, decltype(arithmeticStrings)>);
	static_assert(!CallableFromString<std::string_view, RawTable>);
}

BOOST_AUTO_TEST_SUITE_END()

}
