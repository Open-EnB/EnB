// Earth & Beyond client (reconstruction): app\packets\pkcreatecharacter.cpp. Notes at the end of the file.
#include "pkcreatecharacter.h"
#include <stdio.h>
#include <string.h>
#include "..\shared\auth_product.h"
CreateCharacterPacketClass::CreateCharacterPacketClass(PacketClass *raw) :
	Unknown2D4(0),
	Unknown2D8(0),
	Unknown2DC(0)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown14);
	raw->Get_Data(Name, sizeof(Name));
	raw->Get_Data(&Unknown60);
	raw->Get_Data((Unknown_PacketDataClass *)&Desc);
	raw->Get_Data((Unknown_PacketDataClass *)&Ship);
}

// The client calls AvatarDescriptionClass's assignment out of line (0x85CB00, emitted in this object), inlines
// ShipCustomizationDesc's and stores the three ints after the members' constructors (assigned in the body)
CreateCharacterPacketClass::CreateCharacterPacketClass(int unknown0C, int unknown10, const char *name, __int64 unknown60, const AvatarDescriptionClass *desc, const ShipCustomizationDesc &ship, bool unknown14) :	// NAME 1 neutral [unknown0C 1, unknown10 1, name 2, unknown60 1, desc 2, ship 2, unknown14 1]
	Unknown2D4(0),
	Unknown2D8(0),
	Unknown2DC(0)
{
	Unknown0C = unknown0C;
	Unknown10 = unknown10;
	Unknown14 = unknown14;
	strcpy(Name, name);
	Unknown60 = unknown60;
	if (desc != NULL) {
		Desc = *desc;
	}
	Ship = ship;
}

CreateCharacterPacketClass::~CreateCharacterPacketClass()
{
}

PacketClass *CreateCharacterPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(72, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown14);
	raw->Add_Data(Name, sizeof(Name));
	raw->Add_Data(Unknown60);
	raw->Add_Data((Unknown_PacketDataClass &)Desc);
	raw->Add_Data((Unknown_PacketDataClass &)Ship);
	return(raw);
}

int CreateCharacterPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Ship).Get_Encoded_Size() + 0x161);
}

int CreateCharacterPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Create Character"));
}


/*
**	Reconstruction notes (pkcreatecharacter.cpp)
**
**	* Client 0x85C5F0-0x85D170 (0x85C5C0 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x85D170): opcode 72, written by hand (builder P7, 2026-10-27): three ints, a 0x41-byte name, an
**	  __int64, an AvatarDescriptionClass and a ShipCustomizationDesc. Get_Data_Size counts the description as 0x10C
**	  bytes (0x161 with the rest) and asks only the ship for its size, as the client does.
**	* The file name is provisional (no assert names it).
*/
