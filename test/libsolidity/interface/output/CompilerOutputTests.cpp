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

#include <libsolidity/interface/output/CompilerOutput.h>
#include <libsolidity/interface/output/CompilerOutputJSON.h>

#include <liblangutil/Exceptions.h>
#include <libsolutil/Exceptions.h>

#include <boost/test/unit_test.hpp>

using namespace solidity::util;

namespace solidity::frontend::test
{

static std::string const FullOutputJSON = R"json(
{
	"errors":
	[{
		"type": "TypeError",
		"component": "general",
		"severity": "error",
		"message": "Return argument count is wrong.",
		"errorCode": "1874",
		"sourceLocation": {"file": "file.sol", "start": 0, "end": 11, "message": "Here."},
		"secondarySourceLocations": [{"file": "file.sol", "start": 30, "end": 40, "message": "Related variable."}]
	}],
	"sources": {"file.sol": {"id": 0, "ast": {"absolutePath": "file.sol", "nodeType": "SourceUnit"}}},
	"contracts":
	{
		"file.sol":
		{
			"C":
			{
				"abi":
				[
					{"type": "constructor", "inputs": [], "stateMutability": "nonpayable"},
					{
						"type": "function",
						"name": "f",
						"inputs":
						[
							{"name": "a", "type": "uint256", "internalType": "uint256"},
							{
								"name": "s",
								"type": "tuple",
								"internalType": "struct C.S",
								"components": [{"name": "", "type": "uint256", "internalType": "uint256"}]
							}
						],
						"outputs": [],
						"stateMutability": "view"
					},
					{"type": "fallback", "stateMutability": "payable"},
					{"type": "receive", "stateMutability": "nonpayable"},
					{"type": "event", "name": "E", "anonymous": false, "inputs": [{"name": "x", "type": "uint256", "internalType": "uint256", "indexed": true}]},
					{"type": "error", "name": "Err", "inputs": []}
				],
				"evm":
				{
					"bytecode":
					{
						"object": "0x6080608100000000000000__$f88ecc3109ff1fb58f0d9253cbe675174a$__",
						"linkReferences": {"file.sol": {"MyLib": [{"start": 10, "length": 20}]}}
					},
					"deployedBytecode":
					{
						"object": "0x608060810000",
						"linkReferences": {},
						"immutableReferences": {"7": [{"start": 96, "length": 32}]}
					},
					"methodIdentifiers": {"transfer(address,uint256)": "a9059cbb"}
				},
				"metadata": "{\"cbor\":{\"ipfs\":\"QmTest\"}}"
			},
			"MyLib":
			{
				"abi": [],
				"evm":
				{
					"bytecode":
					{
						"object": "0x60806081",
						"linkReferences": {}
					},
					"methodIdentifiers": {}
				},
				"metadata": "{}"
			}
		}
	}
}
)json";

BOOST_AUTO_TEST_SUITE(OutputTests)

BOOST_AUTO_TEST_CASE(default_deserialization)
{
	Json const document = Json::parse("{}");
	output::CompilerOutput const output = document.get<output::CompilerOutput>();

	BOOST_CHECK(output.errors.empty());
	BOOST_CHECK(output.sources.empty());
	BOOST_CHECK(output.contracts.empty());
}

