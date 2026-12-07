// Earth & Beyond client (reconstruction)
// The group classes (Player.GroupInfo and its members): the declarations alone, for the player root's class
// (aux_roots_player.h). Their constructors are aux_group.h's, the header an object that builds or numbers a
// group includes. Functional (D42).
// NAME 1 [aux_roots_group.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_GROUP_H
#define __AUX_ROOTS_GROUP_H

#include "delta_template.h"
#include "delta_string.h"
#include "delta_item_array.h"
#include "aux_formation.h"

// vtable 0xB039C8 (e.g. Player.GroupInfo.Members.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxGroupMember confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# GroupMember
class DeltaGroupMember : public DeltaContainer
{
public:
	DeltaGroupMember(const char *name);	// 0x754DB0	// NAME 5 thunk A [name 2]

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> GameID;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<FormationState> Formation;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Position;	// +0x234  // NAME 5 string: the aux tree's field name
};

// vtable 0xB038B8 (e.g. Player.GroupInfo)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxGroupInfo confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 11 children = ours); C# PilotGroupInfo
class DeltaGroupContainer : public DeltaContainer
{
public:
	DeltaGroupContainer(const char *name);	// 0x7548D0  // NAME 5 thunk A [name 2]

	DeltaTemplate<bool> IsGroupLeader;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> LookingForGroup;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> AllowGroupInvite;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> ShowNonCombatActivities;	// +0x234  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> ForceAutoSplit;	// +0x2BC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> RestrictedLootingRights;	// +0x344  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> AutoReleaseLootingRestrictions;	// +0x3CC  // NAME 5 string: the aux tree's field name
	DeltaString FormationName;	// +0x454  // NAME 5 string: the aux tree's field name
	DeltaTemplate<FormationState> Formation;	// +0x4DC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Position;	// +0x564  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaGroupMember> Members;	// +0x5EC  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_GROUP_H  // PLACEMENT: provisional (D137): D307, no path string pins it
