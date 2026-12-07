// Earth & Beyond client (reconstruction): app\client\inv_data.cpp, an inventory's slot data
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\inv_data.cpp' at 0xB8FDC4). Notes at the end.
#include "inv_data.h"
#include "sclient.h"
#include "co.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"








// 0x688410
InvDataClass::InvDataClass(int inv_type, SpaceClientClass *client) :
	SlotDataClass(client),
	InvType(inv_type),
	Items(client, Get_List_Name(inv_type, 0), inv_type == INV_SHIP_EQUIP),
	Ammo(client, Get_List_Name(inv_type, 1), false),
	Unknown15C((unsigned int)-1),
	ItemTypes(0)
{
}


// 0x6886D0
InvDataClass::~InvDataClass()
{
}

// 0x688830
InvDataPeekClass *InvDataClass::Unknown_688830()
{
	return(&Items);
}

// 0x688850
InvDataPeekClass *InvDataClass::Unknown_688850()
{
	return(&Ammo);
}


// 0x688870
void InvDataClass::Set_Filter(unsigned int mask, const std::hash_set<int> *ids)
{
	Unknown15C = mask;
	if (ids != NULL) {
		Unknown164 = *ids;
		if (Unknown164.size() == 0) {
			Unknown164.insert(-1);
		}
	} else {
		Unknown164.clear();
	}
	Unknown_6A7860();
}


































// 0x6889F0
AuxDataClass *InvDataClass::Get_Aux_Data()
{
	G_ASSERT(!Peek_Object());
	AuxDataClass *root = NULL;	// NAME 2 builder
	ClientObjectClass *object = NULL;
	switch (InvType) {
		case INV_VAULT:
		case INV_REWARD:
		case INV_OVERFLOW:
			root = (AuxDataClass *)Get_Client()->AuxData;
			break;
		case INV_SHIP_CARGO:
		case INV_SHIP_EQUIP:
			object = Get_Client()->Get_Ship();
			break;
		case INV_VENDOR:
			root = (AuxDataClass *)Get_Client()->AuxData;
			break;
		case INV_HULK_EQUIP:
		case INV_HULK_CARGO:
		case INV_HARVEST:
			object = Get_Client()->Get_Target();
			break;
		case INV_MANUFACTURE_TARGET:
		case INV_MANUFACTURE_COMPONENTS:
		case INV_MANUFACTURE_OVERRIDE:
			object = Get_Client()->Unknown_74BF80();
			break;
		case INV_PLAYER_TRADE:
			object = Get_Client()->Get_Ship();
			break;
		case INV_TARGET_TRADE:
			object = Get_Client()->Find_Object(Get_Client()->Get_Trade_Partner_ID());
			break;













		default:
			G_ASSERT(false);
			return(NULL);
	}
	if (object != NULL && (root = object->AuxData) != NULL) {
		Unknown_08(object);
	}
	Items.Attach(root);
	Ammo.Attach(root);
	return(root);
}

// 0x688B50
bool InvDataClass::Unknown_18()
{
	if (Items.Changed()) {
		return(true);
	}
	return(Ammo.Changed() ? true : false);
}

// (slot / index typed as the vectors' unsigned long: the client passes their own address to push_back; slot < count signed)
// 0x688B90
bool InvDataClass::Unknown_20()
{
	if (!Unknown_688F70()) {
		return(false);
	}
	SlotDataClass::Clear_Data();
	unsigned int &seen = ItemTypes; seen = 0;
	bool filtered = (Unknown164.size() != 0);
	unsigned long index = 0;
	int count = Items.SlotCount;
	for (unsigned long slot = 0; (int)slot < count; slot++) {
		int id = Items.Get_Item_Template_ID(slot);
		bool show = false;
		if (id != -2) {
			if (Unknown15C == (unsigned int)-1) {
				show = true;
			}
			if (id != -1) {
				ItemTemplateClass *item = Items.Get_Item(slot, true);	// NAME 2 builder: the slot's item template
				if (Items.Status != 2 && item != NULL) {
					unsigned int bit = (item->ItemType == -1) ? 0 : (1 << item->ItemType);	// NAME 2 builder: the item type's bit
					seen |= bit;
					if ((Unknown15C & bit) == bit) {
						if (filtered) {
							show = (Unknown164.find(id) != Unknown164.end());
						} else {
							show = true;
						}
					}
				}
			}
		}
		if (show) {
			Unknown40.push_back(slot);
			Unknown30.push_back(index);
			index++;
		} else {
			Unknown30.push_back(-1);
		}
	}
	return(true);
}


// 0x688EF0
void InvDataClass::Clear_Data()
{
	ItemTypes = 0;
	SlotUsed.clear();
	AuxDataClass *root = Peek_Aux_Data();	// NAME 2 builder
	Items.Attach(root);
	Ammo.Attach(root);
	SlotDataClass::Clear_Data();
}


// 0x688F70
bool InvDataClass::Unknown_688F70()
{
	int count = Items.SlotCount;
	std::vector<bool> used;
	for (int slot = 0; slot < count; slot++) {
		used.push_back(Items.Get_Item_Template_ID(slot) != -2);
	}
	if (SlotUsed != used) {
		SlotUsed.swap(used);
		return(true);
	}
	return(false);
}














































































// 0x689100
const char *InvDataClass::Get_List_Name(int inv_type, int list)
{
	switch (list) {
		case 0:
			switch (inv_type) {
				case INV_SHIP_CARGO: return("Inventory.Cargo");
				case INV_SHIP_EQUIP: return("Inventory.Equipped");
				case INV_VAULT: return("SecureInventory");
				case INV_VENDOR: return("VendorInventory");
				case INV_HULK_EQUIP: return("Equipped");
				case INV_HULK_CARGO: return("Cargo");
				case INV_HARVEST: return("HarvestableResources");
				case INV_MANUFACTURE_TARGET: return("ManufactureTarget");
				case INV_MANUFACTURE_COMPONENTS: return("ManufactureComponents");
				case INV_MANUFACTURE_OVERRIDE: return("ManufactureOverride");
				case INV_PLAYER_TRADE:
				case INV_TARGET_TRADE: return("Inventory.PlayerTrade");
				case INV_REWARD: return("RewardInventory");
				case INV_OVERFLOW: return("OverflowInventory");
			}
			break;
		case 1:
			switch (inv_type) {
				case INV_SHIP_EQUIP: return("Inventory.Ammo");
				case INV_SHIP_CARGO: case INV_VAULT: case INV_VENDOR: case INV_HULK_EQUIP: case INV_HULK_CARGO: case INV_MANUFACTURE_TARGET: case INV_MANUFACTURE_COMPONENTS: case INV_MANUFACTURE_OVERRIDE: case INV_PLAYER_TRADE: case INV_TARGET_TRADE: case INV_HARVEST: case INV_REWARD: case INV_OVERFLOW:
					return("");
			}
			break;
	}
	G_ASSERT(false);
	return("");
}

/*
**	Notes.
**	Object 0x688410-0x6894FF: the constructor first, 0x689100 (the lists' names) the last function of the file's own;
**	the SGI hash_set's and vector<bool>'s template members follow it (0x689270, 0x689290, 0x6894E0 on). Asserts:
**	'!Peek_Object()' l.97 and 'false' l.143 in 0x6889F0, 'false' l.343 in 0x689100.
**	Each inventory type reads its aux tree's root from a different place (0x6889F0): the player's own (SpaceClientClass +0x12C0)
**	for the vault, vendor, reward and overflow lists, else the object's (+0x88) for the ship, the target, the
**	manufacturing object or the trade partner, which the slot data then watches.
*/
