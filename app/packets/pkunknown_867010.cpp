// Earth & Beyond client (reconstruction): app\packets\pkunknown_867010.cpp. Notes at the end of the file.
#include "pkunknown_867010.h"
#include <stdio.h>

// @0x867010
GlobalShipNamePacketClass::GlobalShipNamePacketClass(const char *name) : Name(name), Unknown1C(0)
{
}

GlobalShipNamePacketClass::~GlobalShipNamePacketClass()	// NAME 1: neutral (D10)
{
}

GlobalShipNamePacketClass::GlobalShipNamePacketClass(PacketClass *raw) : Unknown1C(0)  // NAME 2 d24 [raw 1]
{
	char *string = raw->Get_String();
	Name = string;
	delete [] string;
}

PacketClass *GlobalShipNamePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(179, Get_Data_Size());
	raw->Add_String(Name.c_str());
	return(raw);
}

int GlobalShipNamePacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(Name.length() + 1);
}

int GlobalShipNamePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Name=%s}", "ShipName_Validate", Name.c_str()));
}


/*
**	Reconstruction notes (pkunknown_867010.cpp)
**
**	* Client 0x867010-0x8674F0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, neutral (D10): the object's first address).
*/
