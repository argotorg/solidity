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

#include <liblangutil/SemanticDebugDataTable.h>

#include <libsolutil/JSON.h>

#include <boost/test/unit_test.hpp>

#include <memory>
#include <optional>
#include <utility>

using namespace solidity;
using namespace solidity::langutil;
using namespace solidity::langutil::ethdebug;

BOOST_AUTO_TEST_SUITE(EthdebugSemanticData)

BOOST_AUTO_TEST_CASE(table_copies_own_resources_and_share_immutable_scopes)
{
	SemanticDebugDataTable originalTable;
	schema::Type elementDocument{schema::Type::Bytes{.size = 32}};
	Json const arrayCount = "0x10000000000000000";
	originalTable.setType(
		"array",
		schema::Type{schema::Type::Array{
			{
				.name = std::nullopt,
				.type = schema::Type::Specifier{std::make_unique<schema::Type const>(std::move(elementDocument))},
			},
			schema::data::unsignedFromJSON(arrayCount, "array.count"),
		}}
	);
	schema::Pointer storageRegion{schema::Pointer::Region{
		"value",
		schema::Pointer::Location::Storage,
		schema::Pointer::Expression{schema::Pointer::Variable{"slot"}},
	}};
	originalTable.setPointerTemplate(
		"storage",
		schema::Pointer::Template{
			{"slot"},
			std::make_unique<schema::Pointer const>(std::move(storageRegion)),
		}
	);
	auto scope = std::make_shared<SemanticDebugScope const>();
	originalTable.set(ScopeID{1, 0}, scope);

	SemanticDebugDataTable copiedTable{originalTable};
	BOOST_CHECK(copiedTable.find(ScopeID{1, 0}) == scope);
	auto const* originalArray = originalTable.findType("array");
	auto const* copiedArray = copiedTable.findType("array");
	BOOST_REQUIRE(originalArray != nullptr);
	BOOST_REQUIRE(copiedArray != nullptr);
	auto const& originalArrayDocument = std::get<schema::Type::Array>(originalArray->value);
	auto const& copiedArrayDocument = std::get<schema::Type::Array>(copiedArray->value);
	auto const& originalElement = std::get<std::unique_ptr<schema::Type const>>(originalArrayDocument.contains.type.value);
	auto const& copiedElement = std::get<std::unique_ptr<schema::Type const>>(copiedArrayDocument.contains.type.value);
	BOOST_CHECK(copiedElement.get() != originalElement.get());
	BOOST_CHECK_EQUAL(Json(*copiedElement).at("size"), 32);
	BOOST_REQUIRE(copiedArrayDocument.count.has_value());
	BOOST_CHECK_EQUAL(Json(*copiedArrayDocument.count), arrayCount);
	BOOST_REQUIRE(copiedTable.findPointerTemplate("storage") != nullptr);
	BOOST_CHECK(copiedTable.findPointerTemplate("storage")->body.get() != originalTable.findPointerTemplate("storage")->body.get());
	BOOST_CHECK_EQUAL(Json(copiedTable.types()).dump(), Json(originalTable.types()).dump());
	BOOST_CHECK_EQUAL(Json(copiedTable.pointerTemplates()).dump(), Json(originalTable.pointerTemplates()).dump());
	copiedTable.merge(originalTable);
	BOOST_CHECK_EQUAL(copiedTable.scopes().size(), 1);
	BOOST_CHECK(copiedTable.find({1, 0}) == scope);

	SemanticDebugDataTable assignedTable;
	assignedTable = copiedTable;
	assignedTable.merge(assignedTable);
	originalTable = SemanticDebugDataTable{};
	BOOST_CHECK_EQUAL(Json(assignedTable.types()).dump(), Json(copiedTable.types()).dump());
	BOOST_CHECK_EQUAL(Json(assignedTable.pointerTemplates()).dump(), Json(copiedTable.pointerTemplates()).dump());
}

BOOST_AUTO_TEST_CASE(table_merge_adds_resources_and_replaces_scope_records)
{
	SemanticDebugDataTable table;
	table.setType("t_uint256", schema::Type{schema::Type::UInt{256}});
	Json const storageTemplate = Json::parse(R"({
    "expect": ["slot"],
    "for": {"location": "storage", "slot": "slot"}
})");
	table.setPointerTemplate("storage", schema::templateFromJSON(storageTemplate, "template"));
	auto originalScope = std::make_shared<SemanticDebugScope const>();
	table.set({1, 0}, originalScope);
	table.set({2, 0}, originalScope);

	SemanticDebugDataTable other;
	other.setContractName("C");
	other.setType("t_uint256", schema::Type{schema::Type::UInt{256}});
	other.setType("t_bool", schema::Type{schema::Type::Bool{}});
	Json const groupedMemoryTemplate = Json::parse(R"({
    "expect": ["offset"],
    "for": {
        "define": {"end": {"~sum": ["start", "0x1"]}, "start": "offset"},
        "in": {"location": "memory", "offset": "end", "length": "0x20"}
    }
})");
	other.setPointerTemplate("memory", schema::templateFromJSON(groupedMemoryTemplate, "template"));
	SemanticDebugVariable variable;
	variable.identifier = "stored";
	variable.typeID = "t_uint256";
	variable.phase = SemanticDebugVariablePhase::Materialized;
	variable.pointer = schema::pointerFromJSON(Json::parse(R"({"location": "storage", "slot": "0x00"})"), "pointer");
	SemanticDebugScope scope;
	scope.variableDefinitions.emplace_back(std::move(variable));
	auto updatedScope = std::make_shared<SemanticDebugScope const>(std::move(scope));
	other.set({1, 0}, updatedScope);
	other.set({3, 0}, originalScope);

	table.merge(other);
	BOOST_REQUIRE(table.contractName().has_value());
	BOOST_CHECK_EQUAL(*table.contractName(), "C");
	BOOST_CHECK_EQUAL(table.types().size(), 2);
	BOOST_CHECK_EQUAL(table.pointerTemplates().size(), 2);
	BOOST_CHECK(table.findType("t_uint256") != nullptr);
	BOOST_CHECK(table.findType("t_bool") != nullptr);
	BOOST_CHECK(table.findPointerTemplate("storage") != nullptr);
	auto const* memoryTemplate = table.findPointerTemplate("memory");
	BOOST_REQUIRE(memoryTemplate != nullptr);
	auto const& memoryScope = std::get<schema::Pointer::Scope>(memoryTemplate->body->value);
	BOOST_REQUIRE_EQUAL(memoryScope.definitions.size(), 2);
	BOOST_CHECK_EQUAL(memoryScope.definitions.front().first, "start");
	BOOST_CHECK_EQUAL(Json(memoryScope.definitions.back().second).at("~sum").at(1), Json("0x1"));
	BOOST_CHECK(table.find({1, 0}) == updatedScope);
	BOOST_CHECK(table.find({2, 0}) == originalScope);
	BOOST_CHECK(table.find({3, 0}) == originalScope);
}

BOOST_AUTO_TEST_SUITE_END()
