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

#include <liblangutil/EthdebugSchema.h>

#include <liblangutil/Common.h>
#include <liblangutil/Exceptions.h>
#include <liblangutil/JSONValidation.h>

#include <libsolutil/CommonData.h>
#include <libsolutil/Numeric.h>
#include <libsolutil/StringUtils.h>
#include <libsolutil/Visitor.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <set>
#include <span>
#include <string_view>

using namespace solidity;
using namespace solidity::util;
using namespace solidity::langutil;
using namespace solidity::langutil::ethdebug;

std::map<schema::materials::Reference::Type, std::string> const schema::materials::Reference::typeNames = {
	{Type::Compilation, "compilation"},
	{Type::Source, "source"},
};

std::map<schema::Type::Function::Visibility, std::string> const schema::Type::Function::visibilityNames = {
	{Visibility::Internal, "internal"},
	{Visibility::External, "external"},
};

std::map<schema::Pointer::Constant, std::string> const schema::Pointer::constantNames = {
	{Constant::WordSize, "~wordsize"},
};

std::map<schema::Pointer::Lookup::Property, std::string> const schema::Pointer::Lookup::propertyNames = {
	{Property::Slot, ".slot"},
	{Property::Offset, ".offset"},
	{Property::Length, ".length"},
};

std::map<schema::Pointer::Arithmetic::Operator, std::string> const schema::Pointer::Arithmetic::operatorNames = {
	{Operator::Sum, "~sum"},
	{Operator::Difference, "~difference"},
	{Operator::Product, "~product"},
	{Operator::Quotient, "~quotient"},
	{Operator::Remainder, "~remainder"},
};

std::map<schema::Pointer::Location, std::string> const schema::Pointer::locationNames = {
	{Location::Stack, "stack"},
	{Location::Memory, "memory"},
	{Location::Storage, "storage"},
	{Location::Calldata, "calldata"},
	{Location::Returndata, "returndata"},
	{Location::Transient, "transient"},
	{Location::Code, "code"},
};

std::map<schema::Program::Environment, std::string> const schema::Program::environmentNames = {
	{Environment::CALL, "call"},
	{Environment::CREATE, "create"},
};

namespace
{
std::span<uint8_t const> stripLeadingZeroBytes(schema::data::HexValue const& _hex)
{
	auto const firstNonzero = std::ranges::find_if(_hex.value, [](uint8_t _byte) { return _byte != 0; });
	return {firstNonzero, _hex.value.end()};
}

bool isZero(schema::data::Unsigned const& _value)
{
	if (auto const* number = std::get_if<uint64_t>(&_value.value))
		return *number == 0;
	return stripLeadingZeroBytes(std::get<schema::data::HexValue>(_value.value)).empty();
}
}

uint64_t schema::data::Unsigned::toUint64() const
{
	if (auto const* number = std::get_if<uint64_t>(&value))
		return *number;
	auto const significantBytes = stripLeadingZeroBytes(std::get<HexValue>(value));
	solAssert(significantBytes.size() <= sizeof(uint64_t), "ETHDebug value does not fit in 64 bits.");
	return fromBigEndian<uint64_t>(significantBytes);
}

schema::Type::Specifier::Specifier(std::unique_ptr<Type const> _type):
	value(std::move(_type))
{
	solAssert(std::get<std::unique_ptr<Type const>>(value), "Type specifier without a type.");
}

schema::Type::Definition::Definition(std::optional<std::string> _name, std::optional<materials::SourceRange> _location):
	name(std::move(_name)),
	location(std::move(_location))
{
	solAssert(name.has_value() || location.has_value(), "Type definition without properties.");
	solAssert(!name.has_value() || !name->empty(), "Type definition with an empty name.");
}

schema::Type::UInt::UInt(unsigned _bits):
	bits(_bits)
{
	solAssert(isValidWidth(bits), "Type width must be a multiple of 8 bits up to 256.");
}

schema::Type::Int::Int(unsigned _bits):
	bits(_bits)
{
	solAssert(isValidWidth(bits), "Type width must be a multiple of 8 bits up to 256.");
}

schema::Type::UFixed::UFixed(unsigned _bits, unsigned _places):
	bits(_bits),
	places(_places)
{
	solAssert(isValidWidth(bits), "Type width must be a multiple of 8 bits up to 256.");
	solAssert(isValidPlaces(places), "Fixed point type must have between 1 and 80 decimal places.");
}

schema::Type::Fixed::Fixed(unsigned _bits, unsigned _places):
	bits(_bits),
	places(_places)
{
	solAssert(isValidWidth(bits), "Type width must be a multiple of 8 bits up to 256.");
	solAssert(isValidPlaces(places), "Fixed point type must have between 1 and 80 decimal places.");
}

schema::Type::Array::Array(Wrapper _contains, std::optional<data::Unsigned> _count):
	contains(std::move(_contains)),
	count(std::move(_count))
{
	solAssert(!count.has_value() || (!isZero(*count) && countFitsUint256(*count)), "Invalid Solidity array count.");
}

bool schema::Type::Array::countFitsUint256(data::Unsigned const& _count)
{
	auto const* hex = std::get_if<data::HexValue>(&_count.value);
	return hex == nullptr || stripLeadingZeroBytes(*hex).size() <= 32;
}

bool schema::Pointer::isIdentifier(std::string_view _text)
{
	// A Solidity identifier that may also contain `-`.
	auto const isStart = [](char _c) { return isIdentifierStart(_c) || _c == '-'; };
	auto const isPart = [](char _c) { return isIdentifierPart(_c) || _c == '-'; };
	return !_text.empty() && isStart(_text.front()) && std::all_of(_text.begin(), _text.end(), isPart);
}

bool schema::Pointer::isRegionReference(std::string_view _text)
{
	return _text == "~this" || isIdentifier(_text);
}

schema::Pointer::Variable::Variable(std::string _identifier):
	identifier(std::move(_identifier))
{
	solAssert(isIdentifier(identifier), "Pointer expression variable \"" + identifier + "\" is not an identifier.");
}

schema::Pointer::Lookup::Lookup(Property _property, std::string _region):
	property(_property),
	region(std::move(_region))
{
	solAssert(isRegionReference(region), "Region reference \"" + region + "\" is not an identifier.");
}

schema::Pointer::Read::Read(std::string _region):
	region(std::move(_region))
{
	solAssert(isRegionReference(region), "Region reference \"" + region + "\" is not an identifier.");
}

schema::Pointer::Arithmetic::Arithmetic(Operator _op, Operands _operands):
	op(_op),
	operands(std::move(_operands))
{
	if (op == Operator::Difference || op == Operator::Quotient || op == Operator::Remainder)
		solAssert(operands.size() == 2, "Difference, quotient and remainder take exactly two operands.");
}

schema::Pointer::Resize::Resize(std::optional<std::uint64_t> _size, std::unique_ptr<Expression const> _operand):
	size(_size),
	operand(std::move(_operand))
{
	solAssert(!size.has_value() || *size > 0, "Resize expression needs a positive byte width.");
	solAssert(operand, "Resize expression without an operand.");
}

schema::Pointer::Region::Region(
	std::optional<std::string> _name,
	Location _location,
	std::optional<Expression> _slot,
	std::optional<Expression> _offset,
	std::optional<Expression> _length
):
	name(std::move(_name)),
	location(_location),
	slot(std::move(_slot)),
	offset(std::move(_offset)),
	length(std::move(_length))
{
	if (name.has_value())
		solAssert(isIdentifier(*name), "Region name \"" + *name + "\" is not an identifier.");
	switch (location)
	{
	case Location::Stack:
	case Location::Storage:
	case Location::Transient:
		// Word-oriented locations address by slot.
		solAssert(slot.has_value(), "A stack, storage or transient region must address its slot.");
		break;
	case Location::Memory:
	case Location::Calldata:
	case Location::Returndata:
	case Location::Code:
		// Byte-oriented locations address by offset and length.
		solAssert(!slot.has_value() && offset.has_value() && length.has_value(), "A memory, calldata, returndata or code region must address its offset and length.");
		break;
	}
}

