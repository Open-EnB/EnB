// Earth & Beyond client (reconstruction): app\client\inv_render.cpp, what draws an inventory item's slot
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\inv_render.cpp' at 0xB90220). Notes at the end.
#include <string>
#include "..\shared\g_assert.h"
#include "inv_trade_render.h"
#include "assetmgr.h"
#include "rendobj.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "..\audio\soundlib.h"
#include <stdio.h>
#include "..\shared\money.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static: 0x68BEC0, CRT entry 479)
#include "ui_item_examination_property_router.h"
#include "shared/auxdata/aux_item.h"	// the item family's constructors (0x68FAA0 numbers them)
#include "inv_data_peek.h"	// InvDataPeekClass (InvDataClass::Unknown_688830 / 688850)
#include "item\client_item_property_builder.h"	// ClientItemPropertyBuilderClass (0x521B80)

#include "sclient.h"	// SClient (Get_Target 0x744FE0, the slot +0x28 Get_Avatar, the clock +0x10BC) and co.h's ClientObjectClass
#include "distance_calc_client.h"	// 0x7E6060 / 0x7E6130
#include "..\shared\auth_product.h"

#include "slot_data.h"	// SlotDataClass (InvDataClass's base: Unknown_6A7990 / 6A7A00, Unknown_10)
#include "inv_data.h"	// InvDataClass (Peek_Inv_Data)
// (InvDataClass's client is SpaceClientClass: its slot +0x18 Unknown_18 answers itself, 0x740AC0)

#include "shortcut_range_gauge.h"	// ShortcutRangeGauge (0x6A3D60)
// the zero 0x68E360 compares with: its destructor is the empty 0x68EAC0
class ZeroDurationClass : public DurationClass { public: ZeroDurationClass(__int64 time = 0) : DurationClass(time) {} ~ZeroDurationClass() {} };	// NAME 3 agree qwen+sonnet [ZeroDurationClass, ~Unknown68E360Class 1 neutral]; was Unknown68E360Class: neutral (D10)

#include "..\shared\ro_funcs.h"	// ro_funcs.cpp's
// (money.cpp's free operators: money.h)	// operator!= (0x4F0640, money.cpp's inequality)
class ZeroSecondsClass : public SecondsClass { public: ZeroSecondsClass(__int64 time = 0) : SecondsClass(time) {} ~ZeroSecondsClass() {} };	// NAME 2 builder [ZeroSecondsClass, ~ZeroSecondsClass, time 2]: SecondsClass static with empty atexit dtor (0x68F9F0)

#include "item\client_item_property_special.h"	// ClientItemSpecialProperty (0x68C680 asks Is_Usable)



static const char *_RomanNumerals[] = {	// 0xB90138  // NAME 3 agree qwen+sonnet: the assert at line 1107
	" ", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII", "XIII", "XIV", "XV", "XVI", "XVII", "XVIII", "XIX", "XX"
};

static DurationClass _Unknown_BE6588(3);	// 0xBE6588 ($E 0x68C130)  // NAME 1: neutral (D10)

class ItemPropertyVisitorBaseClass	// NAME 3 agree qwen+sonnet; was Unknown68C5D0Class: neutral (D10): table 0xAFCC74, the visitor with empty slots
{
public:
	virtual void Visit(ClientItemPropertyClass *property) {}		// +0x20 0x68C4A0  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_20
	virtual void Visit(ClientItemPropertyNameClass *property) {}		// +0x1C 0x68C4C0  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_1C
	virtual void Visit(ClientItemPropertyIconClass *property) {}		// +0x18 0x68C4E0  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_18
	virtual void Visit(ClientItemPropertyCategoryClass *property) {}		// +0x14 0x68C500  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_14
	virtual void Visit(ClientItemPropertyTypeClass *property) {}		// +0x10 0x68C520  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_10
	virtual void Visit(ClientItemPropertyDescriptionClass *property) {}		// +0x0C 0x68C540  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_0C
	virtual void Visit(ClientItemPropertyAttributeClass *property) {}		// +0x08 0x68C560  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_08
	virtual void Visit(ClientItemSpecialProperty *property) {}		// +0x04 0x68C5D0  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_04
	virtual void Visit(ClientItemPropertyOptionClass *property) {}		// +0x00 0x68C580  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_00
};

