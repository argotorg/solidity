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
 * Structurally mirrors the standard-JSON input contract (the compiler's only JSON
 * I/O format, referred to simply as "JSON" below) in native C++ types; the JSON
 * mapping is confined to CompilerInputJSON.h. The JSON contract is documented in
 * the compiler's JSON I/O description:
 * https://docs.soliditylang.org/en/latest/using-the-compiler.html#compiler-input-and-output-json-description
 */

#pragma once

#include <libsolutil/JSON.h>
#include <libsolutil/TypedString.h>

#include <liblangutil/EVMVersion.h>
#include <libsolutil/EnumStrings.h>

#include <libsolidity/interface/MetadataHash.h>
#include <libsolidity/interface/DebugSettings.h>

#include <array>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace solidity::frontend::input
{

/// The name of a library, as referenced from the source unit.
using LibraryName = util::TypedString<struct LibraryNameTag>;
/// The name of a source unit, e.g. "file.sol".
using SourceName = util::TypedString<struct SourceNameTag>;
/// The name of a contract, as referenced per source unit.
using ContractName = util::TypedString<struct ContractNameTag>;

struct YulOptimizerDetails
{
	/// When omitted: true (if Yul optimizer is enabled).
	std::optional<bool> stackAllocation = std::nullopt;
	/// Optimization step sequence in the form "<main sequence>:<cleanup sequence>".
	/// Without the ':' delimiter it is interpreted as the main sequence, with the
	/// default cleanup sequence. Some hard-coded steps always run even for empty
	/// sequences. See the docs for the full syntax.
	/// When omitted: the default optimization sequence.
	std::optional<std::string> optimizerSteps = std::nullopt;
};

struct OptimizerDetails
{
	/// Peephole optimizer (opcode-based). Always runs, even with the optimizer
	/// disabled, unless explicitly disabled here.
	/// When omitted: true.
	std::optional<bool> peephole = std::nullopt;
	/// Inliner (opcode-based).
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> inliner = std::nullopt;
	/// Unused JUMPDEST remover (opcode-based). Always runs, even with the optimizer
	/// disabled, unless explicitly disabled here.
	/// When omitted: true.
	std::optional<bool> jumpdestRemover = std::nullopt;
	/// Literal reordering (codegen-based).
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> orderLiterals = std::nullopt;
	/// Block deduplicator (opcode-based).
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> deduplicate = std::nullopt;
	/// Common subexpression elimination (opcode-based).
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> cse = std::nullopt;
	/// Constant optimizer (opcode-based).
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> constantOptimizer = std::nullopt;
	/// Unchecked loop increment (codegen-based). Always runs, even with the
	/// optimizer disabled, unless explicitly disabled here.
	/// When omitted: true.
	std::optional<bool> simpleCounterForLoopUncheckedIncrement = std::nullopt;
	/// Yul optimizer.
	/// When omitted: true (when optimization is enabled).
	std::optional<bool> yul = std::nullopt;
	/// Tuning options for the Yul optimizer.
	std::optional<YulOptimizerDetails> yulDetails = std::nullopt;
};

struct Optimizer
{
	/// Turn on the optimizer. Only affects the defaults of the components in "details".
	/// When omitted: false.
	std::optional<bool> enabled = std::nullopt;
	/// Optimize for how many times you intend to run the code.
	/// When omitted: 200.
	std::optional<size_t> runs = std::nullopt;
	/// State of all optimizer components.
	std::optional<OptimizerDetails> details = std::nullopt;
};

struct Debug
{
	/// How to treat revert (and require) reason strings (JSON values given by
	/// RevertStrings). Note that "strip" cannot remove custom errors and
	/// "verboseDebug" is not implemented yet.
	/// When omitted: RevertStrings::Default.
	std::optional<RevertStrings> revertStrings = std::nullopt;
	/// How much extra debug information to include in comments in the produced
	/// EVM assembly and Yul code. Available components are: location, snippet,
	/// ast-id, ethdebug, and * (wildcard for all non-experimental components).
	/// Selecting "snippet" without "location" or "ethdebug" without "ast-id" is an error.
	/// When omitted: no debug info is requested.
	std::optional<std::vector<std::string>> debugInfo = std::nullopt;
};

struct Metadata
{
	/// When omitted: true.
	std::optional<bool> appendCBOR = std::nullopt;
	/// When omitted: MetadataHash::IPFS.
	std::optional<MetadataHash> bytecodeHash = std::nullopt;
	/// When omitted: false.
	std::optional<bool> useLiteralContent = std::nullopt;
};

struct ModelChecker
{
	enum class Engine
	{
		All,
		Bmc,
		Chc,
		None,
	};

	static constexpr auto engineStrings = util::enums::validated(
		std::array<std::pair<Engine, std::string_view>, 4>{{
			{Engine::All, "all"},
			{Engine::Bmc, "bmc"},
			{Engine::Chc, "chc"},
			{Engine::None, "none"},
		}}
	);

	enum class ExtCalls
	{
		Trusted,
		Untrusted,
	};

	static constexpr auto extCallsStrings = util::enums::validated(
		std::array<std::pair<ExtCalls, std::string_view>, 2>{{
			{ExtCalls::Trusted, "trusted"},
			{ExtCalls::Untrusted, "untrusted"},
		}}
	);

	enum class SolverKind
	{
		All,
		Cvc5,
		Eld,
		Smtlib2,
		Z3,
	};

	static constexpr auto solverKindStrings = util::enums::validated(
		std::array<std::pair<SolverKind, std::string_view>, 5>{{
			{SolverKind::All, "all"},
			{SolverKind::Cvc5, "cvc5"},
			{SolverKind::Eld, "eld"},
			{SolverKind::Smtlib2, "smtlib2"},
			{SolverKind::Z3, "z3"},
		}}
	);

	/// Which contracts should be analyzed as the most derived.
	/// When omitted: all contracts are analyzed.
	std::optional<std::map<SourceName, std::vector<ContractName>>> contracts = std::nullopt;
	/// Whether division and modulo operations should be replaced by multiplication with slack variables.
	/// When omitted: false.
	std::optional<bool> divModNoSlacks = std::nullopt;
	/// Which model checker engine to use. When omitted: no engine is enabled.
	std::optional<Engine> engine = std::nullopt;
	/// Whether external calls should be considered trusted. When omitted: "untrusted".
	std::optional<ExtCalls> extCalls = std::nullopt;
	/// Which types of invariants should be reported: "contract", "reentrancy".
	/// When omitted: default invariants.
	std::optional<std::vector<std::string>> invariants = std::nullopt;
	/// Whether to output all proved targets. When omitted: false.
	std::optional<bool> showProvedSafe = std::nullopt;
	/// Whether to output all unproved targets. When omitted: false.
	std::optional<bool> showUnproved = std::nullopt;
	/// Whether to output all unsupported language features. When omitted: false.
	std::optional<bool> showUnsupported = std::nullopt;
	/// Which solvers should be used (if available).
	/// When omitted: Z3.
	std::optional<std::vector<SolverKind>> solvers = std::nullopt;
	/// Which verification targets should be checked: "constantCondition", "underflow",
	/// "overflow", "divByZero", "balance", "assert", "popEmptyArray", "outOfBounds".
	/// When omitted: all targets except underflow/overflow for Solidity >=0.8.7.
	std::optional<std::vector<std::string>> targets = std::nullopt;
	/// Timeout for each SMT query in milliseconds. A value of 0 removes all
	/// resource and time restrictions for the SMTChecker.
	/// When omitted: a deterministic resource limit is used.
	std::optional<unsigned> timeout = std::nullopt;
	/// Number of loop iterations for the BMC engine.
	/// When omitted: no limit. Requires the BMC engine to be enabled.
	std::optional<unsigned> bmcLoopIterations = std::nullopt;
};

/// Runtime library addresses ("0x..." hex) per library name, within one source unit.
using LibraryAddresses = std::map<LibraryName, std::string>;
/// Library addresses per source unit and library. Mirrors the JSON `settings.libraries` object.
using Libraries = std::map<SourceName, LibraryAddresses>;
/// Requested output artifact names, keyed by contract name ("*" = all contracts, "" = file-level outputs).
using RequestedOutputs = std::map<ContractName, std::vector<std::string>>;
/// Output artifacts to produce, per source unit and contract ("*" = all files).
/// Mirrors the JSON `settings.outputSelection` object.
using OutputSelection = std::map<SourceName, RequestedOutputs>;
/// Remappings in JSON format ("context:prefix=target", with an empty "context"
/// applying to all contexts). Mirrors the JSON `settings.remappings` array.
using Remappings = std::vector<std::string>;

struct Settings
{
	enum class StopAfter
	{
		Parsing,
	};

	static constexpr auto stopAfterStrings = util::enums::validated(
		std::array<std::pair<StopAfter, std::string_view>, 1>{{
			{StopAfter::Parsing, "parsing"},
		}}
	);

	/// Stop compilation after the given stage. When omitted: compilation runs to completion.
	std::optional<StopAfter> stopAfter = std::nullopt;
	/// When omitted: no remappings.
	std::optional<Remappings> remappings = std::nullopt;
	/// Experimental mode toggle. Makes experimental features usable but does not
	/// enable any such feature by itself. The use of this mode is recorded in
	/// contract metadata.
	/// When omitted: false.
	std::optional<bool> experimental = std::nullopt;
	/// The optimizer settings.
	std::optional<Optimizer> optimizer = std::nullopt;
	/// Version of the EVM to compile for. Affects type checking and code generation.
	/// Valid JSON values are the EVM version names (see langutil::EVMVersion).
	/// When omitted: the latest supported version ("osaka").
	std::optional<langutil::EVMVersion> evmVersion = std::nullopt;
	/// Change compilation pipeline to go through the Yul intermediate representation.
	/// When omitted: false.
	std::optional<bool> viaIR = std::nullopt;
	/// Turn on SSA CFG-based code generation via the IR (experimental, implies viaIR: true).
	/// When omitted: false.
	std::optional<bool> viaSSACFG = std::nullopt;
	/// Debugging settings.
	std::optional<Debug> debug = std::nullopt;
	/// Metadata settings.
	std::optional<Metadata> metadata = std::nullopt;
	/// Information on which library is deployed where. Addresses need 0x-prefix.
	/// The top level key is the source file using the library, matching the global
	/// path after remappings. The key "" refers to a global level.
	/// When omitted: no libraries are linked, which can result in unlinked objects.
	std::optional<Libraries> libraries = std::nullopt;
	/// Which outputs to produce, per source file and contract (see OutputSelection).
	/// When omitted: no outputs are requested.
	std::optional<OutputSelection> outputSelection = std::nullopt;
	/// Model checker settings. The SMTChecker is experimental and subject to changes.
	std::optional<ModelChecker> modelChecker = std::nullopt;
};

/// The AST of a source unit, in the same format as the `ast` output.
using Ast = Json;
/// The EVM assembly of a source unit, in the same format as the `evm.legacyAssembly` output.
using AssemblyJson = Json;

struct Source
{
	/// Required (unless "urls" is used): literal contents of the source file.
	std::optional<std::string> content = std::nullopt;
	/// Keccak256 hash of the source file, used to verify retrieved content.
	/// The JSON representation is a hex string for now; may become `h256` when used natively.
	std::optional<std::string> keccak256 = std::nullopt;
	/// URLs of the source file, imported in order.
	std::optional<std::vector<std::string>> urls = std::nullopt;
	/// Required for language SolidityAST: the source's AST, as a JSON document. Only
	/// the fields as produced in "stopAfter": "parsing" mode are consumed and analysis is
	/// re-performed upon import. Requires experimental mode to be enabled.
	std::optional<Ast> ast = std::nullopt;
	/// Required for language EVMAssembly: the source's EVM assembly JSON. Only one source
	/// file can be present. Requires experimental mode to be enabled.
	std::optional<AssemblyJson> assemblyJson = std::nullopt;
};

/// Compilation sources keyed by global source name (paths after remappings). Mirrors the JSON `sources` object.
using Sources = std::map<SourceName, Source>;

/**
 * Compilation input that can be serialized to JSON. Mirrors solc's standard-JSON
 * input contract (`--standard-json`): language, sources and settings.
 */
struct CompilerInput
{
	enum class Language
	{
		Solidity,
		Yul,
		SolidityAST,
		EVMAssembly,
	};

	static constexpr auto languageStrings = util::enums::validated(
		std::array<std::pair<Language, std::string_view>, 4>{{
			{Language::Solidity, "Solidity"},
			{Language::Yul, "Yul"},
			{Language::SolidityAST, "SolidityAST"},
			{Language::EVMAssembly, "EVMAssembly"},
		}}
	);

	/// The language of the input. SolidityAST and EVMAssembly are experimental
	/// and require experimental mode to be enabled.
	Language language = Language::Solidity;
	/// Source files to compile, indexed by global name.
	Sources sources = {};
	/// The compiler settings, e.g. EVM version, optimizer settings and Yul config.
	std::optional<Settings> settings = std::nullopt;
};

}

