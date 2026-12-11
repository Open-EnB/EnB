// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pktalktreeaction.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A6A80-0x8A7E70 (opcode 86, 85).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKTALKTREEACTION_H  // NAME 1 [pktalktreeaction]: provisional, pk + its first named class's name
#define PKTALKTREEACTION_H

#include "pk.h"
#include <string>
#include <vector>

// One response of TALK_TREE 84: 0x14 bytes (an int sent as its 4 bytes, the text as a 0-terminated string)
struct TalkTreeResponseStruct  // NAME 2: Print's 'NumResponses' counts them
{
	TalkTreeResponseStruct(int unknown00, const std::string &text) : Unknown00(unknown00), Text(text) {}

	int Unknown00;	// +0x00  // NAME 1: neutral (D10)
	std::string Text;	// +0x04  // NAME 2: what it holds
};

// opcode 84 (0x0054, TALK_TREE): vtable 0xB0BC60, constructor 0x8A6CA0, 0x3C bytes
class TalkTreePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TalkTreePacket'
{
public:
	TalkTreePacketClass(const std::string &npc_say, const std::string &npc_sound_file_name);	// 0x8A6A80	// NAME 3 agree qwen+sonnet
	TalkTreePacketClass(PacketClass *raw);	// 0x8A6CA0
	virtual ~TalkTreePacketClass();	// +0x00 0x8A6B90 / 0x8A7040
	virtual PacketClass *Encode();	// +0x04 0x8A7180  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x738670 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A7300
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A7340  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x8A6B70

	void Add_Response(int unknown00, const std::string &text);	// 0x8A6BC0 (push_back)  // NAME 3 agree qwen+sonnet: what it does
	void Swap_Responses(std::vector<TalkTreeResponseStruct> &responses);	// 0x8A7160 (the UI's 0x64CC90)  // NAME 2: what it does
	const std::string &Get_NPC_Say() const { return(NPCSay); }	// NAME 2 builder: inline accessor for NPCSay
	const std::string &Get_NPC_Sound_File_Name() const { return(NPCSoundFileName); }	// NAME 2 builder: inline accessor for NPCSoundFileName

	std::string NPCSay;	// +0x0C  // NAME 2 gen: the client's Print text 'NPCSay='
	std::string NPCSoundFileName;	// +0x1C  // NAME 2 gen: the client's Print text 'NPCSoundFileName'
	std::vector<TalkTreeResponseStruct> Responses;	// +0x2C (a 1-byte count, then each response)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'NumResponses='
};

// opcode 86 (0x0056, TALK_TREE_ACTION): vtable 0xB0BC90, constructor 0x8A7430, 0x10 bytes
class TalkTreeActionPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	TalkTreeActionPacketClass(int action);	// 0x8A73C0
	TalkTreeActionPacketClass(PacketClass *raw);	// 0x8A7430
	virtual ~TalkTreeActionPacketClass();	// NAME 5 thunk confirmed
	virtual PacketClass *Encode();	// +0x04 0x8A74E0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x738730 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A75A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A75C0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Action;	// +0x0C  // NAME 2 gen: the client's Print text 'Action='
};

// opcode 85 (0x0055, SELECT_TALK_TREE): vtable 0xB0BCC0, constructor 0x8A7670, 0x14 bytes
class SelectTalkTreePacketClass : public VirtualPacketClass  // NAME 2: Net-7's opcode name SELECT_TALK_TREE (the Net-7 opcode table; no structure check)
{
public:
	SelectTalkTreePacketClass(int player_id, int selection);	// 0x8A75F0 (the UI's 0x64C8D0, 0x64D770)  // NAME 2 [player_id, selection]: the members
	SelectTalkTreePacketClass(PacketClass *raw);	// 0x8A7670
	virtual PacketClass *Encode();	// +0x04 0x8A7710  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x867FB0 (clientstub.cpp l.95)
	virtual int Get_Data_Size();	// +0x0C 0x8A77E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A7800  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PlayerID='
	char Selection;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Selection='
	char Unknown11[0x3];	// +0x11
};

#endif
