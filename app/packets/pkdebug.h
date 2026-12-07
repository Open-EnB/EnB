// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkdebug.h (by convention from the client's
**	pkdebug.cpp, D24)
**
**	The packet classes of client 0x8802C0-0x880590 (opcode 26).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKDEBUG_H  // NAME 2 d24 [pkdebug.h]: by convention from the client's pkdebug.cpp (D24)
#define PKDEBUG_H

#include "pk.h"

// The client sends 30 with its debug mode and 33 with a flag; the name table 0xBB3A74 has those names at 31 and 34, so it
// has one row too many somewhere above them: the rows 0 to 30 get no enumerator until it is known which.
enum DebugCommandEnum	// NAME 2 builder: the name table 0xBB3A74 (DebugPacketClass::DebugIdx)
{
	DEBUG_COMMAND_SET_DEBUG_MODE = 30,	// NAME 2 builder: 'Set_debug_mode' of 0xBB3A74, what 0x728240 sends
	DEBUG_COMMAND_APPLY_DAMAGE,	// NAME 2 builder: 'Apply_damage' of 0xBB3A74
	DEBUG_COMMAND_SNOOP,	// NAME 2 builder: 'Snoop' of 0xBB3A74
	DEBUG_COMMAND_SET_SUPER_CLIENT	// NAME 2 builder: 'Set_super_client' of 0xBB3A74, what 0x728010 sends
};

// opcode 26 (0x001A, DEBUG): vtable 0xB0A1D0, constructor 0x880340, 0x18 bytes
class DebugPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name DEBUG (the Net-7 opcode table; no structure check)
{
public:
	DebugPacketClass(int game_id, int debug_idx, int user_data);	// 0x8802C0	// NAME 3 agree qwen+sonnet
	DebugPacketClass(PacketClass *raw);	// 0x880340
	virtual PacketClass *Encode();	// +0x04 0x880400  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867CB0 (clientstub.cpp l.47)
	virtual int Get_Data_Size();	// +0x0C 0x8804E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x880500  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int DebugIdx;	// +0x10 (DebugLabels' index: the Print text's 'Command')  // NAME 5: the client's assert 'DebugIdx >= 0 && DebugIdx < label_count'
	int UserData;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'UserData='
};

#endif