schema::Pointer::Group::Group(std::vector<Pointer> _members):
	members(std::move(_members))
{
	solAssert(!members.empty(), "A group pointer must have at least one member.");
}

schema::Pointer::List::List(Expression _count, std::string _each, std::unique_ptr<Pointer const> _is):
	count(std::move(_count)),
	each(std::move(_each)),
	is(std::move(_is))
{
	solAssert(isIdentifier(each), "List index name \"" + each + "\" is not an identifier.");
	solAssert(is, "List element pointer is missing.");
}

schema::Pointer::Conditional::Conditional(
	Expression _condition,
	std::unique_ptr<Pointer const> _then,
	std::unique_ptr<Pointer const> _otherwise
):
	condition(std::move(_condition)),
	then(std::move(_then)),
	otherwise(std::move(_otherwise))
{
	solAssert(then, "Conditional consequent is missing.");
}

schema::Pointer::Scope::Scope(
	Definitions _definitions,
	std::unique_ptr<Pointer const> _in,
	DefinitionEncoding _definitionEncoding
):
	definitions(std::move(_definitions)),
	in(std::move(_in)),
	definitionEncoding(_definitionEncoding)
{
	solAssert(!definitions.empty(), "A scope pointer must define at least one variable.");
	std::set<std::string_view> names;
	for (auto const& [variable, expression]: definitions)
	{
		solAssert(isIdentifier(variable), "Scope variable \"" + variable + "\" is not an identifier.");
		if (definitionEncoding == DefinitionEncoding::Grouped)
			solAssert(names.insert(variable).second, "Duplicate grouped scope variable \"" + variable + "\".");
	}
	solAssert(in, "Scope target pointer is missing.");
}

schema::Pointer::TemplateReference::TemplateReference(std::string _name, std::vector<std::pair<std::string, std::string>> _yields):
	name(std::move(_name)),
	yields(std::move(_yields))
{
	solAssert(isIdentifier(name), "Template name \"" + name + "\" is not an identifier.");
	std::set<std::string> producedNames;
	for (auto const& [producedName, newName]: yields)
	{
		solAssert(producedNames.insert(producedName).second, "Duplicate yielded region name \"" + producedName + "\".");
		solAssert(isIdentifier(producedName), "Yielded region name \"" + producedName + "\" is not an identifier.");
		solAssert(isIdentifier(newName), "Yielded region name \"" + newName + "\" is not an identifier.");
	}
}

schema::Pointer::Template::Template(std::vector<std::string> _expect, std::unique_ptr<Pointer const> _body):
	expect(std::move(_expect)),
	body(std::move(_body))
{
	std::set<std::string> parameters;
	for (std::string const& parameter: expect)
	{
		solAssert(isIdentifier(parameter), "Template parameter \"" + parameter + "\" is not an identifier.");
		solAssert(parameters.insert(parameter).second, "Duplicate template parameter \"" + parameter + "\".");
	}
	solAssert(body, "Pointer template without a body.");
}

schema::Pointer::Templates::Templates(std::vector<std::pair<std::string, Template>> _templates, std::unique_ptr<Pointer const> _in):
	templates(std::move(_templates)),
	in(std::move(_in))
{
	std::set<std::string> names;
	for (auto const& [templateName, definition]: templates)
	{
		solAssert(isIdentifier(templateName), "Template name \"" + templateName + "\" is not an identifier.");
		solAssert(names.insert(templateName).second, "Duplicate template name \"" + templateName + "\".");
	}
	solAssert(in, "Templates target pointer is missing.");
}


void schema::data::to_json(Json& _json, HexValue const& _hexValue)
{
	std::string hex = toHex(_hexValue.value, HexPrefix::Add);
	if (_hexValue.oddDigitCount)
	{
		solAssert(hex.size() > 2 && hex[2] == '0', "An odd-length hex value must start with a padded half byte.");
		hex.erase(2, 1);
	}
	_json = std::move(hex);
}

void schema::data::to_json(Json& _json, Unsigned const& _unsigned)
{
	std::visit(GenericVisitor{
		[&](HexValue const& _hexValue) { _json = _hexValue; },
		[&](std::uint64_t const _value) { _json = _value; },
	}, _unsigned.value);
}

void schema::data::to_json(Json& _json, Stamp const& _stamp)
{
	_json["schema"] = _stamp.schema;
	_json["version"] = _stamp.version;
}

void schema::materials::to_json(Json& _json, ID const& _id)
{
	std::visit(GenericVisitor{
		[&](std::string const& _hexValue) { _json = _hexValue; },
		[&](std::uint64_t const _value) { _json = _value; },
	}, _id.value);
}

void schema::materials::to_json(Json& _json, Reference const& _source)
{
	_json["id"] = _source.id;
	if (_source.type.has_value())
		_json["type"] = Reference::typeNames.at(*_source.type);
}

void schema::materials::to_json(Json& _json, SourceRange::Range const& _range)
{
	_json["length"] = _range.length;
	_json["offset"] = _range.offset;
}


void schema::materials::to_json(Json& _json, SourceRange const& _sourceRange)
{
	_json["source"] = _sourceRange.source;
	if (_sourceRange.range.has_value())
		_json["range"] = *_sourceRange.range;
}

void schema::materials::to_json(Json& _json, Source const& _source)
{
	_json["id"] = _source.id;
	_json["path"] = _source.path;
	_json["contents"] = _source.contents;
	if (_source.encoding.has_value())
		_json["encoding"] = *_source.encoding;
	_json["language"] = _source.language;
}

void schema::materials::to_json(Json& _json, Compilation::Compiler const& _compiler)
{
	_json["name"] = _compiler.name;
	_json["version"] = _compiler.version;
}

void schema::materials::to_json(Json& _json, Compilation const& _compilation)
{
	_json["id"] = _compilation.id;
	_json["compiler"] = _compilation.compiler;
	if (_compilation.settings.has_value())
		_json["settings"] = *_compilation.settings;
	_json["sources"] = _compilation.sources;
}

void schema::to_json(Json& _json, Type::Reference const& _reference)
{
	_json = Json::object();
	_json["id"] = _reference.id;
}

void schema::to_json(Json& _json, Type::Specifier const& _specifier)
{
	std::visit(GenericVisitor{
		[&](Type::Reference const& _reference) { _json = _reference; },
		[&](std::unique_ptr<Type const> const& _type) { _json = *_type; },
	}, _specifier.value);
}

void schema::to_json(Json& _json, Type::Wrapper const& _wrapper)
{
	_json = Json::object();
	if (_wrapper.name.has_value())
		_json["name"] = *_wrapper.name;
	_json["type"] = _wrapper.type;
}

void schema::to_json(Json& _json, Type::Definition const& _definition)
{
	_json = Json::object();
	if (_definition.name.has_value())
		_json["name"] = *_definition.name;
	if (_definition.location.has_value())
		_json["location"] = *_definition.location;
}

