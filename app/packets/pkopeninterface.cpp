// Earth & Beyond client (reconstruction): app\packets\pkopeninterface.cpp. Notes at the end of the file.
#include "pkopeninterface.h"
#include <stdio.h>


OpenInterfacePacketClass::OpenInterfacePacketClass(int ui_change, int ui_type) : UIChange(ui_change), UIType(ui_type)
{
}

OpenInterfacePacketClass::OpenInterfacePacketClass(PacketClass *raw)
{
	raw->Get_Data(&UIChange, sizeof(UIChange));
	raw->Get_Data(&UIType, sizeof(UIType));
}

PacketClass *OpenInterfacePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(102, Get_Data_Size());
	raw->Add_Data(&UIChange, sizeof(UIChange));
	raw->Add_Data(&UIType, sizeof(UIType));
	return(raw);
}

int OpenInterfacePacketClass::Get_Data_Size()
{
	return(sizeof(UIChange) + sizeof(UIType));
}

int OpenInterfacePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {UIChange=%d UIType=%d}", "Open_Interface", UIChange, UIType));
}


/*
**	Reconstruction notes (pkopeninterface.cpp)
**
**	* Client 0x89F1F0-0x89F460 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
