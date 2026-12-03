// Earth & Beyond client (reconstruction): app\Client\cfaction_database.cpp. Notes at the end of the file.
#include <stdlib.h>
#include "cfaction_database.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\inisup.h"
namespace std { template<> inline hashtable<pair<std::string const, FactionDatabaseClass::FactionStruct >, std::string, hash<std::string >, select1st<pair<std::string const, FactionDatabaseClass::FactionStruct > >, equal_to<std::string >, allocator<FactionDatabaseClass::FactionStruct > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, FactionDatabaseClass::FactionStruct > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } }  // device (D302): inline-helper, holds 0x7E5170; Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): the hashtable constructor flat gives the client's out-of-line hash_map() 0x7E5170 (reserve's size() inlined: the B form)  // NAME 2 builder [hashtable, __n_buckets]: the SGI STL hashtable constructor's own names (libs/sgistl)
std::hash_map<std::string, FactionDatabaseClass::FactionStruct> FactionDatabaseClass::_Factions;
int FactionDatabaseClass::UseCount;
// 0x7E4BE0
void FactionDatabaseClass::Init()
{
	if (UseCount == 0) {
		INIClass ini("cfaction_t.ini");
		INISection *next = ini.Get_Section_List().First_Valid();
		if (next != 0) {
			do {
				INISection *section = next;
				char *section_name = section->Section;
				next = section->Next_Valid();
				FactionStruct &faction = _Factions[std::string(section_name)];
				char *name = ini.Get_Alloc_String(section_name, "Name", section_name);
				faction.Name = name;
				free(name);
				char *description = ini.Get_Alloc_String(section_name, "Description", section_name);
				faction.Description = description;
				free(description);
			} while (next != 0);
		}
	}
	UseCount++;
}

void FactionDatabaseClass::Shutdown()
{
	UseCount--;
	if (UseCount == 0) {
		_Factions.clear();
	}
}

static std::string Empty;  // NAME 2: what Get_Name and Get_Description return for an unknown faction

const std::string &FactionDatabaseClass::Get_Name(const std::string &faction)
{
	std::hash_map<std::string, FactionStruct>::iterator it = _Factions.find(faction);
	if (it == _Factions.end()) return Empty;
	return (*it).second.Name;
}













































const std::string &FactionDatabaseClass::Get_Description(const std::string &faction)
{
	std::hash_map<std::string, FactionStruct>::iterator it = _Factions.find(faction);
	FAIL_IF(it == _Factions.end()) return Empty;
	return (*it).second.Description;
}

/*
**	Reconstruction notes
**
**	client.exe 0x7E4A30-0x7E50D0 (then the table's instances to 0x7E5E50): the object opens with
**	<string>'s guarded statics (0x7E4A30); _Factions's initializer 0x7E4AB0 calls the table's
**	constructor 0x7E5170 out of line and registers 0x7E4AE0, which calls the destructor 0x7E4B10.
**	Init 0x7E4BE0 loads cfaction_t.ini once (the use count 0xBE8B24): per section,
**	`_Factions[std::string(section)]` (operator[]'s value_type temporary: the struct's two strings from
**	the out-of-line 0x603BB0), then the Name and Description strings (Get_Alloc_String with the section
**	name as default, freed after the copy). Shutdown 0x7E4F00 empties the table on the last call.
**	The static empty string (0xBE8AF8; its initializer 0x7E4F90 and destructor 0x7E4FD0 sit between
**	Shutdown and Get_Name, so it is defined there) is what Get_Name 0x7E5040 and Get_Description
**	0x7E50D0 return for an unknown faction; only Get_Description FAIL_IFs (line 98).
**	Not reproduced: the table constructor's copy 0x7E5170 (370 bytes, __stl_prime_list's lower_bound
**	inlined; ours, 358 bytes, matches the identical copies at 0x429630 / 0x4D42C0 / 0x79DE00).
**	Callers: 0x58D080 (Init), 0x58D1E0 (Shutdown), 0x58E740 / 0x58EFC0 / 0x60F1A0 (Get_Name),
**	0x58EFC0 (Get_Description).
*/
