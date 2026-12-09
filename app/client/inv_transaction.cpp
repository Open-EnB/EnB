// Earth & Beyond client (reconstruction): app\client\inv_transaction.cpp, one move of inventory items (the client's file per
// its asserts, 'e:\build\beta\G\app\Client\inv_transaction.cpp' at 0xB90764). Notes at the end.
#include <string>
#include <string.h>
#include "sclient.h"
#include "..\shared\g_assert.h"
#include "..\packets\pkinventorymove.h"
#include "gadget.h"
#include "local_interface_sort.h"
#include "inv_transaction.h"
#include "..\shared\auth_product.h"
enum { MAX_ITEMS = -1, USER_SELECT_NO = 1 };	// NAME 5 assert [MAX_ITEMS, USER_SELECT_NO]: 'num == MAX_ITEMS', 'choice == USER_SELECT_NO'
#include "fontsys.h"	// FontSys, for sbaseview.h's RefCountPtr<FontSys>
// The quantity gadget
#include "gd_selct.h"
// The view it works in: sclient.h's UIClientViewClass (the client at +0x4C), from the view's slot +0x20
// (a line in place of the removed stand-in Unknown690880ViewClass, 2026-12-02: the asserts below keep the client's __LINE__ values)
// What 0x6908E0 takes: a view (ViewClass's slot +0x20 gives the UIClientViewClass, or 0)
// (a line in place of the removed stand-in Unknown6908E0Class, 2026-12-02)
#include "sbaseview.h"	// StarbaseViewClass: SpaceClientClass::StarbaseView's type (0x6908E0)
// 0x690880
InvTransactionClass::InvTransactionClass() :
	State(0),
	View(0),
	QuantityGadget(0),
	DropQuery(0),
	Num(0),
	FromInv(0),
	FromSlot(-1),
	ToInv(0),
	ToSlot(-1)
{
}

// 0x6908C0
void InvTransactionClass::Unknown_6908C0()
{
	Unknown_6908E0(0);
}

// 0x6908E0
void InvTransactionClass::Unknown_6908E0(UIViewClass *view)	// NAME 1 neutral [view 2 builder]: Set_View / Attach_View miss the thunk order
{
	if (view == View) return;
	Unknown_690FA0();
	if (QuantityGadget) {
		GadgetClass::Destroy(QuantityGadget);
		QuantityGadget = 0;
	}
	DropQuery = 0;
	View = view ? view->Unknown_20() : 0;
	if (View) {
		QuantityGadget = new SelectionGadgetClass(View, 0);
		QuantityGadget->Set_First_Sort_Group(true);
		QuantityGadget->Enable(false);
		LayerClass layer((SceneClass *)View->Unknown_50(), (CameraClass *)View->Unknown_54());
		SpaceClientClass *sclient = View->Client->As_Space_Client();	// NAME 1 [sclient, layer]: neutral
		if (sclient) {
			if (sclient->Is_In_Space()) {
				DropQuery = sclient->StarbaseView->Get_Unknown34();
			} else {
				DropQuery = sclient->MainView->Get_Unknown34();
			}
		}
	}
}


















































static inline bool Unknown_Busy(InvTransactionClass *t) { return(t->State != 0 || t->Unknown_6910C0()); }	// device (D302): inline-helper, holds 0x690AA0 (written out: residue 54; DV5)	// NAME 1 neutral [t 2]: neutral (D10)
// The State test and the query test (the later-defined 0x6910C0, inlined) through one inline helper: one return block, as the client
// 0x690AA0
bool InvTransactionClass::Unknown_690AA0(int from_inv, int from_slot, int num, bool all, int to_inv, int to_slot)	// NAME 2 builder [from_inv, from_slot, num, all]: the FAIL_IFs; NAME 1 [to_inv, to_slot]: Unknown_690D20's packet
{
	if (!View) return(false);
	FAIL_IF(num == 0) return(false);
	FAIL_IF(!all && (num == MAX_ITEMS)) return(false);
	FAIL_IF(from_inv == INV_NONE) return(false);
	FAIL_IF(from_slot < 0) return(false);
	if (Unknown_Busy(this)) return(false);



	FromSlot = from_slot;
	FromInv = from_inv;
	ToInv = to_inv;
	ToSlot = to_slot;
	Num = num;
	bool one = (num == 1 || all);	// NAME 1 [one]: neutral
	if (one) {
		State = 2;
	} else {
		LocalInterfaceSort sort(View, true);	// NAME 3 agree qwen+sonnet: neutral
		State = 1;
		QuantityGadget->Set_Max(Num);
		GadgetListManager *manager = View->Unknown2C;	QuantityGadget->Unknown_54(manager, 0);	// NAME 3 agree qwen+sonnet: the slot's parameter
		QuantityGadget->Enable(true);
	}


	Unknown_690D20();
	return(true);
}



















