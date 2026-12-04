// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkoption.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89F490-0x89F710 rebuilt so far (opcode 46); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKOPTION_H  // NAME 1 [pkoption]: provisional, pk + its first named class's name
#define PKOPTION_H

#include "pk.h"

// opcode 46 (0x002E, OPTION): vtable 0xB0B564, constructor 0x89F510, 0x18 bytes
class OptionPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name OPTION (the Net-7 opcode table; no structure check)
{
public:
	OptionPacketClass(int game_id, int option_type, bool option_var);	// 0x89F490 (ui_groupopt.cpp: the avatar's id, the option, its value)  // NAME 3 agree qwen+sonnet [game_id 2 builder, option_type 2 builder, option_var 2 builder]: the Print text's members
	OptionPacketClass(PacketClass *raw);	// 0x89F510
	virtual PacketClass *Encode();	// +0x04 0x89F5D0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868AC0 (clientstub.cpp l.272)
	virtual int Get_Data_Size();	// +0x0C 0x89F6B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89F6D0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int OptionType;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'OptionType='
	bool OptionVar;	// +0x14  // NAME 2 gen: the client's Print text 'OptionVar='
	char Unknown15[0x3];	// +0x15
};

#endif
