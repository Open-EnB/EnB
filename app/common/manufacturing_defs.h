// Earth & Beyond client (reconstruction): app\common\manufacturing_defs.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\manufacturing_defs.h (name assumed from
**	manufacturing_defs.cpp; no assert names it)
**
**	The manufacturing lab's value types and their text converters (manufacturing_defs.cpp,
**	0x845200-0x846253): the item types, categories and subcategories (the client's MfgTypeStruct,
**	MfgCategoryStruct, MfgSubCategoryStruct tables), the lab's mode and its bit flags, an attempt's
**	validity and a formula's difficulty. aux_roots.h includes this header for the ManufacturingLab
**	root's fields; the four value types keep the tags aux_roots.h gave them from their leaf vtables
**	(the client names none of them).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef MANUFACTURING_DEFS_H  // NAME 2 d24 [manufacturing_defs.h]: header name assumed from the client's manufacturing_defs.cpp
#define MANUFACTURING_DEFS_H

// NAME 1: the value type of the leaf vtable 0xB0122C (its KVPair's Get_Type 0x708690 says 'int'; no name in Net-7 or C#): a subcategory (_SubCategoryDef 0xBAEDD0)
enum MfgSubCategoryEnum	// vtable 0xB0122C, 4 bytes  // NAME 5 thunk confirmed: 4 of 15 contained slots (5 names tried; MFG_SUBCATEGORY_*); was UnknownB0122CEnum
{
	MFG_SUBCATEGORY_NONE = -1,	// NAME 2 builder: 'None' of 0xBAEDD0
	MFG_SUBCATEGORY_BEAM = 100,	// NAME 2 builder: 'Beam' of 0xBAEDD0
	MFG_SUBCATEGORY_PROJECTILE = 101,	// NAME 2 builder: 'Projectile' of 0xBAEDD0
	MFG_SUBCATEGORY_MISSILE = 102,	// NAME 2 builder: 'Missile' of 0xBAEDD0
	MFG_SUBCATEGORY_AMMO = 103,	// NAME 2 builder: 'Ammo' of 0xBAEDD0
	MFG_SUBCATEGORY_BASIC = 110,	// NAME 2 builder: 'Basic' of 0xBAEDD0
	MFG_SUBCATEGORY_DRONE = 111,	// NAME 2 builder: 'Drone' of 0xBAEDD0
	MFG_SUBCATEGORY_REACTOR = 120,	// NAME 2 builder: 'Reactor' of 0xBAEDD0
	MFG_SUBCATEGORY_ENGINE = 121,	// NAME 2 builder: 'Engine' of 0xBAEDD0
	MFG_SUBCATEGORY_SHIELD = 122,	// NAME 2 builder: 'Shield' of 0xBAEDD0
	MFG_SUBCATEGORY_CONSUMABLE_X = 130,	// NAME 2 builder: 'Consumable X' of 0xBAEDD0
	MFG_SUBCATEGORY_SOFTWARE = 140,	// NAME 2 builder: 'Software' of 0xBAEDD0
	MFG_SUBCATEGORY_ELECTRONICS = 141,	// NAME 2 builder: 'Electronics' of 0xBAEDD0
	MFG_SUBCATEGORY_COMPUTER = 142,	// NAME 2 builder: 'Computer' of 0xBAEDD0
	MFG_SUBCATEGORY_POWER_CONVERTER = 150,	// NAME 2 builder: 'Power Converter' of 0xBAEDD0
	MFG_SUBCATEGORY_POWER_COUPLING = 151,	// NAME 2 builder: 'Power Coupling' of 0xBAEDD0
	MFG_SUBCATEGORY_POWER_CORE = 152,	// NAME 2 builder: 'Power Core' of 0xBAEDD0
	MFG_SUBCATEGORY_GENERATOR = 153,	// NAME 2 builder: 'Generator' of 0xBAEDD0
	MFG_SUBCATEGORY_SHIELDED_CASING = 160,	// NAME 2 builder: 'Shielded Casing' of 0xBAEDD0
	MFG_SUBCATEGORY_ENGINE_FRAME = 161,	// NAME 2 builder: 'Engine Frame' of 0xBAEDD0
	MFG_SUBCATEGORY_DRONE_FRAME = 162,	// NAME 2 builder: 'Drone Frame' of 0xBAEDD0
	MFG_SUBCATEGORY_MOUNTS = 163,	// NAME 2 builder: 'Mounts' of 0xBAEDD0
	MFG_SUBCATEGORY_FIRING_MECHANISM = 170,	// NAME 2 builder: 'Firing Mechanism' of 0xBAEDD0
	MFG_SUBCATEGORY_AMMO_FEEDER_LOADER = 171,	// NAME 2 builder: 'Ammo Feeder / Loader' of 0xBAEDD0
	MFG_SUBCATEGORY_OPTICS = 172,	// NAME 2 builder: 'Optics' of 0xBAEDD0
	MFG_SUBCATEGORY_BARREL_LAUNCH_TUBE = 173,	// NAME 2 builder: 'Barrel / Launch Tube' of 0xBAEDD0
	MFG_SUBCATEGORY_SLUG_RAIL = 180,	// NAME 2 builder: 'Slug / Rail' of 0xBAEDD0
	MFG_SUBCATEGORY_WARHEAD = 181,	// NAME 2 builder: 'Warhead' of 0xBAEDD0
	MFG_SUBCATEGORY_PROPELLANT = 182,	// NAME 2 builder: 'Propellant' of 0xBAEDD0
	MFG_SUBCATEGORY_SHELL_CASING = 183,	// NAME 2 builder: 'Shell Casing' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_OPTIC_GEMS = 200,	// NAME 2 builder: 'Refined Optic Gems' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_METALS = 201,	// NAME 2 builder: 'Refined Metals' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_CONDUCTORS = 202,	// NAME 2 builder: 'Refined Conductors' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_ALLOYS = 203,	// NAME 2 builder: 'Refined Alloys' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_RADIOACTIVES = 204,	// NAME 2 builder: 'Refined Radioactives' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_CATALYSTS = 205,	// NAME 2 builder: 'Refined Catalysts' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_HYDROCARBONS = 206,	// NAME 2 builder: 'Refined Hydrocarbons' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_SILICATES = 207,	// NAME 2 builder: 'Refined Silicates' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_MAGNETICS = 208,	// NAME 2 builder: 'Refined Magnetics' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_TRADE_GEMSTONES = 209,	// NAME 2 builder: 'Refined Trade Gemstones' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_GASES = 210,	// NAME 2 builder: 'Refined Gases' of 0xBAEDD0
	MFG_SUBCATEGORY_REFINED_ENGINE_CORE_METALS = 211	// NAME 2 builder: 'Refined Engine COre Mtls' of 0xBAEDD0
};
// NAME 1: the value type of the leaf vtable 0xB0133C (its KVPair's Get_Type 0x708AE0 says 'int'; no name in Net-7 or C#): a formula's difficulty (names 0xBAEF8C)
enum ManufacturingDifficultyEnum	// vtable 0xB0133C, 4 bytes  // NAME 5 thunk confirmed: 3 of 14 contained slots (MANUFACTURING_DIFFICULTY_*); was UnknownB0133CEnum
{
	MANUFACTURING_DIFFICULTY_INVALID = 0,	// NAME 5 assert: the FAIL_IF of 0x846160, 'Invalid' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_AUTOMATIC,	// NAME 2 builder: 'Automatic' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_EASY,	// NAME 2 builder: 'Easy' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_MODERATE,	// NAME 2 builder: 'Moderate' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_HARD,	// NAME 2 builder: 'Hard' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_VERY_HARD,	// NAME 2 builder: 'VeryHard' of 0xBAEF8C
	MANUFACTURING_DIFFICULTY_IMPOSSIBLE,	// NAME 2 builder: 'Impossible' of 0xBAEF8C
	NUM_MANUFACTURING_DIFFICULTY	// NAME 5 assert: the FAIL_IF of 0x846160 (7)
};
// NAME 1: the value type of the leaf vtable 0xB01394 (its KVPair's Get_Type 0x708970 says 'int'; no name in Net-7 or C#): an attempt's validity (names 0xBAEF44)
enum ManufacturingValidityEnum	// vtable 0xB01394, 4 bytes  // NAME 5 thunk confirmed: 5 of 19 contained slots, the search's best of 5.3e7 names (5e-8; MANUFACTURING_VALIDITY_*); was UnknownB01394Enum
{
	MANUFACTURING_VALIDITY_START = 0,	// NAME 5 assert: the FAIL_IF of 0x846090
	MANUFACTURING_VALIDITY_NO_TARGET = MANUFACTURING_VALIDITY_START,	// NAME 5 assert: the 2002 build's FAIL_IF at 0x7D5E70 names it, compared with 0; 'NoTarget' of 0xBAEF44
	MANUFACTURING_VALIDITY_NOT_MANUFACTURABLE,	// NAME 2 builder: 'NotManufacturable' of 0xBAEF44
	MANUFACTURING_VALIDITY_NOT_DISMANTLEABLE,	// NAME 2 builder: 'NotDismantleable' of 0xBAEF44
	MANUFACTURING_VALIDITY_RECIPE_NOT_KNOWN,	// NAME 2 builder: 'RecipeNotKnown' of 0xBAEF44
	MANUFACTURING_VALIDITY_INSUFFICIENT_CREDITS,	// NAME 2 builder: 'InsufficientCredits' of 0xBAEF44
	MANUFACTURING_VALIDITY_MISSING_COMPONENTS,	// NAME 2 builder: 'MissingComponents' of 0xBAEF44
	MANUFACTURING_VALIDITY_INSUFFICIENT_CARGO,	// NAME 2 builder: 'InsufficientCargo' of 0xBAEF44
	MANUFACTURING_VALIDITY_NOT_QUALIFIED,	// NAME 2 builder: 'NotQualified' of 0xBAEF44
	MANUFACTURING_VALIDITY_TOO_DIFFICULT,	// NAME 2 builder: 'TooDifficult' of 0xBAEF44
	MANUFACTURING_VALIDITY_LOW_QUALITY,	// NAME 2 builder: 'LowQualitiy' of 0xBAEF44
	MANUFACTURING_VALIDITY_BAD_STACK_SIZE,	// NAME 2 builder: 'BadStackSize' of 0xBAEF44
	MANUFACTURING_VALIDITY_PLAYER_MADE,	// NAME 2 builder: 'PlayerMade' of 0xBAEF44
	MANUFACTURING_VALIDITY_DUPLICATE_UNIQUE_ITEM,	// NAME 2 builder: 'DuplicateUniqueItem' of 0xBAEF44
	MANUFACTURING_VALIDITY_VALID,	// NAME 2 builder: 'Valid' of 0xBAEF44
	MANUFACTURING_VALIDITY_ATTEMPT_TOTAL_FAILURE,	// NAME 2 builder: 'AttemptTotalFailure' of 0xBAEF44
	MANUFACTURING_VALIDITY_ATTEMPT_NEAR_SUCCESS,	// NAME 2 builder: 'AttemptNearSuccess' of 0xBAEF44
	MANUFACTURING_VALIDITY_ATTEMPT_NORMAL_SUCCESS,	// NAME 2 builder: 'AttemptNormalSuccess' of 0xBAEF44
	MANUFACTURING_VALIDITY_ATTEMPT_CRITICAL_SUCCESS,	// NAME 2 builder: 'AttemptCriticalSuccess' of 0xBAEF44
	MANUFACTURING_VALIDITY_COUNT	// NAME 5 assert: the FAIL_IF of 0x846090 (18; it lets 18 through)
};
// NAME 1: the value type of the leaf vtable 0xB013EC (its KVPair's Get_Type 0x708800 says 'int'; no name in Net-7 or C#): the lab's mode (names 0xBAEF30)
// (the client's FAIL_IF 'mode < MODE_NONE || mode > MODE_DISMANTLE')
enum ManufacturingModeEnum	// vtable 0xB013EC, 4 bytes  // NAME 5 thunk confirmed: 5 of 18 contained slots, the search's best of 5.3e7 names (2e-7; the lab's mode); was UnknownB013ECEnum
{
	MODE_NONE = 0,  // NAME 5 assert: 'mode < MODE_NONE || mode > MODE_DISMANTLE'
	MODE_MANUFACTURING,		// NAME 5 assert: the 2002 build's FAIL_IF 'mode < MODE_MANUFACTURING || mode > MODE_DISMANTLE' (0x7D5DA0, compared with 1); was MODE_MANUFACTURE
	MODE_ANALYZE,			// NAME 3 agree qwen+sonnet: the name table
	MODE_DISMANTLE,  // NAME 5 assert: 'mode < MODE_NONE || mode > MODE_DISMANTLE'
	MODE_REFINING,			// NAME 3 agree qwen+sonnet; was MODE_REFINE: the name table
	MODE_COUNT				// String_To_Value's bound (it reads one past the table)  // NAME 1: by analogy with MANUFACTURING_VALIDITY_COUNT
};

