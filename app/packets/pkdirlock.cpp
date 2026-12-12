// Stage 1 (build/2004-02-05) only: the base without Unknown20's handling and five functions keeping it in their own bodies, so the full link gives the client's pkdirlock slots 0x8816D0-0x882630 (Base ctors 0xC0 / 0xC0, Unknown_28 0x50, Request raw 0xC0 / Encode 0xE0, Sector ctor 0xD0 / Encode 0xF0, Global raw 0xE0, Release raw 0xC0 / Encode 0xE0); the update grew them in place. Stage 2 replaces the code.
// Earth & Beyond client (reconstruction): app\packets\pkdirlock.cpp. Notes at the end of the file.
#include "pkdirlock.h"
#include "..\..\wwlib\nstrdup.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
DirLockBasePacketClass::DirLockBasePacketClass(int a, const char *name, __int64 b, Unknown_DirLockStruct c, int d) : Unknown0C(a), Unknown10(0), Unknown18(b), Unknown28(d)  // NAME 2 builder [a 1, name 2, b 1, c 1, d 1]
{
	if (name != 0) {
		Unknown10 = nstrdup(name);
	}
}

DirLockBasePacketClass::DirLockBasePacketClass(PacketClass *raw)  // NAME 2 builder [raw 1]
{
	raw->Get_Data(&Unknown0C);
	Unknown10 = raw->Get_String();
	raw->Get_Data(&Unknown18);
	raw->Get_Data(&Unknown28);
}

DirLockBasePacketClass::~DirLockBasePacketClass()  // NAME 2 builder
{
	delete [] Unknown10;
	Unknown10 = 0;
}

void DirLockBasePacketClass::Unknown_28(PacketClass *raw)  // NAME 1 neutral [raw 1]
{
	raw->Add_Data(Unknown0C);
	raw->Add_String(Unknown10);
	raw->Add_Data(Unknown18);
	raw->Add_Data(Unknown28);
}

int DirLockBasePacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(PacketClass::Get_Size(Unknown10) + sizeof(Unknown0C) + sizeof(Unknown18) + sizeof(Unknown20) + sizeof(Unknown28));
}

DirLockRequestPacketClass::DirLockRequestPacketClass(int a, const char *name, __int64 b, Unknown_DirLockStruct c, int d) : DirLockBasePacketClass(a, name, b, c, d)  // NAME 3 agree qwen+sonnet [a 1, name 2, b 1, c 1, d 1]
{
	Unknown20 = c;
}

DirLockRequestPacketClass::DirLockRequestPacketClass(PacketClass *raw) : DirLockBasePacketClass(raw)  // NAME 3 agree qwen+sonnet [raw 1]
{
}

DirLockRequestPacketClass::~DirLockRequestPacketClass()
{
}

PacketClass *DirLockRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(223, Get_Data_Size());
	DirLockBasePacketClass::Unknown_28(raw);
	return(raw);
}

int DirLockRequestPacketClass::Get_Data_Size()
{
	return(DirLockBasePacketClass::Get_Data_Size());
}

int DirLockRequestPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "DirLockRequest"));
}

DirLockResponseSectorPacketClass::DirLockResponseSectorPacketClass(int x, int a, const char *name, __int64 b, Unknown_DirLockStruct c, int d) : DirLockBasePacketClass(a, name, b, c, d)  // NAME 3 agree qwen+sonnet [x 1, a 1, name 2, b 1, c 1, d 1]
{
	Unknown30 = x;
}

DirLockResponseSectorPacketClass::DirLockResponseSectorPacketClass(PacketClass *raw) : DirLockBasePacketClass(raw)  // NAME 3 agree qwen+sonnet [raw 1]
{
	raw->Get_Data(&Unknown20, sizeof(Unknown20));
	raw->Get_Data(&Unknown30);
}

DirLockResponseSectorPacketClass::~DirLockResponseSectorPacketClass()
{
}

