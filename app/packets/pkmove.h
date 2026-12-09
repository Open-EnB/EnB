// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkmove.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89D040-0x89D2E0 (opcode 20).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKMOVE_H  // NAME 1 [pkmove]: provisional, pk + its class's name
#define PKMOVE_H

#include "pk.h"

// The values the client sends (4 stops, 5 and 6 need the debug mode, 12 is the follow verb). The name table 0xBB56F4 has
// no row for 3, and its missing comma joins 'Debug_Stop' and 'Jump_Forward'.
enum MoveTypeEnum	// NAME 2 builder: the name table 0xBB56F4 (MovementPacketClass::MoveType)
{
	MOVE_TYPE_FORWARD = 0,	// NAME 2 builder: 'Move_Forward' of 0xBB56F4
	MOVE_TYPE_BACKWARD,	// NAME 2 builder: 'Move_Backward' of 0xBB56F4
	MOVE_TYPE_RUN,	// NAME 2 builder: 'Move_Run' of 0xBB56F4
	MOVE_TYPE_RUN_BACKWARD,	// NAME 2 builder: the cockpit's key 'Move Backward Lock' sends it, as 'Move Forward Lock' sends MOVE_TYPE_RUN; no name in 0xBB56F4; was MOVE_TYPE_UNKNOWN_3
	MOVE_TYPE_STOP,	// NAME 2 builder: 'Stop' of 0xBB56F4
	MOVE_TYPE_DEBUG_MOVE_FORWARD,	// NAME 2 builder: 'Debug_Move_Forward' of 0xBB56F4
	MOVE_TYPE_DEBUG_MOVE_BACKWARD,	// NAME 2 builder: 'Debug_Move_Backward' of 0xBB56F4
	MOVE_TYPE_DEBUG_STOP,	// NAME 2 builder: 'Debug_Stop' of 0xBB56F4
	MOVE_TYPE_JUMP_FORWARD,	// NAME 2 builder: 'Jump_Forward' of 0xBB56F4
	MOVE_TYPE_JUMP_BACKWARD,	// NAME 2 builder: 'Jump_Backward' of 0xBB56F4
	MOVE_TYPE_JUMP_TO,	// NAME 2 builder: 'Jump_To' of 0xBB56F4
	MOVE_TYPE_AUTOPILOT,	// NAME 2 builder: 'Autopilot' of 0xBB56F4
	MOVE_TYPE_AUTOFOLLOW_TOGGLE,	// NAME 2 builder: 'Autofollow toggle' of 0xBB56F4
	MOVE_TYPE_AUTOLEVEL_TOGGLE	// NAME 2 builder: 'Autolevel toggle' of 0xBB56F4
};

// opcode 20 (0x0014, MOVE): vtable 0xB0B344, constructor 0x89D110, 0x14 bytes
class MovementPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	MovementPacketClass(int game_id, char move_type);	// 0x89D070
	MovementPacketClass(PacketClass *raw);	// 0x89D110
	virtual PacketClass *Encode();	// +0x04 0x89D1B0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x867C20 (clientstub.cpp l.38)
	virtual int Get_Data_Size();	// +0x0C 0x89D280
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89D2A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(127); }	// +0x1C 0x89D0C0

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	char MoveType;	// +0x10 (MoveTypeNames' index)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'MoveType='
};

#endif
