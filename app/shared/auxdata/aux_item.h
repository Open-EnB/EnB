// Earth & Beyond client (reconstruction)
/*
**	The item family: Item, Effect, EquipItem (aux_roots_item.h's classes) and their inline constructors (Item
**	0x6FA150), a plain header: an object that includes it numbers the item family's types at start-up in the order
**	the classes are first instantiated, T<int> before T<float> (item_info 0x529580, inv_data_peek 0x68B280, inv_render
**	0x68FAA0: the Delta templates' per-class globals, workflow.md 3.4), and no other family's. The roots that hold
**	items include it at the item constructor's place in their objects' COMDAT order.
**
**	// NAME 1 [aux_item.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ITEM_H
#define __AUX_ITEM_H

#include "delta_numbering.h"
#include "aux_roots_item.h"	// the item classes: T<int> before T<float> (inv_render 0x68FAA0)

// Ship.Inventory.Cargo.N (0x6FA150)
inline
DeltaItemContainer::DeltaItemContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	ItemTemplateID("ItemTemplateID", -1),
	StackCount("StackCount"),
	Price("Price", MoneyType(-1)),
	AveCost("AveCost"),
	Structure("Structure", -1.0f),
	Quality("Quality", -1.0f),
	InstanceInfo("InstanceInfo", ""),
	InstanceActivatedEffectInfo("InstanceActivatedEffectInfo", ""),
	InstanceEquipEffectInfo("InstanceEquipEffectInfo", ""),
	BuilderName("BuilderName", "")
{
	Add(&ItemTemplateID);
	Add(&StackCount);
	Add(&Price);
	Add(&AveCost);
	Add(&Structure);
	Add(&Quality);
	Add(&InstanceInfo);
	Add(&InstanceActivatedEffectInfo);
	Add(&InstanceEquipEffectInfo);
	Add(&BuilderName);
}

// Ship.Inventory.Equipped.N.Effects
inline DeltaItemEffectContainer::DeltaItemEffectContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	Range("Range"),
	Usage("Usage"),
	Targets("Targets"),
	Validity("Validity", (GameActionValidityBitFlag)256)
{
	Add(&Range);
	Add(&Usage);
	Add(&Targets);
	Add(&Validity);
}

// Ship.Inventory.Equipped.N
inline DeltaEquipItemClass::DeltaEquipItemClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaItemContainer(name),
	ReadyTime("ReadyTime", 0),
	TargetRange("TargetRange"),
	ItemState("ItemState"),
	Effects("Effects")
{
	Add(&ReadyTime);
	Add(&TargetRange);
	Add(&ItemState);
	Add(&Effects);
}

#endif //__AUX_ITEM_H  // PLACEMENT: provisional (D137): D307, no path string pins it
