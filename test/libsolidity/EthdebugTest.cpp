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

#include <test/libsolidity/EthdebugTest.h>
#include <test/Common.h>

#include <liblangutil/DebugInfoSelection.h>

#include <libsolidity/interface/OptimiserSettings.h>

#include <boost/throw_exception.hpp>

#include <algorithm>
#include <array>
#include <stdexcept>

using namespace solidity;
using namespace solidity::frontend;
using namespace solidity::frontend::test;
using namespace solidity::langutil;
using namespace std::string_literals;

namespace
{

std::string const* typeReferenceId(Json const& _wrapper)
{
	if (!_wrapper.is_object() || !_wrapper.contains("type"))
		return nullptr;
	bool const hasName = _wrapper.contains("name");
	if (_wrapper.size() != (hasName ? 2u : 1u) || (hasName && !_wrapper.at("name").is_string()))
		return nullptr;

	Json const& reference = _wrapper.at("type");
	if (!reference.is_object() || reference.size() != 1 || !reference.contains("id") || !reference.at("id").is_string())
		return nullptr;
	return &reference.at("id").get_ref<std::string const&>();
}

Json extractTypeIds(Json const& _members)
{
	if (!_members.is_array())
		BOOST_THROW_EXCEPTION(std::runtime_error("'types' filter expects an array of type references."));

	Json ids = Json::array();
	for (auto const& member: _members)
	{
		std::string const* id = typeReferenceId(member);
		if (id == nullptr)
			BOOST_THROW_EXCEPTION(std::runtime_error("'types' filter cannot read this type reference: " + member.dump()));
		ids.push_back(*id);
	}
	return ids;
}

std::optional<std::string> compactTypeReference(Json const& _wrapper)
{
	std::string const* id = typeReferenceId(_wrapper);
	if (id == nullptr || id->contains(':'))
		return std::nullopt;
	if (!_wrapper.contains("name"))
		return *id;

	auto const& name = _wrapper.at("name").get_ref<std::string const&>();
	if (name.contains(':'))
		return std::nullopt;
	return name + ": " + *id;
}

std::optional<Json> compactTypeMembers(Json const& _value)
{
	if (!_value.is_array() || _value.empty())
		return std::nullopt;
	Json members = Json::array();
	for (auto const& member: _value)
	{
		auto compactMember = compactTypeReference(member);
		if (!compactMember.has_value())
			return std::nullopt;
		members.push_back(std::move(*compactMember));
	}
	return members;
}

std::optional<Json> compactSourceRange(Json const& _value)
{
	if (!_value.is_object() || _value.size() != 2 || !_value.contains("source") || !_value.contains("range"))
		return std::nullopt;

	Json const& source = _value.at("source");
	Json const& range = _value.at("range");
	if (
		!source.is_object() || source.size() != 2 ||
		!source.contains("type") || source.at("type") != "source" ||
		!source.contains("id") || !source.at("id").is_number_unsigned() ||
		!range.is_object() || range.size() != 2 ||
		!range.contains("offset") || !range.at("offset").is_number_unsigned() ||
		!range.contains("length") || !range.at("length").is_number_unsigned()
	)
		return std::nullopt;

	return Json("source " + source.at("id").dump() + ", " + range.at("offset").dump() + "+" + range.at("length").dump());
}

std::optional<std::string> compactExpression(Json const& _value)
{
	if (_value.is_string())
	{
		static constexpr std::string_view atomCharacters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_$~-";
		auto const& text = _value.get_ref<std::string const&>();
		if (!text.empty() && text.find_first_not_of(atomCharacters) == std::string::npos)
			return text;
		return std::nullopt;
	}
	if (!_value.is_object() || _value.size() != 1)
		return std::nullopt;
	auto const expression = _value.begin();
	if (expression.key() == "~wordsized" || (expression.key() == "~read" && expression->is_string()))
	{
		auto const operand = compactExpression(*expression);
		if (operand.has_value())
			return expression.key() + "(" + *operand + ")";
		return std::nullopt;
	}

	static constexpr std::array<std::string_view, 7> operators{
		"~sum",
		"~difference",
		"~product",
		"~quotient",
		"~remainder",
		"~keccak256",
		"~concat",
	};
	if (std::ranges::find(operators, expression.key()) == operators.end() || !expression->is_array())
		return std::nullopt;

	std::string result = expression.key() + "(";
	for (auto operand = expression->begin(); operand != expression->end(); ++operand)
	{
		auto const compactOperand = compactExpression(*operand);
		if (!compactOperand.has_value())
			return std::nullopt;
		if (operand != expression->begin())
			result += ", ";
		result += *compactOperand;
	}
	return result + ")";
}

Json compactEthdebugJSON(Json const& _value)
{
	if (_value.is_array())
	{
		Json result = Json::array();
		for (auto const& item: _value)
			result.push_back(compactEthdebugJSON(item));
		return result;
	}
	if (!_value.is_object())
		return _value;

	Json result = Json::object();
	for (auto const& [key, item]: _value.items())
	{
		// Escape literal suffixes so a key in the input cannot masquerade as shorthand.
		if (key.ends_with(" | compact"))
		{
			result[key + " | compact"] = compactEthdebugJSON(item);
			continue;
		}

		std::optional<Json> compactItem;
		if (key == "contains")
			compactItem = compactTypeMembers(item);
		else if (key == "location")
			compactItem = compactSourceRange(item);
		if (!compactItem.has_value())
		{
			auto const reference = compactTypeReference(item);
			if (reference.has_value())
				compactItem = Json(*reference);
		}
		if (!compactItem.has_value() && item.is_object())
		{
			auto const expression = compactExpression(item);
			if (expression.has_value())
				compactItem = Json(*expression);
		}

		if (compactItem.has_value())
			result[key + " | compact"] = std::move(*compactItem);
		else
			result[key] = compactEthdebugJSON(item);
	}
	return result;
}

}

