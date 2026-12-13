// Earth & Beyond client (reconstruction): app\packets\pklogin.cpp. Notes at the end of the file.
#include "pklogin.h"
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40; PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown
#include <stdio.h>
#include <string.h>
#include "..\shared\auth_product.h"
LoginPacketClass::LoginPacketClass(CharacterTicketClass &ticket, const char *name, int unknown) :  // NAME 5 thunk probable [ticket 2]
	Ticket(ticket),
	UnknownA4(unknown)
{
	TimeReceived = 0;
	TimeSent = 0;
	UnknownA8 = 0;
	UnknownAC = 0;
	UnknownB0 = 0;
	Name[0] = 0;
	if (name != NULL) {
		strncpy(Name, name, sizeof(Name) - 1);
	}
	Name[sizeof(Name) - 1] = 0;
}

LoginPacketClass::LoginPacketClass(PacketClass *raw) :
	Ticket(0)
{
	raw->Get_Data(&Ticket);
	raw->Get_Data(&TimeSent, sizeof(TimeSent));
	TimeReceived = Get_Milliseconds();
	raw->Get_Data(Name, sizeof(Name));
	raw->Get_Data(&UnknownA4, sizeof(UnknownA4));
	UnknownA8 = 0;
	UnknownAC = 0;
	UnknownB0 = 0;
}

LoginPacketClass::~LoginPacketClass()
{
}

PacketClass *LoginPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(2, Get_Data_Size());
	raw->Add_Data(Ticket);
	TimeSent = Get_Milliseconds();
	raw->Add_Data(&TimeSent, sizeof(TimeSent));
	raw->Add_Data(Name, sizeof(Name));
	raw->Add_Data(&UnknownA4, sizeof(UnknownA4));
	return(raw);
}

int LoginPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Ticket).Get_Encoded_Size() + sizeof(TimeSent) + sizeof(Name) + sizeof(UnknownA4));
}

int LoginPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {TimeSent=%u TimeReceived=%u}", "Login", TimeSent, TimeReceived));
}


/*
**	Reconstruction notes (pklogin.cpp)
**
**	* Client 0x89A740-0x89AB00 (each object ends with <string>'s guarded static 0xC416FC): LOGIN 2, written
**	  by hand (builder P9, 2026-10-27): the login ticket (unknown_login_data.h's CharacterTicketClass) through
**	  PacketClass's Get / Add of its wire interface, a time stamp as pkrequesttime.cpp's, a 0x41-byte name
**	  and an int. The destructor is declared (the client's 0x89A940 stores the class's own vtable first).
**	* The file name is provisional (no assert names it).
*/
