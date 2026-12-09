// Earth & Beyond client (reconstruction): app\packets\pklogoff.cpp. Notes at the end of the file.
#include "pklogoff.h"
#include <stdio.h>


/*
** LogoffPacketClass (opcode 3)
*/
LogoffPacketClass::LogoffPacketClass(int player_id) : PlayerID(player_id)
{
}

LogoffPacketClass::LogoffPacketClass(PacketClass *raw)
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
}

PacketClass *LogoffPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(3, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	return(raw);
}

int LogoffPacketClass::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int LogoffPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {PlayerID=%d}", "Logoff", PlayerID));
}


/*
** LogoffRequestPacketClass (opcode 185)
*/
LogoffRequestPacketClass::LogoffRequestPacketClass(int player_id) : PlayerID(player_id)
{
}

LogoffRequestPacketClass::LogoffRequestPacketClass(PacketClass *raw)
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
}

PacketClass *LogoffRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(185, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	return(raw);
}

int LogoffRequestPacketClass::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int LogoffRequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Logoff Request {PlayerID=%d}", PlayerID));
}


/*
** LogoffConfirmationPacketClass (opcode 186)
*/
LogoffConfirmationPacketClass::LogoffConfirmationPacketClass()
{
}

LogoffConfirmationPacketClass::LogoffConfirmationPacketClass(PacketClass *)
{
}

PacketClass *LogoffConfirmationPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(186, Get_Data_Size());
	return(raw);
}

int LogoffConfirmationPacketClass::Get_Data_Size()
{
	return(0);
}

int LogoffConfirmationPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Logoff Confirmation"));
}


/*
** LogoffEndConnectionPacketClass (opcode 187)
*/
LogoffEndConnectionPacketClass::LogoffEndConnectionPacketClass()  // NAME 2 builder
{
}

LogoffEndConnectionPacketClass::LogoffEndConnectionPacketClass(PacketClass *)  // NAME 2 builder
{
}

PacketClass *LogoffEndConnectionPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(187, Get_Data_Size());
	return(raw);
}

int LogoffEndConnectionPacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(0);
}

int LogoffEndConnectionPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Logoff Confirmation"));
}

bool LogoffEndConnectionPacketClass::Is_Final()
{
	return(true);
}


/*
**	Reconstruction notes (pklogoff.cpp)
**
**	* The file: client 0x89AB30-0x89B340, between Login's (Print 0x89AAC0, then its file's static
**	  0x89AB00) and ManufactureItemCategory's; its name assumed (NAME 2): app\packets's objects are
**	  linked in alphabetical order (pk_player_object_relationship.cpp 0x874790, pk_sub_parts.cpp
**	  0x875910, pkdebug.cpp 0x880340, pkfindmember.cpp 0x886640, pkjoblist.cpp 0x895F50, pktask.cpp
**	  0x8A9BB0, pkupdate.cpp 0x8ABED0) and the four classes aren't in that order among themselves.
**	* VirtualPacketClass's constructor (pk.h) is in every constructor here: the serial number reloaded
**	  after its store, the base vtable's store dropped; the members set in the initialiser list
**	  (body assignments come after the vtable's store).
**	* Build: `new PacketClass(opcode, Get_Data_Size())`, the size read through the vtable after
**	  the allocation, then the fields (`Add(&x, sizeof(x))`: no byte order) in order.
**	* The file's last function, after 0x89B2F0, is the guarded static initialiser every object
**	  including <string> has (`std::ctype<unsigned short>::id`, atexit 0x42B320): compiled, not
**	  countable (the same bytes in every file).
*/
