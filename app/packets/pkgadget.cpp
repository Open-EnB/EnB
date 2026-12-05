// Earth & Beyond client (reconstruction): app\packets\pkgadget.cpp. Notes at the end of the file.
#include "pkgadget.h"
#include <stdio.h>
#include <string.h>

GadgetPacketClass::GadgetPacketClass(int function, char *name) :
	Function(function),
	Owned(false)
{
	Size = strlen(name) + 1;
	Name = name;
}

GadgetPacketClass::GadgetPacketClass(PacketClass *raw) :
	Owned(true)
{
	raw->Get_Data(&Size, sizeof(Size));
	raw->Get_Data(&Function, sizeof(Function));
	Name = new char[Size];
	raw->Get_Data(Name, Size);
}

GadgetPacketClass::~GadgetPacketClass()
{
	if (Name != NULL && Owned) {
		delete [] Name;
	}
}

PacketClass *GadgetPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(&Function, sizeof(Function));
	raw->Add_Data(Name, Size);
	return(raw);
}

int GadgetPacketClass::Get_Data_Size()
{
	return(Size + sizeof(Size) + sizeof(Function));
}

int GadgetPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char name[128];
	short count = Size;
	if (count >= 128) {
		count = 128;
	}
	strncpy(name, Name, count);
	return(sprintf(buffer, "%s {Name=%s Size=%hd Function=%d}", Get_Name(), name, Size, Function));
}

RequestGadgetPacketClass::RequestGadgetPacketClass(int unknown18, int function, char *name) :  // NAME 5 thunk confirmed [unknown18 1, function 2, name 2]
	GadgetPacketClass(function, name),
	AvatarID(unknown18)
{
}

RequestGadgetPacketClass::RequestGadgetPacketClass(PacketClass *raw) :  // NAME 5 thunk confirmed [raw 2]
	GadgetPacketClass(raw),
	AvatarID(0)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
}

int RequestGadgetPacketClass::Get_Data_Size()  // NAME 5 thunk confirmed
{
	return(GadgetPacketClass::Get_Data_Size() + sizeof(AvatarID));
}

PacketClass *RequestGadgetPacketClass::Encode()
{
	PacketClass *raw = GadgetPacketClass::Encode();
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	return(raw);
}


/*
**	Reconstruction notes (pkgadget.cpp)
**
**	* Client 0x887900-0x887EF0 (0x8878D0 is the previous object's guarded static, 0xC416FC; this one's is 0x887EF0):
**	  opcode 103, written by hand (builder P4, 2026-10-27). The value constructor comes first.
**	* The file name is provisional (no assert names it).
*/
