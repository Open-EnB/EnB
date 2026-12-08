// Earth & Beyond client (reconstruction): app\packets\pkdeletecharacter.cpp. Notes at the end of the file.
#include "pkdeletecharacter.h"
#include <stdio.h>
#include <string.h>
#include "..\shared\auth_product.h"
DeleteCharacterPacketClass::DeleteCharacterPacketClass(__int64 unknown10, int unknown18, const char *name, __int64 unknown60) :
	Unknown10(unknown10),
	Unknown18(unknown18),
	Unknown60(unknown60)
{
	strcpy(Unknown1C, name);
}

DeleteCharacterPacketClass::DeleteCharacterPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown18);
	raw->Get_Data(Unknown1C, sizeof(Unknown1C));
	raw->Get_Data(&Unknown60);
}

DeleteCharacterPacketClass::~DeleteCharacterPacketClass()
{
}

PacketClass *DeleteCharacterPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(73, Get_Data_Size());
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown18);
	raw->Add_Data(Unknown1C, sizeof(Unknown1C));
	raw->Add_Data(Unknown60);
	return(raw);
}

int DeleteCharacterPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown10) + sizeof(Unknown18) + sizeof(Unknown1C) + sizeof(Unknown60));
}

int DeleteCharacterPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Delete Character"));
}


/*
**	Reconstruction notes (pkdeletecharacter.cpp)
**
**	* Client 0x85D1A0-0x85D480 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is by convention from its class DeleteCharacterPacketClass (thunk order) and its place in retail's object order (after pkcreatecharacter), NAME 3; no assert names it.
*/
