// Earth & Beyond client (reconstruction): app\client\ui_inv.h, the inventory windows' base (the client's ui_inv.cpp per
// its asserts, 'e:\build\beta\G\app\Client\ui_inv.cpp' at 0xB803B0; this header's name is provisional, NAME 1, D137).
// Laid out from the constructor 0x59F3D0, the destructor 0x59F940 and the set-up 0x59F470 (UI1, 2026-11-09).
#ifndef UI_INV_H  // NAME 1 [ui_inv.h]: provisional header name for ui_inv.cpp
#define UI_INV_H

#include <vector>
#include <string>
#include "ui_slot_data.h"
#include "inv_transaction.h"

class SpaceClientClass;
class RenderObjClass;
class UIMeshClass;
class SlotDataGadget;		// gd_slot_data.h's slot gadgets
class SlotDataClass;			// slot_data.h's
class InvDataClass;				// client_item_property_builder.h's (0x59FE10)

// ui_inv.cpp's inventory window (0xD0 bytes, constructor 0x59F3D0, destructor 0x59F940 (deleting 0x59F440); tables
// 0xAF252C / 0xAF2520 / 0xAF2514): the base of the trade window (ui_trade.cpp), the mount points window (ui_mount.cpp)
// and the PDA's cargo, equipment and vault windows (pdaint.h)
class InventoryInterface : public SlotDataInterface  // NAME 5 thunk confirmed; was UIInvClass: 3 of 7 slots land, chance 7.4e-07 (FS 2026-12-04)
{
public:
	// Kind's values: the cases of 0x59F470
	enum
	{
		KIND_SHIP_CARGO = 0,	// NAME 2 builder: the kind's Name 'SHIP_CARGO'
		KIND_SHIP_EQUIP,	// NAME 2 builder: the kind's Name 'SHIP_EQUIP'
		KIND_HULK_CARGO,	// NAME 2 builder: the kind's Name 'HULK_CARGO'
		KIND_HULK_EQUIP,	// NAME 2 builder: the kind's Name 'HULK_EQUIP'
		KIND_HARVEST_CARGO,	// NAME 2 builder: the kind's Name 'HARVEST_CARGO'
		KIND_COMMOD_EXCHANGE_CARGO,	// NAME 2 builder: the kind's Name 'COMMOD_EXCHANGE_CARGO'
		KIND_COMMOD_EXCHANGE_VENDOR,	// NAME 2 builder: the kind's Name 'COMMOD_EXCHANGE_VENDOR'
		KIND_VENDOR_TRADE,	// NAME 2 builder: the kind's Name 'VENDOR_TRADE'
		KIND_SHIP_EQUIP_CARGO,	// NAME 2 builder: the kind's Name 'SHIP_EQUIP_CARGO'
		KIND_SHIP_EQUIP_EQUIP,	// NAME 2 builder: the kind's Name 'SHIP_EQUIP_EQUIP'
		KIND_PDA_CARGO,	// NAME 2 builder: the kind's Name 'PDA_CARGO'
		KIND_PDA_EQUIP,	// NAME 2 builder: the kind's Name 'PDA_EQUIP'
		KIND_MANUFACTURE_DISPLAY,	// NAME 2 builder: the kind's Name 'MANUFACTURE_DISPLAY'
		KIND_MANUFACTURE_SLOT,	// NAME 2 builder: the kind's Name 'MANUFACTURE_SLOT'
		KIND_MANUFACTURING_OVERRIDE,	// NAME 2 builder: the kind's Name 'MANUFACTURING_OVERRIDE'
		KIND_PLAYER_TRADE_DISPLAY,	// NAME 2 builder: the kind's Name 'PLAYER_TRADE_DISPLAY'
		KIND_TARGET_TRADE_DISPLAY,	// NAME 2 builder: the kind's Name 'TARGET_TRADE_DISPLAY'
		KIND_PLAYER_VAULT,	// NAME 2 builder: the kind's Name 'PLAYER_VAULT'
		KIND_REWARD_SLOT	// NAME 2 builder: the kind's Name 'REWARD_SLOT'
	};
// (the stand-in build's empty-window constructor went with it, 2026-11-21)


