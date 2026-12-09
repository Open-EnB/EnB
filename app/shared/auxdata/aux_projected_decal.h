// Earth & Beyond client (reconstruction): app\shared\auxdata\aux_projected_decal.h, the aux-data value type ProjectedDecalClass
// and its converters alone. aux_roots_types.h includes it; proj_decal_manager.cpp includes only this: aux_roots_types.h's
// delta_template.h reaches permstr.h and <string>, whose initialisers the client's proj_decal_manager object lacks.
// PLACEMENT: provisional (D137): the client holds no name for this header
#ifndef __AUX_PROJECTED_DECAL_H  // NAME 1 [aux_projected_decal.h]: provisional, the type it declares
#define __AUX_PROJECTED_DECAL_H

#include <stdio.h>

// NAME 5: the client's Get_Type_Name string 'ProjectedDecalClass' (KVPair vtable 0xB01D00, 0x708C60 inline), leaf vtable 0xB01A40; member ProjDecalAssetID from 0x7633E0 FAIL_IF
struct ProjectedDecalClass { float F00; float F04; float F08; int ProjDecalAssetID; float F10; ProjectedDecalClass() : F00(1.0f), F04(0.0f), F08(0.0f), ProjDecalAssetID(-1), F10(0.0f) {} ProjectedDecalClass(const ProjectedDecalClass &v) { F00 = v.F00; F04 = v.F04; F08 = v.F08; ProjDecalAssetID = v.ProjDecalAssetID; F10 = v.F10; } ProjectedDecalClass &operator=(const ProjectedDecalClass &v) { F00 = v.F00; F04 = v.F04; F08 = v.F08; ProjDecalAssetID = v.ProjDecalAssetID; F10 = v.F10; return *this; } };	// NAME 5 string [F00 1, F04 1, F08 1, ProjDecalAssetID 5 assert, F10 1, ProjectedDecalClass 5 string, ProjectedDecalClass 5 string, v 2, operator= 2, v 2]: Get_Type_Name 'ProjectedDecalClass'; vtable 0xB01A40, 20 bytes, constructed {1.0f, 0.0f, 0.0f, -1, 0.0f} (0x705640; Ship 0x6F70BE stores the zeros as immediates among register zeros: floats, workflow.md 3.1)
inline bool operator!=(const ProjectedDecalClass &a, const ProjectedDecalClass &b) { return !bool(a.F00 == b.F00 && a.F04 == b.F04 && a.F08 == b.F08 && a.ProjDecalAssetID == b.ProjDecalAssetID && a.F10 == b.F10); }	// Is_Changed 0x708CF0 materialises the equality (mov eax, 1) and negates it (test al, al / sete): the bool() conversion; a separate operator== leaves no aux pad window	// NAME 2 builder [a 2, b 2]: the field's changed test
inline const char *Type_Name(const ProjectedDecalClass &) { return "ProjectedDecalClass"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline char *Value_To_String(char *buf, int, const ProjectedDecalClass &value) { sprintf(buf, "%f,%f,%f,%d,%f", value.F00, value.F04, value.F08, value.ProjDecalAssetID, value.F10); return buf; }	// NAME 2 builder [buf 2, value 2]: the converter family (strconv_lib.h)
inline bool String_To_Value(const char *text, ProjectedDecalClass *value) { return sscanf(text, "%f,%f,%f,%d,%f", &value->F00, &value->F04, &value->F08, &value->ProjDecalAssetID, &value->F10) == 5; }	// NAME 2 builder [text 2, value 2]: the converter family (strconv_lib.h)

#endif //__AUX_PROJECTED_DECAL_H
