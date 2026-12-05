// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkbroadcast.h (the name by convention: see the .cpp)
**
**	The packet classes of client 0x877C50-0x878000 (opcode 99).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKBROADCAST_H  // NAME 2 d24 [pkbroadcast.h]: by convention from its class BroadcastPacketClass (thunk order) and its place in retail's object order (between the avatar packets and pkcameracontrol)
#define PKBROADCAST_H

#include "pk.h"

// opcode 99 (0x0063, ?): vtable 0xB09D7C, constructor 0x877D70, 0x18 bytes
class BroadcastPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	BroadcastPacketClass(char *text, int unknown14);	// 0x877C80
	BroadcastPacketClass(PacketClass *raw);	// 0x877D70
	virtual ~BroadcastPacketClass();	// +0x00 0x877D40 / 0x877E40
	virtual PacketClass *Encode();	// +0x04 0x877E80  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868610 (clientstub.cpp l.197)
	virtual int Get_Data_Size();	// +0x0C 0x877F60
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x877F80  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x877D20

	char *String;	// +0x0C (Size bytes, the text and its 0)  // NAME 2 gen: the client's Print text 'String='
	short Size;	// +0x10  // NAME 2 gen: the client's Print text 'Size='
	int Unknown14;	// +0x14 (in network order: Get(int &) / Add(const int &); not printed)
};

#endif
