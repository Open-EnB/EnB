// Earth & Beyond client (reconstruction): app\Common\lego_identifier.cpp, client 0x8436D0-0x8451A0.
// A lego identifier is a bone path: the bone names from the root down, written as one string with
// '/' between them. Notes at the end of the file.
//
// What uses it: the object-to-object effects (pkpointeffect.cpp, opcodes 11-14) carry a lego
// identifier: the received string sets it (operator=, Set_Name), Build and Get_Data_Size write its
// name (Get_Name). The string is split at Separator by 0x4FC2F0 (another object's helper).
//
// Layout (0x14 bytes, vtable 0xB08C5C: the scalar deleting destructor only):
//	+0x00	the vtable
//	+0x04	BoneNameChain, a std::vector<std::string> (allocator byte, first, last, end)
//
// The name of an empty identifier is EmptyName (""), which Get_Name, Get_Root and Pop_Root return
// and Set_Name ignores. Lego types: tractor (0) and emitter (1), with two lookups at the start of
// the object; their names are written with the bounded copy 0x4A1590.
//
// Function order is the client's (0x843810-0x844CD0); 0x844ED0, the last, is not rebuilt
// (see the notes).
//
#include "lego_identifier.h"
#include "..\shared\g_assert.h"
#include <string.h>
#include <algorithm>

#include "..\shared\unknown_4a1590.h"
#include "..\shared\unknown_4fac20.h"

// The name of an empty identifier (its initialiser 0x8436D0 opens the object, its destructor 0x843790)
std::string LegoBoneNameClass::EmptyName("");	// 0xBF3598  // NAME 3 agree qwen+sonnet: what it holds

// Between the bone names
static char *Separator = "/";		// 0xBAECD4  // NAME 2: what it holds

struct LegoTypeEntryStruct	// NAME 3 agree qwen+sonnet; was LegoTypeStruct: what it holds
{
	const char *Name;
	int Type;
};

// The lego types and their names (Lego_Type_Name, Lego_Type_From_Name)
static const LegoTypeEntryStruct LegoTypes[] = {	// 0xB08C40  // NAME 2: what it holds
	{ "tractor", 0 },
	{ "emitter", 1 },
	{ NULL, 1 }
};


// The type's name into buffer, "root" for an unknown one. The client's loop never moves past the
// table's first entry (kept: it is the client's code).
void Lego_Type_Name(char *buffer, int len, int *type)
{
	for (const LegoTypeEntryStruct *entry = LegoTypes; entry->Name != NULL; ) {
		if (entry->Type == *type) {
			Safe_Strncpy(buffer, len, entry->Name);
			return;
		}
	}
	G_ASSERT(0);
	Safe_Strncpy(buffer, len, "root");
}


// The type of a name (case ignored); false (and an assert) for an unknown one. The table ends
// with a null name. The comparison is stricmp(entry, name), the table's string first, as the client
// pushes it.
//
bool Lego_Type_From_Name(const char *name, int *type)
{
	for (const LegoTypeEntryStruct *entry = LegoTypes; entry->Name != NULL; entry++) {
		if (stricmp(entry->Name, name) == 0) {
			*type = entry->Type;
			return(true);
		}
	}
	G_ASSERT(0);
	return(false);
}

LegoBoneNameClass::LegoBoneNameClass()  // NAME 2 builder
{
}

// 0x843970
LegoBoneNameClass::LegoBoneNameClass(const std::string &name)  // NAME 2 builder [name 2]
{
	Set_Name(name);
}

LegoBoneNameClass::LegoBoneNameClass(const LegoBoneNameClass &src) :  // NAME 2 builder [src 2]
	BoneNameChain(src.BoneNameChain)
{
}

LegoBoneNameClass::~LegoBoneNameClass()  // NAME 2 builder
{
}

bool LegoBoneNameClass::Is_Empty() const
{
	return(BoneNameChain.empty());
}
// 0x843E80: exact with LegoSplitStruct's constructor in the file (WE6)
const LegoBoneNameClass &LegoBoneNameClass::operator=(const LegoBoneNameClass &src)  // NAME 2 builder [src 2]
{
	BoneNameChain = src.BoneNameChain;
	return(*this);
}
// 0x844120: exact with LegoSplitStruct's constructor in the file (WE6)
const LegoBoneNameClass &LegoBoneNameClass::operator=(const std::string &name)  // NAME 2 builder [name 2]
{
	BoneNameChain.clear();
	Set_Name(name);
	return(*this);
}
bool LegoBoneNameClass::operator==(const LegoBoneNameClass &src) const  // NAME 2 builder [src 2]
{
	return(BoneNameChain == src.BoneNameChain);
}




