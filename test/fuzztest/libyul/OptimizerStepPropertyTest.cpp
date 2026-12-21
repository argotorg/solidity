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

/// Property test for the shape of the IR that Yul optimizer steps leave behind
///
/// Generates a program and runs a random sequence of optimizer steps on it, followed by one of the steps in
/// shapeChecks. Steps that need other steps to run before them get those first. The test then checks that the
/// result:
///   - passes the analyzer
///   - declares every name only once
///   - has the shape the last step promises:
///       - FunctionHoister (h): all function definitions are at the end of the outermost block
///       - FunctionGrouper (g): the outermost block is a block followed by function definitions only, and no
///         function is defined anywhere else
///       - ForLoopInitRewriter (o): no loop has an initializer
///       - ExpressionSplitter (x): the conditions of ifs, the expressions of switches and the arguments of
///         calls are variables, except in loop conditions and for the literal arguments of builtins
///
/// The checks deliberately do not call the analyses the steps are built on, so that a bug there is not checked
/// against itself
///
/// Limitations:
///   - nothing is executed: a step that keeps the shape but changes the behaviour passes
///   - the programs only have what YulProgramGenerator.h generates: see the limitations listed there

#include <test/fuzztest/libyul/OptimizerStepSequence.h>
#include <test/fuzztest/libyul/YulProgramGenerator.h>

#include <libyul/AST.h>
#include <libyul/AsmAnalysis.h>
#include <libyul/AsmAnalysisInfo.h>
#include <libyul/AsmPrinter.h>
#include <libyul/Dialect.h>
#include <libyul/Exceptions.h>
#include <libyul/Object.h>
#include <libyul/Utilities.h>
#include <libyul/YulStack.h>
#include <libyul/optimiser/ASTWalker.h>
#include <libyul/optimiser/ExpressionSplitter.h>
#include <libyul/optimiser/ForLoopInitRewriter.h>
#include <libyul/optimiser/FunctionGrouper.h>
#include <libyul/optimiser/FunctionHoister.h>
#include <libyul/optimiser/Suite.h>

#include <libsolutil/Exceptions.h>

#include <boost/exception/diagnostic_information.hpp>

#include <fuzztest/fuzztest.h>
#include <gtest/gtest.h>

#include <fmt/format.h>

#include <range/v3/algorithm/count_if.hpp>
#include <range/v3/range/conversion.hpp>
#include <range/v3/view/map.hpp>

#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

using namespace solidity;
using namespace solidity::yul;

namespace solidity::yul::test
{

namespace
{

using ShapeCheck = std::function<std::optional<std::string>(Dialect const&, Block const&)>;

constexpr std::size_t maxRandomSteps = 12;

class ShapeChecker: public ASTWalker
{
public:
	/// @returns the first violation of the shape in @a _ast, if there is one
	std::optional<std::string> firstViolation(Block const& _ast)
	{
		(*this)(_ast);
		return m_violation;
	}

protected:
	void report(std::string _violation)
	{
		if (!m_violation)
			m_violation = std::move(_violation);
	}

private:
	std::optional<std::string> m_violation;
};

class NamesDeclaredOnce: public ShapeChecker
{
public:
	using ASTWalker::operator();
	void operator()(VariableDeclaration const& _declaration) override
	{
		for (NameWithDebugData const& variable: _declaration.variables)
			declare(variable.name);
		ASTWalker::operator()(_declaration);
	}
	void operator()(FunctionDefinition const& _function) override
	{
		declare(_function.name);
		for (NameWithDebugData const& variable: _function.parameters)
			declare(variable.name);
		for (NameWithDebugData const& variable: _function.returnVariables)
			declare(variable.name);
		ASTWalker::operator()(_function);
	}

private:
	void declare(YulName const& _name)
	{
		if (!m_declared.insert(_name).second)
			report(fmt::format("{} is declared more than once", _name.str()));
	}

