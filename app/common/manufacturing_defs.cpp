// Earth & Beyond client (reconstruction): app\common\manufacturing_defs.cpp
// Client 0x845200-0x846253 and the guarded <string> static 0x846270: the whole object (the
// manufacturing lab's value converters). Notes at the end of the file.

#include "manufacturing_defs.h"
#include <string.h>
#include "..\shared\g_assert.h"
#include "..\shared\unknown_4a1590.h"
#include "..\shared\unknown_4fac20.h"

// 0x845200, 0x845240: a byte buffer's two constructors, uncalled (the first functions of the object).
class UnknownBufferClass	// NAME 1: what it holds (no client string names it)
{
public:
	UnknownBufferClass(int size);
	UnknownBufferClass(void *buffer, int size, bool copy);

	char *Buffer;	// +0x00  // NAME 3 agree qwen+sonnet: what it holds
	bool Owned;		// +0x04  // NAME 3 agree qwen+sonnet: what it says
	int Size;		// +0x08  // NAME 3 agree qwen+sonnet: what it holds
	char *Cursor;	// +0x0C  // NAME 3 agree qwen+sonnet: what it holds
};

// 0x845200
UnknownBufferClass::UnknownBufferClass(int size)
{
	Owned = true;
	Size = size;
	Buffer = new char[size];
	Cursor = Buffer;
}

// 0x845240
UnknownBufferClass::UnknownBufferClass(void *buffer, int size, bool copy)
{
	Owned = copy;
	Size = size;
	if (copy) {
		Buffer = new char[size];
		Cursor = Buffer;
		memcpy(Buffer, buffer, Size);
	} else {
		Buffer = (char *)buffer;
		Cursor = Buffer;
	}
}

struct MfgTypeStruct
{
	char *Name;
	MfgTypeEnum Value;
};

struct MfgCategoryStruct
{
	char *Name;
	MfgCategoryEnum Value;
};

struct MfgSubCategoryStruct
{
	char *Name;
	MfgSubCategoryEnum Value;	// NAME 2 builder
};

static MfgTypeStruct _TypeDef[] = {
	{ "None", MFG_TYPE_NONE },
	{ "Items", MFG_TYPE_ITEMS },
	{ "Components", MFG_TYPE_COMPONENTS },
	{ NULL, MFG_TYPE_NONE }
};

static MfgCategoryStruct _CategoryDef[] = {
	{ "None", MFG_CATEGORY_NONE },
	{ "Weapons", MFG_CATEGORY_WEAPONS },
	{ "Systems", MFG_CATEGORY_SYSTEMS },
	{ "Core", MFG_CATEGORY_CORE },
	{ "Consumables", MFG_CATEGORY_CONSUMABLES },
	{ "Computer / Electronics", MFG_CATEGORY_COMPUTER_ELECTRONICS },
	{ "Power", MFG_CATEGORY_POWER },
	{ "Fabricated", MFG_CATEGORY_FABRICATED },
	{ "Weapon Components", MFG_CATEGORY_WEAPON_COMPONENTS },
	{ "Ammo", MFG_CATEGORY_AMMO },
	{ "Refined Resources", MFG_CATEGORY_REFINED_RESOURCES },
	{ "Trade Goods", MFG_CATEGORY_TRADE_GOODS },
	{ NULL, MFG_CATEGORY_NONE }
};