class Unknown68C5A0Class : public UIItemExaminationPropertyRouterBaseClass, public ItemPropertyVisitorBaseClass	// NAME 1: neutral (D10): tables 0xAFCC68, 0xAFCC3C
{
public:
	Unknown68C5A0Class();																	// 0x68C5A0
	virtual void Clear();																	// 0x68C5F0
	virtual void Route(const RefCountPtr<const ClientItemPropertyClass> &property);				// 0x68C610
	virtual void Visit(ClientItemSpecialProperty *property);		// 0x68C680  // NAME 2 builder [property 2]: an overload (the client emits the empty bodies in the reverse of their slots); was Unknown_04

	bool Usable;																			// +0x08  // NAME 1: what 0x68C6B0 does with it
};

// 0x68BF10
InventoryRenderClass::InventoryRenderClass(bool arg) :
	LevelFont(0),
	CountFont(0),
	NextRefreshTime(0),
	Unknown44("All", *(std::allocator<char> *)&arg)
{
	if (arg) LevelFont = new FontSys("INVENTORY_LEVEL", 0, 0);
	CountFont = new FontSys("INVENTORY_COUNT", 0, 0);
}

// 0x68C190
InventoryRenderClass::~InventoryRenderClass()
{
	if (CountFont) {
		CountFont->Remove();
		REF_PTR_RELEASE(CountFont);
	}
	if (LevelFont) {
		LevelFont->Remove();
		REF_PTR_RELEASE(LevelFont);
	}
	if (CannotUseIndicator) {
		CannotUseIndicator->Remove();
		CannotUseIndicator = NULL;
	}
}


















// 0x68C2D0
bool InventoryRenderClass::Init(SlotDataClass *sd, RenderObjClass *robj)
{
	CannotUseIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_noskill"));
	G_ASSERT(CannotUseIndicator);
	return(SlotDataRenderClass::Init(sd, robj));
}

// 0x68C3E0
bool Unknown_68C3E0(SpaceClientClass *space_client, ItemTemplateClass *item, const RefCountPtr<InvDataClass> &data, int slot)	// NAME 1 neutral [space_client 3 agree, item 3 agree, data 1 neutral, slot 1 neutral]: neutral (D10) / neutral
{
	Unknown68C5A0Class visitor;	// NAME 1 [visitor]: neutral
	ClientItemPropertyBuilderClass info(space_client, item, data, slot);	// NAME 1 [info]: neutral
	info.Build(visitor);
	return(visitor.Usable);
}

// 0x68C5A0
Unknown68C5A0Class::Unknown68C5A0Class() : Usable(true)
{
}

// 0x68C5F0
void Unknown68C5A0Class::Clear()
{
	Usable = true;
}
inline void Set_Cannot_Use_Indicator(InventoryRenderClass *render, bool usable) { render->Set_Indicator(!usable, render->CannotUseIndicator); }	// device (D302): inline-helper, holds near miss 0x68C6B0 (res 8; 27 without both layers and the dead read; N5 2026-12-05)	// 0x68C6B0's inline layer (D246: the client calls 0x68EAE0 there, inlines it in 0x68E360)  // NAME 3 agree qwen+sonnet [render 2, usable 2]; was Unknown_Cannot_Use: neutral (D10)
inline void Unknown_Refresh(InventoryRenderClass *render, int level, int count, bool usable, ItemTemplateClass *item) { render->Set_Level(level); render->Set_Count(count); Set_Cannot_Use_Indicator(render, usable); render->Unknown_68EB10(item); }	// device (D302): inline-helper, holds near miss 0x68C6B0 (res 8)	// 0x68C6B0's inline layer  // NAME 1 neutral [render 2, level 2, count 2, usable 2, item 3 agree]: neutral (D10)




















// 0x68C610
void Unknown68C5A0Class::Route(const RefCountPtr<const ClientItemPropertyClass> &property)
{
	FAIL_IF(!property) return;
	const_cast<ClientItemPropertyClass *>(property.Peek())->Accept((ClientItemPropertyVisitorClass *)(ItemPropertyVisitorBaseClass *)this);
}

