// Earth & Beyond client (reconstruction): app\client\ui_petition_player.h, the petition's players window (its model
// 'hsi04a', 'fa_hsi04a.ini'; the tooltips' section 'UI_PETITION_PLAYER'). No string names the file:
// ui_petition_player.cpp and this header are provisional names (NAME 1, D137), after the tooltips' section and the link order.
#ifndef UI_PETITION_PLAYER_H  // NAME 1 [ui_petition_player.h]: provisional header name
#define UI_PETITION_PLAYER_H

#include "ui_petition_avatar_pip.h"

class PetitionPlayerEntryInterface;

// The players window (0xC8 bytes, tables 0xAF5248 / 0xAF523C / 0xAF5230): the GM avatar's picture-in-picture and six
// buttons (1 exit, 2 bad name, 3 chat harassment, 4 game harassment, 5 spam, 6 cheating); 2-6 open the players page
// (ui_petition_player_entry.cpp, type 3-7) and keep it in Page until it closes. ui_petition.cpp's button 7 makes it.
class PetitionPlayerInterface : public PetitionAvatarPIPInterface  // NAME 5 thunk confirmed; was UIPetitionPlayerClass: 8 of 8 slots land, chance 5.8e-21 (FS 2026-12-04)
{
public:
	PetitionPlayerInterface(SpaceClientClass *client);				// 0x5D5740 (deleting 0x5D57B0)  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~PetitionPlayerInterface();					// 0x5D57E0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D5880 ('hsi04a': the buttons, the back gadget at 'frame04', the PIP)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D5A50 (the base's)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D5A70 (the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D5A90 (a closed page released, then the PIP's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// +0x64 0x5D5B50 (empty)  // NAME 5 thunk confirmed; was Unknown_64
	virtual bool Process_Input(int key);					// +0x68 0x5D5B70 (1 exit, 2-6 the players page)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D5EC0 (InterfaceMemberClass's, then the page's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5D5F00(int key);						// 0x5D5F00 (buttons 2-6 on but key's; inlined into 0x5D5B70)  // NAME 3 agree qwen+sonnet [key]: Unknown_68's
	void Unknown_5D5F40();								// 0x5D5F40 (buttons 2-6 on; inlined into 0x5D5A90)  // NAME 1 neutral

	RefCountPtr<PetitionPlayerEntryInterface> Page;		// +0xA8 (the page a button opened; released when its Closed is set; its own instance: Create_NEW 0x5D5F70 and the temporary's ~RefCountPtr 0x5D5FA0, not ChatPanelUIBase's 0x56CCE0)  // NAME 2: what it holds
	GadgetClass *Buttons[7];							// +0xAC (by id; [0] unused)  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_PETITION_PLAYER_H
