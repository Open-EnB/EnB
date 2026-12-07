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

#include "auxdata.h"	// a root: AuxDataClass
#include "aux_roots_skill.h"
#include "aux_roots_item.h"

#include "aux_roots_mission.h"

















































#include "aux_roots_faction.h"

#include "aux_roots_group.h"
































// vtable 0xB03360, constructor 0x752510
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Player", Westwood XxxClass (D24); structure = Net-7 AuxPlayerIndex / C# PilotData (C# fields = ours (same names, same order); Net-7 Construct 18 children = ours)
class PlayerAuxDataClass : public UnknownSendRootClass
{
public:
	PlayerAuxDataClass();

	DeltaMoney Money;	// +0xB0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> XPDebt;	// +0x140  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> SecureInventory;	// +0x1C8  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> VendorInventory;	// +0x264  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> RewardInventory;	// +0x300  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaItemContainer> OverflowInventory;	// +0x39C  // NAME 5 string: the aux tree's field name
	DeltaRPGContainer RPGInfo;	// +0x438  // NAME 5 string: the aux tree's field name
	DeltaString CommunityEventFlags;	// +0xD90  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> MusicID;	// +0xE18  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaMission> Missions;	// +0xEA0  // NAME 5 string: the aux tree's field name
	DeltaReputationContainer Reputation;	// +0xF3C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> PIPAvatarID;	// +0x10FC  // NAME 5 string: the aux tree's field name
	DeltaString RegistrationStarbase;	// +0x1184  // NAME 5 string: the aux tree's field name
	DeltaString RegistrationStarbaseSector;	// +0x120C  // NAME 5 string: the aux tree's field name
	DeltaString SectorName;	// +0x1294  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> SectorNum;	// +0x131C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ClientSendUITriggers;	// +0x13A4  // NAME 5 string: the aux tree's field name
	DeltaGroupContainer GroupInfo;	// +0x142C  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_PLAYER_H  // PLACEMENT: provisional (D137): D307, no path string pins it
