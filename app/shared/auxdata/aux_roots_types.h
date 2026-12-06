// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The aux-data value types: their type names and conversions (aux_roots.h's value types).
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_types.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_TYPES_H
#define __AUX_ROOTS_TYPES_H

#include <stdio.h>
#include <string.h>
#include "delta_template.h"
#include "delta_string.h"
#include "delta_array.h"
#include "delta_item_array.h"
#include "..\money.h"
#include "..\strconv_lib.h"
#include "..\g_assert.h"
#include "delta_money.h"

// ------------------------------------------------------------------------- value types

// The int and bool conversions and type names are strconv_lib.h's (the client's are out of line,
// unknown_strconv.cpp 0x4A30A0-0x4A3640)
inline char *Unknown_Hex_String(char *buf, int size, const unsigned char *data, int n)
{
	int k = 0;
	for (int i = 0; i < n && k + 3 <= size; i++) {
		k += _snprintf(buf + k, size - k, "%02x", data[i]);
	}
	if (k < size) {
		buf[k] = 0;
	}
	return buf;
}

#include "..\..\common\interrupt_defs.h"	// InterruptStateType (KVPair vtable 0xB01B40, leaf vtable 0xB009A8) and its converters 0x83D9E0 / 0x83DA80




// leaf vtable 0xB00A00's value type is wwmath's Vector3: its slot +0x00 0x703D50 builds KVPairTemplateClass<Vector3> (vtable 0xAEB484, kv_encoder.cpp's) with the accessor 0xB01B2C, whose Set 0x705FD0 compares with fld / fcomp (Vector3's operator!=)
#include "vector3.h"
// (Vector3's Type_Name: strconv_lib.h, beside its converters)
// its writer and reader are strconv_lib.h's (strconv_lib.cpp 0x4A3750 Value_To_String,
// 0x4A3810 String_To_Value)

#include "..\..\common\guild_defs.h"	// GuildRankType (KVPair vtable 0xB01AF4, leaf vtable 0xB00A58), its Type_Name 0x83D8B0 and converters 0x83D7D0 / 0x83D860