Json EthdebugTest::applyFilter(Json const& _json, std::string_view _filter) const
{
	if (_filter == "compact")
		return compactEthdebugJSON(_json);
	if (_filter == "types")
		return extractTypeIds(_json);
	return JSONExpectationTest::applyFilter(_json, _filter);
}

EthdebugTest::EthdebugTest(std::string const& _filename):
	JSONExpectationTest(_filename)
{
	m_optimise = m_reader.boolSetting("optimize", false);
	m_optimiseYul = m_reader.boolSetting("optimize-yul", false);
	m_useSSACFG = m_reader.boolSetting("compileViaSSACFG", false);

	auto const revertStrings = revertStringsFromString(m_reader.stringSetting("revertStrings", "default"));
	if (!revertStrings)
		BOOST_THROW_EXCEPTION(std::runtime_error("Invalid revertStrings setting."));
	m_revertStrings = *revertStrings;
}

void EthdebugTest::setupCompiler(CompilerStack& _compiler)
{
	AnalysisFramework::setupCompiler(_compiler);

	_compiler.setViaIR(true);
	_compiler.setExperimental(true);
	if (m_useSSACFG)
		_compiler.setViaSSACFG(true);

	DebugInfoSelection selection = DebugInfoSelection::Default();
	selection.enable("ethdebug");
	_compiler.selectDebugInfo(selection);

	_compiler.setMetadataFormat(CompilerStack::MetadataFormat::NoMetadata);
	_compiler.setRevertStringBehaviour(m_revertStrings);

	OptimiserSettings settings = m_optimise ? OptimiserSettings::standard() : OptimiserSettings::minimal();
	if (m_optimiseYul)
		settings.runYulOptimiser = true;
	_compiler.setOptimiserSettings(settings);
}

JSONExpectationTest::PathParts EthdebugTest::splitPath(std::string_view _path) const
{
	if (_path.empty())
		BOOST_THROW_EXCEPTION(std::runtime_error("Empty path in expectation"));
	if (_path[0] == ' ' || _path[0] == '\t')
		BOOST_THROW_EXCEPTION(std::runtime_error(
			"Path must not have leading whitespace: "s.append(_path)
		));

	if (_path[0] == '(')
		return JSONExpectationTest::splitPath(_path);

	if (_path[0] == '.')
	{
		auto const secondDot = _path.find('.', 1);
		if (secondDot == std::string_view::npos)
			return {std::string_view{}, _path.substr(1), std::string_view{}};
		return {
			std::string_view{},
			_path.substr(1, secondDot - 1),
			_path.substr(secondDot + 1)
		};
	}

	auto const colonPos = _path.find(':');
	size_t const searchStart = colonPos == std::string_view::npos ? 0 : colonPos + 1;

	auto const outputDot = _path.find('.', searchStart);
	if (outputDot == std::string_view::npos)
		return {_path, std::string_view{}, std::string_view{}};

	auto const pathDot = _path.find('.', outputDot + 1);
	if (pathDot == std::string_view::npos)
		return {
			_path.substr(0, outputDot),
			_path.substr(outputDot + 1),
			std::string_view{}
		};
	return {
		_path.substr(0, outputDot),
		_path.substr(outputDot + 1, pathDot - outputDot - 1),
		_path.substr(pathDot + 1)
	};
}

std::optional<Json> EthdebugTest::fetchOutput(
	std::string_view _qualifiedContract,
	std::string_view _outputName
) const
{
	if (compiler().state() < CompilerStack::State::CompilationSuccessful)
		return std::nullopt;

	if (_qualifiedContract.empty())
	{
		if (_outputName == "compilation")
			return compiler().ethdebugCompilation();
		if (_outputName == "resources")
			return compiler().ethdebug();
		return std::nullopt;
	}

	if (auto const resolved = resolveContractName(_qualifiedContract))
	{
		if (_outputName == "creation")
			return compiler().ethdebug(*resolved);
		if (_outputName == "runtime")
			return compiler().ethdebugRuntime(*resolved);
		if (_outputName == "contract")
		{
			Json const creation = compiler().ethdebug(*resolved);
			if (creation.is_null() || !creation.contains("contract"))
				return std::nullopt;
			return creation["contract"];
		}
	}
	return std::nullopt;
}

std::optional<std::string> EthdebugTest::resolveContractName(std::string_view _name) const
{
	auto const& contractNames = compiler().contractNames();

	auto const isMatch = [&](std::string const& contractName) {
		return contractName == _name || compiler().contractDefinition(contractName).name() == _name;
	};

	if (std::ranges::count_if(contractNames, isMatch) != 1)
		return std::nullopt;
	return *std::ranges::find_if(contractNames, isMatch);
}