BOOST_AUTO_TEST_CASE(full_deserialization)
{
	Json const document = Json::parse(FullOutputJSON);
	output::CompilerOutput const output = document.get<output::CompilerOutput>();

	BOOST_CHECK_EQUAL(output.errors.size(), 1u);
	output::Error const& error = output.errors.at(0);
	BOOST_CHECK(error.errorCode == langutil::ErrorId{1874});
	BOOST_CHECK(error.type == langutil::Error::Type::TypeError);
	BOOST_CHECK_EQUAL(error.component, "general");
	BOOST_CHECK(error.severity == langutil::Error::Severity::Error);
	BOOST_CHECK(error.message.has_value());
	BOOST_CHECK_EQUAL(error.message.value_or(""), "Return argument count is wrong.");

	BOOST_CHECK(error.sourceLocation.has_value());
	BOOST_CHECK_EQUAL(error.sourceLocation->file.value, "file.sol");
	BOOST_CHECK_EQUAL(error.sourceLocation->start, 0);
	BOOST_CHECK_EQUAL(error.sourceLocation->end, 11);
	BOOST_CHECK_EQUAL(error.sourceLocation->message.value_or(""), "Here.");

	BOOST_CHECK(error.secondarySourceLocations.has_value());
	BOOST_CHECK_EQUAL(error.secondarySourceLocations->size(), 1u);
	BOOST_CHECK_EQUAL(error.secondarySourceLocations->at(0).message.value_or(""), "Related variable.");
	BOOST_CHECK_EQUAL(error.secondarySourceLocations->at(0).start, 30);

	BOOST_CHECK(output.sources.contains(output::SourceName{"file.sol"}));
	BOOST_CHECK(output.sources.at(output::SourceName{"file.sol"}).id == output::SourceId{0u});
	BOOST_REQUIRE(output.sources.at(output::SourceName{"file.sol"}).ast.has_value());
	Json const expectedAst = Json{{"absolutePath", "file.sol"}, {"nodeType", "SourceUnit"}};
	BOOST_CHECK(output.sources.at(output::SourceName{"file.sol"}).ast.value() == expectedAst);

	BOOST_CHECK(output.contracts.contains(output::SourceName{"file.sol"}));
	BOOST_CHECK(output.contracts.at(output::SourceName{"file.sol"}).contains(output::ContractName{"C"}));
	BOOST_CHECK_EQUAL(output.contracts.at(output::SourceName{"file.sol"}).size(), 2u);
	output::Contract const& contract = output.contracts.at(output::SourceName{"file.sol"}).at(output::ContractName{"C"});

	BOOST_CHECK_EQUAL(contract.name.value, "C");
	BOOST_CHECK_EQUAL(contract.abi.size(), 6u);
	BOOST_CHECK(std::holds_alternative<output::ABIConstructor>(contract.abi.at(0)));
	BOOST_CHECK(std::holds_alternative<output::ABIFunction>(contract.abi.at(1)));
	BOOST_CHECK(std::holds_alternative<output::ABIFallback>(contract.abi.at(2)));
	BOOST_CHECK(std::holds_alternative<output::ABIReceive>(contract.abi.at(3)));
	BOOST_CHECK(std::holds_alternative<output::ABIEvent>(contract.abi.at(4)));
	BOOST_CHECK(std::holds_alternative<output::ABIError>(contract.abi.at(5)));

	output::ABIConstructor const& constructor = std::get<output::ABIConstructor>(contract.abi.at(0));
	BOOST_CHECK(constructor.stateMutability == StateMutability::NonPayable);
	BOOST_CHECK(constructor.inputs.empty());

	output::ABIFunction const& function = std::get<output::ABIFunction>(contract.abi.at(1));
	BOOST_CHECK_EQUAL(function.name, "f");
	BOOST_CHECK(function.stateMutability == StateMutability::View);
	BOOST_CHECK_EQUAL(function.inputs.size(), 2u);
	BOOST_CHECK_EQUAL(function.inputs.at(0).name, "a");
	BOOST_CHECK_EQUAL(function.inputs.at(0).type, "uint256");
	BOOST_CHECK_EQUAL(function.inputs.at(0).internalType.value_or(""), "uint256");
	BOOST_CHECK(!function.inputs.at(0).indexed.has_value());
	BOOST_CHECK(!function.inputs.at(0).components.has_value());
	BOOST_CHECK_EQUAL(function.inputs.at(1).internalType.value_or(""), "struct C.S");
	BOOST_CHECK(function.inputs.at(1).components.has_value());
	BOOST_CHECK_EQUAL(function.inputs.at(1).components->size(), 1u);
	BOOST_CHECK_EQUAL(function.inputs.at(1).components->at(0).type, "uint256");

	output::ABIFallback const& fallback = std::get<output::ABIFallback>(contract.abi.at(2));
	BOOST_CHECK(fallback.stateMutability == StateMutability::Payable);

	output::ABIReceive const& receive = std::get<output::ABIReceive>(contract.abi.at(3));
	BOOST_CHECK(receive.stateMutability == StateMutability::NonPayable);

	output::ABIEvent const& event = std::get<output::ABIEvent>(contract.abi.at(4));
	BOOST_CHECK_EQUAL(event.name, "E");
	BOOST_CHECK(!event.anonymous);
	BOOST_CHECK_EQUAL(event.inputs.size(), 1u);
	BOOST_CHECK(event.inputs.at(0).indexed.has_value());
	BOOST_CHECK_EQUAL(event.inputs.at(0).indexed.value(), true);

	output::ABIError const& abiError = std::get<output::ABIError>(contract.abi.at(5));
	BOOST_CHECK_EQUAL(abiError.name, "Err");

	// Unlinked object (placeholders embedded, linkReferences recorded): raw hex kept verbatim.
	BOOST_CHECK(std::holds_alternative<output::UnlinkedBytecode>(contract.evm.bytecode.object));
	BOOST_CHECK_EQUAL(
		std::get<output::UnlinkedBytecode>(contract.evm.bytecode.object),
		"0x6080608100000000000000__$f88ecc3109ff1fb58f0d9253cbe675174a$__"
	);
	BOOST_CHECK_EQUAL(
		contract.evm.bytecode.linkReferences.at(output::SourceName{"file.sol"})
			.at(output::LibraryName{"MyLib"})
			.size(),
		1u
	);
	BOOST_CHECK_EQUAL(
		contract.evm.bytecode.linkReferences.at(output::SourceName{"file.sol"})
			.at(output::LibraryName{"MyLib"})
			.at(0).start,
		10u
	);
	BOOST_CHECK_EQUAL(
		contract.evm.bytecode.linkReferences.at(output::SourceName{"file.sol"})
			.at(output::LibraryName{"MyLib"})
			.at(0).length,
		20u
	);

	BOOST_CHECK_EQUAL(contract.evm.methodIdentifiers.size(), 1u);
	BOOST_CHECK_EQUAL(
		contract.evm.methodIdentifiers
			.at(output::FunctionSignature{"transfer(address,uint256)"})
			.hex(),
		"a9059cbb"
	);

	BOOST_CHECK_EQUAL(contract.metadata, "{\"cbor\":{\"ipfs\":\"QmTest\"}}");

	// Creation bytecode never carries immutable references.
	BOOST_CHECK(!contract.evm.bytecode.immutableReferences.has_value());

	// Deployed runtime bytecode: strictly parsed, with immutable references.
	BOOST_REQUIRE(contract.evm.deployedBytecode.has_value());
	output::Bytecode const& deployed = contract.evm.deployedBytecode.value();
	BOOST_CHECK(std::holds_alternative<output::LinkedBytecode>(deployed.object));
	BOOST_REQUIRE(deployed.immutableReferences.has_value());
	BOOST_CHECK_EQUAL(deployed.immutableReferences->size(), 1u);
	BOOST_CHECK_EQUAL(deployed.immutableReferences->at(output::DeclarationId{7u}).at(0).start, 96u);
	BOOST_CHECK_EQUAL(deployed.immutableReferences->at(output::DeclarationId{7u}).at(0).length, 32u);

	// The linked library contract in the same fixture: strictly parsed bytes, no placeholders,
	// empty linkReferences.
	BOOST_CHECK(std::holds_alternative<output::LinkedBytecode>(
		output.contracts.at(output::SourceName{"file.sol"}).at(output::ContractName{"MyLib"}).evm.bytecode.object));
	BOOST_CHECK(std::get<output::LinkedBytecode>(
		output.contracts.at(output::SourceName{"file.sol"}).at(output::ContractName{"MyLib"}).evm.bytecode.object) ==
		util::fromHex("60806081"));
	BOOST_CHECK(output.contracts.at(output::SourceName{"file.sol"})
		.at(output::ContractName{"MyLib"}).evm.bytecode.linkReferences.empty());
}