void schema::to_json(Json& _json, Type const& _type)
{
	_json = Json::object();
	std::visit(GenericVisitor{
		[&](Type::UInt const& _uint)
		{
			_json["kind"] = "uint";
			_json["bits"] = _uint.bits;
		},
		[&](Type::Int const& _int)
		{
			_json["kind"] = "int";
			_json["bits"] = _int.bits;
		},
		[&](Type::Bool const&) { _json["kind"] = "bool"; },
		[&](Type::Bytes const& _bytes)
		{
			_json["kind"] = "bytes";
			if (_bytes.size.has_value())
				_json["size"] = *_bytes.size;
		},
		[&](Type::String const& _string)
		{
			_json["kind"] = "string";
			if (_string.encoding.has_value())
				_json["encoding"] = *_string.encoding;
		},
		[&](Type::UFixed const& _ufixed)
		{
			_json["kind"] = "ufixed";
			_json["bits"] = _ufixed.bits;
			_json["places"] = _ufixed.places;
		},
		[&](Type::Fixed const& _fixed)
		{
			_json["kind"] = "fixed";
			_json["bits"] = _fixed.bits;
			_json["places"] = _fixed.places;
		},
		[&](Type::Address const& _address)
		{
			_json["kind"] = "address";
			if (_address.payable.has_value())
				_json["payable"] = *_address.payable;
		},
		[&](Type::Contract const& _contract)
		{
			_json["kind"] = "contract";
			if (_contract.payable.has_value())
				_json["payable"] = *_contract.payable;
			if (_contract.kind == Type::Contract::Kind::Library)
				_json["library"] = true;
			else if (_contract.kind == Type::Contract::Kind::Interface)
				_json["interface"] = true;
			if (_contract.definition.has_value())
				_json["definition"] = *_contract.definition;
		},
		[&](Type::Enum const& _enum)
		{
			_json["kind"] = "enum";
			_json["values"] = _enum.values;
			if (_enum.definition.has_value())
				_json["definition"] = *_enum.definition;
		},
		[&](Type::Alias const& _alias)
		{
			_json["kind"] = "alias";
			_json["contains"] = _alias.contains;
			if (_alias.definition.has_value())
				_json["definition"] = *_alias.definition;
		},
		[&](Type::Array const& _array)
		{
			_json["kind"] = "array";
			_json["contains"] = _array.contains;
			if (_array.count.has_value())
				_json["count"] = *_array.count;
		},
		[&](Type::Mapping const& _mapping)
		{
			_json["kind"] = "mapping";
			_json["contains"] = Json{{"key", _mapping.key}, {"value", _mapping.value}};
		},
		[&](Type::Struct const& _struct)
		{
			_json["kind"] = "struct";
			_json["contains"] = _struct.contains;
			if (_struct.definition.has_value())
				_json["definition"] = *_struct.definition;
		},
		[&](Type::Tuple const& _tuple)
		{
			_json["kind"] = "tuple";
			_json["contains"] = _tuple.contains;
		},
		[&](Type::Function const& _function)
		{
			_json["kind"] = "function";
			_json[Type::Function::visibilityNames.at(_function.visibility)] = true;
			Json contains{{"parameters", _function.parameters}};
			if (_function.returns.has_value())
				contains["returns"] = *_function.returns;
			_json["contains"] = std::move(contains);
			if (_function.definition.has_value())
				_json["definition"] = *_function.definition;
		},
	}, _type.value);
}

void schema::to_json(Json& _json, Pointer::Expression const& _expression)
{
	std::visit(GenericVisitor{
		[&](Pointer::Literal const& _literal) { _json = _literal.value; },
		[&](Pointer::Variable const& _variable) { _json = _variable.identifier; },
		[&](Pointer::Constant const _constant) { _json = Pointer::constantNames.at(_constant); },
		[&](Pointer::Lookup const& _lookup)
		{
			_json = Json{{Pointer::Lookup::propertyNames.at(_lookup.property), _lookup.region}};
		},
		[&](Pointer::Read const& _read) { _json = Json{{"~read", _read.region}}; },
		[&](Pointer::Arithmetic const& _arithmetic)
		{
			_json = Json{{Pointer::Arithmetic::operatorNames.at(_arithmetic.op), _arithmetic.operands}};
		},
		[&](Pointer::Keccak256 const& _keccak256) { _json = Json{{"~keccak256", _keccak256.operands}}; },
		[&](Pointer::Concat const& _concat) { _json = Json{{"~concat", _concat.operands}}; },
		[&](Pointer::Resize const& _resize)
		{
			if (_resize.size.has_value())
				_json = Json{{"~sized" + std::to_string(*_resize.size), *_resize.operand}};
			else
				_json = Json{{"~wordsized", *_resize.operand}};
		},
	}, _expression.value);
}

void schema::to_json(Json& _json, Pointer::Region const& _region)
{
	_json = Json::object();
	if (_region.name.has_value())
		_json["name"] = *_region.name;
	_json["location"] = Pointer::locationNames.at(_region.location);
	if (_region.slot.has_value())
		_json["slot"] = *_region.slot;
	if (_region.offset.has_value())
		_json["offset"] = *_region.offset;
	if (_region.length.has_value())
		_json["length"] = *_region.length;
}

void schema::to_json(Json& _json, Pointer const& _pointer)
{
	std::visit(GenericVisitor{
		[&](Pointer::Region const& _region) { _json = _region; },
		[&](Pointer::Group const& _group) { _json = Json{{"group", _group.members}}; },
		[&](Pointer::List const& _list)
		{
			_json = Json{
				{
					"list",
					Json{
						{"count", _list.count},
						{"each", _list.each},
						{"is", *_list.is},
					},
				},
			};
		},
		[&](Pointer::Conditional const& _conditional)
		{
			_json = Json{{"if", _conditional.condition}, {"then", *_conditional.then}};
			if (_conditional.otherwise)
				_json["else"] = *_conditional.otherwise;
		},
		[&](Pointer::Scope const& _scope)
		{
			if (_scope.definitionEncoding == Pointer::Scope::DefinitionEncoding::Grouped)
			{
				Json definitions = Json::object();
				for (auto const& [variable, expression]: _scope.definitions)
					definitions[variable] = expression;
				_json = Json{{"define", std::move(definitions)}, {"in", *_scope.in}};
				return;
			}

			// Preserve the evaluation order and shadowing of sequential bindings.
			Json inner = *_scope.in;
			for (auto definition = _scope.definitions.rbegin(); definition != _scope.definitions.rend(); ++definition)
				inner = Json{{"define", Json{{definition->first, definition->second}}}, {"in", std::move(inner)}};
			_json = std::move(inner);
		},
		[&](Pointer::TemplateReference const& _reference)
		{
			_json = Json{{"template", _reference.name}};
			if (!_reference.yields.empty())
			{
				Json yields = Json::object();
				for (auto const& [producedName, newName]: _reference.yields)
					yields[producedName] = newName;
				_json["yields"] = std::move(yields);
			}
		},
		[&](Pointer::Templates const& _templates)
		{
			Json templates = Json::object();
			for (auto const& [templateName, definition]: _templates.templates)
				templates[templateName] = definition;
			_json = Json{{"templates", std::move(templates)}, {"in", *_templates.in}};
		},
	}, _pointer.value);
}

void schema::to_json(Json& _json, Pointer::Template const& _template)
{
	_json = Json{{"expect", _template.expect}, {"for", *_template.body}};
}

void schema::to_json(Json& _json, Program::Contract const& _contract)
{
	if (_contract.name.has_value())
		_json["name"] = *_contract.name;
	_json["definition"] = _contract.definition;
}

void schema::program::to_json(Json& _json, Context::Variable const& _contextVariable)
{
	auto const numProperties =
		_contextVariable.identifier.has_value() +
		_contextVariable.declaration.has_value();
	solRequire(numProperties >= 1, EthdebugException, "Context variable has no properties.");
	if (_contextVariable.identifier.has_value())
	{
		solRequire(!_contextVariable.identifier->empty(), EthdebugException, "Variable identifier must not be empty.");
		_json["identifier"] = *_contextVariable.identifier;
	}
	if (_contextVariable.declaration.has_value())
		_json["declaration"] = *_contextVariable.declaration;
}

void schema::program::to_json(Json& _json, Context const& _context)
{
	solRequire(_context.code.has_value() + _context.remark.has_value() + _context.variables.has_value() >= 1, EthdebugException, "Context needs >=1 properties.");
	if (_context.code.has_value())
		_json["code"] = *_context.code;
	if (_context.variables.has_value())
	{
		solRequire(!_context.variables->empty(), EthdebugException, "Context variables must not be empty if provided.");
		_json["variables"] = *_context.variables;
	}
	if (_context.remark.has_value())
		_json["remark"] = *_context.remark;
}

