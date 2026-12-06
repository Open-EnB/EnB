// Earth & Beyond client (reconstruction)
// The reputation classes (Player.Reputation and its factions): the declarations alone, for the player root's class
// (aux_roots_player.h). Their constructors are aux_faction.h's. Functional (D42).
// NAME 1 [aux_roots_faction.h]: provisional file name, D137 (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_FACTION_H
#define __AUX_ROOTS_FACTION_H

#include "aux_roots_types.h"

// vtable 0xB03B14 (e.g. Player.Reputation.Faction.N)
// NAME 5: thunk order C, binary.md 5.11; before the rename NAME 4: Net-7 AuxFaction confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 3 children = ours); C# FactionStanding
class DeltaFaction : public DeltaContainer
{
public:
	DeltaFaction(const char *name);	// NAME 5 thunk C [name 2]

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Reaction;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Order;	// +0x1AC  // NAME 5 string: the aux tree's field name
};

// vtable 0xB033BC (e.g. Player.Reputation)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxReputation confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 2 children = ours); C# PilotReputation
class DeltaReputationContainer : public DeltaContainer
{
public:
	DeltaReputationContainer(const char *name);

	DeltaItemArrayClass<DeltaFaction> Faction;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString Affiliation;	// +0x138  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_FACTION_H  // PLACEMENT: provisional (D137): D307, no path string pins it
