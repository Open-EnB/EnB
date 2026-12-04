// Earth & Beyond client (reconstruction): app\client\ui_radio_list.h, the chat channel list window (its model 'cht02',
// 'cht02.ini': 'Public Channels', 'Channel Members'). No string names the file: ui_radio_list.cpp and this header are
// provisional names (NAME 1, D137), after ui_radio_entry.cpp's password window before it in the client (CW1).
#ifndef UI_RADIO_LIST_H  // NAME 1 [ui_radio_list.h]: provisional header name, after the window's lists
#define UI_RADIO_LIST_H

#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel_base.h"
#include "fontmanager.h"

class GadgetSlider;

// The chat channel list window (0x110 bytes, tables 0xAF699C / 0xAF6990 / 0xAF6984)
class RadioListInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIRadioListClass: 8 of 12 slots land, chance 2.8e-18 (FS 2026-12-04)
{
public:
	RadioListInterface(SpaceClientClass *client, int state);		// 0x5E7500 (deleting 0x5E7680)  // NAME 5 thunk confirmed [client 2, state 2]
	virtual ~RadioListInterface();						// 0x5E76B0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5E78B0 ('cht02': the buttons 'EXIT', 'BUTTON01', 'BUTTON02', the rows 'NAME00'-'NAME06')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E7AD0 (activated: the lists emptied, the list requested)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E7C80	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5E7DA0 (every frame: the slider, the rows under the pointer or selected lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5E7E60 (1 exit; 2, 3 the buttons: 0x5E85F0; 5-11 the rows: 0x5E8580)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	private: void Setup_List_Slider(int count); public:						// 0x5E7F90 (the slider over count rows, 7 shown)	// NAME 5 thunk confirmed [count 2]; was Unknown_5E7F90: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x5E8000 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Update_Top (Unknown_5E8000): Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	private: void Update_Slots(); public:								// 0x5E8040 (the rows from Top)	// NAME 5 thunk confirmed; was Unknown_5E8040: Update_Slots 5 of 8 role slots land, chance 6.6e-12 (LX 2026-12-04)
	private: void Clear_Players(); public:								// 0x5E80E0 (Names emptied)	// NAME 5 thunk confirmed; was Clear_Names (Unknown_5E80E0): Clear_Players 2 of 2 role slots land, chance 3.3e-5 (LX 2026-12-04)
	void Unknown_5E81A0();								// 0x5E81A0 (Unknown0C0 emptied)  // NAME 1 neutral
	private: void Update_Players(); public:								// 0x5E8240 (Names rebuilt from Unknown0C0, sorted)	// NAME 5 thunk probable; was Unknown_5E8240: Update_Players NS: 3 of 3 REBUILD slots land, chance 4.6e-4 (L1 12,088 x 9 groups) (NS 2026-12-04)
	private: void Update_Highlights(); public:								// 0x5E84F0 (the rows under the pointer or selected lit)	// NAME 5 thunk confirmed; was Unknown_5E84F0: Update_Highlights NS: 5 of 5 list-interface slots land, chance 7.3e-12 (6 predictions), L1 1.5e-8 (NS 2026-12-04)
	private: void Process_Selection(int index); public:						// 0x5E8580 (a row clicked: BUTTON01 on)	// NAME 5 thunk confirmed [index 2]; was Unknown_5E8580: Process_Selection 5 of 11 role slots land, chance 6.6e-11 (LX 2026-12-04)
	void Unknown_5E85F0(int key);						// 0x5E85F0 (the buttons per state: join the selected channel, private, OK)  // NAME 1 [key]: what 0x5E7E60 passes
	private: void Enable_Buttons(bool on); public:						// 0x5E8860 (the buttons and rows' slot +0x40)	// NAME 5 thunk confirmed [on 2]; was Unknown_5E8860: Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	private: void Request_List(); public:								// 0x5E8930 (chat request 25 or 27 per state)	// NAME 5 thunk probable agree qwen+sonnet; was Unknown_5E8930: one access edit on the class, chance per slot in sigpass (probable)
	void Unknown_5E8C20();								// 0x5E8C20 (the title and the buttons' texts per state)  // NAME 1 neutral
	void Set_Channel_List(int state, std::vector<std::string> names);	// 0x5E8E30 (cpacket.cpp: CLIENT_CHAT_LIST 164, the list for state)  // NAME 3 agree qwen+sonnet [state 1 neutral, names 1 neutral]; was Unknown_5E8E30: neutral
	void Unknown_5E8FF0(int state, std::string name);	// 0x5E8FF0 (cpacket.cpp: CLIENT_CHAT_EVENT 165, one added)  // NAME 3 agree qwen+sonnet [name, state 1 neutral]: neutral
	void Unknown_5E9160(int state, std::string name);	// 0x5E9160 (cpacket.cpp: CLIENT_CHAT_EVENT 165, one removed)  // NAME 3 agree qwen+sonnet [name, state 1 neutral]: neutral

	int State;											// +0xA0 (0 the public channels, 1 the channel's members)  // NAME 1: neutral (D10)
	GadgetSlider *Slider;								// +0xA4  // NAME 1: neutral (D10)
	int Top;											// +0xA8 (the first row's index: the slider's value)  // NAME 1: neutral (D10)
	int Selection;										// +0xAC (-1: none)  // NAME 1: neutral (D10)
	std::vector<std::string> Names;						// +0xB0 (sorted: the rows)  // NAME 1: neutral (D10)
	std::list<std::string> Unknown0C0;					// +0xC0 (as the server sent them)
	GadgetClass *Buttons[3];							// +0xCC 'EXIT', 'BUTTON01', 'BUTTON02'  // NAME 3 agree qwen+sonnet: what they are
	GadgetClass *Rows[7];								// +0xD8 'NAME00'-'NAME06'  // NAME 1: neutral (D10)
	RefCountPtr<FontSys> Texts[7];						// +0xF4 'name00_Cht02'-'name06_Cht02'  // NAME 1: neutral (D10)
};

#endif // UI_RADIO_LIST_H