void schema::program::to_json(Json& _json, Instruction::Operation const& _operation)
{
	_json = { {"mnemonic", _operation.mnemonic} };
	if (!_operation.arguments.empty())
		_json["arguments"] = _operation.arguments;
}

void schema::program::to_json(Json& _json, Instruction const& _instruction)
{
	_json["offset"] = _instruction.offset;
	if (_instruction.operation.has_value())
		_json["operation"] = *_instruction.operation;
	if (_instruction.context.has_value())
		_json["context"] = *_instruction.context;
}

void schema::to_json(Json& _json, Program const& _program)
{
	if (_program.ethdebug.has_value())
		_json["ethdebug"] = *_program.ethdebug;
	if (_program.compilation.has_value())
		_json["compilation"] = *_program.compilation;
	_json["contract"] = _program.contract;
	_json["environment"] = _program.environment;
	if (_program.context.has_value())
		_json["context"] = *_program.context;
	_json["instructions"] = _program.instructions;
}

void schema::to_json(Json& _json, Program::Environment const& _environment)
{
	_json = Program::environmentNames.at(_environment);
}

void schema::info::to_json(Json& _json, Resources const& _resources)
{
	if (_resources.ethdebug.has_value())
		_json["ethdebug"] = *_resources.ethdebug;
	_json["types"] = Json::object();
	for (auto const& [id, typeDocument]: _resources.types)
		_json["types"][id] = typeDocument;
	_json["pointers"] = Json::object();
	for (auto const& [name, pointerTemplate]: _resources.pointers)
	{
		solAssert(Pointer::isIdentifier(name), "Pointer template name \"" + name + "\" is not an identifier.");
		_json["pointers"][name] = pointerTemplate;
	}
}

// ---------------------------------------------------------------------------
// Reading

namespace
{

/// @returns the enum value whose name in @a _names is @a _name, if any.
template<typename Enum>
std::optional<Enum> findEnumValue(std::map<Enum, std::string> const& _names, std::string_view _name)
{
	for (auto const& [value, name]: _names)
		if (name == _name)
			return value;
	return std::nullopt;
}

std::string appendMemberToPath(std::string_view _path, std::string_view _name)
{
	return std::string(_path) + "." + std::string(_name);
}

std::string appendIndexToPath(std::string_view _path, size_t _index)
{
	return std::string(_path) + "[" + std::to_string(_index) + "]";
}

/// Limits inline types, pointers and expressions, not references to other table entries.
constexpr size_t maximumNestingDepth = 256;

void requireDepthBelow(size_t _depth, std::string_view _path)
{
	solRequire(
		_depth < maximumNestingDepth,
		schema::UnsupportedEthdebugFeature,
		std::string(_path) + " exceeds solc's ETHDebug inline nesting limit of " + std::to_string(maximumNestingDepth) + "."
	);
}

std::optional<uint64_t> tryReadUnsigned64(Json const& _json)
{
	static_assert(std::same_as<Json::number_unsigned_t, uint64_t>);
	if (isOfType<uint64_t>(_json))
		return get<uint64_t>(_json);
	return std::nullopt;
}

/// JSON Schema allows whole numbers written as floating-point literals, including oversized integers.
bool isNonNegativeWholeFloat(Json const& _json)
{
	if (!_json.is_number_float())
		return false;
	auto const number = _json.get<Json::number_float_t>();
	return number >= 0 && std::isfinite(number) && std::trunc(number) == number;
}

uint64_t unsignedIntegerFromJSON(Json const& _json, std::string_view _path)
{
	auto const number = tryReadUnsigned64(_json);
	if (number.has_value())
		return *number;
	if (isNonNegativeWholeFloat(_json))
		solThrow(schema::UnsupportedEthdebugFeature, std::string(_path) + " must be encoded as an unsigned 64-bit integer in solc.");
	solThrow(JSONValidationError, std::string(_path) + " must be an unsigned 64-bit integer.");
}

std::string identifierFromJSON(Json const& _json, std::string_view _path)
{
	requireValueOfType<std::string>(_json, _path);
	std::string identifier = get<std::string>(_json);
	if (!schema::Pointer::isIdentifier(identifier))
		solThrow(JSONValidationError, std::string(_path) + " must be an identifier.");
	return identifier;
}

void requireIdentifierKey(std::string const& _key, std::string_view _path)
{
	if (!schema::Pointer::isIdentifier(_key))
		solThrow(JSONValidationError, std::string(_path) + " has the member \"" + _key + "\", which is not an identifier.");
}

/// A `0x`-prefixed string of at least one hex digit.
bool isHexString(std::string_view _text)
{
	if (_text.size() < 3 || _text.substr(0, 2) != "0x")
		return false;
	for (char const c: _text.substr(2))
		if (!std::isxdigit(static_cast<unsigned char>(c)))
			return false;
	return true;
}

/// Reject schema extensions that cannot be represented by solc's internal structures.
void requireSupportedMembers(Json const& _json, std::set<std::string_view> const& _allowedMembers, std::string_view _path)
{
	requireObject(_json, _path);
	for (auto const& [name, value]: _json.items())
		solRequire(
			_allowedMembers.contains(name),
			schema::UnsupportedEthdebugFeature,
			appendMemberToPath(_path, name) + " is not supported by solc."
		);
}

/// A decimal number without leading zeros.
bool isCanonicalDecimal(std::string_view _text)
{
	if (_text.empty() || (_text.size() > 1 && _text.front() == '0'))
		return false;
	for (char const c: _text)
		if (!std::isdigit(static_cast<unsigned char>(c)))
			return false;
	return true;
}

schema::Type::Definition definitionFromJSON(Json const& _json, std::string_view _path)
{
	requireSupportedMembers(_json, {"name", "location"}, _path);
	requireTypeForOptionalMember<std::string>(_json, "name", _path);
	std::optional<std::string> name;
	if (_json.contains("name"))
		name = get<std::string>(_json.at("name"));
	std::optional<schema::materials::SourceRange> location;
	if (_json.contains("location"))
		location = schema::materials::sourceRangeFromJSON(_json.at("location"), appendMemberToPath(_path, "location"));
	if (!name.has_value() && !location.has_value())
		solThrow(JSONValidationError, std::string(_path) + " must have a name or a location.");
	if (name.has_value() && name->empty())
		solThrow(schema::UnsupportedEthdebugFeature, appendMemberToPath(_path, "name") + " must not be empty for a Solidity type definition.");
	return schema::Type::Definition{std::move(name), std::move(location)};
}

std::optional<schema::Type::Definition> optionalDefinitionFromJSON(Json const& _json, std::string_view _path)
{
	if (_json.contains("definition"))
		return definitionFromJSON(_json.at("definition"), appendMemberToPath(_path, "definition"));
	return std::nullopt;
}

std::optional<schema::data::Unsigned> optionalUnsignedMemberFromJSON(Json const& _json, std::string_view _name, std::string_view _path)
{
	if (_json.contains(_name))
		return schema::data::unsignedFromJSON(_json.at(_name), appendMemberToPath(_path, _name));
	return std::nullopt;
}

unsigned bitsFromJSON(Json const& _json, std::string_view _path)
{
	requireMemberOfType<unsigned>(_json, "bits", _path);
	unsigned const bits = get<unsigned>(_json.at("bits"));
	if (!schema::Type::isValidWidth(bits))
		solThrow(JSONValidationError, appendMemberToPath(_path, "bits") + " must be a multiple of 8 between 8 and 256.");
	return bits;
}

unsigned placesFromJSON(Json const& _json, std::string_view _path)
{
	requireMemberOfType<unsigned>(_json, "places", _path);
	unsigned const places = get<unsigned>(_json.at("places"));
	if (!schema::Type::isValidPlaces(places))
		solThrow(JSONValidationError, appendMemberToPath(_path, "places") + " must be between 1 and 80.");
	return places;
}

schema::Type typeFromJSON(Json const& _json, std::string_view _path, size_t _depth);
schema::Type::Wrapper typeWrapperFromJSON(Json const& _json, std::string_view _path, size_t _depth);

std::vector<schema::Type::Wrapper> typeWrappersFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	requireArray(_json, _path);
	std::vector<schema::Type::Wrapper> wrappers;
	for (size_t index = 0; index < _json.size(); ++index)
		wrappers.emplace_back(typeWrapperFromJSON(_json.at(index), appendIndexToPath(_path, index), _depth));
	return wrappers;
}

