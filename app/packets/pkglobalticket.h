// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkglobalticket.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x867520-0x867830 (opcode 111).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGLOBALTICKET_H  // NAME 1 [pkglobalticket]: provisional, pk + its first named class's name
#define PKGLOBALTICKET_H

#include "pk.h"
#include "..\shared\unknown_login_data.h"

// opcode 111 (0x006F, GLOBAL_TICKET): vtable 0xB09688, constructor 0x867650, 0x58 bytes
class GlobalTicketPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name GLOBAL_TICKET (the Net-7 opcode table), the client's Print text 'Global Ticket'
{
public:
	GlobalTicketPacketClass(int status, const CharacterTicketClass &ticket);	// 0x867520  // NAME 3 agree qwen+sonnet [status 2, ticket 2]
	GlobalTicketPacketClass(PacketClass *raw);	// 0x867650
	virtual PacketClass *Encode();	// +0x04 0x867710  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x76B730 (tsk_login.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8677E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x867800  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Status;	// +0x0C  // NAME 1: tsk_login.cpp's 'Got the global ticket: %d'
	CharacterTicketClass Ticket;	// +0x10 (through PacketClass's Add / Get of its wire interface)  // NAME 1: copied to the login task's Ticket
};

#endif
