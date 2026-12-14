// Earth & Beyond client (reconstruction): app\client\ui_mfd_extended_context_harvestable.cpp (per the client's asserts)
#include <stdio.h>
#include <string>
#include "ui_mfd_extended_context_harvestable.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "fontdatabase.h"
#include "shared/auxdata/aux_harvestable_player.h"
#include "..\shared\g_assert.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_item_array.h"
#include "..\shared\auth_product.h"
// (the set-field find by an AuxDataName: auxdata.h's Find_Valid; BD3, was this file's copy Unknown_Find_Valid)
#include "skillnam.h"

static const char *HarvestableName = "HarvestableResources";	// 0xB82294  // NAME 2: what it holds

// 0x5BF730
void Unknown_5BF730()
{
	Unknown_BE67BC->Load("fa_harvesting.ini");
}

// 0x5BF760
void Unknown_5BF760()
{
	Unknown_BE67BC->Unload("fa_harvesting.ini");
}










// 0x5BF790
RefCountPtr<UIMFDExtendedContextClass> UIMFDExtendedContextHarvestableClass::Create(ClientObjectClass *self, ClientObjectClass *co, MFDInterface *owner)
{


	FAIL_IF(0 == co)
		return(NULL);
	if (!co->Is_Harvestable())
		return(NULL);
	static int prospect_skill_index = SkillNamesDatabase::Get_Index("Prospect");  // NAME 2 builder


	FAIL_IF(-1 == prospect_skill_index)
		return(NULL);
	SpaceClientClass *player = self->Client->As_Space_Client();	// NAME 2 builder: holds self->Client->As_Space_Client()
	FAIL_IF(0 == player)
		return(NULL);
	PlayerAuxDataClass *avatar_aux_data = player->AuxData;  // NAME 2 builder
	FAIL_IF(0 == avatar_aux_data)
		return(NULL);
	const DeltaItemArrayClass<DeltaSkill> *skills = Find_Valid<DeltaItemArrayClass<DeltaSkill> >(avatar_aux_data, "RPGInfo.Skills");	// NAME 2 builder [skills]


	FAIL_IF(0 == skills)
		return(NULL);
	DeltaSkill *skill = (DeltaSkill *)skills->Items[prospect_skill_index];	// NAME 2 builder
	if (skill->Level.Value == 0)
		return(NULL);




	FAIL_IF(0 == co->AuxData)
		return(NULL);
	const DeltaItemArrayClass<DeltaItemContainer> *harvestable_aux_data = Find<DeltaItemArrayClass<DeltaItemContainer> >(co->AuxData, HarvestableName);  // NAME 2 builder




	FAIL_IF(0 == harvestable_aux_data)
		return(NULL);
	if (harvestable_aux_data->Is_Valid()) {
		return(Create_NEW((UIMFDExtendedContextClass *)new UIMFDExtendedContextHarvestableClass(co, owner)));
	}
	return(UIMFDExtendedContextWatchClass<UIMFDExtendedContextHarvestableClass>::Create(harvestable_aux_data, self, co, owner));
}

static inline void Unknown_Clear(std::list<int> &v) { v.clear(); }	// device (D302): inline-helper, holds 0x5BFB00 0x5C0D10 (written out as Slots.clear(): residue 49 in 0x5BFB00; DV5)	// NAME 2 builder: what it does
// (the constructor reads the object's client through the inline ClientObjectClass::Get_Client)
// 0x5BFB00
UIMFDExtendedContextHarvestableClass::UIMFDExtendedContextHarvestableClass(ClientObjectClass *co, MFDInterface *owner) :
	UIMFDExtendedContextStringsClass(co, owner),
	Peek(co->Get_Client(), "HarvestableResources", false),
	UnknownB4(false)
{
	Peek.Attach(co->AuxData);
	Create_Fonts();
	Unknown_Clear(Slots);
	unsigned int count = Peek.SlotCount;
	for (unsigned int slot = 0; slot < count; slot++) {
		if (Has_Contents(slot)) {
			Slots.push_back(slot);
		}
	}
	Update_Index_Map();
	PreviousIndexMap = CurrentIndexMap;
	Set_Texts();
}

// 0x5BFDD0
UIMFDExtendedContextHarvestableClass::~UIMFDExtendedContextHarvestableClass()
{
}

// 0x5BFF10
void UIMFDExtendedContextHarvestableClass::Unknown_08()
{
	UIMFDExtendedContextStringsClass::Unknown_08();
}

