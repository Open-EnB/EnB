// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The Hull root (built inline in SpaceClientClass 0x7518A0) and its value type.
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_hull.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_HULL_H
#define __AUX_ROOTS_HULL_H

#include "auxdata.h"	// a root: AuxDataClass
#include "aux_shipinv.h"	// the root holds a ship inventory

// NAME 5: the client's Get_Type_Name string 'HullPreviewStatusEnum' (KVPair vtable 0xB03A7C, 0x759B50 inline), leaf vtable 0xB03A24
enum HullPreviewStatusEnum { UNKNOWN_B03A24_0 };	// vtable 0xB03A24, 4 bytes; probably the shipyard's hull upgrade (user's recollection; no preview known in the game); no reader of Status found in the client, values unknown  // NAME 5 string [UNKNOWN_B03A24_0 1 neutral]: the client's Get_Type_Name string
inline const char *Type_Name(HullPreviewStatusEnum) { return "HullPreviewStatusEnum"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline char *Value_To_String(char *buf, int, const HullPreviewStatusEnum &value) { sprintf(buf, "%d", value); return buf; }
inline bool String_To_Value(const char *text, HullPreviewStatusEnum *value) { return sscanf(text, "%d", *value) != 0; }

// vtable 0xB03304, built inline in 0x7518A0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Hull", Westwood XxxClass (D24); structure = - (no match)
class HullPreviewAuxDataClass : public UnknownSendRootClass
{
public:
	HullPreviewAuxDataClass(int unknown);

	DeltaString Name;	// +0xAC  // NAME 5 string: the aux tree's field name
	DeltaString Owner;	// +0x134  // NAME 5 string: the aux tree's field name
	DeltaShipInvClass Inventory;	// +0x1BC
	DeltaTemplate<int> HullIndex;	// +0x8BC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> BaseAsset;	// +0x944  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ExchangeCost;	// +0x9CC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<HullPreviewStatusEnum> Status;	// +0xA54  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_HULL_H  // PLACEMENT: provisional (D137): D307, no path string pins it
