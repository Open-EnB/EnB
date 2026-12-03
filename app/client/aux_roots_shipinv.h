// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The ship inventory's class.
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_shipinv.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_SHIPINV_H
#define __AUX_ROOTS_SHIPINV_H

#include "aux_roots_item.h"

// vtable 0xB00C7C (e.g. Ship.Inventory)
// NAME 2 net7: Net-7 AuxShipInv confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 11 children = ours); C# ShipInventory
class DeltaShipInvClass : public DeltaContainer
{
public:
	DeltaShipInvClass(const char *name);

	DeltaTemplate<int> CargoSpace;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString EquipMountModel;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaArray<InvSlotStruct> Mounts;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaString> MountBoneNames;	// +0x248  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> FutureWeapons;	// +0x2E4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> FutureDevices;	// +0x36C  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> Cargo;	// +0x3F4  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaEquipItemClass> Equipped;	// +0x490
	DeltaItemArrayClass<DeltaItemContainer> Ammo;	// +0x52C  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> Hull;	// +0x5C8  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> PlayerTrade;	// +0x664  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_SHIPINV_H
