// Earth & Beyond client (reconstruction)
/*
**	The Harvestable root: its class and inline constructor 0x6F9ED0 over the item family's classes, a plain header
**	(co.cpp's factory builds it; ui_mfd_extended_context_harvestable numbers its types, 0x5C0FD0).
**
**	// NAME 1 [aux_harvestable.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_HARVESTABLE_H
#define __AUX_HARVESTABLE_H

#include "delta_numbering.h"
#include "auxdata.h"	// a root: AuxDataClass
#include "aux_item.h"	// the item constructor 0x6FA150 (its resources' elements) before the destructor: co's COMDAT order

// vtable 0xB010C0, constructor 0x6F9ED0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Harvestable", Westwood XxxClass (D24); structure = Net-7 AuxHarvestable / C# HarvestableObject (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours)
class HarvestableAuxDataClass : public AuxDataClass
{
public:
	HarvestableAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]
	~HarvestableAuxDataClass() {}	// 0x6FA5E0: user-declared (it stores the vtable first)  // NAME 5 thunk A

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> HarvestableResources;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> PercentFull;	// +0x1C4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TechLevel;	// +0x24C  // NAME 5 string: the aux tree's field name
};

// Harvestable (0x6F9ED0)
inline HarvestableAuxDataClass::HarvestableAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Harvestable"),
	Name("Name", "Harvestable"),
	HarvestableResources("HarvestableResources", 40),
	PercentFull("PercentFull", 1.0f),
	TechLevel("TechLevel", -1)
{
	Add_Child(&Name);
	Add_Child(&HarvestableResources);
	Add_Child(&PercentFull);
	Add_Child(&TechLevel);
	DeltaContainer::Initialize();
}

#endif //__AUX_HARVESTABLE_H  // PLACEMENT: provisional (D137): D307, no path string pins it