BOOST_AUTO_TEST_CASE(source_ast_omitted)
{
	// A sources entry carries the AST artifact only when the output selection requested
	// it; its absence parses to std::nullopt.
	Json const document = Json::parse(R"({"sources": {"file.sol": {"id": 1}}})");
	output::CompilerOutput const output = document.get<output::CompilerOutput>();

	BOOST_REQUIRE(output.sources.contains(output::SourceName{"file.sol"}));
	BOOST_CHECK(!output.sources.at(output::SourceName{"file.sol"}).ast.has_value());
}

BOOST_AUTO_TEST_CASE(optional_fields_omitted)
{
	Json const document = Json::parse(R"({"errors": [{"type": "Warning", "component": "general", "severity": "warning", "message": "unused"}]})");
	output::CompilerOutput const output = document.get<output::CompilerOutput>();

	BOOST_CHECK_EQUAL(output.errors.size(), 1u);
	BOOST_CHECK(!output.errors.at(0).sourceLocation.has_value());
	BOOST_CHECK(!output.errors.at(0).secondarySourceLocations.has_value());
	BOOST_CHECK(!output.errors.at(0).errorCode.has_value());
	BOOST_CHECK(output.errors.at(0).severity == langutil::Error::Severity::Warning);
	BOOST_CHECK(output.sources.empty());
	BOOST_CHECK(output.contracts.empty());

	output::Errors const errorsOnly = document.at("errors").get<output::Errors>();
	BOOST_CHECK_EQUAL(errorsOnly.size(), 1u);
}