// NAME 5: the client's Get_Type_Name string 'WW3DLightAttenuationType' (KVPair vtable 0xB01B78, 0x708520 inline), leaf vtable 0xB0100C
enum WW3DLightAttenuationType	// vtable 0xB0100C, 4 bytes
{
	LIGHT_ATTENUATION_NONE = 0,	// NAME 2 builder: 'None' of 0xBA89C8
	LIGHT_ATTENUATION_3DSMAX,	// NAME 2 builder: '3DSMAX' of 0xBA89C8
	LIGHT_ATTENUATION_OPENGL_SIMPLE,	// NAME 2 builder: 'OpenGLSimple' of 0xBA89C8
	LIGHT_ATTENUATION_OPENGL_FULL	// NAME 2 builder: 'OpenGLFull' of 0xBA89C8
};
inline const char *Type_Name(WW3DLightAttenuationType) { return "WW3DLightAttenuationType"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
bool String_To_Value(const char *text, WW3DLightAttenuationType *value);	// 0x82F180
char *Value_To_String(char *buf, int size, WW3DLightAttenuationType value);	// 0x82F1D0
// leaf vtable 0xB011D4's value type is unsigned int: its KVAccessorClass table 0xAEB258 (slot 0 KVAccessorClass<unsigned int>'s ??_G) is stored by 0x706D80
#include "..\..\common\manufacturing_defs.h"	// the subcategory, mode, validity and difficulty types (vtables 0xB0122C, 0xB013EC, 0xB01394, 0xB0133C) and their converters
inline const char *Type_Name(UnknownB0122CEnum) { return "int"; }	// the KVPair's Get_Type_Name 0x708690 says 'int'  // NAME 2 builder: the pairs' type-name overload
inline const char *Type_Name(UnknownB0133CEnum) { return "int"; }	// the KVPair's Get_Type_Name 0x708AE0 says 'int'  // NAME 2 builder: the pairs' type-name overload
inline const char *Type_Name(UnknownB01394Enum) { return "int"; }	// the KVPair's Get_Type_Name 0x708970 says 'int'  // NAME 2 builder: the pairs' type-name overload
inline const char *Type_Name(UnknownB013ECEnum) { return "int"; }	// the KVPair's Get_Type_Name 0x708800 says 'int'  // NAME 2 builder: the pairs' type-name overload















// NAME 5: the client's Get_Type_Name string 'InvSlotStruct' (KVPair vtable 0xB01E28, 0x709C80 inline, string 0xB94480), leaf vtable 0xB016DC: its slot +0x00 0x706DF0 builds that KVPair (the Mounts elements)
struct InvSlotStruct { int I00; int I04; int I08; InvSlotStruct() : I00(-1), I04(-1), I08(-1) {} InvSlotStruct(const InvSlotStruct &v) { I00 = v.I00; I04 = v.I04; I08 = v.I08; } };	// vtable 0xB016DC, 12 bytes, constructed {-1, -1, -1} (the Mounts elements' default, Ship 0x6F6E29); the copy constructor is the client's: sclient's 0x751BE0 calls it out of line (0x752170)
inline bool operator!=(const InvSlotStruct &a, const InvSlotStruct &b) { return a.I00 != b.I00 || a.I04 != b.I04 || a.I08 != b.I08; }	// the accessor's Set 0x7080C0 compares the three ints (cmp / jne)
inline const char *Type_Name(const InvSlotStruct &) { return "InvSlotStruct"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline char *Value_To_String(char *buf, int, const InvSlotStruct &value) { sprintf(buf, "%d,%d,%d", value.I00, value.I04, value.I08); return buf; }	// Get_Value_String 0x709CA0 (the size unused)
inline bool String_To_Value(const char *text, InvSlotStruct *value) { return sscanf(text, "%d,%d,%d", &value->I00, &value->I04, &value->I08) == 3; }	// Set_Value_String 0x709E10
#include "..\..\common\item_state.h"	// ItemStateEnum (KVPair vtable 0xB019F4, leaf vtable 0xB017EC) and its converters 0x842930 / 0x842970
inline const char *Type_Name(ItemStateEnum) { return "ItemStateEnum"; }	// the client's Get_Type_Name string (0x707FF0 inline)  // NAME 2 builder: strconv_lib.h's type-name overload



#include "..\..\common\unknown_835040.h"	// EffectGeneratorUsageBF (KVPair vtable 0xB0194C, leaf vtable 0xB01844), its Type_Name 0x835370 and converters 0x835390 / 0x835590





#include "..\..\common\target_generator_summary.h"	// TargetGeneratorSummaryBF (KVPair vtable 0xB01984, leaf vtable 0xB0189C), its Type_Name 0x84BE40 and converters 0x84BE60 / 0x84C060





#include "..\..\common\game_action_validity.h"	// GameActionValidityBitFlag (KVPair vtable 0xB019BC, leaf vtable 0xB018F4), its Type_Name 0x83D270 and converters 0x83D290 / 0x83D490





// NAME 5: the client's Get_Type_Name string 'ProjectedDecalClass' (KVPair vtable 0xB01D00, 0x708C60 inline), leaf vtable 0xB01A40; member ProjDecalAssetID from 0x7633E0 FAIL_IF
struct ProjectedDecalClass { float F00; float F04; float F08; int ProjDecalAssetID; float F10; ProjectedDecalClass() : F00(1.0f), F04(0.0f), F08(0.0f), ProjDecalAssetID(-1), F10(0.0f) {} ProjectedDecalClass(const ProjectedDecalClass &v) { F00 = v.F00; F04 = v.F04; F08 = v.F08; ProjDecalAssetID = v.ProjDecalAssetID; F10 = v.F10; } ProjectedDecalClass &operator=(const ProjectedDecalClass &v) { F00 = v.F00; F04 = v.F04; F08 = v.F08; ProjDecalAssetID = v.ProjDecalAssetID; F10 = v.F10; return *this; } };	// vtable 0xB01A40, 20 bytes, constructed {1.0f, 0.0f, 0.0f, -1, 0.0f} (0x705640; Ship 0x6F70BE stores the zeros as immediates among register zeros: floats, workflow.md 3.1)
inline bool operator!=(const ProjectedDecalClass &a, const ProjectedDecalClass &b) { return !bool(a.F00 == b.F00 && a.F04 == b.F04 && a.F08 == b.F08 && a.ProjDecalAssetID == b.ProjDecalAssetID && a.F10 == b.F10); }	// Is_Changed 0x708CF0 materialises the equality (mov eax, 1) and negates it (test al, al / sete): the bool() conversion; a separate operator== leaves no aux pad window
inline const char *Type_Name(const ProjectedDecalClass &) { return "ProjectedDecalClass"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline char *Value_To_String(char *buf, int, const ProjectedDecalClass &value) { sprintf(buf, "%f,%f,%f,%d,%f", value.F00, value.F04, value.F08, value.ProjDecalAssetID, value.F10); return buf; }
inline bool String_To_Value(const char *text, ProjectedDecalClass *value) { return sscanf(text, "%f,%f,%f,%d,%f", &value->F00, &value->F04, &value->F08, &value->ProjDecalAssetID, &value->F10) == 5; }
#include "..\..\common\prof.h"	// leaf vtable 0xB03588's value type: KVAccessorClass table 0xAEC9C8 is stored by both ~KVPointerAccessor<ProfessionType> 0x4F76E0 and this accessor's destructor 0x7595F0
#include "..\..\common\race.h"	// leaf vtable 0xB035E0's value type: KVAccessorClass table 0xAEC9DC is shared with shipcust_desc's RaceType accessor likewise
// the profession's and race's pairs name their type from the saved value (prof.cpp 0x848CA0, race.cpp 0x848FF0: kv_pair.h's Get_Type_Name passes it)




#include "..\..\common\skill_level_availability.h"	// SkillLevelAvailabilityStruct (KVPair vtable 0xB03AB4, leaf vtable 0xB03694) and its converters 0x84A560 / 0x84A600





#include "aux_formation.h"

#endif //__AUX_ROOTS_TYPES_H  // PLACEMENT: provisional (D137): D307, no path string pins it