	InventoryInterface(SpaceClientClass *client, int kind);				// 0x59F3D0 (the kind into +0xBC: the trade window passes 7)  // NAME 5 thunk confirmed [client 2, kind 2]
	protected: virtual ~InventoryInterface(); public:								// 0x59F940 (deleting 0x59F440)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x59F470 (InvType and the flags by the kind; G_ASSERT 'InvType != INV_NONE' l.306)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Deactivate();							// 0x59FD70 (the transaction cancelled, then the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x59FDA0 (the transaction's steps)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x59FD00 (FAIL_IF '!InvTransaction' l.383)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual SlotDataClass *Unknown_88();				// 0x59FA00 (a new InvDataClass of InvType)  // NAME 1 neutral
	virtual InterfaceMemberClass *Unknown_90() { return(this); }	// +0x90 0x5851A0 (inline)  // NAME 1 neutral
	virtual bool Unknown_98(SlotDataGadget *slot_gadget, KernelEventClass *event, unsigned int mask);	// 0x59FE30 (FAIL_IF '!gadget->As_SlotDataShortcutGadget()' l.486)  // NAME 1 [slot_gadget, event, mask]: gd_slot_data.h's
	virtual bool Unknown_9C(int slot, bool arg);		// 0x59FA80 (the slot's item type within +0xC8)  // NAME 1 [slot, arg]: what it does with them
	virtual void Unknown_A4(std::string &name, int index, int arg);	// 0x59FB20 (Name, or 'Unknown', and '_%d')  // NAME 1 [name, index, arg]: what it does with them (arg unused)
	virtual const char *Unknown_A8() { return(Name); }	// +0xA8 0x5851C0 (inline)
	InvDataClass *Unknown_59FE10();						// 0x59FE10 (SlotData's slot +0x10; ui_trade.cpp calls it on the cargo window)  // NAME 1 neutral
	void Unknown_5A00C0(int *count, std::string *name);	// 0x5A00C0 (G_ASSERT 'InvType == INV_VENDOR' l.543, FAIL_IF 'slot == InvDataClass::NO_SLOT' l.546; the trade window's 0x652890: the count and the name of the buy)  // NAME 1 [count, name]: what 0x652890 prints
	bool Buy_Item(bool arg);						// 0x5A02E0 (G_ASSERT l.570, FAIL_IF l.573: the selected slot bought; the trade window's 0x652FF0 passes true)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_5A02E0: neutral
	bool Unknown_5A03B0(bool arg);						// 0x5A03B0 (FAIL_IF l.603: the selected slot sold; ui_trade.cpp's 0x652FF0 passes false, true)  // NAME 1 [arg]: neutral
	void Unknown_5A0450(int type, int *num_items, int *num_slots);	// 0x5A0450 (FAIL_IFs l.629 / 630; pdaint.cpp's 0x695E10 adds the three windows')  // NAME 2 builder [num_items, num_slots]: the FAIL_IFs; NAME 1 [type]: neutral
	void Unknown_5A05B0(SlotDataGadget *gadget, KernelEventClass *event, bool arg);	// 0x5A05B0 (0x59FE30: a click, 'TextClick03.wav')  // NAME 1 [gadget, event, arg]: neutral
	void Try_Drop(SlotDataGadget *gadget);	// 0x5A06C0 (no direct caller: the slot event 0x59FE30 inlines it; 0x5A0740 when idle and the view's drag is ours, then the drag cancelled)  // NAME 2 builder [gadget 2]; was Unknown_5A06C0
	bool Handle_Drop(SlotDataGadget *gadget);	// 0x5A0740 (FAIL_IFs '!sclient' l.744, 'from_slot == InvDataClass::NO_SLOT' l.751: the drop)  // NAME 3 agree qwen+sonnet [gadget 1 neutral]; was Unknown_5A0740: neutral
	bool Unknown_5A0D00(int slot, SlotDataGadget *inv_gadget);	// 0x5A0D00 (FAIL_IFs '!inv_gadget' l.942, '!to' l.969)  // NAME 2 builder [inv_gadget]: the FAIL_IF's; NAME 1 [slot]: neutral
	bool Unknown_5A0EB0(int slot, int mode);			// 0x5A0EB0 (0x5A0740)  // NAME 1 [slot, mode]: neutral
	bool Is_Busy() { return(InvTransaction->State != 0 || InvTransaction->Unknown_6910C0()); }	// (inline: 0x59FDA0, 0x59FE30, 0x5A05B0, 0x5A06C0)  // NAME 2: what it returns

