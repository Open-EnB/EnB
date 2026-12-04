// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Packets\gameedit\pkgeaset.h (the .cpp named by its asserts)
**
**	The packet class of client 0x85DAA0-0x85DE00 (opcode 30020).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGEASET_H  // NAME 2 d24 [pkgeaset.h]: the header of the client's gameedit\pkgeaset.cpp
#define PKGEASET_H

#include "..\pk.h"

// 0x7544 (30020, not in the packet switch: sent only): vtable 0xB08E28, constructor 0x85DB90, 0x14 bytes
class GameEditorAssetMappingPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorAssetMappingPacketClass(const char *mappings);	// 0x85DAA0 (Data nstrdup'd)
	GameEditorAssetMappingPacketClass(PacketClass *raw);	// 0x85DB90
	virtual ~GameEditorAssetMappingPacketClass();	// +0x00 0x85DC70 / 0x85DB60
	virtual PacketClass *Encode();	// +0x04 0x85DCB0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x85DDE0
	virtual int Get_Data_Size();	// +0x0C 0x85DD90
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85DDB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	char *Data;	// +0x0C (the mappings' text)  // NAME 2 builder: the client's assert 'Data'
	int Size;	// +0x10 (4 bytes as they are; the text's with its 0)  // NAME 2: what it holds
};

#endif
