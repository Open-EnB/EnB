// Earth & Beyond client (reconstruction): app\packets\pkversionrequest.cpp. Notes at the end of the file.
#include "pkversionrequest.h"
#include <stdio.h>


VersionRequestPacketClass::VersionRequestPacketClass(int major, int minor) : Major(major), Minor(minor)
{
}

VersionRequestPacketClass::VersionRequestPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Major);
	raw->Get_Data(&Minor);
}

PacketClass *VersionRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(0, Get_Data_Size());
	raw->Add_Data(Major);
	raw->Add_Data(Minor);
	return(raw);
}

int VersionRequestPacketClass::Get_Data_Size()
{
	return(sizeof(Major) + sizeof(Minor));
}

int VersionRequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "VersionRequest { Major=%d Minor=%d }", Major, Minor));
}

VersionResponsePacketClass::VersionResponsePacketClass(int status) : Status(status)
{
}

VersionResponsePacketClass::VersionResponsePacketClass(PacketClass *raw)
{
	raw->Get_Data(&Status, sizeof(Status));
}

PacketClass *VersionResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(1, Get_Data_Size());
	raw->Add_Data(&Status, sizeof(Status));
	return(raw);
}

int VersionResponsePacketClass::Get_Data_Size()
{
	return(sizeof(Status));
}

int VersionResponsePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "VersionResponse { Status=%d }", Status));
}


/*
**	Reconstruction notes (pkversionrequest.cpp)
**
**	* Client 0x8B15F0-0x8B1A70 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
