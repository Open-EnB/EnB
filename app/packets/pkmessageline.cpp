// Earth & Beyond client (reconstruction): app\packets\pkmessageline.cpp. Notes at the end of the file.
#include "pkmessageline.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

#include "..\shared\duration.h"	// Clamp_Int (the value constructor's clamp: duration.h, line 205)

MessageLinePacketClass::MessageLinePacketClass(char *string, char *ephemeral_type, __int64 time_ms, int display_priority) :
	String(nstrdup(string)),
	Ephemeral_Type(nstrdup(ephemeral_type)),
	TimeMS(Clamp_Int(time_ms)),
	Display_Priority(display_priority)
{
}

MessageLinePacketClass::MessageLinePacketClass(PacketClass *raw) :
	String(0),
	Ephemeral_Type(0),
	TimeMS(0),
	Display_Priority(0)
{
	String = raw->Get_String();
	Ephemeral_Type = raw->Get_String();
	raw->Get_Data(&TimeMS, sizeof(TimeMS));
	raw->Get_Data(&Display_Priority, sizeof(Display_Priority));
}

MessageLinePacketClass::~MessageLinePacketClass()
{
	if (String != 0) {
		delete [] String;
		String = 0;
	}
	if (Ephemeral_Type != 0) {
		delete [] Ephemeral_Type;
		Ephemeral_Type = 0;
	}
}

PacketClass *MessageLinePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_String(String);
	raw->Add_String(Ephemeral_Type);
	raw->Add_Data(&TimeMS, sizeof(TimeMS));
	raw->Add_Data(&Display_Priority, sizeof(Display_Priority));
	return(raw);
}

int MessageLinePacketClass::Get_Data_Size()
{
	return(strlen(String) + 1 + strlen(Ephemeral_Type) + 1 + sizeof(TimeMS) + sizeof(Display_Priority));
}

int MessageLinePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char type[128];
	char string[128];
	strncpy(string, String, sizeof(string));
	string[sizeof(string) - 1] = 0;
	strncpy(type, Ephemeral_Type, sizeof(type));
	type[sizeof(type) - 1] = 0;
	return(sprintf(buffer, "%s {String=%s Ephemeral_Type=%s TimeMS=%d Display_Priority=%d}", Get_Debug_Name(), string, type, TimeMS, Display_Priority));
}

ClearMessageLinePacketClass::ClearMessageLinePacketClass()
{
}

ClearMessageLinePacketClass::ClearMessageLinePacketClass(PacketClass *)
{
}

ClearMessageLinePacketClass::~ClearMessageLinePacketClass()
{
}

PacketClass *ClearMessageLinePacketClass::Encode()
{
	return(new PacketClass(36, 0));
}

int ClearMessageLinePacketClass::Get_Data_Size()
{
	return(0);
}

int ClearMessageLinePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "ClearMessageLine {}"));
}

SuperLinePacketClass::SuperLinePacketClass(char *string) : String(nstrdup(string))
{
}

SuperLinePacketClass::SuperLinePacketClass(PacketClass *raw) : String(0)
{
	String = raw->Get_String();
}

SuperLinePacketClass::~SuperLinePacketClass()
{
	if (String != 0) {
		delete [] String;
		String = 0;
	}
}

PacketClass *SuperLinePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_String(String);
	return(raw);
}

int SuperLinePacketClass::Get_Data_Size()
{
	return(strlen(String) + 1);
}

int SuperLinePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char string[128];
	strncpy(string, String, sizeof(string));
	string[sizeof(string) - 1] = 0;
	return(sprintf(buffer, "%s {String=%s}", "SuperLine", string));
}


/*
**	Reconstruction notes (pkmessageline.cpp)
**
**	* Client 0x89D730-0x89E0F0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320): MessageLinePacketClass (the base of opcodes 32-34; builder P4,
**	  2026-10-26, 6 of 6 exact: pkclasses.py no longer declares a base a rebuilt header declares),
**	  then opcodes 36 and 35 (builder P3, 2026-10-26, 11 of 11 exact in appfile.py match). SuperLine's
**	  value constructor nstrdup's in its initialiser list (the base vtable is stored before the call).
**	* The value constructor inlines a clamp of a 64-bit time whose FAIL_IF ('t > INT_MAX') the client
**	  reports from ..\shared\duration.h, line 205: Clamp_Int is duration.h's (on that line there;
**	  A10, run 2026-11-26-night), included here by that spelling.
**	* The file name is provisional (no assert names it).
*/
