// Earth & Beyond client (reconstruction)
/*
**	The reputation family: Faction, Reputation (aux_roots_faction.h's classes) and their inline constructors
**	(Player.Reputation.Faction.N, Player.Reputation 0x7547C0), a plain header: an object that includes it numbers
**	the two classes' types in the order they are first instantiated here, T<float> (Faction's Reaction) before
**	T<int>, then I<Faction> (ui_scan 0x610130: the Delta templates' per-class globals, workflow.md 3.4), and no
**	other family's. The player's tree includes it at the reputation constructor's place (aux_roots_send.h). The
**	player root's class declarations follow for ui_scan, which reads the reputation through
**	SpaceClientClass::AuxData (its asserts fix its line count: no second include line there).
**
**	// NAME 1 [aux_faction.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_FACTION_H
#define __AUX_FACTION_H

#include "delta_numbering.h"
#include "aux_roots_faction.h"	// Faction first: T<float> before T<int> (ui_scan 0x610130)

// Player.Reputation.Faction.N
inline DeltaFaction::DeltaFaction(const char *name) :	// NAME 5 thunk C [name 2]
	DeltaContainer(name),
	Name("Name", ""),
	Reaction("Reaction"),
	Order("Order")
{
	Add_Child(&Name);
	Add_Child(&Reaction);
	Add_Child(&Order);
}

// Player.Reputation (out of its class: sclient's COMDAT order, 0x7547C0)
inline
DeltaReputationContainer::DeltaReputationContainer(const char *name) :	// NAME 2 net7 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	Faction("Faction", 32),
	Affiliation("Affiliation", "")
{
	Add_Child(&Faction);
	Add_Child(&Affiliation);
}

#include "aux_roots_player.h"

#endif //__AUX_FACTION_H  // PLACEMENT: provisional (D137): D307, no path string pins it
