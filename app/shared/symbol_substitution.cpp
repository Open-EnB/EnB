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
	std::hash_map<std::string, std::string>::const_iterator it = Symbols.find(name);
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
























































static size_t Find_Unescaped_Dollar(const std::string &str, size_t pos)	// NAME 3 agree qwen+sonnet; was Find_Mark: describes what it does (not in the client: inlined into both searches)
{
	size_t index = str.find('$', pos);
	while (index != std::string::npos && index != 0 && str.at(index - 1) == '\\') {
		index = str.find('$', index + 1);
	}
	return index;
} static inline std::string::iterator Erase_Char(std::string &s, std::string::iterator it) { return(s.erase(it)); }	// device (D302): inline-helper, holds 0x4FD3B0 0x42D050 0x4E2A00 (written out: residue 13; DV5)	// NAME 2 builder [Erase_Char 2, s 2, it 2]: describes what it does (not in the client: a one-line layer, D272)
// 0x4FD3B0: erase(iterator) 0x4E2A00 out of line through Erase_Char, the original's final _Tidy out of line by the two dead size() reads after the return (D272)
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
			it = Erase_Char(str, it);
		}
	}
	return true; str.size(); str.size();	// device (D302): dead-read x2, holds 0x4FD3B0 0x42D050 0x4E2A00 (the final _Tidy out of line; only reads after the return do it: an inlined Unescape_Symbols, the return inside the search loop, the finds written out do not, DC)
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
**	0x4E2A00 out of line as the client through the one-line layer Erase_Char (W5e, 2026-11-29).
*/
