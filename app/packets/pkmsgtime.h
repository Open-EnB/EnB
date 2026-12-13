// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkmsgtime.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x89E5E0-0x89E890 (opcode 96).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKMSGTIME_H  // NAME 2 d24 [pkmsgtime.h]: pk + the stem of MessageTimePacketClass, msg as the window needs, between pkmsgstring and pknavdelete in retail's object order (D289); was pkmessagetime
#define PKMSGTIME_H

#include "pk.h"
#include <time.h>

// opcode 96 (0x0060, ?): vtable 0xB0B474, constructor 0x89E6A0, 0x14 bytes
class MessageTimePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	MessageTimePacketClass(unsigned char color, time_t time);	// 0x89E5E0
	MessageTimePacketClass(PacketClass *raw);	// 0x89E6A0
	virtual ~MessageTimePacketClass();	// +0x00 0x89E670 / 0x89E740  // NAME 5 thunk confirmed
	virtual PacketClass *Encode();	// +0x04 0x89E760  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x736800 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89E830
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89E850  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x89E630
	virtual int Get_Channel() { return(-2); }	// +0x18 0x89E650  // NAME 5 thunk confirmed: override

	time_t Time;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Time='
	unsigned char Color;	// +0x10 (1 byte as it is)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Color='
};

#endif