// 0x5BFF30
void UIMFDExtendedContextHarvestableClass::Unknown_0C()
{
	UIMFDExtendedContextStringsClass::Unknown_0C();
}

// 0x5BFF50
void UIMFDExtendedContextHarvestableClass::Unknown_10()
{
	if (!Peek.Changed()) {
		return;
	}
	unsigned int count = Peek.SlotCount;
	for (unsigned int slot = 0; slot < count; slot++) {
		if (Peek.Slot_Changed(slot)) {
			std::list<int>::iterator it = std::find(Slots.begin(), Slots.end(), (int)slot);
			if (!Has_Contents(slot)) {
				if (it != Slots.end()) {
					Slots.erase(it);
				}
			} else if (it == Slots.end()) {
				Slots.push_back(slot);
			}
		}
	}
	Update_Index_Map();
	UIMFDExtendedContextStringsClass::Unknown_10();
	PreviousIndexMap = CurrentIndexMap;
}

// 0x5C0110
std::string UIMFDExtendedContextHarvestableClass::Get_String_Name(int index)
{
	char name[32];
	sprintf(name, "TEXT%02d_HARV", index);
	return(std::string(name));
}

// 0x5C0240
bool UIMFDExtendedContextHarvestableClass::Line_Changed(unsigned int line_index)
{












	FAIL_IF(line_index >= CurrentIndexMap.size())
		return(false);
	G_ASSERT(CurrentIndexMap.size() == PreviousIndexMap.size());
	int index = CurrentIndexMap[line_index];
	if (index != PreviousIndexMap[line_index]) {
		return(true);
	}
	if (index == -1) {
		return(false);
	}
	return(Peek.Slot_Changed(index));
}





// 0x5C0350
std::string UIMFDExtendedContextHarvestableClass::Get_Line_Text(unsigned int line_index)
{
	FAIL_IF(line_index >= CurrentIndexMap.size())
		return("");
	int slot = CurrentIndexMap[line_index];
	if (slot == -1) {
		return("");
	}
	int id = Peek.Get_Item_Template_ID(slot);
	if (id == -2) {
		return("");
	}
	if (id == -1) {
		return("");
	}
	ItemTemplateClass *item = Peek.Get_Item(slot, true);	// NAME 2 builder: the slot's item template


	FAIL_IF(0 == item)
		return("");
	int quantity = Peek.Get_Stack_Count(slot);
	if (quantity == 0) {
		return("");
	}
	char text[128];
	sprintf(text, "%s (%d)", item->Get_Name().c_str(), quantity);
	return(std::string(text));
}



// 0x5C0750
bool UIMFDExtendedContextHarvestableClass::Has_Contents(unsigned int slot)
{
	int id = Peek.Get_Item_Template_ID(slot);
	if (id == -2) {
		return(false);
	}
	if (id == -1) {
		return(false);
	}
	ItemTemplateClass *item = Peek.Get_Item(slot, true);	// NAME 2 builder: the slot's item template


	FAIL_IF(0 == item)
		return(false);
	return(Peek.Get_Stack_Count(slot) > 0);
}

static inline void Unknown_Clear(std::vector<int> &v) { v.erase(v.begin(), v.end()); }	// device (D302): inline-helper, holds 0x5C07E0 0x4A0B70 0x5C0F90 0x4A0880 (written out as erase(begin, end): residue 18; as clear(): 62; DV5)	// NAME 1 [v 1] : neutral (D10): keeps std::copy out of line, as the client has it
// 0x5C07E0
void UIMFDExtendedContextHarvestableClass::Update_Index_Map()
{
	Unknown_Clear(CurrentIndexMap);
	unsigned int lines = Get_Line_Count();
	CurrentIndexMap.resize(lines, -1);
	if (Slots.size() >= lines) {
		std::copy(CurrentIndexMap.begin(), CurrentIndexMap.end(), Slots.begin());
	} else {
		std::vector<int>::iterator to = CurrentIndexMap.begin();  // NAME 1 neutral
		int skip = (int)(lines - Slots.size()) / 2;
		while (skip--) {
			to++;
		}
		for (std::list<int>::iterator it = Slots.begin(); it != Slots.end(); ++it) {	// NAME 1 neutral
			*to = *it;
			to++;
		}
	}
}

/*
**	Reconstruction notes
**
**	The unit's own header comes before sclient.h (IM4, run 2026-12-13): it puts vector<int>::operator= at
**	0x5C0970 in the unit's template round, as the client has it (instances follow the order their classes are
**	completed; with the header after auxdata.h it came 0x30 early).
*/
