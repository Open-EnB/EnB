// Earth & Beyond client (reconstruction): app\packets\pkglobalavatarlist.cpp. Notes at the end of the file.
#include "pkglobalavatarlist.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
GlobalAvatarListPacketClass::GlobalAvatarListPacketClass(CharacterInfoClass *characters, AvatarDescriptionClass *avatars, const std::list<GalaxyInfoClass> *galaxies)	// NAME 2 builder
{
	if (characters == NULL) {
		characters = new CharacterInfoClass[5];
	}
	Characters = characters;
	if (avatars == NULL) {
		avatars = new AvatarDescriptionClass[5];
	}
	Avatars = avatars;
	if (galaxies != NULL) {
		Galaxies = *galaxies;
	}
}

GlobalAvatarListPacketClass::GlobalAvatarListPacketClass(PacketClass *raw)
{
	Characters = new CharacterInfoClass[5];
	Avatars = new AvatarDescriptionClass[5];
	for (int i = 0; i < 5; i++) {
		raw->Get_Data(&Characters[i]);
		raw->Get_Data(&Avatars[i]);
	}
	int count = 0;
	raw->Get_Data(&count);
	GalaxyInfoClass galaxy;	// NAME 1 neutral
	for (int j = 0; j < count; j++) {
		raw->Get_Data(&galaxy);
		Galaxies.push_back(galaxy);
	}
}

GlobalAvatarListPacketClass::~GlobalAvatarListPacketClass()
{
	delete [] Characters;
	delete [] Avatars;
}

PacketClass *GlobalAvatarListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(112, Get_Data_Size());
	for (int i = 0; i < 5; i++) {
		raw->Add_Data(Characters[i]);
		raw->Add_Data(Avatars[i]);
	}
	int count = Galaxies.size();
	raw->Add_Data(count);
	for (std::list<GalaxyInfoClass>::iterator it = Galaxies.begin(); it != Galaxies.end(); it++) {	// NAME 1 neutral
		raw->Add_Data(*it);
	}
	return(raw);
}

int GlobalAvatarListPacketClass::Get_Data_Size()
{
	int size = 0;
	for (int i = 0; i < 5; i++) {
		size += ((Unknown_PacketDataClass &)Characters[i]).Get_Encoded_Size();
		size += ((Unknown_PacketDataClass &)Avatars[i]).Get_Encoded_Size();
	}
	size += sizeof(int);
	for (std::list<GalaxyInfoClass>::iterator it = Galaxies.begin(); it != Galaxies.end(); it++) {	// NAME 1 neutral
		size += ((Unknown_PacketDataClass &)*it).Get_Encoded_Size();
	}
	return(size);
}

int GlobalAvatarListPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Avatar List"));
}


/*
**	Reconstruction notes (pkglobalavatarlist.cpp)
**
**	* Client 0x8629A0-0x8633D0 (each object ends with <string>'s guarded static 0xC416FC): GLOBAL_AVATAR_LIST
**	  112, written by hand (builder P9, 2026-10-27): the five character slots and five avatar descriptions
**	  (new[]'d arrays, deleted by the declared destructor) and the galaxies, a count then each one raw.
**	  The object also holds the two arrays' vector deleting destructors (0x862C90, 0x862D10) and
**	  GalaxyInfoClass's implicit copy (0x863360). Process_Packet is tsk_login.cpp's (0x76B520).
**	* The file name is provisional (no assert names it).
*/
