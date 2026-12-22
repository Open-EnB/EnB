// Earth & Beyond client (reconstruction): app\client\skill_data.cpp, a slot's data for a skill
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\skill_data.cpp' at 0xB91300). Notes at the end.
#include "skill_data.h"
#include "sclient.h"	// SpaceClientClass (the header above has the views only)
#include "shared/auxdata/aux_skill.h"
#include "..\shared\auth_product.h"
#include "skillnam.h"	// SkillNamesDatabase
// (a line in place of the removed local declaration: the asserts below keep the client's __LINE__ values)
// as co.cpp's
// (the set-field find by an AuxDataName: auxdata.h's Find_Valid; BD3, was this file's copy Unknown_Find_Valid)
// (+0x10BC of the client: the time, ClientClass::CurrentTime in client.h; skill_render.cpp reads it the same way)
// (a line in place of the removed local declaration UnknownClientTime, 2026-12-02: the asserts below keep the client's __LINE__ values)
// 0x6A45D0
SkillDataClass::SkillDataClass(SpaceClientClass *client) :
	SlotDataClass(client),
	Skills(client),
	SkillAbilities(client)
{
	Skills.Attach((AuxDataClass *)Client->AuxData);
	SkillAbilities.Attach((AuxDataClass *)Client->AuxData);
}

// 0x6A4710
SkillDataClass::~SkillDataClass()
{
	Clear_Data();
}






























// 0x6A47E0
int SkillDataClass::Get_Skill_Points() const
{

	FAIL_IF(!Peek_Aux_Data()) return(0);

	const DeltaTemplate<int> *int_ptr = Find_Valid<DeltaTemplate<int> >(Peek_Aux_Data(), "RPGInfo.SkillPoints");	// NAME 1 neutral: restates the type
	FAIL_IF(!int_ptr) return(0);
	return(int_ptr->Value);
}

// 0x6A48C0
int SkillDataClass::Get_Skill_Powerup_Start()
{
	FAIL_IF(!Peek_Aux_Data()) return(0);
	const DeltaTemplate<DurationClass> *time_ptr = Find_Valid<DeltaTemplate<DurationClass> >(Peek_Aux_Data(), "RPGInfo.SkillPowerupStart");	// NAME 2 builder [time_ptr]
	FAIL_IF(!time_ptr) return(0);
	return(time_ptr->Value.Get());
}
// 0x6A4A00
int SkillDataClass::Get_Powerup_End() const
{
	FAIL_IF(!Peek_Aux_Data()) return(0);
	const DeltaTemplate<DurationClass> *time_ptr = Find_Valid<DeltaTemplate<DurationClass> >(Peek_Aux_Data(), "RPGInfo.SkillPowerupEnd");	// NAME 2 builder [time_ptr]
	FAIL_IF(!time_ptr) return(0);
	return(time_ptr->Value.Get());
}

// 0x6A4B40
int SkillDataClass::Get_Skill_Powerup_Ability_Number()
{
	FAIL_IF(!Peek_Aux_Data()) return(0);

	const DeltaTemplate<int> *int_ptr = Find_Valid<DeltaTemplate<int> >(Peek_Aux_Data(), "RPGInfo.SkillPowerupAbilityNumber");	// NAME 1 neutral: restates the type
	FAIL_IF(!int_ptr) return(0);
	return(int_ptr->Value);
}
// The client calls 0x610290 (Find) out of line in its two inlined reads: the clock read through ClientClass::Get_Time() after them (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; DV3: without it their nested finds inline)
// 0x6A4C20
float SkillDataClass::Unknown_6A4C20()
{
	FAIL_IF(!Get_Client()) return(0.0f);
	unsigned int start = Get_Skill_Powerup_Start();
	unsigned int end = Get_Powerup_End();  // NAME 2 builder
	unsigned int now = (unsigned int)Get_Client()->Get_Time().Time;	// NAME 2 builder: the client clock now
	if (now >= end) return(0.0f);
	if (now <= start) return(0.0f);
	float elapsed = (float)(now - start) / (end - start);
	return(elapsed);
}

// 0x6A4EA0
void SkillDataClass::Clear_Data()
{
	Skills.Attach(Get_Aux_Data());
	SkillAbilities.Attach(Get_Aux_Data());
	SlotDataClass::Clear_Data();
}


// 0x6A4EE0
AuxDataClass *SkillDataClass::Get_Aux_Data()
{
	return((AuxDataClass *)Client->AuxData);
}


// 0x6A4F00
bool SkillDataClass::Unknown_18()
{
	if (!Skills.Unknown_6A5440() && !SkillAbilities.Unknown_813B00()) {
		return(false);
	}
	return(true);
}












// 0x6A4F40
bool SkillDataClass::Unknown_20()
{
	if (!ShownSlots.empty()) {
		return(false);
	}
	SlotDataClass::Clear_Data();
	int num_skills;


	G_ASSERT(num_skills = SkillNamesDatabase::Max_Skill());
	for (int skill = 0; skill < num_skills; skill++) {  // NAME 2 builder
		const SkillLevelAvailabilityStruct &available = Skills.Availability(skill);  // NAME 2 builder: the skill level availability read
		int index;  // NAME 2 builder
		if (available.Qualification != CLASS_QUALIFICATION_NOT_FOUND && available.Qualification != CLASS_QUALIFICATION_NOT_AVAILABLE) {
			index = ShownSlots.size();
			ShownIndices.push_back(index);
			ShownSlots.push_back(skill);
		} else {
			index = -1;
			ShownIndices.push_back(index);
		}
	}
	return(true);
}

/*
**	Notes.
**	Object 0x6A4580-0x6A52D8: permstr.h's _PermStringInit (0x6A4580, the instance 0xBE663C, its atexit 0x6A45B0) opens it; the
**	adjustor thunk 0x6A52D0 (RefCountClass's slot +0x04, table 0xAFD518) closes it. 0x6A46A0 is SlotDataClass's Unknown_10.
*/
