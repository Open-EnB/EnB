// Earth & Beyond client (reconstruction)
/*
**	The buff classes (Ship.BuffArray: Element, Elements, Buff, Buffs; Buff's constructor in its class, where co's
**	COMDAT order has T<bool>'s destructor 0x6F8C50), for the ship root's class, and the element's inline constructor
**	before the Buff class (co's COMDAT order: 0x707430 and its ??_G / ~ before ??_GDeltaBuffContainer 0x7076D0 / ~ 0x707700).
**
**	// NAME 1 [aux_roots_buff.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_BUFF_H
#define __AUX_ROOTS_BUFF_H

#include "aux_roots_types.h"

// vtable 0xB01F74 (e.g. Ship.BuffArray.N.Elements.N)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxElement confirmed by structure (Net-7 Construct 5 = ours; the element of AuxElements (Net-7 sizes that 4, the client 5); C# fields = ours (same names, same order)); C# BuffElement
class DeltaBuffElementContainer : public DeltaContainer
{
public:
	DeltaBuffElementContainer(const char *name);	// 0x707430  // NAME 5 thunk A [name 2]

	DeltaString SourceEntity;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString SourceObject;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Magnitude;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsActive;	// +0x234  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> ExpirationTime;	// +0x2C0  // NAME 5 string: the aux tree's field name
};

// Ship.BuffArray.N.Elements.N (0x707430)
inline
DeltaBuffElementContainer::DeltaBuffElementContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	SourceEntity("SourceEntity", ""),
	SourceObject("SourceObject", ""),
	Magnitude("Magnitude"),
	IsActive("IsActive"),
	ExpirationTime("ExpirationTime", 0)
{
	Add_Child(&SourceEntity);
	Add_Child(&SourceObject);
	Add_Child(&Magnitude);
	Add_Child(&IsActive);
	Add_Child(&ExpirationTime);
}

// vtable 0xB01EBC: DeltaDerivedItemArrayClass<DeltaBuffElementContainer> on DeltaItemArrayClass<DeltaBuffElementContainer> (vtable 0xB01F18) with a vtable and per-class global of its own (e.g. Ship.BuffArray.N.Elements): the client builds the base, then stores the two
// NAME 2 net7: Net-7 AuxElements at the same place in the tree, its child count differs (Net-7 Construct 4 children != ours 5)
typedef DeltaDerivedItemArrayClass<DeltaBuffElementContainer> DeltaElementsClass;

// vtable 0xB01E60 (e.g. Ship.BuffArray.N)
// Net-7 AuxBuff confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 5 children = ours); C# Buff
class DeltaBuffContainer : public DeltaContainer  // NAME 5 thunk A; was DeltaBuffClass
{
public:
	DeltaBuffContainer(const char *name) :	// NAME 5 thunk A [name 2]; was DeltaBuffClass
		DeltaContainer(name),
		BuffType("BuffType", ""),
		ScrubTypeName("ScrubTypeName", ""),
		IsPermanent("IsPermanent"),
		BuffRemovalTime("BuffRemovalTime", DurationClass(0)),
		Elements("Elements", 5)
	{
		Add_Child(&BuffType);
		Add_Child(&ScrubTypeName);
		Add_Child(&IsPermanent);
		Add_Child(&BuffRemovalTime);
		Add_Child(&Elements);
	}

	DeltaString BuffType;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString ScrubTypeName;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsPermanent;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> BuffRemovalTime;	// +0x238  // NAME 5 string: the aux tree's field name
	DeltaElementsClass Elements;	// +0x2C8  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00B0C: DeltaDerivedItemArrayClass<DeltaBuffContainer> on DeltaItemArrayClass<DeltaBuffContainer> (vtable 0xB01A98, constructor 0x707040) with a vtable and per-class global of its own (e.g. Ship.BuffArray): the client builds the base, then stores the two
// NAME 2 net7: Net-7 AuxBuffs at the same place in the tree, its child count differs (Net-7 Construct 16 children != ours 15)
typedef DeltaDerivedItemArrayClass<DeltaBuffContainer> DeltaBuffsClass;

#endif //__AUX_ROOTS_BUFF_H  // PLACEMENT: provisional (D137): D307, no path string pins it