PacketClass *DirLockResponseSectorPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(225, Get_Data_Size());
	DirLockBasePacketClass::Unknown_28(raw);
	raw->Add_Data(Unknown30);
	return(raw);
}

int DirLockResponseSectorPacketClass::Get_Data_Size()
{
	return(DirLockBasePacketClass::Get_Data_Size() + sizeof(Unknown30));
}

int DirLockResponseSectorPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "DirLockResponseSector"));
}

DirLockResponseGlobalPacketClass::DirLockResponseGlobalPacketClass(int x, int a, const char *name, __int64 b, Unknown_DirLockStruct c, int y, int d) : DirLockBasePacketClass(a, name, b, c, d), Unknown30(x), Unknown34(y)  // NAME 3 agree qwen+sonnet [x 1, a 1, name 2, b 1, c 1, y 1, d 1]
{
	Unknown20 = c;
}

DirLockResponseGlobalPacketClass::DirLockResponseGlobalPacketClass(PacketClass *raw) : DirLockBasePacketClass(raw)  // NAME 3 agree qwen+sonnet [raw 1]
{
	raw->Get_Data(&Unknown30);
	raw->Get_Data(&Unknown34);
}

DirLockResponseGlobalPacketClass::~DirLockResponseGlobalPacketClass()
{
}

PacketClass *DirLockResponseGlobalPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(224, Get_Data_Size());
	DirLockBasePacketClass::Unknown_28(raw);
	raw->Add_Data(&Unknown20, sizeof(Unknown20));
	raw->Add_Data(Unknown30);
	raw->Add_Data(Unknown34);
	return(raw);
}

int DirLockResponseGlobalPacketClass::Get_Data_Size()
{
	return(DirLockBasePacketClass::Get_Data_Size() + sizeof(Unknown30) + sizeof(Unknown34));
}

int DirLockResponseGlobalPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "DirLockResponseGlobal"));
}

DirLockReleasePacketClass::DirLockReleasePacketClass(int a, const char *name, __int64 b, Unknown_DirLockStruct c, int d) : DirLockBasePacketClass(a, name, b, c, d)  // NAME 3 agree qwen+sonnet [a 1, name 2, b 1, c 1, d 1]
{
	Unknown20 = c;
}

DirLockReleasePacketClass::DirLockReleasePacketClass(PacketClass *raw) : DirLockBasePacketClass(raw)  // NAME 3 agree qwen+sonnet [raw 1]
{
}

DirLockReleasePacketClass::~DirLockReleasePacketClass()
{
}

PacketClass *DirLockReleasePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(226, Get_Data_Size());
	DirLockBasePacketClass::Unknown_28(raw);
	return(raw);
}

int DirLockReleasePacketClass::Get_Data_Size()
{
	return(DirLockBasePacketClass::Get_Data_Size());
}

int DirLockReleasePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "DirLockRelease"));
}


/*
**	Reconstruction notes (pkdirlock.cpp)
**
**	* Client 0x8816D0-0x882680 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand from the client (builder P, 2026-10-26): four packet
**	  classes over one base the factory never makes (vtable 0xB0A290: Build, Process_Packet and Print
**	  pure; +0x28 adds the base's members). The derived constructors inline the base's; their Build
**	  calls the +0x28 function qualified (inlined); their destructors are implicit (the base's inlined:
**	  no own vtable store).
**	* Opcode 225 assigns its member in the body (stored after the vtable), opcode 224 in the
**	  initialiser list (before it).
**	* The 8 bytes at +0x20 are read and written raw and passed by value as two dwords: a struct of two
**	  ints here (Unknown_DirLockStruct); a double would be copied through the FPU.
**	* The file name and the class names are provisional: the Print texts give only 'DirLockRequest',
**	  'DirLockResponseSector', 'DirLockResponseGlobal', 'DirLockRelease'.
*/
