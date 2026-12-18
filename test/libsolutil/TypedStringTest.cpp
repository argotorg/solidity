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

#include <libsolutil/TypedString.h>

#include <boost/test/unit_test.hpp>

#include <map>
#include <string>
#include <type_traits>
#include <utility>

namespace solidity::util::test
{

namespace
{

struct SourceNameTag;
using SourceName = TypedString<SourceNameTag>;

struct LibraryNameTag;
using LibraryName = TypedString<LibraryNameTag>;

struct ContractNameTag;
using ContractName = TypedString<ContractNameTag>;

// Numeric identifiers are the scoped enum case from the utility's documentation:
// the language's own strongly typed variant, no wrapper needed (see CompilerOutput.h
// for in-contract usage).
enum class Index : size_t {};

/// @returns whether the full operator set orders @p _smaller before @p _larger.
template<typename T>
bool ordered(T const& _smaller, T const& _larger)
{
	return _smaller < _larger && _smaller <= _larger &&
		_larger > _smaller && _larger >= _smaller && _smaller != _larger;
}
}

BOOST_AUTO_TEST_SUITE(TypedStringTest, *boost::unit_test::label("nooptions"))

BOOST_AUTO_TEST_CASE(instantiations_are_distinct_and_opaque)
{
	static_assert(!std::is_same_v<SourceName, LibraryName>);
	static_assert(!std::is_same_v<SourceName, ContractName>);
	static_assert(!std::is_same_v<SourceName, Index>);
	static_assert(std::is_same_v<decltype(SourceName::value), std::string>);
	static_assert(std::is_same_v<std::underlying_type_t<Index>, size_t>);

	static_assert(std::is_default_constructible_v<SourceName>);
	static_assert(std::is_copy_constructible_v<SourceName>);
	static_assert(std::is_nothrow_move_constructible_v<SourceName>);
	static_assert(!std::is_convertible_v<std::string, SourceName>);
	static_assert(!std::is_convertible_v<char const*, SourceName>);
	static_assert(!std::is_convertible_v<SourceName, std::string>);
	static_assert(!std::is_convertible_v<size_t, Index>);
}

BOOST_AUTO_TEST_CASE(construction_stores_the_given_value)
{
	BOOST_CHECK(SourceName{"library.sol"}.value == "library.sol" && SourceName{}.value.empty());

	std::string value = "other.sol";
	BOOST_CHECK(SourceName{std::move(value)}.value == "other.sol");

	// Scoped enum ids are value-initialized to the zero id.
	BOOST_CHECK(Index{42u} == Index{42} && Index{} == Index{0});
}

BOOST_AUTO_TEST_CASE(instances_compare_by_value)
{
	BOOST_CHECK(ordered(SourceName{"a.sol"}, SourceName{"b.sol"}) && ordered(Index{1u}, Index{2u}));
	BOOST_CHECK(SourceName{"a.sol"} == SourceName{"a.sol"});
}

BOOST_AUTO_TEST_CASE(usable_as_ordered_map_key)
{
	std::map<SourceName, int> names;
	names.emplace(SourceName{"b.sol"}, 2);
	names.emplace(SourceName{"a.sol"}, 1);
	BOOST_REQUIRE_EQUAL(names.size(), 2);
	BOOST_CHECK(
		names.begin()->first == SourceName{"a.sol"} && // Sorted lexicographically by value.
		names.at(SourceName{"b.sol"}) == 2 &&
		!names.contains(SourceName{"c.sol"})
	);

	std::map<Index, size_t> indices;
	indices.emplace(Index{0u}, 0u);
	BOOST_CHECK(indices.contains(Index{0u}) && !indices.contains(Index{1u}));
}

BOOST_AUTO_TEST_SUITE_END()

}
