// Earth & Beyond client (reconstruction): app\packets\pkfindplayerrequest.cpp. Notes at the end of the file.
#include "pkfindplayerrequest.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
FindPlayerRequestPacketClass::FindPlayerRequestPacketClass(int unknown0c, const char *name, bool unknown51) :
	Unknown0C(unknown0c),
	Unknown51(unknown51)
{
	Safe_Strncpy(Name, sizeof(Name) - 1, name);
}

FindPlayerRequestPacketClass::FindPlayerRequestPacketClass(PacketClass *raw)
{
	int unknown51;
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(Name, sizeof(Name));
	Name[sizeof(Name) - 1] = 0;
	raw->Get_Data(&unknown51);
	Unknown51 = unknown51 != 0;
}

FindPlayerRequestPacketClass::~FindPlayerRequestPacketClass()
{
}

PacketClass *FindPlayerRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(181, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Name, sizeof(Name));
	int unknown51 = Unknown51;
	raw->Add_Data(unknown51);
	return(raw);
}

int FindPlayerRequestPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Name) + sizeof(int));
}

int FindPlayerRequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s", "FindPlayerRequest"));
}

FindPlayerResponsePacketClass::FindPlayerResponsePacketClass(int unknown0c, const char *name, bool unknown51, int unknown54) :
	Unknown0C(unknown0c),
	Unknown51(unknown51),
	Unknown54(unknown54)
{
	Safe_Strncpy(Name, sizeof(Name) - 1, name);
}

FindPlayerResponsePacketClass::FindPlayerResponsePacketClass(PacketClass *raw)
{
	int unknown51;
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(Name, sizeof(Name));
	Name[sizeof(Name) - 1] = 0;
	raw->Get_Data(&unknown51);
	Unknown51 = unknown51 != 0;
	raw->Get_Data(&Unknown54);
}

FindPlayerResponsePacketClass::~FindPlayerResponsePacketClass()
{
}

PacketClass *FindPlayerResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(182, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Name, sizeof(Name));
	int unknown51 = Unknown51;
	raw->Add_Data(unknown51);
	raw->Add_Data(Unknown54);
	return(raw);
}

int FindPlayerResponsePacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Name) + sizeof(int) + sizeof(Unknown54));
}

int FindPlayerResponsePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s", "FindPlayerResponse"));
}


/*
**	Reconstruction notes (pkfindplayerrequest.cpp)
**
**	* The client's object 0x886C70-0x887280 (after pkfindmember.cpp's guarded static 0x886C40; 0x887230's
**	  Print ends with this object's guarded static, 0xC416FC): opcodes 181 and 182 written by hand (builder
**	  P10, 2026-10-27). No assert names the file: pk + the first class's Print label, provisional (D10).
**	* Both classes carry a 0x41-byte name (Get reads 0x41 bytes and clears the last; the value constructors
**	  copy at most 0x40 with the bounded strcpy 0x4A1590) and a bool sent and received as an int.
**	* The implicit destructors: the object holds VirtualPacketClass's destructor copies 0x886E10 / 0x887100.
*/
