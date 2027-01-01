// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (no assert or __FILE__ names it): the characters the Character and
**	Starship Creator shares with the client, kept as files in a folder under the common
**	application data ('Westwood Studios\Earth and Beyond\Character and Starship Creator'), and the
**	serialisable name stored with them. Client 0x78CEE0-0x78E190, the unattributed run between
**	avatar.cpp and nlp.cpp (docs/kernel-map-step9.md 5). Moved here from tsk_login.h (D90 9b).
**	D69: the constructor reads the registry and creates folders; never run against the real system.
*/


#if defined(_MSC_VER)
#pragma once
#endif

#ifndef AVATAR_FILE_H  // NAME 2 d24 [avatar_file.h]: by convention from its class AvatarFileClass (thunk order) and its place in retail's object order (between avatar and nlp)
#define AVATAR_FILE_H

#include "..\packets\packet_data.h"
#include "..\shared\auxdata\unknown_aeadc8.h"
#include "wwstring.h"

class CharacterInfoClass;
class AvatarDescriptionClass;
class ShipCustomizationDesc;

// The serialisable name (vtable 0xB04160: Write 0x78E0E0 writes its 0x80 bytes; 0x84 bytes)
class LoginNameDataClass : public Unknown_PacketDataClass	// NAME 1: neutral (D10)
{
public:
	LoginNameDataClass() { Name[0] = 0; }
	virtual bool Write(LinearBuffer *buffer);		// +0x00 0x78E0E0
	virtual bool Read(LinearBuffer *buffer);		// +0x04 0x78E110
	virtual int Get_Encoded_Size();								// +0x08 0x78E140	// NAME 5 thunk probable; was Get_Size: override of the slot the rows name (0x411CCA)
	void Set_Name(const char *name);					// 0x78E0A0 (no caller)  // NAME 2: what it does

	char Name[0x80];									// +0x04 NAME 1: 0x80 bytes on the wire
};

// What 0x7683F0 and 0x768CB0 make on the stack (its destructor is StringClass's, 0x7689C0)
class AvatarFileClass  // NAME 5 thunk confirmed
{
public:
	AvatarFileClass();							// 0x78CEE0: the folder, made if needed
	void Load_Avatar(int slot, CharacterInfoClass *character, AvatarDescriptionClass *avatar, ShipCustomizationDesc *ship, LoginNameDataClass *name);	// 0x78D480: reads 'Avatar<slot>.dat'  // NAME 3 agree qwen+sonnet [avatar 1 neutral, ship 1 neutral, slot 2, character 2, name 2]; was Unknown_78D480: their classes
	void Save_Avatar(int slot, AvatarDescriptionClass *avatar, ShipCustomizationDesc *ship, LoginNameDataClass *name);	// 0x78D8A0 (no caller): writes 'Avatar<slot>.dat'	// NAME 3 agree qwen+sonnet [slot 2, avatar 2, ship 2, name 2]; was Unknown_78D8A0
	void Delete_Avatar(int slot);						// 0x78DAF0 (Unknown_50 passes the selected slot): deletes the slot's file when it checks	// NAME 3 agree qwen+sonnet; was Unknown_78DAF0

	bool Get_File_Name(int slot, StringClass &name);		// 0x78DE40 (no caller): 'Avatar<slot + 1>.dat' in the folder  // NAME 3 agree qwen+sonnet: what it does

	StringClass Folder;									// +0x00 NAME 2: the folder, with its '\'
};

int __stdcall Unknown_78D450(const unsigned char *data, unsigned int size);	// 0x78D450 (no caller): a byte sum  // NAME 1 [Unknown_78D450]: neutral (D10)
int Make_Folder(const char *path);						// 0x78E060 (inlined in the constructor; no caller)  // NAME 2: what it does

#endif
