// Earth & Beyond client (reconstruction): app\packets\pkoption.cpp. Notes at the end of the file.
#include "pkoption.h"
#include <stdio.h>

OptionPacketClass::OptionPacketClass(int game_id, int option_type, bool option_var) :
	GameID(game_id),
	OptionType(option_type),
	OptionVar(option_var)
{
}

OptionPacketClass::OptionPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&OptionType, sizeof(OptionType));
	raw->Get_Data(&OptionVar, sizeof(OptionVar));
}

PacketClass *OptionPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(46, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&OptionType, sizeof(OptionType));
	raw->Add_Data(&OptionVar, sizeof(OptionVar));
	return(raw);
}

int OptionPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(OptionType) + sizeof(OptionVar));
}

int OptionPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {GameID=%d OptionType=%d OptionVar=%d}", "Option", GameID, OptionType, OptionVar));
}


/*
**	Reconstruction notes (pkoption.cpp)
**
**	* Client 0x89F490-0x89F710 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
