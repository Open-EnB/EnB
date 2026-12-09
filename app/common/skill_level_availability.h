// Earth & Beyond client (reconstruction): app\common\skill_level_availability.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\skill_level_availability.h (name assumed from
**	skill_level_availability.cpp, whose __FILE__ is 0xBB0C44; no assert names the header)
**
**	A skill level's availability to a class ('NotFound', 'NotAvailable', 'Automatic', 'QuestOnly',
**	'Trainable': the client's _ClassQualificationNames 0xBB0B80) and the four-number availability value
**	the skill roots carry, with their text converters (skill_level_availability.cpp, 0x84A470-0x84A62D).
**	aux_roots.h includes this header for the Availability field. Every file sees every declaration
**	(the __SKILL_LEVEL_AVAILABILITY_ALL guard, a pad-window device, went in run 2026-11-30).
**
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SKILL_LEVEL_AVAILABILITY_H  // NAME 2 d24 [skill_level_availability.h]: header name assumed from the client's skill_level_availability.cpp
#define SKILL_LEVEL_AVAILABILITY_H

// 16 bytes, no vtable: 0x6A5640's static default is four zero stores and 0x757B00 zeroes 0x10 bytes; 0xB03694 is the
// vtable of DeltaTemplate<SkillLevelAvailabilityStruct>, the delta that holds it (DeltaSkill 0x753520 stores it).
// NAME 5: the client's Get_Type_Name string 'SkillLevelAvailabilityStruct' (KVPair vtable 0xB03AB4, 0x759CE0 inline)
struct SkillLevelAvailabilityStruct
{
	SkillLevelAvailabilityStruct() : Qualification(0), Restrictions(0), RequiredLevel(0), SkillPointCost(0) {}  // NAME 5 string: its class's Get_Type_Name
	int Qualification;										// +0x00: a ClassQualification (below): 0x6A4F40 hides 0 and 1, the panel reads 3 as only a quest gives the next level, the gadget upgrades at 4  // NAME 2 builder; was I00
	union {
		unsigned int Restrictions;							// +0x04 (0: the upgrade allowed; 0x663CA7 / 0x663C99 read it)  // NAME 2 builder: the bits below as one word; was I04
		struct {
			unsigned int Upgrade_Requires_Level : 1;				// bit 0: 'Upgrade requires level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_00
			unsigned int InsufficientSkillPoints : 1;				// bit 1: 'Insufficient skill points'	// NAME 3 agree qwen+sonnet; was Unknown04_01
			unsigned int Unknown04_02 : 1;				// bit 2  // NAME 1: neutral (D10)
			unsigned int RequiresCombatLevel : 1;				// bit 3: 'Requires combat level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_03
			unsigned int RequiresTradeLevel : 1;				// bit 4: 'Requires trade level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_04
			unsigned int RequiresExploreLevel : 1;				// bit 5: 'Requires explore level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_05
			unsigned int MaxLevelAttained : 1;				// bit 6: 'Maximum Level Attained'	// NAME 3 agree qwen+sonnet; was Unknown04_06
			unsigned int AffiliationOnly : 1;				// bit 7: '%s Only.'	// NAME 3 agree qwen+sonnet; was Unknown04_07
		};
	};
	int RequiredLevel;										// +0x08: the level the bits ask for ('Requires combat level %d')  // NAME 2 builder; was I08
	int SkillPointCost;										// +0x0C ('Upgrade costs %d skill points')  // NAME 2 builder; was I0C
	bool Is_Upgrade_Requires_Level() const { return(Upgrade_Requires_Level); }			// NAME 3 agree qwen+sonnet; was Is_Bit00: a bool accessor (the client's word load, shr, test 1)
	bool Is_Insufficient_Skill_Points() const { return(InsufficientSkillPoints); }			// NAME 3 agree qwen+sonnet; was Is_Bit01: a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Combat_Level() const { return(RequiresCombatLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit03: a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Trade_Level() const { return(RequiresTradeLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit04: a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Explore_Level() const { return(RequiresExploreLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit05: a bool accessor (the client's word load, shr, test 1)
	bool Is_Bit06() const { return(MaxLevelAttained); }			// NAME 1: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Affiliation_Only() const { return(AffiliationOnly); }			// NAME 3 agree qwen+sonnet; was Is_Bit07: a bool accessor (the client's word load, shr, test 1)
};
inline bool operator!=(const SkillLevelAvailabilityStruct &a, const SkillLevelAvailabilityStruct &b) { return a.Qualification != b.Qualification || a.Restrictions != b.Restrictions || a.RequiredLevel != b.RequiredLevel || a.SkillPointCost != b.SkillPointCost; }  // NAME 2 builder
inline const char *Type_Name(const SkillLevelAvailabilityStruct &) { return "SkillLevelAvailabilityStruct"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
bool String_To_Value(const char *text, SkillLevelAvailabilityStruct *value);	// 0x84A600
char *Value_To_String(char *buf, int size, const SkillLevelAvailabilityStruct &value);	// 0x84A560



// A skill level's availability to a class: the names 'NotFound' (0) .. 'Trainable' (4); the client's
// FAIL_IF texts name the parameter class_qualification and the table _ClassQualificationNames.
enum ClassQualification	// NAME 3 agree qwen+sonnet; was ClassQualificationType: the client's FAIL_IF texts
{
	CLASS_QUALIFICATION_NOT_FOUND = 0,	// NAME 2 builder: 'NotFound' of 0xBB0B80
	CLASS_QUALIFICATION_NOT_AVAILABLE,	// NAME 2 builder: 'NotAvailable' of 0xBB0B80
	CLASS_QUALIFICATION_AUTOMATIC,	// NAME 2 builder: 'Automatic' of 0xBB0B80
	CLASS_QUALIFICATION_QUEST_ONLY,	// NAME 2 builder: 'QuestOnly' of 0xBB0B80
	CLASS_QUALIFICATION_TRAINABLE	// NAME 2 builder: 'Trainable' of 0xBB0B80
};

bool String_To_Value(const char *buf, ClassQualification *class_qualification);			// 0x84A470 (no caller in the client)
char *Value_To_String(char *buf, int size, ClassQualification class_qualification);	// 0x84A4C0 (no caller in the client)



#endif
