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
#include "pdaint.h"	// PDAInterface::Unknown_695E10
#include "inv_data.h"	// InvDataClass, its list InvDataPeekClass (inv_data_peek.h)
#include "client.h"	// ItemTemplateClass (0x68AAA0's item)
#include "sclient.h"	// SpaceClientClass (its PDAWindow +0x1284), Unknown_BE67BC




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




























// (the counter through SlotDataClass::Get_Client(); the item's G_ASSERT before the name ternary: one test, the item arm out of line)
// 0x68FE10
void InvTradeRenderClass::Update_Render(bool force)
{
	InventoryRenderClass::Update_Render(force);
	int slot = Unknown20;
	bool hidden = true;	// NAME 1 [hidden, data, cost, stack, slots, owned, name, item]: neutral
	if (slot != -1) {
		hidden = false;
		InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();	// NAME 1 neutral: the inventory list (a filler name)
		if (!force && !data->Slot_Changed(slot)) {
			return;
		}
		if (CostText) {
			MoneyType cost = data->Get_Price(slot);	// NAME 2 builder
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
			PDAInterface *counter = Peek_Inv_Data()->Get_Client()->PDAWindow;	// NAME 1 [counter]: neutral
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








			ItemTemplateClass *item = data->Get_Item(slot, true);	// NAME 2 builder
			G_ASSERT(item); name = item ? item->Name : std::string("Item Unknown");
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
	CostText = Create_Peek(TheFontManager->Get_Style(name, robj));



	G_ASSERT(CostText);
	if (CostText) CostText->Set_Hidden(true);

	sprintf(name, "stack%02d_%s", index, suffix);
	StackText = Create_Peek(TheFontManager->Get_Style(name, robj));
	G_ASSERT(StackText);
	if (StackText) StackText->Set_Hidden(true);

	sprintf(name, "owned_title%02d_%s", index, suffix);
	OwnedText = Create_Peek(TheFontManager->Get_Style(name, robj));
	G_ASSERT(OwnedText);
	if (OwnedText) OwnedText->Set_Hidden(true);

	sprintf(name, "owned%02d_%s", index, suffix);
	OwnedTextValue = Create_Peek(TheFontManager->Get_Style(name, robj));
	G_ASSERT(OwnedTextValue);
	if (OwnedTextValue) OwnedTextValue->Set_Hidden(true);
}

/*
**	Reconstruction notes. The client's file per its asserts ('e:\build\beta\G\app\Client\inv_trade_render.cpp' at 0xB905A8; lines
**	115-185), its object from 0x68FB60: inv_render.cpp's ends at 0x68FB4A, `<string>`'s initialiser. The class name is D24's, from the file.
**	The constructor 0x68FB60 and destructor 0x68FC80 moved here from inv_render.cpp (D209, P-IR3-1 (b)): 0x68FAE0 (inv_render's header
**	initialiser, credited by inv_render's range, D100) fell out of that range and is lost outright, accepted by the user under D66.
*/
