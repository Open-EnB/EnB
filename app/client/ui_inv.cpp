// Earth & Beyond client (reconstruction): app\client\ui_inv.cpp, the inventory windows' base (the client's file
// per its asserts, 'e:\build\beta\G\app\Client\ui_inv.cpp' at 0xB803B0). Notes at the end.
#include <stdio.h>
#include "ui_inv.h"
#include "sclient.h"
#include "fontdatabase.h"
#include "gd_slot_data.h"
#include "slot_data.h"
#include "gadget.h"
#include "ui_scut_gadgets.h"
#include "ui_talkt.h"
#include "..\packets\pkequipuse.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "fontsys.h"	// FontSys, for sbaseview.h's RefCountPtr<FontSys>
#include "sbaseview.h"	// StarbaseViewClass: SpaceClientClass::StarbaseView's type (the drag test)










#include "inv_data.h"	// InvDataClass and its lists (inv_data_peek.h's InvDataPeekClass)









#include "drag_slot_data.h"	// DragSlotDataClass (the slot window's +0xA0)















#include "..\kernel\kernel.h"	// KernelEventClass: the events' Flags (+0x02: 0x100, 0x200, 0x1000) 0x59FE30 and 0x5A05B0 test
#include "smouse.h"	// LoginUnknown18Class: the view's slot +0x44 (the software mouse) and its DragObject (+0x2C)
// (the stand-ins UIInvSlotGadgetStruct (SlotDataGadget::ReportEvents, +0x68), UIInvEventStruct (KernelEventClass) and
// UIInvViewUnknown44Struct (LoginUnknown18Class) went, 2026-12-02; blank lines keep the asserts' __LINE__ values)








// (the stand-in table 0x59FE30 and 0x5A05B0 called slot +0xA4 through went, 2026-12-02: slot_gadget is gd_slot_data.h's SlotDataGadget; blank lines keep the asserts' __LINE__ values)
#include "ui_mesh.h"	// the strips' models
#include "rendobj.h"
#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)

// 0x59EA30 (the model's sub-objects named by the format and the index, each kept for the set-up: Add inline, its FAIL_IF l.108)
MeshInventoryInterface::MeshInventoryInterface(SpaceClientClass *client, UIMeshClass *model, int count, const char *format, int kind) :	// NAME 3 agree qwen+sonnet [client 1, model 1, count 2, format 2, kind 2]
	UIInvStripClass(client, kind)
{
	for (int i = 0; i < count; i++) {	// NAME 2 builder
		char name[32];	// NAME 2 builder: the sub-object's
		sprintf(name, format, i);
		RenderObjClass *robj = model->Get_Sub_Object_By_Name(name);	// NAME 1 neutral: the sub-object
		Add(robj);
		REF_PTR_RELEASE(robj);
	}
}

// 0x59EDC0
RObjInventoryInterface::RObjInventoryInterface(SpaceClientClass *client, RenderObjClass *model, int count, const char *format, int kind) :	// NAME 3 agree qwen+sonnet [client 1, model 1, count 2, format 2, kind 2]
	UIInvStripClass(client, kind)
{
	for (int i = 0; i < count; i++) {	// NAME 2 builder
		char name[32];	// NAME 2 builder: the sub-object's
		sprintf(name, format, i);
		RenderObjClass *robj = model->Get_Sub_Object_By_Name(name);	// NAME 1 neutral: the sub-object
		Add(robj);
		REF_PTR_RELEASE(robj);
	}
}









// 0x59F060
void UIInvStripClass::Add(RenderObjClass *robj)
{
	FAIL_IF(!robj) return;
	robj->Add_Ref();
	SlotObjects.push_back(robj);
}

// 0x59F2C0
void UIInvStripClass::One_Time()
{
	InventoryInterface::One_Time();
	int count = SlotObjects.size();
	for (int i = 0; i < count; i++) {
		Unknown_496AE0(SlotObjects[i], true);
		Unknown_AC(SlotObjects[i], NULL);
		REF_PTR_RELEASE(SlotObjects[i]);
	}
	SlotObjects.clear();
}

// 0x59F3D0
InventoryInterface::InventoryInterface(SpaceClientClass *client, int kind) :  // NAME 5 thunk confirmed [kind 2]
	SlotDataInterface(client),
	Kind(kind),
	InvType(INV_NONE),
	InvTransaction(NULL),
	UnknownC8(0),
	Name(NULL)
{
}





































