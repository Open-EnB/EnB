// Earth & Beyond client (reconstruction): app\client\inv_data_peek.cpp, a view of an inventory list
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\inv_data_peek.cpp' at 0xB8FFCC). Notes at the end.

#include "..\shared\auxdata\aux_item.h"	// the item family's constructors (0x68B280 numbers them); <string.h> through aux_roots.h
#include "inv_data_peek.h"

static const char *ItemFieldNames[14] = {	// 0xB8FEB4  // NAME 2: describes what it does
	"ItemTemplateID", "StackCount", "Price", "AveCost", "Structure", "ReadyTime", "TargetRange", "ItemState",
	"Quality", "InstanceInfo", "InstanceActivatedEffectInfo", "InstanceEquipEffectInfo", "BuilderName", "Effects"
};

#include "..\common\item_template.h"	// Find_Item_Template (0x8318B0): client.h's item template

// 0x689A80
InvDataPeekClass::InvDataPeekClass(ClientClass *client, const char *name, bool mounts) :
	Client(client),
	Name(name),
	List(0),
	HasMounts(mounts),
	Mounts(0),
	SlotCount(0),
	Status(2)
{
	Update_Fields();
}

// 0x689AD0
InvDataPeekClass::~InvDataPeekClass()
{
	Client = 0;
	List = 0;
	SlotCount = 0;
	Update_Fields();
}

















































// 0x689AF0
void InvDataPeekClass::Attach(AuxDataClass *root)
{
	List = 0;
	SlotCount = 0;
	Mounts = 0;
	if (root && Name.Get_String()[0]) {
		const AuxDataName &name = Name;
		DeltaLookup *lookup = root->Get_Lookup();	// NAME 2 builder
		DeltaItem *d = lookup->Find(name);  // NAME 1 neutral [d]
		if (d) {
			List = d->As_Container();
			if (List) {
				SlotCount = List->Items.size();
			}
		}
		if (HasMounts) {
			Mounts = Find_Valid<DeltaArray<InvSlotStruct> >(root, "Inventory.Mounts");


			G_ASSERT(Mounts);
		}
	}
	Update_Fields();
}

// 0x689C30
bool InvDataPeekClass::Changed()
{
	if (!List) {
		return(false);
	}
	return(List->Is_Changed());
}

// 0x689C60
bool InvDataPeekClass::Slot_Changed(int slot)
{
	DeltaContainer *d = Get_Slot_Container(slot);
	if (!d) {
		return(false);
	}
	return(d->Is_Changed());
}

// 0x689CA0
int InvDataPeekClass::Get_Item_Template_ID(int slot) { return(Get_Field_Value(slot, 0, -2)); }

// 0x689D20
int InvDataPeekClass::Get_Stack_Count(int slot) { return(Get_Field_Value(slot, 1, 0)); }

// 0x689DA0 (Peek_Object out of line at 0x689E20)
MoneyType InvDataPeekClass::Get_Price(int slot) { return(Peek_Object(slot, 2, MoneyType())); }	// NAME 2 builder

// 0x689F10
float InvDataPeekClass::Get_Average_Cost(int slot) { return(Get_Field_Value(slot, 3, 0.0f)); }

// 0x689F90
float InvDataPeekClass::Get_Structure(int slot) { return(Get_Field_Value(slot, 4, 0.0f)); }

// 0x68A010
float InvDataPeekClass::Get_Quality(int slot) { return(Get_Field_Value(slot, 8, 0.0f)); }









