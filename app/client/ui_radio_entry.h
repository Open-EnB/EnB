// Earth & Beyond client (reconstruction): app\client\ui_radio_entry.h, the private channel's password window (its
// model 'cht04', 'cht04.ini': 'Enter Password', 'Create Password'). The file name is the client's (ui_radio_entry.cpp's
// assert '!PasswordGadget || !ConfirmGadget'); the client holds no string of this header (NAME 3, D137).
#ifndef UI_RADIO_ENTRY_H  // NAME 2 d24 [ui_radio_entry.h]: header name assumed from the client's ui_radio_entry.cpp
#define UI_RADIO_ENTRY_H

#include <string>
#include "ui_chat_panel_base.h"
#include "fontmanager.h"

class UnknownTextGadgetClass;

// The private channel's password window (0xC4 bytes, tables 0xAF683C / 0xAF6830 / 0xAF6824)
class RadioEntryInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIRadioEntryClass: 7 of 8 slots land, chance 6.8e-16 (FS 2026-12-04)
{
public:
	RadioEntryInterface(SpaceClientClass *client, int state);		// 0x5E6290 (deleting 0x5E6300)  // NAME 3 agree qwen+sonnet [client 1 neutral, state 1 neutral]: what the members hold
	virtual ~RadioEntryInterface();						// 0x5E6330  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5E63C0 ('cht04': the buttons 'EXIT', 'TEXT_FIELD00', 'TEXT_FIELD01', 'BUTTON02', 'BUTTON03', the text boxes)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E6610  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E66E0	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5E6700 (every frame: the text boxes; enter moves on, then sends)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5E6840 (1 exit; 2, 3 the text boxes; 4 cancel; 5 OK: 0x5E6A20)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5E6A20(int key);						// 0x5E6A20 (cancel or OK per state)  // NAME 3 agree qwen+sonnet [key]: what 0x5E6840 passes
	void Unknown_5E6B10(RefCountPtr<FontSys> font, const char *text);	// 0x5E6B10  // NAME 3 agree qwen+sonnet [font, text 1 neutral]: neutral
	void Unknown_5E6BA0();								// 0x5E6BA0 (the title, the message and the boxes' labels per state)  // NAME 1 neutral
	void Unknown_5E6EC0();								// 0x5E6EC0 (chat request 6: the channel and the password typed)  // NAME 1 neutral
	void Unknown_5E70A0();								// 0x5E70A0 (chat request 22: the new password, both boxes equal)  // NAME 1 neutral

	int State;											// +0xA0 (0 the channel needs a password, 1 the password was wrong, 2 create one)  // NAME 3 agree qwen+sonnet: neutral (D10)
	UnknownTextGadgetClass *PasswordGadget;					// +0xA4 'TEXTFIELD00_Cht04' (id 7)  // NAME 5: the assert's
	UnknownTextGadgetClass *ConfirmGadget;						// +0xA8 'TEXTFIELD01_Cht04' (id 8, state 2 only)  // NAME 5: the assert's
	bool UnknownAC;										// +0xAC (set with a text box's focus)
	GadgetClass *Buttons[5];							// +0xB0 'EXIT', 'TEXT_FIELD00', 'TEXT_FIELD01', 'BUTTON02', 'BUTTON03'  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_RADIO_ENTRY_H