// 0x59F470
void InventoryInterface::One_Time()
{
	Unknown_BE67BC->Load("fc_inv.ini");
	switch (Kind) {
		case KIND_SHIP_CARGO:
			Name = "SHIP_CARGO";
			UnknownB0 = -1;
			InvType = INV_SHIP_CARGO;
			AllowDrag = true;
			UnknownC8 = 0x1000;
			break;
		case KIND_SHIP_EQUIP:
			Name = "SHIP_EQUIP";
			InvType = INV_SHIP_EQUIP;
			UnknownB0 = -1;
			AllowDrag = true;
			UnknownC8 = 0xFFFFFFFF;
			break;
		case KIND_HULK_CARGO:
			Name = "HULK_CARGO";
			InvType = INV_HULK_CARGO;
			UnknownB0 = -1;
			DropTractors = true;
			break;
		case KIND_HULK_EQUIP:
			Name = "HULK_EQUIP";
			InvType = INV_HULK_EQUIP;
			UnknownB0 = -1;
			DropTractors = true;
			break;
		case KIND_HARVEST_CARGO:
			Name = "HARVEST_CARGO";
			InvType = INV_HARVEST;
			UnknownB0 = -1;
			DropTractors = true;
			break;
		case KIND_COMMOD_EXCHANGE_CARGO:
			Name = "COMMOD_EXCHANGE_CARGO";
			InvType = INV_SHIP_CARGO;
			ClickSelects = true;
			AllowDrag = true;
			break;
		case KIND_COMMOD_EXCHANGE_VENDOR:
			Name = "COMMOD_EXCHANGE_VENDOR";
			InvType = INV_VENDOR;
			ClickSelects = true;
			AllowDrag = true;
			break;
		case KIND_VENDOR_TRADE:
			Name = "VENDOR_TRADE";
			UnknownB0 = -1;
			InvType = INV_VENDOR;
			ClickSelects = true;
			AllowDrag = true;
			break;
		case KIND_SHIP_EQUIP_CARGO:
			Name = "SHIP_EQUIP_CARGO";
			InvType = INV_SHIP_CARGO;
			ClickSelects = true;
			AllowDrag = true;
			break;
		case KIND_SHIP_EQUIP_EQUIP:
			Name = "SHIP_EQUIP_EQUIP";
			InvType = INV_SHIP_EQUIP;
			ClickSelects = true;
			AllowDrag = true;
			break;
		case KIND_PDA_CARGO:
			Name = "PDA_CARGO";
			UnknownB0 = -1;
			InvType = INV_SHIP_CARGO;
			UnknownC8 = 0x1000;
			UnknownB8_3 = false;
			AllowDrag = true;
			break;
		case KIND_PDA_EQUIP:
			Name = "PDA_EQUIP";
			InvType = INV_SHIP_EQUIP;
			UnknownB0 = -1;
			AllowDrag = true;
			UnknownC8 = 0xFFFFFFFF;
			break;
		case KIND_MANUFACTURE_DISPLAY:
			Name = "MANUFACTURE_DISPLAY";
			InvType = INV_MANUFACTURE_COMPONENTS;
			UnknownB0 = -1;
			ClickSelects = false;
			DropTractors = false;
			AllowDrag = false;
			break;
		case KIND_MANUFACTURE_SLOT:
			Name = "MANUFACTURE_SLOT";
			InvType = INV_MANUFACTURE_TARGET;
			UnknownB0 = -1;
			ClickSelects = false;
			AllowDrag = true;
			break;
		case KIND_MANUFACTURING_OVERRIDE:
			Name = "MANUFACTURING_OVERRIDE";
			InvType = INV_MANUFACTURE_OVERRIDE;
			UnknownB0 = -1;
			ClickSelects = false;
			AllowDrag = true;
			break;
		case KIND_PLAYER_TRADE_DISPLAY:
			Name = "PLAYER_TRADE_DISPLAY";
			UnknownB0 = -1;
			InvType = INV_PLAYER_TRADE;
			ClickSelects = false;
			AllowDrag = true;
			break;
		case KIND_TARGET_TRADE_DISPLAY:
			Name = "TARGET_TRADE_DISPLAY";
			UnknownB0 = -1;
			InvType = INV_TARGET_TRADE;
			ClickSelects = false;
			AllowDrag = false;
			break;
		case KIND_PLAYER_VAULT:
			Name = "PLAYER_VAULT";
			UnknownB0 = -1;
			InvType = INV_VAULT;
			AllowDrag = true;
			break;
		case KIND_REWARD_SLOT:
			Name = "REWARD_SLOT";
			UnknownB0 = -1;
			InvType = INV_REWARD;
			ClickSelects = false;
			AllowDrag = false;
			break;
	}
	G_ASSERT(InvType != INV_NONE);
	SlotDataInterface::One_Time();
	if (UnknownC8) {
		Create_Shortcut_UI();
	}
	InvTransaction = new InvTransactionClass;
}

