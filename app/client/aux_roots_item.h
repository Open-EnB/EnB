// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The item classes (Item, Effect, EquipItem).
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_item.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_ITEM_H
#define __AUX_ROOTS_ITEM_H

#include "aux_roots_types.h"

// vtable 0xB0111C (e.g. Ship.Inventory.Cargo.N)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxItem confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 10 children = ours); C# Item
class DeltaItemContainer : public DeltaContainer
{
public:
	DeltaItemContainer(const char *name);	// 0x6FA150  // NAME 5 thunk A [name 2]

	DeltaTemplate<int> ItemTemplateID;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> StackCount;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<MoneyType> Price;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> AveCost;	// +0x240  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Structure;	// +0x2C8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Quality;	// +0x350  // NAME 5 string: the aux tree's field name
	DeltaString InstanceInfo;	// +0x3D8  // NAME 5 string: the aux tree's field name
	DeltaString InstanceActivatedEffectInfo;	// +0x460  // NAME 5 string: the aux tree's field name
	DeltaString InstanceEquipEffectInfo;	// +0x4E8  // NAME 5 string: the aux tree's field name
	DeltaString BuilderName;	// +0x570  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01790 (e.g. Ship.Inventory.Equipped.N.Effects)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxEffect confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# ItemEffects
class DeltaItemEffectContainer : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_ITEM)
	DeltaItemEffectContainer(const char *name) :  // NAME 5 thunk A [name 2]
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
#else
	DeltaItemEffectContainer(const char *name);  // NAME 5 thunk A [name 2]
#endif

	DeltaTemplate<float> Range;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<EffectGeneratorUsageBF> Usage;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<TargetGeneratorSummaryBF> Targets;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<GameActionValidityBitFlag> Validity;	// +0x234  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01734 (e.g. Ship.Inventory.Equipped.N)
// NAME 2 net7: Net-7 AuxEquipItem confirmed by structure (C# fields differ (4 vs 14); Net-7 Construct 14 children = ours); C# EquippedItem
class DeltaEquipItemClass : public DeltaItemContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_ITEM)
	DeltaEquipItemClass(const char *name) :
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
#else
	DeltaEquipItemClass(const char *name);
#endif

	DeltaTemplate<DurationClass> ReadyTime;	// +0x5F8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> TargetRange;	// +0x688  // NAME 5 string: the aux tree's field name
	DeltaTemplate<ItemStateEnum> ItemState;	// +0x710  // NAME 5 string: the aux tree's field name
	DeltaItemEffectContainer Effects;	// +0x798  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_ITEM_H
