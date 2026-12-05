// Earth & Beyond client (reconstruction): app\packets\pkuitrigger.cpp. Notes at the end of the file.
#include "pkuitrigger.h"
#include <stdio.h>


UITriggerPacketClass::UITriggerPacketClass(int id, int action) : ID(id), Action(action)
{
}

UITriggerPacketClass::UITriggerPacketClass(PacketClass *raw)
{
	raw->Get_Data(&ID, sizeof(ID));
	raw->Get_Data(&Action, sizeof(Action));
}

PacketClass *UITriggerPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(101, Get_Data_Size());
	raw->Add_Data(&ID, sizeof(ID));
	raw->Add_Data(&Action, sizeof(Action));
	return(raw);
}

int UITriggerPacketClass::Get_Data_Size()
{
	return(sizeof(ID) + sizeof(Action));
}

int UITriggerPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {ID=%d Action=%d }", "UITrigger", ID, Action));
}


/*
**	Reconstruction notes (pkuitrigger.cpp)
**
**	* Client 0x8AB800-0x8ABA50 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
