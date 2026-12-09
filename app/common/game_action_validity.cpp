// Earth & Beyond client (reconstruction): the object at client 0x83C870 (INTERIM file name, see the notes at the end).
#include "game_action_validity.h"
#include <string.h>
#include <vector>
#include "..\shared\auth_product.h"
// The flags type and its converters: one declaration, in this file's header (aux_roots_types.h held a copy)


#include "..\shared\unknown_4fac20.h"
#include "..\shared\unknown_4a1590.h"

// @0x83C870
GameActionValidity::GameActionValidity() : Flags(0)
{
}

// @0x83C8A0
GameActionValidity::GameActionValidity(unsigned int flags, const std::string &reason) : Flags(flags), Reason(reason)
{
}

// @0x83CA30
// (the dead other.Is_Valid() after the second assign spends the inline budget: its _Tidy and erase(0, 0) out of line, as the client's; D272)
const GameActionValidity &GameActionValidity::operator|=(const GameActionValidity &other)  // NAME 2 builder [other 2]
{
	bool valid = Is_Valid();
	if (valid && !other.Is_Valid()) {
		Reason = other.Reason;
	} else if (!valid && !other.Is_Valid() && Reason.empty()) {
		Reason = other.Reason; other.Is_Valid();	// device (D302): dead-read, holds 0x83CA30 0x4B5740 (DV3 2026-12-09: without it residue 63, assign's erase / _Tidy inlined; assign(x) / assign(x, 0, npos) 63-65, Is_Valid() for the local 84)
	}
	Flags |= other.Flags;
	return(*this);
}

// @0x83CC00
GameActionValidity operator|(const GameActionValidity &a, const GameActionValidity &b)  // NAME 2 builder
{
	if (b.Flags == 0) {
		return(a);
	}
	if (a.Flags == 0) {
		return(b);
	}
	GameActionValidity result(a);	// NAME 1: neutral
	result |= b;
	return(result);
}

// @0x83CE30
GameActionValidity::~GameActionValidity()  // NAME 5 thunk probable
{
}

static std::string GameActionValiditySeparator("|");	// 0xBF3480 (between the names of Value_To_String 0x83D490)  // NAME 1: what it is

// One bit's name (0x14 bytes)
struct GameActionValidityNameStruct	// NAME 1: what it is
{
	// 0x83D0E0 (the implicit destructor is 0x83D220, the array's atexit 0x83D1F0)
	GameActionValidityNameStruct(unsigned int flag, const char *name) : Flag(flag), Name(name) {}	// NAME 2 [flag, name]: what they hold

	unsigned int Flag;		// +0x00  // NAME 2: what it holds
	std::string Name;		// +0x04  // NAME 2: what it holds
};

// 0xBF3390 (initialised by 0x83CFB0)
static GameActionValidityNameStruct GameActionValidityNames[12] = {	// NAME 1: what it is
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_OK, "ok"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_RANGE, "range"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_ENERGY, "energy"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_RECYCLE, "recycle"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_TARGET, "target"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_ENEMY, "enemy"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_FRIEND, "friend"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_GROUP, "group"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_ACTIVE, "active"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_OTHER, "other"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_ERROR, "error"),
	GameActionValidityNameStruct(GAME_ACTION_VALIDITY_RESIST, "resist"),
};

// The bits' or (an inline layer the client spends budget on, as item_effect.cpp's)
inline GameActionValidityBitFlag &operator|=(GameActionValidityBitFlag &value, unsigned int bits)
{
	value = (GameActionValidityBitFlag)(value | bits);
	return(value);
}

// @0x83D270
const char *Type_Name(GameActionValidityBitFlag)
{
	return("GameActionValidityBitFlag");
}

// @0x83D290
bool String_To_Value(const char *text, GameActionValidityBitFlag *value)
{
	*value = GAME_ACTION_VALIDITY_OK;
	std::vector<std::string> list;	// NAME 1 [list, found, it, i, entry]: neutral
	Split_String(list, std::string(text), GameActionValiditySeparator);
	bool found = false;
	for (std::vector<std::string>::iterator it = list.begin(); it != list.end(); ++it) {
		for (int i = 0; i < sizeof(GameActionValidityNames) / sizeof(GameActionValidityNames[0]); i++) {
			const GameActionValidityNameStruct &entry = GameActionValidityNames[i];
			if (_stricmp(entry.Name.c_str(), it->c_str()) == 0) {
				*value |= entry.Flag;
				found = true;
				break;
			}
		}
	}
	return(found);
}

// @0x83D490
char *Value_To_String(char *buf, int size, GameActionValidityBitFlag value)
{
	std::string text;	// NAME 1 [text, entry]: neutral
	for (const GameActionValidityNameStruct *entry = GameActionValidityNames; entry < GameActionValidityNames + 12; entry++) {
		if (entry->Flag != 0 && (value & entry->Flag) == entry->Flag) {
			text += entry->Name + GameActionValiditySeparator;
		}
	}
	if (text.size() == 0) {
		return(NULL);
	}
	return(Safe_Strncpy(buf, size, text.c_str()));
}

/*
**	Reconstruction notes. The client holds no __FILE__ or assert for this object: it starts after the run of
**	GalaxyInfoClass's wire functions (0x83C730-0x83C86F, unknown_galaxy.h) and ends before 0x83D6A0. Its last three
**	functions are the converters of GameActionValidityBitFlag (aux_roots.h; called by its KVPair's Get_Type_Name
**	0x707E80, Set_Value_String 0x709720 and Get_Value_String 0x707EA0), in item_effect.cpp's and
**	target_generator_summary.cpp's pattern: the separator '|' (initialiser 0x83CE80, its atexit 0x83CF40) and the
**	twelve bits' names. Before them sit five out-of-line members no code calls: a 0x14-byte class of the same
**	unsigned + std::string shape whose operator| ors the bits and keeps the first reason, read here as the validity
**	result those bits describe. Hence the interim file name (D137, NAME 3), which keeps the object order between
**	galaxy_map and group_common.
*/
