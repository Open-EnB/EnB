// Earth & Beyond client (reconstruction): app\client\ui_option_channel.h, the options' channels page (its model
// 'opt06a', 'fa_opt06a.ini'; the tooltips' section 'UI_OPTION_CHANNEL'). No string names the file: ui_option_channel.cpp
// and this header are provisional names (NAME 1, D137), after ui_option_account.cpp in the client (OP1).
#ifndef UI_OPTION_CHANNEL_H  // NAME 1 [ui_option_channel.h]: provisional header name
#define UI_OPTION_CHANNEL_H

#include <string>
#include "ui_chat_panel_base.h"

class CheckGadgetClass;	// ui_manu.cpp's check button (0x7E8030: checked or not; +0x64)

// The channels page (0x104 bytes, tables 0xAF412C / 0xAF4120 / 0xAF4114)
class OptionChannelInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionChannelClass: 8 of 10 slots land, chance 9.2e-19 (FS 2026-12-04)
{
public:
	OptionChannelInterface(SpaceClientClass *client, bool mode);	// 0x5C8DB0 (deleting 0x5C8E30)  // NAME 3 agree qwen+sonnet [client 1 neutral, mode 1 neutral]: what it does with them
	virtual ~OptionChannelInterface();					// 0x5C8E60  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5C8EF0 ('opt06a': the buttons 'exit', 'ok', 'cancel', the 21 checks, Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5C9070 (the checks from the options, then the base's, when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5C9150 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x5C9170 (1 exit; 2 ok: 0x5C93B0; 3 cancel; 5-25 the checks)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5C92D0(bool on);						// 0x5C92D0 (every gadget's slot +0x40; nothing calls it)  // NAME 3 agree qwen+sonnet [on]: GadgetClass's
	void Unknown_5C9340();								// 0x5C9340 (the checks from the options; inlined into 0x5C9070)  // NAME 1 neutral
	void Unknown_5C93B0();								// 0x5C93B0 (the checks into the options; a changed channel joined or left)  // NAME 1 neutral
	void Join_Channel(std::string channel);			// 0x5C9580 (chat request 6 with the channel and " ")  // NAME 3 agree qwen+sonnet [channel 3 agree]; was Unknown_5C9580: what 0x5C93B0 passes
	void Leave_Channel(std::string channel);			// 0x5C9740 (chat request 7 with the channel)  // NAME 3 agree qwen+sonnet [channel 3 agree]; was Unknown_5C9740: what 0x5C93B0 passes

	bool Mode;											// +0xA0 (the constructor's; false: ok and cancel go back to the chat panel's page 1)  // NAME 1: neutral (D10)
	GadgetClass *Buttons[3];							// +0xA4 'exit', 'ok', 'cancel'  // NAME 3 agree qwen+sonnet: what they are
	CheckGadgetClass *CheckButtons[21];					// +0xB0 'check00'-'check20', one per channel option  // NAME 3 agree qwen+sonnet; was Checks: what they are
};

#endif // UI_OPTION_CHANNEL_H
