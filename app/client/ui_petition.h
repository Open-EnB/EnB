// Earth & Beyond client (reconstruction): app\client\ui_petition.h, the petition window (its model 'hsi01a',
// 'fa_hsi01a.ini'; the tooltips' section 'UI_PETITION'). No string names the file: ui_petition.cpp and this header are
// provisional names (NAME 1, D137), after the window's tooltips' section and its place before ui_petition_avatar_pip.cpp.
#ifndef UI_PETITION_H  // NAME 1 [ui_petition.h]: provisional header name
#define UI_PETITION_H

#include "ui_petition_avatar_pip.h"

// The petition window (0xCC bytes, tables 0xAF4E14 / 0xAF4E08 / 0xAF4DFC): the GM avatar's picture-in-picture and
// seven buttons (1 exit, 2 knowledge base, 3 bug, 4 billing, 5 gameplay, 6 stuck, 7 player); 2-4 open a pop-up browser,
// 5 / 6 the stuck page, 7 the players window, each kept in Page until it closes. The chat panel makes it (0x569A00).
class PetitionInterface : public PetitionAvatarPIPInterface  // NAME 5 thunk confirmed; was UIPetitionClass: 6 of 6 slots land, chance 5e-15 (FS 2026-12-04)
{
public:
	PetitionInterface(SpaceClientClass *client);					// 0x5D33B0 (deleting 0x5D3420)  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~PetitionInterface();							// 0x5D3450  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D34F0 ('hsi01a': the buttons, their colours, the back gadget at 'frame04', the PIP)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Update_Render();							// +0x60 0x5D3710 (the page checked, then the PIP's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// +0x64 0x5D3800 (the page checked)  // NAME 5 thunk confirmed; was Unknown_64
	virtual bool Process_Input(int key);					// +0x68 0x5D38F0 (1 exit, 2-4 a pop-up browser, 5 / 6 the stuck page, 7 the players window)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D36D0 (InterfaceMemberClass's, then the page's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5D3F80();								// 0x5D3F80 (a closed page released, the buttons reset; inlined into 0x5D3710 / 0x5D3800)  // NAME 1 neutral
	void Unknown_5D4070(int key);						// 0x5D4070 (buttons 2-7 on but key's; inlined into 0x5D38F0)  // NAME 3 agree qwen+sonnet [key]: Unknown_68's
	void Unknown_5D40B0();								// 0x5D40B0 (buttons 2-7 on, button 5's tooltip 'GAMEPLAY'; inlined into 0x5D3F80)  // NAME 1 neutral

	RefCountPtr<ChatPanelUIBase> Page;					// +0xA8 (the window a button opened; released when its Closed is set)  // NAME 2: what it holds
	GadgetClass *Buttons[8];							// +0xAC (by id; [0] unused)  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_PETITION_H
