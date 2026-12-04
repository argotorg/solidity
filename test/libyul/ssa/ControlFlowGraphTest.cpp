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

#include <test/libyul/ssa/ControlFlowGraphTest.h>

#include <test/libyul/Common.h>
#include <test/Common.h>

#include <libyul/backends/evm/ssa/SSACFGBuilder.h>

#include <libyul/backends/evm/ssa/transform/OptimizationPipeline.h>

#include <libyul/AsmAnalysis.h>
#include <libyul/Object.h>
#include <libyul/YulStack.h>

#include <fmt/ranges.h>

#ifdef ISOLTEST
#include <boost/version.hpp>
#if (BOOST_VERSION < 108800)
#include <boost/process.hpp>
#else
#define BOOST_PROCESS_VERSION 1
#include <boost/process/v1/child.hpp>
#include <boost/process/v1/io.hpp>
#include <boost/process/v1/pipe.hpp>
#endif
#endif

using namespace solidity;
using namespace solidity::util;
using namespace solidity::langutil;
using namespace solidity::yul;
using namespace solidity::yul::ssa;
using namespace solidity::yul::test::ssa;
using namespace solidity::frontend;
using namespace solidity::frontend::test;

namespace
{

/// Annotates each block with its interval in the DFS spanning tree, its back edges and its liveness
class LivenessAnnotator: public io::Annotator
{
public:
	explicit LivenessAnnotator(ControlFlowGraphsLiveness const& _liveness): m_liveness(_liveness) {}

	Lines atBlockEntry(FunctionGraphID const _graphID, BlockId const _blockId) const override
	{
		LivenessAnalysis const& liveness = *m_liveness.cfgLiveness[_graphID];
		SSACFG const& cfg = liveness.cfg();
		auto const& dfsTree = liveness.dfsTree();

		Lines lines;
		std::vector<std::string> backEdgeSources;
		for (BlockId const predecessor: cfg.block(_blockId).entries)
			if (dfsTree.backEdge(predecessor, _blockId))
				backEdgeSources.push_back(fmt::format("#{}", predecessor.value));
		if (!backEdgeSources.empty())
			lines.push_back(fmt::format("back edge from: {}", fmt::join(backEdgeSources, ", ")));
		lines.push_back(fmt::format(
			"dfs {}..{}",
			dfsTree.preOrderIndexOf(_blockId),
			dfsTree.maxSubtreePreOrderIndexOf(_blockId)
		));
		// a block uses the shadows that are live on its entry and not on its exit
		ShadowLiveness::ShadowSet usedShadows;
		for (InstId const phi: liveness.liveInShadows(_blockId))
			if (!liveness.liveOutShadows(_blockId).contains(phi))
				usedShadows.insert(phi);
		lines.push_back(formatLiveness("live-in", liveness.liveIn(_blockId), liveness.liveInShadows(_blockId), cfg));
		lines.push_back(formatLiveness("live-out", liveness.liveOut(_blockId), liveness.liveOutShadows(_blockId), cfg));
		lines.push_back(formatLiveness("used", liveness.used(_blockId), usedShadows, cfg));
		return lines;
	}

private:
	static std::string formatLiveness(
		std::string_view const _name,
		LivenessAnalysis::LivenessData const& _values,
		ShadowLiveness::ShadowSet const& _shadows,
		SSACFG const& _cfg
	)
	{
		std::string line = fmt::format("{}:", _name);
		std::string_view separator = " ";
		for (auto const& [value, count]: _values)
		{
			line += fmt::format("{}{}[{}]", separator, value.str(_cfg), count);
			separator = ", ";
		}
		for (InstId const phi: _shadows)
		{
			line += fmt::format("{}^{}[1]", separator, phi.str(_cfg));
			separator = ", ";
		}
		return line;
	}

	ControlFlowGraphsLiveness const& m_liveness;
};

}

std::unique_ptr<TestCase> ControlFlowGraphTest::create(Config const& _config) {
	return std::make_unique<ControlFlowGraphTest>(_config.filename);
}

ControlFlowGraphTest::ControlFlowGraphTest(std::string const& _filename): TestCase(_filename)
{
	m_source = m_reader.source();
	auto dialectName = m_reader.stringSetting("dialect", "evm");
	soltestAssert(dialectName == "evm"); // We only have one dialect now
	m_expectation = m_reader.simpleExpectations();
}

TestCase::TestResult ControlFlowGraphTest::run(std::ostream& _stream, std::string const& _linePrefix, bool const _formatted)
{
	YulStack yulStack = parseYul(m_source);
	solUnimplementedAssert(yulStack.parserResult()->subObjects.empty(), "Tests with subobjects not supported.");

	if (yulStack.hasErrors())
	{
		printYulErrors(yulStack, _stream, _linePrefix, _formatted);
		return TestResult::FatalError;
	}

	auto const* evmDialect = dynamic_cast<EVMDialect const*>(&yulStack.dialect());
	yulAssert(evmDialect);

	std::unique_ptr<yul::ssa::ControlFlowGraphs> controlFlowGraphs = yul::ssa::SSACFGBuilder::build(
		*yulStack.parserResult()->analysisInfo,
		*evmDialect,
		yulStack.parserResult()->code()->root(),
		true
	);
	yul::ssa::transform::optimize(*controlFlowGraphs);
	yul::ssa::ControlFlowGraphsLiveness liveness(*controlFlowGraphs);
	m_obtainedResult = controlFlowGraphs->print(LivenessAnnotator(liveness));

	auto result = checkResult(_stream, _linePrefix, _formatted);

#ifdef ISOLTEST
	char* graphDisplayer = nullptr;
	// The environment variables specify an optional command that will receive the graph encoded in DOT through stdin.
	// Examples for suitable commands are ``dot -Tx11:cairo`` or ``xdot -``.
	if (result == TestResult::Failure)
		// ISOLTEST_DISPLAY_GRAPHS_ON_FAILURE_COMMAND will run on all failing tests (intended for use during modifications).
		graphDisplayer = getenv("ISOLTEST_DISPLAY_GRAPHS_ON_FAILURE_COMMAND");
	else if (result == TestResult::Success)
		// ISOLTEST_DISPLAY_GRAPHS_ON_FAILURE_COMMAND will run on all succeeding tests (intended for use during reviews).
		graphDisplayer = getenv("ISOLTEST_DISPLAY_GRAPHS_ON_SUCCESS_COMMAND");

	if (graphDisplayer)
	{
		if (result == TestResult::Success)
			std::cout << std::endl << m_source << std::endl;
		boost::process::opstream pipe;
		boost::process::child child(graphDisplayer, boost::process::std_in < pipe);

		pipe << controlFlowGraphs->toDot(&liveness);
		pipe.flush();
		pipe.pipe().close();
		if (result == TestResult::Success)
			child.wait();
		else
			child.detach();
	}
#endif

	return result;
}
