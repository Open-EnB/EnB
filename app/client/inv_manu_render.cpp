// Earth & Beyond client (reconstruction): app\client\inv_manu_render.cpp, an inventory slot on the manufacturing screen
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\inv_manu_render.cpp' at 0xB900CC). Notes at the end.
#include <string>
#include <stdio.h>
#include "..\shared\g_assert.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static: 0x68B320, CRT entry 476)
#include "inv_manu_render.h"
#include "rendobj.h"
#include "fontmanager.h"
#include "shared/auxdata/aux_shipinv.h"	// the ship inventory's and item constructors (0x68BE10 / 0x68BE50 number them)
#include "inv_data_peek.h"	// InvDataPeekClass (InvDataClass::Unknown_688830)
#include "client.h"	// ItemTemplateClass (Get_Icon_Texture 0x831840, Name, TechLevel)
#include "shared/auxdata/aux_item.h"	// the item family's constructors
#include "inv_data.h"	// InvDataClass (Unknown_688830 / 688850) and slot_data.h's SlotDataClass (Unknown_10)

#include "..\shared\ro_funcs.h"	// Unknown_496730, Unknown_496AE0, Unknown_496110

#include "inv_render.h"	// Get_Roman_Numeral (0x68FA30)
#include "..\shared\auth_product.h"
// 0x68B370
InventoryManuRenderClass::InventoryManuRenderClass() :
	LevelText(0)
{
	LevelText = new FontSys("INVENTORY_LEVEL", 0, 0);
}

// 0x68B540
InventoryManuRenderClass::~InventoryManuRenderClass()
{
	if (LevelText) {
		LevelText->Remove();
		REF_PTR_RELEASE(LevelText);
	}
}

// 0x68B5E0
void InventoryManuRenderClass::Update_Render(bool force)
{
	int slot = Unknown20;	// NAME 1 [slot, data, item, count]: neutral
	if (slot != -1) {
		InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();
		CItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 2 builder
		if (!data->Status) {
			force = true;
		}
		if (item) {
			int count = data->Get_Stack_Count(slot);
			if (!data->Status) {
				force = true;
			}
			data = Peek_Inv_Data()->Unknown_688850();
			CItemTemplateClass *other = data->Get_Item(slot, false);	// NAME 3 agree qwen+sonnet: neutral
			if (!data->Status) {
				force = true;
			}
			if (other) {
				count = data->Get_Stack_Count(slot);
				if (!data->Status) {
					force = true;
				}
			}
			if (force) {
				Unknown_68BDA0(item->TechLevel);
			}
			Unknown_496AE0(Mesh, 0);
			if (count) {
				Unknown_496110(Mesh, 1.0f, 1.0f, 1.0f);
			} else {
				Unknown_496110(Mesh, 0.5f, 0.5f, 0.5f);
			}
		} else if (force) {
			Remove_Sub_Object(LevelText);
		}
	} else if (force) {
		Remove_Sub_Object(LevelText);
	}
	SlotDataRenderClass::Update_Render(force);
}

// 0x68B860
TextureClass *InventoryManuRenderClass::Unknown_34()
{
	int slot = Unknown20;
	if (slot != -1) {
		InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688850();	// NAME 2 builder
		CItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 2 builder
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



















// 0x68B980
const char *InventoryManuRenderClass::Get_Tooltip_String(std::string *string)
{
	char buffer[32];	// NAME 1 [buffer, data, item, quality]: neutral
	FAIL_IF(!string) return(0);
	SlotDataRenderClass::Get_Tooltip_String(string);
	InvDataPeekClass *data = Peek_Inv_Data()->Unknown_688830();	// NAME 2 builder
	int slot = Unknown20;
	CItemTemplateClass *item = data->Get_Item(slot, false);	// NAME 2 builder
	if (item) {
		*string += item->Name;
		*string += "\n";
		float structure = data->Get_Structure(slot);	// NAME 3 agree qwen+sonnet: neutral
		float quality = data->Get_Quality(slot);
		if (structure != -1.0f) {
			sprintf(buffer, "Quality %0.0f%%\n", quality * 100.0f);
			*string += buffer;
		}
	} else {
		*string += "Empty Slot\n";
	}
	return("NORMAL_SLOT");
}













// 0x68BCF0
InvDataClass *InventoryManuRenderClass::Peek_Inv_Data()
{
	SlotDataClass *sd = SlotData;
	FAIL_IF(!sd) return(0);

	InvDataClass *id = sd->Unknown_10();
	G_ASSERT(id);
	return(id);
}

// 0x68BD60
int InventoryManuRenderClass::Set_Sort_Level(int level)
{
	int result = SlotDataRenderClass::Set_Sort_Level(level);
	if (result) {
		result--;
	}
	Unknown_496730(LevelText, result, 0);
	return(result);
}

// 0x68BDA0
void InventoryManuRenderClass::Unknown_68BDA0(int value)
{
	if (value > 0) {
		LevelText->Set_Text(0, "%s", Get_Roman_Numeral(value));
		Add_Sub_Object(LevelText);
	} else {
		Remove_Sub_Object(LevelText);
	}
}

/*
**	Reconstruction notes. The client's file per its asserts ('e:\build\beta\G\app\Client\inv_manu_render.cpp' at 0xB900CC; lines
**	121-160), its object 0x68B370-0x68BEFA: permstr.h's initialiser 0x68BEC0 and its atexit 0x68BEF0 end it, inv_render.cpp's starts at 0x68BF10.
**	The class name is D24's, from the file. 0x68B370 is what slot_data_render.cpp called Unknown68B370Class.
*/
