// Earth & Beyond client (reconstruction): app\packets\pkemote.cpp. Notes at the end of the file.
#include "pkemote.h"
#include <stdio.h>











TriggerEmotePacketClass::TriggerEmotePacketClass(int game_id, int emote) :
	GameID(game_id),
	Emote(emote)
{
}

TriggerEmotePacketClass::TriggerEmotePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID);
	raw->Get_Data(&Emote, sizeof(Emote));
}

PacketClass *TriggerEmotePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(161, Get_Data_Size());
	raw->Add_Data(GameID);
	raw->Add_Data(&Emote, sizeof(Emote));
	return(raw);
}

int TriggerEmotePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Emote));
}

int TriggerEmotePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char *emote = EmoteNames[Emote];
	return(sprintf(buffer, "%s {GameID=%d Emote=%s}", "TriggerEmote", GameID, emote));
}

NotifyEmotePacketClass::NotifyEmotePacketClass(int game_id, int emote) :
	GameID(game_id),
	Emote(emote),
	Channel(-1)
{
	Channel = Get_Object_Channel(game_id, -1);
}

NotifyEmotePacketClass::NotifyEmotePacketClass(PacketClass *raw) :
	Channel(-1)
{
	raw->Get_Data(&GameID);
	raw->Get_Data(&Emote, sizeof(Emote));
}

PacketClass *NotifyEmotePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(162, Get_Data_Size());
	raw->Add_Data(GameID);
	raw->Add_Data(&Emote, sizeof(Emote));
	return(raw);
}

int NotifyEmotePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Emote));
}

int NotifyEmotePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char *emote = EmoteNames[Emote];
	return(sprintf(buffer, "%s {GameID=%d Emote=%s}", "NotifyEmote", GameID, emote));
}


/*
**	Reconstruction notes (pkemote.cpp)
**
**	* Client 0x886000-0x886550 (0x885FD0 is the previous object's guarded static, 0xC416FC; this one's
**	  is 0x886550): TRIGGER_EMOTE 161 and NOTIFY_EMOTE 162, written by hand (builder P4, 2026-10-26).
**	  Their implicit destructors are copies (0x747F80) or this object's (0x886360).
**	* The file name is provisional (no assert names it).
**	* Print reads EmoteNames 0xBB4450, this object's copy of the header's static table (binary.md 5.10:
**	  retail holds 9 copies of the names and the sounds, one per includer of pkemote.h).
*/
char Unknown_BF4174[512];  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBF4174 in pkemote.obj's .bss slot 0xBF4174-0xBF43DC (S 512). PLACEMENT: provisional (D137): any of the packet objects from pkemote to pkuseinventory could own it: none of them has .bss of ours
