// Earth & Beyond client (reconstruction): app\client\unknown_6af220.h, the GM tools' player inventory window (its
// model 'tsi27a', 'fa_tsi27a.ini': 'Inventory', 'Remove', 'Remove All'). No string names the file (no asserts):
// unknown_6af220.cpp and this header are provisional names (NAME 1, D137).
#ifndef UNKNOWN_6AF220_H  // NAME 1 [unknown_6af220.h]: provisional header name
#define UNKNOWN_6AF220_H

#include <string>
#include <vector>
#include <map>
#include "ui_chat_panel_base.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's

// The player inventory window GM_EDIT_PLAYER_INVENTORY 234 opens (0x118 bytes; constructor 0x6AF220 over
// ui_chat_panel_base.cpp's 0x56D280, destructor 0x6AF810, tables 0xAFDC6C / 0xAFDC60 / 0xAFDC54)
class GMInventoryWindowClass : public ChatPanelUIBase	// NAME 3 agree qwen+sonnet; was Unknown6AF220Class: neutral (D10), as cpacket.cpp's handler 0x73F2E0 names it
{
public:
	GMInventoryWindowClass(SpaceClientClass *client);				// 0x6AF220  // NAME 3 agree qwen+sonnet [client]: ChatPanelUIBase's
	virtual ~GMInventoryWindowClass();						// 0x6AF810 (deleting 0x6AF6A0)
	virtual void One_Time();							// +0x54 0x6AFB10 ('tsi27a', 'fa_tsi27a.ini': the four buttons, the seven rows, the title, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x6AFDE0 (activated: the list emptied, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x6AFF60 (deactivated: the buttons off, the list emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x6B0040 (every frame: the slider, the rows lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x6B0090 (1 exit; 2 'Remove'; 3 'Remove All'; 6-12 the rows)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x6B0290  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Set_Slider_Range(int count);						// 0x6B02C0 (the slider over count rows, 7 shown; every caller expands it)  // NAME 3 agree qwen+sonnet [count 1 neutral]; was Unknown_6B02C0: neutral
	void Update_Scroll();								// 0x6B0340 (Top from the slider's value; the rows refreshed when it moved)	// NAME 3 agree qwen+sonnet; was Unknown_6B0340
	bool Is_Heading(unsigned int index);			// 0x6B0390 (no caller, expanded: the item at index is one of Names' keys, a heading)  // NAME 3 agree qwen+sonnet [index 1 neutral]; was Unknown_6B0390: neutral
	void Update_Rows();								// 0x6B0460 (the rows from Top: a heading shows Names' text and is off)	// NAME 3 agree qwen+sonnet; was Unknown_6B0460
	void Reset_Selection();								// 0x6B05F0 (no caller, expanded: the slider over the whole list, nothing selected, 'Remove' off)	// NAME 3 agree qwen+sonnet; was Unknown_6B05F0
	void Update_Highlights();								// 0x6B06C0 (slot +0x60: the rows under the pointer, selected or headings lit)	// NAME 3 agree qwen+sonnet; was Unknown_6B06C0
	void Select_Row(int row);						// 0x6B0820 (no caller, slot +0x68 expands it: a row clicked; 'Remove' on unless it is a heading)  // NAME 3 agree qwen+sonnet [row 1 neutral]; was Unknown_6B0820: neutral
	void Unknown_6B0940(bool on);						// 0x6B0940: the buttons and rows' slot +0x40; 'Remove' off while nothing is selected  // NAME 1 [on]: neutral
	void Set_Inventory(int unknown, std::vector<std::string> *strings);	// 0x6B09D0 (cpacket.cpp's 0x73F2E0: the packet's +0x0C and its strings)  // NAME 3 agree qwen+sonnet [unknown 1 neutral, strings 1 neutral]; was Unknown_6B09D0: what the handler passes
	void Remove_Selected();								// 0x6B0C80 (key 2: GM_DESTROY_ITEM for the selected item, the item taken off the list)	// NAME 3 agree qwen+sonnet; was Unknown_6B0C80
	void Remove_All();								// 0x6B0E90 (key 3: GM_DESTROY_ITEM for all, the window closed)	// NAME 3 agree qwen+sonnet; was Unknown_6B0E90
	void Refresh_List(int unknown);					// 0x6B0F30 (no caller, expanded: 0x6B05F0, then the rows; its argument is not read: the client's 'ret 4')  // NAME 3 agree qwen+sonnet [unknown 1 neutral]; was Unknown_6B0F30: neutral
	void Unknown_6B1000();								// 0x6B1000 (no caller, expanded: the list emptied, +0x104 -1)

	std::map<std::string, std::string> Names;			// +0xA0 the headings' texts by their items ('InvShipEquipped' 'Equipped:', 'InvShipCargo' 'Cargo:', 'InvPlayerSecure' 'Vault:')  // NAME 1: neutral
	GadgetSlider *Slider;								// +0xB0 (the destructor's 0x66E460; 7 rows)  // NAME 3 agree qwen+sonnet: neutral
	int Top;											// +0xB4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: neutral
	int Selected;										// +0xB8 (-1 from the constructor: the selected item's index)  // NAME 3 agree qwen+sonnet: neutral
	GadgetClass *Buttons[4];							// +0xBC 'exit', 'button01' ('Remove'), 'button02' ('Remove All'), 'button03' (hidden)  // NAME 3 agree qwen+sonnet: neutral
	GadgetClass *Rows[7];								// +0xCC the rows 'name%02d' (ids 6-12)  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<FontSys> RowTexts[7];					// +0xE8 the rows' texts 'name%02d_tsi27a' (eh vector constructor 0x553A80, destructor 0x51C630)  // NAME 3 agree qwen+sonnet: neutral
	int PlayerID;										// +0x104 (0x6B09D0's first argument, GM_DESTROY_ITEM's +0x0C: the player)	// NAME 3 agree qwen+sonnet; was Unknown104
	std::vector<std::string> Items;						// +0x108 the list (0x6B09D0 copies the packet's strings)  // NAME 3 agree qwen+sonnet: neutral
};

#endif // UNKNOWN_6AF220_H
