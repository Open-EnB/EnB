// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkverbrequest.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8AEAE0-0x8B15C0 (opcodes 90, 91, 92): one client object, so one
**	file (pkverblist.h merged in, P-PK2-2).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKVERBREQUEST_H  // NAME 1 [pkverbrequest]: provisional, pk + its first named class's name
#define PKVERBREQUEST_H

#include "pk.h"
#include "..\common\unknown_verb.h"	// VerbEnum and its names (unknown_verb.cpp 0x84C450-0x84C5A2)
#include <set>
#include <string>

// opcode 90 (0x005A, VERB_REQUEST): vtable 0xB0C234, constructor 0x8AEB60, 0x18 bytes
class VerbRequestPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name VERB_REQUEST (the Net-7 opcode table; no structure check)
{
public:
	VerbRequestPacketClass(int subject_id, int object_id, int action);	// 0x8AEAE0	// NAME 3 agree qwen+sonnet
	VerbRequestPacketClass(PacketClass *raw);	// 0x8AEB60
	virtual PacketClass *Encode();	// +0x04 0x8AEC00  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868010 (clientstub.cpp l.101)
	virtual int Get_Data_Size();	// +0x0C 0x8AED00
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AED20  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8AECE0  // NAME 2: what it returns (the opcode Build sends), as MessageLinePacketClass's

	int SubjectID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'SubjectID='
	int ObjectID;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ObjectID='
	int Action;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Action='
};


// opcode 91 (0x005B, ?): vtable 0xB0C268, constructor 0x8AF150, 0x20 bytes
class VerbListPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'VerbList'
{
public:
	VerbListPacketClass(int game_id, const std::set<VerbEnum> &verbs);	// 0x8AED60	// NAME 3 agree qwen+sonnet
	VerbListPacketClass(PacketClass *raw);	// 0x8AF150
	virtual PacketClass *Encode();	// +0x04 0x8AF550  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x7387F0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8AF6B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AF6D0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8AF690  // NAME 2: what it returns (as VerbRequestPacketClass::Get_Type)

	int GameID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'GameID='
	std::set<VerbEnum> Verbs;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Verbs='
};

// opcode 92 (0x005C, VERB_UPDATE): vtable 0xB0C29C, constructor 0x8AFD10, 0x30 bytes
class VerbUpdatePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	VerbUpdatePacketClass(int game_id, const std::set<VerbEnum> &drops, const std::set<VerbEnum> &adds);	// 0x8AF8D0  // NAME 1 [game_id, drops, adds]: the members'
	VerbUpdatePacketClass(PacketClass *raw);	// 0x8AFD10
	virtual PacketClass *Encode();	// +0x04 0x8AFF40  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x7388B0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8B0130
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8B0150  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8B0110  // NAME 2: what it returns (as VerbRequestPacketClass::Get_Type)

	int GameID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'GameID='
	std::set<VerbEnum> Drops;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Drops=' (the first string it prints)
	std::set<VerbEnum> Adds;	// +0x20  // NAME 2 gen: the client's Print text 'Adds='
};

#endif
