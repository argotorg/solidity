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

#include <test/liblangutil/EthdebugResourcesTest.h>
#include <test/libsolidity/util/SoltestErrors.h>

#include <liblangutil/EthdebugSchema.h>
#include <liblangutil/JSONValidation.h>

#include <libsolutil/JSON.h>

#include <boost/throw_exception.hpp>

#include <iterator>
#include <stdexcept>
#include <string>

using namespace solidity;
using namespace solidity::frontend::test;
using namespace solidity::langutil;
using namespace solidity::langutil::ethdebug;
using namespace solidity::langutil::test;
using namespace solidity::util;

namespace
{
std::string const& validateResourcesTestFilename(std::string const& _filename)
{
	if (!_filename.ends_with(".ethdebugjson"))
		BOOST_THROW_EXCEPTION(std::runtime_error(
			"Not an ETHDebug resources test: \"" + _filename + "\". Expected extension: .ethdebugjson."
		));
	return _filename;
}
}

EthdebugResourcesTest::EthdebugResourcesTest(std::string const& _filename):
	TestCase(validateResourcesTestFilename(_filename))
{
	m_source = m_reader.source();
	m_expectation = m_reader.simpleExpectations();
}

TestCase::TestResult EthdebugResourcesTest::run(std::ostream& _stream, std::string const& _linePrefix, bool const _formatted)
{
	Json input;
	std::string parseError;
	if (!jsonParseStrict(m_source, input, &parseError))
	{
		_stream << _linePrefix << "Malformed JSON in test input: " << parseError << '\n';
		return TestResult::FatalError;
	}

	try
	{
		requireObject(input, "resources");
		for (auto const& [name, value]: input.items())
			solRequire(
				name == "types" || name == "pointers",
				schema::UnsupportedEthdebugFeature,
				"resources." + name + " is not supported by the resources reader."
			);
		Json output = Json::object();
		if (input.contains("types"))
			output["types"] = schema::info::typesFromJSON(input.at("types"), "resources.types");
		if (input.contains("pointers"))
			output["pointers"] = schema::info::pointersFromJSON(input.at("pointers"), "resources.pointers");
		Json const changes = Json::diff(input, output);
		if (changes.empty())
			m_obtainedResult = "Input and output are identical.\n";
		else
		{
			m_obtainedResult = "Input and output differ: [\n";
			for (auto operation = changes.begin(); operation != changes.end(); ++operation)
			{
				m_obtainedResult += "    " + jsonCompactPrint(*operation);
				m_obtainedResult += std::next(operation) != changes.end() ? ",\n" : "\n";
			}
			m_obtainedResult += "]\n";
		}
	}
	catch (JSONValidationError const& _error)
	{
		soltestAssert(_error.comment() != nullptr, "Expected a JSON validation error message.");
		m_obtainedResult = "Invalid ETHDebug JSON: " + *_error.comment() + '\n';
	}
	catch (schema::UnsupportedEthdebugFeature const& _error)
	{
		soltestAssert(_error.comment() != nullptr, "Expected an unsupported ETHDebug feature message.");
		m_obtainedResult = "Unsupported ETHDebug input: " + *_error.comment() + '\n';
	}

	return checkResult(_stream, _linePrefix, _formatted);
}