static MfgSubCategoryStruct _SubCategoryDef[] = {
	{ "None", MFG_SUBCATEGORY_NONE },
	{ "Beam", MFG_SUBCATEGORY_BEAM },
	{ "Projectile", MFG_SUBCATEGORY_PROJECTILE },
	{ "Missile", MFG_SUBCATEGORY_MISSILE },
	{ "Ammo", MFG_SUBCATEGORY_AMMO },
	{ "Basic", MFG_SUBCATEGORY_BASIC },
	{ "Drone", MFG_SUBCATEGORY_DRONE },
	{ "Reactor", MFG_SUBCATEGORY_REACTOR },
	{ "Engine", MFG_SUBCATEGORY_ENGINE },
	{ "Shield", MFG_SUBCATEGORY_SHIELD },
	{ "Consumable X", MFG_SUBCATEGORY_CONSUMABLE_X },
	{ "Software", MFG_SUBCATEGORY_SOFTWARE },
	{ "Electronics", MFG_SUBCATEGORY_ELECTRONICS },
	{ "Computer", MFG_SUBCATEGORY_COMPUTER },
	{ "Power Converter", MFG_SUBCATEGORY_POWER_CONVERTER },
	{ "Power Coupling", MFG_SUBCATEGORY_POWER_COUPLING },
	{ "Power Core", MFG_SUBCATEGORY_POWER_CORE },
	{ "Generator", MFG_SUBCATEGORY_GENERATOR },
	{ "Shielded Casing", MFG_SUBCATEGORY_SHIELDED_CASING },
	{ "Engine Frame", MFG_SUBCATEGORY_ENGINE_FRAME },
	{ "Drone Frame", MFG_SUBCATEGORY_DRONE_FRAME },
	{ "Mounts", MFG_SUBCATEGORY_MOUNTS },
	{ "Firing Mechanism", MFG_SUBCATEGORY_FIRING_MECHANISM },
	{ "Ammo Feeder / Loader", MFG_SUBCATEGORY_AMMO_FEEDER_LOADER },
	{ "Optics", MFG_SUBCATEGORY_OPTICS },
	{ "Barrel / Launch Tube", MFG_SUBCATEGORY_BARREL_LAUNCH_TUBE },
	{ "Slug / Rail", MFG_SUBCATEGORY_SLUG_RAIL },
	{ "Warhead", MFG_SUBCATEGORY_WARHEAD },
	{ "Propellant", MFG_SUBCATEGORY_PROPELLANT },
	{ "Shell Casing", MFG_SUBCATEGORY_SHELL_CASING },
	{ "Refined Optic Gems", MFG_SUBCATEGORY_REFINED_OPTIC_GEMS },
	{ "Refined Metals", MFG_SUBCATEGORY_REFINED_METALS },
	{ "Refined Conductors", MFG_SUBCATEGORY_REFINED_CONDUCTORS },
	{ "Refined Alloys", MFG_SUBCATEGORY_REFINED_ALLOYS },
	{ "Refined Radioactives", MFG_SUBCATEGORY_REFINED_RADIOACTIVES },
	{ "Refined Catalysts", MFG_SUBCATEGORY_REFINED_CATALYSTS },
	{ "Refined Hydrocarbons", MFG_SUBCATEGORY_REFINED_HYDROCARBONS },
	{ "Refined Silicates", MFG_SUBCATEGORY_REFINED_SILICATES },
	{ "Refined Magnetics", MFG_SUBCATEGORY_REFINED_MAGNETICS },
	{ "Refined Trade Gemstones", MFG_SUBCATEGORY_REFINED_TRADE_GEMSTONES },
	{ "Refined Gases", MFG_SUBCATEGORY_REFINED_GASES },
	{ "Refined Engine COre Mtls", MFG_SUBCATEGORY_REFINED_ENGINE_CORE_METALS },
	{ "Refined Engine Core Metals", MFG_SUBCATEGORY_REFINED_ENGINE_CORE_METALS },
	{ NULL, MFG_SUBCATEGORY_NONE }
};

static char *_ModeNames[] = { "None", "Manufacture", "Analyze", "Dismantle", "Refining" };	// 0xBAEF30  // NAME 1: what it holds
static char *_ValidityNames[] = {	// 0xBAEF44  // NAME 1: what it holds
	"NoTarget", "NotManufacturable", "NotDismantleable", "RecipeNotKnown", "InsufficientCredits",
	"MissingComponents", "InsufficientCargo", "NotQualified", "TooDifficult", "LowQualitiy", "BadStackSize",
	"PlayerMade", "DuplicateUniqueItem", "Valid", "AttemptTotalFailure", "AttemptNearSuccess",
	"AttemptNormalSuccess", "AttemptCriticalSuccess"
};
static char *_DifficultyNames[] = { "Invalid", "Automatic", "Easy", "Moderate", "Hard", "VeryHard", "Impossible" };	// 0xBAEF8C  // NAME 1: what it holds

