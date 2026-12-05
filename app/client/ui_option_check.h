// Earth & Beyond client (reconstruction): app\client\ui_option_check.h, the options' check pages (the model 'opt03a'
// with 'fa_opt03a-chat.ini' or 'fa_opt03a-camera.ini'; the tooltips' section 'UI_OPTION_CHECK'). No string names the
// file: ui_option_check.cpp and this header are provisional names (NAME 1, D137), after ui_option_channel.cpp (OP1).
#ifndef UI_OPTION_CHECK_H  // NAME 1 [ui_option_check.h]: provisional header name
#define UI_OPTION_CHECK_H

#include "ui_chat_panel_base.h"

class CheckGadgetClass;	// ui_manu.cpp's check button (0x7E8030: checked or not; +0x64)

// The check pages (0xE4 bytes, tables 0xAF428C / 0xAF4280 / 0xAF4274): the chat messages (page 0) or the cameras (page 1)
class OptionCheckInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionCheckClass: 6 of 8 slots land, chance 3.4e-16 (FS 2026-12-04)
{
public:
	OptionCheckInterface(SpaceClientClass *client, int page, bool mode);	// 0x5C9910 (deleting 0x5C9990)  // NAME 3 agree qwen+sonnet [client 1 neutral, page 1 neutral, mode 1 neutral]: what it does with them
	virtual ~OptionCheckInterface();						// 0x5C99C0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5C9A50 ('opt03a': the buttons 'exit', 'ok', 'cancel', the 12 checks, Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5C9C00 (the checks from the options, then the base's, when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5C9CE0 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x5C9D00 (1 exit; 2 ok: 0x5C9F20; 3 cancel; 5-16 the checks)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5C9E40(bool on);						// 0x5C9E40 (every gadget's slot +0x40; nothing calls it)  // NAME 1 [on]: GadgetClass's
	void Unknown_5C9EB0();								// 0x5C9EB0 (the checks from the options; inlined into 0x5C9C00)  // NAME 1 neutral
	void Unknown_5C9F20();								// 0x5C9F20 (the checks into the options, saved; page 0: the chat panel's 0x5689D0)  // NAME 1 neutral

	int Page;											// +0xA0 (the constructor's; 0 chat, 1 camera: the ini, the texts and the options)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool Mode;											// +0xA4 (the constructor's; false: ok and cancel go back to the chat panel's page 1)  // NAME 1: neutral (D10)
	GadgetClass *Buttons[3];							// +0xA8 'exit', 'ok', 'cancel'  // NAME 3 agree qwen+sonnet: what they are
	CheckGadgetClass *CheckButtons[12];					// +0xB4 'check00'-'check11', one per option  // NAME 3 agree qwen+sonnet; was Checks: what they are
};

#endif // UI_OPTION_CHECK_H
