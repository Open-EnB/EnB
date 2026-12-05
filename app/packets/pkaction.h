// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkaction.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x876360-0x8769F0 rebuilt so far (opcode 44); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKACTION_H  // NAME 1 [pkaction]: provisional, pk + its first named class's name
#define PKACTION_H

#include "pk.h"
#include <string>

// opcode 44 (0x002C, ACTION): vtable 0xB09C14, constructor 0x876400, 0x1C bytes
class ActionPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name ACTION (the Net-7 opcode table; no structure check)
{
public:
	ActionPacketClass(int game_id, char action, int unknown14, int unknown18);	// 0x876360	// NAME 3 agree qwen+sonnet
	ActionPacketClass(PacketClass *raw);	// 0x876400
	virtual PacketClass *Encode();	// +0x04 0x8764C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867DD0 (clientstub.cpp l.65)
	virtual int Get_Data_Size();	// +0x0C 0x8765B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8765D0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int Action;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Action='
	int Unknown14;	// +0x14
	int Unknown18;	// +0x18
};

// opcode 45 (0x002D, ACTION2): vtable 0xB09C44, constructor 0x8767B0, 0x28 bytes
class Action2PacketClass : public VirtualPacketClass  // NAME 2: Net-7's opcode name ACTION2 (the Net-7 opcode table; no structure check)
{
public:
	Action2PacketClass(int game_id, char action, const char *target, int optional_var);	// 0x876610
	Action2PacketClass(PacketClass *raw);	// 0x8767B0
	virtual PacketClass *Encode();	// +0x04 0x876880  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x867E00 (clientstub.cpp l.68)
	virtual int Get_Data_Size();	// +0x0C 0x876960
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x876980  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int Action;	// +0x10 (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Action='
	std::string Target;	// +0x14 (a 2-byte length, then the bytes)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Target'
	int OptionalVar;	// +0x24 (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'OptionalVar'
};

#endif
