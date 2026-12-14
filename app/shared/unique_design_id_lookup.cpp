// Earth & Beyond client (reconstruction): app\shared\unique_design_id_lookup.cpp. Notes at the end of the file.
#include <ctype.h>
#include <sstream>
#include <algorithm>
extern const int Unknown_AECC44[3] = { 0, -2, 0 };	// 0xAECC44-0xAECC4C, first in the object's .rdata (before <hash_map.h>'s prime list 0xAECC50)
#include <strstream>

#include "unique_design_id_lookup.h"
#include "g_assert.h"
#include "..\..\wwlib\inisup.h"
















UniqueDesignIDLookupClass::UniqueDesignIDLookupClass(const std::string &filename, const std::string &section_name) :
	Filename(filename),
	SectionName(section_name),
	Map(100)
{
	FAIL_IF(!INI.Load(filename.c_str())) return;
	INISection *section = INI.Find_Section(section_name.c_str());

	FAIL_IF(!section) return;
	for (INIEntry *entry = section->EntryList.First_Valid(); entry != NULL; entry = entry->Next_Valid()) {
		unsigned int id = Unknown_AECC44[0];	// NAME 2 builder
		std::stringstream stream(std::string(entry->Entry));
		stream >> id;
		if (id == Unknown_AECC44[0]) {
			if (entry->Value != NULL) {




				G_ASSERT(*entry->Value == '~');
			}
			continue;
		}
		std::string identifier(entry->Value);
		std::transform(identifier.begin(), identifier.end(), identifier.begin(), tolower);
		Map[std::string(identifier)] = id;
	}
}


UniqueDesignIDLookupClass::~UniqueDesignIDLookupClass()
{
	INI.Save(Filename.c_str());
}







int UniqueDesignIDLookupClass::Get_ID(const std::string &name)
{
	std::string identifier(name);
	std::transform(identifier.begin(), identifier.end(), identifier.begin(), tolower);
	std::hash_map<std::string, int>::iterator find_result = Map.find(identifier);
	FAIL_IF(find_result == Map.end()) return Unknown_AECC44[0];
	return find_result->second;
}


std::string UniqueDesignIDLookupClass::Get_Identifier(int id)
{
	for (std::hash_map<std::string, int>::iterator it = Map.begin(); it != Map.end(); ++it) {
		if (it->second == id) {
			return it->first;
		}
	}
	return std::string("");
}





// 0x500760. The client calls stringbuf::str 0x5016A0 itself (stream.rdbuf()->str(); no stringstream::str instance, stringbuf::str in the first COMDAT wave). DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
void UniqueDesignIDLookupClass::Add_Identifier(unsigned int id, const std::string &identifier)
{
	std::string key(identifier);
	std::transform(key.begin(), key.end(), key.begin(), tolower);
	std::stringstream stream;
	stream << id;
	std::hash_map<std::string, int>::iterator find_result = Map.find(key);	// NAME 2 builder: the key's entry
	if (find_result != Map.end()) {
		G_ASSERT(identifier == find_result->first);
		return;
	}
	INI.Put_String(SectionName.c_str(), stream.rdbuf()->str().c_str(), key.c_str());
	Map[identifier] = id;
}



/*
**	Reconstruction notes
**
**	client.exe 0x4FFC70-0x500760, then the iostream, string and table instances to about 0x509C40
**	(dbgmgr.cpp follows): the constructor 0x4FFC70 (the reports on the client's lines 32 / 35, the
**	assert on 46: each entry 'id=name' of the section read through a std::stringstream, names
**	lower-cased with std::transform), the destructor 0x5002C0 (the ini saved back), Get_ID 0x500470
**	(line 73), Get_Identifier 0x5005F0 and the virtual Add_Identifier 0x500760 (line 101).
**	Unknown_AECC44[0] (was INVALID_ID) is the client's 0xAECC44 (0, read from memory: not folded; 0x838970-0x838B80 read it
**	too). Nothing in the client constructs the class (no caller of the constructor). The VC6
**	iostream instances compile from the toolchain's own headers. The ids go through the streams
**	unsigned: operator<<(unsigned int) 0x500AB0 calls num_put's do_put(unsigned long) (slot 0x10),
**	operator>>(unsigned int &) 0x500DC0 num_get's do_get(unsigned int &) (slot 0x1C). stringstream::str()
**	and stringbuf::str() differ (library code); Add_Identifier calls the stringbuf's (rdbuf()->str()).
**	<strstream> is included though nothing uses it: its non-template strstream class (in-class constructors
**	calling iostream(streambuf *) and basic_ios()) puts basic_ios() 0x500DA0, basic_iostream(streambuf *) 0x501020,
**	~basic_istream 0x501130 and ~basic_iostream 0x501150 in the first template round, ahead of ~basic_stringstream
**	0x5011A0, and basic_streambuf::_Init at 0x5029E0, as the client has them; without it they come a round late.
*/
