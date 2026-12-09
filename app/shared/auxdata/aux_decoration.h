// Earth & Beyond client (reconstruction)
/*
**	The decoration root: its class and inline constructor (Decoration 0x6F9C30), a plain header. An object that
**	includes it numbers the root's two template types while it is parsed, T<bool> (AppearsInRadar) then T<float>
**	(RadarRange), and nothing else: the client's radar_system_data_cache and gutter_data objects number just these
**	two, in this order, before <string>'s guard (CRT entries 656 / 639: 0x7BE5A0, 0x7B6B70), and
**	radar_system_data_cache reads RadarRange's value. co.cpp's factory builds the root (aux_roots.h includes the
**	header at the constructor's place in co's COMDAT order, after Light's).
**
**	// NAME 1 [aux_decoration.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_DECORATION_H
#define __AUX_DECORATION_H

#include "delta_numbering.h"
#include "auxdata.h"	// a root: AuxDataClass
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

// Decoration (0x6F9C30)
inline DecoAuxDataClass::DecoAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Decoration"),
	Name("Name", ""),
	AppearsInRadar("AppearsInRadar"),
	RadarRange("RadarRange")
{
	Add_Child(&Name);
	Add_Child(&AppearsInRadar);
	Add_Child(&RadarRange);
	DeltaContainer::Initialize();
}

#endif //__AUX_DECORATION_H  // PLACEMENT: provisional (D137): D307, no path string pins it
