// Earth & Beyond client (reconstruction): app\client\ui_talkt_space.cpp (the client's __FILE__ 0xB8BDFC). Notes at the end.
#include <string>
#include "ui_talkt_space.h"
#include "avatar_pip.h"
#include "avatar.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// The client at InterfaceClass +0x40, as ui_chat_panel.cpp declares it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};

// 0x64F310
SpaceTalkTreeInterface::SpaceTalkTreeInterface(SpaceClientClass *client) :
	TalkTreeInterface(client, 0),
	AvatarPIP(NULL)
{
}

// 0x64F390
SpaceTalkTreeInterface::~SpaceTalkTreeInterface()
{
	delete AvatarPIP;
	AvatarPIP = NULL;
}



































































// 0x64F430
void SpaceTalkTreeInterface::Unknown_54()
{
	TalkTreeInterface::Unknown_54();
	FAIL_IF(AvatarPIP) return;
	AvatarPIP = new AvatarPipClass;
}

// 0x64F4F0
void SpaceTalkTreeInterface::Deactivate()
{
	TalkTreeInterface::Deactivate();
	AvatarPIP->Unknown_7E4350();
}

// 0x64F520
void SpaceTalkTreeInterface::Process_Packet(TalkTreePacketClass *packet)
{
	if (!Active) {
		AvatarPIP->Initialize(Client->As_Space_Client(), Create_NEW(InterfaceMesh->Get_Sub_Object_By_Name("PICTURE")), 0);
	}
	TalkTreeInterface::Process_Packet(packet);
}

// 0x64F600
void SpaceTalkTreeInterface::Unknown_60()
{
	TalkTreeInterface::Unknown_60();
	if (Active) {
		Update_Avatar();
	}
}

// 0x64F630: the NPC's picture and full name (0x64CF90 returns the name, or NULL)
void SpaceTalkTreeInterface::Update_Avatar()
{
	const char *name = Unknown_64CF90();	// NAME 3 agree qwen+sonnet: what 0x7E3A20 takes
	if (AvatarPIP->Update_Avatar(name, 0, NULL)) {
		RefCountPtr<AvatarClass> &avatar = AvatarPIP->Avatar;	// NAME 3 agree qwen+sonnet: the PIP's +0x2C avatar
		std::string full_name;	// NAME 3 agree qwen+sonnet: what Get_Full_Name fills
		avatar->Desc.Get_Full_Name(full_name);
		Set_NPC_Name(full_name);
	}
	if (name) {
		Unknown_64CFF0();
	}
}

/*
** Reconstruction notes. Placement: 0x64F430's FAIL_IF names this file (__FILE__ 0xB8BDFC, 'AvatarPIP', line 102).
** Object: 0x64F310 (constructor, table 0xAF8CA0) to the <string> initialiser at 0x64F740; adjustor thunks 0x64F770 and
** 0x64F780 for the slot 0x64F360 follow. 0x64F4F0, 0x64F520, 0x64F600 are this table's slots +0x5C, +0x90, +0x60
** (base table 0xAF8B4C: 0x64C8D0, 0x64CC90, 0x64D770); the next object starts at 0x64F790.
*/