// 0x68C680
void Unknown68C5A0Class::Visit(ClientItemSpecialProperty *property)	// NAME 1 neutral [property 2]
{
	bool usable = property->Is_Usable();	// NAME 1 [usable]: neutral
	if (!usable) Usable = usable;
}

// NOT EXACT: 0x68C6B0, masked residue 8 (was 27): Get_Roman_Numeral and 0x68EAE0 out of line as the client's through the two layers and one dead read (D272); left: the client releases inv_data through lea ecx,[eax+0x18] and loads level after the release
// 0x68C6B0
void InventoryRenderClass::Update_Render(bool force)
{
	FAIL_IF(!Peek_Inv_Data()->Get_Client()) return;
	SpaceClientClass *space_client = Peek_Inv_Data()->Get_Client()->As_Space_Client();	// NAME 3 agree qwen+sonnet: its slot
	int slot = Get_Slot();
	int count = 0;	// NAME 1 [count, usable, item, level, data, other, item_level, now]: neutral
	bool usable = true;
	ItemTemplateClass *item = 0;	// NAME 3 agree qwen+sonnet
	int level = 0;
	if (slot != -1) {
		InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();  // NAME 2 builder: what it holds
		item = data->Get_Item(slot, false);
		if (!data->Status) {
			force = true;
		}
		if (item) {
			count = data->Get_Stack_Count(slot);
			if (!data->Status) {
				force = true;
			}
			data = Peek_Inv_Data()->Unknown_688850();
			ItemTemplateClass *other = data->Get_Item(slot, false);	// NAME 2 builder: the other list's item template
			if (!data->Status) {
				force = true;
			}
			if (other) {
				count = data->Get_Stack_Count(slot);
				if (!data->Status) {
					force = true;
				}
			}
			int item_level = item->TechLevel;	// NAME 2 builder
			DurationClass now(space_client->CurrentTime);  // NAME 2 builder
			if (force || NextRefreshTime.Time > now.Time) {
				RefCountPtr<InvDataClass> inv_data = Create_Peek(Peek_Inv_Data());	// NAME 2 builder: the inventory data, held for the usable test
				usable = Unknown_68C3E0(space_client, item, inv_data, slot);
				NextRefreshTime = now.Time + _Unknown_BE6588.Time * 1000;
				level = item_level;
			}

		}
	}
	if (force) {
		Unknown_Refresh(this, level, count, usable, item); CannotUseIndicator.Peek();	// device (D302): dead read, holds near miss 0x68C6B0 (res 8; 18 without it: Set_Indicator 0x68EAE0 inlines; N5 2026-12-05)



	}

	SlotDataRenderClass::Update_Render(force);
}

// 0x68CBA0
TextureClass *InventoryRenderClass::Unknown_34()
{
	int slot = Unknown20;
	if (slot != -1) {
		InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688850();  // NAME 2 builder: what it holds
		ItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 3 agree qwen+sonnet
		if (item) {
			return(item->Get_Icon_Texture());
		}
		data = Peek_Inv_Data()->Unknown_688830();
		item = data->Get_Item(slot, false);
		if (item) {
			return(item->Get_Icon_Texture());
		}
	}
	return(0);
}