schema::Type::Specifier typeSpecifierFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	requireObject(_json, _path);
	// A specifier with an `id` is a reference; anything else must be a type.
	if (_json.contains("id"))
	{
		requireOnlyMembers(_json, {"id"}, _path);
		return schema::Type::Specifier{schema::Type::Reference{schema::materials::idFromJSON(_json.at("id"), appendMemberToPath(_path, "id"))}};
	}
	return schema::Type::Specifier{std::make_unique<schema::Type const>(typeFromJSON(_json, _path, _depth))};
}

schema::Type::Wrapper typeWrapperFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	requireSupportedMembers(_json, {"name", "type"}, _path);
	requireTypeForOptionalMember<std::string>(_json, "name", _path);
	requireMember(_json, "type", _path);
	return schema::Type::Wrapper{
		_json.contains("name") ? std::optional{get<std::string>(_json.at("name"))} : std::nullopt,
		typeSpecifierFromJSON(_json.at("type"), appendMemberToPath(_path, "type"), _depth),
	};
}

schema::Type typeFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	requireDepthBelow(_depth, _path);
	requireMemberOfType<std::string>(_json, "kind", _path);
	std::string const kind = get<std::string>(_json.at("kind"));
	auto const requireClass = [&](std::string_view _class) {
		requireTypeForOptionalMember<std::string>(_json, "class", _path);
		if (_json.contains("class") && get<std::string>(_json.at("class")) != _class)
			solThrow(
				JSONValidationError,
				appendMemberToPath(_path, "class") + " must be \"" + std::string(_class) + "\" for kind \"" + kind + "\"."
			);
	};
	auto const validateElementaryType = [&](std::set<std::string_view> _members) {
		_members.insert("class");
		_members.insert("kind");
		requireClass("elementary");
		solRequire(
			!_json.contains("contains"),
			JSONValidationError,
			appendMemberToPath(_path, "contains") + " is not allowed on an elementary type."
		);
		requireSupportedMembers(_json, _members, _path);
	};
	auto const validateComplexType = [&](std::set<std::string_view> _members) {
		_members.insert("class");
		_members.insert("kind");
		_members.insert("contains");
		requireClass("complex");
		requireMember(_json, "contains", _path);
		requireSupportedMembers(_json, _members, _path);
	};
	std::string const componentsPath = appendMemberToPath(_path, "contains");

	if (kind == "uint")
	{
		validateElementaryType({"bits"});
		return schema::Type{schema::Type::UInt{bitsFromJSON(_json, _path)}};
	}
	if (kind == "int")
	{
		validateElementaryType({"bits"});
		return schema::Type{schema::Type::Int{bitsFromJSON(_json, _path)}};
	}
	if (kind == "bool")
	{
		validateElementaryType({});
		return schema::Type{schema::Type::Bool{}};
	}
	if (kind == "bytes")
	{
		validateElementaryType({"size"});
		if (!_json.contains("size"))
			return schema::Type{schema::Type::Bytes{}};
		std::string const sizePath = appendMemberToPath(_path, "size");
		uint64_t const size = unsignedIntegerFromJSON(_json.at("size"), sizePath);
		solRequire(
			size >= 1 && size <= 32,
			schema::UnsupportedEthdebugFeature,
			sizePath + " must be between 1 and 32 for a Solidity fixed bytes type."
		);
		return schema::Type{schema::Type::Bytes{.size = size}};
	}
	if (kind == "string")
	{
		validateElementaryType({"encoding"});
		requireTypeForOptionalMember<std::string>(_json, "encoding", _path);
		if (!_json.contains("encoding"))
			return schema::Type{schema::Type::String{}};
		std::string encoding = get<std::string>(_json.at("encoding"));
		solRequire(
			encoding == "utf-8",
			schema::UnsupportedEthdebugFeature,
			appendMemberToPath(_path, "encoding") + " must be \"utf-8\". Solidity strings use UTF-8."
		);
		return schema::Type{schema::Type::String{.encoding = std::move(encoding)}};
	}
	if (kind == "ufixed")
	{
		validateElementaryType({"bits", "places"});
		return schema::Type{schema::Type::UFixed{bitsFromJSON(_json, _path), placesFromJSON(_json, _path)}};
	}
	if (kind == "fixed")
	{
		validateElementaryType({"bits", "places"});
		return schema::Type{schema::Type::Fixed{bitsFromJSON(_json, _path), placesFromJSON(_json, _path)}};
	}
	if (kind == "address")
	{
		validateElementaryType({"payable"});
		requireTypeForOptionalMember<bool>(_json, "payable", _path);
		return schema::Type{schema::Type::Address{
			_json.contains("payable") ? std::optional{get<bool>(_json.at("payable"))} : std::nullopt,
		}};
	}
	if (kind == "contract")
	{
		validateElementaryType({"payable", "library", "interface", "definition"});
		requireTypeForOptionalMember<bool>(_json, "payable", _path);
		requireTypeForOptionalMember<bool>(_json, "library", _path);
		requireTypeForOptionalMember<bool>(_json, "interface", _path);
		bool const library = getOrDefault<bool>(_json, "library");
		bool const interface = getOrDefault<bool>(_json, "interface");
		solRequire(
			!library || !interface,
			JSONValidationError,
			std::string(_path) + " cannot be both a library and an interface."
		);
		solRequire(
			!library,
			schema::UnsupportedEthdebugFeature,
			appendMemberToPath(_path, "library") + " must be false. Solidity does not allow variables of library types."
		);
		schema::Type::Contract contract;
		if (_json.contains("payable"))
			contract.payable = get<bool>(_json.at("payable"));
		contract.kind = interface ? schema::Type::Contract::Kind::Interface : schema::Type::Contract::Kind::Contract;
		contract.definition = optionalDefinitionFromJSON(_json, _path);
		return schema::Type{std::move(contract)};
	}
	if (kind == "enum")
	{
		validateElementaryType({"values", "definition"});
		schema::Type::Enum document;
		requireMember(_json, "values", _path);
		Json const& values = _json.at("values");
		std::string const valuesPath = appendMemberToPath(_path, "values");
		requireArray(values, valuesPath);
		solRequire(
			!values.empty() && values.size() <= 256,
			schema::UnsupportedEthdebugFeature,
			valuesPath + " must contain between 1 and 256 members for a Solidity enum."
		);
		std::set<std::string> memberNames;
		for (size_t index = 0; index < values.size(); ++index)
		{
			Json const& member = values.at(index);
			std::string const memberPath = appendIndexToPath(valuesPath, index);
			solRequire(
				member.is_string(),
				schema::UnsupportedEthdebugFeature,
				memberPath + " must be a string. Solidity enum members are named."
			);
			auto const& name = member.get_ref<Json::string_t const&>();
			solRequire(
				memberNames.insert(name).second,
				schema::UnsupportedEthdebugFeature,
				memberPath + " duplicates \"" + name + "\". Solidity enum member names must be unique."
			);
			document.values.push_back(name);
		}
		document.definition = optionalDefinitionFromJSON(_json, _path);
		return schema::Type{std::move(document)};
	}
	if (kind == "alias")
	{
		validateComplexType({"definition"});
		return schema::Type{schema::Type::Alias{
			typeWrapperFromJSON(_json.at("contains"), componentsPath, _depth + 1),
			optionalDefinitionFromJSON(_json, _path),
		}};
	}
	if (kind == "array")
	{
		validateComplexType({"count"});
		std::optional<schema::data::Unsigned> count = optionalUnsignedMemberFromJSON(_json, "count", _path);
		if (count.has_value())
		{
			std::string const countPath = appendMemberToPath(_path, "count");
			solRequire(
				!isZero(*count),
				schema::UnsupportedEthdebugFeature,
				countPath + " must be greater than zero. Solidity does not allow zero-length fixed arrays."
			);
			solRequire(
				schema::Type::Array::countFitsUint256(*count),
				schema::UnsupportedEthdebugFeature,
				countPath + " exceeds the uint256 limit for a Solidity fixed array length."
			);
		}
		return schema::Type{schema::Type::Array{
			typeWrapperFromJSON(_json.at("contains"), componentsPath, _depth + 1),
			std::move(count),
		}};
	}
	if (kind == "mapping")
	{
		validateComplexType({});
		Json const& components = _json.at("contains");
		requireSupportedMembers(components, {"key", "value"}, componentsPath);
		requireMember(components, "key", componentsPath);
		requireMember(components, "value", componentsPath);
		return schema::Type{schema::Type::Mapping{
			typeWrapperFromJSON(components.at("key"), appendMemberToPath(componentsPath, "key"), _depth + 1),
			typeWrapperFromJSON(components.at("value"), appendMemberToPath(componentsPath, "value"), _depth + 1),
		}};
	}
	if (kind == "struct")
	{
		validateComplexType({"definition"});
		return schema::Type{schema::Type::Struct{
			typeWrappersFromJSON(_json.at("contains"), componentsPath, _depth + 1),
			optionalDefinitionFromJSON(_json, _path),
		}};
	}
	if (kind == "tuple")
	{
		validateComplexType({});
		return schema::Type{schema::Type::Tuple{typeWrappersFromJSON(_json.at("contains"), componentsPath, _depth + 1)}};
	}
	if (kind == "function")
	{
		validateComplexType({"internal", "external", "definition"});
		requireTypeForOptionalMember<bool>(_json, "internal", _path);
		requireTypeForOptionalMember<bool>(_json, "external", _path);
		bool const internal = getOrDefault<bool>(_json, "internal");
		bool const external = getOrDefault<bool>(_json, "external");
		if (internal == external)
			solThrow(JSONValidationError, std::string(_path) + " must be either internal or external.");
		Json const& components = _json.at("contains");
		requireSupportedMembers(components, {"parameters", "returns", "contract"}, componentsPath);
		requireMember(components, "parameters", componentsPath);
		solRequire(
			!components.contains("contract"),
			schema::UnsupportedEthdebugFeature,
			appendMemberToPath(componentsPath, "contract") + " is not supported. A Solidity function type is not tied to a particular contract."
		);
		schema::Type::Function function{
			internal ? schema::Type::Function::Visibility::Internal : schema::Type::Function::Visibility::External,
			typeWrapperFromJSON(components.at("parameters"), appendMemberToPath(componentsPath, "parameters"), _depth + 1),
			std::nullopt,
			optionalDefinitionFromJSON(_json, _path),
		};
		if (components.contains("returns"))
			function.returns = typeWrapperFromJSON(components.at("returns"), appendMemberToPath(componentsPath, "returns"), _depth + 1);
		return schema::Type{std::move(function)};
	}
	solThrow(JSONValidationError, appendMemberToPath(_path, "kind") + " has the unknown value \"" + kind + "\".");
}

