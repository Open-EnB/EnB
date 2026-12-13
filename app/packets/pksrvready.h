// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pksrvready.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x8A6140-0x8A6400 (opcode 59).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKSRVREADY_H  // NAME 2 d24 [pksrvready.h]: pk + the stem of ServerReadyPacketClass, srv as the window needs, between pksrvparameters and pksrvstop in retail's object order (D289); was pkserverready
#define PKSRVREADY_H

#include "pk.h"

// opcode 59 (0x003B, ?): vtable 0xB0BB9C, constructor 0x8A61E0, 0x18 bytes
class ServerReadyPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ServerReadyPacketClass(long sector, int ip, unsigned short port);	// 0x8A6140  // NAME 5 thunk confirmed [sector 2, ip 1, port 2]
	ServerReadyPacketClass(PacketClass *raw);	// 0x8A61E0
	virtual PacketClass *Encode();	// +0x04 0x8A62A0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x8683D0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A63A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A63C0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A6380  // NAME 3 agree qwen+sonnet: what it returns (the opcode Build sends), as SuperLinePacketClass's

	int Sector;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Sector='
	int IP;	// +0x10 (4 bytes as they are)  // NAME 2 gen: the client's Print text 'IP='
	unsigned short Port;	// +0x14 (2 bytes as they are)  // NAME 2 gen: the client's Print text 'Port='
};

#endif
