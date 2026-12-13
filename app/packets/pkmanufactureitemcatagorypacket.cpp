// Earth & Beyond client (reconstruction): app\packets\pkmanufactureitemcatagorypacket.cpp. Notes at the end of the file.
#include "pkmanufactureitemcatagorypacket.h"
#include <stdio.h>

ManufactureSetModePacketClass::ManufactureSetModePacketClass(int player, int mode) : player(player), Mode(mode)  // NAME 2 builder [player 2, mode 2]
{
}

ManufactureSetModePacketClass::ManufactureSetModePacketClass(PacketClass *raw) : player(0), Mode(0)  // NAME 2 builder [raw 1]
{
	raw->Get_Data(&player);
	raw->Get_Data(&Mode);
}

PacketClass *ManufactureSetModePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(121, Get_Data_Size());
	raw->Add_Data(player);
	raw->Add_Data(Mode);
	return(raw);
}

int ManufactureSetModePacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(sizeof(player) + sizeof(Mode));
}

int ManufactureSetModePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char mode[128];
	return(sprintf(buffer, "Manufacture Item Category request {player=%d} Mode = %s", player, Value_To_String(mode, sizeof(mode) - 1, (ManufacturingModeEnum)Mode)));
}


ManufactureSetItemCategoryPacketClass::ManufactureSetItemCategoryPacketClass(int player, int category) : player(player), Category(category)
{
}

ManufactureSetItemCategoryPacketClass::ManufactureSetItemCategoryPacketClass(PacketClass *raw) : player(0), Category(-1)
{
	raw->Get_Data(&player);
	raw->Get_Data(&Category);
}

PacketClass *ManufactureSetItemCategoryPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(122, Get_Data_Size());
	raw->Add_Data(player);
	raw->Add_Data(Category);
	return(raw);
}

int ManufactureSetItemCategoryPacketClass::Get_Data_Size()
{
	return(sizeof(player) + sizeof(Category));
}

int ManufactureSetItemCategoryPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Manufacture Item Category request {player=%d} Category = %d", player, Category));
}

ManufactureSetItemIDPacketClass::ManufactureSetItemIDPacketClass(int player, int item_id) : player(player), ItemID(item_id)
{
}

ManufactureSetItemIDPacketClass::ManufactureSetItemIDPacketClass(PacketClass *raw) : player(0), ItemID(-1)
{
	raw->Get_Data(&player);
	raw->Get_Data(&ItemID);
}

PacketClass *ManufactureSetItemIDPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(123, Get_Data_Size());
	raw->Add_Data(player);
	raw->Add_Data(ItemID);
	return(raw);
}

int ManufactureSetItemIDPacketClass::Get_Data_Size()
{
	return(sizeof(player) + sizeof(ItemID));
}

int ManufactureSetItemIDPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Manufacture Set ItemID {player=%d} ItemID = %d", player, ItemID));
}

RefinerySetItemIDPacketClass::RefinerySetItemIDPacketClass(int player, int item_id) : player(player), ItemID(item_id)
{
}

RefinerySetItemIDPacketClass::RefinerySetItemIDPacketClass(PacketClass *raw) : player(0), ItemID(-1)
{
	raw->Get_Data(&player, sizeof(player));
	raw->Get_Data(&ItemID, sizeof(ItemID));
}

PacketClass *RefinerySetItemIDPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(124, Get_Data_Size());
	raw->Add_Data(&player, sizeof(player));
	raw->Add_Data(&ItemID, sizeof(ItemID));
	return(raw);
}

int RefinerySetItemIDPacketClass::Get_Data_Size()
{
	return(sizeof(player) + sizeof(ItemID));
}

int RefinerySetItemIDPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Refinery Set ItemID {player=%d} ItemID = %d", player, ItemID));
}

Packet_007DClass::Packet_007DClass(int player, int cargo_slot_id, int vault_slot_id) : player(player), CargoSlotID(cargo_slot_id), VaultSlotID(vault_slot_id)
{
}

Packet_007DClass::Packet_007DClass(PacketClass *raw) : player(0), CargoSlotID(-1), VaultSlotID(-1)
{
	raw->Get_Data(&player);
	raw->Get_Data(&CargoSlotID);
	raw->Get_Data(&VaultSlotID);
}

PacketClass *Packet_007DClass::Encode()
{
	PacketClass *raw = new PacketClass(125, Get_Data_Size());
	raw->Add_Data(player);
	raw->Add_Data(CargoSlotID);
	raw->Add_Data(VaultSlotID);
	return(raw);
}

int Packet_007DClass::Get_Data_Size()
{
	return(sizeof(player) + sizeof(CargoSlotID) + sizeof(VaultSlotID));
}

int Packet_007DClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Manufacture Set SlotID {player=%d} CargoSlotID = %d VaultSlotID = %d", player, CargoSlotID, VaultSlotID));
}

ManufactureActionPacketClass::ManufactureActionPacketClass(int player, int action_id) : player(player), ActionID(action_id)
{
}

ManufactureActionPacketClass::ManufactureActionPacketClass(PacketClass *raw) : player(0), ActionID(0)
{
	raw->Get_Data(&player);
	raw->Get_Data(&ActionID);
}

PacketClass *ManufactureActionPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(126, Get_Data_Size());
	raw->Add_Data(player);
	raw->Add_Data(ActionID);
	return(raw);
}

int ManufactureActionPacketClass::Get_Data_Size()
{
	return(sizeof(player) + sizeof(ActionID));
}

int ManufactureActionPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Manufacture Action {player=%d} ActionID = %d", player, ActionID));
}

ManufactureSetPacketClass::ManufactureSetPacketClass(int manufacture_id) : ManufactureID(manufacture_id)
{
}

ManufactureSetPacketClass::ManufactureSetPacketClass(PacketClass *raw)
{
	ManufactureID = 0;
	raw->Get_Data(&ManufactureID);
}

PacketClass *ManufactureSetPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(127, Get_Data_Size());
	raw->Add_Data(ManufactureID);
	return(raw);
}

int ManufactureSetPacketClass::Get_Data_Size()
{
	return(sizeof(ManufactureID));
}

int ManufactureSetPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Manufacture Set ManufactureID = %d", ManufactureID));
}

ManufactureSetTechLevelFilterPacketClass::ManufactureSetTechLevelFilterPacketClass(int player, bool mode, unsigned int bit_field) :
	Player(player),
	Mode(mode),
	BitField(bit_field)
{
}

ManufactureSetTechLevelFilterPacketClass::ManufactureSetTechLevelFilterPacketClass(PacketClass *raw) :
	Player(0),
	Mode(true),
	BitField(0)
{
	raw->Get_Data(&Player);
	raw->Get_Data(&Mode);
	raw->Get_Data((int *)&BitField);
}

PacketClass *ManufactureSetTechLevelFilterPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(128, Get_Data_Size());
	raw->Add_Data(Player);
	raw->Add_Data(Mode);
	raw->Add_Data((int)BitField);
	return(raw);
}

int ManufactureSetTechLevelFilterPacketClass::Get_Data_Size()
{
	return(sizeof(Player) + sizeof(Mode) + sizeof(BitField));
}

int ManufactureSetTechLevelFilterPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char text[128];
	return(sprintf(buffer, "Manufacture Tech Level Filter request {player=%d} Mode = %s BitField = %u", Player, Value_To_String(text, sizeof(text) - 1, Mode), BitField));
}


/*
**	Reconstruction notes (pkmanufactureitemcatagorypacket.cpp)
**
**	* Client 0x89B340-0x89C610 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* Opcodes 121 and 128 written by hand (builder P4, 2026-10-27).
*/