schema::Pointer::Expression expressionFromJSON(Json const& _json, std::string_view _path, size_t _depth);
schema::Pointer pointerFromJSON(Json const& _json, std::string_view _path, size_t _depth);
schema::Pointer::Template templateFromJSON(Json const& _json, std::string_view _path, size_t _depth);

std::string regionReferenceFromJSON(Json const& _json, std::string_view _path)
{
	requireValueOfType<std::string>(_json, _path);
	std::string reference = get<std::string>(_json);
	if (reference != "~this" && !schema::Pointer::isIdentifier(reference))
		solThrow(JSONValidationError, std::string(_path) + " must name a region.");
	return reference;
}

schema::Pointer::Operands operandsFromJSON(Json const& _json, std::string_view _path, size_t _depth, std::optional<size_t> _arity)
{
	requireArray(_json, _path);
	if (_arity.has_value() && _json.size() != *_arity)
		solThrow(JSONValidationError, std::string(_path) + " must have exactly " + std::to_string(*_arity) + " operands.");
	schema::Pointer::Operands operands;
	for (size_t index = 0; index < _json.size(); ++index)
		operands.emplace_back(expressionFromJSON(_json.at(index), appendIndexToPath(_path, index), _depth + 1));
	return operands;
}

schema::Pointer::Expression expressionFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	using Pointer = schema::Pointer;
	requireDepthBelow(_depth, _path);

	if (_json.is_string())
	{
		std::string identifier = get<std::string>(_json);
		std::optional<Pointer::Constant> const constant = findEnumValue(Pointer::constantNames, identifier);
		if (constant.has_value())
			return Pointer::Expression{*constant};
		if (Pointer::isIdentifier(identifier))
			return Pointer::Expression{Pointer::Variable{std::move(identifier)}};
	}
	if (_json.is_number() || _json.is_string())
		return Pointer::Expression{Pointer::Literal{schema::data::unsignedFromJSON(_json, _path)}};

	requireObject(_json, _path);
	if (_json.size() != 1)
		solThrow(JSONValidationError, std::string(_path) + " must have exactly one member.");
	std::string const key = _json.begin().key();
	Json const& value = _json.begin().value();
	std::string const valuePath = appendMemberToPath(_path, key);

	std::optional<Pointer::Lookup::Property> const property = findEnumValue(Pointer::Lookup::propertyNames, key);
	if (property.has_value())
		return Pointer::Expression{Pointer::Lookup{*property, regionReferenceFromJSON(value, valuePath)}};
	if (key == "~read")
		return Pointer::Expression{Pointer::Read{regionReferenceFromJSON(value, valuePath)}};
	std::optional<Pointer::Arithmetic::Operator> const arithmeticOperator = findEnumValue(Pointer::Arithmetic::operatorNames, key);
	if (arithmeticOperator.has_value())
	{
		using Operator = Pointer::Arithmetic::Operator;
		bool const binary = *arithmeticOperator == Operator::Difference || *arithmeticOperator == Operator::Quotient || *arithmeticOperator == Operator::Remainder;
		std::optional<size_t> const arity = binary ? std::optional<size_t>{2} : std::nullopt;
		return Pointer::Expression{Pointer::Arithmetic{*arithmeticOperator, operandsFromJSON(value, valuePath, _depth, arity)}};
	}
	if (key == "~keccak256")
		return Pointer::Expression{Pointer::Keccak256{operandsFromJSON(value, valuePath, _depth, std::nullopt)}};
	if (key == "~concat")
		return Pointer::Expression{Pointer::Concat{operandsFromJSON(value, valuePath, _depth, std::nullopt)}};
	if (key == "~wordsized")
		return Pointer::Expression{Pointer::Resize{std::nullopt, std::make_unique<Pointer::Expression const>(expressionFromJSON(value, valuePath, _depth + 1))}};
	if (key.starts_with("~sized"))
	{
		std::string_view const width = std::string_view(key).substr(6);
		if (!isCanonicalDecimal(width) || width == "0")
			solThrow(JSONValidationError, std::string(_path) + " has the malformed resize key \"" + key + "\".");
		std::optional<uint64_t> const size = parseArithmetic<uint64_t>(width);
		solRequire(
			size.has_value(),
			schema::UnsupportedEthdebugFeature,
			valuePath + " exceeds solc's unsigned 64-bit resize width limit."
		);
		return Pointer::Expression{Pointer::Resize{size, std::make_unique<Pointer::Expression const>(expressionFromJSON(value, valuePath, _depth + 1))}};
	}
	solThrow(JSONValidationError, std::string(_path) + " has the unknown expression key \"" + key + "\".");
}

