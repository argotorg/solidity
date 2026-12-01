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
 * @author Yoichi Hirai <yoichi@ethereum.org>
 * @date 2016
 * Unit tests for the SourceLocation class.
 */

#include <liblangutil/Exceptions.h>
#include <liblangutil/SourceLocation.h>

#include <test/Common.h>

#include <boost/test/unit_test.hpp>

namespace solidity::langutil::test
{

BOOST_AUTO_TEST_SUITE(SourceLocationTest)

BOOST_AUTO_TEST_CASE(test_fail)
{
	auto const source = std::make_shared<std::string>("source");
	auto const sourceA = std::make_shared<std::string>("sourceA");
	auto const sourceB = std::make_shared<std::string>("sourceB");

	BOOST_CHECK(SourceLocation{} == SourceLocation{});
	BOOST_CHECK((SourceLocation{0, 3, sourceA} != SourceLocation{0, 3, sourceB}));
	BOOST_CHECK((SourceLocation{0, 3, source} == SourceLocation{0, 3, source}));
	BOOST_CHECK((SourceLocation{3, 7, source}.contains(SourceLocation{4, 6, source})));
	BOOST_CHECK((!SourceLocation{3, 7, sourceA}.contains(SourceLocation{4, 6, sourceB})));
	BOOST_CHECK((SourceLocation{3, 7, sourceA} < SourceLocation{4, 6, sourceB}));
}

BOOST_AUTO_TEST_CASE(parse_source_location_valid)
{
	auto const sourceA = std::make_shared<std::string const>("sourceA");
	auto const sourceB = std::make_shared<std::string const>("sourceB");
	std::vector<std::shared_ptr<std::string const>> const sourceNames{sourceA, sourceB};

	BOOST_CHECK((parseSourceLocation("145:1:0", sourceNames) == SourceLocation{145, 146, sourceA}));
	BOOST_CHECK((parseSourceLocation("145:1:1", sourceNames) == SourceLocation{145, 146, sourceB}));
	BOOST_CHECK((parseSourceLocation("145:1:-1", sourceNames) == SourceLocation{145, 146, nullptr}));
	BOOST_CHECK_NO_THROW(parseSourceLocation("-1:-1:-1", sourceNames));
	BOOST_CHECK_NO_THROW(parseSourceLocation("-1:-1:0", sourceNames));
}

BOOST_AUTO_TEST_CASE(parse_source_location_invalid_number)
{
	std::vector<std::shared_ptr<std::string const>> const sourceNames(17, std::make_shared<std::string const>("source"));

	for (std::string const invalid: {"0x10", "1e1", "1.5", "abc", "", "+1", " 1", "1 ", "2147483648", "-2147483649"})
	{
		BOOST_TEST_CONTEXT("Invalid value: \"" + invalid + "\"")
		{
			BOOST_CHECK_THROW(parseSourceLocation(invalid + ":1:0", sourceNames), InvalidAstError);
			BOOST_CHECK_THROW(parseSourceLocation("145:" + invalid + ":0", sourceNames), InvalidAstError);
			BOOST_CHECK_THROW(parseSourceLocation("145:1:" + invalid, sourceNames), InvalidAstError);
		}
	}
}

BOOST_AUTO_TEST_CASE(parse_source_location_source_index_out_of_range)
{
	std::vector<std::shared_ptr<std::string const>> const sourceNames{std::make_shared<std::string const>("source")};

	BOOST_CHECK_THROW(parseSourceLocation("145:1:1", sourceNames), InvalidAstError);
	BOOST_CHECK_THROW(parseSourceLocation("145:1:-2", sourceNames), InvalidAstError);
}

BOOST_AUTO_TEST_CASE(parse_source_location_end_out_of_range)
{
	std::vector<std::shared_ptr<std::string const>> const sourceNames{std::make_shared<std::string const>("source")};

	BOOST_CHECK_THROW(parseSourceLocation("2147483647:1:0", sourceNames), InvalidAstError);
	BOOST_CHECK_THROW(parseSourceLocation("-2147483648:-1:0", sourceNames), InvalidAstError);
}

BOOST_AUTO_TEST_SUITE_END()

} // end namespaces
