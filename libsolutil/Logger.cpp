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

#include <libsolutil/Logger.h>

#include <libsolutil/StringUtils.h>

#include <fmt/format.h>

#include <range/v3/algorithm/any_of.hpp>

#include <functional>
#include <optional>
#include <ranges>
#include <utility>

using namespace solidity;
using namespace solidity::log;

namespace
{

bool prefixMatches(std::string_view _prefix, std::string_view _category)
{
	return _prefix.empty() || (
		_category.starts_with(_prefix) &&
		(_category.size() == _prefix.size() || _category[_prefix.size()] == '.')
	);
}

}

LoggerRegistry& LoggerRegistry::singleton()
{
	static LoggerRegistry registry;
	return registry;
}

Logger const& LoggerRegistry::get(std::string_view _category)
{
	std::unique_ptr<Logger>& logger = m_loggers[std::string(_category)];
	if (!logger)
		logger.reset(new Logger(*this, _category, levelFor(_category)));
	return *logger;
}

void LoggerRegistry::configure(Config _config)
{
	m_config = std::move(_config);
	for (auto& [category, logger]: m_loggers)
		logger->m_level = levelFor(category);
}

bool LoggerRegistry::matchesAnyCategory(std::string_view _prefix) const
{
	return ranges::any_of(categories(), std::bind_front(prefixMatches, _prefix));
}

Level LoggerRegistry::levelFor(std::string_view _category) const
{
	Level level = 0;
	// The prefixes that match a category are prefixes of each other, so the sorted map visits the
	// longest one last.
	for (auto const& [prefix, prefixLevel]: m_config.levels)
		if (prefixMatches(prefix, _category))
			level = prefixLevel;
	return level;
}

void Logger::write(Level _level, fmt::string_view _format, fmt::format_args _args) const
{
	LoggerRegistry::Config const& config = m_registry.m_config;
	std::chrono::duration<double> const elapsed = std::chrono::steady_clock::now() - m_registry.m_startTime;
	std::string const timestamp = config.timestamps ? fmt::format("{:8.3f}s ", elapsed.count()) : "";
	*config.output << fmt::format("[{}L{} {}] ", timestamp, _level, m_category);
	*config.output << fmt::vformat(_format, _args) << std::endl;
}

std::expected<Level, std::string> log::parseLevel(std::string_view _level)
{
	std::optional<Level> const level = solidity::util::parseArithmetic<Level>(_level);
	if (!level || *level > maxLevel)
		return std::unexpected(fmt::format("Invalid level '{}'. Expected a number from 0 to {}.", _level, maxLevel));
	return *level;
}

std::expected<Levels, std::string> log::parseLevels(std::string_view _specs)
{
	Levels levels;
	for (auto const part: _specs | std::views::split(','))
	{
		std::string_view const spec(part.begin(), part.end());
		size_t const separator = spec.find('=');
		std::string_view const prefix = spec.substr(0, separator);
		if (separator == std::string_view::npos || !isValidCategory(prefix))
			return std::unexpected(fmt::format(
				"Invalid log spec '{}'. "
				"Expected <prefix>=<level> where <prefix> matches [a-z0-9_-]+(\\.[a-z0-9_-]+)*.",
				spec
			));
		std::expected<Level, std::string> const level = parseLevel(spec.substr(separator + 1));
		if (!level)
			return std::unexpected(level.error());
		if (!levels.emplace(prefix, *level).second)
			return std::unexpected(fmt::format("Repeated category prefix '{}' in log specs.", prefix));
	}
	return levels;
}
