// Earth & Beyond client (reconstruction): app\Client\ui_trade.cpp. Notes at the end of the file.


#include <stdio.h>
#include <string.h>
#include "ui_trade.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_uimesh.h"
#include "fontmanager.h"
#include "gd_slot_data.h"
#include "inv_trade_render.h"
#include "option.h"
#include "slot_data.h"
#include "inv_data.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\lookup.h"
#include "..\shared\auxdata\delta_money.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"

#include "..\common\itemtype.h"	// Trade_Category_Names (0xBAE854): the categories' names ('Devices', ...)
// (money.cpp's free operators: money.h)	// money.cpp's operators: != 0x4F0640, < 0x4F0680, * 0x4F0580 / 0x4F05C0, + 0x4F0500























#include <hash_set.h>
#include "texture.h"
#include "gd_proxy.h"
#include "gd_slider.h"
#include "..\audio\soundlib.h"
#include "local_interface_sort.h"
#include "ui_line_display.h"


#include "assetmgr.h"
#include "gd_uiback.h"
#include "gd_inv_slider.h"

static const char *Unknown_B8BE98[13] = { "category00", "category01", "category02", "category03", "category04", "category05", "buy", "buy_stack", "sell", "sellall", "compare", "sort", "exit" };	// (0xB8BE98: the buttons' sub-objects, Init's)  // NAME 1: neutral (D10)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C, keyed by kernel.h's KernelEventClass

#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)

inline void TradeInterface::Close_Box() { if (View && View->Unknown34) View->Unknown34->Unknown_5896C0("BUY_CONFIRMATION"); Unknown174 = 0; }	// (0x652E70's body)






























// @0x650560
TradeInterface::TradeInterface(SpaceClientClass *client) : InventoryInterface(client, KIND_VENDOR_TRADE), LastItemTypes(0), CategoryCount(0), SelectedCategory(-2), LastCargoSlot(-1),
	Slider(NULL), HighlightedSlot(-1), Unknown174(0), RebuildFrames(0) {
	memset(Unknown0D4, 0, sizeof(Unknown0D4));
	memset(HighlightProxies, 0, sizeof(HighlightProxies));
	memset(Unknown120, 0, sizeof(Unknown120));
	Unknown_BE67BC->Load("fa_ce02a.ini");
	PDAInterface *pda = client->PDAWindow;
	PDA = Create_Peek(pda);
	G_ASSERT(PDA);
}

// @0x6507C0
TradeInterface::~TradeInterface()
{
	SlotDataInterface::Remove_Buttons();
	TheFontManager->Remove(InterfaceMesh.Peek());
	Unknown_BE67BC->Unload("fa_ce02a.ini");
	Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	GadgetClass::Destroy(Slider);
	Slider = NULL;
	if (Client->As_Space_Client()->LineDisplay) {
		Client->As_Space_Client()->LineDisplay->Flush_Lines();
	}
}









