// Earth & Beyond client (reconstruction): app\packets\pkinitrenderstate.cpp. Notes at the end of the file.
#include "pkinitrenderstate.h"
#include <stdio.h>

InitRenderStatePacketClass::InitRenderStatePacketClass(int game_id, int render_state_id, int link_id) : GameID(game_id), RenderStateID(render_state_id), LinkID(link_id)
{
	Channel = Get_Object_Channel(game_id, -1);
}

InitRenderStatePacketClass::InitRenderStatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&RenderStateID, sizeof(RenderStateID));
	raw->Get_Data(&LinkID, sizeof(LinkID));
}

PacketClass *InitRenderStatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(47, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&RenderStateID, sizeof(RenderStateID));
	raw->Add_Data(&LinkID, sizeof(LinkID));
	return(raw);
}

int InitRenderStatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(RenderStateID) + sizeof(LinkID));
}

int InitRenderStatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d RenderStateID=%u, LinkID=%u}", "Initialize_Render_State", GameID, RenderStateID, LinkID));
}

ActivateRenderStatePacketClass::ActivateRenderStatePacketClass(int game_id, int render_state_id) : GameID(game_id), RenderStateID(render_state_id)
{
	Unknown14 = Get_Object_Channel(game_id, -1);
}

ActivateRenderStatePacketClass::ActivateRenderStatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&RenderStateID, sizeof(RenderStateID));
}

PacketClass *ActivateRenderStatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(48, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&RenderStateID, sizeof(RenderStateID));
	return(raw);
}

int ActivateRenderStatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(RenderStateID));
}

int ActivateRenderStatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d RenderStateID=%u}", "Activate_Render_State", GameID, RenderStateID));
}

ActivateNextRenderStateOncePacketClass::ActivateNextRenderStateOncePacketClass(int game_id, int render_state_id) : GameID(game_id), RenderStateID(render_state_id)
{
	Unknown14 = Get_Object_Channel(game_id, -1);
}

ActivateNextRenderStateOncePacketClass::ActivateNextRenderStateOncePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&RenderStateID, sizeof(RenderStateID));
}

PacketClass *ActivateNextRenderStateOncePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(49, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&RenderStateID, sizeof(RenderStateID));
	return(raw);
}

int ActivateNextRenderStateOncePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(RenderStateID));
}

int ActivateNextRenderStateOncePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d RenderStateID=%u}", "Activate_Next_Render_State_Once", GameID, RenderStateID));
}

DeactivateRenderStatePacketClass::DeactivateRenderStatePacketClass(int game_id, int render_state_id) : GameID(game_id), RenderStateID(render_state_id)
{
	Unknown14 = Get_Object_Channel(game_id, -1);
}

DeactivateRenderStatePacketClass::DeactivateRenderStatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&RenderStateID, sizeof(RenderStateID));
}

PacketClass *DeactivateRenderStatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(50, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&RenderStateID, sizeof(RenderStateID));
	return(raw);
}

int DeactivateRenderStatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(RenderStateID));
}

int DeactivateRenderStatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d RenderStateID=%u}", "Deactivate_Render_State", GameID, RenderStateID));
}


/*
**	Reconstruction notes (pkinitrenderstate.cpp)
**
**	* Client 0x8A1950-0x8A2500 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
