// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The aux-data roots other files build inline (auxroots.py INLINE_SEND: Hull, SpaceClientClass 0x7518A0), the
// value types only they use and the constructors their file compiles (SEND_HEADER_ROOTS: Player's tree,
// interim D137). Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_send.h]: provisional file name (a build aid: kept out of aux_roots.cpp, workflow.md 3.3)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_SEND_H
#define __AUX_ROOTS_SEND_H

#include "aux_roots.h"

#include "aux_roots_hull.h"

#if (defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_HULL)) && defined(AUX_CTORS_PLAYER)
// HullPreviewAuxDataClass's constructor, out of its class for the player's objects (auxroots.py SEND_OOC)
inline
HullPreviewAuxDataClass::HullPreviewAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (its declaration's tag)
	UnknownSendRootClass(unknown, "Hull"),
	Name("Name", ""),
	Owner("Owner", ""),
	Inventory("Inventory"),
	HullIndex("HullIndex"),
	BaseAsset("BaseAsset"),
	ExchangeCost("ExchangeCost"),
	Status("Status")
{
	Add(&Name);
	Add(&Owner);
	Add(&Inventory);
	Add(&HullIndex);
	Add(&BaseAsset);
	Add(&ExchangeCost);
	Add(&Status);
	Initialize();
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SKILL)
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
	Add(&Level);
	Add(&RecycleTime);
	Add(&LastActivation);
	Add(&Availability);
	Add(&QuestOnlyLevels);
	Add(&MaxSkillLevels);
	Add(&Affiliations);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SKILL)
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
	Add(&HasAbility);
	Add(&Usage);
	Add(&Targets);
	Add(&Range);
	Add(&Radius);
	Add(&Validity);
	Add(&CanBeUsedWhileIncapacitated);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_SKILL)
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
	Add(&Race);
	Add(&Profession);
	Add(&Skills);
	Add(&SkillAbilities);
	Add(&SkillPoints);
	Add(&TotalSkillPoints);
	Add(&CombatExp);
	Add(&CombatLevel);
	Add(&TradeExp);
	Add(&TradeLevel);
	Add(&ExploreExp);
	Add(&ExploreLevel);
	Add(&HullUpgradeLevel);
	Add(&SkillPowerupStart);
	Add(&SkillPowerupEnd);
	Add(&SkillPowerupAbilityNumber);
}
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_MISSION)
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
#endif

#if defined(AUX_CTORS_FACTION) && defined(AUX_CTORS_PLAYER)
// DeltaReputationContainer's constructor, out of its class for the player's objects (auxroots.py SEND_OOC)
inline
DeltaReputationContainer::DeltaReputationContainer(const char *name) :	// NAME 2 net7 [name 2]: the class's (its declaration's tag)
	DeltaContainer(name),
	Faction("Faction", 32),
	Affiliation("Affiliation", "")
{
	Add(&Faction);
	Add(&Affiliation);
}
#endif

#if defined(AUX_CTORS_GROUP)
#include "aux_group.h"
#endif

#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_PLAYER)
// Player (0x752510)
inline
PlayerAuxDataClass::PlayerAuxDataClass() :	// NAME 2 d24: the class's (its declaration's tag)
	UnknownSendRootClass(0, "Player"),
	Money("Money", MoneyType(0)),
	XPDebt("XPDebt"),
	SecureInventory("SecureInventory", 96),
	VendorInventory("VendorInventory", 128),
	RewardInventory("RewardInventory", 1),
	OverflowInventory("OverflowInventory", 8),
	RPGInfo("RPGInfo"),
	CommunityEventFlags("CommunityEventFlags", ""),
	MusicID("MusicID", -1),
	Missions("Missions", 12),
	Reputation("Reputation"),
	PIPAvatarID("PIPAvatarID", -1),
	RegistrationStarbase("RegistrationStarbase", ""),
	RegistrationStarbaseSector("RegistrationStarbaseSector", ""),
	SectorName("SectorName", ""),
	SectorNum("SectorNum"),
	ClientSendUITriggers("ClientSendUITriggers"),
	GroupInfo("GroupInfo")
{
	Add(&Money);
	Add(&XPDebt);
	Add(&SecureInventory);
	Add(&VendorInventory);
	Add(&RewardInventory);
	Add(&OverflowInventory);
	Add(&RPGInfo);
	Add(&CommunityEventFlags);
	Add(&MusicID);
	Add(&Missions);
	Add(&Reputation);
	Add(&PIPAvatarID);
	Add(&RegistrationStarbase);
	Add(&RegistrationStarbaseSector);
	Add(&SectorName);
	Add(&SectorNum);
	Add(&ClientSendUITriggers);
	Add(&GroupInfo);
	Initialize();
}
#endif

// VC6 symbol pad (not the client's code): sclient.cpp's copy of 0x758210 matches only when the count of
// the declarations it sees falls in a window (set by tools/vc6/sendpad.py or keyshift.py set send N)
enum AuxRootsSendSymbolPadType { };	// NAME 1: a build aid (SC1)

#endif //__AUX_ROOTS_SEND_H
