// Earth & Beyond client (reconstruction): app\shared\symbol_substitution.cpp. Notes at the end of the file.
#include "symbol_substitution.h"
#include "g_assert.h"

#include "message.h"

SymbolTableClass::SymbolTableClass()
{
}

SymbolTableClass::~SymbolTableClass()
{
	Symbols.clear();
}

void SymbolTableClass::Add_Symbol(const std::string &name, const std::string &value)
{
	Symbols[name] = value;
}

const std::string &SymbolTableClass::Get_Value(const std::string &name) const  // NAME 5 thunk probable [name 2]
{
	std::hash_map<std::string, std::string>::const_iterator it = Symbols.find(name);  // NAME 1 neutral: a map iterator
	if (it == Symbols.end()) {
		static std::string empty("");
		return empty;
	}
	return it->second;
}

void SymbolTableClass::Clear_Table()
{
	Symbols.clear();
}








































// The three helpers are inlined into Substitute_Symbols in the client (the notes at the end say what shows them).
static bool Is_Escaped(const std::string &str, size_t pos)  // NAME 2 builder [str 2, pos 2]: a backslash stands before the character at pos
{
	return pos != 0 && str.at(pos - 1) == '\\';
}

static size_t Find_Unescaped_Dollar(const std::string &str, size_t pos)	// NAME 3 agree qwen+sonnet; was Find_Mark: describes what it does (not in the client: inlined into both searches)
{
	size_t index = str.find('$', pos);  // NAME 1 neutral [index]: a string position
	while (index != std::string::npos && Is_Escaped(str, index)) {
		index = str.find('$', index + 1);
	}
	return index;
}

static void Unescape_Symbols(std::string &str)  // NAME 2 builder [str 2]: undoes Escape_Symbols, '\$' back to '$'
{
	for (std::string::iterator it = str.begin(); it != str.end(); ++it) {  // NAME 1 neutral: a string iterator
		if (*it == '\\' && it + 1 != str.end() && it[1] == '$') {
			it = str.erase(it);
		}
	}
}

// 0x4FD3B0
bool Substitute_Symbols(std::string &str, const SymbolTableClass &symbols)
{
	std::string original(str);
	size_t start;
	size_t end;

	while (true) {
		start = Find_Unescaped_Dollar(str, 0);
		if (start == std::string::npos) break;

		end = Find_Unescaped_Dollar(str, start + 1);
		if (end == std::string::npos) {
			Message_Error("", "SymbolSubstitution", __FILE__, __LINE__, "Unmatched '%c' pair! Cannot perform string substitution on string \"%s\"", '$', original.c_str());
			str = original;
			return false;
		}

		size_t len = end - start + 1;
		std::string name = str.substr(start + 1, len - 2);
		const std::string &value = symbols.Get_Value(name);  // NAME 1 neutral
		if (value.length() == 0) {
			str.erase(start, len);
		} else {
			size_t size = str.length() - len - 2 + value.length();  // NAME 2 builder: the capacity the result needs
			if (size > str.capacity()) {
				str.reserve(size);
			}
			str.replace(start, len, value);
		}
	}

	Unescape_Symbols(str);
	return true;
}

void Escape_Symbols(std::string &str)
{
	for (std::string::iterator it = str.begin(); it != str.end(); ++it) {
		if (*it == '$') {
			it = str.insert(it, '\\');
			++it;
		}
	}
}
/*
**	Reconstruction notes
**
**	client.exe 0x4FCBD0-0x4FD7A0, then the string's and the table's instances to 0x4FE770: the
**	constructor 0x4FCBD0 (the table's 100 buckets inlined), the destructor 0x4FCE00 (an explicit
**	clear() before the table's own: two clear loops), Add_Symbol 0x4FD000, Get_Value 0x4FD190 (its
**	function-static empty string 0xBE5830, guard 0xBE5840), Clear 0x4FD330 (no caller),
**	Substitute_Symbols 0x4FD3B0 (the report on the client's line 112, D25) and Escape_Symbols
**	0x4FD7A0 (no caller). The only user is GuildMessageSectorPacket::Process_Packet 0x73E9E0
**	(cpacket.cpp): a local table, two Add_Symbol calls, then Substitute_Symbols on the message.
**
**	EA's 2002 build (client.exe SHA-256 ab7ffd8f...) has an earlier body of Substitute_Symbols at 0x4ED360, its
**	report on line 74: str.find('$') for both searches, no '\$', no branch for an empty value. It gives the
**	capacity check before reserve: with it that body compiles to 2002's code (addresses and the line number apart), without it string("") 0x47AA90 is
**	inlined where 2002 calls it. The 38 lines retail has more ahead of the report hold the three helpers, which are
**	not in the client by themselves: const string::at 0x4FD950 called in both searches (Is_Escaped inside
**	Find_Unescaped_Dollar) and string::erase(iterator) 0x4E2A00 called at 0x4FD69B (Unescape_Symbols). Without the
**	layers VC6 inlines at or erase; the forms tried are in docs/data/attempts.csv, 0x4FDE10.
*/
