// Stage 1 (build/2004-02-05) only: both constructors one field shorter (COMDATs 96 and 144 for today's 112 and 160), so the full link's slots are the client's 0x80 at 0x8667A0 and 0xC0 at 0x866870; the update grew them in place. Stage 2 replaces the code.
// Earth & Beyond client (reconstruction): app\packets\pkglobalplayerstatus.cpp. Notes at the end of the file.
#include "pkglobalplayerstatus.h"
#include <stdio.h>
#include <string.h>
#include "..\shared\auth_product.h"

GlobalPlayerStatusPacketClass::GlobalPlayerStatusPacketClass(int unknown0c, const char *unknown10, __int64 unknown58, int unknown60, int unknown64) :
	Unknown0C(unknown0c), Unknown58(unknown58), Unknown60(unknown60)
{
	strncpy(Unknown10, unknown10, sizeof(Unknown10) - 1);
	Unknown10[sizeof(Unknown10) - 1] = 0;
}

GlobalPlayerStatusPacketClass::GlobalPlayerStatusPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown58);
	raw->Get_Data(&Unknown60);
}

PacketClass *GlobalPlayerStatusPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown58);
	raw->Add_Data(Unknown60);
	raw->Add_Data(Unknown64);
	return(raw);
}

int GlobalPlayerStatusPacketClass::Get_Type()
{
	return(116);
}

int GlobalPlayerStatusPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Unknown10) + sizeof(Unknown58) + sizeof(Unknown60) + sizeof(Unknown64));
}

int GlobalPlayerStatusPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GlobalPlayerStatus"));
}


/*
**	Reconstruction notes (pkglobalplayerstatus.cpp)
**
**	* Client 0x8667A0-0x866A90 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is by convention from its class GlobalPlayerStatusPacketClass (thunk order) and its place in retail's object order (after pkgloballogin), NAME 3; no assert names it.
*/
