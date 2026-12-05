// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkuitrigger.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8AB800-0x8ABA50 rebuilt so far (opcode 101); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKUITRIGGER_H  // NAME 1 [pkuitrigger]: provisional, pk + its first named class's name
#define PKUITRIGGER_H

#include "pk.h"

// opcode 101 (0x0065, UI_TRIGGER): vtable 0xB0C078, constructor 0x8AB880, 0x14 bytes
class UITriggerPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	UITriggerPacketClass(int id, int action);	// 0x8AB800
	UITriggerPacketClass(PacketClass *raw);	// 0x8AB880
	virtual PacketClass *Encode();	// +0x04 0x8AB920  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868820 (clientstub.cpp l.230)
	virtual int Get_Data_Size();	// +0x0C 0x8AB9F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8ABA10  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int ID;	// +0x0C  // NAME 2 gen: the client's Print text 'ID='
	int Action;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Action='
};

#endif
