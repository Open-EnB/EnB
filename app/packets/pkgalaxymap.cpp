// Earth & Beyond client (reconstruction): app\packets\pkgalaxymap.cpp. Notes at the end of the file.
#include "pkgalaxymap.h"
#include <stdio.h>
#include <string.h>

GalaxyMapPacketClass::GalaxyMapPacketClass(int type, LinearBuffer &buffer, int channel) : Type(type), Data(0), Size(buffer.Get_Size()), Channel(channel)
{
	Data = new char[Size];
	memcpy(Data, buffer.Get_Buffer(), Size);
}

GalaxyMapPacketClass::GalaxyMapPacketClass(PacketClass *raw) : Type(-1), Data(0), Size(0), Channel(0)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&Size, sizeof(Size));
	Data = new char[Size];
	raw->Get_Data(Data, Size);
}

PacketClass *GalaxyMapPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(Data, Size);
	return(raw);
}

GalaxyMapPacketClass::~GalaxyMapPacketClass()
{
	delete [] Data;
	Data = 0;
}

int GalaxyMapPacketClass::Get_Data_Size()
{
	return(sizeof(Type) + sizeof(Size) + Size);
}

int GalaxyMapPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Type=%d Size=%d Channel(PlayerID)=%d Data=%0.40s}", "GalaxyMapPacketClass", Type, Size, Channel, Data));
}

GalaxyMapInitPacketClass::GalaxyMapInitPacketClass(int type, LinearBuffer &buffer, int channel, bool b) : GalaxyMapPacketClass(type, buffer, channel), Unknown1C(b)  // NAME 2 builder [type 2, buffer 1, channel 2, b 1]
{
}

GalaxyMapInitPacketClass::GalaxyMapInitPacketClass(PacketClass *raw) : GalaxyMapPacketClass(raw), Unknown1C(false)  // NAME 2 builder [raw 1]
{
	raw->Get_Data(&Channel, sizeof(Channel));
	raw->Get_Data(&Unknown1C, sizeof(Unknown1C));
}

PacketClass *GalaxyMapInitPacketClass::Encode()
{
	PacketClass *raw = GalaxyMapPacketClass::Encode();
	raw->Add_Data(&Channel, sizeof(Channel));
	raw->Add_Data(&Unknown1C, sizeof(Unknown1C));
	return(raw);
}

int GalaxyMapInitPacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(GalaxyMapPacketClass::Get_Data_Size() + sizeof(Channel) + sizeof(Unknown1C));
}


/*
**	Reconstruction notes (pkgalaxymap.cpp)
**
**	* Client 0x870E90-0x8714C0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand from the client (builder P, 2026-10-26): the galaxy
**	  map packet (opcode 151: a type, a byte count and the bytes) and the request derived from it (152:
**	  also the channel and a flag). Get_Channel and Get_Type are inline (emitted before each class's
**	  scalar deleting destructor); Build takes its opcode from Get_Type. The request's Build calls the
**	  base's out of line, its destructor is implicit (the client's copy is folded with another class's
**	  identical destructor, 0x7A4FA0).
*/
