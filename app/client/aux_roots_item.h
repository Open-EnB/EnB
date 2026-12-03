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
// NAME 2 net7: Net-7 AuxItem confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 10 children = ours); C# Item
class DeltaItemClass : public DeltaContainer
{
public:
	DeltaItemClass(const char *name);	// 0x6FA150

	DeltaTemplateClass<int> ItemTemplateID;	// +0x9C
	DeltaTemplateClass<int> StackCount;	// +0x124
	DeltaTemplateClass<MoneyType> Price;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<float> AveCost;	// +0x240
	DeltaTemplateClass<float> Structure;	// +0x2C8
	DeltaTemplateClass<float> Quality;	// +0x350
	DeltaString InstanceInfo;	// +0x3D8  // NAME 5 string: the aux tree's field name
	DeltaString InstanceActivatedEffectInfo;	// +0x460  // NAME 5 string: the aux tree's field name
	DeltaString InstanceEquipEffectInfo;	// +0x4E8  // NAME 5 string: the aux tree's field name
	DeltaString BuilderName;	// +0x570  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01790 (e.g. Ship.Inventory.Equipped.N.Effects)
// NAME 2 net7: Net-7 AuxEffect confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# ItemEffects
class DeltaEffectClass : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_ITEM)
	DeltaEffectClass(const char *name) :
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
	DeltaEffectClass(const char *name);
#endif

	DeltaTemplateClass<float> Range;	// +0x9C
	DeltaTemplateClass<EffectGeneratorUsageBF> Usage;	// +0x124
	DeltaTemplateClass<TargetGeneratorSummaryBF> Targets;	// +0x1AC
	DeltaTemplateClass<GameActionValidityBitFlag> Validity;	// +0x234
};

// vtable 0xB01734 (e.g. Ship.Inventory.Equipped.N)
// NAME 2 net7: Net-7 AuxEquipItem confirmed by structure (C# fields differ (4 vs 14); Net-7 Construct 14 children = ours); C# EquippedItem
class DeltaEquipItemClass : public DeltaItemClass
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_ITEM)
	DeltaEquipItemClass(const char *name) :
		DeltaItemClass(name),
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

	DeltaTemplateClass<DurationClass> ReadyTime;	// +0x5F8
	DeltaTemplateClass<float> TargetRange;	// +0x688
	DeltaTemplateClass<ItemStateEnum> ItemState;	// +0x710
	DeltaEffectClass Effects;	// +0x798
};

#endif //__AUX_ROOTS_ITEM_H
