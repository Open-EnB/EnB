// Earth & Beyond client (reconstruction): app\packets\pksetzband.cpp. Notes at the end of the file.
#include "pksetzband.h"
#include <stdio.h>


SetZBandPacketClass::SetZBandPacketClass(float min, float max) : Min(min), Max(max)
{
}

SetZBandPacketClass::SetZBandPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Min, sizeof(Min));
	raw->Get_Data(&Max, sizeof(Max));
}

PacketClass *SetZBandPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(42, Get_Data_Size());
	raw->Add_Data(&Min, sizeof(Min));
	raw->Add_Data(&Max, sizeof(Max));
	return(raw);
}

int SetZBandPacketClass::Get_Data_Size()
{
	return(sizeof(Min) + sizeof(Max));
}

int SetZBandPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Min=%f Max=%f}", "Set_ZBand", Min, Max));
}

SetBBoxPacketClass::SetBBoxPacketClass(const Vector2 &min, const Vector2 &max) : XMin(min), XMax(max)
{
}

SetBBoxPacketClass::SetBBoxPacketClass(PacketClass *raw)
{
	raw->Get_Data(&XMin, sizeof(XMin));
	raw->Get_Data(&XMax, sizeof(XMax));
}

PacketClass *SetBBoxPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(43, Get_Data_Size());
	raw->Add_Data(&XMin, sizeof(XMin));
	raw->Add_Data(&XMax, sizeof(XMax));
	return(raw);
}

int SetBBoxPacketClass::Get_Data_Size()
{
	return(sizeof(XMin) + sizeof(XMax));
}

int SetBBoxPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {XMin=%f YMin=%f XMax=%f YMax=%f}", "Set_BBox", XMin[0], XMin[1], XMax[0], XMax[1]));
}


/*
**	Reconstruction notes (pksetzband.cpp)
**
**	* Client 0x8A4250-0x8A4760 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
