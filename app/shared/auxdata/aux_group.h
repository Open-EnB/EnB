// Earth & Beyond client (reconstruction)
/*
**	The group family: GroupMember, GroupInfo and their constructors (0x754DB0, 0x7548D0), a plain header as the
**	client's objects show theirs was: an object that includes it numbers the group's types at start-up, in the order
**	the classes are first instantiated here, T<int>, T<FormationState>, T<bool>, I<GroupMember> (ui_group 0x598D00,
**	gd_starmap 0x7B4E60, target_find 0x7C4DB0, co_player_relationship 0x70D830, ui_starbase 0x644BE0, starmap_pip
**	0x7C3150: the Delta templates' per-class globals, workflow.md 3.4), and nothing else: it holds no other family.
**	An object that numbers other families too includes this header where the client's numbering puts the group's
**	(radar_system: first; the player's tree: before the Player root's constructor, aux_roots_send.h).
**
**	// NAME 1 [aux_group.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_GROUP_H
#define __AUX_GROUP_H

#include "delta_numbering.h"
#include "aux_roots_group.h"

// Player.GroupInfo.Members.N (0x754DB0)
inline
DeltaGroupMember::DeltaGroupMember(const char *name) :
	DeltaContainer(name),
	Name("Name", ""),
	GameID("GameID"),
	Formation("Formation"),
	Position("Position", -1)
{
	Add_Child(&Name);
	Add_Child(&GameID);
	Add_Child(&Formation);
	Add_Child(&Position);
}

// Player.GroupInfo (0x7548D0)
inline
DeltaGroupContainer::DeltaGroupContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	IsGroupLeader("IsGroupLeader"),
	LookingForGroup("LookingForGroup", true),
	AllowGroupInvite("AllowGroupInvite", true),
	ShowNonCombatActivities("ShowNonCombatActivities", true),
	ForceAutoSplit("ForceAutoSplit", true),
	RestrictedLootingRights("RestrictedLootingRights", true),
	AutoReleaseLootingRestrictions("AutoReleaseLootingRestrictions", true),
	FormationName("FormationName", ""),
	Formation("Formation"),
	Position("Position", -1),
	Members("Members", 5)
{
	Add_Child(&IsGroupLeader);
	Add_Child(&LookingForGroup);
	Add_Child(&AllowGroupInvite);
	Add_Child(&ShowNonCombatActivities);
	Add_Child(&ForceAutoSplit);
	Add_Child(&RestrictedLootingRights);
	Add_Child(&AutoReleaseLootingRestrictions);
	Add_Child(&FormationName);
	Add_Child(&Formation);
	Add_Child(&Position);
	Add_Child(&Members);
}

#endif //__AUX_GROUP_H  // PLACEMENT: provisional (D137): D307, no path string pins it
