// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pktime.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8AAD50-0x8AB27F (opcodes 68 and 52): the time requests.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKTIME_H  // NAME 2 d24 [pktime.h]: pk + the stem of RequestTimePacketClass / SetClientTimePacketClass, between pktilt and pktrade in retail's object order (D289); was pkrequesttime
#define PKTIME_H

#include "pk.h"

// opcode 68 (0x0044, REQUEST_TIME): vtable 0xB0BFB8, constructor 0x8AADE0, 0x14 bytes
class RequestTimePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name REQUEST_TIME (the Net-7 opcode table; no structure check)
{
public:
	RequestTimePacketClass();	// 0x8AAD50	// NAME 3 agree qwen+sonnet
	RequestTimePacketClass(PacketClass *raw);	// 0x8AADE0
	virtual PacketClass *Encode();	// +0x04 0x8AAE70  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x867AD0 (clientstub.cpp l.17)
	virtual int Get_Data_Size();	// +0x0C 0x8AAF40
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AAF60  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(63); }	// +0x1C 0x8AAD90

	unsigned int TimeSent;	// +0x0C (Build stamps it: Get_Milliseconds)  // NAME 2 gen: the client's Print text 'TimeSent='
	unsigned int TimeReceived;	// +0x10 (the raw constructor stamps it)  // NAME 2 gen: the client's Print text 'TimeReceived='
};

// opcode 52 (0x0034, CLIENT_SET_TIME): vtable 0xB0BFE8, constructor 0x8AB060, 0x1C bytes
class SetClientTimePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	SetClientTimePacketClass(unsigned int client_sent, unsigned int server_received);	// 0x8AAFA0
	SetClientTimePacketClass(PacketClass *raw);	// 0x8AB060
	virtual PacketClass *Encode();	// +0x04 0x8AB120  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x737960 (cpacket.cpp, shape residue)
	virtual int Get_Data_Size();	// +0x0C 0x8AB200
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AB220  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(63); }	// +0x1C 0x8AAFF0

	unsigned int ClientSent;	// +0x0C  // NAME 2 gen: the client's Print text 'ClientSent='
	unsigned int ServerReceived;	// +0x10  // NAME 2 gen: the client's Print text 'ServerReceived='
	unsigned int ServerSent;	// +0x14 (Build stamps it: Get_Milliseconds)  // NAME 2 gen: the client's Print text 'ServerSent='
	unsigned int ClientReceived;	// +0x18 (the raw constructor stamps it)  // NAME 2 gen: the client's Print text 'ClientReceived='
};

#endif
