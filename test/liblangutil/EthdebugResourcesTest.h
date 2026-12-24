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

#pragma once

#include <test/TestCase.h>

#include <memory>
#include <ostream>
#include <string>

namespace solidity::langutil::test
{

/// Tests JSON round trips for the ETHDebug type and pointer resources.
///
/// Fixtures provide a resources object with type or pointer tables followed by `// ----` and an expectation.
/// A round trip should preserve the input apart from formatting and key order.
/// If serialization normalizes the input, the expectation is the resulting JSON Patch.
/// Rejected input names the error category and the offending JSON path.
class EthdebugResourcesTest: public frontend::test::TestCase
{
public:
	static std::unique_ptr<TestCase> create(Config const& _config)
	{
		return std::make_unique<EthdebugResourcesTest>(_config.filename);
	}
	EthdebugResourcesTest(std::string const& _filename);

	TestResult run(std::ostream& _stream, std::string const& _linePrefix = "", bool const _formatted = false) override;
};

}
