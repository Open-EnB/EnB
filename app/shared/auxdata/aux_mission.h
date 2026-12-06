// Earth & Beyond client (reconstruction)
/*
**	The mission family: MissionStage, Mission (aux_roots_mission.h's classes) and their inline constructors
**	(Player.Missions.N 0x753DF0 and its stages), a plain header: an object that includes it numbers the mission
**	family's types in the order the classes are first instantiated, T<bool> (the stage's IsTimed) before T<int> and
**	I<MissionStage>. ui_line_display includes it ahead of the player's header: its initialisers 0x5AA540 /
**	0x5AADA0 number T<bool> before T<int> and I<MissionStage> before I<Skill> (the Delta templates' per-class
**	globals, workflow.md 3.4). The player's tree includes it at the mission constructor's place (aux_roots_send.h).
**
**	// NAME 1 [aux_mission.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_MISSION_H
#define __AUX_MISSION_H

#include "delta_numbering.h"
#include "aux_roots_mission.h"	// MissionStage, Mission: T<bool>, then T<int> (ui_line_display 0x5AA540)

// Player.Missions.N.Stages.N
inline DeltaMissionStage::DeltaMissionStage(const char *name) :	// NAME 5 thunk A [name 2]
	DeltaContainer(name),
	Text("Text", ""),
	IsTimed("IsTimed")
{
	Add(&Text);
	Add(&IsTimed);
}

// Player.Missions.N (0x753DF0)
inline
DeltaMission::DeltaMission(const char *name) :	// NAME 5 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	ID("ID", -1),
	Name("Name", ""),
	Summary("Summary", ""),
	Reward("Reward", ""),
	FailureConsequence("FailureConsequence", ""),
	IssuingFaction("IssuingFaction", ""),
	IsTimed("IsTimed", true),
	ExpirationTime("ExpirationTime", 0),
	StartTime("StartTime"),
	IsForfeitable("IsForfeitable", true),
	IsComplete("IsComplete"),
	IsFailed("IsFailed"),
	IsExpired("IsExpired"),
	IsFullyVisible("IsFullyVisible"),
	StageCount("StageCount", 1),
	Stage("Stage", 1),
	Stages("Stages", 20),
	StageExpirationTime("StageExpirationTime", 0),
	HasGivenNewMissionMessage("HasGivenNewMissionMessage")
{
	Add(&ID);
	Add(&Name);
	Add(&Summary);
	Add(&Reward);
	Add(&FailureConsequence);
	Add(&IssuingFaction);
	Add(&IsTimed);
	Add(&ExpirationTime);
	Add(&StartTime);
	Add(&IsForfeitable);
	Add(&IsComplete);
	Add(&IsFailed);
	Add(&IsExpired);
	Add(&IsFullyVisible);
	Add(&StageCount);
	Add(&Stage);
	Add(&Stages);
	Add(&StageExpirationTime);
	Add(&HasGivenNewMissionMessage);
}

#endif //__AUX_MISSION_H  // PLACEMENT: provisional (D137): D307, no path string pins it
