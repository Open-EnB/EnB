// Earth & Beyond client (reconstruction): app\packets\pkglobalconnect.cpp. Notes at the end of the file.
#include "pkglobalconnect.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

GlobalConnectPacketClass::GlobalConnectPacketClass(const char *ticket, const char *password)
{
	Ticket = nstrdup(ticket);
	Password = nstrdup(password);
}

GlobalConnectPacketClass::GlobalConnectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Ticket);
	raw->Get_Data(&Password);
}

GlobalConnectPacketClass::~GlobalConnectPacketClass()
{
	delete [] Ticket;
	delete [] Password;
}

PacketClass *GlobalConnectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(109, Get_Data_Size());
	raw->Add_Data(Ticket);
	raw->Add_Data(Password);
	return(raw);
}

int GlobalConnectPacketClass::Get_Data_Size()
{
	return(strlen(Password) + strlen(Ticket) + 2 * (sizeof(int) + 1));
}

int GlobalConnectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Global Connect"));
}


/*
**	Reconstruction notes (pkglobalconnect.cpp)
**
**	* Client 0x863400-0x8636F0 (0x8633D0 is the previous object's guarded static, 0xC416FC; this one's is 0x8636F0):
**	  opcode 109, written by hand (builder P4, 2026-10-27). The value constructor comes first.
**	* The file name is provisional (no assert names it).
*/
