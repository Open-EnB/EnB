// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\inv_transaction.h (name assumed from inv_transaction.cpp, whose __FILE__ is
**	at 0xB90764; the client holds no string of this header)
**
**	One move of inventory items: how many (the quantity gadget), the drop query, then the INVENTORY_MOVE packet. 0x24 bytes; ui_inv.cpp holds one.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef INV_TRANSACTION_H
#define INV_TRANSACTION_H

class SelectionGadgetClass;	// gd_selct.h's
class UIClientViewClass;	// sclient.h's view (the client at +0x4C)
class UIViewClass;		// sclient.h's
class DialogBoxInterface;

// An inventory's type: the cases of 0x689100 (inv_data.cpp). At file scope: two classes' asserts name its values unqualified
// ('from_inv == INV_NONE' in InvTransactionClass, 'InvType != INV_NONE' in InventoryInterface). PLACEMENT: provisional (D137): the client's declaring header is not shown (inv_data.h or a shared one).
enum InvTypeEnum	// NAME 2 builder: what it lists
{
	INV_NONE = 0,	// NAME 5 assert: 'InvType != INV_NONE' (l.306)
	INV_SHIP_CARGO = 1,	// NAME 2 builder: 'Inventory.Cargo' in 0x689100
	INV_SHIP_EQUIP = 2,	// NAME 2 builder: 'Inventory.Equipped' in 0x689100
	INV_VAULT = 3,	// NAME 2 builder: 'SecureInventory' in 0x689100
	INV_VENDOR = 4,	// NAME 5 assert: 'InvType == INV_VENDOR' (l.543 / 570)
	INV_HULK_EQUIP = 5,	// NAME 2 builder: 'Equipped' in 0x689100
	INV_HULK_CARGO = 6,	// NAME 2 builder: 'Cargo' in 0x689100
	INV_MANUFACTURE_TARGET = 12,	// NAME 2 builder: 'ManufactureTarget' in 0x689100
	INV_MANUFACTURE_COMPONENTS = 13,	// NAME 2 builder: 'ManufactureComponents' in 0x689100
	INV_MANUFACTURE_OVERRIDE = 14,	// NAME 2 builder: 'ManufactureOverride' in 0x689100
	INV_PLAYER_TRADE = 16,	// NAME 2 builder: 'Inventory.PlayerTrade' in 0x689100
	INV_TARGET_TRADE = 17,	// NAME 2 builder: 'Inventory.PlayerTrade' in 0x689100
	INV_HARVEST = 18,	// NAME 2 builder: 'HarvestableResources' in 0x689100
	INV_REWARD = 19,	// NAME 2 builder: 'RewardInventory' in 0x689100
	INV_OVERFLOW = 20	// NAME 2 builder: 'OverflowInventory' in 0x689100
};

class InvTransactionClass	// NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\Client\inv_transaction.cpp
{
public:
	InvTransactionClass();														// 0x690880 (ui_inv.cpp's 0x59F470)	// NAME 3 agree qwen+sonnet
	void Unknown_6908C0();														// 0x6908C0
	void Unknown_6908E0(UIViewClass *view);								// 0x6908E0 (the view, the gadget, the query)  // NAME 1 neutral [view 2 builder]: Set_View / Attach_View miss the thunk order; view the view whose slot +0x20 gives View (was arg)
	bool Unknown_690AA0(int from_inv, int from_slot, int num, bool all, int to_inv, int to_slot);	// 0x690AA0 (starts one)
	void Unknown_690D20();														// 0x690D20 (the steps)
	void Unknown_690FA0();														// 0x690FA0 (cancels it)
	bool Unknown_6910C0();														// 0x6910C0 (the query is up)

	int State;																	// +0x00 (0 none, 1 the quantity, 2 the query, 3 send)  // NAME 3 agree qwen+sonnet: what it holds
	UIClientViewClass *View;												// +0x04  // NAME 2 builder: the FAIL_IF '!View'
	SelectionGadgetClass *QuantityGadget;											// +0x08  // NAME 3 agree qwen+sonnet: the FAIL_IF
	DialogBoxInterface *DropQuery;												// +0x0C  // NAME 2 builder: the FAIL_IF
	int Num;																	// +0x10  // NAME 2 builder: the FAIL_IF's num
	int FromInv;																// +0x14  // NAME 3 agree qwen+sonnet: the FAIL_IF's from_inv
	int FromSlot;																// +0x18  // NAME 3 agree qwen+sonnet: the FAIL_IF's from_slot
	int ToInv;																	// +0x1C  // NAME 3 agree qwen+sonnet: the packet's constructor
	int ToSlot;																	// +0x20  // NAME 3 agree qwen+sonnet: the packet's constructor
};

#endif
