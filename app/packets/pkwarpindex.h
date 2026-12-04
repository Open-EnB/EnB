// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkwarpindex.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8B1AA0-0x8B2050 (opcodes 155 and 156).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKWARPINDEX_H  // NAME 1 [pkwarpindex]: provisional, pk + its first named class's name
#define PKWARPINDEX_H

#include "pk.h"

class NavigationListClass;

// opcode 155 (0x009B, WARP): vtable 0xB0C330, constructor 0x8B1BA0, 0x14 bytes
class WarpPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name WARP (the Net-7 opcode table; no structure check)
{
public:
	WarpPacketClass(int player_id, const NavigationListClass &list);	// 0x8B1AA0	// NAME 3 agree qwen+sonnet
	WarpPacketClass(PacketClass *raw);	// 0x8B1BA0
	virtual ~WarpPacketClass();	// +0x00 0x8B1B70 (0x8B1C70)
	virtual PacketClass *Encode();	// +0x04 0x8B1CF0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868B20 (clientstub.cpp l.278)
	virtual int Get_Data_Size();	// +0x0C 0x8B1DC0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8B1DE0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PlayerID='
	NavigationListClass *List;	// +0x10 (unknown_navlist.h)  // NAME 2 gen: the client's Print text 'NavigationListSize='
};

// opcode 156 (0x009C, WARP_INDEX): vtable 0xB0C360, constructor 0x8B1EB0, 0x10 bytes
class WarpIndexPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	WarpIndexPacketClass(int index);	// 0x8B1E20
	WarpIndexPacketClass(PacketClass *raw);	// 0x8B1EB0
	virtual PacketClass *Encode();	// +0x04 0x8B1F40  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73A7F0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8B2000
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8B2020  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Index;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Index='
};

#endif