BOOST_AUTO_TEST_CASE(invalid_documents_throw)
{
	Json const invalidMutability = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{"abi": [{"type": "constructor", "inputs": [], "stateMutability": "invalid"}]}
				}
			}
		})"
	);
	BOOST_CHECK_THROW(invalidMutability.get<output::CompilerOutput>(), langutil::InternalCompilerError);

	Json const missingMessage = Json::parse(R"({"errors": [{"type": "TypeError", "component": "general", "severity": "error"}]})");
	BOOST_CHECK_THROW(missingMessage.get<output::CompilerOutput>(), nlohmann::json::out_of_range);
}

BOOST_AUTO_TEST_CASE(parser_abstraction)
{
	output::NlohmannParser parser;
	output::CompilerOutput const output = output::extract<output::CompilerOutput>(parser, FullOutputJSON);

	BOOST_CHECK_EQUAL(output.contracts.at(output::SourceName{"file.sol"}).at(output::ContractName{"C"}).name.value, "C");
	BOOST_CHECK_EQUAL(output.contracts.at(output::SourceName{"file.sol"}).at(output::ContractName{"C"}).abi.size(), 6u);
}

BOOST_AUTO_TEST_CASE(library_placeholders_keep_raw_hex)
{
	// Unlinked contracts embed "__$<id>$__"-style linker placeholders in their bytecode
	// hex (occupying the byte range recorded in linkReferences). Their raw string is
	// preserved verbatim so consumers can decide how to process it; strictly-parsed bytes
	// are only produced for placeholder-free objects.
	auto const document = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode":
							{
								"object": "0x73__$f88ecc3109ff1fb58f0d9253cbe675174a$__58",
								"linkReferences": {"file.sol": {"L": [{"start": 1, "length": 20}]}}
							},
							"methodIdentifiers": {}
						},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	output::CompilerOutput const output = document.get<output::CompilerOutput>();
	auto const& object = output.contracts
		.at(output::SourceName{"file.sol"}).at(output::ContractName{"C"}).evm.bytecode.object;
	BOOST_REQUIRE(std::holds_alternative<output::UnlinkedBytecode>(object));
	BOOST_CHECK_EQUAL(std::get<output::UnlinkedBytecode>(object), "0x73__$f88ecc3109ff1fb58f0d9253cbe675174a$__58");
	BOOST_CHECK(output.contracts.at(output::SourceName{"file.sol"})
		.at(output::ContractName{"C"}).evm.bytecode.linkReferences
		.at(output::SourceName{"file.sol"})
		.at(output::LibraryName{"L"})
		.at(0).start == 1);
}

BOOST_AUTO_TEST_CASE(deployed_bytecode_omitted)
{
	// Contracts whose output selection did not request deployedBytecode deserialize
	// with std::nullopt in its place.
	auto const document = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm": {"bytecode": {"object": "0x6000", "linkReferences": {}}, "methodIdentifiers": {}},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	output::CompilerOutput const output = document.get<output::CompilerOutput>();
	BOOST_CHECK(
		!output.contracts
			.at(output::SourceName{"file.sol"})
			.at(output::ContractName{"C"})
			.evm.deployedBytecode.has_value()
	);
}

BOOST_AUTO_TEST_CASE(malformed_bytecode_hex_is_not_silently_accepted)
{
	Json const invalidHex = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x60zz80", "linkReferences": {}},
							"methodIdentifiers": {}
						},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	// Malformed bytecode hex must never be silently swallowed into empty bytes.
	BOOST_CHECK_THROW(invalidHex.get<output::CompilerOutput>(), std::exception);
}

