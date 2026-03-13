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
 * @author Christian <c@ethdev.com>
 * @date 2016
 * Framework for executing Solidity contracts and testing them against C++ implementation.
 */

#include <stdexcept>
#include <test/libsolidity/SolidityExecutionFramework.h>

#include <test/libsolidity/util/Common.h>
#include <test/libsolidity/util/CompilerHost.h>
#include <test/libsolidity/util/ContractLookupName.h>
#include <test/libsolidity/util/SoltestErrors.h>

#include <liblangutil/DebugInfoSelection.h>
#include <liblangutil/Exceptions.h>
#include <liblangutil/SourceReferenceFormatter.h>
#include <libyul/Exceptions.h>
#include <libsolidity/interface/input/CompilerInput.h>
#include <libsolidity/interface/output/CompilerOutput.h>

#include <boost/test/framework.hpp>

#include <range/v3/algorithm.hpp>
#include <range/v3/algorithm/find_if.hpp>
#include <range/v3/view/filter.hpp>
#include <range/v3/view/transform.hpp>

#include <iostream>
#include <memory>
#include <optional>

using namespace solidity;
using namespace solidity::frontend;
using namespace solidity::frontend::test;
using namespace solidity::langutil;

namespace
{
	/// @param _error The deserialized JSON error to convert.
	/// @returns the equivalent internal langutil error.
	std::shared_ptr<const langutil::Error> convertError(output::Error const& _error)
	{
		return std::make_shared<const langutil::Error>(_error.toInternalError());
	}

	/// @param _addresses The deployed library addresses keyed by the library's fully-qualified name.
	/// @returns the libraries in the standard JSON per-source "settings.libraries" shape.
	input::Libraries convertLibraryAddresses(std::map<std::string, Address> const& _addresses)
	{
		input::Libraries libraries;
		for (auto const& [qualifiedName, address]: _addresses)
		{
			ContractLookupName const lookupName{qualifiedName};
			auto const sourceName = input::SourceName{lookupName.source.value_or("")};
			auto const libraryName = input::LibraryName{lookupName.contract};
			libraries[sourceName][libraryName] = "0x" + address.hex();
		}
		return libraries;
	}

	/// @param _settings The internal optimizer settings to translate.
	/// @returns the equivalent JSON "settings.optimizer" block.
	input::Optimizer buildOptimizerSettings(OptimiserSettings const& _settings)
	{
		input::OptimizerDetails details{};
		details.peephole = _settings.runPeephole;
		details.inliner = _settings.runInliner;
		details.jumpdestRemover = _settings.runJumpdestRemover;
		details.orderLiterals = _settings.runOrderLiterals;
		details.deduplicate = _settings.runDeduplicate;
		details.cse = _settings.runCSE;
		details.constantOptimizer = _settings.runConstantOptimiser;
		details.simpleCounterForLoopUncheckedIncrement = _settings.simpleCounterForLoopUncheckedIncrement;
		details.yul = _settings.runYulOptimiser;

		// The compiler rejects yulDetails with a nonempty optimizerSteps
		// sequence when the Yul optimizer is disabled, so only assign it when enabled.
		if (_settings.runYulOptimiser)
		{
			input::YulOptimizerDetails yulDetails{};
			yulDetails.stackAllocation = _settings.optimizeStackAllocation;
			yulDetails.optimizerSteps = _settings.yulOptimiserSteps;
			details.yulDetails = yulDetails;
		}

		input::Optimizer optimizer{};
		optimizer.enabled = false;
		optimizer.runs = _settings.expectedExecutionsPerDeployment;
		optimizer.details = details;

		return optimizer;
	}

	/// @param _appendCBOR Whether the CBOR metadata is appended to the bytecode.
	/// @param _metadataHash The metadata hash method to use.
	/// @returns the equivalent JSON "settings.metadata" block.
	input::Metadata buildMetadataHashSettings(bool _appendCBOR, MetadataHash const& _metadataHash)
	{
		input::Metadata metadata{};
		metadata.appendCBOR = _appendCBOR;
		if (_appendCBOR)
			metadata.bytecodeHash = _metadataHash;
		return metadata;
	}

