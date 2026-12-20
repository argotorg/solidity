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
 * Unit tests for the logging registry.
 */

#include <libsolutil/Logger.h>

#include <boost/test/unit_test.hpp>

#include <range/v3/algorithm/contains.hpp>
#include <range/v3/algorithm/equal.hpp>

#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace solidity::log::test
{

namespace
{

DEFINE_LOGGER(staticLogger, "test.logger.static_registration");

static_assert(isValidCategory("yul"));
static_assert(isValidCategory("yul.ssa.codetransform"));
static_assert(isValidCategory("a0_-.b-9_"));
static_assert(!isValidCategory(""));
static_assert(!isValidCategory("."));
static_assert(!isValidCategory("yul."));
static_assert(!isValidCategory(".yul"));
static_assert(!isValidCategory("yul..ssa"));
static_assert(!isValidCategory("Yul"));
static_assert(!isValidCategory("yul ssa"));
static_assert(!isValidCategory("yül"));

/// @returns the highest level @a _logger logs at.
unsigned levelOf(Logger const& _logger)
{
	unsigned level = 0;
	while (level < maxLevel && _logger.shouldLog(static_cast<Level>(level + 1)))
		++level;
	return level;
}

struct LoggerFixture
{
	LoggerRegistry registry;
	std::ostringstream out;
};

}

BOOST_FIXTURE_TEST_SUITE(LoggerTest, LoggerFixture)

BOOST_AUTO_TEST_CASE(is_valid_category_agrees_with_regex)
{
	std::regex const categoryPattern(R"([a-z0-9_-]+(\.[a-z0-9_-]+)*)");
	// Every string of length up to 4 over the valid characters, the separator and the nearest invalid
	// neighbour of each character range.
	std::string const alphabet = "az09_-.`{/:A ";
	std::vector<std::string> categories{""};
	for (size_t i = 0; i < categories.size(); ++i)
		if (categories[i].size() < 4)
			for (char const c: alphabet)
				categories.push_back(categories[i] + c);

	for (std::string const& category: categories)
		BOOST_CHECK_MESSAGE(
			isValidCategory(category) == std::regex_match(category, categoryPattern),
			"isValidCategory disagrees with the regex on \"" + category + "\""
		);
}

BOOST_AUTO_TEST_CASE(levels)
{
	Logger const& logger = registry.get("a");
	BOOST_CHECK_EQUAL(levelOf(logger), 0);
	for (Level level = 0; level <= maxLevel; ++level)
	{
		registry.configure({.levels = {{"a", level}}});
		BOOST_CHECK_EQUAL(levelOf(logger), unsigned{level});
		BOOST_CHECK(!logger.shouldLog(0));
		BOOST_CHECK(!logger.shouldLog(maxLevel + 1));
	}
}

BOOST_AUTO_TEST_CASE(longest_matching_prefix_wins)
{
	// Loggers that exist before the configuration and loggers created after it.
	Logger const& yul = registry.get("yul");
	Logger const& shuffler = registry.get("yul.ssa.codetransform.shuffler");
	registry.configure({.levels = {
		{"", 1},
		{"yul", 3},
		{"yul.ssa", 2},
		{"yul.ssa.codetransform.shuffler", 0},
	}});

	BOOST_CHECK_EQUAL(levelOf(yul), 3);
	BOOST_CHECK_EQUAL(levelOf(shuffler), 0);
	BOOST_CHECK_EQUAL(levelOf(registry.get("evmasm")), 1);
	BOOST_CHECK_EQUAL(levelOf(registry.get("yul.ssa2")), 3);
	BOOST_CHECK_EQUAL(levelOf(registry.get("yul.ssa")), 2);
	BOOST_CHECK_EQUAL(levelOf(registry.get("yul.ssa.codetransform")), 2);
	BOOST_CHECK_EQUAL(levelOf(registry.get("yul.ssa.codetransform.shuffler.detail")), 0);
}

BOOST_AUTO_TEST_CASE(configure_replaces_the_configuration)
{
	using Config = LoggerRegistry::Config;
	BOOST_CHECK((registry.config() == Config{.levels = {}, .output = &std::cerr, .timestamps = true}));

	Logger const& logger = registry.get("c");
	Config const config{.levels = {{"", 3}}, .output = &out, .timestamps = false};
	registry.configure(config);
	BOOST_CHECK(registry.config() == config);
	BOOST_CHECK_EQUAL(levelOf(logger), 3);

	registry.configure({.levels = {{"c.child", 1}}});
	BOOST_CHECK((registry.config() == Config{.levels = {{"c.child", 1}}, .output = &std::cerr, .timestamps = true}));
	BOOST_CHECK_EQUAL(levelOf(logger), 0);
	BOOST_CHECK_EQUAL(levelOf(registry.get("c.child")), 1);
}

BOOST_AUTO_TEST_CASE(define_logger_registers_with_singleton)
{
	BOOST_CHECK(ranges::contains(LoggerRegistry::singleton().categories(), "test.logger.static_registration"));
	BOOST_CHECK(&staticLogger == &LoggerRegistry::singleton().get("test.logger.static_registration"));
}

BOOST_AUTO_TEST_CASE(categories_and_prefix_queries)
{
	BOOST_CHECK(!registry.matchesAnyCategory(""));
	registry.get("yul.ssa");
	registry.get("evmasm");
	registry.get("yul");
	BOOST_CHECK(ranges::equal(registry.categories(), std::vector<std::string>{"evmasm", "yul", "yul.ssa"}));

	BOOST_CHECK(registry.matchesAnyCategory(""));
	BOOST_CHECK(registry.matchesAnyCategory("yul"));
	BOOST_CHECK(registry.matchesAnyCategory("yul.ssa"));
	BOOST_CHECK(!registry.matchesAnyCategory("yul.ss"));
	BOOST_CHECK(!registry.matchesAnyCategory("ssa"));
	BOOST_CHECK(!registry.matchesAnyCategory("yul.ssa.child"));
}

BOOST_AUTO_TEST_CASE(output_with_timestamps)
{
	registry.configure({.levels = {{"c", 1}}, .output = &out});
	solLog1(registry.get("c"), "step={} removed={}", "CSE", 42);
	BOOST_CHECK_MESSAGE(
		std::regex_match(out.str(), std::regex(R"(\[[ 0-9]{3}[0-9]\.[0-9]{3}s L1 c\] step=CSE removed=42\n)")),
		out.str()
	);
}

BOOST_AUTO_TEST_CASE(output_without_timestamps_carries_message_level)
{
	registry.configure({.levels = {{"yul.ssa", 3}}, .output = &out, .timestamps = false});
	Logger const& logger = registry.get("yul.ssa");
	solLog2(logger, "x={}", 1);
	solLog3(logger, "y");
	BOOST_CHECK_EQUAL(out.str(), "[L2 yul.ssa] x=1\n[L3 yul.ssa] y\n");
}

BOOST_AUTO_TEST_CASE(arguments_are_only_evaluated_if_logged)
{
	registry.configure({.output = &out, .timestamps = false});
	Logger const& logger = registry.get("d");
	int evaluations = 0;
	auto sideEffect = [&]() { return ++evaluations; };

	solLog1(logger, "{}", sideEffect());
	registry.configure({.levels = {{"d", 1}}, .output = &out, .timestamps = false});
	solLog2(logger, "{}", sideEffect());
	solLog1(logger, "{}", sideEffect());
	BOOST_CHECK_EQUAL(evaluations, 1);
	BOOST_CHECK_EQUAL(out.str(), "[L1 d] 1\n");
}

BOOST_AUTO_TEST_CASE(parse_levels)
{
	BOOST_CHECK((parseLevels("") == Levels{}));
	BOOST_CHECK((
		parseLevels("yul.ssa=2,yul=0,a_b-c.0=3,x=003") ==
		Levels{{"yul.ssa", 2}, {"yul", 0}, {"a_b-c.0", 3}, {"x", 3}}
	));

	std::string const invalidSpec = R"(Expected <prefix>=<level> where <prefix> matches [a-z0-9_-]+(\.[a-z0-9_-]+)*.)";
	std::vector<std::pair<std::string, std::string>> expectedErrors = {
		{"yul", "Invalid log spec 'yul'. " + invalidSpec},
		{"yul=1,", "Invalid log spec ''. " + invalidSpec},
		{",yul=1", "Invalid log spec ''. " + invalidSpec},
		{"=3", "Invalid log spec '=3'. " + invalidSpec},
		{"yul.=1", "Invalid log spec 'yul.=1'. " + invalidSpec},
		{"Yul=1", "Invalid log spec 'Yul=1'. " + invalidSpec},
		{" yul=1", "Invalid log spec ' yul=1'. " + invalidSpec},
		{"😸=1", "Invalid log spec '😸=1'. " + invalidSpec},
		{"yul=1,yul.ssa=2,yul=1", "Repeated category prefix 'yul' in log specs."},
	};
	// Only ASCII digits: not a full-width "１" or an Arabic-Indic "٣".
	for (std::string const level: {"", "4", "256", "-1", "+1", " 1", "1 ", "1.0", "x", "1=2", "😸", "１", "٣"})
		expectedErrors.emplace_back("yul=" + level, "Invalid level '" + level + "'. Expected a number from 0 to 3.");

	for (auto const& [specs, expectedError]: expectedErrors)
	{
		auto const result = parseLevels(specs);
		BOOST_CHECK_EQUAL(result ? "<no error>" : result.error(), expectedError);
	}
}

BOOST_AUTO_TEST_SUITE_END()

}
