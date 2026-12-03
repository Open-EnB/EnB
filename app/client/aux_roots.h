// Earth & Beyond client (reconstruction)
/*
**	Hand-maintained; tools/re/auxroots.py wrote it from client.exe (SHA-256 249f8524...51c4) until 2026-12-03.
**	Original location: the roots' constructors are in app\client\co.cpp (0x6F6000-0x6FBEF0) and,
**	for Player, an unattributed object (0x751BE0-0x75A4E0); the nested classes' out-of-line
**	constructors in the objects after them (0x7008B0-0x70A010, 0x75xxxx). File name PROVISIONAL.
**
**	// NAME 1 [aux_roots.h]: provisional file name (the client's code is in co.cpp and an unattributed object)
**	The aux-data root classes (M1.3, D43): one class per compound vtable, fields in the client's
**	order. Functional (D42): a function not byte-exact is marked on its own address line.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_H
#define __AUX_ROOTS_H

#include <stdio.h>
#include <string.h>
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_template.h"
#include "..\shared\auxdata\delta_string.h"
#include "..\shared\auxdata\delta_interpolator.h"
#include "..\shared\auxdata\delta_array.h"
#include "..\shared\auxdata\delta_item_array.h"
#include "..\shared\money.h"
#include "..\shared\strconv_lib.h"
#include "..\shared\g_assert.h"

// The money field is delta_money.h's specialisation: every member out of line in delta_money.cpp
// (the constructor 0x4A7080 and destructor 0x4A7100 are called, the destructor under an EH state
// as one that can throw: Player's destructor 0x7551D0, the Item destructors 0x6FA4C0 / 0x702750)
#include "..\shared\auxdata\delta_money.h"


#include "aux_roots_types.h"
















































































































// ------------------------------------------------------------------------- the compounds

// vtable 0xB00CD8 (e.g. Ship.Shake)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxShake confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# ShipShake
class DeltaShakeContainer : public DeltaContainer
{
public:
	DeltaShakeContainer(const char *name);

	int Unknown9C;	// +0x9C  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaTemplate<float> ForceX;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ForceY;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ForceZ;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Damage;	// +0x238  // NAME 5 string: the aux tree's field name
};

#include "aux_roots_item.h"










































































#include "aux_roots_lego.h"



















#include "aux_roots_shipinv.h"






































// vtable 0xB00AB0 (e.g. Ship.BaseStats)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxStats confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 15 children = ours); C# ShipStats
class DeltaStatsContainer : public DeltaContainer
{
public:
	DeltaStatsContainer(const char *name);	// NAME 5 thunk A [name 2]

	DeltaTemplate<int> Defense;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> MissileDefense;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Speed;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> WarpSpeed;	// +0x234  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> WarpPowerLevel;	// +0x2BC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TurnRate;	// +0x344  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ScanRange;	// +0x3CC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Visibility;	// +0x454  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistImpact;	// +0x4DC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistExplosive;	// +0x564  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistPlasma;	// +0x5EC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistEnergy;	// +0x674  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistEMP;	// +0x6FC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistChemical;	// +0x784  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ResistPsionic;	// +0x80C  // NAME 5 string: the aux tree's field name
};

// Ship's member compounds' constructors, out of their classes in the client's order of their ??_G / ~ (auxroots.py's MEMBER_OOC)
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SHIP)
inline DeltaStatsContainer::DeltaStatsContainer(const char *name) :
	DeltaContainer(name),
	Defense("Defense"),
	MissileDefense("MissileDefense"),
	Speed("Speed"),
	WarpSpeed("WarpSpeed"),
	WarpPowerLevel("WarpPowerLevel"),
	TurnRate("TurnRate"),
	ScanRange("ScanRange"),
	Visibility("Visibility"),
	ResistImpact("ResistImpact"),
	ResistExplosive("ResistExplosive"),
	ResistPlasma("ResistPlasma"),
	ResistEnergy("ResistEnergy"),
	ResistEMP("ResistEMP"),
	ResistChemical("ResistChemical"),
	ResistPsionic("ResistPsionic")
{
	Add(&Defense);
	Add(&MissileDefense);
	Add(&Speed);
	Add(&WarpSpeed);
	Add(&WarpPowerLevel);
	Add(&TurnRate);
	Add(&ScanRange);
	Add(&Visibility);
	Add(&ResistImpact);
	Add(&ResistExplosive);
	Add(&ResistPlasma);
	Add(&ResistEnergy);
	Add(&ResistEMP);
	Add(&ResistChemical);
	Add(&ResistPsionic);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_LEGO)
inline DeltaLegoClass::DeltaLegoClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	Scale("Scale", 1.0f),
	Attachments("Attachments", 18)
{
	Add(&Scale);
	Add(&Attachments);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SHIPINV)
inline DeltaShipInvClass::DeltaShipInvClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	CargoSpace("CargoSpace"),
	EquipMountModel("EquipMountModel", ""),
	Mounts("Mounts", 20),
	MountBoneNames("MountBoneNames", 20),
	FutureWeapons("FutureWeapons"),
	FutureDevices("FutureDevices"),
	Cargo("Cargo", 40),
	Equipped("Equipped", 20),
	Ammo("Ammo", 20),
	Hull("Hull", 1),
	PlayerTrade("PlayerTrade", 6)
{
	Add(&CargoSpace);
	Add(&EquipMountModel);
	Add(&Mounts);
	Add(&MountBoneNames);
	Add(&FutureWeapons);
	Add(&FutureDevices);
	Add(&Cargo);
	Add(&Equipped);
	Add(&Ammo);
	Add(&Hull);
	Add(&PlayerTrade);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SHIP) || defined(AUX_CTORS_SHAKE)
inline DeltaShakeContainer::DeltaShakeContainer(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	Unknown9C(0),
	ForceX("ForceX"),
	ForceY("ForceY"),
	ForceZ("ForceZ"),
	Damage("Damage")
{
	Add(&ForceX);
	Add(&ForceY);
	Add(&ForceZ);
	Add(&Damage);
}
#endif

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

// vtable 0xB01EBC: DeltaDerivedItemArrayClass<DeltaBuffElementContainer> on DeltaItemArrayClass<DeltaBuffElementContainer> (vtable 0xB01F18) with a vtable and per-class global of its own (e.g. Ship.BuffArray.N.Elements): the client builds the base, then stores the two
// NAME 2 net7: Net-7 AuxElements at the same place in the tree, its child count differs (Net-7 Construct 4 children != ours 5)
typedef DeltaDerivedItemArrayClass<DeltaBuffElementContainer> DeltaElementsClass;














// vtable 0xB01E60 (e.g. Ship.BuffArray.N)
// NAME 2 net7: Net-7 AuxBuff confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 5 children = ours); C# Buff
class DeltaBuffClass : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_BUFF)
	DeltaBuffClass(const char *name) :
		DeltaContainer(name),
		BuffType("BuffType", ""),
		ScrubTypeName("ScrubTypeName", ""),
		IsPermanent("IsPermanent"),
		BuffRemovalTime("BuffRemovalTime", DurationClass(0)),
		Elements("Elements", 5)
	{
		Add(&BuffType);
		Add(&ScrubTypeName);
		Add(&IsPermanent);
		Add(&BuffRemovalTime);
		Add(&Elements);
	}
#else
	DeltaBuffClass(const char *name);
#endif

	DeltaString BuffType;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString ScrubTypeName;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsPermanent;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> BuffRemovalTime;	// +0x238  // NAME 5 string: the aux tree's field name
	DeltaElementsClass Elements;	// +0x2C8
};

// vtable 0xB00B0C: DeltaDerivedItemArrayClass<DeltaBuffClass> on DeltaItemArrayClass<DeltaBuffClass> (vtable 0xB01A98, constructor 0x707040) with a vtable and per-class global of its own (e.g. Ship.BuffArray): the client builds the base, then stores the two
// NAME 2 net7: Net-7 AuxBuffs at the same place in the tree, its child count differs (Net-7 Construct 16 children != ours 15)
typedef DeltaDerivedItemArrayClass<DeltaBuffClass> DeltaBuffsClass;















// vtable 0xB0094C, constructor 0x6F66E0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Ship", Westwood XxxClass (D24); structure = Net-7 AuxShipIndex / C# ShipObject (C# fields = ours (same names, same order); Net-7 Construct 58 children = ours)
class ShipAuxDataClass : public AuxDataClass
{
public:
	ShipAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]
	void Add(DeltaItem *child) { DeltaContainer::Add(child); }  // NAME 2 builder [child 2]
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SHIP)
	void Add(int narrow, DeltaItem *child)	// 0x6F8C70: narrow sets the mask to 0xCF  // NAME 2 builder [narrow 2, child 2]
	{
		DeltaContainer::Add(child); child->DeltaItem::As_Delta();	// device (D302): dead-read x1, holds 0x6F66E0 (Ship inlines four narrow Adds, Name-Rank, and calls the rest, D272)
		if (narrow == 1) {
			child->EncoderMask = 0xCF;
		}
	}
#else
	void Add(int narrow, DeltaItem *child);	// 0x6F8C70: narrow sets the mask to 0xCF  // NAME 2 builder [narrow 2, child 2]
#endif

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaString Owner;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaString Title;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaString Rank;	// +0x238  // NAME 5 string: the aux tree's field name
	DeltaInterpolator EnergyPercent;	// +0x2C0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxEnergyPower;	// +0x510  // NAME 5 string: the aux tree's field name
	DeltaInterpolator ShieldPercent;	// +0x598  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxShieldPower;	// +0x7E8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> HullPoints;	// +0x870  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxHullPoints;	// +0x8F8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxTiltRate;	// +0x980  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxTurnRate;	// +0xA08  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxTiltAngle;	// +0xA90  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaxSpeed;	// +0xB18  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MinSpeed;	// +0xBA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Acceleration;	// +0xC28  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> LockSpeed;	// +0xCB0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> LockOrient;	// +0xD38  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> AutoLevel;	// +0xDC0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsCloaked;	// +0xE48  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsCountermeasureActive;	// +0xED0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsIncapacitated;	// +0xF58  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsOrganic;	// +0xFE0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsInPVP;	// +0x1068  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsAutoFollowing;	// +0x10F0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsRescueBeaconActive;	// +0x1178  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> CombatLevel;	// +0x1200  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TargetGameID;	// +0x1288  // NAME 5 string: the aux tree's field name
	DeltaString TargetThreat;	// +0x1310  // NAME 5 string: the aux tree's field name
	DeltaString TargetThreatSound;	// +0x1398  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TargetThreatLevel;	// +0x1420  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> PrivateWarpState;	// +0x14A8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> GlobalWarpState;	// +0x1530  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> WarpAvailable;	// +0x15B8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> WarpTriggerTime;	// +0x1640  // NAME 5 string: the aux tree's field name
	DeltaShakeContainer Shake;	// +0x16D0  // NAME 5 string: the aux tree's field name
	DeltaShipInvClass Inventory;	// +0x1990
	DeltaTemplate<MoneyType> TradeMoney;	// +0x2090  // NAME 5 string: the aux tree's field name
	DeltaArray<float> VisibleQuadrantDamagePercent;	// +0x2120  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageSpot;	// +0x21BC  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageLine;	// +0x2258  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageBlotch;	// +0x22F4  // NAME 5 string: the aux tree's field name
	int Unknown2390;	// +0x2390  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown2394;	// +0x2394  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown2398;	// +0x2398  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaLegoClass Legos;	// +0x239C
	DeltaBuffsClass BuffArray;	// +0x255C
	DeltaStatsContainer BaseStats;	// +0x25F8  // NAME 5 string: the aux tree's field name
	DeltaStatsContainer CurrentStats;	// +0x2E8C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> EngineThrustState;	// +0x3720  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> EngineTrailType;	// +0x37A8  // NAME 5 string: the aux tree's field name
	DeltaString GuildName;	// +0x3830  // NAME 5 string: the aux tree's field name
	DeltaTemplate<GuildRankType> GuildRank;	// +0x38B8  // NAME 5 string: the aux tree's field name
	DeltaString GuildRankName;	// +0x3940  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> SameGuildTagColor;	// +0x39C8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> OtherGuildTagColor;	// +0x3A58  // NAME 5 string: the aux tree's field name
	DeltaString InterruptibleAbilityName;	// +0x3AE8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<InterruptStateType> InterruptState;	// +0x3B70  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> InterruptibleActivationTime;	// +0x3BF8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> InterruptProgress;	// +0x3C88  // NAME 5 string: the aux tree's field name
	DeltaString FactionIdentifier;	// +0x3D10  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01610, constructor 0x6FBDA0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Component", Westwood XxxClass (D24); structure = C# ComponentObject (C# fields = ours (same names, same order))
class ComponentAuxDataClass : public AuxDataClass
{
public:
	ComponentAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00FB0, constructor 0x6F9870
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Light", Westwood XxxClass (D24); structure = C# LightObject (C# fields = ours (same names, same order))
class LightAuxDataClass : public AuxDataClass
{
public:
	LightAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Intensity;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> DiffuseRGB;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> SpecularRGB;	// +0x240  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> AmbientRGB;	// +0x2D0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<WW3DLightAttenuationType> Attenuation;	// +0x360  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> AttenuationFactors;	// +0x3E8  // NAME 5 string: the aux tree's field name
};

#include "aux_roots_decoration.h"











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

#include "aux_roots_manu.h"






































































































#include "aux_roots_skill.h"
























































#include "aux_roots_player.h"




























































































































































// ------------------------------------------------------------------------- the factory

// The factory 0x6F6000 is ClientObjectClass's member (co.h; `ret 8`, called with the object in ecx)
// though it uses nothing of the object; co.cpp defines it (with the roots' constructors).

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SHIP)
// Ship (0x6F66E0)
inline ShipAuxDataClass::ShipAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Ship"),
	Name("Name", "Default"),
	Owner("Owner", "Default"),
	Title("Title", ""),
	Rank("Rank", ""),
	EnergyPercent("EnergyPercent"),
	MaxEnergyPower("MaxEnergyPower"),
	ShieldPercent("ShieldPercent"),
	MaxShieldPower("MaxShieldPower"),
	HullPoints("HullPoints"),
	MaxHullPoints("MaxHullPoints"),
	MaxTiltRate("MaxTiltRate"),
	MaxTurnRate("MaxTurnRate"),
	MaxTiltAngle("MaxTiltAngle"),
	MaxSpeed("MaxSpeed"),
	MinSpeed("MinSpeed"),
	Acceleration("Acceleration"),
	LockSpeed("LockSpeed"),
	LockOrient("LockOrient"),
	AutoLevel("AutoLevel"),
	IsCloaked("IsCloaked"),
	IsCountermeasureActive("IsCountermeasureActive"),
	IsIncapacitated("IsIncapacitated"),
	IsOrganic("IsOrganic"),
	IsInPVP("IsInPVP"),
	IsAutoFollowing("IsAutoFollowing"),
	IsRescueBeaconActive("IsRescueBeaconActive"),
	CombatLevel("CombatLevel"),
	TargetGameID("TargetGameID"),
	TargetThreat("TargetThreat", ""),
	TargetThreatSound("TargetThreatSound", ""),
	TargetThreatLevel("TargetThreatLevel", -1),
	PrivateWarpState("PrivateWarpState"),
	GlobalWarpState("GlobalWarpState"),
	WarpAvailable("WarpAvailable"),
	WarpTriggerTime("WarpTriggerTime", 0),
	Shake("Shake"),
	Inventory("Inventory"),
	TradeMoney("TradeMoney", MoneyType(0)),
	VisibleQuadrantDamagePercent("VisibleQuadrantDamagePercent", 4, 1.0f),
	DamageSpot("DamageSpot", 15),
	DamageLine("DamageLine", 10),
	DamageBlotch("DamageBlotch", 5),
	Unknown2390(0),
	Unknown2394(0),
	Unknown2398(0),
	Legos("Legos"),
	BuffArray("BuffArray", 15),
	BaseStats("BaseStats"),
	CurrentStats("CurrentStats"),
	EngineThrustState("EngineThrustState"),
	EngineTrailType("EngineTrailType"),
	GuildName("GuildName", ""),
	GuildRank("GuildRank", (GuildRankType)-1),
	GuildRankName("GuildRankName", ""),
	SameGuildTagColor("SameGuildTagColor"),
	OtherGuildTagColor("OtherGuildTagColor"),
	InterruptibleAbilityName("InterruptibleAbilityName", ""),
	InterruptState("InterruptState"),
	InterruptibleActivationTime("InterruptibleActivationTime", 0),
	InterruptProgress("InterruptProgress"),
	FactionIdentifier("FactionIdentifier", "")
{
	Add(0, &Name);
	Add(1, &Owner);
	Add(1, &Title);
	Add(1, &Rank);
	Add(1, &EnergyPercent);
	Add(1, &MaxEnergyPower);
	Add(1, &ShieldPercent);
	Add(1, &MaxShieldPower);
	Add(1, &HullPoints);
	Add(1, &MaxHullPoints);
	Add(1, &MaxTiltRate);
	Add(1, &MaxTurnRate);
	Add(1, &MaxTiltAngle);
	Add(1, &MaxSpeed);
	Add(1, &MinSpeed);
	Add(1, &Acceleration);
	Add(1, &LockSpeed);
	Add(1, &LockOrient);
	Add(0, &AutoLevel);
	Add(1, &IsCloaked);
	Add(1, &IsCountermeasureActive);
	Add(1, &IsIncapacitated);
	Add(1, &IsOrganic);
	Add(1, &IsInPVP);
	Add(1, &IsAutoFollowing);
	Add(1, &IsRescueBeaconActive);
	Add(1, &CombatLevel);
	Add(1, &TargetGameID);
	Add(1, &TargetThreat);
	Add(1, &TargetThreatSound);
	Add(1, &TargetThreatLevel);
	Add(1, &PrivateWarpState);
	Add(1, &GlobalWarpState);
	Add(1, &WarpAvailable);
	Add(1, &WarpTriggerTime);
	Add(1, &Shake);
	Add(1, &Inventory);
	Add(0, &VisibleQuadrantDamagePercent);
	Add(0, &DamageSpot);
	Add(0, &DamageLine);
	Add(0, &DamageBlotch);
	Add(1, &Legos);
	Add(1, &BuffArray);
	Add(1, &TradeMoney);
	Add(1, &BaseStats);
	Add(1, &CurrentStats);
	Add(1, &EngineThrustState);
	Add(1, &EngineTrailType);
	Add(1, &GuildName);
	Add(1, &GuildRank);
	Add(1, &GuildRankName);
	Add(1, &SameGuildTagColor);
	Add(1, &OtherGuildTagColor);
	Add(1, &InterruptibleAbilityName);
	Add(1, &InterruptState);
	Add(1, &InterruptibleActivationTime);
	Add(1, &InterruptProgress);
	Add(1, &FactionIdentifier);
	DeltaContainer::Initialize();
}
#endif

// vtable 0xB00838
// NAME 2 d24: the client's root string "Starbase", Westwood XxxClass (D24); structure = C# StarbaseObject (C# fields = ours (same names, same order))
class DeltaStarbaseClass : public AuxDataClass
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_STARBASE)
	DeltaStarbaseClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Starbase"),
		Name("Name", "")
	{
		Add(&Name);
		DeltaContainer::Initialize();
	}
#else
	DeltaStarbaseClass(int unknown);	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
#endif

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00894
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Planet", Westwood XxxClass (D24); structure = C# PlanetObject (C# fields = ours (same names, same order))
class PlanetAuxDataClass : public AuxDataClass
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_PLANET)
	PlanetAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Planet"),
		Name("Name", "")
	{
		Add(&Name);
		DeltaContainer::Initialize();
	}
#else
	PlanetAuxDataClass(int unknown);	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
#endif

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// vtable 0xB008F0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Hulk", Westwood XxxClass (D24); structure = Net-7 AuxHulkIndex / C# HulkObject (C# fields = ours (same names, same order); Net-7 Construct 8 children = ours)
class HulkAuxDataClass : public AuxDataClass
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_HULK)
	HulkAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Hulk"),
		Name("Name", ""),
		Owner("Owner", ""),
		VisibleQuadrantDamagePercent("VisibleQuadrantDamagePercent", 4, 1.0f),
		DamageSpot("DamageSpot", 15),
		DamageLine("DamageLine", 10),
		DamageBlotch("DamageBlotch", 5),
		Unknown420(0),
		Unknown424(0),
		Unknown428(0),
		Equipped("Equipped", 20),
		Cargo("Cargo", 40)
	{
		Add(&Name);
		Add(&Owner);
		Add(&VisibleQuadrantDamagePercent);
		Add(&DamageSpot);
		Add(&DamageLine);
		Add(&DamageBlotch);
		Add(&Equipped);
		Add(&Cargo);
		Equipped.EncoderMask = 0xCF;
		Cargo.EncoderMask = 0xCF;
		DeltaContainer::Initialize();
	}
#else
	HulkAuxDataClass(int unknown);	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
#endif

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaString Owner;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaArray<float> VisibleQuadrantDamagePercent;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageSpot;	// +0x24C  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageLine;	// +0x2E8  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageBlotch;	// +0x384  // NAME 5 string: the aux tree's field name
	int Unknown420;	// +0x420  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown424;	// +0x424  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown428;	// +0x428  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaItemArrayClass<DeltaItemContainer> Equipped;	// +0x42C  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> Cargo;	// +0x4C8  // NAME 5 string: the aux tree's field name
};

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_LIGHT)
// Light (0x6F9870)
inline LightAuxDataClass::LightAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Light"),
	Name("Name", ""),
	Intensity("Intensity"),
	DiffuseRGB("DiffuseRGB"),
	SpecularRGB("SpecularRGB"),
	AmbientRGB("AmbientRGB"),
	Attenuation("Attenuation"),
	AttenuationFactors("AttenuationFactors")
{
	Add(&Name);
	Add(&Intensity);
	Add(&DiffuseRGB);
	Add(&SpecularRGB);
	Add(&AmbientRGB);
	Add(&Attenuation);
	Add(&AttenuationFactors);
	DeltaContainer::Initialize();
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_DECORATION)
// Decoration (0x6F9C30)
inline DecoAuxDataClass::DecoAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Decoration"),
	Name("Name", ""),
	AppearsInRadar("AppearsInRadar"),
	RadarRange("RadarRange")
{
	Add(&Name);
	Add(&AppearsInRadar);
	Add(&RadarRange);
	DeltaContainer::Initialize();
}
#endif

// vtable 0xB007DC
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Stargate", Westwood XxxClass (D24); structure = C# StargateObject (C# fields = ours (same names, same order))
class GateAuxDataClass : public AuxDataClass
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_STARGATE)
	GateAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Stargate"),
		Name("Name", "")
	{
		Add(&Name);
		DeltaContainer::Initialize();
	}
#else
	GateAuxDataClass(int unknown);	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
#endif

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_HARVESTABLE)
// Harvestable (0x6F9ED0)
inline HarvestableAuxDataClass::HarvestableAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Harvestable"),
	Name("Name", "Harvestable"),
	HarvestableResources("HarvestableResources", 40),
	PercentFull("PercentFull", 1.0f),
	TechLevel("TechLevel", -1)
{
	Add(&Name);
	Add(&HarvestableResources);
	Add(&PercentFull);
	Add(&TechLevel);
	DeltaContainer::Initialize();
}
#endif

#if defined(AUX_ROOTS_ALL)
#include "aux_manu.h"	// ManufacturingLab.PrimaryCategories.N (0x6FB1E0): the manufacturing family's

// ManufacturingLab.KnownFormula.N (0x6FB760)
inline
KnownFormulaData::KnownFormulaData(const char *name) :
	DeltaContainer(name),
	ItemName("ItemName", ""),
	ItemID("ItemID", -1),
	TechLevel("TechLevel")
{
	Add(&ItemName);
	Add(&ItemID);
	Add(&TechLevel);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_MANU)
// ManufacturingLab (0x6FA6F0)
inline ManufacturingLabAuxData::ManufacturingLabAuxData(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "ManufacturingLab"),
	Name("Name", "Manufacturing Lab"),
	Mode("Mode", (UnknownB013ECEnum)1),
	Validity("Validity"),
	FailureMessage("FailureMessage", ""),
	Difficulty("Difficulty", (UnknownB0133CEnum)6),
	ManufactureTarget("ManufactureTarget", 2),
	ManufactureComponents("ManufactureComponents", 6),
	ManufactureOverride("ManufactureOverride", 1),
	NegotiatedCost("NegotiatedCost", MoneyType(0)),
	BaseCost("BaseCost", MoneyType(0)),
	PrimaryCategories("PrimaryCategories", 2),
	KnownFormula("KnownFormula", 500),
	PreviousAttempts("PreviousAttempts", 15),
	CurrentItemCategory("CurrentItemCategory", (UnknownB0122CEnum)-1),
	SuccessProbability("SuccessProbability", 1.0f),
	CriticalSuccessProbability("CriticalSuccessProbability"),
	ExpectedQuality("ExpectedQuality", 1.0f),
	MinimumQuality("MinimumQuality", 1.0f),
	MaximumQuality("MaximumQuality", 1.0f),
	AdditionalIterations("AdditionalIterations"),
	TechLevelFilterBitfield("TechLevelFilterBitfield", 511)
{
	Add(&Name);
	Add(&Mode);
	Add(&Validity);
	Add(&FailureMessage);
	Add(&Difficulty);
	Add(&ManufactureTarget);
	Add(&ManufactureComponents);
	Add(&ManufactureOverride);
	Add(&NegotiatedCost);
	Add(&BaseCost);
	Add(&PrimaryCategories);
	Add(&KnownFormula);
	Add(&PreviousAttempts);
	Add(&CurrentItemCategory);
	Add(&SuccessProbability);
	Add(&CriticalSuccessProbability);
	Add(&ExpectedQuality);
	Add(&MinimumQuality);
	Add(&MaximumQuality);
	Add(&AdditionalIterations);
	Add(&TechLevelFilterBitfield);
	DeltaContainer::Initialize();
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_COMPONENT)
// Component (0x6FBDA0)
inline ComponentAuxDataClass::ComponentAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Component"),
	Name("Name", "")
{
	Add(&Name);
	DeltaContainer::Initialize();
}
#endif

#endif //__AUX_ROOTS_H