BOOST_AUTO_TEST_CASE(unknown_abi_entry_type_throws)
{
	Json const unknownType = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [{"type": "functon", "inputs": []}],
						"evm": {"bytecode": {"object": "", "linkReferences": {}}, "methodIdentifiers": {}},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	// An unknown ABI entry type must fail loudly, not degrade into a default ABIConstructor.
	BOOST_CHECK_THROW(unknownType.get<output::CompilerOutput>(), langutil::InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(method_selectors_tolerate_text_variants)
{
	// Selectors decode to their four-byte value: case differences and an optional
	// 0x prefix are tolerated, the text itself is not stored.
	auto const document = Json::parse(R"json(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x6000", "linkReferences": {}},
							"methodIdentifiers": {"f()": "A9059CBB", "g()": "0xbbb1b1b1"}
						},
						"metadata": "{}"
					}
				}
			}
		})json"
	);
	output::CompilerOutput const output = document.get<output::CompilerOutput>();
	BOOST_CHECK_EQUAL(
		output.contracts
			.at(output::SourceName{"file.sol"})
			.at(output::ContractName{"C"})
			.evm.methodIdentifiers
			.at(output::FunctionSignature{"f()"})
			.hex(),
		"a9059cbb"
	);
	BOOST_CHECK_EQUAL(
		output.contracts
			.at(output::SourceName{"file.sol"})
			.at(output::ContractName{"C"})
			.evm.methodIdentifiers
			.at(output::FunctionSignature{"g()"})
			.hex(),
		"bbb1b1b1"
	);
}

BOOST_AUTO_TEST_CASE(malformed_method_selectors_throw)
{
	// fromHex throws BadHexCharacter on undecodable characters...
	auto const garbage = Json::parse(R"json(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x6000", "linkReferences": {}},
							"methodIdentifiers": {"f()": "60zz8080"},
							"metadata": "{}"
						}
					}
				}
			}
		})json"
	);
	BOOST_CHECK_THROW(garbage.get<output::CompilerOutput>(), util::BadHexCharacter);

	// ...while the four-byte length is asserted explicitly, since FixedHash's
	// FailIfDifferent mode zero-fills on mismatch instead of throwing.
	auto const wrongLength = Json::parse(R"json(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x6000", "linkReferences": {}},
							"methodIdentifiers": {"f()": "a9059c"},
							"metadata": "{}"
						}
					}
				}
			}
		})json"
	);
	BOOST_CHECK_THROW(wrongLength.get<output::CompilerOutput>(), langutil::InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(immutable_reference_ids_must_be_decimal)
{
	auto const document = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x6000", "linkReferences": {}},
							"methodIdentifiers": {},
							"deployedBytecode":
							{
								"object": "0x6080",
								"linkReferences": {},
								"immutableReferences": {"abc": [{"start": 0, "length": 32}]}
							}
						},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	BOOST_CHECK_THROW(document.get<output::CompilerOutput>(), langutil::InternalCompilerError);
}

BOOST_AUTO_TEST_CASE(non_canonical_immutable_reference_ids_parse_to_numeric_ids)
{
	// Immutable reference ids are parsed to their numeric value, so a non-canonically
	// spelled decimal key like "007" identifies declaration id 7.
	auto const document = Json::parse(R"(
		{"contracts":
			{"file.sol":
				{"C":
					{
						"abi": [],
						"evm":
						{
							"bytecode": {"object": "0x6000", "linkReferences": {}},
							"methodIdentifiers": {},
							"deployedBytecode":
							{
								"object": "0x6080",
								"linkReferences": {},
								"immutableReferences": {"007": [{"start": 0, "length": 32}]}
							}
						},
						"metadata": "{}"
					}
				}
			}
		})"
	);
	output::CompilerOutput const output = document.get<output::CompilerOutput>();
	BOOST_CHECK(output.contracts
		.at(output::SourceName{"file.sol"})
		.at(output::ContractName{"C"})
		.evm.deployedBytecode->immutableReferences->contains(output::DeclarationId{7u}));
}

BOOST_AUTO_TEST_CASE(invalid_error_code_throws_controlled_error)
{
	Json const garbageErrorCode = Json::parse(R"(
		{"errors": [{"type": "TypeError", "component": "general", "severity": "error", "message": "m", "errorCode": "abc"}]}
	)");
	// Raw std::invalid_argument from std::stoull is not an acceptable failure mode;
	// it must surface as a controlled deserialization error.
	BOOST_CHECK_THROW(garbageErrorCode.get<output::CompilerOutput>(), langutil::InternalCompilerError);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace solidity::frontend::test
