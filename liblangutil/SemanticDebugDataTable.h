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
/// The semantic debug info side table: scope records keyed by their scope ID,
/// together with the type and pointer template resources they reference.

#pragma once

#include <liblangutil/SemanticDebugData.h>

#include <map>
#include <optional>
#include <string>
#include <utility>

namespace solidity::langutil
{

class SemanticDebugDataTable
{
public:
	using Types = std::map<std::string, ethdebug::schema::Type>;
	using PointerTemplates = std::map<std::string, ethdebug::schema::Pointer::Template>;

	SemanticDebugDataTable() = default;
	/// Copies share immutable scope records and independently own resource trees.
	/// The type and pointer resources must round-trip through the schema readers.
	SemanticDebugDataTable(SemanticDebugDataTable const& _other);
	SemanticDebugDataTable& operator=(SemanticDebugDataTable const& _other);
	SemanticDebugDataTable(SemanticDebugDataTable&&) = default;
	SemanticDebugDataTable& operator=(SemanticDebugDataTable&&) = default;

	void setContractName(std::string _contractName) { m_contractName = std::move(_contractName); }
	std::optional<std::string> const& contractName() const { return m_contractName; }

	void set(ScopeID _scopeID, SemanticDebugScope::ConstPtr _scopeRecord) { m_scopes[_scopeID] = std::move(_scopeRecord); }
	SemanticDebugScope::ConstPtr find(ScopeID _scopeID) const
	{
		auto const scopeIt = m_scopes.find(_scopeID);
		return scopeIt == m_scopes.end() ? nullptr : scopeIt->second;
	}
	std::map<ScopeID, SemanticDebugScope::ConstPtr> const& scopes() const { return m_scopes; }

	/// Type documents keyed by the compiler's type identifier: the same table
	/// that ethdebug.resources.types publishes.
	void setType(std::string _typeIdentifier, ethdebug::schema::Type _typeDocument)
	{
		m_types.insert_or_assign(std::move(_typeIdentifier), std::move(_typeDocument));
	}
	ethdebug::schema::Type const* findType(std::string const& _typeIdentifier) const
	{
		auto const typeIt = m_types.find(_typeIdentifier);
		return typeIt == m_types.end() ? nullptr : &typeIt->second;
	}
	Types const& types() const { return m_types; }

	/// Pointer templates keyed by producer-defined name: the same table that
	/// ethdebug.resources.pointers publishes. Variables reference an entry
	/// with the pointer schema's `template` reference.
	void setPointerTemplate(std::string _templateName, ethdebug::schema::Pointer::Template _pointerTemplate)
	{
		m_pointerTemplates.insert_or_assign(std::move(_templateName), std::move(_pointerTemplate));
	}
	ethdebug::schema::Pointer::Template const* findPointerTemplate(std::string const& _templateName) const
	{
		auto const templateIt = m_pointerTemplates.find(_templateName);
		return templateIt == m_pointerTemplates.end() ? nullptr : &templateIt->second;
	}
	PointerTemplates const& pointerTemplates() const { return m_pointerTemplates; }

	/// Adds the contract name of @a _other if it has one, and its scope records,
	/// replacing records with the same scope ID. Type and pointer template entries
	/// with the same key must serialize identically.
	/// @warning Within a compilation, the key-to-type and key-to-pointer mappings must
	/// be deterministic and independent of the contract that produced the tables.
	void merge(SemanticDebugDataTable const& _other);

	bool empty() const { return m_scopes.empty() && m_types.empty() && m_pointerTemplates.empty(); }

private:
	std::optional<std::string> m_contractName;
	std::map<ScopeID, SemanticDebugScope::ConstPtr> m_scopes;
	Types m_types;
	PointerTemplates m_pointerTemplates;
};

}