// 0x8452C0
bool String_To_Value(const char *buf, MfgTypeEnum *value)
{

























	FAIL_IF(!buf) return(false);
	int i = 0;
	while (_TypeDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_TypeDef) / sizeof(MfgTypeStruct)) return(false);
		if (stricmp(_TypeDef[i].Name, buf) == 0) {
			*value = _TypeDef[i].Value;
			return(true);
		}
		i++;
	}
	return(false);
}

// 0x845380
char *Value_To_String(char *buf, int size, MfgTypeEnum value)
{






	FAIL_IF(!buf) return(NULL);
	FAIL_IF(size < 0) return(NULL);
	int i = 0;
	while (_TypeDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_TypeDef) / sizeof(MfgTypeStruct)) return(NULL);
		if (_TypeDef[i].Value == value) {
			if (strlen(_TypeDef[i].Name) < (unsigned)size) {
				strcpy(buf, _TypeDef[i].Name);
				return(buf);
			}




			G_ASSERT(false);
			return(NULL);
		}
		i++;
	}
	return(NULL);
}

// 0x8454C0
bool String_To_Value(const char *buf, MfgCategoryEnum *value)
{




	FAIL_IF(!buf) return(false);
	int i = 0;
	while (_CategoryDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_CategoryDef) / sizeof(MfgCategoryStruct)) return(false);
		if (stricmp(_CategoryDef[i].Name, buf) == 0) {
			*value = _CategoryDef[i].Value;
			return(true);
		}
		i++;
	}
	return(false);
}

// 0x845580
char *Value_To_String(char *buf, int size, MfgCategoryEnum value)
{






	FAIL_IF(!buf) return(NULL);
	FAIL_IF(size < 0) return(NULL);
	int i = 0;
	while (_CategoryDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_CategoryDef) / sizeof(MfgCategoryStruct)) return(NULL);
		if (_CategoryDef[i].Value == value) {
			if (strlen(_CategoryDef[i].Name) < (unsigned)size) {
				strcpy(buf, _CategoryDef[i].Name);
				return(buf);
			}




			G_ASSERT(false);
			return(NULL);
		}
		i++;
	}
	return(NULL);
}

// 0x8456C0
bool String_To_Value(const char *buf, MfgSubCategoryEnum *value)	// NAME 2 builder [buf 2]
{




	FAIL_IF(!buf) return(false);
	int i = 0;
	while (_SubCategoryDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_SubCategoryDef) / sizeof(MfgSubCategoryStruct)) return(false);
		if (stricmp(_SubCategoryDef[i].Name, buf) == 0) {
			*value = _SubCategoryDef[i].Value;
			return(true);
		}
		i++;
	}
	return(false);
}

// 0x845780
char *Value_To_String(char *buf, int size, MfgSubCategoryEnum value)	// NAME 2 builder
{






	FAIL_IF(!buf) return(NULL);
	FAIL_IF(size < 0) return(NULL);
	int i = 0;
	while (_SubCategoryDef[i].Name != NULL) {




		FAIL_IF(i >= sizeof(_SubCategoryDef) / sizeof(MfgSubCategoryStruct)) return(NULL);
		if (_SubCategoryDef[i].Value == value) {
			if (strlen(_SubCategoryDef[i].Name) < (unsigned)size) {
				strcpy(buf, _SubCategoryDef[i].Name);
				return(buf);
			}




			G_ASSERT(false);
			return(NULL);
		}
		i++;
	}
	return(NULL);
}

// 0x8458C0
bool String_To_Value(const char *text, ManufacturingModeEnum *value)	// NAME 2 builder
{
	for (int i = MODE_NONE; i <= MODE_COUNT; i++) {
		if (stricmp(_ModeNames[i], text) == 0) {
			*value = (ManufacturingModeEnum)i;
			return(true);
		}
	}
	return(false);
}

