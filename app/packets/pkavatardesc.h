// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkavatardesc.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x877640-0x877C50 (opcode 97).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKAVATARDESC_H  // NAME 2 d24 [pkavatardesc.h]: pk + the stem of AvatarDescPacketClass, between pkavatar and pkbroadcast in retail's object order (D289); was pkunknown_877640
#define PKAVATARDESC_H

#include "pk.h"
#include "..\shared\avatar_desc.h"

// opcode 97 (0x0061, AVATAR_DESCRIPTION): vtable 0xB09D4C, constructor 0x877A60, 0x120 bytes
class AvatarDescPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	AvatarDescPacketClass(int game_id, const AvatarDescriptionClass *desc);	// 0x877640 (Desc a copy, when given)
	AvatarDescPacketClass(PacketClass *raw);	// 0x877A60
	virtual PacketClass *Encode();	// +0x04 0x877B20  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x733B10 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x877BF0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x877C10  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x8779A0

	int GameID;	// +0x0C (4 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	AvatarDescriptionClass Desc;	// +0x10 (through PacketClass's Add / Get of its wire interface)  // NAME 2: what it holds
	int Channel;	// +0x11C (VirtualPacketClass::Get_Object_Channel of GameID; not read from the message)  // NAME 3 agree qwen+sonnet: Get_Channel returns it
};

#endif
