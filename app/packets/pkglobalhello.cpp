// Earth & Beyond client (reconstruction): app\packets\pkglobalhello.cpp. Notes at the end of the file.
#include "pkglobalhello.h"
#include "..\shared\unknown_4a1590.h"
#include <stdio.h>
#include "..\shared\auth_product.h"

GlobalHelloPacketClass::GlobalHelloPacketClass(int unknown0c, int unknown10, int unknown14, const char *unknown18, int unknown60, int unknown5c, bool unknown64) :
	Unknown0C(unknown0c), Unknown10(unknown10), Unknown14(unknown14), Unknown5C(unknown5c), Unknown60(unknown60), Unknown64(0)
{
	Safe_Strncpy(Unknown18, sizeof(Unknown18) - 1, unknown18);
	if (unknown64) {
		Unknown64 = 1;
	}
}

GlobalHelloPacketClass::GlobalHelloPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown14);
	raw->Get_Data(Unknown18, sizeof(Unknown18));
	raw->Get_Data(&Unknown5C);
	raw->Get_Data(&Unknown60);
	raw->Get_Data(&Unknown64);
}

PacketClass *GlobalHelloPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown18, sizeof(Unknown18));
	raw->Add_Data(Unknown5C);
	raw->Add_Data(Unknown60);
	raw->Add_Data(Unknown64);
	return(raw);
}

int GlobalHelloPacketClass::Get_Type()
{
	return(115);
}

int GlobalHelloPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Unknown10) + sizeof(Unknown14) + sizeof(Unknown18) + sizeof(Unknown5C) + sizeof(Unknown60) + sizeof(Unknown64));
}

int GlobalHelloPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Global Hello"));
}


/*
**	Reconstruction notes (pkglobalhello.cpp)
**
**	* Client 0x865020-0x8653C0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is by convention from its class GlobalHelloPacketClass (thunk order) and its place in retail's object order (between pkglobalerror and pkgloballock), NAME 3; no assert names it.
*/
