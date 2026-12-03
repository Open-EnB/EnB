// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The player's tree after the skill's: MissionStage, Mission, Faction, Reputation, the group's, Player.
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_player.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_PLAYER_H
#define __AUX_ROOTS_PLAYER_H

#include "aux_roots_skill.h"
#include "aux_roots_item.h"

#include "aux_roots_mission.h"

















































// vtable 0xB03B14 (e.g. Player.Reputation.Faction.N)
// NAME 5: thunk order C, binary.md 5.11; before the rename NAME 4: Net-7 AuxFaction confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 3 children = ours); C# FactionStanding
class DeltaFaction : public DeltaContainer
{
public:
#if defined(AUX_CTORS_FACTION)
	DeltaFaction(const char *name) :	// NAME 5 thunk C [name 2]
		DeltaContainer(name),
		Name("Name", ""),
		Reaction("Reaction"),
		Order("Order")
	{
		Add(&Name);
		Add(&Reaction);
		Add(&Order);
	}
#else
	DeltaFaction(const char *name);	// NAME 5 thunk C [name 2]
#endif

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<float> Reaction;	// +0x124
	DeltaTemplateClass<int> Order;	// +0x1AC
};

// vtable 0xB033BC (e.g. Player.Reputation)
// NAME 2 net7: Net-7 AuxReputation confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 2 children = ours); C# PilotReputation
class DeltaReputationClass : public DeltaContainer
{
public:
#if defined(AUX_CTORS_FACTION) && !defined(AUX_CTORS_PLAYER)
	DeltaReputationClass(const char *name) :
		DeltaContainer(name),
		Faction("Faction", 32),
		Affiliation("Affiliation", "")
	{
		Add(&Faction);
		Add(&Affiliation);
	}
#else
	DeltaReputationClass(const char *name);
#endif

	DeltaItemArrayClass<DeltaFaction> Faction;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString Affiliation;	// +0x138  // NAME 5 string: the aux tree's field name
};

#include "aux_roots_group.h"
































// vtable 0xB03360, constructor 0x752510
// NAME 2 d24: the client's root string "Player", Westwood XxxClass (D24); structure = Net-7 AuxPlayerIndex / C# PilotData (C# fields = ours (same names, same order); Net-7 Construct 18 children = ours)
class DeltaPlayerClass : public UnknownSendRootClass
{
public:
	DeltaPlayerClass();

	DeltaTemplateClass<MoneyType> Money;	// +0xB0  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> XPDebt;	// +0x140
	DeltaItemArrayClass<DeltaItemClass> SecureInventory;	// +0x1C8
	DeltaItemArrayClass<DeltaItemClass> VendorInventory;	// +0x264
	DeltaItemArrayClass<DeltaItemClass> RewardInventory;	// +0x300
	DeltaItemArrayClass<DeltaItemClass> OverflowInventory;	// +0x39C
	DeltaRPGInfoClass RPGInfo;	// +0x438
	DeltaString CommunityEventFlags;	// +0xD90  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> MusicID;	// +0xE18
	DeltaItemArrayClass<DeltaMission> Missions;	// +0xEA0  // NAME 5 string: the aux tree's field name
	DeltaReputationClass Reputation;	// +0xF3C
	DeltaTemplateClass<int> PIPAvatarID;	// +0x10FC
	DeltaString RegistrationStarbase;	// +0x1184  // NAME 5 string: the aux tree's field name
	DeltaString RegistrationStarbaseSector;	// +0x120C  // NAME 5 string: the aux tree's field name
	DeltaString SectorName;	// +0x1294  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> SectorNum;	// +0x131C
	DeltaTemplateClass<int> ClientSendUITriggers;	// +0x13A4
	DeltaGroupInfoClass GroupInfo;	// +0x142C
};

#endif //__AUX_ROOTS_PLAYER_H