	int Kind;											// +0xBC (the constructor's: 0 'SHIP_CARGO' .. 18 'REWARD_SLOT')  // NAME 2: what it chooses
	int InvType;										// +0xC0 (by the kind; the asserts')  // NAME 2 builder: the asserts'
	InvTransactionClass *InvTransaction;				// +0xC4 (0x59F470 news it; FAIL_IF '!InvTransaction')  // NAME 2 builder: the FAIL_IF's
	unsigned int UnknownC8;								// +0xC8 (the item types taken, a mask: 0x1000, -1)  // NAME 1: neutral (D10)
	const char *Name;									// +0xCC (the kind's: 'SHIP_CARGO', ...)  // NAME 2: what it holds
};

// The inventory strip (0xE0 bytes): an inventory window whose slots are sub-objects of a model, kept until the set-up
// 0x59F2C0 makes a button of each. No table or constructor of its own in the client (the constructor inline in
// its two subclasses', the destructor implicit: 0x59EBB0, the constructors' unwind).
class UIInvStripClass : public InventoryInterface	// NAME 2: what it is (the week's map calls it the inventory strip)
{
public:
// (the stand-in build's empty-window constructor went with it, 2026-11-21)


	UIInvStripClass(SpaceClientClass *client, int kind) : InventoryInterface(client, kind) {}	// (inline: 0x59EA30, 0x59EDC0)  // NAME 1 neutral [client 1, kind 2]: neutral
	virtual void One_Time();							// 0x59F2C0 (InventoryInterface's, then a button for each of SlotObjects through slot +0xAC, and SlotObjects emptied)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	void Add(RenderObjClass *robj);						// 0x59F060 (FAIL_IF '!robj' l.108; no caller left: inline in the constructors)  // NAME 2: what it does; NAME 2 builder [robj]: the FAIL_IF's

	std::vector<RenderObjClass *> SlotObjects;				// +0xD0 (the slots' sub-objects, a reference each, until the set-up)  // NAME 3 agree qwen+sonnet; was Robjs: the FAIL_IF's 'robj', plural
};

// The strips made from a model's sub-objects named by a format ('TSM01A.E%02d' and the index, count of them): two classes,
// alike but for the model's type. Their tables differ from InventoryInterface's only at +0x00 and +0x54.
// 0x59EA30: tables 0xAF2414 / 0xAF2408 / 0xAF23FC, destructor 0x59ECD0, deleting 0x59ECA0; no caller
class MeshInventoryInterface : public UIInvStripClass  // NAME 5 thunk confirmed; was UIInvMeshStripClass
{
public:
	MeshInventoryInterface(SpaceClientClass *client, UIMeshClass *model, int count, const char *format, int kind);	// 0x59EA30  // NAME 1 [client 1, model 1, count 2, format 2, kind 2]: the class's name
};

// 0x59EDC0: tables 0xAF2644 / 0xAF2638 / 0xAF262C, destructor 0x59EF70, deleting 0x59EF40; the manufacture, analyze,
// refinery, jobs and player trade windows' slot +0x54
class RObjInventoryInterface : public UIInvStripClass  // NAME 5 thunk confirmed; was UIInvRobjStripClass
{
public:
	RObjInventoryInterface(SpaceClientClass *client, RenderObjClass *model, int count, const char *format, int kind);	// 0x59EDC0 (6 'TSM01A.E%02d' 12, 1 'TSM01A.RESULT' 13, 1 'TSM01A.OVER' 14, 6 'TRADE00A.C%02d' 15, 1 'JNEWS00.C00' 18)  // NAME 3 agree qwen+sonnet [client 1, model 1, count 2, format 2, kind 2]
};

#endif // UI_INV_H
