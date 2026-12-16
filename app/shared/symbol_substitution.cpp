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
	std::hash_map<std::string, std::string>::const_iterator it = Symbols.find(name);  // NAME 1 neutral [it, last]: map iterators
	std::hash_map<std::string, std::string>::const_iterator last = Symbols.end();
	const std::string *result;  // NAME 2 builder [result]: the value or the empty string returned
	if (it == last) {
		static std::string empty("");
		result = &empty;
	} else {
		result = &it->second;
	}
	return *result;
}

void SymbolTableClass::Clear_Table()
{
	Symbols.clear();
}































static size_t Find_Unescaped_Dollar(const std::string &str, size_t pos)	// NAME 3 agree qwen+sonnet; was Find_Mark: describes what it does (not in the client: inlined into both searches)
{
	char escape = '\\';  // NAME 2 builder [escape, marker]: the two characters tested by both searches
	char marker = '$';
	size_t index = str.find(marker, pos);  // NAME 1 neutral [index]: a string position
	for (;;) {
		bool escaped;  // NAME 2 builder [escaped]: the marker follows a backslash
		if (index == std::string::npos) {
			break;
		} else {
			if (index == 0) {
				escaped = false;
			} else {
				const char prefix = str.at(index - 1);  // NAME 2 builder [prefix]: the character before the marker
				if (prefix == escape) {
					size_t next = index + 1;  // NAME 2 builder [next]: the next search starts past the escaped marker
					index = str.find(marker, next);
					escaped = true;
				} else {
					escaped = false;
				}
			}
		}
		if (escaped == false) {
			break;
		}
	}
	return index;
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
			str.reserve(str.length() - len - 2 + value.length());
			str.replace(start, len, value);
		}
	}

	for (std::string::iterator it = str.begin(); it != str.end(); ++it) {
		if (*it == '\\' && it + 1 != str.end() && it[1] == '$') {
			it = str.erase(it);
		}
	}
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
**	Find_Unescaped_Dollar is not in the client: it is how the two searches compile (const string::at 0x4FD950
**	out of line, the same temporaries for the '$' in both). Substitute_Symbols calls string::erase(iterator)
**	0x4E2A00 at 0x4FD69B and _Tidy for the original string at 0x4FD6B3.
*/
