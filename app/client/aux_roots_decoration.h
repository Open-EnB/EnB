// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The decoration's class.
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_decoration.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_DECORATION_H
#define __AUX_ROOTS_DECORATION_H

#include "aux_roots_types.h"

// vtable 0xB01064, constructor 0x6F9C30
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Decoration", Westwood XxxClass (D24); structure = C# DecorationObject (C# fields = ours (same names, same order))
class DecoAuxDataClass : public AuxDataClass
{
public:
	DecoAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> AppearsInRadar;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> RadarRange;	// +0x1B0  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_DECORATION_H