void collectReferencedVariables(schema::Pointer::Expression const& _expression, std::set<std::string_view>& _variables)
{
	using Pointer = schema::Pointer;
	auto const collectOperands = [&](Pointer::Operands const& _operands) {
		for (Pointer::Expression const& operand: _operands)
			collectReferencedVariables(operand, _variables);
	};
	std::visit(GenericVisitor{
		[&](Pointer::Variable const& _variable) { _variables.insert(_variable.identifier); },
		[&](Pointer::Arithmetic const& _arithmetic) { collectOperands(_arithmetic.operands); },
		[&](Pointer::Keccak256 const& _hash) { collectOperands(_hash.operands); },
		[&](Pointer::Concat const& _concat) { collectOperands(_concat.operands); },
		[&](Pointer::Resize const& _resize) { collectReferencedVariables(*_resize.operand, _variables); },
		[](Pointer::Literal const&) {},
		[](Pointer::Constant) {},
		[](Pointer::Lookup const&) {},
		[](Pointer::Read const&) {},
	}, _expression.value);
}

schema::Pointer::Scope::Definitions readScopeDefinitions(Json const& _json, std::string_view _path, size_t _depth)
{
	using Definitions = schema::Pointer::Scope::Definitions;
	requireObject(_json, _path);
	if (_json.empty())
		solThrow(
			schema::UnsupportedEthdebugFeature,
			std::string(_path) + " must define at least one variable. Solc does not support empty pointer scopes."
		);

	Definitions definitions;
	definitions.reserve(_json.size());
	for (auto const& [name, value]: _json.items())
	{
		requireIdentifierKey(name, _path);
		definitions.emplace_back(name, expressionFromJSON(value, appendMemberToPath(_path, name), _depth));
	}

	std::map<std::string_view, size_t> definitionIndices;
	for (size_t index = 0; index < definitions.size(); ++index)
		definitionIndices.emplace(definitions[index].first, index);

	std::vector<std::vector<size_t>> dependents(definitions.size());
	std::vector<size_t> dependencyCounts(definitions.size());
	for (size_t index = 0; index < definitions.size(); ++index)
	{
		std::set<std::string_view> references;
		collectReferencedVariables(definitions[index].second, references);
		for (std::string_view reference: references)
		{
			auto const dependency = definitionIndices.find(reference);
			// A self-reference names an enclosing binding, not this definition.
			if (dependency != definitionIndices.end() && dependency->second != index)
			{
				dependents[dependency->second].push_back(index);
				++dependencyCounts[index];
			}
		}
	}

	// Order dependencies before their users without recursing through the graph.
	std::vector<size_t> ready;
	ready.reserve(definitions.size());
	for (size_t index = 0; index < definitions.size(); ++index)
		if (dependencyCounts[index] == 0)
			ready.push_back(index);
	for (size_t next = 0; next < ready.size(); ++next)
		for (size_t dependent: dependents[ready[next]])
			if (--dependencyCounts[dependent] == 0)
				ready.push_back(dependent);
	if (ready.size() != definitions.size())
		solThrow(JSONValidationError, std::string(_path) + " has cyclic variable dependencies.");

	Definitions sorted;
	sorted.reserve(definitions.size());
	for (size_t index: ready)
		sorted.push_back(std::move(definitions[index]));
	return sorted;
}

std::optional<schema::Pointer::Expression> optionalExpressionMemberFromJSON(
	Json const& _json,
	std::string_view _name,
	std::string_view _path,
	size_t _depth
)
{
	if (_json.contains(_name))
		return expressionFromJSON(_json.at(_name), appendMemberToPath(_path, _name), _depth + 1);
	return std::nullopt;
}

schema::Pointer::Region regionFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	using Location = schema::Pointer::Location;
	requireOnlyMembers(_json, {"name", "location", "slot", "offset", "length"}, _path);
	std::optional<std::string> name;
	if (_json.contains("name"))
		name = identifierFromJSON(_json.at("name"), appendMemberToPath(_path, "name"));
	requireMemberOfType<std::string>(_json, "location", _path);
	std::string const locationName = get<std::string>(_json.at("location"));
	std::optional<Location> const location = findEnumValue(schema::Pointer::locationNames, locationName);
	if (!location.has_value())
		solThrow(JSONValidationError, appendMemberToPath(_path, "location") + " has an unknown value: \"" + locationName + "\".");
	bool const wordOriented = *location == Location::Stack || *location == Location::Storage || *location == Location::Transient;
	std::optional<schema::Pointer::Expression> slot = optionalExpressionMemberFromJSON(_json, "slot", _path, _depth);
	std::optional<schema::Pointer::Expression> offset = optionalExpressionMemberFromJSON(_json, "offset", _path, _depth);
	std::optional<schema::Pointer::Expression> length = optionalExpressionMemberFromJSON(_json, "length", _path, _depth);
	// Word-oriented locations address by slot, byte-oriented ones by offset and length.
	if (wordOriented && !slot.has_value())
		solThrow(JSONValidationError, std::string(_path) + " must address its slot.");
	if (!wordOriented && (slot.has_value() || !offset.has_value() || !length.has_value()))
		solThrow(JSONValidationError, std::string(_path) + " must address its offset and length, and has no slot.");
	return schema::Pointer::Region{std::move(name), *location, std::move(slot), std::move(offset), std::move(length)};
}

schema::Pointer pointerFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	using Pointer = schema::Pointer;
	requireDepthBelow(_depth, _path);
	requireObject(_json, _path);
	auto const readNestedPointer = [&](Json const& _sub, std::string const& _subPath) {
		return std::make_unique<Pointer const>(pointerFromJSON(_sub, _subPath, _depth + 1));
	};

	if (_json.contains("location"))
		return Pointer{regionFromJSON(_json, _path, _depth)};
	if (_json.contains("group"))
	{
		requireOnlyMembers(_json, {"group"}, _path);
		Json const& members = _json.at("group");
		std::string const groupPath = appendMemberToPath(_path, "group");
		requireArray(members, groupPath);
		if (members.empty())
			solThrow(JSONValidationError, groupPath + " must have at least one member.");
		std::vector<Pointer> groupMembers;
		for (size_t index = 0; index < members.size(); ++index)
			groupMembers.emplace_back(pointerFromJSON(members.at(index), appendIndexToPath(groupPath, index), _depth + 1));
		return Pointer{Pointer::Group{std::move(groupMembers)}};
	}
	if (_json.contains("list"))
	{
		requireOnlyMembers(_json, {"list"}, _path);
		std::string const listPath = appendMemberToPath(_path, "list");
		Json const& list = _json.at("list");
		requireOnlyMembers(list, {"count", "each", "is"}, listPath);
		requireMember(list, "count", listPath);
		requireMember(list, "each", listPath);
		requireMember(list, "is", listPath);
		return Pointer{Pointer::List{
			expressionFromJSON(list.at("count"), appendMemberToPath(listPath, "count"), _depth + 1),
			identifierFromJSON(list.at("each"), appendMemberToPath(listPath, "each")),
			readNestedPointer(list.at("is"), appendMemberToPath(listPath, "is")),
		}};
	}
	if (_json.contains("if"))
	{
		requireOnlyMembers(_json, {"if", "then", "else"}, _path);
		requireMember(_json, "then", _path);
		Pointer::Conditional conditional{
			expressionFromJSON(_json.at("if"), appendMemberToPath(_path, "if"), _depth + 1),
			readNestedPointer(_json.at("then"), appendMemberToPath(_path, "then")),
			nullptr,
		};
		if (_json.contains("else"))
			conditional.otherwise = readNestedPointer(_json.at("else"), appendMemberToPath(_path, "else"));
		return Pointer{std::move(conditional)};
	}
	if (_json.contains("define"))
	{
		requireOnlyMembers(_json, {"define", "in"}, _path);
		requireMember(_json, "in", _path);
		return Pointer{Pointer::Scope{
			readScopeDefinitions(_json.at("define"), appendMemberToPath(_path, "define"), _depth + 1),
			readNestedPointer(_json.at("in"), appendMemberToPath(_path, "in")),
			Pointer::Scope::DefinitionEncoding::Grouped,
		}};
	}
	if (_json.contains("template"))
	{
		requireOnlyMembers(_json, {"template", "yields"}, _path);
		std::string name = identifierFromJSON(_json.at("template"), appendMemberToPath(_path, "template"));
		std::vector<std::pair<std::string, std::string>> yields;
		if (_json.contains("yields"))
		{
			Json const& yieldsJson = _json.at("yields");
			std::string const yieldsPath = appendMemberToPath(_path, "yields");
			requireObject(yieldsJson, yieldsPath);
			for (auto const& [producedName, newName]: yieldsJson.items())
			{
				requireIdentifierKey(producedName, yieldsPath);
				yields.emplace_back(producedName, identifierFromJSON(newName, appendMemberToPath(yieldsPath, producedName)));
			}
		}
		return Pointer{Pointer::TemplateReference{std::move(name), std::move(yields)}};
	}
	if (_json.contains("templates"))
	{
		requireOnlyMembers(_json, {"templates", "in"}, _path);
		requireMember(_json, "in", _path);
		std::vector<std::pair<std::string, Pointer::Template>> templates;
		Json const& definitions = _json.at("templates");
		std::string const templatesPath = appendMemberToPath(_path, "templates");
		requireObject(definitions, templatesPath);
		for (auto const& [templateName, definition]: definitions.items())
		{
			requireIdentifierKey(templateName, templatesPath);
			templates.emplace_back(templateName, templateFromJSON(definition, appendMemberToPath(templatesPath, templateName), _depth + 1));
		}
		return Pointer{Pointer::Templates{
			std::move(templates),
			readNestedPointer(_json.at("in"), appendMemberToPath(_path, "in")),
		}};
	}
	solThrow(JSONValidationError, std::string(_path) + " is not a pointer: expected one of location, group, list, if, define, template or templates.");
}

