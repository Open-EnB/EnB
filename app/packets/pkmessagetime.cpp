// Earth & Beyond client (reconstruction): app\packets\pkmessagetime.cpp. Notes at the end of the file.
#include "pkmessagetime.h"
#include <stdio.h>

MessageTimePacketClass::MessageTimePacketClass(unsigned char color, time_t time) :
	Time(time),
	Color(color)
{
}

MessageTimePacketClass::MessageTimePacketClass(PacketClass *raw)
{
	raw->Get_Data(&Color, sizeof(Color));
	raw->Get_Data(&Time, sizeof(Time));
}

MessageTimePacketClass::~MessageTimePacketClass()
{
}

PacketClass *MessageTimePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(96, Get_Data_Size());
	raw->Add_Data(&Color, sizeof(Color));
	raw->Add_Data(&Time, sizeof(Time));
	return(raw);
}

int MessageTimePacketClass::Get_Data_Size()
{
	return(sizeof(Color) + sizeof(Time));
}

int MessageTimePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Time=%s Color=%d}", "Message_Time", ctime(&Time), Color));
}


/*
**	Reconstruction notes (pkmessagetime.cpp)
**
**	* Client 0x89E5E0-0x89E890 (0x89E5B0 is the previous object's guarded static, 0xC416FC; this one's
**	  is 0x89E890): opcode 96, written by hand (builder P4, 2026-10-27). The value constructor comes
**	  first, then the inline Get_Priority and Get_Channel the vtable emits.
**	* The file name is provisional (no assert names it).
*/
