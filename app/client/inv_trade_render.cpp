// Earth & Beyond client (reconstruction): app\client\inv_trade_render.cpp, an inventory slot on the trade screen
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\inv_trade_render.cpp' at 0xB905A8). Notes at the end.
#include <string>
#include <stdio.h>
#include "..\shared\g_assert.h"
#include "..\shared\money.h"
#include "inv_trade_render.h"
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0x68FB10, CRT entry 483)
#include "rendobj.h"
#include "fontmanager.h"
#include "fontdatabase.h"
// inv_data.cpp's, as far as this file calls it (its list: inv_data_peek.h's class, declared here as far as used: the header's statics would change this file's initialiser 0x690850)
class InvDataPeekItem { public: char Unknown00[0x14]; std::string Unknown14; };	// NAME 3 agree qwen+sonnet [InvDataPeekItem, Unknown00 1 neutral, Unknown14 1 neutral]; was Unknown688830Item: neutral (D10)
struct InvDataPeekItemStruct; class InvDataPeekClass { public: InvDataPeekItemStruct *Get_Item(int slot, bool flag); int Get_Item_Template_ID(int slot); bool Slot_Changed(int slot); MoneyClass Get_Price(int slot); }; typedef InvDataPeekClass Unknown688830Class;	// inv_data_peek.h's, as this file calls it  // NAME 1: neutral (D10)
class PDAInterface { public: void Unknown_695E10(int type, int *num_items, int *num_slots); };  // NAME 5: thunk order A, binary.md 5.11; pdaint.h's, as far as this file calls it
class SpaceClientClass { public: char Unknown00[0x1284]; PDAInterface *Unknown1284; };  // NAME 5: thunk order A, binary.md 5.11; sclient.cpp's, as far as this file reads it
class InvDataClass { public: Unknown688830Class *Unknown_688830(); char Unknown00[0x20]; SpaceClientClass *Client; };	// NAME 2 builder: Peek_Inv_Data, inv_data's __FILE__ 0xB90004
extern FontStringFilesClass *Unknown_BE67BC;	// NAME 1: neutral (D10)
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)
#include "..\shared\auth_product.h"

// 0x68FB60
InvTradeRenderClass::InvTradeRenderClass() :
	InventoryRenderClass(true),
	DescriptionGroup(0)
{
	Unknown_BE67BC->Load("fa_ce02a.ini");
}

// 0x68FC80
InvTradeRenderClass::~InvTradeRenderClass()
{
	DescriptionGroup = 0;
	Unknown_BE67BC->Unload("fa_ce02a.ini");
}




























