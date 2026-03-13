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

#include <test/libsolidity/util/ContractLookupName.h>

#include <boost/test/unit_test.hpp>

#include <string>
#include <string_view>

namespace solidity::frontend::test
{

BOOST_AUTO_TEST_SUITE(ContractLookupNameTests)

BOOST_AUTO_TEST_CASE(init_unqualified_name)
{
	// The default and the unqualified literal are the same empty state.
	ContractLookupName const nameDefault;
	ContractLookupName const nameC = "C";

	BOOST_CHECK(nameDefault.isUnqualified());
	BOOST_CHECK(nameDefault.contract.empty());
	BOOST_CHECK(nameC.isUnqualified());
	BOOST_CHECK_EQUAL(nameC.contract, "C");
}

BOOST_AUTO_TEST_CASE(init_qualified_name)
{
	// Qualified names are split at the last colon, mirroring solc's
	// qualified-name handling.
	ContractLookupName name = "lib.sol:C";
	BOOST_CHECK(!name.isUnqualified());
	BOOST_CHECK_EQUAL(name.source.value(), "lib.sol");
	BOOST_CHECK_EQUAL(name.contract, "C");

	// Degenerate qualified names keep the qualified state.
	ContractLookupName emptySource = ":C";
	BOOST_CHECK(!emptySource.isUnqualified());
	BOOST_CHECK(emptySource.source->empty());
	BOOST_CHECK_EQUAL(emptySource.contract, "C");

	ContractLookupName emptyContract = "lib.sol:";
	BOOST_CHECK(!emptyContract.isUnqualified());
	BOOST_CHECK_EQUAL(emptyContract.source.value(), "lib.sol");
	BOOST_CHECK(emptyContract.contract.empty());

	ContractLookupName colonOnly = ":";
	BOOST_CHECK(!colonOnly.isUnqualified());
	BOOST_CHECK(colonOnly.source->empty());
	BOOST_CHECK(colonOnly.contract.empty());

	ContractLookupName multiColon = "a:b:C";
	BOOST_CHECK_EQUAL(multiColon.source.value(), "a:b");
	BOOST_CHECK_EQUAL(multiColon.contract, "C");
}

BOOST_AUTO_TEST_CASE(init_accepts_string_types_and_copies_parts)
{
	// The class accepts literals, strings and string_views, and its members
	// own copies: the name stays valid after the temporary has gone out of scope.
	std::string const stringName = "lib.sol:C";
	ContractLookupName fromString = stringName;
	BOOST_CHECK_EQUAL(fromString.source.value(), "lib.sol");

	ContractLookupName fromTemporary = std::string{"lib.sol:C"};
	BOOST_CHECK_EQUAL(fromTemporary.source.value(), "lib.sol");
	BOOST_CHECK_EQUAL(fromTemporary.contract, "C");

	std::string_view const viewName{"C"};
	ContractLookupName fromView = viewName;
	BOOST_CHECK(fromView.isUnqualified());
	BOOST_CHECK_EQUAL(fromView.contract, "C");
}

BOOST_AUTO_TEST_CASE(equality_is_value_equality)
{
	// operator== is defaulted member-wise comparison: the optional source (also
	// encoding qualifiedness) and the contract name participate.
	BOOST_CHECK(ContractLookupName{"C"} == ContractLookupName{"C"});
	BOOST_CHECK(ContractLookupName{"a.sol:C"} == ContractLookupName{"a.sol:C"});
	BOOST_CHECK(ContractLookupName{} == ContractLookupName{});

	BOOST_CHECK(!(ContractLookupName{"C"} == ContractLookupName{"D"}));
	BOOST_CHECK(!(ContractLookupName{"C"} == ContractLookupName{"a.sol:C"})); // qualifiedness differs
	BOOST_CHECK(!(ContractLookupName{":C"} == ContractLookupName{"C"}));
	BOOST_CHECK(!(ContractLookupName{":C"} == ContractLookupName{"a.sol:C"})); // source differs
	BOOST_CHECK(!(ContractLookupName{"a.sol:C"} == ContractLookupName{"b.sol:C"})); // source differs
	BOOST_CHECK(!(ContractLookupName{"a.sol:C"} == ContractLookupName{"a.sol:D"}));
	BOOST_CHECK(!(ContractLookupName{"a.sol:C"} == ContractLookupName{"b.sol:D"}));
	BOOST_CHECK(ContractLookupName{} == ContractLookupName{""}); // "" decomposes to the unqualified empty state
	BOOST_CHECK(!(ContractLookupName{} == ContractLookupName{"", ""})); // qualifiedness differs
}

BOOST_AUTO_TEST_CASE(inequality_is_negated_equality)
{
	// operator!= is synthesized from the defaulted operator== (C++20 rewrite rules).
	BOOST_CHECK(!(ContractLookupName{"C"} != ContractLookupName{"C"}));
	BOOST_CHECK(ContractLookupName{"C"} != ContractLookupName{"D"});
	BOOST_CHECK(ContractLookupName{"a.sol:C"} != ContractLookupName{"b.sol:C"});
}

BOOST_AUTO_TEST_CASE(lenient_match_by_contract_name)
{
	// Matching is lenient, unlike operator==: matching goes by the contract part.
	BOOST_CHECK(ContractLookupName{"C"}.matches(ContractLookupName{"a.sol:C"}));
	BOOST_CHECK(ContractLookupName{"a.sol:C"}.matches(ContractLookupName{"C"}));
	BOOST_CHECK(ContractLookupName{":C"}.matches(ContractLookupName{"a.sol:C"}));

	// The source is ignored, as long as the contract part agrees.
	BOOST_CHECK(ContractLookupName{"a.sol:C"}.matches(ContractLookupName{"b.sol:C"}));
	BOOST_CHECK(!(ContractLookupName{"a.sol:C"}.matches(ContractLookupName{"b.sol:D"})));
}

BOOST_AUTO_TEST_CASE(lenient_match_by_fully_qualified_rendering)
{
	// Names whose parts disagree but render to the same qualified string still
	// match -- ("a", "b:C") and ("a:b", "C") both render as "a:b:C".
	BOOST_CHECK((ContractLookupName{"a", "b:C"}.matches(ContractLookupName{"a:b", "C"})));
	BOOST_CHECK(!(ContractLookupName{"a", "b:C"}.matches(ContractLookupName{"C"})));
}

BOOST_AUTO_TEST_CASE(lenient_match_differs_from_value_equality)
{
	// The lenient matching relation and value equality deliberately diverge:
	BOOST_CHECK(ContractLookupName{"a.sol:C"}.matches(ContractLookupName{"b.sol:C"}));
	BOOST_CHECK(ContractLookupName{"a.sol:C"} != ContractLookupName{"b.sol:C"});
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace solidity::frontend::test