static inline bool Unknown_Has_Value(float value) { return(value != -1.0f); }	// device (D302): inline-helper, holds 0x68CCC0	// 0x68CCC0's inline for its two structure tests (D272: no bytes of its own; with both tests through it VC6 computes _N + _Len and stores _Eos at [ebx+eax] in the nine inlined appends as the client, with one or none it keeps the source order)  // NAME 1 [value 2]: neutral (D10)
// (0x68CCC0: exact with Unknown_Has_Value; the cases in the client's order 0, -1, 4, 0x40, 0x80: its tables 0x68D3B0 / 0x68D398; the Quality line tests structure as the client does)
// 0x68CCC0
const char *InventoryRenderClass::Unknown_28(std::string *string)
{
	FAIL_IF(!string) return(0);
	SlotDataRenderClass::Unknown_28(string);
	InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();  // NAME 2 builder: what it holds
	int slot = Get_Slot();
	ItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 3 agree qwen+sonnet
	if (item) {
		*string += item->Get_Name();
		*string += "\n";
		char buffer[32];	// NAME 1 [buffer, structure, quality, price, cost, type]: neutral
		float structure = data->Get_Structure(slot);
		if (Unknown_Has_Value(structure)) {
			sprintf(buffer, "Structure %0.0f%%\n", structure * 100.0f);
			*string += buffer;
		}
		float quality = data->Get_Quality(slot);
		if (Unknown_Has_Value(structure)) {
			sprintf(buffer, "Quality %0.0f%%\n", quality * 100.0f);
			*string += buffer;
		}
		MoneyType price = data->Get_Price(slot);	// NAME 2 builder
		if (operator!=(price, MoneyType(-1)) && operator!=(price, MoneyType(0))) {
			_snprintf(buffer, sizeof(buffer), "Price %s\n", price.Amount_As_Text(true).c_str());
			*string += buffer;
		}
		if (item->Get_Item_Type() == 13) {
			float cost = data->Get_Average_Cost(slot);
			if (cost != 0.0f) {
				_snprintf(buffer, sizeof(buffer), "Avg. Cost %1.1f\n", cost);
				*string += buffer;
			}
		}
	} else {
		int type = data->Get_Mount_Type(slot);
		switch (type) {
			case 0:
				*string += "Unused Slot\n";
				break;
			case -1:
				*string += "Empty Slot\n";
				break;
			case 4:
				*string += "Shields Slot\n";
				break;
			case 0x40:
				*string += "Engine Slot\n";
				break;
			case 0x80:
				*string += "Reactor Slot\n";
				break;
			default:
				if (type & 0x1C022) {
					*string += "Weapon Slot\n";
				} else if (type & 0x20809) {
					*string += "Device Slot\n";
				} else {
					*string += "Empty Slot\n";
				}
				break;
		}
	}
	return("NORMAL_SLOT");
}




















// 0x68D620
InvDataClass *InventoryRenderClass::Peek_Inv_Data()
{
	SlotDataClass *sd = SlotData;
	FAIL_IF(!sd) return(0);

	InvDataClass *id = sd->Unknown_10();
	G_ASSERT(id);
	return(id);
}

// 0x68D690
int InventoryRenderClass::Set_Sort_Level(int level)
{
	int result = SlotDataRenderClass::Set_Sort_Level(level);
	if (result) {
		result--;
	}
	Unknown_496730(LevelFont, result, 0);
	Unknown_496730(CountFont, result, 0);
	Unknown_496730(CannotUseIndicator.Peek(), result, 0);
	return(result);
}

// 0x68D700
void InventoryRenderClass::Set_Level(int value)
{
	if (LevelFont) {
		if (value > 0) {
			LevelFont->Set_Text(0, "%s", Get_Roman_Numeral(value));
			Add_Sub_Object(LevelFont);
		} else {
			Remove_Sub_Object(LevelFont);
		}
	}
}

// 0x68D790
void InventoryRenderClass::Set_Count(int count)
{
	if (count > 1) {
		CountFont->Set_Text(0, "%d", count);
		Add_Sub_Object(CountFont);
	} else {
		Remove_Sub_Object(CountFont);
	}
}

// 0x68D7E0
int InventoryRenderClass::Unknown_68D7E0(int slot)
{
	InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();  // NAME 2 builder: what it holds
	ItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 3 agree qwen+sonnet
	if (item) {
		return(item->MaxStack);
	}
	return(1);
}

// 0x68D870
InvItemRenderClass::InvItemRenderClass() :
	InventoryRenderClass(true),
	Unknown58(0),
	TemplateID(-1)
{
}

// 0x68D8E0
InvItemRenderClass::~InvItemRenderClass()
{
}

// 0x68D900
void InvItemRenderClass::Set_Count(int count)
{
	if (Unknown58 > 1) {
		CountFont->Set_Text(0, "%d", Unknown58);
		Add_Sub_Object(CountFont);
	} else {
		Remove_Sub_Object(CountFont);
	}
}

