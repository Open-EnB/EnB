// Earth & Beyond client (reconstruction): app\client\ui_radio_join.h, the private channel's join window (its model
// 'cht03', 'cht03.ini': 'Join Private Channel'). No string names the file: ui_radio_join.cpp and this header are
// provisional names (NAME 1, D137), after ui_radio_main.cpp's 'cht01' window in the client (CH1).
#ifndef UI_RADIO_JOIN_H  // NAME 1 [ui_radio_join.h]: provisional header name, after its title 'Join Private Channel'
#define UI_RADIO_JOIN_H

#include <string>
#include "ui_chat_panel_base.h"
#include "fontmanager.h"

class UnknownTextGadgetClass;

// The private channel's join window (0xBC bytes, tables 0xAF6C5C / 0xAF6C50 / 0xAF6C44)
class RadioSelectInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIRadioJoinClass: 8 of 10 slots land, chance 3.3e-19 over 28,300 (NS 2026-12-04)
{
public:
	RadioSelectInterface(SpaceClientClass *client, int state);		// 0x5EAB40 (deleting 0x5EAB90)  // NAME 3 agree qwen+sonnet [client 1 neutral, state 1 neutral]: what the members hold
	virtual ~RadioSelectInterface();						// 0x5EABC0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5EAC50 ('cht03': the buttons 'EXIT', 'TEXT_FIELD', 'BUTTON01', 'BUTTON03', the text box 'TEXTFIELD_Cht03')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5EADD0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5EAEA0	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5EAEC0 (every frame: the text box; enter joins)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int button_id);					// +0x68 0x5EAF30 (1 exit; 2 the text box; 3 cancel; 4 join)  // NAME 2 d24 [button_id 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Set_Font_Text(RefCountPtr<FontSys> font, const char *text);	// 0x5EB0B0  // NAME 3 agree qwen+sonnet [font 3 agree, text 1 neutral]; was Unknown_5EB0B0: neutral
	void Unknown_5EB140();								// 0x5EB140 (the title and the message per state)
	void Unknown_5EB2F0();								// 0x5EB2F0 (chat request 7 for the channel left, 6 for the one typed)

	int State;											// +0xA0 (0 join, 1 no such channel)  // NAME 3 agree qwen+sonnet: neutral (D10)
	UnknownTextGadgetClass *Entry;								// +0xA4 'TEXTFIELD_Cht03' (id 6)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool EntryFocused;										// +0xA8 (set with the text box's focus)	// NAME 3 agree qwen+sonnet; was UnknownA8
	GadgetClass *Buttons[4];							// +0xAC 'EXIT', 'TEXT_FIELD', 'BUTTON01', 'BUTTON03'  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_RADIO_JOIN_H
