// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkdamage.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x87FF60-0x880290 rebuilt so far (opcode 100); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKDAMAGE_H  // NAME 1 [pkdamage]: provisional, pk + its first named class's name
#define PKDAMAGE_H

#include "pk.h"

// opcode 100 (0x0064, CLIENT_DAMAGE): vtable 0xB0A1A0, constructor 0x880030, 0x24 bytes
class DamagePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	DamagePacketClass(float damage, float modifer, int type, int inflicted, int source, int victim);	// 0x87FF60
	DamagePacketClass(PacketClass *raw);	// 0x880030
	virtual PacketClass *Encode();	// +0x04 0x880110  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x738970 (cpacket.cpp)  // NAME 5 thunk confirmed [client 2]: the base slot +0x08 (tryname on order)
	virtual int Get_Data_Size();	// +0x0C 0x880220
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x880240  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	float Damage;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Damage='
	float Modifer;	// +0x10  // NAME 2 gen: the client's Print text 'Modifer='
	int Type;	// +0x14  // NAME 2 gen: the client's Print text 'Type='
	int Inflicted;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Inflicted='
	int Source;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Source='
	int Victim;	// +0x20  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Victim='
};

#endif
