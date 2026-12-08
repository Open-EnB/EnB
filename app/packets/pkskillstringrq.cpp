// Earth & Beyond client (reconstruction): app\packets\pkskillstringrq.cpp. Notes at the end of the file.
#include "pkskillstringrq.h"
#include <stdio.h>


RequestInfoPacketClass::RequestInfoPacketClass(int player_id, int request) : PlayerID(player_id), Request(request)  // NAME 2 builder [player_id 2, request 2]
{
}

RequestInfoPacketClass::RequestInfoPacketClass(PacketClass *raw)  // NAME 2 builder [raw 1]
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
	raw->Get_Data(&Request, sizeof(Request));
}

PacketClass *RequestInfoPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(81, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	raw->Add_Data(&Request, sizeof(Request));
	return(raw);
}

int RequestInfoPacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(sizeof(PlayerID) + sizeof(Request));
}

int RequestInfoPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {PlayerID=%d Request=%d}", "Request_Skill_Strinsg", PlayerID, Request));
}


/*
**	Reconstruction notes (pkskillstringrq.cpp)
**
**	* Client 0x8A2530-0x8A2780 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
