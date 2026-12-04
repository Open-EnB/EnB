// Earth & Beyond client (reconstruction): app\packets\pkbroadcast.cpp. Notes at the end of the file.
#include "pkbroadcast.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

BroadcastPacketClass::BroadcastPacketClass(char *text, int unknown14) :
	Unknown14(unknown14)
{
	Size = (short)(strlen(text) + 1);
	String = nstrdup(text);
}

BroadcastPacketClass::BroadcastPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Size, sizeof(Size));
	String = new char[Size];
	raw->Get_Data(String, Size);
	raw->Get_Data(&Unknown14);
}

BroadcastPacketClass::~BroadcastPacketClass()
{
	delete [] String;
	String = 0;
}

PacketClass *BroadcastPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(99, Get_Data_Size());
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(String, Size);
	raw->Add_Data(Unknown14);
	return(raw);
}

int BroadcastPacketClass::Get_Data_Size()
{
	return(sizeof(Size) + sizeof(Unknown14) + Size);
}

int BroadcastPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char text[128];
	short len = Size;
	if (len >= 128) {
		len = 128;
	}
	strncpy(text, String, len);
	return(sprintf(buffer, "%s {String=%s Size=%hd}", "Broadcast_Packet", text, Size));
}

/*
**	Reconstruction notes (pkbroadcast.cpp)
**
**	* Client 0x877C50-0x878000 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand (builder P3, 2026-10-26), 6 of 6 exact in appfile.py
**	  match: a length-counted string (Size counts its 0), nstrdup'd by the value constructor, new[]'d by
**	  the raw one, deleted by the destructor either way; the same shape as opcode 98's.
**	* The file name is by convention from its class BroadcastPacketClass (thunk order) and its place in retail's object order (between the avatar packets and pkcameracontrol), NAME 3; no assert names it.
*/
