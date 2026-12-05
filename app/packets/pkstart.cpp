// Earth & Beyond client (reconstruction): app\packets\pkstart.cpp. Notes at the end of the file.
#include "pkstart.h"
#include <stdio.h>


StartPacketClass::StartPacketClass(int, int player_id) : PlayerID(player_id)
{
}

StartPacketClass::StartPacketClass(PacketClass *raw)
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
}

PacketClass *StartPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(5, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	return(raw);
}

int StartPacketClass::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int StartPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {PlayerID=%d}", "Start", PlayerID));
}

StartAckPacketClass::StartAckPacketClass(int player_id) : PlayerID(player_id)
{
}

StartAckPacketClass::StartAckPacketClass(PacketClass *raw)
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
}

PacketClass *StartAckPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(6, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	return(raw);
}

int StartAckPacketClass::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int StartAckPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {PlayerID=%d}", "StartAck", PlayerID));
}


/*
**	Reconstruction notes (pkstart.cpp)
**
**	* Client 0x8A6610-0x8A6A50 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
