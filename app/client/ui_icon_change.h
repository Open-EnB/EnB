// Earth & Beyond client (reconstruction): app\client\ui_icon_change.h, the founders window (its model 'founders00a',
// 'fa_founders00a.ini'). No string names the file: the name is an interim one (D137). Notes in ui_icon_change.cpp.
#ifndef UI_ICON_CHANGE_H  // NAME 2 builder [ui_icon_change.h]; was unknown_59dea0.h: by convention from its class IconChangeInterface (thunk order) and its place in retail's object order (between ui_hot_keys and ui_interrupt)
#define UI_ICON_CHANGE_H

#include "ui_chat_panel_base.h"

class GadgetClass;

// The founders window (0xA8 bytes, tables 0xAF2214 / 0xAF2208 / 0xAF21FC): 'yes' sends '/founder enable', 'no' closes it
class IconChangeInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was FoundersWindowClass: 6 of 6 slots land, chance 9.9e-13 over 1.87M (NS 2026-12-04)
{
public:
	IconChangeInterface(SpaceClientClass *client);				// 0x59DEA0 (deleting 0x59DEF0)  // NAME 5 thunk confirmed [client 2]
	virtual ~IconChangeInterface();						// 0x59DF20  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x59DFA0 ('founders00a': the two buttons)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual bool Process_Input(int key);					// +0x68 0x59E110 (1 'yes': '/founder enable'; 2 'no')  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	GadgetClass *Buttons[2];							// +0xA0 'yes', 'no'  // NAME 3 agree qwen+sonnet: what they are
};

#endif // UI_ICON_CHANGE_H
