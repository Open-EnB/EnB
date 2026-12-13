// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkhandoff.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x8943C0-0x8949D0 (opcode 58).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKHANDOFF_H  // NAME 2 d24 [pkhandoff.h]: pk + the stem of ServerHandoffPacketClass, between pkguildplayeronline and pkhullupgrade in retail's object order (D289); was pkserverhandoff
#define PKHANDOFF_H

#include "pk.h"
#include "..\shared\unknown_login_data.h"
#include <string>

// opcode 58 (0x003A, SERVER_HANDOFF): vtable 0xB0ADD4, constructor 0x8946B0, 0x98 bytes
class ServerHandoffPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Server_Handoff'
{
public:
	ServerHandoffPacketClass(const CharacterTicketClass &ticket, const std::string &source_sector, const std::string &source_system,  // NAME 2 builder [ticket 2, source_sector 2, source_system 2]
		const std::string &name, const std::string &system);	// 0x8943C0	// NAME 3 agree qwen+sonnet
	ServerHandoffPacketClass(PacketClass *raw);	// 0x8946B0
	virtual PacketClass *Encode();	// +0x04 0x8947F0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x737CB0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8948E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x894950  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (never set)  // NAME 1: neutral (D10)
	CharacterTicketClass Ticket;	// +0x10 (through PacketClass's Add / Get of its wire interface; Print's 'Dest Sector' its +0x18)  // NAME 3 agree qwen+sonnet: what it holds
	std::string Source_Sector;	// +0x58  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Source Sector='
	std::string Source_System;	// +0x68  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Source System='
	std::string Name;	// +0x78  // NAME 2 gen: the client's Print text 'Name='
	std::string System;	// +0x88  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'System='
};

#endif
