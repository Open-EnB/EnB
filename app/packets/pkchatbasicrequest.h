// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkchatbasicrequest.h (the name by convention: see the .cpp)
**
**	The packet classes of client 0x87A940-0x87ACA0 rebuilt so far (opcode 167); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCHATBASICREQUEST_H  // NAME 2 d24 [pkchatbasicrequest.h]: by convention from its class ChatBasicRequestPacketClass (thunk order) and its place in retail's object order (after pkclientchat)
#define PKCHATBASICREQUEST_H

#include "pk.h"

// opcode 167 (0x00A7, ?): vtable 0xB09F00, constructor 0x87A9E0, 0x30 bytes
class ChatBasicRequestPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ChatBasicRequestPacketClass();	// 0x87A940
	ChatBasicRequestPacketClass(PacketClass *raw);	// 0x87A9E0
	virtual ~ChatBasicRequestPacketClass();	// +0x00 0x87AAC0
	virtual PacketClass *Encode();	// +0x04 0x87AB60  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868CD0 (clientstub.cpp l.305)
	virtual int Get_Data_Size();	// +0x0C 0x87AC30
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87AC70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C
	std::string Unknown10;	// +0x10
	std::string Unknown20;	// +0x20
};

#endif
