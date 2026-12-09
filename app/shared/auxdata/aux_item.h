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
	Add_Child(&ItemTemplateID);
	Add_Child(&StackCount);
	Add_Child(&Price);
	Add_Child(&AveCost);
	Add_Child(&Structure);
	Add_Child(&Quality);
	Add_Child(&InstanceInfo);
	Add_Child(&InstanceActivatedEffectInfo);
	Add_Child(&InstanceEquipEffectInfo);
	Add_Child(&BuilderName);
}

// Ship.Inventory.Equipped.N.Effects
inline DeltaItemEffectContainer::DeltaItemEffectContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	Range("Range"),
	Usage("Usage"),
	Targets("Targets"),
	Validity("Validity", GAME_ACTION_VALIDITY_OTHER)
{
	Add_Child(&Range);
	Add_Child(&Usage);
	Add_Child(&Targets);
	Add_Child(&Validity);
}

// Ship.Inventory.Equipped.N
inline DeltaEquipItemClass::DeltaEquipItemClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaItemContainer(name),
	ReadyTime("ReadyTime", 0),
	TargetRange("TargetRange"),
	ItemState("ItemState"),
	Effects("Effects")
{
	Add_Child(&ReadyTime);
	Add_Child(&TargetRange);
	Add_Child(&ItemState);
	Add_Child(&Effects);
}

#endif //__AUX_ITEM_H  // PLACEMENT: provisional (D137): D307, no path string pins it
