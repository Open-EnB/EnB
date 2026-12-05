// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pknotelist.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x87EA50-0x87F2F0 (opcodes 183, 184).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKNOTELIST_H  // NAME 1 [pknotelist]: provisional, pk + its first named class's name
#define PKNOTELIST_H

#include "pk.h"
#include <list>

#include "..\shared\unknown_4a1590.h"

// One note of NoteList 183: 0x4C bytes (the client's Get_Data_Size and the raw constructor's test count
// 0x4C a note), 0x49 of them sent: two ints in network order, then 65 bytes as they are
struct NoteListEntryStruct  // NAME 1: neutral (D10): what it is
{
	int Unknown00;	// +0x00  // NAME 1: neutral (D10)
	int Unknown04;	// +0x04  // NAME 1: neutral (D10)
	char Unknown08[0x41];	// +0x08 (as NoteContent 184's 65 bytes; a bounded strcpy fills it)  // NAME 1: neutral (D10)
};

// opcode 183 (0x00B7, ?): vtable 0xB0A0B0, constructor 0x87EB30, 0x18 bytes
class NoteListPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	NoteListPacketClass();	// 0x87EA60
	NoteListPacketClass(PacketClass *raw);	// 0x87EB30
	virtual ~NoteListPacketClass();	// +0x00 0x87EB00 / 0x87ECB0
	virtual PacketClass *Encode();	// +0x04 0x87ED50  // NAME 5: thunk order probable, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73AE40 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87EE40 (0x4C a note: 3 bytes more than Build adds, D95(a))
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87EE60 ('NoteList:')  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	bool Add_Note(int unknown00, long unknown04, const char *unknown08);	// 0x87EE90: up to 16 notes  // NAME 2: what it does

	std::list<NoteListEntryStruct> Notes;	// +0x0C (the allocator byte; +0x10 the head node, +0x14 the size)  // NAME 3 agree qwen+sonnet: what it holds
};

// opcode 184 (0x00B8, ?): vtable 0xB0A0E0, constructor 0x87F020, 0x58 bytes
class NoteContentPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	NoteContentPacketClass(long note_id, const char *unknown10, const char *unknown54);	// 0x87EF50	// NAME 3 agree qwen+sonnet [note_id]; was unknown0c
	NoteContentPacketClass(PacketClass *raw);	// 0x87F020
	virtual ~NoteContentPacketClass();	// +0x00 0x87EFF0 / 0x87F0E0
	virtual PacketClass *Encode();	// +0x04 0x87F110  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73AF80 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87F1E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87F200 ('NoteContent:')  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (network order)
	char Unknown10[0x41];	// +0x10 (65 bytes as they are)
	char *Unknown54;	// +0x54 (a string, new[]'d)
};

#endif