// 0x68D950
void InvItemRenderClass::Set_Slot(int slot)
{
	TemplateID = Peek_Inv_Data()->Unknown_688830()->Get_Item_Template_ID(slot);
	SlotDataRenderClass::Set_Slot(slot);
}

// 0x68D9E0
void InvItemRenderClass::Update_Render(bool force)
{
	if (TemplateID != -1) {
		if (Unknown_68DA20(force)) {
			force = true;
		}
		InventoryRenderClass::Update_Render(force);
	}
}

// 0x68DA20
bool InvItemRenderClass::Unknown_68DA20(bool force)
{
	InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();  // NAME 2 builder: what it holds
	if (force || data->Changed()) {
		int old_count = Unknown58;
		int old_slot = Unknown20;
		int new_slot = -1;
		Unknown58 = 0;
		int count = Peek_Inv_Data()->Unknown_6A7990();
		for (int i = 0; i < count; i++) {
			int id = Peek_Inv_Data()->Unknown_6A7A00(i);
			if (data->Get_Item_Template_ID(id) == TemplateID) {
				Unknown58 = data->Get_Stack_Count(id) + Unknown58;
				new_slot = id;
			}
		}
		if (Unknown58 != old_count || new_slot != old_slot) {
			SlotDataRenderClass::Set_Slot(new_slot);
			return(true);
		}
	}
	return(false);
}

// 0x68DC20
InvEquipRenderClass::InvEquipRenderClass() :  // NAME 2 builder
	InventoryRenderClass(false),
	RangeGauge(0),
	Unknown70(0),
	Distance(-1.0f), ReadyTime(0), Unknown80(0),
	Unknown84(0x100),
	FirstUpdate(true)
{
}

// 0x68DCC0
bool InvEquipRenderClass::Init(SlotDataClass *sd, RenderObjClass *robj)  // NAME 2 d24 [sd 1, robj 2]
{
	if (!InventoryRenderClass::Init(sd, robj)) {
		return(false);
	}













































	OnIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("itemon"));
	G_ASSERT(OnIndicator);

	OutOfAmmoIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_noammo"));
	G_ASSERT(OutOfAmmoIndicator);

	ValidityIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_dark"));
	G_ASSERT(ValidityIndicator);

	WrongTargetTypeIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_noskill"));
	G_ASSERT(ValidityIndicator);

	RechargeIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_timer"));
	G_ASSERT(RechargeIndicator);
	RenderObjClass *mesh = Mesh;
	if (mesh) {
		RangeGauge = new ShortcutRangeGauge(*mesh);
	}
	return(true);
}

// 0x68E120
InvEquipRenderClass::~InvEquipRenderClass()  // NAME 2 builder
{
	delete RangeGauge;
	RangeGauge = 0;
	if (OnIndicator) {
		OnIndicator->Remove();
		OnIndicator = NULL;
	}
	if (OutOfAmmoIndicator) {
		OutOfAmmoIndicator->Remove();
		OutOfAmmoIndicator = NULL;
	}
	if (ValidityIndicator) {
		ValidityIndicator->Remove();
		ValidityIndicator = NULL;
	}
	if (WrongTargetTypeIndicator) {
		WrongTargetTypeIndicator->Remove();
		WrongTargetTypeIndicator = NULL;
	}
	if (RechargeIndicator) {
		RechargeIndicator->Remove();
		RechargeIndicator = NULL;
	}
}

// 0x68E340
void InvEquipRenderClass::Unknown_3C()  // NAME 1 neutral: sets FirstUpdate
{
	FirstUpdate = true;
}














































