// Earth & Beyond client (reconstruction): app\client\ui_radio_main.h, the chat channel window (its model 'cht01',
// 'cht01.ini'; the tooltips' section 'UI_RADIO_MAIN'). No string names the file: ui_radio_main.cpp and this header are
// provisional names (NAME 1, D137), after ui_radio_entry.cpp's password window in the client (CH1).
#ifndef UI_RADIO_MAIN_H  // NAME 1 [ui_radio_main.h]: provisional header name, after the tooltips' section 'UI_RADIO_MAIN'
#define UI_RADIO_MAIN_H

#include <string>
#include "ui_chat_panel_base.h"
#include "fontmanager.h"

// The chat channel window (0xC4 bytes, tables 0xAF6AFC / 0xAF6AF0 / 0xAF6AE4)
class RadioMainInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIRadioMainClass: 8 of 12 slots land, chance 1.2e-17 (FS 2026-12-04)
{
public:
	RadioMainInterface(SpaceClientClass *client, int state, std::string channel);	// 0x5E9410 (deleting 0x5E95D0)  // NAME 5 thunk confirmed [client 2, state 2, channel 2]
	virtual ~RadioMainInterface();						// 0x5E9600  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5E96F0 ('cht01': the buttons 'EXIT', 'BUTTON01'-'BUTTON03', then the texts)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E97C0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E9860	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x5E9890 (1 exit; 2-4 the buttons: 0x5E9910)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_5E9910(int key);						// 0x5E9910 (a button per state: leave, create, the other windows)  // NAME 1 [key]: what 0x5E9890 passes
	void Set_Button_Text(RefCountPtr<FontSys> font, const char *text, int id);	// 0x5E9AD0 (the text, and button id's tooltip, 'EMPTY' for none)  // NAME 3 agree qwen+sonnet [font 1 neutral, text 1 neutral, id 1 neutral]; was Unknown_5E9AD0: neutral
	void Update_Texts();								// 0x5E9BB0 (the title, the message and the buttons' texts per state)	// NAME 3 agree qwen+sonnet; was Unknown_5E9BB0
	private: void Enable_Buttons(bool on); public:						// 0x5EA260 (the buttons' slot +0x40; 'BUTTON01' / 'BUTTON03' hidden when unused)	// NAME 5 thunk confirmed [on 1]; was Set_Buttons_Enabled (Unknown_5EA260): Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Unknown_5EA370();								// 0x5EA370 (chat request 4: a new channel)  // NAME 1 neutral
	void Unknown_5EA550();								// 0x5EA550 (chat request 21 with 'none' and the channel)  // NAME 1 neutral
	private: void Leave_Channel(); public:								// 0x5EA7F0 (chat request 7: the channel left)	// NAME 5 thunk probable agree qwen+sonnet; was Unknown_5EA7F0: one access edit on the class, chance per slot in sigpass (probable)

	int State;											// +0xA0 (0 the channel or none, 1 join, 2 none to join, 3 created)  // NAME 1: neutral (D10)
	std::string Channel;								// +0xA4  // NAME 3 agree qwen+sonnet: what 0x5E9BB0 prints with it
	GadgetClass *Buttons[4];							// +0xB4 'EXIT', 'BUTTON01'-'BUTTON03'  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_RADIO_MAIN_H
