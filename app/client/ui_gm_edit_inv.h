// Earth & Beyond client (reconstruction): app\client\ui_gm_edit_inv.h, the GM tools' player inventory window (its
// model 'tsi27a', 'fa_tsi27a.ini': 'Inventory', 'Remove', 'Remove All'). No string names the file (no asserts):
// ui_gm_edit_inv.cpp and this header are provisional names (NAME 1, D137).
#ifndef UI_GM_EDIT_INV_H  // NAME 2 builder [ui_gm_edit_inv.h]; was unknown_6af220.h: by convention from its class GMEditInvInterfaceClass (thunk order) and its place in retail's object order (between tutorial_manager and user_click_indicator)
#define UI_GM_EDIT_INV_H

#include <string>
#include <vector>
#include <map>
#include "ui_chat_panel_base.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's

// The player inventory window GM_EDIT_PLAYER_INVENTORY 234 opens (0x118 bytes; constructor 0x6AF220 over
// ui_chat_panel_base.cpp's 0x56D280, destructor 0x6AF810, tables 0xAFDC6C / 0xAFDC60 / 0xAFDC54)
class GMEditInvInterfaceClass : public ChatPanelUIBase  // NAME 5 thunk confirmed; was GMInventoryWindowClass: 15 of 15 slots land, chance 5.7e-39 over 2.43M candidates; own slots alone 10/10 6.0e-25 (GW 2026-12-04)
{
public:
	GMEditInvInterfaceClass(SpaceClientClass *client);				// 0x6AF220  // NAME 5 thunk confirmed [client 2]
	virtual ~GMEditInvInterfaceClass();						// 0x6AF810 (deleting 0x6AF6A0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x6AFB10 ('tsi27a', 'fa_tsi27a.ini': the four buttons, the seven rows, the title, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x6AFDE0 (activated: the list emptied, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x6AFF60 (deactivated: the buttons off, the list emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x6B0040 (every frame: the slider, the rows lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x6B0090 (1 exit; 2 'Remove'; 3 'Remove All'; 6-12 the rows)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x6B0290  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x6B02C0 (the slider over count rows, 7 shown; every caller expands it)	// NAME 5 thunk confirmed [count 1]; was Set_Slider_Range (Unknown_6B02C0): Setup_List_Slider GW: class proven 15/15 5.7e-39 / 8.1e-40, role family 1.1e-18 (LX) (GW 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x6B0340 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Update_Scroll (Unknown_6B0340): Update_List_Slider GW: class proven, role family 1.2e-16 (LX) (GW 2026-12-04)
	bool Is_Heading(unsigned int index);			// 0x6B0390 (no caller, expanded: the item at index is one of Names' keys, a heading)  // NAME 3 agree qwen+sonnet [index 1 neutral]; was Unknown_6B0390: neutral
	private: void Update_Slots(); public:								// 0x6B0460 (the rows from Top: a heading shows Names' text and is off)	// NAME 5 thunk confirmed; was Update_Rows (Unknown_6B0460): Update_Slots GW: class proven, role family 6.6e-12 (LX) (GW 2026-12-04)
	void Reset_Selection();								// 0x6B05F0 (no caller, expanded: the slider over the whole list, nothing selected, 'Remove' off)	// NAME 3 agree qwen+sonnet; was Unknown_6B05F0
	private: void Update_Highlights(); public:								// 0x6B06C0 (slot +0x60: the rows under the pointer, selected or headings lit)	// NAME 5 thunk probable; was Unknown_6B06C0: Update_Highlights GW: 2 of 2 twin slots land at L0, chance 9.3e-4 (GW 2026-12-04)
	private: void Process_Selection(int row); public:						// 0x6B0820 (no caller, slot +0x68 expands it: a row clicked; 'Remove' on unless it is a heading)	// NAME 5 thunk confirmed [row 1]; was Select_Row (Unknown_6B0820): Process_Selection GW: class proven, role family 6.6e-11 (LX) (GW 2026-12-04)
	private: void Enable_Buttons(bool on); public:						// 0x6B0940: the buttons and rows' slot +0x40; 'Remove' off while nothing is selected	// NAME 5 thunk confirmed [on 2]; was Unknown_6B0940: Enable_Buttons GW: class proven, role family 2.8e-9 (LX) (GW 2026-12-04)
	void Set_Inventory(int unknown, std::vector<std::string> *strings);	// 0x6B09D0 (cpacket.cpp's 0x73F2E0: the packet's +0x0C and its strings)  // NAME 3 agree qwen+sonnet [unknown 1 neutral, strings 1 neutral]; was Unknown_6B09D0: what the handler passes
	private: void Remove_Item(); public:								// 0x6B0C80 (key 2: GM_DESTROY_ITEM for the selected item, the item taken off the list)	// NAME 5 thunk probable; was Remove_Selected (Unknown_6B0C80): Remove_Item NS: 2 of 2 REMSEL twins land, chance 5.2e-4 (6 predictions) (NS 2026-12-04)
	private: void Remove_All(); public:								// 0x6B0E90 (key 3: GM_DESTROY_ITEM for all, the window closed)	// NAME 5 thunk probable; was Unknown_6B0E90: Remove_All GW: 2 of 2 twin slots land at L0, chance 9.3e-4 (GW 2026-12-04)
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

#endif // UI_GM_EDIT_INV_H