// 0x68E360 (exact: force parameter reused for recharge-done state after bool update = force; removes invented local bool done)
// 0x68E360
void InvEquipRenderClass::Update_Render(bool force)  // NAME 2 d24 [force 2]
{
	static ZeroDurationClass _Zero;	// 0xBE65A8  // NAME 1: neutral (D10)
	DurationClass previous = ReadyTime;	// NAME 1 [previous, flag, sclient, slot, target, self, data, state, moved, kind, type, ammo, weapon, device, now, wrong, sound]: neutral
	ReadyTime = _Zero;
	Distance = -1.0f;
	bool flag = false;
	FAIL_IF(!Peek_Inv_Data()->Get_Client()) return;
	SpaceClientClass *sclient = Peek_Inv_Data()->Get_Client()->As_Space_Client();	// NAME 2 builder: holds Peek_Inv_Data()->Get_Client()->As_Space_Client()
	FAIL_IF(!sclient) return;
	InventoryRenderClass::Update_Render(force);
	int slot = Unknown20;
	if (slot == -1) {
		if (force) {
			Set_Indicator(false, OnIndicator);
			Set_Indicator(false, ValidityIndicator);
			Set_Indicator(false, OutOfAmmoIndicator);
			Set_Indicator(false, WrongTargetTypeIndicator);
			Set_Indicator(false, RechargeIndicator);
		}
		return;
	}
	ClientObjectClass *target = sclient->Get_Target();
	if (target) {
		ClientObjectClass *self = sclient->Get_Avatar();
		if (self) {
			Distance = Unknown_7E6060(target, self);
		}
		if (target->Is_Ship() && !target->Unknown_6F5A40()) {
			flag = true;
		}
	}
	InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();  // NAME 2 builder: what it holds
	unsigned state = data->Get_Item_State(slot);
	unsigned moved = data->Get_Effect_Validity(slot);
	unsigned kind = data->Get_Effect_Targets(slot);
	ItemTemplateClass *item = data->Get_Item(slot, true);	// NAME 3 agree qwen+sonnet
	int type = item ? item->ItemType : -1;	// NAME 2 builder: the item type
	bool weapon = false;
	bool device = false;
	int mode;



















	switch (type) {
		case 1:
		case 5:
		case 14:
		case 15:
		case 16:
		case 17:
			weapon = true;
			Unknown70 = data->Get_Target_Range(slot);
			if (!(state & 0x36)) {
				mode = (state & 0x800) ? 1 : 2;
			} else {
				mode = 0;
			}
			break;
		case 0:
		case 2:
		case 6:
		case 7:
		case 8:
		case 11:
		case 12:
			if (data->Get_Effect_Usage(slot) & 5) {
				device = true;
				if (data->Get_Effect_Targets(slot) & 0x44) {
					Unknown70 = data->Get_Effect_Range(slot);
				}
				if (!(moved & 0x3F8)) {
					mode = ((kind & 0x34) != 0) ? 2 : 0;
				} else {
					mode = 0;
				}
			} else {
				mode = 0;
			}
			break;
		case -1:
			mode = 0;
			break;
		default:
			G_ASSERT(0);
			mode = 0;
			break;
	}

	RangeGauge->Update(Distance, Unknown70, mode, flag);
	DurationClass now(sclient->CurrentTime);  // NAME 2 builder
	ReadyTime = data->Get_Ready_Time(slot);
	bool update = force;	// NAME 1 [update]: neutral

	if (ReadyTime.Time <= now.Time || (ReadyTime == _Zero)) {
		ReadyTime = _Zero;
		if (previous != _Zero) {
			update = true;
		}
		force = true;
	} else {
		ReadyTime -= now;
		if (previous == _Zero) {
			update = true;
		}
		force = false;
	}
	if (Unknown80 != state) {
		update = true;
	}
	if ((!device || Unknown84 == moved) && !update) {
		return;
	}
	bool on = (state & 1) != 0; bool was = (Unknown80 & 1) != 0;	// NAME 2 builder [on, was]: the state's on bit, now and in the state shown before
	if (FirstUpdate && was != on) {
		FirstUpdate = false;
		switch (type) {
			case 1:
			case 5:
			case 14:
			case 15:
			case 16:
			case 17:
				if (on) SoundLibrary::Play_2D_Sound("shortcut_activate_weapon.wav", 2); else SoundLibrary::Play_2D_Sound("shortcut_deactivate_weapon.wav", 2);
				break;
			case 0:
			case 12:
				if (on) SoundLibrary::Play_2D_Sound("shortcut_activate_ability_sn_1.wav", 2); else SoundLibrary::Play_2D_Sound("shortcut_deactivate_ability.wav", 2);
				break;
		}
	}
	Unknown80 = state;
	Unknown84 = moved;
	Set_Indicator(on, OnIndicator);
	Set_Indicator((Unknown80 & 8) == 8, OutOfAmmoIndicator);
	Set_Indicator(!force, RechargeIndicator);
	bool ready = false;	// NAME 3 agree qwen+sonnet: neutral
	bool wrong = false;
	if (weapon) {
		ready = (Unknown80 & 0x680) == 0;
		wrong = (Unknown80 & 2) != 0;
	} else if (device) {
		unsigned flags = data->Get_Effect_Validity(slot);	// NAME 1 [flags]: neutral
		ready = (flags == 0 && ReadyTime == _Zero);
		wrong = (flags & 0x70) != 0;
	}
	Set_Indicator(!ready, ValidityIndicator);
	Set_Indicator(wrong, WrongTargetTypeIndicator);
}

