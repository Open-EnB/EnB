// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\skill_ability_data_peek.h (the client's __FILE__ string 0xBA7950, G_ASSERT 'false'
**	on line 134 in Peek_Value, inlined in 0x813B70-0x813E10)
**
**	A read-only view of the aux tree's RPGInfo.SkillAbilities: ability N's seven fields by the client's field names (table 0xBA7910).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SKILL_ABILITY_DATA_PEEK_H
#define __SKILL_ABILITY_DATA_PEEK_H

#include "..\shared\auxdata\auxdata.h"
#include "..\shared\g_assert.h"


enum EffectGeneratorUsageBF;
enum GameActionValidityBitFlag;
enum TargetGeneratorSummaryBF;
class SkillAbilityDataPeekClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's file skill_ability_data_peek.cpp
{
public:
	SkillAbilityDataPeekClass(void *owner);							// 0x8139F0	// NAME 3 agree qwen+sonnet

	~SkillAbilityDataPeekClass();							// 0x813A40 (0x6A4710's unwind states; it clears, the name stays)
	void Attach(DeltaContainer *root);					// 0x813A60  // NAME 2: describes what it does

	bool Unknown_813B00();										// the list's ChangeState > 1  // NAME 1: neutral (D10)
	bool Unknown_813B30(int ability);						// ability's ChangeState > 1  // NAME 1 neutral [ability 2]: neutral (D10)

	bool Has_Ability(int ability) const;						// 0x813B70  // NAME 5 thunk probable [ability 2] ; was Get_Has_Ability
	EffectGeneratorUsageBF Usage(int ability) const;		// 0x813BE0  // NAME 5 thunk probable [ability 2] ; was Get_Usage
	TargetGeneratorSummaryBF Targets(int ability) const;	// 0x813C50  // NAME 5 thunk probable [ability 2] ; was Get_Targets
	int Range(int ability) const;								// 0x813CC0  // NAME 5 thunk probable [ability 2] ; was Get_Range
	int Radius(int ability) const;								// 0x813D30  // NAME 5 thunk probable [ability 2] ; was Get_Radius
	GameActionValidityBitFlag Validity(int ability) const;	// 0x813DA0  // NAME 5 thunk probable [ability 2] ; was Get_Validity
	bool Can_Be_Used_While_Incapacitated(int ability) const;	// 0x813E10  // NAME 5 thunk probable [ability 2] ; was Get_Can_Be_Used_While_Incapacitated

protected:
	DeltaContainer *Get_Ability(int ability);			// 0x813E80  // NAME 3 agree qwen+sonnet: describes what it does
	DeltaItem *Get_Field(int ability, int field);		// 0x813F40  // NAME 3 agree qwen+sonnet [ability 2, field 2]: describes what it does
	void Update_Fields();										// 0x814000  // NAME 2: describes what it does

	// VC6 can't take a member template's explicit argument: the unused pointer names T
	template<class T> T Get_Value(int ability, int field, T *) const  // NAME 3 agree qwen+sonnet [ability 2, field 2]: describes what it does; was Peek_Value
	{
		DeltaItem *d = ((SkillAbilityDataPeekClass *)this)->Get_Field(ability, field);  // NAME 1 neutral [d]
		if (d) {
			if (d->Unknown04 == DeltaTemplate<T>::UnknownGlobal) {
				return(((DeltaTemplate<T> *)d)->Value);
			}














































































			G_ASSERT(false);
		}
		((SkillAbilityDataPeekClass *)this)->Status = 2;
		return(T());
	}

	void *Owner;					// +0x00 the constructor's argument  // NAME 3 agree qwen+sonnet: describes what it does
	AuxDataName Name;				// +0x04 'RPGInfo.SkillAbilities'  // NAME 2: describes what it does
	DeltaContainer *List;	// +0x38 what Name finds under Attach's root  // NAME 2: describes what it does
	unsigned int Count;			// +0x3C List's children  // NAME 2: describes what it does
	int Fields[7];					// +0x40 each field's position in an ability, -1 if it has none  // NAME 2: describes what it does
	int Status;						// +0x5C 2 after a failed read, else the field's ChangeState < 2  // NAME 3 agree qwen+sonnet: describes what it does
};

#endif //__SKILL_ABILITY_DATA_PEEK_H
