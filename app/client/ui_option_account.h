// Earth & Beyond client (reconstruction): app\client\ui_option_account.h, the options' account page (its model
// 'opt05a', 'fa_opt05a.ini'; the tooltips' section 'UI_OPTION_ACCOUNT'). No string names the file: ui_option_account.cpp
// and this header are provisional names (NAME 1, D137), between ui_mount.cpp and the 'opt06a' page in the client (MT1).
#ifndef UI_OPTION_ACCOUNT_H  // NAME 1 [ui_option_account.h]: provisional header name
#define UI_OPTION_ACCOUNT_H

#include "ui_chat_panel_base.h"

// The account page (0xAC bytes, tables 0xAF3FCC / 0xAF3FC0 / 0xAF3FB4)
class OptionAccountInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionAccountClass: 7 of 8 slots land, chance 6.7e-17 (FS 2026-12-04)
{
public:
	OptionAccountInterface(SpaceClientClass *client, int mode);	// 0x5C8870 (deleting 0x5C88C0)  // NAME 5 thunk confirmed [client 2, mode 2]
	virtual ~OptionAccountInterface();					// 0x5C88F0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5C8980 ('opt05a': the buttons 'exit' and 'ok', the texts, Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5C8A90 (the base's when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5C8AB0 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x5C8AD0 (1 exit; 2 ok: the chat panel's page 5 in mode 1, else 1)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5C8B90();								// 0x5C8B90 (mode 1: 'title_opt05a' and the message to run EBConfig)  // NAME 1 neutral

	GadgetClass *Buttons[2];							// +0xA0 'exit', 'ok'  // NAME 3 agree qwen+sonnet: what they are
	int Mode;											// +0xA8 (the constructor's; 1: the screen resolution notice)  // NAME 3 agree qwen+sonnet: neutral (D10)
};

#endif // UI_OPTION_ACCOUNT_H