// 0x845910
char *Value_To_String(char *buf, int size, ManufacturingModeEnum mode)	// NAME 2 builder [mode 2]
{














	FAIL_IF(mode < MODE_NONE || mode > MODE_DISMANTLE) return(strncpy(buf, "error", size));
	return(strncpy(buf, _ModeNames[mode], size));
}

// 0x845990
ManufacturingModeBitFlag Mode_To_Bit_Flag(ManufacturingModeEnum mode)	// NAME 2 builder [mode 2]
{
	switch (mode) {
		case MODE_NONE:			return(MODE_NONE_BF);
		case MODE_MANUFACTURE:	return(MODE_MANUFACTURE_BF);
		case MODE_ANALYZE:		return(MODE_ANALYZE_BF);
		case MODE_DISMANTLE:	return(MODE_DISMANTLE_BF);
		case MODE_REFINING:		return(MODE_REFINING_BF);
		default:


			G_ASSERT(0);
	}
	return(MODE_NONE_BF);
}

// 0x845A10
ManufacturingModeEnum Bit_Flag_To_Mode(ManufacturingModeBitFlag flag)	// NAME 2 builder [flag 2]
{
	switch (flag) {
		case MODE_NONE_BF:	return(MODE_NONE);
		case MODE_MANUFACTURE_BF:	return(MODE_MANUFACTURE);
		case MODE_ANALYZE_BF:	return(MODE_ANALYZE);
		case MODE_DISMANTLE_BF:	return(MODE_DISMANTLE);
		case MODE_REFINING_BF:	return(MODE_REFINING);
		default:
			G_ASSERT(0);
	}
	return(MODE_NONE);
}

inline ManufacturingModeBitFlag &operator|=(ManufacturingModeBitFlag &value, unsigned int bits) // device (D302): inline-helper, holds 0x845AA0 (written out as a cast: residue 1; the same operator as unknown_4f5570.cpp's; DV5)	// NAME 2 builder [value 2, bits 2]: accumulated flag bits
{
	value = (ManufacturingModeBitFlag)(value | bits);
	return(value);
}

// 0x845AA0
bool String_To_Value(const char *text, ManufacturingModeBitFlag *value)
{
	ManufacturingModeBitFlag flags = MODE_NONE_BF;  // NAME 2 builder
	std::vector<std::string> list;
	String_Tokenize(text, "|", list);
	if (list.size() == 0) return(false);
	for (std::vector<std::string>::iterator it = list.begin(); it != list.end(); it++) {
		ManufacturingModeEnum mode;	// NAME 2 builder
		bool ok = String_To_Value(it->c_str(), &mode);

		FAIL_IF(!ok) return(false);
		flags |= Mode_To_Bit_Flag(mode);
	}
	*value = flags;
	return(true);
}


// 0x845D40
char *Value_To_String(char *buf, int size, ManufacturingModeBitFlag value) {
	std::string text;
	for (unsigned int flag = MODE_REFINING_BF; flag != 0; flag <<= 1) {  // NAME 2 builder
		if (value & flag) {
			char name[64];
			Value_To_String(name, sizeof(name) - 1, Bit_Flag_To_Mode((ManufacturingModeBitFlag)flag));
			if (text.length() != 0) {
				text += std::string("|");
			}
			text += name;
			text.size();	// device (D302): dead-read, holds 0x845D40 0x4407B0 (DV2 2026-12-09: without it res 38; empty() / size() in the two length tests do not stand for it; text += name as a std::string or the separator as a literal are worse)
		}
	}
	char *result;
	if (text.length() == 0) {
		result = Value_To_String(buf, size, MODE_NONE);
	} else {
		Safe_Strncpy(buf, size, text.c_str());
		result = buf;
	}
	return(result);
}

// 0x846040
bool String_To_Value(const char *text, ManufacturingValidityEnum *value)	// NAME 2 builder
{
	for (int i = MANUFACTURING_VALIDITY_START; i <= MANUFACTURING_VALIDITY_COUNT; i++) {
		if (stricmp(_ModeNames[i], text) == 0) {
			*value = (ManufacturingValidityEnum)i;
			return(true);
		}
	}
	return(false);
}

