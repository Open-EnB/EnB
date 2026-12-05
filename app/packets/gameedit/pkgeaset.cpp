// Earth & Beyond client (reconstruction): app\packets\gameedit\pkgeaset.cpp. Notes at the end of the file.
#include "pkgeaset.h"
#include "..\..\shared\g_assert.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

GameEditorAssetMappingPacketClass::GameEditorAssetMappingPacketClass(const char *mappings)
{
	Data = nstrdup(mappings);




	G_ASSERT(Data);
	Size = strlen(Data) + 1;
}

GameEditorAssetMappingPacketClass::GameEditorAssetMappingPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Size, sizeof(Size));
	Data = new char[Size];

	G_ASSERT(Data);
	raw->Get_Data(Data, Size);
}

GameEditorAssetMappingPacketClass::~GameEditorAssetMappingPacketClass()
{
	if (Data != NULL) {
		delete [] Data;
		Data = NULL;
	}
}

PacketClass *GameEditorAssetMappingPacketClass::Encode()
{
	PacketClass *packet = new PacketClass(30020, Get_Data_Size());



	G_ASSERT(packet);
	packet->Add_Data(&Size, sizeof(Size));
	packet->Add_Data(Data, Size);
	return(packet);
}

int GameEditorAssetMappingPacketClass::Get_Data_Size()
{
	return(Size + sizeof(Size));
}

int GameEditorAssetMappingPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {mappings...}", "GameEditorAssetMapping"));
}

bool GameEditorAssetMappingPacketClass::Process_Packet(void *)
{
	return(true);
}


/*
**	Reconstruction notes (pkgeaset.cpp)
**
**	* The client's app\Packets\gameedit\pkgeaset.cpp (its asserts' __FILE__), 0x85DAA0-0x85DE00 (0x85DA70 is
**	  the previous object's guarded static, 0xC416FC; this one's is 0x85DE00): the send-only game-editor
**	  packet 30020 (not in the packet switch: its Process_Packet returns true here), written by hand
**	  (builder P5, 2026-10-27): G_ASSERT(Data) on lines 15 and 24, Build's G_ASSERT(packet) on line 42.
*/
