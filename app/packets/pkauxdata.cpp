// Earth & Beyond client (reconstruction): app\packets\pkauxdata.cpp. Notes at the end of the file.
#include "pkauxdata.h"
#include <stdio.h>
#include <string.h>

AuxDataPacketClass::AuxDataPacketClass(int game_id, const void *data, int size) : GameID(game_id)
{
	Data = new char[size];
	Size = size;
	memcpy(Data, data, Size);
	Channel = Get_Object_Channel(GameID, -1);
}

AuxDataPacketClass::AuxDataPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Size, sizeof(Size));
	Data = new char[Size];
	raw->Get_Data(Data, Size);
}

AuxDataPacketClass::~AuxDataPacketClass()
{
	if (Data != 0) {
		delete [] Data;
	}
}

PacketClass *AuxDataPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Packet_Type(), Get_Data_Size());  // NAME 1 neutral
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(Data, Size);
	return(raw);
}

int AuxDataPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Size) + Size);
}

int AuxDataPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	const char *name = Get_Name();
	int flags = *(int *)Data;
	return(sprintf(buffer, "%s {GameID=%d Size=%d Flags=%x}", name, GameID, Size, flags));
}

AuxDataPlayerVarPacketClass::AuxDataPlayerVarPacketClass(int game_id, const void *data, int size) : AuxDataPacketClass(game_id, data, size)
{
}

AuxDataPlayerVarPacketClass::AuxDataPlayerVarPacketClass(PacketClass *raw) : AuxDataPacketClass(raw)
{
}

AuxDataPlayerVarPacketClass::~AuxDataPlayerVarPacketClass()
{
}


/*
**	Reconstruction notes (pkauxdata.cpp)
**
**	* Client 0x876D30-0x877340 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand from the client (builder P, 2026-10-26): the aux data
**	  packet (opcode 27) and the player-variable one derived from it (28: its own Packet_Type, Get_Name
**	  and Process_Packet, cpacket.cpp's). Get_Channel, Packet_Type and Get_Name are inline (emitted
**	  before each class's scalar deleting destructor, where the vtable is first used).
**	* Build takes its opcode from Packet_Type. The constructor from fields sets Channel through
**	  VirtualPacketClass::Get_Object_Channel(GameID, -1); the one from the message leaves it unset.
**	* Print is not byte-exact: the client loads Size before the first dword of Data; Get_Name in a local
**	  puts its call first as the client's (attempts.py show 0x8770A0).
*/