	std::unordered_set<YulName> m_declared;
};

class FunctionsInOutermostBlock: public ShapeChecker
{
public:
	using ASTWalker::operator();
	void operator()(Block const& _block) override
	{
		yulAssert(m_blockDepth < std::numeric_limits<size_t>::max());
		++m_blockDepth;
		ASTWalker::operator()(_block);
		yulAssert(m_blockDepth > 0);
		--m_blockDepth;
	}
	void operator()(FunctionDefinition const& _function) override
	{
		if (m_blockDepth != 1)
			report(fmt::format("function {} is not in the outermost block", _function.name.str()));
		ASTWalker::operator()(_function);
	}

private:
	std::size_t m_blockDepth = 0;
};

class NoLoopInitializers: public ShapeChecker
{
public:
	explicit NoLoopInitializers(Dialect const& _dialect): m_dialect(_dialect) {}

	using ASTWalker::operator();
	void operator()(ForLoop const& _loop) override
	{
		if (!_loop.pre.statements.empty())
			report(fmt::format(
				"the loop with condition {} has an initializer: {}",
				std::visit(AsmPrinter{m_dialect}, *_loop.condition),
				AsmPrinter{m_dialect}(_loop.pre)
			));
		ASTWalker::operator()(_loop);
	}

private:
	Dialect const& m_dialect;
};

class OperandsAreVariables: public ShapeChecker
{
public:
	explicit OperandsAreVariables(Dialect const& _dialect): m_dialect(_dialect) {}

	using ASTWalker::operator();
	void operator()(FunctionCall const& _call) override
	{
		BuiltinFunction const* builtin = resolveBuiltinFunction(_call.functionName, m_dialect);
		for (std::size_t i = 0; i < _call.arguments.size(); ++i)
		{
			// Some builtins require literals for certain arguments
			bool const mustBeLiteral = builtin && builtin->literalArgument(i);
			if (!mustBeLiteral)
				requireVariable(_call.arguments[i], "an argument of a call");
		}
	}
	void operator()(If const& _if) override
	{
		requireVariable(*_if.condition, "the condition of an if");
		(*this)(_if.body);
	}
	void operator()(Switch const& _switch) override
	{
		requireVariable(*_switch.expression, "the expression of a switch");
		for (Case const& switchCase: _switch.cases)
			(*this)(switchCase.body);
	}
	void operator()(ForLoop const& _loop) override
	{
		// The step leaves the condition alone: there is no place to move its parts to
		(*this)(_loop.pre);
		(*this)(_loop.body);
		(*this)(_loop.post);
	}

private:
	void requireVariable(Expression const& _expression, char const* _role)
	{
		if (!std::holds_alternative<Identifier>(_expression))
			report(fmt::format("{} is not a variable: {}", _role, std::visit(AsmPrinter{m_dialect}, _expression)));
	}

