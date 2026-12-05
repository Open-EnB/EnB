// Earth & Beyond client (reconstruction): app\packets\pkcta_request.cpp. Notes at the end of the file.
#include "pkcta_request.h"
#include <stdio.h>


CTARequestPacketClass::CTARequestPacketClass(int avatar_id, int target_id, int request_type) : AvatarID(avatar_id), TargetID(target_id), RequestType(request_type)
{
}

CTARequestPacketClass::CTARequestPacketClass(PacketClass *raw) : AvatarID(-1), TargetID(-1), RequestType(-1)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&TargetID, sizeof(TargetID));
	raw->Get_Data(&RequestType, sizeof(RequestType));
}

CTARequestPacketClass::~CTARequestPacketClass()
{
}

PacketClass *CTARequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(188, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&TargetID, sizeof(TargetID));
	raw->Add_Data(&RequestType, sizeof(RequestType));
	return(raw);
}

int CTARequestPacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(TargetID) + sizeof(RequestType));
}

int CTARequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "CTA_Request_Packet {AvatarID=%d TargetID=%d RequestType=%d}", AvatarID, TargetID, RequestType));
}


CTAResponsePacketClass::CTAResponsePacketClass(int avatar_id, int request_type, bool success) : AvatarID(avatar_id), RequestType(request_type), Success(success)
{
}

CTAResponsePacketClass::CTAResponsePacketClass(PacketClass *raw) : AvatarID(-1), RequestType(-1), Success(false)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&RequestType, sizeof(RequestType));
	raw->Get_Data(&Success, sizeof(Success));
}

PacketClass *CTAResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(189, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&RequestType, sizeof(RequestType));
	raw->Add_Data(&Success, sizeof(Success));
	return(raw);
}

int CTAResponsePacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(RequestType) + sizeof(Success));
}

int CTAResponsePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "CTA_Response_Packet {AvatarID=%d RequestType=%d Success=%s}", AvatarID, RequestType, Success ? "true" : "false"));
}


/*
**	Reconstruction notes (pkcta_request.cpp)
**
**	* Client 0x86F070-0x86F600 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* Not rebuilt yet: opcode 189 (declared in pk_classes.h).
*/
