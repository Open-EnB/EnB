// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkgmviewmissionlog.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x86FD00-0x8703A0 (opcode 235).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGMVIEWMISSIONLOG_H  // NAME 1 [pkgmviewmissionlog]: provisional, pk + its class's name
#define PKGMVIEWMISSIONLOG_H

#include "pk.h"
#include <vector>

// opcode 235 (0x00EB, ?): vtable 0xB0986C, constructor 0x86FD00, 0x20 bytes
class GMViewMissionLogPacketClass : public VirtualPacketClass  // NAME 2 gen: the client's Print text 'GM View Mission Log'
{
public:
	GMViewMissionLogPacketClass(int unknown0c, const std::vector<std::string> &strings);	// 0x86FF40
	GMViewMissionLogPacketClass(PacketClass *raw);	// 0x86FD00
	virtual ~GMViewMissionLogPacketClass();	// +0x00 0x86FF10 / 0x870170
	virtual PacketClass *Encode();	// +0x04 0x870200  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x73F1F0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C PKGMVIEWMISSIONLOG_HDS
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x870370  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (network order)
	std::vector<std::string> Strings;	// +0x10 (a network-order count, then the strings)  // NAME 2: what it holds
};

#endif
