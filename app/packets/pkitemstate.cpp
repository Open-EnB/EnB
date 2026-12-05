// Earth & Beyond client (reconstruction): app\packets\pkitemstate.cpp. Notes at the end of the file.
#include "pkitemstate.h"
#include <stdio.h>

ItemStatePacketClass::ItemStatePacketClass(int id, int inventory, int slot, int state, bool bool_val) :
	ID(id), State(state), BoolVal(bool_val), Inventory(inventory), Slot(slot)
{
}

ItemStatePacketClass::ItemStatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&ID, sizeof(ID));
	raw->Get_Data(&State, sizeof(State));
	raw->Get_Data(&BoolVal, sizeof(BoolVal));
	raw->Get_Data(&Inventory, sizeof(Inventory));
	raw->Get_Data(&Slot, sizeof(Slot));
}

PacketClass *ItemStatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(41, Get_Data_Size());
	raw->Add_Data(&ID, sizeof(ID));
	raw->Add_Data(&State, sizeof(State));
	raw->Add_Data(&BoolVal, sizeof(BoolVal));
	raw->Add_Data(&Inventory, sizeof(Inventory));
	raw->Add_Data(&Slot, sizeof(Slot));
	return(raw);
}

int ItemStatePacketClass::Get_Data_Size()
{
	return(sizeof(ID) + sizeof(State) + sizeof(BoolVal) + sizeof(Inventory) + sizeof(Slot));
}

int ItemStatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {ID=%d Inventory=%d Slot=%d State=%d BoolVal=%d}", "ItemStates", ID, Inventory, Slot, State, BoolVal));
}


/*
**	Reconstruction notes (pkitemstate.cpp)
**
**	* Client 0x895C00-0x895ED0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
