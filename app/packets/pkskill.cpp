// Earth & Beyond client (reconstruction): app\packets\pkskill.cpp. Notes at the end of the file.
#include "pkskill.h"
#include <stdio.h>


SkillPacketClass::SkillPacketClass(int game_id, int action, int skill_index) : GameID(game_id), Action(action), SkillIndex(skill_index)
{
}

SkillPacketClass::SkillPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Action, sizeof(Action));
	raw->Get_Data(&SkillIndex, sizeof(SkillIndex));
}

PacketClass *SkillPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(87, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Action, sizeof(Action));
	raw->Add_Data(&SkillIndex, sizeof(SkillIndex));
	return(raw);
}

int SkillPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Action) + sizeof(SkillIndex));
}

int SkillPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Skill {GameID=%d Action=%d, SkillIndex=%d}", GameID, Action, SkillIndex));
}

SkillAbilityPacketClass::SkillAbilityPacketClass(int game_id, int action, int ability_index) : GameID(game_id), Action(action), AbilityIndex(ability_index)
{
}

SkillAbilityPacketClass::SkillAbilityPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Action, sizeof(Action));
	raw->Get_Data(&AbilityIndex, sizeof(AbilityIndex));
}

PacketClass *SkillAbilityPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(88, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Action, sizeof(Action));
	raw->Add_Data(&AbilityIndex, sizeof(AbilityIndex));
	return(raw);
}

int SkillAbilityPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Action) + sizeof(AbilityIndex));
}

int SkillAbilityPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Skill {GameID=%d Action=%d, AbilityIndex=%d}", GameID, Action, AbilityIndex));
}


/*
**	Reconstruction notes (pkskill.cpp)
**
**	* Client 0x8A49F0-0x8A4EF0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
