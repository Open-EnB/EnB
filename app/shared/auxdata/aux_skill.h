// Earth & Beyond client (reconstruction)
/*
**	The skill family: Skill, SkillAbility, RPGInfo (aux_roots_skill.h's classes) and their inline constructors
**	(Player.RPGInfo.Skills.N 0x753520, its abilities, Player.RPGInfo), a plain header: an object that includes it
**	numbers the skill family's types at start-up in the order the classes are first instantiated, T<float> last
**	(skill_data 0x6A5210, ui_attrb_skills 0x54B680: the Delta templates' per-class globals, workflow.md 3.4), and no
**	other family's. The player's tree includes it at the skill constructors' place (aux_roots_send.h).
**
**	// NAME 1 [aux_skill.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_SKILL_H
#define __AUX_SKILL_H

#include "delta_numbering.h"
#include "aux_roots_skill.h"

// Player.RPGInfo.Skills.N (0x753520)
inline
DeltaSkill::DeltaSkill(const char *name) :	// NAME 5 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	Level("Level"),
	RecycleTime("RecycleTime"),
	LastActivation("LastActivation", 0),
	Availability("Availability"),
	QuestOnlyLevels("QuestOnlyLevels"),
	MaxSkillLevels("MaxSkillLevels"),
	Affiliations("Affiliations", "")
{
	Add_Child(&Level);
	Add_Child(&RecycleTime);
	Add_Child(&LastActivation);
	Add_Child(&Availability);
	Add_Child(&QuestOnlyLevels);
	Add_Child(&MaxSkillLevels);
	Add_Child(&Affiliations);
}

// Player.RPGInfo.SkillAbilities.N (0x7538B0)
inline
DeltaSkillAbility::DeltaSkillAbility(const char *name) :	// NAME 5 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	HasAbility("HasAbility"),
	Usage("Usage"),
	Targets("Targets"),
	Range("Range"),
	Radius("Radius"),
	Validity("Validity"),
	CanBeUsedWhileIncapacitated("CanBeUsedWhileIncapacitated")
{
	Add_Child(&HasAbility);
	Add_Child(&Usage);
	Add_Child(&Targets);
	Add_Child(&Range);
	Add_Child(&Radius);
	Add_Child(&Validity);
	Add_Child(&CanBeUsedWhileIncapacitated);
}

// Player.RPGInfo (0x752E60)
inline
DeltaRPGContainer::DeltaRPGContainer(const char *name) :	// NAME 2 net7 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	Race("Race"),
	Profession("Profession"),
	Skills("Skills", 64),
	SkillAbilities("SkillAbilities", 170),
	SkillPoints("SkillPoints"),
	TotalSkillPoints("TotalSkillPoints"),
	CombatExp("CombatExp"),
	CombatLevel("CombatLevel"),
	TradeExp("TradeExp"),
	TradeLevel("TradeLevel"),
	ExploreExp("ExploreExp"),
	ExploreLevel("ExploreLevel"),
	HullUpgradeLevel("HullUpgradeLevel"),
	SkillPowerupStart("SkillPowerupStart", 0),
	SkillPowerupEnd("SkillPowerupEnd", 0),
	SkillPowerupAbilityNumber("SkillPowerupAbilityNumber")
{
	Add_Child(&Race);
	Add_Child(&Profession);
	Add_Child(&Skills);
	Add_Child(&SkillAbilities);
	Add_Child(&SkillPoints);
	Add_Child(&TotalSkillPoints);
	Add_Child(&CombatExp);
	Add_Child(&CombatLevel);
	Add_Child(&TradeExp);
	Add_Child(&TradeLevel);
	Add_Child(&ExploreExp);
	Add_Child(&ExploreLevel);
	Add_Child(&HullUpgradeLevel);
	Add_Child(&SkillPowerupStart);
	Add_Child(&SkillPowerupEnd);
	Add_Child(&SkillPowerupAbilityNumber);
}

#endif //__AUX_SKILL_H  // PLACEMENT: provisional (D137): D307, no path string pins it
