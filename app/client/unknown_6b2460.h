// Earth & Beyond client (reconstruction): app\client\unknown_6b2460.h, the GM tools' mission log window (its
// model 'tsi27a', 'fa_tsi27a.ini': 'Mission Log', 'Reset', 'Reset All'). No string names the file (no asserts):
// unknown_6b2460.cpp and this header are provisional names (NAME 1, D137).
#ifndef UNKNOWN_6B2460_H  // NAME 1 [unknown_6b2460.h]: provisional header name
#define UNKNOWN_6B2460_H

#include <string>
#include <vector>
#include "ui_chat_panel_base.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's

// The mission log window GM_VIEW_MISSION_LOG 235 opens (0x108 bytes; constructor 0x6B2460 over
// ui_chat_panel_base.cpp's 0x56D280, destructor 0x6B25D0, tables 0xAFDDCC / 0xAFDDC0 / 0xAFDDB4)
class Unknown6B2460Class : public ChatPanelUIBase	// NAME 1: neutral (D10), as cpacket.cpp's handler 0x73F1F0 names it
{
public:
	Unknown6B2460Class(SpaceClientClass *client);				// 0x6B2460  // NAME 3 agree qwen+sonnet [client]: ChatPanelUIBase's
	virtual ~Unknown6B2460Class();						// 0x6B25D0 (deleting 0x6B25A0)
	virtual void One_Time();							// +0x54 0x6B27E0 ('tsi27a', 'fa_tsi27a.ini': the four buttons, the seven rows, the title, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x6B2AB0 (activated: the list emptied, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x6B2C30 (deactivated: the buttons off, the list emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x6B2D10 (every frame: the slider, the rows lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x6B2DF0 (1 exit; 2 'Reset'; 3 'Reset All'; 6-12 the rows)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x6B2F30  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Set_Slider_Range(int count);						// 0x6B2F60 (no caller, expanded: the slider over count rows, 7 shown)  // NAME 3 agree qwen+sonnet [count 3 agree]; was Unknown_6B2F60: neutral
	void Unknown_6B2FE0();								// 0x6B2FE0 (no caller, expanded: Top from the slider's value; the rows refreshed when it moved)
	void Unknown_6B3030();								// 0x6B3030 (the rows from Top)
	void Unknown_6B30D0();								// 0x6B30D0 (no caller, expanded: the slider over the whole list, nothing selected, 'Reset' off)
	void Unknown_6B31A0();								// 0x6B31A0 (no caller, slot +0x60 expands it: the rows under the pointer or selected lit)
	void Select_Row(int row);						// 0x6B3240 (no caller, slot +0x68 expands it: a row clicked, 'Reset' on)  // NAME 3 agree qwen+sonnet [row 3 agree]; was Unknown_6B3240: neutral
	void Unknown_6B32B0(bool on);						// 0x6B32B0: the buttons and rows' slot +0x40; 'Reset' off while nothing is selected  // NAME 1 [on]: neutral
	void Set_Mission_List(int unknown, std::vector<std::string> *strings);	// 0x6B3340 (cpacket.cpp's 0x73F1F0: the packet's +0x0C and its strings)  // NAME 3 agree qwen+sonnet [unknown 1 neutral, strings 1 neutral]; was Unknown_6B3340: what the handler passes
	void Reset_Selected_Mission();								// 0x6B35F0 (key 2: GM_RESET_MISSION for the selected mission, the mission taken off the list)	// NAME 3 agree qwen+sonnet; was Unknown_6B35F0
	void Reset_All_Missions();								// 0x6B3810 (key 3: GM_RESET_MISSION for all, the window closed)	// NAME 3 agree qwen+sonnet; was Unknown_6B3810
	void Unknown_6B38B0(int unknown);					// 0x6B38B0 (no caller, expanded: 0x6B30D0, then the rows; its argument is not read: the client's 'ret 4')  // NAME 1 [unknown]: neutral
	void Clear_List();								// 0x6B3980 (no caller, expanded: the list emptied, +0xF4 -1)	// NAME 3 agree qwen+sonnet; was Unknown_6B3980

	GadgetSlider *Slider;								// +0xA0 (the destructor's 0x66E460; 7 rows)  // NAME 3 agree qwen+sonnet: neutral
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: neutral
	int Selected;										// +0xA8 (-1 from the constructor: Top plus the clicked row)  // NAME 3 agree qwen+sonnet: neutral
	GadgetClass *Buttons[4];							// +0xAC 'exit', 'button01' ('Reset'), 'button02' ('Reset All'), 'button03' (hidden)  // NAME 3 agree qwen+sonnet: neutral
	GadgetClass *Rows[7];								// +0xBC the rows 'name%02d' (ids 6-12)  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<FontSys> RowTexts[7];					// +0xD8 the rows' texts 'name%02d_tsi27a' (eh vector constructor 0x553A80, destructor 0x51C630)  // NAME 3 agree qwen+sonnet: neutral
	int PlayerID;										// +0xF4 (0x6B3340's first argument, GM_RESET_MISSION's first: the player)	// NAME 3 agree qwen+sonnet; was UnknownF4
	std::vector<std::string> Items;						// +0xF8 the list (0x6B3340 copies the packet's strings)  // NAME 3 agree qwen+sonnet: neutral
};

#endif // UNKNOWN_6B2460_H
