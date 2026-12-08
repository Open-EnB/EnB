// Earth & Beyond client (reconstruction): app\packets\pkclientavatar.cpp. Notes at the end of the file.
#include "pkclientavatar.h"
#include <stdio.h>


ClientAvatarPacketClass::ClientAvatarPacketClass(int avatar_id) : AvatarID(avatar_id)
{
	Channel = Get_Object_Channel(avatar_id, -1);
}

ClientAvatarPacketClass::ClientAvatarPacketClass(PacketClass *raw)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
}

PacketClass *ClientAvatarPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(55, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	return(raw);
}

int ClientAvatarPacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID));
}

int ClientAvatarPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {AvatarID=%d}", "Client_Avatar", AvatarID));
}


/*
**	Reconstruction notes (pkclientavatar.cpp)
**
**	* Client 0x877370-0x877610 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
