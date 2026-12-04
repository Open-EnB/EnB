// Earth & Beyond client (reconstruction): app\packets\pkmasterjoin.cpp. Notes at the end of the file.
#include "pkmasterjoin.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
MasterJoinPacketClass::MasterJoinPacketClass(const CharacterTicketClass &ticket) :  // NAME 2 builder [ticket 2]
	Ticket(ticket),
	Unknown58(0)
{
}

MasterJoinPacketClass::MasterJoinPacketClass(PacketClass *raw) :
	Ticket(0),
	Unknown58(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Ticket);
}

MasterJoinPacketClass::~MasterJoinPacketClass()
{
}

PacketClass *MasterJoinPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(53, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Ticket);
	return(raw);
}

int MasterJoinPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Ticket).Get_Encoded_Size());
}

int MasterJoinPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Master_Join"));
}


/*
**	Reconstruction notes (pkmasterjoin.cpp)
**
**	* Client 0x8974C0-0x8977D0 (0x897490 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x8977D0): MASTER_JOIN 53, written by hand (builder P6, 2026-10-27): the login ticket
**	  (unknown_login_data.h's CharacterTicketClass) through PacketClass's Get / Add of its wire interface.
**	* The file name is provisional (no assert names it).
*/
