// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkemote.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x886000-0x886550 (opcodes 161 and 162).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKEMOTE_H  // NAME 2 d24 [pkemote.h]: pk + the stem of TriggerEmotePacketClass / NotifyEmotePacketClass, between pkeffect and pkfindmember in retail's object order (D289); was pktriggeremote
#define PKEMOTE_H

#include "pk.h"

// The emotes' names and sounds: file statics, so one copy in each object that includes this header (9 in retail:
// co, cpacket, sclient, camera_manager, unknown_79d250, emote_data, clientstub, pk and pkemote, binary.md
// 5.10). Print reads its own object's names (0xBB4450), emote_data.cpp its own object's sounds (0xBA13D8).
static char *EmoteNames[] = {	// NAME 3 agree qwen+sonnet: what it holds (Print's Emote)
	"Wave",
	"Loop",
	"Dive",
	"Right Roll",
	"Left Roll",
	"Spin Right",
	"Spin Left"
};

static char *EmoteSounds[] = {	// NAME 3 agree qwen+sonnet: what it holds (EmoteDataClass plays them)
	"wave.wav",
	"loop.wav",
	"loop.wav",
	"roll.wav",
	"roll.wav",
	"spin.wav",
	"spin.wav",
};

// opcode 161 (0x00A1, TRIGGER_EMOTE): vtable 0xB0A52C, constructor 0x8860A0, 0x14 bytes
class TriggerEmotePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name TRIGGER_EMOTE (the Net-7 opcode table; no structure check)
{
public:
	TriggerEmotePacketClass(int game_id, int emote);	// 0x886000	// NAME 3 agree qwen+sonnet
	TriggerEmotePacketClass(PacketClass *raw);	// 0x8860A0
	virtual PacketClass *Encode();	// +0x04 0x886140  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868C40 (clientstub.cpp l.296)
	virtual int Get_Data_Size();	// +0x0C 0x886210
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x886230  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x886050

	int GameID;	// +0x0C (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int Emote;	// +0x10 (EmoteNames' index)  // NAME 2 gen: the client's Print text 'Emote='
};

// opcode 162 (0x00A2, NOTIFY_EMOTE): vtable 0xB0A55C, constructor 0x886380, 0x18 bytes
class NotifyEmotePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name NOTIFY_EMOTE (the Net-7 opcode table; no structure check)
{
public:
	NotifyEmotePacketClass(int game_id, int emote);	// 0x886270	// NAME 3 agree qwen+sonnet
	NotifyEmotePacketClass(PacketClass *raw);	// 0x886380
	virtual PacketClass *Encode();	// +0x04 0x886420  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x73A8E0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8864F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x886510  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x886310

	int GameID;	// +0x0C (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int Emote;	// +0x10 (EmoteNames' index)  // NAME 2 gen: the client's Print text 'Emote='
	int Channel;	// +0x14 (VirtualPacketClass::Get_Object_Channel of the game id; -1 when received)  // NAME 3 agree qwen+sonnet: Get_Channel returns it
};

#endif
