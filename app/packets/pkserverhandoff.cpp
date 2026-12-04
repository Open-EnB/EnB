// Earth & Beyond client (reconstruction): app\packets\pkserverhandoff.cpp. Notes at the end of the file.
#include "pkserverhandoff.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
ServerHandoffPacketClass::ServerHandoffPacketClass(const CharacterTicketClass &ticket, const std::string &source_sector,  // NAME 2 builder [ticket 2, source_sector 2]
	const std::string &source_system, const std::string &name, const std::string &system) :
	Ticket(ticket),
	Source_Sector(source_sector),
	Source_System(source_system),
	Name(name),
	System(system)
{
}

ServerHandoffPacketClass::ServerHandoffPacketClass(PacketClass *raw) :
	Ticket(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Ticket);
	raw->Get_Data(&Source_Sector);
	raw->Get_Data(&Source_System);
	raw->Get_Data(&Name);
	raw->Get_Data(&System);
}

PacketClass *ServerHandoffPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(58, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Ticket);
	raw->Add_Data(Source_Sector);
	raw->Add_Data(Source_System);
	raw->Add_Data(Name);
	raw->Add_Data(System);
	return(raw);
}

int ServerHandoffPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Ticket).Get_Encoded_Size() + PacketClass::Get_Size(Source_Sector) +
		PacketClass::Get_Size(Source_System) + PacketClass::Get_Size(Name) + PacketClass::Get_Size(System));
}

int ServerHandoffPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Server_Handoff { Dest Sector=%d  Name=%s  System=%s --- Source Sector=%s  Source System=%s}",
		Ticket.Unknown18, Name.c_str(), System.c_str(), Source_Sector.c_str(), Source_System.c_str()));
}


/*
**	Reconstruction notes (pkserverhandoff.cpp)
**
**	* Client 0x8943C0-0x8949D0 (0x894390 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x8949D0): SERVER_HANDOFF 58, written by hand (builder P6, 2026-10-27): the login ticket and four
**	  strings. Print passes its format as an argument of "%s" (the client prints the format text itself).
**	* The file name is provisional (no assert names it).
*/