// 0x59F940
InventoryInterface::~InventoryInterface()
{
	InvTransactionClass *transaction = InvTransaction;
	if (transaction) {
		transaction->Unknown_6908C0();
		operator delete(transaction);
	}
	InvTransaction = NULL;
	Unknown_BE67BC->Unload("fc_inv.ini");
}

// 0x59FA00
SlotDataClass *InventoryInterface::Unknown_88()
{
	return(new InvDataClass(InvType, Client->As_Space_Client()));
}

// 0x59FA80
bool InventoryInterface::Unknown_9C(int slot, bool arg)  // NAME 1 neutral
{
	InvDataClass *inv = SlotData->Unknown_10();
	ItemTemplateClass *item = inv->Unknown_688830()->Get_Item(slot, false);	// NAME 2 builder: the slot's item template
	if (!item) return(false);
	unsigned int bit = (item->ItemType == -1) ? 0 : (1 << item->ItemType);	// NAME 2 builder: the item type's bit
	if (arg && !(bit & 0x1C022) && !(item->EffectUsage & 5)) return(false);
	return((UnknownC8 & bit) == bit);
}

// 0x59FB20
void InventoryInterface::Unknown_A4(std::string &name, int index, int arg)  // NAME 1 neutral
{
	char buf[32];
	sprintf(buf, "_%d", index);
	name = Name ? Name : "Unknown";
	name += buf;
}




























// 0x59FD00
void InventoryInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	SlotDataInterface::Change_View(view, arg);
	FAIL_IF(!InvTransaction) return;
	InvTransaction->Unknown_6908E0(view);
}

// 0x59FD70
void InventoryInterface::Deactivate()
{
	InvTransaction->Unknown_690FA0();
	SlotDataInterface::Deactivate();
}

// 0x59FDA0
void InventoryInterface::Update_Render()
{
	SlotDataInterface::Update_Render();
	if (Is_Busy()) {
		InvTransaction->Unknown_690D20();
		if (!Is_Busy()) {
			SlotDrag->Cancel();
		}
	}
}

// 0x59FE10
InvDataClass *InventoryInterface::Unknown_59FE10()
{
	return(SlotData->Unknown_10());
}


























































// NOT EXACT: 0.62: the client keeps the slot in edi and the button test in the event's argument slot, this the gadget in edi and a frame slot (register allocation; tried: no shadowed parameter, the event's bit as a bitfield)
// 0x59FE30
bool InventoryInterface::Unknown_98(SlotDataGadget *slot_gadget, KernelEventClass *event, unsigned int mask)  // NAME 1 neutral
{
	bool down = event->Flags >> 12 & 1;	// NAME 1 neutral: bit 12 of the event's Flags (kernel.h calls the bit Up)
	bool button = (mask & (GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE | GadgetClass::RIGHTUP)) != 0;  // NAME 2 builder: a right-button event (any RIGHT* flag)
	int slot = slot_gadget->Get_Slot();
	if (down && button && SlotDrag->State != 2) {
		switch (SlotDrag->Unknown1C) {
			case 0:
			case 2:
				SlotDrag->Cancel();
				return(SlotDataInterface::Unknown_98(slot_gadget, event, mask));
		}
	}
	if (mask & GadgetClass::WHEEL) {
		SlotDataGadget *gadget = slot_gadget;	// NAME 5 assert: the FAIL_IF '!gadget->As_SlotDataShortcutGadget()'
		FAIL_IF(!gadget->As_SlotDataShortcutGadget()) return(false);
		if (down) {
			unsigned game_id = Client->ShipID; int inventory = InvType; Client->Send_Packet(&UseInventoryPacketClass(game_id, inventory, slot));	// NAME 2 builder [game_id, inventory]: the ship's game ID (Client->ShipID) and the inventory type (InvType) the use packet carries
		}
		return(true);
	}
	if (DropTractors) {
		if (!down) return(true);
		if (slot < 0) return(true);
		if (Is_Busy()) {
			Client->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Unable to tractor.  Dialog open.", 0);
			SoundLibrary::Play_2D_Sound("On_Fail", 2);
			return(true);
		}
		InvTransaction->Unknown_690AA0(InvType, slot, -1, true, 0, -1);
		return(true);
	}
	if (down) {
		if (AllowDrag && !Is_Busy() && View->Unknown_44()->DragObject == SlotDrag && Handle_Drop(slot_gadget)) {
			SlotDrag->Cancel();
		}
	} else {
		Unknown_5A05B0(slot_gadget, event, button);
	}
	return(false);
}




