bool String_To_Value(const char *text, MfgSubCategoryEnum *value);				// 0x8456C0  // NAME 2 builder
char *Value_To_String(char *buf, int size, MfgSubCategoryEnum value);			// 0x845780  // NAME 2 builder
bool String_To_Value(const char *text, ManufacturingDifficultyEnum *value);				// 0x846110  // NAME 2 builder
char *Value_To_String(char *buf, int size, ManufacturingDifficultyEnum value);			// 0x846160  // NAME 2 builder
bool String_To_Value(const char *text, ManufacturingValidityEnum *value);				// 0x846040  // NAME 2 builder
char *Value_To_String(char *buf, int size, ManufacturingValidityEnum value);			// 0x846090  // NAME 2 builder
bool String_To_Value(const char *text, ManufacturingModeEnum *value);				// 0x8458C0  // NAME 2 builder
char *Value_To_String(char *buf, int size, ManufacturingModeEnum value);			// 0x845910  // NAME 2 builder



// An item's manufacturing type (the client's _TypeDef 0xBAED48: None -1, Items 0, Components 1).
enum MfgTypeEnum	// NAME 2 builder: the client's MfgTypeStruct / _TypeDef
{
	MFG_TYPE_NONE = -1,	// NAME 2 builder: 'None' of 0xBAED48
	MFG_TYPE_ITEMS = 0,	// NAME 2 builder: 'Items' of 0xBAED48
	MFG_TYPE_COMPONENTS = 1	// NAME 2 builder: 'Components' of 0xBAED48
};
// An item's manufacturing category (_CategoryDef 0xBAED68: None -1, Weapons 10 ... Trade Goods 90).
enum MfgCategoryEnum	// NAME 2 builder: the client's MfgCategoryStruct / _CategoryDef
{
	MFG_CATEGORY_NONE = -1,	// NAME 2 builder: 'None' of 0xBAED68
	MFG_CATEGORY_WEAPONS = 10,	// NAME 2 builder: 'Weapons' of 0xBAED68
	MFG_CATEGORY_SYSTEMS = 11,	// NAME 2 builder: 'Systems' of 0xBAED68
	MFG_CATEGORY_CORE = 12,	// NAME 2 builder: 'Core' of 0xBAED68
	MFG_CATEGORY_CONSUMABLES = 13,	// NAME 2 builder: 'Consumables' of 0xBAED68
	MFG_CATEGORY_COMPUTER_ELECTRONICS = 50,	// NAME 2 builder: 'Computer / Electronics' of 0xBAED68
	MFG_CATEGORY_POWER = 51,	// NAME 2 builder: 'Power' of 0xBAED68
	MFG_CATEGORY_FABRICATED = 52,	// NAME 2 builder: 'Fabricated' of 0xBAED68
	MFG_CATEGORY_WEAPON_COMPONENTS = 53,	// NAME 2 builder: 'Weapon Components' of 0xBAED68
	MFG_CATEGORY_AMMO = 54,	// NAME 2 builder: 'Ammo' of 0xBAED68
	MFG_CATEGORY_REFINED_RESOURCES = 80,	// NAME 2 builder: 'Refined Resources' of 0xBAED68
	MFG_CATEGORY_TRADE_GOODS = 90	// NAME 2 builder: 'Trade Goods' of 0xBAED68
};
// The lab's modes as bit flags (Mode_To_Bit_Flag 0x845990, Bit_Flag_To_Mode 0x845A10).
enum ManufacturingModeBitFlag	// NAME 2: by analogy with the client's GameActionValidityBitFlag
{
	MODE_NONE_BF = 0,	// NAME 5 assert: the client's 'mode_flags != MODE_NONE_BF'
	MODE_MANUFACTURING_BF = 1,	// NAME 2 builder: MODE_MANUFACTURING in 0x845990, spelled as the client's MODE_NONE_BF
	MODE_ANALYZE_BF = 2,	// NAME 2 builder: MODE_ANALYZE in 0x845990, spelled as the client's MODE_NONE_BF
	MODE_DISMANTLE_BF = 4,	// NAME 2 builder: MODE_DISMANTLE in 0x845990, spelled as the client's MODE_NONE_BF
	MODE_REFINING_BF = 8	// NAME 2 builder: MODE_REFINING in 0x845990, spelled as the client's MODE_NONE_BF
};

