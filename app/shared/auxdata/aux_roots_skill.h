// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The skill classes (Skill, SkillAbility, RPGInfo).
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_skill.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_SKILL_H
#define __AUX_ROOTS_SKILL_H

#include "aux_roots_types.h"

// vtable 0xB03638 (e.g. Player.RPGInfo.Skills.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxSkill confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 7 children = ours); C# Skill
class DeltaSkill : public DeltaContainer
{
public:
	DeltaSkill(const char *name);	// 0x753520	// NAME 5 thunk A [name 2]

	DeltaTemplate<int> Level;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> RecycleTime;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> LastActivation;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<SkillLevelAvailabilityStruct> Availability;	// +0x240  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> QuestOnlyLevels;	// +0x2D4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> MaxSkillLevels;	// +0x35C  // NAME 5 string: the aux tree's field name
	DeltaString Affiliations;	// +0x3E4  // NAME 5 string: the aux tree's field name
};

// vtable 0xB036EC (e.g. Player.RPGInfo.SkillAbilities.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxSkillAbility confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 7 children = ours); C# SkillAbility
class DeltaSkillAbility : public DeltaContainer
{
public:
	DeltaSkillAbility(const char *name);	// 0x7538B0	// NAME 5 thunk A [name 2]

	DeltaTemplate<bool> HasAbility;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<EffectGeneratorUsageBF> Usage;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<TargetGeneratorSummaryBF> Targets;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Range;	// +0x234  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Radius;	// +0x2BC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<GameActionValidityBitFlag> Validity;	// +0x344  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> CanBeUsedWhileIncapacitated;	// +0x3CC  // NAME 5 string: the aux tree's field name
};

// vtable 0xB03474 (e.g. Player.RPGInfo)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxRPGInfo confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 16 children = ours); C# PilotRpgInfo
class DeltaRPGContainer : public DeltaContainer
{
public:
	DeltaRPGContainer(const char *name);	// 0x752E60

	DeltaTemplate<RaceType> Race;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<ProfessionType> Profession;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaSkill> Skills;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaSkillAbility> SkillAbilities;	// +0x248  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> SkillPoints;	// +0x2E4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TotalSkillPoints;	// +0x36C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> CombatExp;	// +0x3F4  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> CombatLevel;	// +0x47C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> TradeExp;	// +0x504  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TradeLevel;	// +0x58C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ExploreExp;	// +0x614  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ExploreLevel;	// +0x69C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> HullUpgradeLevel;	// +0x724  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> SkillPowerupStart;	// +0x7B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<DurationClass> SkillPowerupEnd;	// +0x840  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> SkillPowerupAbilityNumber;	// +0x8D0  // NAME 5 string: the aux tree's field name
};

#endif //__AUX_ROOTS_SKILL_H  // PLACEMENT: provisional (D137): D307, no path string pins it
