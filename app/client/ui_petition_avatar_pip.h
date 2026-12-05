// Earth & Beyond client (reconstruction): app\client\ui_petition_avatar_pip.h, the petition windows' base with the
// GM avatar's picture-in-picture (an avatar 'Megan' over the model's 'Avatar' viewport). The client's asserts name the
// file (e:\build\beta\G\app\Client\ui_petition_avatar_pip.cpp); this header's name follows it (NAME 1, provisional).
#ifndef UI_PETITION_AVATAR_PIP_H  // NAME 1 [ui_petition_avatar_pip.h]: provisional header name for ui_petition_avatar_pip.cpp
#define UI_PETITION_AVATAR_PIP_H

#include "ui_chat_panel_base.h"

class AvatarPipClass;
class AvatarClass;

// The window (0xA8 bytes, tables 0xAF4F74 / 0xAF4F68 / 0xAF4F5C; no slots of its own): ChatPanelUIBase with an
// avatar drawn in a picture-in-picture over the model's 'Avatar' viewport. ui_petition.cpp's window (constructor
// 0x5D33B0) and ui_petition_player.cpp's (0x5D5740) derive from it.
class PetitionAvatarPIPInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIPetitionAvatarPipClass: 8 of 8 slots land, chance 5.0e-18 over 27,000,000 (x42 2.1e-16) (NS2 2026-12-04)
{
public:
	PetitionAvatarPIPInterface(SpaceClientClass *client);			// 0x5D4150 (deleting 0x5D41A0)  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~PetitionAvatarPIPInterface();				// 0x5D41D0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D4310 (FAIL_IF '!Interface_Mesh()', G_ASSERT 'avatar_vp': the avatar 'Megan' and its PIP over 'Avatar')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D45D0 (the base's, then the PIP shows the avatar)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D42E0 (InterfaceMemberClass's, then the PIP's model off)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D4660 (the PIP shows the avatar)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses

	RefCountPtr<AvatarClass> Avatar;		// +0xA0 (the avatar 'Megan' Unknown_54 makes)  // NAME 3 agree qwen+sonnet: what it holds
	AvatarPipClass *Pip;								// +0xA4 (its picture-in-picture over the model's 'Avatar')  // NAME 2: what it holds
};

#endif // UI_PETITION_AVATAR_PIP_H
