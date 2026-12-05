// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkgmeditplayerinventory.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x86F630-0x86FCD0 (opcode 234).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGMEDITPLAYERINVENTORY_H  // NAME 1 [pkgmeditplayerinventory]: provisional, pk + its class's name
#define PKGMEDITPLAYERINVENTORY_H

#include "pk.h"
#include <vector>

// opcode 234 (0x00EA, ?): vtable 0xB0983C, constructor 0x86F630, 0x20 bytes
class GMEditPlayerInventoryPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GM Edit Player Inventory'
{
public:
	GMEditPlayerInventoryPacketClass(int unknown0c, const std::vector<std::string> &strings);	// 0x86F870	// NAME 3 agree qwen+sonnet
	GMEditPlayerInventoryPacketClass(PacketClass *raw);	// 0x86F630
	virtual ~GMEditPlayerInventoryPacketClass();	// +0x00 0x86F840 / 0x86FAA0
	virtual PacketClass *Encode();	// +0x04 0x86FB30  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x73F2E0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C PKGMEDITPLAYERINVENTORY_HDS
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x86FCA0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (network order)
	std::vector<std::string> Strings;	// +0x10 (a network-order count, then the strings)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif
