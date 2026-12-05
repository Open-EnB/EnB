// Earth & Beyond client (reconstruction): app\client\ui_radio_admin.h, the private channel's admin window (its model
// 'cht05', 'cht05.ini'; the tooltips' section 'UI_RADIO_ADMIN'). No string names the file: ui_radio_admin.cpp and this
// header are provisional names (NAME 1, D137), after the tooltips' section (the windows' UI_<file> pattern; CW1).
#ifndef UI_RADIO_ADMIN_H  // NAME 1 [ui_radio_admin.h]: provisional header name, after the tooltips' section 'UI_RADIO_ADMIN'
#define UI_RADIO_ADMIN_H

#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel_base.h"
#include "fontmanager.h"

class GadgetSlider;

// The private channel's admin window (0x11C bytes, tables 0xAF66DC / 0xAF66D0 / 0xAF66C4)
class RadioAdminInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIRadioAdminClass: 8 of 15 slots land, chance 3.1e-17 (FS 2026-12-04)
{
public:
	RadioAdminInterface(SpaceClientClass *client);					// 0x5E4160 (deleting 0x5E42D0)  // NAME 5 thunk confirmed [client 2]
	virtual ~RadioAdminInterface();						// 0x5E4300  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5E4500 ('cht05': the buttons 'EXIT', 'BUTTON01'-'BUTTON06', the rows 'NAME00'-'NAME06')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E4720 (activated: the lists emptied, the members requested)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E49A0	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5E4AC0 (every frame: the slider, the rows under the pointer or selected lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5E4B80 (1, 7 exit; 2-6 the requests: 0x5E5360; 9-15 the rows: 0x5E5290)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	private: void Setup_List_Slider(int count); public:						// 0x5E4C60 (the slider over count rows, 7 shown)	// NAME 5 thunk confirmed [count 2]; was Unknown_5E4C60: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x5E4CD0 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Update_Top (Unknown_5E4CD0): Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	protected: void Update_Slots(); public:								// 0x5E4D10 (the rows from Top)	// NAME 5 thunk confirmed; was Refresh_Rows (Unknown_5E4D10): Update_Slots family, 4/4 Refresh_Rows 8.3e-7 over 10,594 candidates, 5/5 with CommandsInterface 1.1e-4 over 766k (MH 2026-12-04); protected
	private: void Clear_Players(); public:								// 0x5E4DB0 (Names emptied)	// NAME 5 thunk confirmed; was Clear_Names (Unknown_5E4DB0): Clear_Players 2 of 2 role slots land, chance 3.3e-5 (LX 2026-12-04)
	void Unknown_5E4E70();								// 0x5E4E70 (Unknown0BC emptied)  // NAME 1 neutral
	void Rebuild_Sorted_Names();								// 0x5E4F10 (Names rebuilt from Unknown0BC, sorted)	// NAME 3 agree qwen+sonnet; was Unknown_5E4F10
	private: void Update_Highlights(); public:								// 0x5E5200 (the rows under the pointer or selected lit)	// NAME 5 thunk confirmed; was Unknown_5E5200: Update_Highlights NS: 5 of 5 list-interface slots land, chance 7.3e-12 (6 predictions), L1 1.5e-8 (NS 2026-12-04)
	void Unknown_5E5290(int index);						// 0x5E5290 (a row clicked: BUTTON01-BUTTON05 on when the panel's +0x224 is set)  // NAME 3 agree qwen+sonnet [index]: neutral
	void Unknown_5E5360(int key);						// 0x5E5360 (chat requests 16, 17, 14, 20, 18 with the channel and the selected member)  // NAME 1 [key]: what 0x5E4B80 passes
	private: void Enable_Buttons(bool on); public:						// 0x5E5A40 (the buttons and rows' slot +0x40)	// NAME 5 thunk confirmed [on 2]; was Unknown_5E5A40: Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Unknown_5E5B10();								// 0x5E5B10 (chat request 27: the channel's members)  // NAME 1 neutral
	void Set_Member_List(std::vector<std::string> names);	// 0x5E5D70 (cpacket.cpp: CLIENT_CHAT_LIST 164 type 2)  // NAME 3 agree qwen+sonnet [names 1 neutral]; was Unknown_5E5D70: as cpacket.cpp's
	void Add_Member(std::string name);				// 0x5E5EF0 (cpacket.cpp: CLIENT_CHAT_EVENT 165, event 7: one added)  // NAME 3 agree qwen+sonnet [name 3 agree]; was Unknown_5E5EF0: as cpacket.cpp's
	void Remove_Player(std::string name);				// 0x5E6030 (cpacket.cpp: CLIENT_CHAT_EVENT 165, events 8, 16, 18: one removed)  	// NAME 5 thunk probable [name 3 agree]; was Remove_Member (Unknown_5E6030): Remove_Player, RadioAdmin Remove_Member + Friends Remove_Friend 2/2 0.0026 (PlayerOptionsInterface::Remove_Player on order with the same tail; MH 2026-12-04)

	GadgetSlider *Slider;								// +0xA0  // NAME 1: neutral (D10)
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 1: neutral (D10)
	int Selection;										// +0xA8 (-1: none)  // NAME 1: neutral (D10)
	std::vector<std::string> Names;						// +0xAC (sorted: the rows)  // NAME 1: neutral (D10)
	std::list<std::string> Unknown0BC;					// +0xBC (as the server sent them)
	GadgetClass *Buttons[7];							// +0xC8 'EXIT', 'BUTTON01'-'BUTTON06'  // NAME 3 agree qwen+sonnet: what they are
	GadgetClass *Rows[7];								// +0xE4 'NAME00'-'NAME06'  // NAME 1: neutral (D10)
	RefCountPtr<FontSys> Texts[7];						// +0x100 'name00_Cht05'-'name06_Cht05'  // NAME 1: neutral (D10)
};

#endif // UI_RADIO_ADMIN_H