	Dialect const& m_dialect;
};

/// Checks that all function definitions are at the end of the outermost block
std::optional<std::string> functionsNotHoisted(Block const& _ast)
{
	bool seenFunction = false;
	for (Statement const& statement: _ast.statements)
		if (std::holds_alternative<FunctionDefinition>(statement))
			seenFunction = true;
		else if (seenFunction)
			return "a function definition is not at the end of the outermost block";
	return FunctionsInOutermostBlock{}.firstViolation(_ast);
}

/// Counts instead of scanning by position, so that it is not a copy of FunctionGrouper::alreadyGrouped
std::optional<std::string> functionsNotGrouped(Block const& _ast)
{
	auto const isNonFunction = [](Statement const& _statement) {
		return !std::holds_alternative<FunctionDefinition>(_statement);
	};
	auto const nonFunctions = ranges::count_if(_ast.statements, isNonFunction);
	if (nonFunctions != 1)
		return fmt::format(
			"the outermost block has {} statements that are not function definitions instead of one block",
			nonFunctions
		);
	if (!std::holds_alternative<Block>(_ast.statements.front()))
		return "the first statement of the outermost block is not a block";
	return FunctionsInOutermostBlock{}.firstViolation(_ast);
}

char abbreviation(std::string const& _stepName)
{
	return OptimiserSuite::stepNameToAbbreviationMap().at(_stepName);
}

std::map<char, ShapeCheck> const shapeChecks{
	{
		abbreviation(FunctionHoister::name),
		[](Dialect const&, Block const& _ast) { return functionsNotHoisted(_ast); }
	},
	{
		abbreviation(FunctionGrouper::name),
		[](Dialect const&, Block const& _ast) { return functionsNotGrouped(_ast); }
	},
	{
		abbreviation(ForLoopInitRewriter::name),
		[](Dialect const& _dialect, Block const& _ast) { return NoLoopInitializers{_dialect}.firstViolation(_ast); }
	},
	{
		abbreviation(ExpressionSplitter::name),
		[](Dialect const& _dialect, Block const& _ast) { return OperandsAreVariables{_dialect}.firstViolation(_ast); }
	},
};

/// Runs @a _steps and then @a _checkedStep on @a _source, with the steps these need before them, and asserts
/// that the result has the shape that @a _checkedStep promises, passes the analyzer and declares every name once
void checkShape(std::string const& _source, std::string const& _steps, char const _checkedStep)
{
	YulStack stack;
	ASSERT_TRUE(stack.parseAndAnalyze("source", _source)) << _source;
	std::shared_ptr<Object const> const object = stack.parserResult();
	ASSERT_TRUE(object && object->hasCode() && object->analysisInfo) << _source;
	Dialect const& dialect = *object->dialect();

	std::string const steps = _steps + _checkedStep;
	std::string const sequence = prerequisitesOf(steps) + steps;
	Block const ast = runSteps(*object, sequence);
	auto const context = [&] {
		return fmt::format("steps: {}\nresult:\n{}\nsource:\n{}", sequence, AsmPrinter{dialect}(ast), _source);
	};

	// The analyzer reports errors by throwing a yulAssert: catch it here, where the result and the steps can be printed
	try
	{
		AsmAnalyzer::analyzeStrictAssertCorrect(dialect, ast, object->summarizeStructure());
	}
	catch (util::Exception const& _exception)
	{
		FAIL() << "The result does not pass the analyzer: " << _exception.what() << "\n" << context();
	}

	// runSteps disambiguates only once, before the first step, so every step has to keep the names unique for the next
	std::optional<std::string> const redeclared = NamesDeclaredOnce{}.firstViolation(ast);
	ASSERT_FALSE(redeclared.has_value()) << *redeclared << "\n" << context();

	// Only the shape of the checked step: the random steps before it may undo the shapes of the steps before them
	std::optional<std::string> const violation = shapeChecks.at(_checkedStep)(dialect, ast);
	ASSERT_FALSE(violation.has_value()) << fmt::format(
		"The result does not have the shape that step {} promises: {}\n{}",
		_checkedStep,
		*violation,
		context()
	);
}

struct FuzzInput
{
	std::vector<Instruction> instructions;
	std::string randomSteps;
	char checkedStep;
};

auto inputDomain()
{
	return fuzztest::StructOf<FuzzInput>(
		instructionsDomain(),
		stepsDomain(maxRandomSteps),
		fuzztest::ElementOf(shapeChecks | ranges::views::keys | ranges::to<std::vector>)
	);
}

}

static void StepsLeavePromisedShape(FuzzInput const& _input)
{
	std::string const source = buildProgram(_input.instructions);
	try
	{
		checkShape(source, _input.randomSteps, _input.checkedStep);
	}
	catch (...)
	{
		FAIL() << fmt::format(
			"Exception: {}\nrandom steps: {}\nchecked step: {}\nsource:\n{}",
			boost::current_exception_diagnostic_information(),
			_input.randomSteps,
			_input.checkedStep,
			source
		);
	}
}

FUZZ_TEST(OptimizerStepProperty, StepsLeavePromisedShape)
	.WithDomains(inputDomain());

/// For each checked step, checks that the code breaks the step's shape, and that running just that step, with the
/// steps it needs before it, leaves the result checkShape expects
TEST(OptimizerStepProperty, EachStepEstablishesItsShape)
{
	std::string const source = R"({
		let a := calldataload(0)
		for { let i := add(a, mload(a)) } lt(i, add(a, 3)) { i := add(i, mload(i)) } {
			function inner(p) -> r {
				r := add(p, sload(mul(p, 2)))
				if lt(sload(r), mload(p)) { r := 1 }
			}
			a := inner(add(a, sload(i)))
		}
		switch mload(add(a, 1))
		case 0 { a := 2 }
		default { a := mul(a, 3) }
		sstore(a, add(a, mload(a)))
		function unused() {
			revert(0, 0)
			sstore(0, 0)
		}
	})";
	YulStack stack;
	ASSERT_TRUE(stack.parseAndAnalyze("source", source));
	std::shared_ptr<Object const> const object = stack.parserResult();
	Block const unchanged = runSteps(*object, "");

	for (auto const& [step, firstViolation]: shapeChecks)
	{
		EXPECT_TRUE(firstViolation(*object->dialect(), unchanged).has_value())
			<< "the code already has the shape of step " << step;
		EXPECT_NO_FATAL_FAILURE(checkShape(source, "", step)) << step;
	}
}

