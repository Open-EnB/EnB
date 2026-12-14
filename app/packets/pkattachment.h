// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkattachment.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x876A20-0x876D00 (opcode 74).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKATTACHMENT_H  // NAME 2 d24 [pkattachment.h]: pk + the stem of CreateAttachmentPacketClass, between pkaction and pkauxdata in retail's object order (D289); was pkcreateattachment
#define PKATTACHMENT_H

#include "pk.h"

// opcode 74 (0x004A, CREATE_ATTACHMENT): vtable 0xB09C74, constructor 0x876B30, 0x20 bytes
class CreateAttachmentPacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	CreateAttachmentPacketClass(int unknown0c, int parent_id, int child_id, int unknown18);	// 0x876A20  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	CreateAttachmentPacketClass(PacketClass *raw);	// 0x876B30
	virtual PacketClass *Encode();	// +0x04 0x876BD0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x733BB0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x876CA0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x876CC0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Unknown1C); }	// +0x18 0x876AC0

	int Unknown0C;	// +0x0C (the sending constructor's first argument, Unknown1C's channel)
	int Parent_ID;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Parent_ID='
	int Child_ID;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Child_ID='
	int Unknown18;	// +0x18
	int Unknown1C;	// +0x1C
};

#endif
