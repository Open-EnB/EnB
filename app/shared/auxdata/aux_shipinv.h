// Earth & Beyond client (reconstruction)
/*
**	The ship inventory: Ship.Inventory's class and inline constructor over the item family's classes
**	(aux_roots_item.h: declarations), a plain header (inv_manu_render 0x68BE10 / 0x68BE50; the Hull root holds one
**	too). The ship's root includes it after the lego family's (co's COMDAT order: Stats, Lego, ShipInv, Shake).
**
**	// NAME 1 [aux_shipinv.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_SHIPINV_H
#define __AUX_SHIPINV_H

#include "delta_numbering.h"
#include "aux_roots_item.h"

// vtable 0xB00C7C (e.g. Ship.Inventory)
// NAME 2 net7: Net-7 AuxShipInv confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 11 children = ours); C# ShipInventory
class DeltaShipInvClass : public DeltaContainer
{
public:
	enum {
		NUM_CARGO_SLOTS = 40,		// NAME 2 builder: Cargo in Ship.Inventory and Hulk
		NUM_EQUIPMENT_SLOTS = 20	// NAME 2 builder: Equipped in both, also Ammo, Mounts and MountBoneNames
	};

	DeltaShipInvClass(const char *name);

	DeltaTemplate<int> CargoSpace;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString EquipMountModel;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaArray<InvSlotStruct> Mounts;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaString> MountBoneNames;	// +0x248  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> FutureWeapons;	// +0x2E4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> FutureDevices;	// +0x36C  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> Cargo;	// +0x3F4  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaEquipItemClass> Equipped;	// +0x490  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> Ammo;	// +0x52C  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> Hull;	// +0x5C8  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> PlayerTrade;	// +0x664  // NAME 5 string: the aux tree's field name
};

inline DeltaShipInvClass::DeltaShipInvClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	CargoSpace("CargoSpace"),
	EquipMountModel("EquipMountModel", ""),
	Mounts("Mounts", NUM_EQUIPMENT_SLOTS),
	MountBoneNames("MountBoneNames", NUM_EQUIPMENT_SLOTS),
	FutureWeapons("FutureWeapons"),
	FutureDevices("FutureDevices"),
	Cargo("Cargo", NUM_CARGO_SLOTS),
	Equipped("Equipped", NUM_EQUIPMENT_SLOTS),
	Ammo("Ammo", NUM_EQUIPMENT_SLOTS),
	Hull("Hull", 1),
	PlayerTrade("PlayerTrade", 6)
{
	Add_Child(&CargoSpace);
	Add_Child(&EquipMountModel);
	Add_Child(&Mounts);
	Add_Child(&MountBoneNames);
	Add_Child(&FutureWeapons);
	Add_Child(&FutureDevices);
	Add_Child(&Cargo);
	Add_Child(&Equipped);
	Add_Child(&Ammo);
	Add_Child(&Hull);
	Add_Child(&PlayerTrade);
}

#endif //__AUX_SHIPINV_H  // PLACEMENT: provisional (D137): D307, no path string pins it
