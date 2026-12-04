// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkserverstop.h (the name by convention: see the .cpp)
**
**	The packet classes of client 0x8A6430-0x8A65E0 rebuilt so far (opcode 61); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKSERVERSTOP_H  // NAME 2 d24 [pkserverstop.h]: by convention from its class ServerStopPacketClass (thunk order) and its place in retail's object order (between pkserverready and pkstart)
#define PKSERVERSTOP_H

#include "pk.h"

// opcode 61 (0x003D, ?): vtable 0xB0BBD0, constructor 0x8A64C0, 0xC bytes
class ServerStopPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ServerStopPacketClass();	// 0x8A6430
	ServerStopPacketClass(PacketClass *raw);	// 0x8A64C0
	virtual PacketClass *Encode();	// +0x04 0x8A6500  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867E90 (clientstub.cpp l.77)
	virtual int Get_Data_Size();	// +0x0C 0x8A6590
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A65B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

};

#endif