// The packet is a temporary: Send_Packet takes the constructor's return (eax), the EH state stored after the push
// 0x690D20
void InvTransactionClass::Unknown_690D20()
{
	FAIL_IF(!View) return;
	if (State == 0) return;
	if (State == 1) {
		Num = QuantityGadget->Value;
		if (!QuantityGadget->Finished) return;
		QuantityGadget->Enable(false);
		GadgetListManager *manager = View->Unknown2C;	QuantityGadget->Unknown_58(manager);	// NAME 3 agree qwen+sonnet: the slot's parameter
		if (Num == 0) {
			State = 0;
			return;
		}
		State = 2;
	}
	if (State == 2) {
		bool active = DropQuery->Active;	// NAME 3 agree qwen+sonnet: neutral
		if (active && !strcmp(DropQuery->Type, "UI_TRANSACTION_DUMP_ITEM")) {
			int choice = DropQuery->Unknown_5890B0("UI_TRANSACTION_DUMP_ITEM");	// NAME 2 builder [choice]: the assert's
			switch (choice) {
				case 0:
					return;
				default:
					DropQuery->Deactivate();























					G_ASSERT(choice == USER_SELECT_NO);
					State = 0;
					return;
				case 2:
					DropQuery->Deactivate();
					break;
			}
		} else if (ToInv == 11) {
			if (FromInv != 12 && FromInv != 14) {
				if (!active) {
					DropQuery->Unknown_588A70("UI_TRANSACTION_DUMP_ITEM", true, 0, 0, false, false); return;
				}
				State = 0; return;
			}
			ToInv = 1;
		}
		State = 3;
	}
	if (State != 3) return;
	ClientClass *client = View->Client;	// NAME 3 agree qwen+sonnet: neutral
	if (client) {
		int id = client->ShipID;	// NAME 1 [id]: neutral
		client->Send_Packet(&InvPacketClass(id, (InventoryEnum)FromInv, FromSlot, (InventoryEnum)ToInv, ToSlot, Num));
	}
	State = 0;
}



















// 0x690FA0
void InvTransactionClass::Unknown_690FA0()
{
	switch (State) {
		case 1:
			FAIL_IF(!QuantityGadget) return;
			QuantityGadget->Enable(false);
			QuantityGadget->Unknown_58(View->Unknown2C);
			break;
		case 2:


			FAIL_IF(!DropQuery) return;
			if (DropQuery->Active && !strcmp(DropQuery->Type, "UI_TRANSACTION_DUMP_ITEM")) {
				DropQuery->Deactivate();
			}
			break;
	}
	State = 0;
}

// 0x6910C0
bool InvTransactionClass::Unknown_6910C0()
{
	return(DropQuery->Active && !strcmp(DropQuery->Type, "UI_TRANSACTION_DUMP_ITEM"));
}

/*
**	Reconstruction notes. The client's file per its asserts ('e:\build\beta\G\app\Client\inv_transaction.cpp' at 0xB90764; lines
**	123-276), its object 0x690880-~0x691160: inv_trade_render.cpp's ends with the initialiser 0x690850. The class name is D24's, from the file.
**	The values of the asserts' names: num == MAX_ITEMS is -1, from_inv == INV_NONE is 0, choice == USER_SELECT_NO is 1.
*/
