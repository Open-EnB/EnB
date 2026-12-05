// Earth & Beyond client (reconstruction): app\packets\pkglobaldeletecharacter.cpp. Notes at the end of the file.
#include "pkglobaldeletecharacter.h"
#include <stdio.h>


GlobalDeleteCharacterPacketClass::GlobalDeleteCharacterPacketClass(int slot) :
	Unknown0C(slot),
	Unknown10(0)
{
}

GlobalDeleteCharacterPacketClass::GlobalDeleteCharacterPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Unknown0C);
}

GlobalDeleteCharacterPacketClass::~GlobalDeleteCharacterPacketClass()	// NAME 2 builder: the class's destructor
{
}

PacketClass *GlobalDeleteCharacterPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(113, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	return(raw);
}

int GlobalDeleteCharacterPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C));
}

int GlobalDeleteCharacterPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Global Delete Character"));
}


/*
**	Reconstruction notes (pkglobaldeletecharacter.cpp)
**
**	* Client 0x8647B0-0x8649E0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The sending constructor 0x8647B0 written by hand (builder P9, 2026-10-27; tsk_login.cpp's delete step).
**	* The destructor 0x8648B0 is out of line (the client calls it from tsk_login.cpp's 0x7683F0 through
**	  thunk 0x7684AA), so the header declares it.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
