// Earth & Beyond client (reconstruction): app\packets\pkcreateattachment.cpp. Notes at the end of the file.
#include "pkcreateattachment.h"
#include <stdio.h>


CreateAttachmentPacketClass::CreateAttachmentPacketClass(int unknown0c, int parent_id, int child_id, int unknown18)
{
	Unknown0C = unknown0c;
	Parent_ID = parent_id;
	Child_ID = child_id;
	Unknown18 = unknown18;
	Unknown1C = Get_Object_Channel(unknown0c, -1);
}

CreateAttachmentPacketClass::CreateAttachmentPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Parent_ID);
	raw->Get_Data(&Child_ID);
	raw->Get_Data(&Unknown18);
}

PacketClass *CreateAttachmentPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(74, Get_Data_Size());
	raw->Add_Data(Parent_ID);
	raw->Add_Data(Child_ID);
	raw->Add_Data(Unknown18);
	return(raw);
}

int CreateAttachmentPacketClass::Get_Data_Size()
{
	return(sizeof(Parent_ID) + sizeof(Child_ID) + sizeof(Unknown18));
}

int CreateAttachmentPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s { Parent_ID=%d Child_ID=%d }", "Create Attachment", Parent_ID, Child_ID));
}


/*
**	Reconstruction notes (pkcreateattachment.cpp)
**
**	* Client 0x876A20-0x876D00 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
