// Earth & Beyond client (reconstruction): app\client\skill_data.cpp, a slot's data for a skill
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\skill_data.cpp' at 0xB91300). Notes at the end.
#include "skill_data.h"
#include "aux_skill.h"
#include "..\shared\auth_product.h"
#include "skillnam.h"	// SkillNamesDatabase
// (a line in place of the removed local declaration: the asserts below keep the client's __LINE__ values)
// as co.cpp's
// (the set-field find by an AuxDataName: auxdata.h's Unknown_Find_Set_Field; BD3, was this file's copy Unknown_Find_Valid)
// (+0x10BC of the client: the time, ClientClass::CurrentTime in client.h; skill_render.cpp reads it the same way)
// (a line in place of the removed local declaration UnknownClientTime, 2026-12-02: the asserts below keep the client's __LINE__ values)

// 0x6A45D0
SkillDataClass::SkillDataClass(SpaceClientClass *client) :
	SlotDataClass(client),
	Skills(client),
	SkillAbilities(client)
{
	Skills.Attach((DeltaContainer *)Client->AuxData);
	SkillAbilities.Attach((DeltaContainer *)Client->AuxData);
}

// 0x6A4710
SkillDataClass::~SkillDataClass()
{
	Clear_Data();
}






























// 0x6A47E0
int SkillDataClass::Get_Skill_Points()
{

	FAIL_IF(!Peek_Aux_Data()) return(0);
	AuxDataName name("RPGInfo.SkillPoints");
	DeltaTemplateClass<int> *int_ptr = Unknown_Find_Set_Field<DeltaTemplateClass<int> >(Peek_Aux_Data(), name);	// NAME 1 neutral: restates the type
	FAIL_IF(!int_ptr) return(0);
	return(int_ptr->Value);
}

// 0x6A48C0
int SkillDataClass::Get_Skill_Powerup_Start()
{
	FAIL_IF(!Peek_Aux_Data()) return(0);
	AuxDataName name("RPGInfo.SkillPowerupStart"); DeltaTemplateClass<DurationClass> *time_ptr = Unknown_Find_Set_Field<DeltaTemplateClass<DurationClass> >(Peek_Aux_Data(), name);	// NAME 2 builder [name, time_ptr]
	FAIL_IF(!time_ptr) return(0);
	return(time_ptr->Value.Get());
}
// 0x6A4A00
int SkillDataClass::Get_Skill_Powerup_End()
{
	FAIL_IF(!Peek_Aux_Data()) return(0);
	AuxDataName name("RPGInfo.SkillPowerupEnd"); DeltaTemplateClass<DurationClass> *time_ptr = Unknown_Find_Set_Field<DeltaTemplateClass<DurationClass> >(Peek_Aux_Data(), name);	// NAME 2 builder [name, time_ptr]
	FAIL_IF(!time_ptr) return(0);
	return(time_ptr->Value.Get());
}

// 0x6A4B40
int SkillDataClass::Get_Skill_Powerup_Ability_Number()
{
	FAIL_IF(!Peek_Aux_Data()) return(0);
	AuxDataName name("RPGInfo.SkillPowerupAbilityNumber");
	DeltaTemplateClass<int> *int_ptr = Unknown_Find_Set_Field<DeltaTemplateClass<int> >(Peek_Aux_Data(), name);	// NAME 1 neutral: restates the type
	FAIL_IF(!int_ptr) return(0);
	return(int_ptr->Value);
}
// The client calls 0x610290 (Unknown_Find_Field) out of line in its two inlined reads: an inline call after them spends the budget of their nested finds
// 0x6A4C20
float SkillDataClass::Unknown_6A4C20()
{
	FAIL_IF(!Get_Client()) return(0.0f);
	unsigned int start = Get_Skill_Powerup_Start();
	unsigned int end = Get_Skill_Powerup_End();
	unsigned int now = Get_Client()->CurrentTime; Get_Client();	// dead Get_Client() (D130; not the client's): spends VC6's inline budget (the finds 0x610290 out of line)  // NAME 2 builder: the client clock now
	if (now >= end) return(0.0f);
	if (now <= start) return(0.0f);
	float elapsed = (float)(now - start) / (end - start);
	return(elapsed);
}

// 0x6A4EA0
void SkillDataClass::Clear_Data()
{
	Skills.Attach(Unknown_1C());
	SkillAbilities.Attach(Unknown_1C());
	SlotDataClass::Clear_Data();
}


// 0x6A4EE0
DeltaContainer *SkillDataClass::Unknown_1C()
{
	return((DeltaContainer *)Client->AuxData);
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
	if (!Unknown40.empty()) {
		return(false);
	}
	SlotDataClass::Clear_Data();
	int num_skills;


	G_ASSERT(num_skills = SkillNamesDatabase::Max_Skill());
	for (unsigned long skill = 0; (int)skill < num_skills; skill++) {
		SkillLevelAvailabilityStruct &available = Skills.Get_Availability(skill);
		unsigned long index;
		if (available.I00 != 0 && available.I00 != 1) {
			index = Unknown40.size();
			Unknown30.push_back(index);
			Unknown40.push_back(skill);
		} else {
			index = -1;
			Unknown30.push_back(index);
		}
	}
	return(true);
}

/*
**	Notes.
**	Object 0x6A4580-0x6A52D8: permstr.h's _PermStringInit (0x6A4580, the instance 0xBE663C, its atexit 0x6A45B0) opens it; the
**	adjustor thunk 0x6A52D0 (RefCountClass's slot +0x04, table 0xAFD518) closes it. 0x6A46A0 is SlotDataClass's Unknown_10.
*/
