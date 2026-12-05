// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pktrade.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8AB290-0x8AB530 rebuilt so far (opcode 31); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKTRADE_H  // NAME 1 [pktrade]: provisional, pk + its first named class's name
#define PKTRADE_H

#include "pk.h"

// opcode 31 (0x001F, TRADE): vtable 0xB0C018, constructor 0x8AB370, 0x14 bytes
class TradePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	TradePacketClass(bool type, int partner_id);	// 0x8AB290  // NAME 2: the stores (no caller left)
	TradePacketClass(PacketClass *raw);	// 0x8AB370
	virtual PacketClass *Encode();	// +0x04 0x8AB410  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x739DE0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8AB4E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AB500  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(-2); }	// +0x18 0x8AB300
	virtual int Get_Priority() { return(0); }	// +0x1C 0x8AB2E0

	int PartnerID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PartnerID='
	bool Type;	// +0x10  // NAME 2 gen: the client's Print text 'Type='
	char Unknown11[0x3];	// +0x11
};

#endif