// D302 device: the dead std::allocator<char>().max_size() in the fail block is not the client's: a codeless device that puts the inlined std::string(NULL)'s terminator store at [ebx + ecx] as the client
// 0x68A090
std::string InvDataPeekClass::Get_Instance_Info(int slot)
{
	DeltaString *encoded_info_delta_string = safe_cast<DeltaString>(Get_Field(slot, 9));	// NAME 2 builder
	FAIL_IF(!encoded_info_delta_string) { std::allocator<char>().max_size(); return(NULL); }	// device (D302): dead-read, holds 0x68A090 (GD2 2026-12-06 measure: nodev res 1 _Eos [ecx+ebx])
	return(encoded_info_delta_string->Get());
}
// D302 device: the dead std::allocator<char>().max_size() in the fail block is not the client's: a codeless device that puts the inlined std::string(NULL)'s terminator store at [ebx + ecx] as the client
// 0x68A270
std::string InvDataPeekClass::Get_Activated_Effect_Info(int slot)
{
	DeltaString *encoded_effect_values_string = safe_cast<DeltaString>(Get_Field(slot, 10));	// NAME 2 builder
	FAIL_IF(!encoded_effect_values_string) { std::allocator<char>().max_size(); return(NULL); }	// device (D302): dead-read, holds 0x68A270 (GD2 2026-12-06 measure: nodev res 1 _Eos [ecx+ebx])
	return(encoded_effect_values_string->Get());
}
// D302 device: the dead std::allocator<char>().max_size() in the fail block is not the client's: a codeless device that puts the inlined std::string(NULL)'s terminator store at [ebx + ecx] as the client
// 0x68A450
std::string InvDataPeekClass::Get_Equip_Effect_Info(int slot)
{
	DeltaString *encoded_effect_values_string = safe_cast<DeltaString>(Get_Field(slot, 11));	// NAME 2 builder
	FAIL_IF(!encoded_effect_values_string) { std::allocator<char>().max_size(); return(NULL); }	// device (D302): dead-read, holds 0x68A450 (GD2 2026-12-06 measure: nodev res 1 _Eos [ecx+ebx])
	return(encoded_effect_values_string->Get());
}

// 0x68A630
float InvDataPeekClass::Get_Effect_Range(int slot)
{
	DeltaItemEffectContainer *di = (DeltaItemEffectContainer *)Get_Field(slot, 13);  // NAME 1 neutral: the field the aux lookup found (named by its type)
	FAIL_IF(!di) return(0);
	return(di->Range.Value);
}

// 0x68A680
EffectGeneratorUsageBF InvDataPeekClass::Get_Effect_Usage(int slot)
{
	DeltaItemEffectContainer *di = (DeltaItemEffectContainer *)Get_Field(slot, 13);  // NAME 1 neutral: the field the aux lookup found (named by its type)
	if (!di) return(EFFECT_USAGE_NONE);
	return(di->Usage.Value);
}

// 0x68A6B0
TargetGeneratorSummaryBF InvDataPeekClass::Get_Effect_Targets(int slot)
{
	DeltaItemEffectContainer *di = (DeltaItemEffectContainer *)Get_Field(slot, 13);  // NAME 1 neutral: the field the aux lookup found (named by its type)
	if (!di) return(TARGET_SUMMARY_NONE);
	return(di->Targets.Value);
}

// 0x68A6E0
GameActionValidityBitFlag InvDataPeekClass::Get_Effect_Validity(int slot)
{
	DeltaItemEffectContainer *di = (DeltaItemEffectContainer *)Get_Field(slot, 13);  // NAME 1 neutral: the field the aux lookup found (named by its type)
	if (!di) return(GAME_ACTION_VALIDITY_OTHER);
	return(di->Validity.Value);
}





























// 0x68A720
DurationClass InvDataPeekClass::Get_Ready_Time(int slot)
{
	DeltaItem *d = Get_Field(slot, 5);  // NAME 1 neutral [d]
	if (d) {
		if (d->Unknown04 == DeltaTemplate<DurationClass>::UnknownGlobal)
			return(((DeltaTemplate<DurationClass> *)d)->Value);
		G_ASSERT(false);
	}
	Status = 2;
	return(DurationClass(0));
}

// 0x68A7C0
float InvDataPeekClass::Get_Target_Range(int slot) { return(Get_Field_Value(slot, 6, 0.0f)); }

// 0x68A840
ItemStateEnum InvDataPeekClass::Get_Item_State(int slot) { return(Get_Field_Value(slot, 7, ITEM_STATE_NONE)); }  // NAME 2 builder [slot 2]: as the header



// D302 device: the dead std::allocator<char>().max_size() in the fail block is not the client's: a codeless device that puts the inlined std::string(NULL)'s terminator store at [ebx + ecx] as the client
// 0x68A8C0
std::string InvDataPeekClass::Get_Builder_Name(int slot)
{
	DeltaString *encoded_info_delta_string = safe_cast<DeltaString>(Get_Field(slot, 12));	// NAME 2 builder
	FAIL_IF(!encoded_info_delta_string) { std::allocator<char>().max_size(); return(NULL); }	// device (D302): dead-read, holds 0x68A8C0 (GD2 2026-12-06 measure: nodev res 1 _Eos [ecx+ebx])
	return(encoded_info_delta_string->Get());
}












// 0x68AAA0
ItemTemplateClass *InvDataPeekClass::Get_Item(int slot, bool flag)	// NAME 2 builder [slot 2, flag 1]: what it returns; flag lets the Null Item (-1) through
{
	int id = Get_Field_Value(slot, 0, -2);
	if (Status == 2) return(0);
	if (id == -2) return(0);
	if (id == -1 && !flag) return(0);
	ItemTemplateClass *item = Find_Item_Template(id, Client);	// NAME 2 builder
	if (item) return(item);
	G_ASSERT(false);
	return(Find_Item_Template(-1, Client));
}

// 0x68AB80
const InvSlotStruct *InvDataPeekClass::Get_Mount(int slot)
{
	Status = 2;
	if ((unsigned int)slot < SlotCount) {
		if (Mounts) {
			const InvSlotStruct *m = &Mounts->Get_Value(slot);	// NAME 1 neutral: a filler name
			Status = Mounts->Get_Item(slot)->Is_Changed() ? 0 : 1;
			return(m);
		}
		Status = 1;
	}
	return(0);
}

// 0x68AC50
int InvDataPeekClass::Get_Mount_Type(int slot)
{
	const InvSlotStruct *m = Get_Mount(slot);	// NAME 1 neutral: a filler name
	if (m) return(m->I00);
	if (Get_Field_Value(slot, 0, -2) == -2) return(0);
	return(-1);
}

// 0x68AD80
int InvDataPeekClass::Get_Mount_I08(int slot)
{
	const InvSlotStruct *m = Get_Mount(slot);	// NAME 1 neutral: a filler name
	if (m) return(m->I08);
	return(-1);
}

// 0x68AE50
int InvDataPeekClass::Get_Mount_I04(int slot)
{
	const InvSlotStruct *m = Get_Mount(slot);	// NAME 1 neutral: a filler name
	if (m) return(m->I04);
	return(-1);
}







// 0x68AF20
DeltaContainer *InvDataPeekClass::Get_Slot_Container(int slot)
{
	Status = 2;
	if (!List) return(0);
	if ((unsigned int)slot >= SlotCount) return(0);
	DeltaItem *ditem = List->Items[slot];  // NAME 2 builder [ditem]
	FAIL_IF(!ditem) return(0);
	DeltaContainer *dcont = ditem->As_Container();

	FAIL_IF(!dcont) return(0);
	if (dcont->Is_Valid()) {
		Status = (dcont->Is_Changed()) ? 0 : 1;
	}
	return(dcont);
}



// 0x68AFF0
DeltaItem *InvDataPeekClass::Get_Field(int slot, int field)  // NAME 2 builder [slot, field]
{
	Status = 2;
	int index = FieldIndex[field];
	if (index == -1) {
		return(0);
	}
	DeltaContainer *dcont = Get_Slot_Container(slot);
	if (!dcont) {
		return(0);
	}
	DeltaItem *ditem = dcont->Items[index];  // NAME 2 builder [ditem]
	FAIL_IF(!ditem) {
		Status = 2;
		return(0);
	}
	if (ditem->Is_Valid()) {
		Status = (ditem->Is_Changed()) ? 0 : 1;
		return(ditem);
	}
	Status = 2;
	return(ditem);
}








// 0x68B0C0
void InvDataPeekClass::Update_Fields()
{
	for (int f = 0; f < 14; f++) FieldIndex[f] = -1;
	if (List) {
		DeltaItem *ditem = List->Items[0];  // NAME 2 builder [ditem]
		FAIL_IF(!ditem) return;
		DeltaContainer *dcont = ditem->As_Container();

		FAIL_IF(!dcont) return;
		int count = dcont->Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			ditem = dcont->Items[i];


			FAIL_IF(!ditem) continue;
			const char *field_name = ditem->Name.Get_String();



			FAIL_IF(!field_name) continue;
			for (int j = 0; j < 14; j++) {
				if (strcmp(field_name, ItemFieldNames[j]) == 0) {
					FieldIndex[j] = i;
					break;
				}
			}
		}
	}
}

/*
**	Notes.
**	Object 0x689A20-0x68B35F: opened by permstr.h's _PermStringInit (0x689A20), closed by <string>'s initialiser after
**	Update_Fields. The fourteen field getters read the slot's DeltaItemContainer / DeltaEquipItemClass (aux_roots.h) by
**	the field's position, found once per Attach by name (Update_Fields); the four string getters are one pattern written
**	four times (their FAIL_IF texts differ: Get_Builder_Name repeats Get_Instance_Info's), not a template.
*/