// 0x5A00C0
void InventoryInterface::Unknown_5A00C0(int *count, std::string *name)  // NAME 1 neutral
{
	G_ASSERT(InvType == INV_VENDOR);
	int slot = SelectedSlot;

	FAIL_IF(slot == InvDataClass::NO_SLOT) return;
	InvDataClass *inv = SlotData->Unknown_10();
	ItemTemplateClass *item = inv->Unknown_688830()->Get_Item(slot, false);	// NAME 2 builder: the slot's item template
	if (item) {
		*count = item->MaxStack;
		*name = item->Name;
	}
}













// 0x5A02E0
bool InventoryInterface::Buy_Item(bool arg)
{
	G_ASSERT(InvType == INV_VENDOR);
	int slot = SelectedSlot;

	FAIL_IF(slot == InvDataClass::NO_SLOT) return(false);
	int num = 1;
	if (arg) {
		InvDataClass *inv = SlotData->Unknown_10();
		ItemTemplateClass *item = inv->Unknown_688830()->Get_Item(slot, false);	// NAME 2 builder: the slot's item template
		if (item) num = item->MaxStack;	// (0x5A02E0 is out of line, its result in a local: the client calls it at all four sites, 0x5A0740 twice; the dead item->Name.size() of before 2026-11-19 did the same)
	}
	bool result = InvTransaction->Unknown_690AA0(InvType, slot, num, true, 1, -1);	// NAME 2 builder: the transaction started
	return(result);
}
















// 0x5A03B0
bool InventoryInterface::Unknown_5A03B0(bool arg)  // NAME 1 neutral
{
	int slot = SelectedSlot;
	FAIL_IF(slot == InvDataClass::NO_SLOT) return(false);
	int num = 1;
	if (arg) {
		InvDataPeekClass *peek = SlotData->Unknown_10()->Unknown_688830();
		num = peek->Get_Stack_Count(slot);
	}
	return(InvTransaction->Unknown_690AA0(InvType, slot, num, true, 4, -1));
}















// 0x5A0450
void InventoryInterface::Unknown_5A0450(int type, int *num_items, int *num_slots)  // NAME 1 neutral
{
	FAIL_IF(!num_items) return;
	FAIL_IF(!num_slots) return;
	*num_items = 0;
	*num_slots = 0;
	InvDataPeekClass *peek = SlotData->Unknown_10()->Unknown_688830();
	unsigned int i;
	for (i = 0; i < peek->SlotCount; i++) {
		if (peek->Get_Item_Template_ID(i) == type) {
			*num_items += peek->Get_Stack_Count(i);
			(*num_slots)++;
		}
	}
	InvDataPeekClass *peek2 = SlotData->Unknown_10()->Unknown_688850();
	for (i = 0; i < peek->SlotCount; i++) {		// (the client's: the first list's count)
		if (peek2->Get_Item_Template_ID(i) == type) {
			*num_items += peek2->Get_Stack_Count(i);
			(*num_slots)++;
		}
	}
}

// 0x5A05B0
void InventoryInterface::Unknown_5A05B0(SlotDataGadget *gadget, KernelEventClass *event, bool arg)  // NAME 1 neutral
{
	if (!Is_Busy() && View->Unknown_44()->DragObject == NULL) {
		int slot = gadget->Get_Slot();
		if (ClickSelects) {
			InvDataClass *inv = SlotData->Unknown_10();
			int id = inv->Unknown_688830()->Get_Item_Template_ID(slot);
			if (id == -1 || id == -2) return;
			SelectedSlot = slot;
			Highlight_Selected();
			SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
		}
		if (AllowDrag) {
			int mode = 2;
			if (event->Flags & 0x200) {
				mode = 1;
			} else if (event->Flags & 0x100) {
				mode = 3;
			}
			SlotDrag->Unknown_685500(slot, mode, arg);
		}
	}
}