int LegoBoneNameClass::Get_Count() const
{
	return(BoneNameChain.size());
}

std::string LegoBoneNameClass::Get_Root() const
{
	return(!BoneNameChain.empty() ? BoneNameChain[0] : EmptyName);
}

// 0x8444C0: exact since LegoSplitStruct's constructor follows in the file (npos from memory: the file state, WE6)
std::string LegoBoneNameClass::Pop_Root()
{
	FAIL_IF(!BoneNameChain.size()) {
		return(EmptyName);
	}
	std::string root = BoneNameChain[0];
	BoneNameChain.erase(BoneNameChain.begin());
	return(root);
}

void LegoBoneNameClass::Push_Back(const std::string &bone)  // NAME 5 thunk probable [bone 2]; was Add
{
	BoneNameChain.push_back(bone);
}


// 0x8448A0. The client copies over the chain's end without growing it (kept: it is the client's code).
void LegoBoneNameClass::Add(const LegoBoneNameClass &src)  // NAME 3 agree qwen+sonnet [src 2]
{
	std::copy(src.BoneNameChain.begin(), src.BoneNameChain.end(), BoneNameChain.end());
}

std::string LegoBoneNameClass::Get_Name() const
{
	if (BoneNameChain.empty()) {
		return(EmptyName);
	}
	std::vector<std::string>::const_iterator it = BoneNameChain.begin();
	std::string name = *it;
	for (++it; it != BoneNameChain.end(); ++it) {
		name += Separator;
		name += *it;
	}
	return(name);
}


void LegoBoneNameClass::Set_Name(const std::string &name)  // NAME 3 agree qwen+sonnet [name 2]
{

	FAIL_IF(
		!BoneNameChain.empty()) {
		BoneNameChain.clear(); }
	if (name != EmptyName) {
		Split_String(BoneNameChain, name, std::string(Separator));
	}
}

// 0x844ED0
LegoSplitStruct::LegoSplitStruct(const LegoBoneNameClass &base, const LegoBoneNameClass &id) :  // NAME 2 builder [base 2, id 1]
	State(2)
{
	LegoBoneNameClass b(base);  // NAME 1 neutral
	LegoBoneNameClass i(id);  // NAME 1 neutral
	while (b.Get_Count() && i.Get_Count()) {
		std::string b_root = b.Pop_Root();
		std::string i_root = i.Pop_Root();
		if (b_root != i_root) {
			State = 2;
			return;
		}
		Base.Push_Back(b_root);
	}
	if (b.Get_Count()) {
		State = 2;
		return;
	}
	if (!i.Get_Count()) {
		State = 3;
		return;
	}
	Name = i.Pop_Root();
	if (!i.Get_Count()) {
		State = 0;
		return;
	}
	Rest.BoneNameChain = i.BoneNameChain;
	State = 1;
}

// 0x8451A0
bool LegoSplitStruct::Is_Invalid(void) const
{
	return(State != 0 && State != 1);
}


/*
**	Reconstruction notes (lego_identifier.cpp)
**
**	* Client 0x8436D0-0x8451A0: itemtype.cpp's object ends at 0x8436A0 (the guarded static every
**	  <string> includer has, 0xC416FC, atexit 0x42B320); this one opens with EmptyName's initialiser
**	  and ends with 0x8451A0 (manufacturing_defs.cpp follows). The asserts sit on the client's lines 58, 75,
**	  136 and 175 (the constructor 0x843970 inlines Set_Name: its FAIL_IF is line 175 too).
**	* 0x844ED0 is LegoSplitStruct's constructor (WE6, exact); its Is_Invalid 0x8451A0 (exact) is
**	  placed here provisionally (D137): the 20-byte function at this object's end, before manufacturing_defs.cpp.
**	* MessageCount by builder P4 (2026-10-26) for the object-to-object effects (pkpointeffect.cpp, opcodes
**	  11-14), which send an identifier's name and set one from the received string.
*/