	/// @param _name The (optionally source-qualified) contract name given by the test.
	/// @param _mainSourceName The framework's main source name.
	/// @returns the lookup name for @p _name, with @p _mainSourceName substituted for
	/// names that carry no source prefix (unqualified ones, or empty ones like ":C").
	ContractLookupName resolveLookupName(
		std::string_view _name,
		std::optional<std::string> const& _mainSourceName
	)
	{
		ContractLookupName const parsed{_name};
		if (parsed.source.value_or("").empty())
			return ContractLookupName{std::string{_mainSourceName.value_or("")}, parsed.contract};
		return parsed;
	}
}

bytes SolidityExecutionFramework::multiSourceCompileContract(
	std::map<std::string, std::string> const& _sourceCode,
	std::string const& _contractName,
	std::map<std::string, Address> const& _libraryAddresses,
	std::optional<std::string> const& _mainSourceName
)
{
	if (_mainSourceName.has_value())
		solAssert(_sourceCode.find(_mainSourceName.value()) != _sourceCode.end(), "");

	auto sourceContents = withPreamble(_sourceCode);
	auto sources = sourceContents | ranges::views::transform([&](auto const& source) {
		return std::pair{input::SourceName{source.first}, input::Source{.content = source.second}};
	}) | ranges::to<input::Sources>();

	m_compilerInput.sources = sources;
	if (!m_compilerInput.settings)
		m_compilerInput.settings = input::Settings{};
	// Auto-enable experimental mode if required but not set by the framework (e.g. `SolidityEndToEndTests`).
	if (!m_compilerInput.settings->experimental.has_value() && m_evmVersion.isExperimental())
		m_compilerInput.settings->experimental = true;
	m_compilerInput.settings->optimizer = buildOptimizerSettings(m_optimiserSettings);
	m_compilerInput.settings->evmVersion = m_evmVersion;
	m_compilerInput.settings->viaIR = m_compileViaYul;
	m_compilerInput.settings->viaSSACFG = m_compileViaSSACFG;
	m_compilerInput.settings->debug = input::Debug{
		.revertStrings = m_revertStrings
	};
	m_compilerInput.settings->metadata = buildMetadataHashSettings(m_appendCBORMetadata, m_metadataHash);
	m_compilerInput.settings->libraries = convertLibraryAddresses(_libraryAddresses);
	m_compilerInput.settings->outputSelection = input::OutputSelection{
		{input::SourceName{"*"},
			{{input::ContractName{"*"}, {
				"abi",
				"evm.bytecode.object",
				"evm.bytecode.linkReferences",
				"evm.methodIdentifiers",
				"evm.gasEstimates",
				"metadata"
			}}}}
	};

	CompilerOutputExt const& output = m_compiler.compile(m_compilerInput);
	if (!output.success())
	{
		// The testing framework expects an exception for "unimplemented" yul IR generation.
		auto codeGenError = ranges::find_if(output.errors(), [](auto const& e) {
			return e.type == langutil::Error::Type::CodeGenerationError;
		});

		if (m_compileViaYul && codeGenError != output.errors().end())
			BOOST_THROW_EXCEPTION(*convertError(*codeGenError));

		auto errors = output.errors() | ranges::views::transform(convertError) | ranges::to<langutil::ErrorList>();
		for (auto const& [name, code]: m_compilerInput.sources)
			fmt::print("\n{}\n", SourceReferenceFormatter::formatErrorInformation(
				errors,
				SingletonCharStreamProvider{CharStream{code.content.value_or(""), name.value}},
				true,
				false
			));

		BOOST_ERROR("Compiling contract failed");
	}

	// Qualify the given contract name with the main source when it carries none.
	auto const* contract = output.contract(resolveLookupName(_contractName, _mainSourceName));
	soltestAssert(contract);

	auto const* linked = std::get_if<output::LinkedBytecode>(&contract->evm.bytecode.object);
	soltestAssert(
		linked,
		"Contract '" + _contractName + "' is unlinked (library placeholders present); libraries"
		" must be deployed first and their addresses passed as libraryAddresses."
	);

	if (m_showMetadata)
		std::cout << "metadata: " << contract->metadata << std::endl;

	return *linked;
}

bytes SolidityExecutionFramework::compileContract(
	std::string const& _sourceCode,
	std::string const& _contractName,
	std::map<std::string, Address> const& _libraryAddresses
)
{
	return multiSourceCompileContract(
		{{"", _sourceCode}},
		_contractName,
		_libraryAddresses,
		std::nullopt
	);
}