// NOT EXACT: 0x68FE10, 26 rows: register and block order (the item's name arm sits after the function's last jump in the client)
// 0x68FE10
void InvTradeRenderClass::Update_Render(bool force)
{
	InventoryRenderClass::Update_Render(force);
	int slot = Unknown20;
	bool hidden = true;	// NAME 1 [hidden, data, cost, stack, slots, owned, name, item]: neutral
	if (slot != -1) {
		hidden = false;
		Unknown688830Class *data = Peek_Inv_Data()->Unknown_688830();
		if (!force && !data->Slot_Changed(slot)) {
			return;
		}
		if (CostText) {
			MoneyClass cost = data->Get_Price(slot);
			CostText->Set_Text(0, "Cost: %s each", cost.Amount_As_Text(true).c_str());
		}
		if (StackText) {
			int stack = Unknown_68D7E0(slot);
			if (stack > 1) {
				StackText->Set_Text(0, "%d per stack", stack);
			} else {
				StackText->Set_Text(0, " ");
			}
		}
		if (OwnedTextValue) {
			int slots = 0;
			int owned = 0;
			PDAInterface *counter = Peek_Inv_Data()->Client->Unknown1284;	// NAME 1 [counter]: neutral
			counter->Unknown_695E10(data->Get_Item_Template_ID(slot), &owned, &slots);
			if (slots > 1) {
				OwnedTextValue->Set_Text(0, "Owned: %d in %d slots", owned, slots);
			} else if (owned > 0) {
				OwnedTextValue->Set_Text(0, "Owned: %d", owned);
			} else {
				OwnedTextValue->Set_Text(0, " ");
			}
		}


		if (DescriptionGroup) {
			std::string name;








			InvDataPeekItem *item = (InvDataPeekItem *)data->Get_Item(slot, true);
			name = !item ? (G_ASSERT(item), std::string("Item Unknown")) : item->Unknown14;
			DescriptionGroup->Unknown_6D0A70(DescriptionTextName.c_str(), name.c_str());
			DescriptionGroup->Unknown_6D0A70(DescriptionBodyName.c_str(), " ");
		}
	}
	if (force) {
		if (CostText) {
			CostText->Set_Hidden(hidden);
		}
		if (StackText) {
			StackText->Set_Hidden(hidden);
		}
		if (OwnedText) {
			OwnedText->Set_Hidden(hidden);
		}
		if (OwnedTextValue) {
			OwnedTextValue->Set_Hidden(hidden);
		}
		if (DescriptionGroup) {
			if (hidden) {
				DescriptionGroup->Unknown_6D0550(DescriptionTextName.c_str());
				DescriptionGroup->Unknown_6D0550(DescriptionBodyName.c_str());
			} else {
				DescriptionGroup->Unknown_6D0390(DescriptionTextName.c_str());
				DescriptionGroup->Unknown_6D0390(DescriptionBodyName.c_str());
			}
		}
	}
}





// 0x6902E0
void InvTradeRenderClass::Unknown_6902E0(RenderObjClass *robj, int index, const char *suffix)	// NAME 1 [index, suffix]: neutral
{
	FAIL_IF(!robj) return;
	char name[128];	// NAME 1 [name]: neutral
	sprintf(name, "WRAP_text%02d_%s", index, suffix);
	DescriptionTextName = name;
	sprintf(name, "WRAP_BODY%02d_%s", index, suffix);
	DescriptionBodyName = name;




	DescriptionGroup = TheFontManager->Find(robj);
	G_ASSERT(DescriptionGroup);
	DescriptionGroup->Unknown_6D0A70(DescriptionTextName.c_str(), " ");
	sprintf(name, "cost%02d_%s", index, suffix);
	CostText = Create_Get(TheFontManager->Get_Style(name, robj));



	G_ASSERT(CostText);
	if (CostText) CostText->Set_Hidden(true);

	sprintf(name, "stack%02d_%s", index, suffix);
	StackText = Create_Get(TheFontManager->Get_Style(name, robj));
	G_ASSERT(StackText);
	if (StackText) StackText->Set_Hidden(true);

	sprintf(name, "owned_title%02d_%s", index, suffix);
	OwnedText = Create_Get(TheFontManager->Get_Style(name, robj));
	G_ASSERT(OwnedText);
	if (OwnedText) OwnedText->Set_Hidden(true);

	sprintf(name, "owned%02d_%s", index, suffix);
	OwnedTextValue = Create_Get(TheFontManager->Get_Style(name, robj));
	G_ASSERT(OwnedTextValue);
	if (OwnedTextValue) OwnedTextValue->Set_Hidden(true);
}

/*
**	Reconstruction notes. The client's file per its asserts ('e:\build\beta\G\app\Client\inv_trade_render.cpp' at 0xB905A8; lines
**	115-185), its object from 0x68FB60: inv_render.cpp's ends at 0x68FB4A, `<string>`'s initialiser. The class name is D24's, from the file.
**	The constructor 0x68FB60 and destructor 0x68FC80 moved here from inv_render.cpp (D209, P-IR3-1 (b)): 0x68FAE0 (inv_render's header
**	initialiser, credited by inv_render's range, D100) fell out of that range and is lost outright, accepted by the user under D66.
*/
