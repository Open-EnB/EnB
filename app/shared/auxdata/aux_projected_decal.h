// Earth & Beyond client (reconstruction): app\shared\auxdata\aux_projected_decal.h, the aux-data value type ProjectedDecalClass
// and its converters alone. aux_roots_types.h includes it; proj_decal_manager.cpp includes only this: aux_roots_types.h's
// delta_template.h reaches permstr.h and <string>, whose initialisers the client's proj_decal_manager object lacks.
// PLACEMENT: provisional (D137): the client holds no name for this header
#ifndef __AUX_PROJECTED_DECAL_H  // NAME 1 [aux_projected_decal.h]: provisional, the type it declares
#define __AUX_PROJECTED_DECAL_H

#include <stdio.h>
#include "vector3.h"	// Direction; both files that include this header have it already

// NAME 5: the client's Get_Type string 'ProjectedDecalClass' (KVPair vtable 0xB01D00, 0x708C60 inline), leaf vtable 0xB01A40; member ProjDecalAssetID from 0x7633E0 FAIL_IF
struct ProjectedDecalClass
{
	// The implicit copy constructor and operator= are the client's: Vector3's own copy operators make them member by member
	// (0x705640, 0x706510, 0x708D80: five loads and stores; 20 bytes of plain floats and ints would be a rep movsd)
	ProjectedDecalClass() { Direction = Vector3(1.0f, 0.0f, 0.0f); ProjDecalAssetID = -1; Scale = 0.0f; }	// 0x6F66B0; an initialiser list loses 0x6F6000 and 0x6F66E0, Direction.Set() the client's keys (0x6FB1E0, 0x6A1180)  // NAME 5 string: Get_Type 'ProjectedDecalClass'

	Vector3 Direction;		// +0x00 from the model's middle to the projector: 0x7633E0 copies it whole (0x76346C) and multiplies it by the sphere's radius  // NAME 2 builder; was F00, F04, F08
	int ProjDecalAssetID;	// +0x0C  // NAME 5 assert: 0x7633E0's FAIL_IF
	float Scale;				// +0x10 times the asset's BaseSize is the decal's size (0x7633E0)  // NAME 2 builder; was F10
};	// NAME 5 string [ProjectedDecalClass]: Get_Type 'ProjectedDecalClass'; vtable 0xB01A40, 20 bytes
inline bool operator==(const ProjectedDecalClass &a, const ProjectedDecalClass &b) { return(a.Direction == b.Direction && a.ProjDecalAssetID == b.ProjDecalAssetID && a.Scale == b.Scale); }	// NAME 2 builder [a 2, b 2]: the field's equality; its symbols put co.cpp's keys where the client's are (0x701D70, 4 of 64 residues)
inline bool operator!=(const ProjectedDecalClass &a, const ProjectedDecalClass &b) { return(!(a == b)); }	// Is_Changed 0x708CF0 materialises the equality (mov eax, 1) and negates it (test al, al / sete)	// NAME 2 builder [a 2, b 2]: the field's changed test
inline const char *Type_Name(const ProjectedDecalClass &) { return "ProjectedDecalClass"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type passes the value)
inline char *Value_To_String(char *buf, int, const ProjectedDecalClass &value) { sprintf(buf, "%f,%f,%f,%d,%f", value.Direction.X, value.Direction.Y, value.Direction.Z, value.ProjDecalAssetID, value.Scale); return buf; }	// NAME 2 builder [buf 2, value 2]: the converter family (strconv_lib.h)
inline bool String_To_Value(const char *text, ProjectedDecalClass *value) { return sscanf(text, "%f,%f,%f,%d,%f", &value->Direction.X, &value->Direction.Y, &value->Direction.Z, &value->ProjDecalAssetID, &value->Scale) == 5; }	// NAME 2 builder [text 2, value 2]: the converter family (strconv_lib.h)

#endif //__AUX_PROJECTED_DECAL_H
