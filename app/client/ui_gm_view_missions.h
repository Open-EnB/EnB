// Earth & Beyond client (reconstruction): app\client\ui_gm_view_missions.h, the GM tools' mission log window (its
// model 'tsi27a', 'fa_tsi27a.ini': 'Mission Log', 'Reset', 'Reset All'). No string names the file (no asserts):
// ui_gm_view_missions.cpp and this header are provisional names (NAME 1, D137).
#ifndef UI_GM_VIEW_MISSIONS_H  // NAME 2 builder [ui_gm_view_missions.h]; was unknown_6b2460.h: by convention from its class GMViewMissionsInterfaceClass (thunk order) and its place in retail's object order (between ui_gm_edit_inv and user_click_indicator)
#define UI_GM_VIEW_MISSIONS_H

#include <string>
#include <vector>
#include "ui_chat_panel_base.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's

// The mission log window GM_VIEW_MISSION_LOG 235 opens (0x108 bytes; constructor 0x6B2460 over
// ui_chat_panel_base.cpp's 0x56D280, destructor 0x6B25D0, tables 0xAFDDCC / 0xAFDDC0 / 0xAFDDB4)
class GMViewMissionsInterfaceClass : public ChatPanelUIBase  // NAME 5 thunk confirmed; was Unknown6B2460Class: 15 of 15 slots land, chance 8.1e-40 over 2.43M candidates; own slots alone 10/10 1.1e-25 (GW 2026-12-04)
{
public:
	GMViewMissionsInterfaceClass(SpaceClientClass *client);				// 0x6B2460  // NAME 5 thunk confirmed [client 2]
	virtual ~GMViewMissionsInterfaceClass();						// 0x6B25D0 (deleting 0x6B25A0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x6B27E0 ('tsi27a', 'fa_tsi27a.ini': the four buttons, the seven rows, the title, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x6B2AB0 (activated: the list emptied, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x6B2C30 (deactivated: the buttons off, the list emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x6B2D10 (every frame: the slider, the rows lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x6B2DF0 (1 exit; 2 'Reset'; 3 'Reset All'; 6-12 the rows)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x6B2F30  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x6B2F60 (no caller, expanded: the slider over count rows, 7 shown)	// NAME 5 thunk confirmed [count 3]; was Set_Slider_Range (Unknown_6B2F60): Setup_List_Slider GW: class proven 15/15 5.7e-39 / 8.1e-40, role family 1.1e-18 (LX) (GW 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x6B2FE0 (no caller, expanded: Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Unknown_6B2FE0: Update_List_Slider GW: class proven, role family 1.2e-16 (LX) (GW 2026-12-04)
	private: void Update_Slots(); public:								// 0x6B3030 (the rows from Top)	// NAME 5 thunk confirmed; was Unknown_6B3030: Update_Slots GW: class proven, role family 6.6e-12 (LX) (GW 2026-12-04)
	void Unknown_6B30D0();								// 0x6B30D0 (no caller, expanded: the slider over the whole list, nothing selected, 'Reset' off)
	private: void Update_Highlights(); public:								// 0x6B31A0 (no caller, slot +0x60 expands it: the rows under the pointer or selected lit)	// NAME 5 thunk probable; was Unknown_6B31A0: Update_Highlights GW: 2 of 2 twin slots land at L0, chance 9.3e-4 (GW 2026-12-04)
	private: void Process_Selection(int row); public:						// 0x6B3240 (no caller, slot +0x68 expands it: a row clicked, 'Reset' on)	// NAME 5 thunk confirmed [row 3]; was Select_Row (Unknown_6B3240): Process_Selection GW: class proven, role family 6.6e-11 (LX) (GW 2026-12-04)
	private: void Enable_Buttons(bool on); public:						// 0x6B32B0: the buttons and rows' slot +0x40; 'Reset' off while nothing is selected	// NAME 5 thunk confirmed [on 2]; was Unknown_6B32B0: Enable_Buttons GW: class proven, role family 2.8e-9 (LX) (GW 2026-12-04)
	void Set_Mission_List(int unknown, std::vector<std::string> *strings);	// 0x6B3340 (cpacket.cpp's 0x73F1F0: the packet's +0x0C and its strings)  // NAME 3 agree qwen+sonnet [unknown 1 neutral, strings 1 neutral]; was Unknown_6B3340: what the handler passes
	private: void Remove_Item(); public:								// 0x6B35F0 (key 2: GM_RESET_MISSION for the selected mission, the mission taken off the list)	// NAME 5 thunk probable; was Reset_Selected_Mission (Unknown_6B35F0): Remove_Item NS: 2 of 2 REMSEL twins land, chance 5.2e-4 (6 predictions) (NS 2026-12-04)
	private: void Remove_All(); public:								// 0x6B3810 (key 3: GM_RESET_MISSION for all, the window closed)	// NAME 5 thunk probable; was Reset_All_Missions (Unknown_6B3810): Remove_All GW: 2 of 2 twin slots land at L0, chance 9.3e-4 (GW 2026-12-04)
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

#endif // UI_GM_VIEW_MISSIONS_H
