// Earth & Beyond client (reconstruction): app\packets\pktilt.cpp. Notes at the end of the file.
#include "pktilt.h"
#include <stdio.h>


TiltPacketClass::TiltPacketClass(int game_id, float intensity) : GameID(game_id), Intensity(intensity)
{
}

TiltPacketClass::TiltPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Intensity, sizeof(Intensity));
}

PacketClass *TiltPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(19, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Intensity, sizeof(Intensity));
	return(raw);
}

int TiltPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Intensity));
}

int TiltPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Intensity=%f}", "Tilt", GameID, Intensity));
}


/*
**	Reconstruction notes (pktilt.cpp)
**
**	* Client 0x8AAAB0-0x8AAD20 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
