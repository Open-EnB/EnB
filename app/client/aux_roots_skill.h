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

	DeltaTemplateClass<int> Level;	// +0x9C
	DeltaTemplateClass<int> RecycleTime;	// +0x124
	DeltaTemplateClass<DurationClass> LastActivation;	// +0x1B0
	DeltaTemplateClass<SkillLevelAvailabilityStruct> Availability;	// +0x240
	DeltaTemplateClass<int> QuestOnlyLevels;	// +0x2D4
	DeltaTemplateClass<int> MaxSkillLevels;	// +0x35C
	DeltaString Affiliations;	// +0x3E4  // NAME 5 string: the aux tree's field name
};

// vtable 0xB036EC (e.g. Player.RPGInfo.SkillAbilities.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxSkillAbility confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 7 children = ours); C# SkillAbility
class DeltaSkillAbility : public DeltaContainer
{
public:
	DeltaSkillAbility(const char *name);	// 0x7538B0	// NAME 5 thunk A [name 2]

	DeltaTemplateClass<bool> HasAbility;	// +0x9C
	DeltaTemplateClass<EffectGeneratorUsageBF> Usage;	// +0x124
	DeltaTemplateClass<TargetGeneratorSummaryBF> Targets;	// +0x1AC
	DeltaTemplateClass<int> Range;	// +0x234
	DeltaTemplateClass<int> Radius;	// +0x2BC
	DeltaTemplateClass<GameActionValidityBitFlag> Validity;	// +0x344
	DeltaTemplateClass<bool> CanBeUsedWhileIncapacitated;	// +0x3CC
};

// vtable 0xB03474 (e.g. Player.RPGInfo)
// NAME 2 net7: Net-7 AuxRPGInfo confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 16 children = ours); C# PilotRpgInfo
class DeltaRPGInfoClass : public DeltaContainer
{
public:
	DeltaRPGInfoClass(const char *name);	// 0x752E60

	DeltaTemplateClass<RaceType> Race;	// +0x9C
	DeltaTemplateClass<ProfessionType> Profession;	// +0x124
	DeltaItemArrayClass<DeltaSkill> Skills;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaSkillAbility> SkillAbilities;	// +0x248  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> SkillPoints;	// +0x2E4
	DeltaTemplateClass<int> TotalSkillPoints;	// +0x36C
	DeltaTemplateClass<float> CombatExp;	// +0x3F4
	DeltaTemplateClass<int> CombatLevel;	// +0x47C
	DeltaTemplateClass<float> TradeExp;	// +0x504
	DeltaTemplateClass<int> TradeLevel;	// +0x58C
	DeltaTemplateClass<float> ExploreExp;	// +0x614
	DeltaTemplateClass<int> ExploreLevel;	// +0x69C
	DeltaTemplateClass<int> HullUpgradeLevel;	// +0x724
	DeltaTemplateClass<DurationClass> SkillPowerupStart;	// +0x7B0
	DeltaTemplateClass<DurationClass> SkillPowerupEnd;	// +0x840
	DeltaTemplateClass<int> SkillPowerupAbilityNumber;	// +0x8D0
};

#endif //__AUX_ROOTS_SKILL_H
