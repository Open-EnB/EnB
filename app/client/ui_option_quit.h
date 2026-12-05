// Earth & Beyond client (reconstruction): app\client\ui_option_quit.h, the options' quit page (its model 'opt02a',
// 'fa_opt02a.ini'; the tooltips' section 'UI_OPTION_QUIT'). No string names the file: ui_option_quit.cpp and this
// header are provisional names (NAME 1, D137: P-M1-2), after ui_option_main.cpp in the client (CP1).
#ifndef UI_OPTION_QUIT_H  // NAME 1 [ui_option_quit.h]: provisional header name
#define UI_OPTION_QUIT_H

#include "ui_chat_panel_base.h"

// The quit page (0xB8 bytes, tables 0xAF4814 / 0xAF4808 / 0xAF47FC): the chat panel's request 2
class OptionQuitInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionQuitClass: 8 of 9 slots land, chance 7.7e-19 (FS 2026-12-04)
{
public:
	OptionQuitInterface(SpaceClientClass *client, bool mode);		// 0x5CE700 (deleting 0x5CE770)  // NAME 3 agree qwen+sonnet [client 1 neutral, mode 1 neutral]: what it does with them
	virtual ~OptionQuitInterface();						// 0x5CE7A0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5CE830 ('opt02a': the five buttons, the texts; Escape_Text, Q, C, L)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5CE9C0 (the base's, then 0x5CECB0, when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5CEAE0 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x5CEB00 (1 exit; 2 cancel: the chat panel's page 1 unless Mode; 3-5 the options saved and SpaceClientClass's 0x74BB50: desktop, character select, login)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5CEC30 (InterfaceMemberClass's and 0x5CECB0 when the view changes)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5CEC70(bool on);						// 0x5CEC70 (every button's slot +0x40; nothing calls it)  // NAME 1 [on]: GadgetClass's
	void Update_Note_Visibility();								// 0x5CECB0 (the text 'Note_opt02a' hidden by SpaceClientClass's 0x744B60; inlined into 0x5CE9C0)	// NAME 3 agree qwen+sonnet; was Unknown_5CECB0

	GadgetClass *Buttons[5];							// +0xA0 'exit', 'bttn03' (cancel), 'bttn00' (quit), 'bttn01', 'bttn02'  // NAME 3 agree qwen+sonnet: what they are
	bool Mode;											// +0xB4 (the constructor's; false: cancel goes back to the chat panel's page 1)  // NAME 3 agree qwen+sonnet: neutral (D10)
};

#endif // UI_OPTION_QUIT_H
