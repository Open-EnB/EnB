// Earth & Beyond client (reconstruction)
/*
**	The Ship root (vtable 0xB0094C, constructor 0x6F66E0) with the families it holds, a plain header: Stats (its
**	own: class and constructor), the lego family, the ship inventory, the shake, the buff classes, then the root's
**	class and constructor (aux_ship.h adds the item family's constructors and the buff element's). The order is co.obj's COMDAT order
**	(0x6F8660-0x6F8CA0: T<int>'s destructor, then the ??_G / ~ of Stats, Lego, ShipInv, Shake, T<bool>'s destructor,
**	the narrow Add, Ship's ??_G; the item constructor 0x6FA150 later) and the numbering of the objects that include
**	it: T<float> first (delta_interpolator.h; ship_stats_display 0x6A3C30 / 0x6A3CA0), I<Attachment> the first
**	item array (the Delta templates' per-class globals, workflow.md 3.4). Each constructor stands with its class
**	(measured: only the constructors' order and the item classes before Stats's constructor are pinned).
**
**	// NAME 1 [aux_roots_ship.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_SHIP_H
#define __AUX_ROOTS_SHIP_H

#include "delta_numbering.h"
#include <stdio.h>
#include <string.h>
#include "auxdata.h"
#include "delta_template.h"
#include "delta_string.h"
#include "delta_interpolator.h"
#include "delta_array.h"
#include "delta_item_array.h"
#include "..\money.h"
#include "..\strconv_lib.h"
#include "..\g_assert.h"

// The money field is delta_money.h's specialisation: every member out of line in delta_money.cpp
// (the constructor 0x4A7080 and destructor 0x4A7100 are called, the destructor under an EH state
// as one that can throw: Player's destructor 0x7551D0, the Item destructors 0x6FA4C0 / 0x702750)
#include "delta_money.h"


#include "aux_roots_types.h"
#include "aux_roots_item.h"
#include "aux_roots_lego.h"	// Attachment's constructor (T<int> members) before Stats's

// vtable 0xB00AB0 (e.g. Ship.BaseStats)
  // NAME 5 thunk confirmed: before the rename NAME 4: Net-7 AuxStats confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 15 children = ours); C# ShipStats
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
	Add_Child(&Defense);
	Add_Child(&MissileDefense);
	Add_Child(&Speed);
	Add_Child(&WarpSpeed);
	Add_Child(&WarpPowerLevel);
	Add_Child(&TurnRate);
	Add_Child(&ScanRange);
	Add_Child(&Visibility);
	Add_Child(&ResistImpact);
	Add_Child(&ResistExplosive);
	Add_Child(&ResistPlasma);
	Add_Child(&ResistEnergy);
	Add_Child(&ResistEMP);
	Add_Child(&ResistChemical);
	Add_Child(&ResistPsionic);
}

#include "aux_lego.h"
#include "aux_shipinv.h"
#include "aux_shake.h"
#include "aux_roots_buff.h"

// vtable 0xB0094C, constructor 0x6F66E0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Ship", Westwood XxxClass (D24); structure = Net-7 AuxShipIndex / C# ShipObject (C# fields = ours (same names, same order); Net-7 Construct 58 children = ours)
class ShipAuxDataClass : public AuxDataClass
{
public:
	enum {
		NUM_DAMAGE_QUADRANTS = 4,	// NAME 2 builder: VisibleQuadrantDamagePercent in Ship and Hulk
		NUM_DAMAGE_SPOTS = 15,		// NAME 2 builder: DamageSpot and the first decal pool
		NUM_DAMAGE_LINES = 10,		// NAME 2 builder: DamageLine and the second pool
		NUM_DAMAGE_BLOTCHES = 5		// NAME 2 builder: DamageBlotch and the third pool
	};

	ShipAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]
	void Add_Child(DeltaItem *child) { DeltaContainer::Add_Child(child); }  // NAME 2 builder [child 2]
	void Add_Child(int narrow, DeltaItem *child)	// 0x6F8C70: narrow sets the mask to 0xCF  // NAME 2 builder [narrow 2, child 2]
	{
		DeltaContainer::Add_Child(child); child->DeltaItem::As_Item();	// device (D302): dead-read x1, holds 0x6F66E0 (Ship inlines four narrow Adds, Name-Rank, and calls the rest, D272)
		if (narrow == 1) {
			child->EncoderMask = 0xCF;
		}
	}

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
	DeltaShipInvClass Inventory;	// +0x1990  // NAME 5 string: the aux tree's field name
	DeltaMoney TradeMoney;	// +0x2090  // NAME 5 string: the aux tree's field name
	DeltaArray<float> VisibleQuadrantDamagePercent;	// +0x2120  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageSpot;	// +0x21BC  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageLine;	// +0x2258  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageBlotch;	// +0x22F4  // NAME 5 string: the aux tree's field name
	int Unknown2390;	// +0x2390  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown2394;	// +0x2394  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown2398;	// +0x2398  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaLegoClass Legos;	// +0x239C  // NAME 5 string: the aux tree's field name
	DeltaBuffsClass BuffArray;	// +0x255C  // NAME 5 string: the aux tree's field name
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
	VisibleQuadrantDamagePercent("VisibleQuadrantDamagePercent", NUM_DAMAGE_QUADRANTS, 1.0f),
	DamageSpot("DamageSpot", NUM_DAMAGE_SPOTS),
	DamageLine("DamageLine", NUM_DAMAGE_LINES),
	DamageBlotch("DamageBlotch", NUM_DAMAGE_BLOTCHES),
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
	GuildRank("GuildRank", GUILD_RANK_NONE),
	GuildRankName("GuildRankName", ""),
	SameGuildTagColor("SameGuildTagColor"),
	OtherGuildTagColor("OtherGuildTagColor"),
	InterruptibleAbilityName("InterruptibleAbilityName", ""),
	InterruptState("InterruptState"),
	InterruptibleActivationTime("InterruptibleActivationTime", 0),
	InterruptProgress("InterruptProgress"),
	FactionIdentifier("FactionIdentifier", "")
{
	Add_Child(0, &Name);
	Add_Child(1, &Owner);
	Add_Child(1, &Title);
	Add_Child(1, &Rank);
	Add_Child(1, &EnergyPercent);
	Add_Child(1, &MaxEnergyPower);
	Add_Child(1, &ShieldPercent);
	Add_Child(1, &MaxShieldPower);
	Add_Child(1, &HullPoints);
	Add_Child(1, &MaxHullPoints);
	Add_Child(1, &MaxTiltRate);
	Add_Child(1, &MaxTurnRate);
	Add_Child(1, &MaxTiltAngle);
	Add_Child(1, &MaxSpeed);
	Add_Child(1, &MinSpeed);
	Add_Child(1, &Acceleration);
	Add_Child(1, &LockSpeed);
	Add_Child(1, &LockOrient);
	Add_Child(0, &AutoLevel);
	Add_Child(1, &IsCloaked);
	Add_Child(1, &IsCountermeasureActive);
	Add_Child(1, &IsIncapacitated);
	Add_Child(1, &IsOrganic);
	Add_Child(1, &IsInPVP);
	Add_Child(1, &IsAutoFollowing);
	Add_Child(1, &IsRescueBeaconActive);
	Add_Child(1, &CombatLevel);
	Add_Child(1, &TargetGameID);
	Add_Child(1, &TargetThreat);
	Add_Child(1, &TargetThreatSound);
	Add_Child(1, &TargetThreatLevel);
	Add_Child(1, &PrivateWarpState);
	Add_Child(1, &GlobalWarpState);
	Add_Child(1, &WarpAvailable);
	Add_Child(1, &WarpTriggerTime);
	Add_Child(1, &Shake);
	Add_Child(1, &Inventory);
	Add_Child(0, &VisibleQuadrantDamagePercent);
	Add_Child(0, &DamageSpot);
	Add_Child(0, &DamageLine);
	Add_Child(0, &DamageBlotch);
	Add_Child(1, &Legos);
	Add_Child(1, &BuffArray);
	Add_Child(1, &TradeMoney);
	Add_Child(1, &BaseStats);
	Add_Child(1, &CurrentStats);
	Add_Child(1, &EngineThrustState);
	Add_Child(1, &EngineTrailType);
	Add_Child(1, &GuildName);
	Add_Child(1, &GuildRank);
	Add_Child(1, &GuildRankName);
	Add_Child(1, &SameGuildTagColor);
	Add_Child(1, &OtherGuildTagColor);
	Add_Child(1, &InterruptibleAbilityName);
	Add_Child(1, &InterruptState);
	Add_Child(1, &InterruptibleActivationTime);
	Add_Child(1, &InterruptProgress);
	Add_Child(1, &FactionIdentifier);
	DeltaContainer::Initialize();
}

#endif //__AUX_ROOTS_SHIP_H  // PLACEMENT: provisional (D137): D307, no path string pins it