// 0x5A06C0
void InventoryInterface::Unknown_5A06C0(SlotDataGadget *gadget)  // NAME 1 neutral
{
	if (AllowDrag && !Is_Busy() && View->Unknown_44()->DragObject == SlotDrag && Handle_Drop(gadget)) {
		SlotDrag->Cancel();
	}
}

























































// the drop: a shortcut gadget uses the item, a cargo / vault view transfers it, a vendor buys / sells it, the drag onto a gadget makes a shortcut or moves it (0x5A0D00 / 0x5A0EB0); the inventory-gadget branch returns !Is_Busy() itself (VC6 merges the two tails as the client's registers show) and the use packet takes the ship's ID through a game_id local as the slot event Unknown_98 0x59FE30 above does (l.488); R10d, attempts.py show 0x5A0740
// 0x5A0740
bool InventoryInterface::Handle_Drop(SlotDataGadget *slot_gadget)  // NAME 2 builder [slot_gadget 2]
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return(true);
	int from_slot = SlotDrag->Get_Slot();
	bool handled = true;								// (the result from the transfer on: its first return is where the client has its one 'return true' block)  // NAME 2: what it holds




	FAIL_IF(from_slot == InvDataClass::NO_SLOT) return(true);
	SlotDataGadget *gadget = slot_gadget;	// NAME 2 builder: as 0x59FE30's 'gadget' (its FAIL_IF)
	if (!SlotDrag->Drop()) {
		if (gadget->As_SlotDataShortcutGadget()) {
			if (sclient->Is_Incapacitated()) {
				sclient->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Cannot perform action while incapacitated.", 0);
				return(true);
			}
			unsigned game_id = sclient->ShipID; sclient->Send_Packet(&UseInventoryPacketClass(game_id, InvType, from_slot));	// NAME 2 builder [game_id]: the ship's game ID the use packet carries
			return(true);
		} else if (SlotDrag->Unknown1C == 1 || SlotDrag->Unknown1C == 3) {
			if (SlotDrag->Unknown20) {
				if (sclient->CurrentView == sclient->StarbaseView) {
					int to_inv;
					const char *to_name;
					switch (InvType) {
						case INV_VAULT:
							to_inv = INV_SHIP_CARGO;
							to_name = "cargo";
							break;
						case INV_SHIP_CARGO:
							to_inv = INV_VAULT;
							to_name = "vault";
							break;
						default:
							return(true);
					}
					InvDataPeekClass *peek = SlotData->Unknown_10()->Unknown_688830();
					int num = peek->Get_Stack_Count(from_slot);
					if (num) {
						if (SlotDrag->Unknown1C == 1) num = 1;
						InvTransaction->Unknown_690AA0(InvType, from_slot, num, true, to_inv, -1);
						ItemTemplateClass *item = peek->Get_Item(from_slot, false);	// NAME 2 builder: the slot's item template
						if (item) {
							if (num == 1) {
								sclient->Print(0, "Transferring %s to %s.", item->Name.c_str(), to_name);
								return(handled);
							}
							sclient->Print(0, "Transferring stack of %d %s to %s.", num, item->Name.c_str(), to_name);
						}
					}
				}
			} else {
				InvDataPeekClass *peek = SlotData->Unknown_10()->Unknown_688830();
				ItemTemplateClass *item = peek->Get_Item(from_slot, true);	// NAME 2 builder: the slot's item template
				switch (InvType) {
					case INV_VENDOR:
						switch (SlotDrag->Unknown1C) {
							case 3:
								Buy_Item(true);
								sclient->Print(0, "Buying stack of %s.", item->Name.c_str());
								break;
							case 1:
								Buy_Item(false);
								sclient->Print(0, "Buying %s.", item->Name.c_str());
								break;
						}
						break;
					case 1:
						if (sclient->Unknown1298 && sclient->Unknown1298->Unknown_64EEA0()) {
							switch (SlotDrag->Unknown1C) {
								case 3: {
									InvDataPeekClass *peek = SlotData->Unknown_10()->Unknown_688830();
									int num = peek->Get_Stack_Count(from_slot);
									if (num) {
										InvTransaction->Unknown_690AA0(InvType, from_slot, num, true, 4, 0);
										sclient->Print(0, "Selling stack of %d %s.", num, item->Name.c_str());
									}
									break;
								}
								case 1:
									InvTransaction->Unknown_690AA0(InvType, from_slot, 1, true, 4, 0);
									sclient->Print(0, "Selling %s.", item->Name.c_str());
									break;
							}
						}
						break;
				}
			}
		}
	} else {
		GadgetClass *target = GadgetClass::Unknown_65F5F0(Client->As_Space_Client()->GadgetList, true, false);	// NAME 2 builder
		UIScutProxyGadgetClass *button;
		if (target && (button = target->As_UIScutProxyGadget()) != NULL) {
			if (ShortcutUI) {
				ShortcutUI->Create_Shortcut(from_slot, button);
				ShortcutUI->Save_Current();
			}
		} else if (!gadget->As_SlotDataShortcutGadget() && target) {
			SlotDataGadget *inv_gadget = target->As_SlotDataGadget();	// NAME 2 builder
			if (inv_gadget && inv_gadget->Unknown_670950() && inv_gadget->Unknown_670950()->Unknown_10()) {
				if (!inv_gadget->ReportEvents) return(handled);
				Unknown_5A0D00(from_slot, inv_gadget);
				return(!Is_Busy());
			}
			if (!target->Unknown_1C() && !target->Unknown_18()) return(handled);
			Unknown_5A0EB0(from_slot, SlotDrag->Unknown1C);
			return(!Is_Busy());
		}
	}
	return(handled);
}





















































































