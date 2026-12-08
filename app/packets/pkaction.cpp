// Earth & Beyond client (reconstruction): app\packets\pkaction.cpp. Notes at the end of the file.
#include "pkaction.h"
#include <stdio.h>

ActionPacketClass::ActionPacketClass(int game_id, char action, int unknown14, int unknown18) :
	GameID(game_id),
	Action(action),
	Unknown14(unknown14),
	Unknown18(unknown18)
{
}

ActionPacketClass::ActionPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Action, sizeof(Action));
	raw->Get_Data(&Unknown14, sizeof(Unknown14));
	raw->Get_Data(&Unknown18, sizeof(Unknown18));
}

PacketClass *ActionPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(44, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Action, sizeof(Action));
	raw->Add_Data(&Unknown14, sizeof(Unknown14));
	raw->Add_Data(&Unknown18, sizeof(Unknown18));
	return(raw);
}

int ActionPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Action) + sizeof(Unknown14) + sizeof(Unknown18));
}

int ActionPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Action=%d Target %d OptionalVar %d}", "Action", GameID, Action, Unknown14, Unknown18));
}

ActionStringPacketClass::ActionStringPacketClass(int game_id, char action, const char *target, int optional_var) :  // NAME 2 builder [game_id 2, action 2, target 2, optional_var 2]
	GameID(game_id),
	Action(action),
	Target(target),
	OptionalVar(optional_var)
{
}

ActionStringPacketClass::ActionStringPacketClass(PacketClass *raw)  // NAME 2 builder [raw 1]
{
	raw->Get_Data(&GameID);
	raw->Get_Data(&Action);
	raw->Get_Data(&Target);
	raw->Get_Data(&OptionalVar);
}

PacketClass *ActionStringPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(45, Get_Data_Size());
	raw->Add_Data(GameID);
	raw->Add_Data(Action);
	raw->Add_Data(Target);
	raw->Add_Data(OptionalVar);
	return(raw);
}

int ActionStringPacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(PacketClass::Get_Size(Target) + sizeof(GameID) + sizeof(Action) + sizeof(OptionalVar));
}

int ActionStringPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Action=%d Target %s OptionalVar %d}", "Action", GameID, Action, Target, OptionalVar));
}


/*
**	Reconstruction notes (pkaction.cpp)
**
**	* Client 0x876360-0x8769F0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* Opcode 45 (ACTION2, ActionStringPacketClass, declared in pkaction.h) is rebuilt here with opcode 44's class.
*/