// 0x68EAE0
void InventoryRenderClass::Set_Indicator(bool on, const RefCountPtr<RenderObjClass> &robj)
{
	if (on) {
		Add_Sub_Object(robj.Peek());
	} else {
		Remove_Sub_Object(robj.Peek());
	}
}

// 0x68EB10
void InventoryRenderClass::Unknown_68EB10(ItemTemplateClass *item)
{
	int type = -1;	// NAME 1 [type, texture, group, kind, sub_kind, name]: neutral
	if (item) {
		type = item->Get_Item_Type();
	}
	Set_Mask(false);
	RefCountPtr<TextureClass> texture;
	switch (type) {
		case 10:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_red.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Ammo") {
				Set_Mask(true);
			}
			break;
		case 14:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_red.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Beams") {
				Set_Mask(true);
			}
			break;
		case 15:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_red.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Missile Launchers") {
				Set_Mask(true);
			}
			break;
		case 16:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_red.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Projectile Launchers") {
				Set_Mask(true);
			}
			break;
		case 6:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_grey.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Engines") {
				Set_Mask(true);
			}
			break;
		case 7:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_grey.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Reactors") {
				Set_Mask(true);
			}
			break;
		case 2:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_grey.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Shields") {
				Set_Mask(true);
			}
			break;
		case 11:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_grey.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Devices") {
				Set_Mask(true);
			}
			break;
		case 18:
			texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_blue.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
			if (Get_Filter() != "All" && Get_Filter() != "Overrides") {
				Set_Mask(true);
			}
			break;
		case 13:
		{
			int category = item->Category;	// NAME 2 builder: the field it reads; was group
			int subcategory = item->Subcategory;	// NAME 2 builder: the field it reads; was kind
			int flags = item->Flags;	// NAME 2 builder: the field it reads; was sub_kind
			std::string name(item->Name);  // NAME 2 builder: what it holds
			if (flags == 0x88) {
				texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_green.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
				if (Get_Filter() != "All" && Get_Filter() != "Trade Goods") {
					Set_Mask(true);
				}
			} else if (flags == 0x80 && (category == 0x50 || (category == -1 && subcategory == -1))) {
				texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_yellow.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
				if (Get_Filter() != "All" && Get_Filter() != "Resources") {
					Set_Mask(true);
				}
			} else {
				texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_brown.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
				if (Get_Filter() != "All" && Get_Filter() != "Components") {
					Set_Mask(true);
				}
			}
			break;
		}
	}
	Unknown_6A8A40(texture.Peek());
}



















































































































