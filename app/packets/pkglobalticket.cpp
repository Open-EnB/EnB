// Earth & Beyond client (reconstruction): app\packets\pkglobalticket.cpp. Notes at the end of the file.
#include "pkglobalticket.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
GlobalTicketPacketClass::GlobalTicketPacketClass(int status, const CharacterTicketClass &ticket) :  // NAME 2 builder [status 2, ticket 2]
	Status(status),
	Ticket(ticket)
{
}

GlobalTicketPacketClass::GlobalTicketPacketClass(PacketClass *raw) :
	Ticket(0)
{
	raw->Get_Data(&Status);
	raw->Get_Data(&Ticket);
}

PacketClass *GlobalTicketPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(111, Get_Data_Size());
	raw->Add_Data(Status);
	raw->Add_Data(Ticket);
	return(raw);
}

int GlobalTicketPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Ticket).Get_Encoded_Size() + sizeof(int));
}

int GlobalTicketPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Global Ticket"));
}


/*
**	Reconstruction notes (pkglobalticket.cpp)
**
**	* Client 0x867520-0x867830 (each object ends with <string>'s guarded static 0xC416FC): GLOBAL_TICKET 111,
**	  written by hand (builder P9, 2026-10-27): the status and the login ticket (unknown_login_data.h's
**	  CharacterTicketClass) through PacketClass's Get / Add of its wire interface; the destructor is implicit (the
**	  client's 0x8675E0 stores no vtable of its own). Process_Packet is tsk_login.cpp's (0x76B730).
**	* The file name is provisional (no assert names it).
*/
