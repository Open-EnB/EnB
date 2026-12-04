// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkremove.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A1660-0x8A1920 rebuilt so far (opcode 7); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKREMOVE_H  // NAME 1 [pkremove]: provisional, pk + its first named class's name
#define PKREMOVE_H

#include "pk.h"

// opcode 7 (0x0007, REMOVE): vtable 0xB0B6E8, constructor 0x8A1780, 0x14 bytes
class RemovePacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	RemovePacketClass(int game_id, int channel);	// 0x8A1660  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	RemovePacketClass(PacketClass *raw);	// 0x8A1780
	virtual PacketClass *Encode();	// +0x04 0x8A1810  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x7362F0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A18D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A18F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x8A16F0
	virtual bool Is_Final() { return(true); }	// +0x24 0x8A1710  // NAME 5 thunk confirmed; was Close_Channel

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int Channel;	// +0x10	// NAME 3 agree qwen+sonnet; was Unknown10
};

#endif
