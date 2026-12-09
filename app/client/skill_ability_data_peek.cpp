// Earth & Beyond client (reconstruction): app\client\skill_ability_data_peek.cpp, a view of RPGInfo.SkillAbilities
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\skill_ability_data_peek.cpp' at 0xBA7990). Notes at the end.
#include <string.h>
#include "..\shared\auxdata\aux_skill.h"
#include "skill_ability_data_peek.h"

static const char *SkillAbilityFieldNames[7] = {	// 0xBA7910  // NAME 2: describes what it does
	"HasAbility", "Usage", "Targets", "Range", "Radius", "Validity", "CanBeUsedWhileIncapacitated"
};

// 0x8139F0
SkillAbilityDataPeekClass::SkillAbilityDataPeekClass(void *owner) :
	Owner(owner),
	Name("RPGInfo.SkillAbilities"),
	List(0),
	Count(0),
	Status(2)
{
	Update_Fields();
}

// 0x813A40
SkillAbilityDataPeekClass::~SkillAbilityDataPeekClass()
{
	Owner = 0;
	List = 0;
	Count = 0;
	Update_Fields();
}

// 0x813A60
void SkillAbilityDataPeekClass::Attach(DeltaContainer *root)
{
	List = 0;
	Count = 0;
	if (root && Name.Get_String()[0]) {
		const AuxDataName &name = Name;
		DeltaLookup *lookup = root->Get_Lookup();	// NAME 2 builder
		DeltaItem *d = lookup->Find(name);  // NAME 1 neutral [d]
		if (d) {
			List = d->As_Container();
			if (List) {
				Count = List->Items.size();
			}
		}
	}
	Update_Fields();
}

// 0x813B00
bool SkillAbilityDataPeekClass::Unknown_813B00()
{
	if (!List) {
		return(false);
	}
	return(List->Is_Changed());
}

// 0x813B30
bool SkillAbilityDataPeekClass::Unknown_813B30(int ability)
{
	DeltaContainer *d = Get_Ability(ability);
	if (!d) {
		return(false);
	}
	return(d->Is_Changed());
}

// 0x813B70
bool SkillAbilityDataPeekClass::Has_Ability(int ability) const
{
	return(Get_Value(ability, 0, (bool *)0));
}

// 0x813BE0
EffectGeneratorUsageBF SkillAbilityDataPeekClass::Usage(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 1, (EffectGeneratorUsageBF *)0));
}

// 0x813C50
TargetGeneratorSummaryBF SkillAbilityDataPeekClass::Targets(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 2, (TargetGeneratorSummaryBF *)0));
}

// 0x813CC0
int SkillAbilityDataPeekClass::Range(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 3, (int *)0));
}

// 0x813D30
int SkillAbilityDataPeekClass::Radius(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 4, (int *)0));
}

// 0x813DA0
GameActionValidityBitFlag SkillAbilityDataPeekClass::Validity(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 5, (GameActionValidityBitFlag *)0));
}

// 0x813E10
bool SkillAbilityDataPeekClass::Can_Be_Used_While_Incapacitated(int ability) const  // NAME 5 thunk probable [ability 2]
{
	return(Get_Value(ability, 6, (bool *)0));
}







































// 0x813E80
DeltaContainer *SkillAbilityDataPeekClass::Get_Ability(int ability)
{
	Status = 2;
	if (!List) return(0);
	if ((unsigned int)ability >= Count) return(0);
	DeltaItem *dskill = List->Items[ability];  // NAME 2 builder [dskill]



	FAIL_IF(!dskill) return(0);
	DeltaContainer *dcont = dskill->As_Container();

	FAIL_IF(!dcont) return(0);
	if (dcont->Is_Valid()) {
		Status = (dcont->Is_Changed()) ? 0 : 1;
	}
	return(dcont);
}

// 0x813F40
DeltaItem *SkillAbilityDataPeekClass::Get_Field(int ability, int field)  // NAME 2 builder [ability, field]
{
	Status = 2;
	int index = Fields[field];
	if (index == -1) {
		return(0);
	}
	DeltaContainer *dcont = Get_Ability(ability);
	if (!dcont) {
		return(0);
	}
	DeltaItem *dskill = dcont->Items[index];  // NAME 2 builder [dskill]


	FAIL_IF(!dskill) {
		Status = 2;
		return(0);
	}
	if (dskill->Is_Valid()) {
		Status = (dskill->Is_Changed()) ? 0 : 1;
		return(dskill);
	}
	Status = 2;
	return(dskill);
}









// 0x814000
void SkillAbilityDataPeekClass::Update_Fields()
{
	for (int f = 0; f < 7; f++) Fields[f] = -1;
	if (List) {
		DeltaItem *dskill = List->Items[0];  // NAME 2 builder [dskill]


		FAIL_IF(!dskill) return;
		DeltaContainer *dcont = dskill->As_Container();

		FAIL_IF(!dcont) return;
		int count = dcont->Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			dskill = dcont->Items[i];


			FAIL_IF(!dskill) continue;
			const char *field_name = dskill->Name.Get_String();



			FAIL_IF(!field_name) continue;
			for (int j = 0; j < 7; j++) {
				if (strcmp(field_name, SkillAbilityFieldNames[j]) == 0) {
					Fields[j] = i;
					break;
				}
			}
		}
	}
}

/*
**	Notes.
**	skill_data_peek.cpp's twin. Object from 0x8139A0: permstr.h's _PermStringInit (the instance 0xBE8D58, its atexit 0x8139D0)
**	opens it. Its end: see importer.py's RECONSTRUCTED entry.
*/


