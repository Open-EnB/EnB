// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pklogin.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x89A740-0x89AB00 (opcode 2).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKLOGIN_H  // NAME 1 [pklogin]: provisional, pk + its first named class's name
#define PKLOGIN_H

#include "pk.h"
#include "..\shared\unknown_login_data.h"

// opcode 2 (0x0002, LOGIN): vtable 0xB0B014, constructor 0x89A850, 0xB8 bytes
class LoginPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name LOGIN (the Net-7 opcode table), the client's Print text 'Login'
{
public:
	LoginPacketClass(CharacterTicketClass &ticket, const char *name, int unknown);	// 0x89A740  // NAME 5 thunk probable [name 1, unknown 1, ticket 2]: non-const reference, chance 0.0061 (sigpass)
	LoginPacketClass(PacketClass *raw);	// 0x89A850
	virtual ~LoginPacketClass();	// +0x00 0x89A940 / 0x89A820
	virtual PacketClass *Encode();	// +0x04 0x89A9B0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867AA0 (clientstub.cpp l.14)
	virtual int Get_Data_Size();	// +0x0C 0x89AAA0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89AAC0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (never set)  // NAME 1: neutral (D10)
	CharacterTicketClass Ticket;	// +0x10 (through PacketClass's Add / Get of its wire interface)  // NAME 3 agree qwen+sonnet: what it holds
	unsigned int TimeSent;	// +0x58 (Build stamps it: Get_Milliseconds)  // NAME 2 gen: the client's Print text 'TimeSent='
	unsigned int TimeReceived;	// +0x5C (the raw constructor stamps it)  // NAME 2 gen: the client's Print text 'TimeReceived='
	char Name[0x41];	// +0x60 (strncpy'd, 0x40 at most)  // NAME 3 agree qwen+sonnet: neutral (D10)
	int UnknownA4;	// +0xA4  // NAME 1: neutral (D10)
	int UnknownA8;	// +0xA8 (0; not in the message)  // NAME 1: neutral (D10)
	int UnknownAC;	// +0xAC (0; not in the message)  // NAME 1: neutral (D10)
	int UnknownB0;	// +0xB0 (0; not in the message)  // NAME 1: neutral (D10)
	int UnknownB4;	// +0xB4 (never set: the class is 0xB8 bytes)  // NAME 1: neutral (D10)
};

#endif
