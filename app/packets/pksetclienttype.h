// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pksetclienttype.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x87FCF0-0x87FF30 (opcode 60).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKSETCLIENTTYPE_H  // NAME 1 [pksetclienttype]: provisional, pk + its class's name
#define PKSETCLIENTTYPE_H

#include "pk.h"

char *Sector_Type_To_String(int sector_type);	// 0x84A3B0 (app/common/sector_types.h; declared here too: pk_classes.h is pad-sensitive)  // NAME 3 agree qwen+sonnet; was Sector_Type_Name: what it returns

// opcode 60 (0x003C, CLIENT_TYPE): vtable 0xB0A170, constructor 0x87FD80, 0x10 bytes
class SetClientTypePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	SetClientTypePacketClass(int type);	// 0x87FCF0
	SetClientTypePacketClass(PacketClass *raw);	// 0x87FD80
	virtual PacketClass *Encode();	// +0x04 0x87FE10  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x737E10 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87FED0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87FEF0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Type;	// +0x0C (a sector type: Sector_Type_To_String)  // NAME 2 gen: the client's Print text 'Type='
};

#endif
