// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The group's constructors (Player's tree: GroupInfo 0x7548D0, GroupMember 0x754DB0), behind the group family's
// gate only: aux_roots_group.h includes them, or aux_roots_send.h in their place in Player's tree (auxroots.py
// GROUP_VTS). Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_group_ctors.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_GROUP_CTORS_H
#define __AUX_GROUP_CTORS_H

#include "aux_roots_group.h"

#if defined(AUX_CTORS_GROUP)
// Player.GroupInfo.Members.N (0x754DB0)
inline
DeltaGroupMember::DeltaGroupMember(const char *name) :
	DeltaContainer(name),
	Name("Name", ""),
	GameID("GameID"),
	Formation("Formation"),
	Position("Position", -1)
{
	Add(&Name);
	Add(&GameID);
	Add(&Formation);
	Add(&Position);
}
#endif

#if defined(AUX_CTORS_GROUP)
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
	Add(&IsGroupLeader);
	Add(&LookingForGroup);
	Add(&AllowGroupInvite);
	Add(&ShowNonCombatActivities);
	Add(&ForceAutoSplit);
	Add(&RestrictedLootingRights);
	Add(&AutoReleaseLootingRestrictions);
	Add(&FormationName);
	Add(&Formation);
	Add(&Position);
	Add(&Members);
}
#endif

#endif //__AUX_GROUP_CTORS_H