bool String_To_Value(const char *buf, MfgTypeEnum *value);						// 0x8452C0
char *Value_To_String(char *buf, int size, MfgTypeEnum value);					// 0x845380
bool String_To_Value(const char *buf, MfgCategoryEnum *value);					// 0x8454C0
char *Value_To_String(char *buf, int size, MfgCategoryEnum value);				// 0x845580
ManufacturingModeBitFlag Mode_To_Bit_Flag(ManufacturingModeEnum mode);				// 0x845990  // NAME 2: what it does
ManufacturingModeEnum Bit_Flag_To_Mode(ManufacturingModeBitFlag flag);				// 0x845A10  // NAME 2: what it does
bool String_To_Value(const char *text, ManufacturingModeBitFlag *value);		// 0x845AA0
char *Value_To_String(char *buf, int size, ManufacturingModeBitFlag value);		// 0x845D40
bool Is_Validity_Failure(ManufacturingValidityEnum validity);							// 0x8461E0 (0..12)  // NAME 2: what it does

bool Is_Validity_Success(ManufacturingValidityEnum validity);							// 0x846240 (16..17)  // NAME 2: what it does


bool Is_Validity_Attempt(ManufacturingValidityEnum validity);							// 0x846210 (14..17: an attempt's result; outside the guard: ui_manu.cpp and ui_refinery.cpp call it)  // NAME 2 builder [validity 2]: what it does
#endif
