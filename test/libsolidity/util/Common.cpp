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

#include <test/libsolidity/util/Common.h>

#include <regex>

using namespace solidity;
using namespace solidity::frontend;

std::string test::withPreamble(std::string const& _sourceCode)
{
	static std::string const versionPragma = "pragma solidity >=0.0;\n";
	static std::string const licenseComment = "// SPDX-License-Identifier: GPL-3.0\n";

	// NOTE: This check is intentionally loose to match weird cases.
	// We can manually adjust a test case where this causes problem.
	bool licenseMissing = _sourceCode.find("SPDX-License-Identifier:") == std::string::npos;

	return
		versionPragma +
		(licenseMissing ? licenseComment : "") +
		_sourceCode;
}

StringMap test::withPreamble(StringMap _sources)
{
	for (auto&& [sourceName, source]: _sources)
		source = withPreamble(source);

	return _sources;
}

std::string test::stripPreReleaseWarning(std::string const& _stderrContent)
{
	static std::regex const preReleaseWarningRegex{
		R"(Warning( \(3805\))?: This is a pre-release compiler version, please do not use it in production\.\n)"
		R"((\n)?)"
	};
	static std::regex const noOutputRegex{
		R"(Compiler run successful, no output requested\.\n)"
	};

	std::string output = std::regex_replace(_stderrContent, preReleaseWarningRegex, "");
	return std::regex_replace(std::move(output), noOutputRegex, "");
}

void test::eachInstruction(bytes const& _mem, langutil::EVMVersion _evmVersion, std::function<void(evmasm::Instruction)> const& _onInstruction)
{
	for (auto it = _mem.begin(); it < _mem.end(); ++it)
	{
		evmasm::Instruction const instr{*it};
		_onInstruction(instr);
		if (isValidInstruction(instr) && _evmVersion.hasOpcode(instr))
		{
			it += std::min(
				std::distance(it, _mem.end()) - 1,
				static_cast<bytes::difference_type>(instructionInfo(instr, _evmVersion).additional)
			);
		}
	}
}
