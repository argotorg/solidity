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
 * Runtime switchable, hierarchical logging for the compiler developers. Not a user-facing facility:
 * user-relevant errors and warnings go through ErrorReporter.
 *
 * Loggers are named hierarchically with '.' separators, e.g. "yul.ssa.stacklayout". Each logger is
 * registered with LoggerRegistry::singleton() by DEFINE_LOGGER during static initialisation, so
 * DEFINE_LOGGER must be used at namespace scope. Every logger starts at level 0 (off) until the
 * CLI configures it.
 * Use the solLog1/solLog2/solLog3 macros at the call sites.
 */
#pragma once

#include <fmt/base.h>

#include <range/v3/view/map.hpp>

#include <chrono>
#include <cstdint>
#include <expected>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <string_view>

namespace solidity::log
{

/// Log verbosity level: Higher values means more verbose
/// 1: major events and summaries
/// 2: per-function detail and optimizer decisions
/// 3: debug dumps
using Level = std::uint8_t;
constexpr Level maxLevel = 3;

/// @returns true if @a _category matches `[a-z0-9_-]+(\.[a-z0-9_-]+)*`.
constexpr bool isValidCategory(std::string_view _category) noexcept
{
	return
		!_category.empty() &&
		_category.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-.") == std::string_view::npos &&
		!_category.starts_with('.') &&
		!_category.ends_with('.') &&
		!_category.contains("..");
}

/// Level per category prefix. A prefix matches a category on whole '.'-separated components. `yul.ssa`
/// matches `yul.ssa` and `yul.ssa.codetransform` but not `yul.ssa2`. The empty prefix matches every category.
/// A logger has the level of the longest prefix that matches its category, or 0 (off) if none does.
using Levels = std::map<std::string, Level>;

class LoggerRegistry;

/// Obtained from LoggerRegistry::get(), which keeps its level up to date.
class Logger
{
public:
	Logger(Logger const&) = delete;
	Logger& operator=(Logger const&) = delete;

	bool shouldLog(Level _level) const noexcept { return _level != 0 && _level <= m_level; }

	template<typename... Args>
	void log(Level _level, fmt::format_string<Args...> _format, Args&&... _args) const
	{
		write(_level, _format.get(), fmt::make_format_args(_args...));
	}

private:
	friend class LoggerRegistry;

	Logger(LoggerRegistry& _registry, std::string_view _category, Level _level):
		m_registry(_registry),
		m_category(_category),
		m_level(_level)
	{}

	/// Writes a line prefixed with "[<seconds>s L<level> <category>] " or "[L<level> <category>] " to the output of the registry.
	void write(Level _level, fmt::string_view _format, fmt::format_args _args) const;

	LoggerRegistry& m_registry;
	std::string const m_category;
	Level m_level;
};

class LoggerRegistry
{
public:
	struct Config
	{
		Levels levels = {};
		std::ostream* output = &std::cerr;
		bool timestamps = true;

		bool operator==(Config const&) const = default;
	};

	/// The registry which is used by `DEFINE_LOGGER` and the CLI.
	static LoggerRegistry& singleton();

	LoggerRegistry() = default;
	LoggerRegistry(LoggerRegistry const&) = delete;
	LoggerRegistry& operator=(LoggerRegistry const&) = delete;

	/// @returns the logger for @a _category.
	Logger const& get(std::string_view _category);

	Config const& config() const { return m_config; }

	/// Replaces the configuration and updates the level of every logger.
	void configure(Config _config);

	/// @returns true if @a _prefix matches at least one registered category.
	bool matchesAnyCategory(std::string_view _prefix) const;

	/// @returns a view of the registered categories in sorted order.
	ranges::input_range auto categories() const { return m_loggers | ranges::views::keys; }

private:
	friend class Logger;

	Level levelFor(std::string_view _category) const;

	std::chrono::steady_clock::time_point const m_startTime = std::chrono::steady_clock::now();
	Config m_config;
	std::map<std::string, std::unique_ptr<Logger>> m_loggers;
};

/// Parses a level written as a decimal number from 0 to maxLevel.
/// @returns the level or an error message.
std::expected<Level, std::string> parseLevel(std::string_view _level);

/// Parses a comma-separated list of `<prefix>=<level>` specs, e.g., "yul=1,yul.ssa=2", where every prefix
/// is a valid category given only once. Does not check that a prefix matches a known category.
/// @returns the levels or an error message.
std::expected<Levels, std::string> parseLevels(std::string_view _specs);

}

/// Defines @a variableName as the logger for @a dottedCategory, which must be a string literal matching
/// `[a-z0-9_-]+(\.[a-z0-9_-]+)*`. Only valid at namespace scope, so that the category is registered with
/// `LoggerRegistry::singleton()` during static initialization.
#define DEFINE_LOGGER(variableName, dottedCategory) \
	namespace \
	{ /* An error here means that DEFINE_LOGGER is not used at namespace scope. */ \
	::solidity::log::Logger const& variableName = \
		::solidity::log::LoggerRegistry::singleton().get(dottedCategory); \
	} \
	static_assert( \
		::solidity::log::isValidCategory(dottedCategory), \
		"Invalid logger category \"" dottedCategory "\": must match [a-z0-9_-]+(\\.[a-z0-9_-]+)*" \
	)

/// Arguments are only evaluated if the logger is enabled at @a level.
#define solLog(logger, level, ...) \
	do \
	{ \
		static_assert( \
			1 <= (level) && (level) <= ::solidity::log::maxLevel, \
			"Log level must be a constant between 1 and solidity::log::maxLevel" \
		); \
		::solidity::log::Logger const& solLogger_ = (logger); \
		if (solLogger_.shouldLog(level)) [[unlikely]] \
			solLogger_.log((level), __VA_ARGS__); \
	} while (0)

#define solLog1(logger, ...) solLog((logger), 1, __VA_ARGS__)
#define solLog2(logger, ...) solLog((logger), 2, __VA_ARGS__)
#define solLog3(logger, ...) solLog((logger), 3, __VA_ARGS__)