schema::Pointer::Template templateFromJSON(Json const& _json, std::string_view _path, size_t _depth)
{
	requireOnlyMembers(_json, {"expect", "for"}, _path);
	std::vector<std::string> expect;
	std::set<std::string> parameters;
	requireMember(_json, "expect", _path);
	requireMember(_json, "for", _path);
	Json const& expectJson = _json.at("expect");
	std::string const expectPath = appendMemberToPath(_path, "expect");
	requireArray(expectJson, expectPath);
	for (size_t index = 0; index < expectJson.size(); ++index)
	{
		std::string parameter = identifierFromJSON(expectJson.at(index), appendIndexToPath(expectPath, index));
		if (!parameters.insert(parameter).second)
			solThrow(
				schema::UnsupportedEthdebugFeature,
				appendIndexToPath(expectPath, index) + " duplicates \"" + parameter + "\". Solc requires unique template parameters."
			);
		expect.emplace_back(std::move(parameter));
	}
	return schema::Pointer::Template{
		std::move(expect),
		std::make_unique<schema::Pointer const>(pointerFromJSON(_json.at("for"), appendMemberToPath(_path, "for"), _depth)),
	};
}

}

schema::data::Unsigned schema::data::unsignedFromJSON(Json const& _json, std::string_view _path)
{
	auto const number = tryReadUnsigned64(_json);
	if (number.has_value())
		return Unsigned{*number};
	if (_json.is_string())
	{
		auto const& hex = _json.get_ref<Json::string_t const&>();
		// Odd-digit pointer literals are integers, not width-bearing byte values.
		if (isHexString(hex))
			return Unsigned{HexValue{fromHex(hex), hex.size() % 2 != 0}};
	}
	if (isNonNegativeWholeFloat(_json))
		solThrow(
			UnsupportedEthdebugFeature,
			std::string(_path) + " must be encoded as an unsigned 64-bit integer or a 0x-prefixed hex string in solc."
		);
	solThrow(JSONValidationError, std::string(_path) + " must be an unsigned 64-bit integer or a 0x-prefixed hex string.");
}

schema::materials::ID schema::materials::idFromJSON(Json const& _json, std::string_view _path)
{
	if (_json.is_string())
		return ID{_json.get<std::string>()};
	auto const number = tryReadUnsigned64(_json);
	if (number.has_value())
		return ID{*number};
	if (_json.is_number())
		solThrow(UnsupportedEthdebugFeature, std::string(_path) + " must be a string or an unsigned 64-bit integer in solc.");
	solThrow(JSONValidationError, std::string(_path) + " must be a string or an unsigned 64-bit integer.");
}

schema::materials::SourceRange schema::materials::sourceRangeFromJSON(Json const& _json, std::string_view _path)
{
	requireOnlyMembers(_json, {"source", "range", "compilation"}, _path);
	SourceRange sourceRange;
	requireMember(_json, "source", _path);
	solRequire(
		!_json.contains("compilation"),
		UnsupportedEthdebugFeature,
		appendMemberToPath(_path, "compilation") + " is not supported by solc."
	);
	Json const& source = _json.at("source");
	std::string const sourcePath = appendMemberToPath(_path, "source");
	requireOnlyMembers(source, {"id", "type"}, sourcePath);
	requireMember(source, "id", sourcePath);
	sourceRange.source.id = idFromJSON(source.at("id"), appendMemberToPath(sourcePath, "id"));
	requireTypeForOptionalMember<std::string>(source, "type", sourcePath);
	if (source.contains("type"))
	{
		std::string const typeOfReference = get<std::string>(source.at("type"));
		sourceRange.source.type = findEnumValue(Reference::typeNames, typeOfReference);
		if (!sourceRange.source.type.has_value())
			solThrow(
				JSONValidationError,
				appendMemberToPath(sourcePath, "type") + " has an unknown value: \"" + typeOfReference + "\"."
			);
	}
	if (_json.contains("range"))
	{
		Json const& range = _json.at("range");
		std::string const rangePath = appendMemberToPath(_path, "range");
		requireOnlyMembers(range, {"offset", "length"}, rangePath);
		requireMember(range, "length", rangePath);
		requireMember(range, "offset", rangePath);
		sourceRange.range = SourceRange::Range{
			.length = data::unsignedFromJSON(range.at("length"), appendMemberToPath(rangePath, "length")),
			.offset = data::unsignedFromJSON(range.at("offset"), appendMemberToPath(rangePath, "offset")),
		};
	}
	return sourceRange;
}

schema::Type schema::typeFromJSON(Json const& _json, std::string_view _path)
{
	return ::typeFromJSON(_json, _path, 0);
}

schema::Type::Wrapper schema::typeWrapperFromJSON(Json const& _json, std::string_view _path)
{
	return ::typeWrapperFromJSON(_json, _path, 0);
}

schema::Pointer::Expression schema::expressionFromJSON(Json const& _json, std::string_view _path)
{
	return ::expressionFromJSON(_json, _path, 0);
}

schema::Pointer schema::pointerFromJSON(Json const& _json, std::string_view _path)
{
	return ::pointerFromJSON(_json, _path, 0);
}

schema::Pointer::Template schema::templateFromJSON(Json const& _json, std::string_view _path)
{
	return ::templateFromJSON(_json, _path, 0);
}

std::map<std::string, schema::Type> schema::info::typesFromJSON(Json const& _json, std::string_view _path)
{
	requireObject(_json, _path);
	std::map<std::string, schema::Type> types;
	for (auto const& [id, document]: _json.items())
		types.emplace(id, ::typeFromJSON(document, appendMemberToPath(_path, id), 0));
	return types;
}

std::map<std::string, schema::Pointer::Template> schema::info::pointersFromJSON(Json const& _json, std::string_view _path)
{
	requireObject(_json, _path);
	std::map<std::string, Pointer::Template> pointers;
	for (auto const& [name, definition]: _json.items())
	{
		solRequire(
			Pointer::isIdentifier(name),
			UnsupportedEthdebugFeature,
			appendMemberToPath(_path, name) + " is not a supported template ID. Solc requires an identifier."
		);
		pointers.emplace(name, ::templateFromJSON(definition, appendMemberToPath(_path, name), 0));
	}
	return pointers;
}
