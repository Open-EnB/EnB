// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The mission classes (MissionStage, Mission); aux_roots_player.h includes it back in its place.
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_mission.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_MISSION_H
#define __AUX_ROOTS_MISSION_H

#include "aux_roots_types.h"

// vtable 0xB037A4 (e.g. Player.Missions.N.Stages.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxMissionStage confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 2 children = ours); C# MissionStage
class DeltaMissionStage : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_MISSION)
	DeltaMissionStage(const char *name) :	// NAME 5 thunk A [name 2]
		DeltaContainer(name),
		Text("Text", ""),
		IsTimed("IsTimed")
	{
		Add(&Text);
		Add(&IsTimed);
	}
#else
	DeltaMissionStage(const char *name);	// NAME 5 thunk A [name 2]
#endif

	DeltaString Text;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsTimed;	// +0x124  // NAME 5 string: the aux tree's field name
};

// vtable 0xB03748 (e.g. Player.Missions.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxMission confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 19 children = ours); C# Mission
class DeltaMission : public DeltaContainer
{
public:
	DeltaMission(const char *name);	// 0x753DF0	// NAME 5 thunk A [name 2]

	DeltaTemplate<int> ID;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaString Name;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaString Summary;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaString Reward;	// +0x234  // NAME 5 string: the aux tree's field name
	DeltaString FailureConsequence;	// +0x2BC  // NAME 5 string: the aux tree's field name
	DeltaString IssuingFaction;	// +0x344  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsTimed;	// +0x3CC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> ExpirationTime;	// +0x458  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> StartTime;	// +0x4E8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsForfeitable;	// +0x570  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsComplete;	// +0x5F8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsFailed;	// +0x680  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsExpired;	// +0x708  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> IsFullyVisible;	// +0x790  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> StageCount;	// +0x818  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Stage;	// +0x8A0  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaMissionStage> Stages;	// +0x928  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> StageExpirationTime;	// +0x9C8  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> HasGivenNewMissionMessage;	// +0xA58  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_MISSION_H
