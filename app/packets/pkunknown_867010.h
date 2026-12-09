// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkunknown_867010.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x867010-0x8674F0 (opcode 179).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKUNKNOWN_867010_H  // NAME 1 [pkunknown_867010]: provisional, neutral (D10): the object's first address
#define PKUNKNOWN_867010_H

#include "pk.h"

// opcode 179 (0x00B3, ?): vtable 0xB09658, constructor 0x867250, 0x20 bytes
class GlobalShipNamePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed; was Packet_00B3Class
{
public:
	GlobalShipNamePacketClass(const char *name);	// 0x867010  // NAME 2 [name 2]: the stores (no caller left)
	GlobalShipNamePacketClass(PacketClass *raw);  // NAME 2 d24 [raw 1]: 0x867250
	virtual ~GlobalShipNamePacketClass();	// +0x00 0x8671B0 / 0x8671E0
	virtual PacketClass *Encode();	// +0x04 0x8673C0  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868BB0 (clientstub.cpp l.287)
	virtual int Get_Data_Size();	// +0x0C 0x867490
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8674B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x867170
	virtual int Get_Channel() { return(-1); }	// +0x18 0x867190  // NAME 5 thunk confirmed: override

	std::string Name;	// +0x0C  // NAME 2 gen: the client's Print text 'Name='
	int Unknown1C;	// +0x1C
};

#endif
