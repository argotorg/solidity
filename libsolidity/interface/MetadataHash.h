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

#include <libsolutil/EnumStrings.h>

#include <array>
#include <optional>
#include <string>
#include <string_view>

namespace solidity::frontend
{

/**
 * How a hash of the contract metadata is embedded in the CBOR metadata
 * stamp appended to the contract's bytecode: IPFS, legacy Swarm ("bzzr1")
 * or no hash at all.
 */
enum class MetadataHash
{
	IPFS,
	Bzzr1,
	None,
};

inline constexpr auto metadataHashStrings = util::enums::validated(
	std::array<std::pair<MetadataHash, std::string_view>, 3>{{
		{MetadataHash::IPFS, "ipfs"},
		{MetadataHash::Bzzr1, "bzzr1"},
		{MetadataHash::None, "none"},
	}}
);

/// @param _metadataHash The metadata hash enum value to convert.
/// @return The metadata hash string value as used in contract metadata and settings.
inline constexpr std::string metadataHashToString(MetadataHash _metadataHash)
{
	return std::string{util::enums::toString(_metadataHash, metadataHashStrings)};
}

/// @param _value The metadata hash string value to convert.
/// @return The MetadataHash enum value, or std::nullopt for unknown string values.
inline constexpr std::optional<MetadataHash> metadataHashFromString(std::string_view _value)
{
	return util::enums::fromString<MetadataHash>(_value, metadataHashStrings);
}

}

