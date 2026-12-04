// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pknavdelete.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89E8C0-0x89EEF0 rebuilt so far (opcode 153, 154); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKNAVDELETE_H  // NAME 1 [pknavdelete]: provisional, pk + its first named class's name
#define PKNAVDELETE_H

#include "pk.h"

// opcode 153 (0x0099, NAVIGATION): vtable 0xB0B4A4, constructor 0x89E9F0, 0x24 bytes
class NavigationPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	NavigationPacketClass(int game_id, float signature, bool player_has_visited, int nav_type, bool is_huge);	// 0x89E8C0
	NavigationPacketClass(PacketClass *raw);	// 0x89E9F0
	virtual PacketClass *Encode();	// +0x04 0x89EAE0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73A600 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89EBD0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89EBF0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x89E980

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	float Signature;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Signature='
	bool PlayerHasVisited;	// +0x14  // NAME 2 gen: the client's Print text 'PlayerHasVisited='
	int NavType;	// +0x18 (-1 by default)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'NavType='
	bool IsHuge;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'IsHuge='
	int Channel;	// +0x20 (VirtualPacketClass::Unknown_14 of GameID; not read from the message)  // NAME 3 agree qwen+sonnet: Get_Channel returns it
};

// opcode 154 (0x009A, ?): vtable 0xB0B4D4, constructor 0x89ED50, 0x14 bytes
class NavDeletePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	NavDeletePacketClass(int game_id);	// 0x89EC40
	NavDeletePacketClass(PacketClass *raw);	// 0x89ED50
	virtual PacketClass *Encode();	// +0x04 0x89EDE0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73A710 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89EEA0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89EEC0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x89ECE0

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	int Channel;	// +0x10	// NAME 3 agree qwen+sonnet; was Unknown10
};

#endif
