// Earth & Beyond client (reconstruction): app\packets\pkuseinventory.cpp. Notes at the end of the file.
#include "pkuseinventory.h"
#include <stdio.h>

UseInventoryPacketClass::UseInventoryPacketClass(int game_id, int inventory, int slot) :
	GameID(game_id), Inventory(inventory), Slot(slot)
{
}

UseInventoryPacketClass::UseInventoryPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Inventory, sizeof(Inventory));
	raw->Get_Data(&Slot, sizeof(Slot));
}

PacketClass *UseInventoryPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(93, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Inventory, sizeof(Inventory));
	raw->Add_Data(&Slot, sizeof(Slot));
	return(raw);
}

int UseInventoryPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Inventory) + sizeof(Slot));
}

int UseInventoryPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Inventory=%d Slot=%d}", "Use inventory item", GameID, Inventory, Slot));
}


/*
**	Reconstruction notes (pkuseinventory.cpp)
**
**	* Client 0x8AE810-0x8AEAB0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
