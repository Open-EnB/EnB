// Earth & Beyond client (reconstruction): app\packets\pkrecustomize.cpp. Notes at the end of the file.
#include "pkrecustomize.h"
#include <stdio.h>

RecustomizeShipStartPacketClass::RecustomizeShipStartPacketClass(PacketClass *raw) :
	Unknown1A0(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Desc);
	raw->Get_Data(&Cost);
	raw->Get_Data(&Unknown1A0);
	raw->Get_Data(&Unknown1A4);
	raw->Get_Data(&Unknown1A8);
	raw->Get_Data(&Unknown1AC);
	raw->Get_Data(&Unknown1B0);
}

// ShipCustomizationDesc's assignment inlined, as 130's 0x8A0380
RecustomizeShipStartPacketClass::RecustomizeShipStartPacketClass(int unknown1A0, const ShipCustomizationDesc &desc, const ShipRecustomizationCostClass &cost, int unknown1A4, int unknown1A8, int unknown1AC, int unknown1B0) :	// NAME 1 neutral [unknown1A0 1, desc 2, cost 2, unknown1A4 1, unknown1A8 1, unknown1AC 1, unknown1B0 1]
	Unknown1A0(unknown1A0),
	Unknown1A4(unknown1A4),
	Unknown1A8(unknown1A8),
	Unknown1AC(unknown1AC),
	Unknown1B0(unknown1B0)
{
	Desc = desc;
	Cost = cost;
}

PacketClass *RecustomizeShipStartPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(129, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Desc);
	raw->Add_Data(Cost);
	raw->Add_Data(Unknown1A0);
	raw->Add_Data(Unknown1A4);
	raw->Add_Data(Unknown1A8);
	raw->Add_Data(Unknown1AC);
	raw->Add_Data(Unknown1B0);
	return(raw);
}

int RecustomizeShipStartPacketClass::Get_Data_Size()
{
	int size = 0x14;
	size += ((Unknown_PacketDataClass &)Desc).Get_Encoded_Size();
	size += ((Unknown_PacketDataClass &)Cost).Get_Encoded_Size();
	return(size);
}

int RecustomizeShipStartPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Recustomize Ship Start"));
}

RecustomizeShipDonePacketClass::RecustomizeShipDonePacketClass(PacketClass *raw) :
	Unknown16C(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Desc);
	raw->Get_Data(&Unknown16C);
}

// ShipCustomizationDesc's assignment inlined (its out-of-line copy is 0x55D8A0); with it implicit the ship name
// union was copied with its first byte apart (shipcust_desc.h)
RecustomizeShipDonePacketClass::RecustomizeShipDonePacketClass(int unknown16C, const ShipCustomizationDesc &desc) :	// NAME 1 neutral [unknown16C 1, desc 2]
	Unknown16C(unknown16C)
{
	Desc = desc;
}

PacketClass *RecustomizeShipDonePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(130, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Desc);
	raw->Add_Data(Unknown16C);
	return(raw);
}

int RecustomizeShipDonePacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Desc).Get_Encoded_Size() + 4);
}

int RecustomizeShipDonePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Recustomize Ship Done"));
}

RecustomizeAvatarStartPacketClass::RecustomizeAvatarStartPacketClass(PacketClass *raw) :
	Unknown48(0)
{
	raw->Get_Data(&Cost);
	raw->Get_Data(&Unknown48);
}

RecustomizeAvatarStartPacketClass::~RecustomizeAvatarStartPacketClass()
{
}

RecustomizeAvatarStartPacketClass::RecustomizeAvatarStartPacketClass(int unknown48, const RecustomizationCostClass &cost) :
	Unknown48(unknown48)
{
	Cost = cost;
}

PacketClass *RecustomizeAvatarStartPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(131, Get_Data_Size());
	raw->Add_Data(Cost);
	raw->Add_Data(Unknown48);
	return(raw);
}

int RecustomizeAvatarStartPacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Cost).Get_Encoded_Size() + 4);
}

int RecustomizeAvatarStartPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Recustomize Avatar Start"));
}

RecustomizeAvatarDonePacketClass::RecustomizeAvatarDonePacketClass(PacketClass *raw) :
	Unknown118(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Desc);
	raw->Get_Data(&Unknown118);
}

RecustomizeAvatarDonePacketClass::RecustomizeAvatarDonePacketClass(int unknown118, const AvatarDescriptionClass &desc) :
	Unknown118(unknown118)
{
	Desc = desc;
}

PacketClass *RecustomizeAvatarDonePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(132, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Desc);
	raw->Add_Data(Unknown118);
	return(raw);
}

int RecustomizeAvatarDonePacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Desc).Get_Encoded_Size() + 4);
}

int RecustomizeAvatarDonePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Recustomize Avatar Done"));
}

RecustomizeAvatarUpdatePacketClass::RecustomizeAvatarUpdatePacketClass(PacketClass *raw) :
	Unknown118(0)
{
	raw->Get_Data((Unknown_PacketDataClass *)&Desc);
	raw->Get_Data(&Unknown118);
}

RecustomizeAvatarUpdatePacketClass::RecustomizeAvatarUpdatePacketClass(int unknown118, const AvatarDescriptionClass &desc) :
	Unknown118(unknown118)
{
	Desc = desc;
}

PacketClass *RecustomizeAvatarUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(133, Get_Data_Size());
	raw->Add_Data((Unknown_PacketDataClass &)Desc);
	raw->Add_Data(Unknown118);
	return(raw);
}

int RecustomizeAvatarUpdatePacketClass::Get_Data_Size()
{
	return(((Unknown_PacketDataClass &)Desc).Get_Encoded_Size() + 4);
}

int RecustomizeAvatarUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Recustomize Avatar Update"));
}


/*
**	Reconstruction notes (pkrecustomize.cpp)
**
**	* Client 0x89FB50-0x8A14D0 (0x89FB20 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x8A14D0): RECUSTOMIZE_SHIP_START 129, RECUSTOMIZE_SHIP_DONE 130, RECUSTOMIZE_AVATAR_START 131,
**	  RECUSTOMIZE_AVATAR_DONE 132 and RECUSTOMIZE_AVATAR_UPDATE 133 in that order. 129-133 written by hand
**	  (builder P7, 2026-10-27): 129 over a ShipCustomizationDesc and the 12-int cost object, 130 over a
**	  ShipCustomizationDesc, 131 over recustomization_cost.cpp's wire object, 132 / 133 over an
**	  AvatarDescriptionClass.
**	* The file name is provisional (no assert names it).
*/
