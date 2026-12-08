// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkchatstream.h (the name by convention: see the .cpp)
**
**	The packet class of client 0x87DEC0-0x87E3F0 (opcode 94).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCHATSTREAM_H  // NAME 2 d24 [pkchatstream.h]: by convention from its class ChatstreamPacketClass (thunk order) and its place in retail's object order (after pkchatproxy)
#define PKCHATSTREAM_H

#include "pk.h"
#include "pkmessagechatstream.h"

// opcode 94 (0x005E, AVATAR_EMOTE): vtable 0xB0A020, constructor 0x87E010, 0x24 bytes
class ChatstreamPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ChatstreamPacketClass(int game_id, ChatEditStream *stream, char type, char *target_name);	// 0x87DEC0 (the stream's bytes and the name are the caller's, not copied)  // NAME 2 builder [game_id 2, stream 2, type 2, target_name 2]
	ChatstreamPacketClass(PacketClass *raw);	// 0x87E010
	virtual ~ChatstreamPacketClass();	// +0x00 0x87E130 / 0x87DFE0
	virtual PacketClass *Encode();	// +0x04 0x87E1A0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8685E0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87E2C0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87E2E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x87DFA0
	virtual int Get_Channel() { return(-2); }	// +0x18 0x87DFC0  // NAME 5 thunk confirmed: override

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	char Type;	// +0x10  // NAME 2 gen: the client's Print text 'Type='
	char *ChatString;	// +0x14 (ChatSize bytes)  // NAME 2 gen: the client's Print text 'ChatString='
	short ChatSize;	// +0x18  // NAME 2 gen: the client's Print text 'ChatSize='
	char *TargetName;	// +0x1C (TargetNameSize bytes, the name and its 0; printed as %d)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TargetName='
	short TargetNameSize;	// +0x20  // NAME 2: what it holds
	bool Owned;	// +0x22 (the strings new[]'d by the packet: the destructor deletes them)  // NAME 2: what it means, as MessageStringPacketClass's
};

#endif
