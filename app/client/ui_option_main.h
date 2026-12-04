// Earth & Beyond client (reconstruction): app\client\ui_option_main.h, the options' main page (its model 'opt01a',
// 'fa_opt01a.ini'; the tooltips' section 'UI_OPTION_MAIN'). No string names the file: ui_option_main.cpp and this
// header are provisional names (NAME 1, D137: P-M1-2), after ui_option_font.cpp in the client (CP1).
#ifndef UI_OPTION_MAIN_H  // NAME 1 [ui_option_main.h]: provisional header name
#define UI_OPTION_MAIN_H

#include "ui_chat_panel_base.h"

// The main page (0xC0 bytes, tables 0xAF46B4 / 0xAF46A8 / 0xAF469C): the chat panel's request 1 (the HUD's options button)
class OptionMainInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionMainClass: 8 of 8 slots land, chance 9.2e-20 (FS 2026-12-04)
{
public:
	OptionMainInterface(SpaceClientClass *client);					// 0x5CE240 (deleting 0x5CE290)  // NAME 3 agree qwen+sonnet [client 2]
	virtual ~OptionMainInterface();						// 0x5CE2C0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5CE350 ('opt01a': the buttons 'exit', 'bttn00'-'bttn06', the texts, Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5CE460 (the base's when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5CE480 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int button_id);					// +0x68 0x5CE4A0 (1 exit: the options saved; 2-8 the chat panel's pages 4, 8, 7, 5, 6, 11, 12)  // NAME 2 d24 [button_id 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5CE670(bool on);						// 0x5CE670 (every button's slot +0x40; nothing calls it)  // NAME 1 [on]: GadgetClass's

	GadgetClass *Buttons[8];							// +0xA0 'exit', then the pages: camera, control, interface, graphics, sound, credits, fonts  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_OPTION_MAIN_H