// NOT EXACT: 0.58: the client keeps the slot in ebx and spills the first list's peek, this the reverse (register allocation)
// 0x5A0D00
bool InventoryInterface::Unknown_5A0D00(int slot, SlotDataGadget *inv_gadget)  // NAME 1 neutral
{
	FAIL_IF(!inv_gadget) return(false);
	InvDataClass *inv = SlotData->Unknown_10();
	InvDataPeekClass *peek = inv->Unknown_688830();
	int id = peek->Get_Item_Template_ID(slot);
	if (id == -1 || id == -2) return(false);
	int num = 1;
	if (SlotDrag->Unknown1C != 1) {
		num = inv->Unknown_688850()->Get_Stack_Count(slot);
		if (num == 0) num = peek->Get_Stack_Count(slot);
	}
	InvDataClass *to = inv_gadget->Unknown_670950()->Unknown_10();	// NAME 2 builder: the inventory the item goes to
















	FAIL_IF(!to) return(false);
	int to_slot = inv_gadget->Get_Slot();
	bool all = (SlotDrag->Unknown1C == 3 || (SlotDrag->Unknown1C == 2 && SlotDrag->Unknown20));
	SelectedSlot = -1;
	Highlight_Selected();
	int to_inventory = to->InvType; return(InvTransaction->Unknown_690AA0(InvType, slot, num, all, to_inventory, to_slot));	// NAME 2 builder [to_inventory]: the inventory type of the inventory the item goes to
}

// 0x5A0EB0
bool InventoryInterface::Unknown_5A0EB0(int slot, int mode)  // NAME 1 neutral
{
	if (InvType == INV_VENDOR) return(false);
	int num = 1;
	if (mode != 1) {
		InvDataClass *inv = SlotData->Unknown_10();
		num = inv->Unknown_688850()->Get_Stack_Count(slot);
		if (num == 0) {
			inv = SlotData->Unknown_10();
			num = inv->Unknown_688830()->Get_Stack_Count(slot);
			if (num == 0) return(false);
		}
	}
	bool all = (mode == 3 || SlotDrag->Unknown20);
	if (InvType == INV_PLAYER_TRADE) {
		return(InvTransaction->Unknown_690AA0(16, slot, num, all, 1, -1));
	}
	return(InvTransaction->Unknown_690AA0(InvType, slot, num, all, 11, -1));
}


/*
**	Notes (UI1, 2026-11-09).
**	The object runs from 0x59E9B0 (its static initialisers) to 0x5A1110; 0x59E970 before it is the interrupt
**	display's (ui_scan.h's InterruptDisplayClass, constructor 0x59E2C0), not this file's. The strips (L9, 2026-11-11):
**	UIInvStripClass and the two classes over it, 0x59EA30-0x59F2C0, with the vector helpers 0x5A0FC0-0x5A1060 Add
**	uses and the adjustor thunks 0x5A10C0-0x5A1110 of the three tables. The two are plain classes (FN, 2026-12-06), not a
**	template's instances: the object emits both constructors, their deleting destructors and destructors before Add
**	(0x59EA30-0x59EF70), where a template's go behind the file's last function. VC6 inlines Add and
**	InventoryInterface's constructor in them though both are defined later.
**	The inline slots +0x90 and +0xA8 are emitted elsewhere (0x5851A0, 0x5851C0). 0x5A0450's second loop counts the
**	second list by the first one's Count, as the client does.
*/
