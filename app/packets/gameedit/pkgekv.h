// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Packets\gameedit\pkgekv.h (the .cpp named by its asserts)
**
**	The packet classes of client 0x85E640-0x85F220 (opcode 30006).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGEKV_H  // NAME 2 d24 [pkgekv.h]: the header of the client's gameedit\pkgekv.cpp
#define PKGEKV_H

#include <pk.h>

// opcode 30005 (0x7535, ?): vtable 0xB08EB8, constructor 0x85E750, 0x20 bytes
class GameEditorKVRequestPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed; was Packet_7535Class
{
public:
	GameEditorKVRequestPacketClass(int game_id, bool subscribe, char *s);	// 0x85E640 (Data is the caller's text, not copied; Subscribe = subscribe != 0)  // NAME 5 thunk confirmed [game_id 2, subscribe 2, s 2]
	GameEditorKVRequestPacketClass(PacketClass *raw);	// 0x85E750  // NAME 5 thunk confirmed [raw 2]
	virtual ~GameEditorKVRequestPacketClass();	// +0x00 0x85E860 / 0x85E720  // NAME 5 thunk confirmed
	virtual PacketClass *Encode();	// +0x04 0x85E8A0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868100 (clientstub.cpp)  // NAME 5 thunk confirmed [client 2]
	virtual int Get_Data_Size();	// +0x0C 0x85E990  // NAME 5 thunk confirmed
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85E9B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	int Subscribe;	// +0x10 (0 or 1, sent as 4 bytes)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Subscribe='
	int Size;	// +0x14 (Data's bytes with its 0)  // NAME 2: what it holds
	char *Data;	// +0x18 (the keys' text)  // NAME 2 builder: the client's assert 'Data' and Print text 'Keys='
	bool Owned;	// +0x1C (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30006 (0x7536, ?): vtable 0xB08EE8, constructor 0x85EA90, 0x10 bytes
class GameEditorKVCancelPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed; was Packet_7536Class
{
public:
	GameEditorKVCancelPacketClass(int game_id);	// 0x85EA00  // NAME 5 thunk confirmed [game_id 2]
	GameEditorKVCancelPacketClass(PacketClass *raw);	// 0x85EA90  // NAME 5 thunk confirmed [raw 2]
	virtual PacketClass *Encode();	// +0x04 0x85EB20  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868130 (clientstub.cpp l.119)  // NAME 5 thunk confirmed [client 2]
	virtual int Get_Data_Size();	// +0x0C 0x85EBE0  // NAME 5 thunk confirmed
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85EC00  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
};

// 0x7537 (30007, not in the packet switch: sent only): vtable 0xB08F18, constructor 0x85ECB0, 0x1C bytes
class GameEditorKVUpdatePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GameEditorKVUpdatePacketClass(int game_id, char *data, int size);	// 0x85EC30 (Data is the caller's, not copied)
	GameEditorKVUpdatePacketClass(PacketClass *raw);	// 0x85ECB0
	virtual ~GameEditorKVUpdatePacketClass();	// +0x00 0x85EDA0 / 0x85EC80
	virtual PacketClass *Encode();	// +0x04 0x85EDE0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x85EF20
	virtual int Get_Data_Size();	// +0x0C 0x85EED0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85EEF0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	char *Data;	// +0x10 (Size bytes: the key values)  // NAME 2 builder: the client's assert 'Data'
	int Size;	// +0x14  // NAME 2: what it holds
	bool Owned;	// +0x18 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30008 (0x7538, ?): vtable 0xB08F48, constructor 0x85EFC0, 0x1C bytes
class GameEditorKVModifyPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GameEditorKVModifyPacketClass(int game_id, char *data, int size);	// 0x85EF40 (Data is the caller's, not copied)
	GameEditorKVModifyPacketClass(PacketClass *raw);	// 0x85EFC0
	virtual ~GameEditorKVModifyPacketClass();	// +0x00 0x85F0B0 / 0x85EF90
	virtual PacketClass *Encode();	// +0x04 0x85F0F0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868160 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x85F1D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85F1F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	char *Data;	// +0x10 (Size bytes: the key values)  // NAME 2 builder: the client's assert 'Data'
	int Size;	// +0x14  // NAME 2: what it holds
	bool Owned;	// +0x18 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

#endif