// 0x846090
char *Value_To_String(char *buf, int size, ManufacturingValidityEnum validity)	// NAME 2 builder [validity 2]
{






























	FAIL_IF(validity < MANUFACTURING_VALIDITY_START || validity > MANUFACTURING_VALIDITY_COUNT) return(strncpy(buf, "error", size));
	return(strncpy(buf, _ValidityNames[validity], size));
}

// 0x846110
bool String_To_Value(const char *text, ManufacturingDifficultyEnum *value)	// NAME 2 builder
{
	for (int i = MANUFACTURING_DIFFICULTY_INVALID; i <= NUM_MANUFACTURING_DIFFICULTY; i++) {
		if (stricmp(_DifficultyNames[i], text) == 0) {
			*value = (ManufacturingDifficultyEnum)i;
			return(true);
		}
	}
	return(false);
}

// 0x846160
char *Value_To_String(char *buf, int size, ManufacturingDifficultyEnum difficulty)	// NAME 2 builder [difficulty 2]
{













	FAIL_IF(difficulty < MANUFACTURING_DIFFICULTY_INVALID || difficulty >= NUM_MANUFACTURING_DIFFICULTY) return(strncpy(buf, "error", size));
	return(strncpy(buf, _DifficultyNames[difficulty], size));
}

// 0x8461E0
bool Is_Validity_Failure(ManufacturingValidityEnum validity)	// NAME 2 builder [validity 2]
{
	if (validity >= MANUFACTURING_VALIDITY_START && validity <= MANUFACTURING_VALIDITY_DUPLICATE_UNIQUE_ITEM) return(true);
	return(false);
}

// 0x846210
bool Is_Validity_Attempt(ManufacturingValidityEnum validity)	// NAME 2 builder
{
	if (validity >= MANUFACTURING_VALIDITY_ATTEMPT_TOTAL_FAILURE && validity <= MANUFACTURING_VALIDITY_ATTEMPT_CRITICAL_SUCCESS) return(true);
	return(false);
}

// 0x846240
bool Is_Validity_Success(ManufacturingValidityEnum validity)	// NAME 2 builder [validity 2]
{
	if (validity >= MANUFACTURING_VALIDITY_ATTEMPT_NORMAL_SUCCESS && validity <= MANUFACTURING_VALIDITY_ATTEMPT_CRITICAL_SUCCESS) return(true);
	return(false);
}

/*
**	Notes (reconstruction)
**
**	* The object: 0x845200 (right after lego_identifier.cpp's guarded <string> static 0x8451D0) to
**	  its own guarded <string> static 0x846270 (unknown_navlist.cpp starts at 0x8462A0). The asserts
**	  sit on the client's lines (173 ... 534); the blank lines keep them there.
**	* UnknownBufferClass's two constructors (0x845200, 0x845240) have no caller and no client name;
**	  they open the object, so they are placed here (provisional: no string ties them to the file).
**	* The tables (0xBAED48 _TypeDef, 0xBAED68 _CategoryDef, 0xBAEDD0 _SubCategoryDef, then the mode,
**	  validity and difficulty names) are the client's, typos included ('Refined Engine COre Mtls',
**	  'LowQualitiy'). The three name lookups bound their loops with '<=' and read one entry past
**	  their table; the validity lookup searches the mode names (the client's code does both).
**	* The mode, validity and difficulty value types keep aux_roots.h's tags (ManufacturingModeEnum,
**	  ManufacturingValidityEnum, ManufacturingDifficultyEnum; MfgSubCategoryEnum for the subcategory): their
**	  converters' mangled names are what aux_roots.h's KVPair views call.
**	* Value_To_String(ManufacturingModeBitFlag) starts its bit loop at 8, as the client does (bits
**	  1, 2 and 4 are never printed).
**	* String_To_Value(ManufacturingModeBitFlag) matches with a typed accumulator and an inline operator|=,
**	  as game_action_validity.cpp's converter uses. That inline layer produces the client's deleting-destructor
**	  call on failed lookup. The unsigned operand follows the neighboring
**	  converters; signed and enum operand forms also match, so the bytes alone do not settle the signature.
*/