/// Runs no step, only the checkers, each on small code that has the shape or breaks it in one particular way
TEST(OptimizerStepProperty, CheckersCatchEachViolation)
{
	struct CheckerCase
	{
		char const* step;
		char const* source;
		/// Part of the reported violation, if there must be one
		std::optional<std::string_view> violation;
	};
	std::vector<CheckerCase> const cases{
		{FunctionHoister::name, "{ { function f() {} } }", "is not in the outermost block"},
		{FunctionHoister::name, "{ function f() {} let x := 1 }", "is not at the end of the outermost block"},
		{FunctionHoister::name, "{ let x := 1 function f() {} let y := 2 function g() {} }", "is not at the end of the outermost block"},
		{FunctionHoister::name, "{ let x := 1 function f() {} function g() {} }", std::nullopt},
		{FunctionGrouper::name, "{ let x := 1 function f() {} }", "the first statement of the outermost block is not a block"},
		{FunctionGrouper::name, "{ function f() {} {} }", "the first statement of the outermost block is not a block"},
		{FunctionGrouper::name, "{ {} let x := 1 function f() {} }", "has 2 statements that are not function definitions"},
		{FunctionGrouper::name, "{ function f() {} }", "has 0 statements that are not function definitions"},
		{FunctionGrouper::name, "{ { function f() {} } function g() {} }", "function f is not in the outermost block"},
		{FunctionGrouper::name, "{ { { function f() {} } } }", "function f is not in the outermost block"},
		{FunctionGrouper::name, "{ {} function f() { function g() {} } }", "function g is not in the outermost block"},
		{FunctionGrouper::name, "{ {} function f() {} }", std::nullopt},
		{
			ForLoopInitRewriter::name,
			"{ for { let i := 0 } lt(i, 3) { i := add(i, 1) } {} }",
			"the loop with condition lt(i, 3) has an initializer: { let i := 0 }"
		},
		{ExpressionSplitter::name, "{ let x := calldatasize() sstore(x, add(x, x)) }", "an argument of a call is not a variable: add(x, x)"},
		{ExpressionSplitter::name, "{ let x := calldatasize() sstore(x, 1) }", "an argument of a call is not a variable: 1"},
		{ExpressionSplitter::name, "{ if calldatasize() {} }", "the condition of an if is not a variable"},
		{ExpressionSplitter::name, "{ switch calldatasize() case 0 {} default {} }", "the expression of a switch is not a variable"},
		{ExpressionSplitter::name, "{ for {} lt(calldatasize(), 3) {} {} }", std::nullopt},
		{ExpressionSplitter::name, "{ let x := linkersymbol(\"a\") sstore(x, x) }", std::nullopt},
	};
	for (CheckerCase const& checkerCase: cases)
	{
		SCOPED_TRACE(fmt::format("step {}, source: {}", checkerCase.step, checkerCase.source));
		YulStack stack;
		ASSERT_TRUE(stack.parseAndAnalyze("source", checkerCase.source));
		std::shared_ptr<Object const> const object = stack.parserResult();
		std::optional<std::string> const found =
			shapeChecks.at(abbreviation(checkerCase.step))(*object->dialect(), runSteps(*object, ""));
		if (checkerCase.violation)
			EXPECT_TRUE(found && found->contains(*checkerCase.violation)) << found.value_or("no violation found");
		else
			EXPECT_FALSE(found.has_value()) << *found;
	}
}

/// Checks the parsed code directly: runSteps would disambiguate away the duplicate name
TEST(OptimizerStepProperty, NamesDeclaredOnceCatchesRedeclaration)
{
	YulStack stack;
	ASSERT_TRUE(stack.parseAndAnalyze("source", "{ { let x } { let x } }"));
	std::optional<std::string> const redeclared = NamesDeclaredOnce{}.firstViolation(stack.parserResult()->code()->root());
	ASSERT_TRUE(redeclared.has_value());
	EXPECT_TRUE(redeclared->contains("x is declared more than once")) << *redeclared;
}

}