// 0x68F510
const char *InvEquipRenderClass::Unknown_28(std::string *string)  // NAME 1 neutral [string 1]
{
	static ZeroDurationClass _Zero;	// 0xBE65B8  // NAME 1: neutral (D10)
	FAIL_IF(!string) return(0);
	InventoryRenderClass::Unknown_28(string);
	char buffer[256];	// NAME 1 [buffer, seconds, whole, ms, hours, rest, minutes, s, m, h]: neutral
	if (Distance > 0.0f) {
		sprintf(buffer, "Range: %.2fk / %.2fk\n", Distance * 0.001f, Unknown70 * 0.001f);
		*string += buffer;
	}
	if (ReadyTime != _Zero) {
		static ZeroSecondsClass one_second(1);	// 0xBE6598  // NAME 3 agree qwen+sonnet; was _One: neutral (D10)
		SecondsClass whole;	// NAME 2 builder: whole seconds of ReadyTime
		const SecondsClass *seconds;	// NAME 2 builder: clamped to at least one second
		if (static_cast<const MillisecondsClass &>(ReadyTime) < MillisecondsClass(one_second)) {
			seconds = &one_second;
		} else {
			whole = SecondsClass(ReadyTime);
			seconds = &whole;
		}
		MillisecondsClass ms(*seconds);	// NAME 2 builder: clamped duration in milliseconds
		HoursClass hours(ms);	// NAME 2 builder: whole hours component
		ms -= MillisecondsClass(hours);
		MinutesClass minutes(ms);	// NAME 2 builder: whole minutes component
		SecondsClass secs(ms - MillisecondsClass(minutes));	// NAME 2 builder: remaining seconds component
		int s = secs.Get();	// NAME 2 builder: seconds count
		int m = minutes.Get();	// NAME 2 builder: minutes count
		int h = hours.Get();	// NAME 2 builder: hours count
		if (h) {
			sprintf(buffer, "Time: %d:02%d:02%d\n", h, m, s);
		} else if (m) {
			sprintf(buffer, "Time: %d:02%d\n", m, s);
		} else if (s == 1) {
			sprintf(buffer, "Time: 1 second\n");
		} else {
			sprintf(buffer, "Time: %d seconds\n", s);
		}
		*string += buffer;
	}
	return("WEAPON_ON");
}














































// 0x68FA30
const char *Get_Roman_Numeral(int value)
{
	FAIL_IF(value < 0) return("?");
	FAIL_IF(value >= (sizeof(_RomanNumerals) / sizeof(char *))) return("?");
	return(_RomanNumerals[value]);
}

/*
**	Reconstruction notes. The client's file per its asserts ('e:\build\beta\G\app\Client\inv_render.cpp' at 0xB90220;
**	lines 119-1107), its object 0x68BF10-0x68FB4A: `<string>`'s initialiser and its atexit (0x68FB10, 0x68FB40) end it.
**	0x68FB60 on is inv_trade_render.cpp's (0x68FE10 has its __FILE__), where its constructor and destructor now are (D209, P-IR3-1 (b)).
**	0x68BF10 copies its allocator from the argument's own slot (`mov al,[esp+0x28]`), then tests that byte: hence the cast
**	in Unknown44's initialiser, and no stack slot of the temporary. Get_Roman_Numeral (0x68FA30) sits on the asserts' lines and inlines
**	into the earlier 0x68D700, where `value > 0` folds the first FAIL_IF away (line 1106 has no string reference there).
**	Unknown38 and Unknown78 are DurationClass: as a __int64 member 0x68BF10's store hoists; Unknown78 at +0x78 keeps +0x74's store in order at 0x68DC20.
**	0x68C3E0 has no caller: 0x68C6B0 inlines it. ItemPropertyVisitorBaseClass: the visitor's table 0xAFCC74 has empty slots, 0xAEE6DC's forward; its
**	declared base (D137) is not ClientItemPropertyVisitorClass, whose table 0x68C5A0 does not store: hence the cast in Route.
**	Accessors matter here: VC6's inline budget in the long functions moved to the client's only with Get_Slot, Get_Type, Get_Name (0x68CCC0)
**	and Get_Filter (0x68EB10, exact): without them the early compares and appends inline where the client calls them.
**	The statics with the empty destructors 0x68EAC0, 0x68FA10: ZeroDurationClass. 0x68FAA0 and 0x68FAE0 are another header's initialisers, not rebuilt
**	(0x68FAE0 was credited by the range while 0x68FB60 / 0x68FC80 sat here; its loss is the user's (D209, P-IR3-1 (b)). Lead: the
**	header of the enum statics 0xBE3B44 / 0xC416A8 / 0xC41658).
*/