// Exact with the sort button's set-up written in place (bool and FontSys locals, if / else), not a call of the inline 0x653A80 (F2, 2026-11-22)
// @0x650A40
void TradeInterface::One_Time()
{
	InventoryInterface::One_Time();
	InterfaceMesh = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("ce02a"));
	FAIL_IF(!InterfaceMesh) return;













	TheFontManager->Add(InterfaceMesh.Peek());
	Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);
	SlotDataGadget *first;
	if (Create_Buttons(InterfaceMesh.Peek(), "ce02a.W%02d", 5) && (first = Buttons[0]) != NULL) { int id = first->Unknown0C;  // NAME 1 neutral
		int i;
		for (i = 0; i < 5; i++) {
			SlotDataGadget *bttn = Buttons[i];
			FAIL_IF(!bttn) continue;

			SlotDataRenderClass *sd_render = bttn->SlotRender;
			FAIL_IF(!sd_render) continue;

			InvTradeRenderClass *trade_render = (InvTradeRenderClass *)sd_render->Unknown_24();
			FAIL_IF(!trade_render) continue;

			trade_render->Unknown_6902E0(InterfaceMesh.Peek(), i, "ce02a");

			char name[64];
			sprintf(name, "HIGHLIGHT%02d", i);
			RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(name);
			FAIL_IF(!robj) continue;
			Unknown_496AE0(robj, false);
			GadgetProxyClass *proxy = HighlightProxies[i] = new GadgetProxyClass(robj, LayerClass(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE);	// NAME 2 builder

			robj->Release_Ref();
			proxy->Set_Target(bttn);
			proxy->Unknown_65FFC0(-1, bttn);
			Unknown64.Unknown_6870E0(proxy, i + 20, View, 1, 0);
		}









		StandardBttnTexture = Create_Peek(HighlightProxies[0]->Peek_Texture());
		G_ASSERT(StandardBttnTexture);


		SelectedBttnTexture = Create_Peek(WW3DAssetManager::Get_Instance()->Get_Texture("I_blank_SEL.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
		G_ASSERT(SelectedBttnTexture);


		for (i = 0; i < 13; i++) {
			RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(Unknown_B8BE98[i]);
			FAIL_IF(!robj) continue;
			Unknown_496AE0(robj, false);
			UIMeshBttnClass *button = new UIMeshBttnClass(robj, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 4);	// NAME 2 builder
			Unknown0D4[i] = button;
			button->Set_Sort_Order(id);
			robj->Release_Ref(); Unknown64.Unknown_6870E0(button, i + 6, View, 1, 0);
			if (i != 12) {
				char style[64];
				sprintf(style, "%s_ce02a", Unknown_B8BE98[i]);
				FontSys *s = TheFontManager->Get_Style(style, InterfaceMesh.Peek()); button->Set_Font_Style(s);
			}
		}
		GadgetClass *back = new UIBackGadget(InterfaceMesh);
		Unknown64.Unknown_6870E0(back, 5, View, 1, 0);
		Slider = new GadgetInvSlider(this, NULL);
		Slider->Attach(InterfaceMesh, 0, 0);
		Slider->Unknown_66A300(5, 1);
		Slider->Set_Sort_Order(id);
		Unknown64.Unknown_6870E0(Slider, 25, View, 1, 1);
		KeyList.Add(KernelEventClass(0x53, 0x400), (void *)14);
		KeyList.Add(KernelEventClass(0x42, 0x400), (void *)12);
		if (Unknown0D4[10]) GadgetClass::Set_Tooltip(Unknown0D4[10], "UI_TRADE", "COMPARE");
		RefCountPtr<RenderObjClass> tutorial = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("tutorial"));
		if (tutorial) {
			tutorial->Set_Hidden(true);
		}
		UIMeshBttnClass *sort = Unknown0D4[11]; if (sort) { bool by_name = OptionManagerClass::Instance->Get_Bool("Trade_Sort_By_Name"); FontSys *text = sort->Unknown34; if (by_name) { text->Change_Text("Price sort", 0); GadgetClass::Set_Tooltip(sort, "UI_TRADE", "SORT_PRICE"); } else { text->Change_Text("Name sort", 0); GadgetClass::Set_Tooltip(sort, "UI_TRADE", "SORT_NAME"); } }  // NAME 2 builder [sort 2, by_name 2, text 2]: the sort set-up of 0x653A80 in place: the client copy loads the font after Get_Bool and shares the Set_Tooltip tail, unlike 0x653A80 (F2, measured)
	} else {
		InterfaceMesh.Clear();
		InterfaceMesh = NULL;
	}
}












// @0x651390
void TradeInterface::Activate()
{
	InterfaceSortScopeClass scope(this);
	FAIL_IF(!PDA) return;
	PDA->Unknown_695DC0(true);
	InventoryInterface::Activate();
	Update_Credits(true);
	Select_Category(0);
	RebuildFrames = 3;
	LastCargoSlot = -1;
}

// @0x651470
void TradeInterface::Deactivate()
{
	SelectedCategory = -2;
	Close_Box();
	PDA->Unknown_695DC0(false);
	ShownSlots.clear();
	InventoryInterface::Deactivate();
}

// @0x651510
void TradeInterface::Update_Render()
{
	Update_Credits(false);
	Unknown_652FF0();
	bool can_sell = false;
	bool can_sell_stack = false;
	RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695680();  // NAME 2 builder
	if (cargo) {
		int selected = cargo->SelectedSlot;
		if (LastCargoSlot != selected) {
			if (Get_View() && Get_View()->Get_Unknown34()) {
				Get_View()->Get_Unknown34()->Unknown_5896C0("BUY_CONFIRMATION");
			}
			Unknown174 = 0;
			int current = cargo->SelectedSlot;
			LastCargoSlot = current;
		}
		if (cargo && cargo->SelectedSlot != -1) {
			InvDataPeekClass *peek = cargo->Unknown_59FE10()->Unknown_688830();
			int selected = cargo->SelectedSlot;
			int count = peek->Get_Stack_Count(selected);
			if (count > 0) {
				can_sell = true;
			} else {
				InventoryInterface *window = cargo.Peek();  // NAME 2 builder
				window->SelectedSlot = -1;
				window->Highlight_Selected();
			}
			if (count > 1) can_sell_stack = true;
		}
	}
	if (RebuildFrames > 0 || (cargo && cargo->Unknown_59FE10()->Unknown_18())) {
		InvDataClass *inv = Unknown_59FE10();
		float value = Slider->Get_Value();	// NAME 2 builder: the slider's position, set back after the refilter
		if (SelectedCategory == -3) {
			Show_Buy_Back();
		} else {
			inv->Set_Filter((Unknown120[SelectedCategory] == -1) ? 0 : (1 << Unknown120[SelectedCategory]), 0);
		}
		Slider->Set_Value(value, 0);
		RebuildFrames--;
	}
	Unknown0D4[8]->Enable(can_sell);
	Unknown0D4[9]->Enable(can_sell_stack);
	int slot = SelectedSlot;
	bool can_buy = false;
	bool can_buy_stack = false;
	if (slot >= 0) {
		ItemTemplateClass *item = Unknown_59FE10()->Unknown_688830()->Get_Item(slot, false);	// NAME 2 builder: the slot's item template
		if (item) {
			can_buy = true;
			if (item->MaxStack > 1) can_buy_stack = true;
		}
	}
	if (Unknown0D4[6]->Is_Enabled() != can_buy) Unknown0D4[6]->Enable(can_buy);
	if (Unknown0D4[7]->Is_Enabled() != can_buy_stack) Unknown0D4[7]->Enable(can_buy_stack);
	if (!PDA->Unknown_695CE0()) Deactivate();
	InventoryInterface::Update_Render();
}














































































// @0x651830
bool TradeInterface::Process_Input(int key)
{
	switch (key) {
		case 5:
		case 25:
			return(true);
		case 12:
			if (Unknown0D4[6]->Is_Enabled()) {
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Close_Box();
				Buy_Item(false);
			}
			return(true);
		case 13:
			if (Unknown0D4[7]->Is_Enabled()) {
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Close_Box();
				Unknown_652890();
			}
			return(true);
		case 14:
			if (Unknown0D4[8]->Is_Enabled()) {
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Close_Box();
				Sell_Item(false);
			}
			return(true);
		case 15:
			if (Unknown0D4[9]->Is_Enabled()) {
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Close_Box();
				Ask_Sell_Stack_Confirmation();
			}
			return(true);
		case 16:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Show_Buy_Back();
			Close_Box();
			return(true);
		case 17:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Toggle_Sort();
			ShownSlots.size();	// device (D302): dead-read, holds 0x651830 (0x653A80 called out of line, as the client)
			Close_Box();
			return(true);
		case 18:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close_Box();
			Deactivate();
			return(true);
		default:
			if (key >= 6 && key <= 11) {
				Close_Box();
				Select_Category(key - 6);
				SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
				return(true);
			} else if (key >= 20 && key <= 24) {




				G_ASSERT(false);
			} else {
				return(InventoryInterface::Process_Input(key));
			}
			break; }
	return(true);
}

// @0x651C30
void TradeInterface::Unknown_CC()
{
	if (Update_Categories() && CategoryCount > 0) {
		if (SelectedCategory == -2) {
			Select_Category(0);
		} else {
			Select_Category(SelectedCategory);
		}
	}
	InventoryInterface::Unknown_CC();
}

// @0x651D10
void TradeInterface::Unknown_D0()
{
	Update_Categories();
	InventoryInterface::Unknown_CC();
}

// @0x651DB0
void TradeInterface::Highlight_Selected()
{
	if ((unsigned int)HighlightedSlot < 5) HighlightProxies[HighlightedSlot]->Set_Texture(StandardBttnTexture.Peek());
	int slot = SelectedSlot;
	bool changed = (HighlightedSlot != slot);
	HighlightedSlot = slot;
	if (slot != -1) {
		HighlightedSlot = Find_Shown(slot) - UnknownA8;
	}
	if ((unsigned int)HighlightedSlot < 5) {
		HighlightProxies[HighlightedSlot]->Set_Texture(SelectedBttnTexture.Peek());
		if (changed) Close_Box();
	}
}

// @0x651EC0
bool TradeInterface::Update_Categories()
{
	int types = Unknown_59FE10()->ItemTypes;
	if (types != LastItemTypes) {
		LastItemTypes = types;
		memset(Unknown120, 0, sizeof(Unknown120));
		CategoryCount = 0;
		for (int i = 0; i < 19; i++) {
			if (types & 1) {
				Unknown120[CategoryCount] = i;
				CategoryCount++;
			}
			if (CategoryCount >= 6) break;
			types >>= 1;
		}
		Update_Category_Buttons();
		return(true);
	}
	return(false);
}





































































// One Set_Filter call with the mask as a ternary: VC6 splits the call into both arms, the -1 arm's zero folded late into edx (pushed twice)
// @0x651F60
void TradeInterface::Select_Category(int index)
{
	InvDataClass *inv = Unknown_59FE10();
	if (CategoryCount > 0) {
		if (index == -2) {
			inv->Set_Filter(0, 0);
			SelectedCategory = -2;
		} else {
			if (index >= CategoryCount) index = CategoryCount - 1;
			if (index < 0) index = 0;
			SelectedCategory = index;
			inv->Set_Filter(Unknown120[index] == -1 ? 0 : 1 << Unknown120[index], 0);




		}
	} else {
		SelectedCategory = -2;
	}
	Update_Category_Buttons();
	SelectedSlot = -1;
	Highlight_Selected();
	HighlightedSlot = -1;
	Unknown_653450();
}

// @0x652030
void TradeInterface::Show_Buy_Back()
{
	if (SelectedCategory != -3) {
		SelectedSlot = -1;
		Highlight_Selected();
		HighlightedSlot = -1;
	}
	SelectedCategory = -3;
	Update_Category_Buttons();
	Unknown_652670();
	std::hash_set<int> ids(100);
	for (std::vector<RefCountPtr<InvDataClass> >::iterator it = Unknown150.begin(); it != Unknown150.end(); it++) {
		RefCountPtr<InvDataClass> inv = *it;
		inv->Unknown_6A7860();
		InvDataPeekClass *items = inv->Unknown_688830();
		InvDataPeekClass *ammo = inv->Unknown_688850();
		int count = inv->Unknown_6A7990();
		for (int i = 0; i < count; i++) {
			int slot = inv->Unknown_6A7A00(i);
			int id = items->Get_Item_Template_ID(slot);
			if (id != -1 && id != -2) ids.insert(id);
			int ammo_id = ammo->Get_Item_Template_ID(slot);
			if (ammo_id != -1 && ammo_id != -2) ids.insert(ammo_id);
		}
	}
	InvDataClass *own = Unknown_59FE10(); own->Set_Filter(-1, &ids);
	Unknown_653450();
}




// @0x652360
void TradeInterface::Update_Category_Buttons()
{
	for (int i = 0; i < 6; i++) {
		bool enable = true;
		bool selected = (SelectedCategory == -2);
		if (i == SelectedCategory) {
			selected = true;
		} else if (i >= CategoryCount) {
			enable = false;
		}
		UIMeshBttnClass *bttn = Unknown0D4[i];  // NAME 2 builder
		FAIL_IF(!bttn) continue;
		bttn->Enable(enable);



		FontSys *font = bttn->Unknown34;
		FAIL_IF(!font) continue;
		font->Change_Text(Trade_Category_Names[Unknown120[i]], 0);
		font->Set_Has_Focus(selected);
	}
}




// @0x652450
void TradeInterface::Update_Credits(bool force)
{
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 2 builder
	const DeltaMoney *t = Find_Valid<DeltaMoney>(aux, "Money");	// NAME 1 neutral: auxdata.h's set find (the client calls the Cast out of line)
	if (t) {
		MoneyType money = t->Value;	// NAME 2 builder
		if (operator!=(Money, money) || force) {
			Money = money;
			FontSys *font = TheFontManager->Get_Style("credits00_ce02a", Get_Interface_Mesh());
			FAIL_IF(!font) return;
			font->Change_Text(Money.Amount_As_Text(true).c_str(), 0);
		}
		return;
	}
	Money = MoneyType((unsigned int)-1);
}

// @0x652670
void TradeInterface::Unknown_652670()
{
	SpaceClientClass *client = Client->As_Space_Client();
	if (Unknown150.empty()) {
		Unknown150.push_back(Create_NEW(new InvDataClass(1, client)));
		Unknown150.push_back(Create_NEW(new InvDataClass(2, client)));
		Unknown150.push_back(Create_NEW(new InvDataClass(3, client)));
	}
}







// @0x652890
void TradeInterface::Unknown_652890()
{
	if ((unsigned int)HighlightedSlot < 5) {
		SlotDataGadget *bttn = Buttons[HighlightedSlot];
		FAIL_IF(!bttn) return;

		SlotDataRenderClass *sd_render = bttn->SlotRender;
		FAIL_IF(!sd_render) return;

		InvTradeRenderClass *trade_render = (InvTradeRenderClass *)sd_render->Unknown_24();
		FAIL_IF(!trade_render) return;
		InvDataPeekClass *peek = trade_render->Peek_Inv_Data()->Unknown_688830();
		int slot = trade_render->Unknown20;
		MoneyType price = peek->Get_Price(slot);	// NAME 2 builder
		std::string name("");
		int count;
		Unknown_5A00C0(&count, &name);
		MoneyType total = (float)count * price;	// NAME 2 builder
		char text[128];
		_snprintf(text, sizeof(text), "Confirm purchase of %d %s for %s credits?", count, name.c_str(), total.Amount_As_Text(true).c_str());
		Get_View()->Get_Unknown34()->Unknown_588A70("BUY_CONFIRMATION", false, text, 320, false, false);
		Unknown174 = 1;
	}
}











// @0x652BA0
void TradeInterface::Show_Loss_Warning(bool arg, bool significant)
{
	char text[128];
	if (significant) {
		_snprintf(text, sizeof(text), "You will take significant losses on this sale. Do you wish to proceed?");
	} else {
		_snprintf(text, sizeof(text), "You will take a loss on this sale. Do you wish to proceed?");
	}
	if (arg) {
		Unknown174 = 3;
	} else {
		Unknown174 = 2;
	}
	Get_View()->Get_Unknown34()->Unknown_588A70("BUY_CONFIRMATION", false, text, 320, false, false);
}




// @0x652C60
void TradeInterface::Ask_Sell_Stack_Confirmation()
{
	Unknown174 = 4;
	MoneyType total;	// NAME 2 builder
	RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695630();  // NAME 2 builder
	if (cargo) {
		int slot = cargo->SelectedSlot;
		InvDataPeekClass *peek = cargo->Unknown_59FE10()->Unknown_688830();
		MoneyType price = peek->Get_Price(slot);	// NAME 2 builder
		unsigned int count = peek->Get_Stack_Count(slot);
		MoneyType extra;	// NAME 2 builder
		total = price * (float)count + extra;
	}
	char text[128];
	_snprintf(text, sizeof(text), "Are you sure you want to sell the whole stack for %s credits?", total.Amount_As_Text(true).c_str());
	Get_View()->Get_Unknown34()->Unknown_588A70("BUY_CONFIRMATION", false, text, 320, false, false);
}














// @0x652E70
void TradeInterface::Unknown_652E70()
{
	if (View && View->Unknown34) View->Unknown34->Unknown_5896C0("BUY_CONFIRMATION");
	Unknown174 = 0;
}




// @0x652EB0
bool TradeInterface::Unknown_652EB0()
{
	if (Unknown174 != 1) {
		RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695630();  // NAME 2 builder
		if (!cargo) return(false);
		int slot = cargo->SelectedSlot;
		if (slot == -1) return(false);
		InvDataClass *inv = cargo->Unknown_59FE10();
		InvDataPeekClass *peek = inv->Unknown_688830();
		ItemTemplateClass *item = peek->Get_Item(slot, false);	// NAME 2 builder: the slot's item template
		if (item == NULL) return(false);
	}
	return(true);
}





// @0x652FF0
void TradeInterface::Unknown_652FF0()
{
	if (!Get_View()->Get_Unknown34()->Is_Active()) return;
	if (!Unknown_652EB0()) {
		Unknown_652E70();
		return;
	}
	int button = Get_View()->Get_Unknown34()->Unknown_5890B0("BUY_CONFIRMATION");
	if (button == 0) return;
	if (button == 1) {
		switch (Unknown174) {
			case 1:
				Buy_Item(true);
				break;
			case 2: {
				RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695630();  // NAME 2 builder
				if (cargo) cargo->Unknown_5A03B0(false);
				break;
			}
			case 3: {
				RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695630();  // NAME 2 builder
				if (cargo) cargo->Unknown_5A03B0(true);
				break;
			}
			case 4:
				Unknown_652E70();
				Sell_Item(true);
				return;
		}
	}
	Unknown_652E70();
}



// @0x6531F0
void TradeInterface::Sell_Item(bool arg)
{
	if (!Unknown_652EB0()) return;
	RefCountPtr<InventoryInterface> cargo = PDA->Unknown_695630();  // NAME 2 builder
	if (cargo) {
		int slot = cargo->SelectedSlot;
		InvDataPeekClass *peek = cargo->Unknown_59FE10()->Unknown_688830();
		MoneyType price = peek->Get_Price(slot);	// NAME 2 builder
		float value = peek->Get_Average_Cost(slot);
		if (peek->Get_Item(slot, false)->ItemType == 13 && operator<(price, MoneyType((__int64)value))) {
			bool significant = operator<(price, MoneyType((__int64)(value * 0.5f)));	// NAME 2 builder
			Show_Loss_Warning(arg, significant);
		} else {
			cargo->Unknown_5A03B0(arg);
		}
	}
}











// @0x653450
void TradeInterface::Unknown_653450()
{
	SlotDataGadget *button = Buttons[0];
	FAIL_IF(!button) return;

	SlotDataRenderClass *sd_render = button->SlotRender;
	FAIL_IF(!sd_render) return;

	InvTradeRenderClass *trade_render = (InvTradeRenderClass *)sd_render->Unknown_24();
	FAIL_IF(!trade_render) return;
	InvDataPeekClass *peek = trade_render->Peek_Inv_Data()->Unknown_688830();
	ShownSlots.clear();
	bool by_name = OptionManagerClass::Instance->Get_Bool("Trade_Sort_By_Name");
	for (int i = 0; i < SlotData->Unknown_6A7990(); i++) {
		unsigned long slot = SlotData->Unknown_6A7A00(i);	// NAME 2 builder: slot: the slot to place (unsigned long as ShownSlots' elements: an int local adds a conversion temporary to the inserts)
		MoneyType price = peek->Get_Price(slot);	// NAME 2 builder
		std::string name("");
		ItemTemplateClass *item = peek->Get_Item(slot, true);	// NAME 2 builder: the slot's item template
		if (item) name = item->Name;
		std::vector<unsigned long>::iterator it;	// NAME 2 builder: it: the insertion point
		for (it = ShownSlots.begin(); it != ShownSlots.end(); it++) {
			int other_slot = *it;
			if (by_name) {
				std::string other("");
				ItemTemplateClass *other_item = peek->Get_Item(other_slot, true);	// NAME 2 builder: the other slot's item template
				if (other_item) other = other_item->Name;
				if (name.compare(other) < 0) { ShownSlots.insert(it, slot); goto inserted; }
			} else {
				MoneyType other = peek->Get_Price(other_slot);	// NAME 2 builder
				if (operator<(price, other)) { ShownSlots.insert(it, slot); goto inserted; }
			}
		}
		ShownSlots.push_back(slot);
inserted:;
	}
	Unknown_B0();
}
// @0x6538E0
void TradeInterface::Unknown_B0()
{
	if (Is_Active()) {
		if (UnknownA8 == -1) UnknownA8 = 0;
		int count = Buttons.size();
		for (int i = 0; i < count; i++) {
			Unknown_B4(Get_Shown(i + UnknownA8), i);
		}
		Highlight_Selected();
	}
}

// @0x6539A0
void TradeInterface::Toggle_Sort()
{
	OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Trade_Sort_By_Name");  // NAME 2 builder
	option->Value = !option->Value;
	Update_Sort_Button();
	if (SelectedCategory == -3) {
		SelectedSlot = -1;
		Highlight_Selected();
		HighlightedSlot = -1;
		Show_Buy_Back();
	} else {
		Select_Category(SelectedCategory);
	}
}

// @0x653A80
void TradeInterface::Update_Sort_Button()
{
	UIMeshBttnClass *sort = Unknown0D4[11];  // NAME 2 builder
	if (sort) {
		if (OptionManagerClass::Instance->Get_Bool("Trade_Sort_By_Name")) {
			sort->Unknown34->Change_Text("Price sort", 0);
			GadgetClass::Set_Tooltip(sort, "UI_TRADE", "SORT_PRICE");
			return;
		}
		sort->Unknown34->Change_Text("Name sort", 0);
		GadgetClass::Set_Tooltip(sort, "UI_TRADE", "SORT_NAME");
	}
}

/*
** Reconstruction notes (TR1, 2026-11-09; O23, 2026-11-14)
** The trade window, a InventoryInterface of kind 7 (tables 0xAF8F70 / 0xAF8F64 / 0xAF8F58): its own slots +0x00, +0x54 Init,
** +0x58 0x651390, +0x5C 0x651470, +0x60 0x651510, +0x68 0x651830, +0xB0 0x6538E0, +0xC8 0x651DB0, +0xCC 0x651C30,
** +0xD0 0x651D10. The functions in the client's order: the constructor 0x650560, the destructor 0x6507C0 (deleting
** 0x650790), Init 0x650A40, 0x651390-0x651EC0, 0x651F60, 0x652030 (and 0x6522D0, its hash_set's out-of-line
** destructor for the unwind), 0x652360, 0x652450, 0x652670, 0x652890-0x6531F0, 0x653450, 0x6538E0, 0x6539A0 (no
** caller: 0x651830 inlines it), 0x653A80; then the instances 0x653B10-0x654850 (Create_Peek / Create_Get, the vectors'
** and the hash_set's members, the thunks 0x654840 / 0x654850 for the second and third tables).
** Init 0x650A40 (FAIL_IFs l.137-199) is exact.
** Evidence: the asserts' names ('PDA', '!InterfaceMesh', 'StandardBttnTexture', 'SelectedBttnTexture'); the buttons'
** sub-objects from the table 0xB8BE98 ('category00'..'category05', 'buy', 'buy_stack', 'sell', 'sellall', 'compare',
** 'sort', 'exit'); +0x150 holds three InvDataClass (0x688410 with types 1-3), +0x160 is gd_inv_slider.cpp's slider.
** Forms: the box is reached through Get_View()->Get_Unknown34() (the client reads it into eax first); 0x652EB0 stays
** out of line in 0x652FF0 / 0x6531F0 only with its item through named locals (a shorter source is inlined); 0x652FF0
** closes the box on its own when 0x652EB0 fails; 0x652C60 sets +0x174 before its total. Close_Box is 0x652E70's body
** inline (eight inlined copies in 0x651830); 0x651830's cases 16 and 17 share the switch's tail (the box closed after
** it), the disabled buttons return at once; 0x651EC0 tests the change first and returns false last; 0x651DB0 takes the
** change before the search and the search keeps its own result; 0x6538E0 reads +0x17C through a local with -1 first;
** 0x652030 and 0x651510 take the inventory into a local before the call; 0x651510 reads the slider through an
** accessor (fld / fstp).
*/
