// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkrequesttarget.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A7EA0-0x8A85E0 rebuilt so far (opcode 23, 24, 25); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKREQUESTTARGET_H  // NAME 1 [pkrequesttarget]: provisional, pk + its first named class's name
#define PKREQUESTTARGET_H

#include "pk.h"

// opcode 23 (0x0017, REQUEST_TARGET): vtable 0xB0BCF0, constructor 0x8A7F40, 0x14 bytes
class RequestTargetPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name REQUEST_TARGET (the Net-7 opcode table; no structure check)
{
public:
	RequestTargetPacketClass(int game_id, int target_id);	// 0x8A7EA0	// NAME 3 agree qwen+sonnet
	RequestTargetPacketClass(PacketClass *raw);	// 0x8A7F40
	virtual PacketClass *Encode();	// +0x04 0x8A7FE0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867CE0 (clientstub.cpp l.50)
	virtual int Get_Data_Size();	// +0x0C 0x8A80B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A80D0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(127); }	// +0x1C 0x8A7EF0

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	int TargetID;	// +0x10  // NAME 2 gen: the client's Print text 'TargetID='
};

// opcode 24 (0x0018, REQUEST_TARGETS_TARGET): vtable 0xB0BD20, constructor 0x8A81B0, 0x14 bytes
class RequestTargetTargetPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	RequestTargetTargetPacketClass(int game_id, int target_id);	// 0x8A8110
	RequestTargetTargetPacketClass(PacketClass *raw);	// 0x8A81B0
	virtual PacketClass *Encode();	// +0x04 0x8A8250  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8689D0 (clientstub.cpp l.257)
	virtual int Get_Data_Size();	// +0x0C 0x8A8320
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A8340  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(127); }	// +0x1C 0x8A8160

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	int TargetID;	// +0x10  // NAME 2 gen: the client's Print text 'TargetID='
};

// opcode 25 (0x0019, SET_TARGET): vtable 0xB0BD50, constructor 0x8A8420, 0x14 bytes
class SetTargetPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	SetTargetPacketClass(int target_id, int unknown10);	// 0x8A8380
	SetTargetPacketClass(PacketClass *raw);	// 0x8A8420
	virtual PacketClass *Encode();	// +0x04 0x8A84C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x7363E0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A8590
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A85B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int TargetID;	// +0x0C  // NAME 2 gen: the client's Print text 'TargetID='
	int Unknown10;	// +0x10
};

#endif
