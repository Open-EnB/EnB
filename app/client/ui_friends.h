// Earth & Beyond client (reconstruction): app\client\ui_friends.h, the friends window (the client's ui_friends.cpp
// per its asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x58F210 and the
// destructor 0x58F450 (FR1, 2026-11-05); declared as far as the rebuilt functions use it.
#ifndef UI_FRIENDS_H  // NAME 1 [ui_friends.h]: provisional header name for ui_friends.cpp
#define UI_FRIENDS_H

#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel.h"
#include "ui_group.h"		// sclient.h (StringEntryInterface: the window's +0xB0)

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's
class CheckGadgetClass;	// ui_manu.cpp's check button (0x7E8030: checked or not)
class StringEntryInterface;	// sclient.h's: the text entry (ui_ptrade.cpp's credits entry; here 'Friend Player')

// One player of the list (0x20 bytes; the window's list +0xC4 and PlayersInfo hold them)
class FriendsInfoClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	FriendsInfoClass(std::string name, std::string location);	// 0x58F0F0 (0x5908B0)  // NAME 1 [name, location]: the members they set
	~FriendsInfoClass();						// 0x590780 (out-of-line between Clear_Players and Unknown_590810)  // NAME 2 builder [~FriendsInfoClass]: dtor order

	std::string Name;									// +0x00 (the rows' 'name%02d_TSI28A' styles)  // NAME 2: its style's
	std::string Location;								// +0x10 ('offline' when not on; 'LOCATION%02d_TSI28A'; the assert's 'location_list_size')  // NAME 3 agree qwen+sonnet: its style's
};

// ui_friends.cpp's friends window (0x14C bytes; constructor 0x58F210 over ui_chat_panel_base.cpp's 0x56D280,
// destructor 0x58F450, table 0xAF1AD4)
class FriendsInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIFriendsClass: 8 of 19 slots land, chance 2.2e-16 (FS 2026-12-04)
{
public:
	FriendsInterface(SpaceClientClass *client);					// 0x58F210  // NAME 3 agree qwen+sonnet [client 1 neutral]: ChatPanelUIBase's
	virtual ~FriendsInterface();							// 0x58F450 (deleting 0x58F420)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x58F6B0 ('tsi28a', 'fa_tsi28a.ini': the buttons, the rows, the check buttons, the slider, the 'Friend Player' entry)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual bool Process_Input(int key);					// +0x68 0x590020 (the buttons 1-5, the sort 6 / 7, 8, the check buttons 10 / 11, the rows 13-19)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_591C30();								// 0x591C30 (key 8)  // NAME 1 neutral
	void Unknown_5908B0();								// 0x5908B0: PlayersInfo rebuilt from +0xC4, sorted (by name, or by location with 'offline' last)  // NAME 1 neutral
	private: void Clear_Players(); public:								// 0x5906C0: PlayersInfo's players deleted, the vector emptied (0x5908B0 expands it; the destructor calls it)	// NAME 5 thunk confirmed; was Clear_Players_Info (Unknown_5906C0): Clear_Players 2 of 2 role slots land, chance 3.3e-5 (LX 2026-12-04)
	void Unknown_590810();								// 0x590810: +0xC4's players deleted, the list emptied (the destructor calls it)  // NAME 1 neutral
	private: void Enable_Buttons(bool on); public:						// 0x591030: the buttons and rows' slot +0x40; [2] / [4] off while nothing is selected	// NAME 5 thunk confirmed [on 1]; was Set_Buttons_Enabled (Unknown_591030): Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	virtual void Activate();							// +0x58 0x58FBA0 (activated: both lists emptied, request 0x18 sent, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x58FDD0 (deactivated: the buttons off, both lists emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x58FF00 (every frame: the slider, the rows, the symbol chat; [3] with a target, [7] in a group)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	void Request_Friend_List();								// 0x591350 (slot +0x60 once +0xAE is set, slot +0x58: request 0x18 sent)	// NAME 3 agree qwen+sonnet; was Unknown_591350
	void Unknown_5913E0(std::vector<std::string> names, std::vector<std::string> locations);	// 0x5913E0 (cpacket.cpp: CLIENT_CHAT_LIST 164 type 0; FAIL_IF 'player_list_size != location_list_size', line 610)  // NAME 1 [names, locations]: the assert's
	void Add_Friend(std::string name, std::string location);	// 0x5916B0 (cpacket.cpp: CLIENT_CHAT_EVENT 165, event 21 'is now friends with')  // NAME 3 agree qwen+sonnet [name 1 neutral, location 1 neutral]; was Unknown_5916B0: the members they set
	void Remove_Player(std::string name);				// 0x591880 (cpacket.cpp: CLIENT_CHAT_EVENT 165, event 22 'is no longer friends with')  	// NAME 5 thunk probable [name 1 neutral]; was Remove_Friend (Unknown_591880): Remove_Player, RadioAdmin Remove_Member + Friends Remove_Friend 2/2 0.0026 (PlayerOptionsInterface::Remove_Player on order with the same tail; MH 2026-12-04)
	void Add_Target_As_Friend();								// 0x591A30 (request 8 with the target's name, when the target is a player)	// NAME 3 agree qwen+sonnet; was Unknown_591A30
	void Unknown_592090();								// 0x592090 (no caller: slot +0x60's last part, [3] with a player target, [7] in a group)  // NAME 1 neutral
	ClientObjectClass *Get_Target_Player();				// 0x592150 (no caller: the main view's target when it is a player, else NULL)	// NAME 3 agree qwen+sonnet; was Unknown_592150
	void Remove_Selected_Friend();								// 0x5910D0 (FAIL_IF 'Selection < 0 || Selection >= list_size', line 586: request 9 with the selected player's name)	// NAME 3 agree qwen+sonnet; was Unknown_5910D0
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x590430 (the symbol chat moved too; +0xAE set)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x590480 (the slider over count rows, 7 shown; 0x5908B0 expands it)	// NAME 5 thunk confirmed [count 1]; was Set_Slider_Range: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x590500 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Unknown_590500: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	private: void Update_Slots(); public:								// 0x590550 (0x5908B0: the rows from the slider's position)	// NAME 5 thunk confirmed; was Refresh_Rows (Unknown_590550): Update_Slots family, 4/4 Refresh_Rows 8.3e-7 over 10,594 candidates, 5/5 with CommandsInterface 1.1e-4 over 766k (MH 2026-12-04); private
	private: void Update_Highlights(); public:								// 0x590C70 (slot +0x60, every frame: the rows under the pointer or selected lit)	// NAME 5 thunk confirmed; was Unknown_590C70: Update_Highlights NS: 5 of 5 list-interface slots land, chance 7.3e-12 (6 predictions), L1 1.5e-8 (NS 2026-12-04)
	private: void Process_Selection(int index); public:						// 0x590DB0: a row clicked (twice: 0x591EE0)	// NAME 5 thunk confirmed [index 2]; was Unknown_590DB0: Process_Selection 5 of 11 role slots land, chance 6.6e-11 (LX 2026-12-04)
	void Unknown_590E50();								// 0x590E50 (slot +0x60: a symbol picked is sent, request 8)  // NAME 1 neutral
	void Chat_With_Selected();								// 0x591EE0 (FAIL_IFs 'Selection < 0 || Selection >= (int)PlayersInfo.size()', '!friend_info')	// NAME 3 agree qwen+sonnet; was Unknown_591EE0

	GadgetSlider *Slider;								// +0xA0 (the destructor's 0x66E460; 0x5908B0: the list's length, 7 rows)  // NAME 3 agree qwen+sonnet: neutral
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: neutral
	int Selection;										// +0xA8 (-1 from the constructor)  // NAME 2 builder: the asserts'
	bool SortByLocation;									// +0xAC (1 from the constructor: sorted by location)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	bool RestrictedStatus;									// +0xAD ('RestrictedStatus')	// NAME 3 agree qwen+sonnet; was Unknown0AD
	bool Unknown0AE;									// +0xAE
	RefCountPtr<StringEntryInterface> Unknown0B0;		// +0xB0 ('Friend Player': 0x58F6B0 makes it by 0x649890; the destructor's slot +0x5C)  // NAME 2 builder
	std::vector<FriendsInfoClass *> PlayersInfo;	// +0xB4  // NAME 2 builder: the asserts'
	std::list<FriendsInfoClass *> Unknown0C4;	// +0xC4 (the destructor erases its nodes, not the players)
	GadgetClass *Buttons[8];							// +0xD0 (the constructor clears them; [2] and [4] on while a row is selected)	// NAME 3 agree qwen+sonnet; was Unknown0D0
	GadgetClass *Unknown0F0[7];							// +0xF0 the rows (slot +0x30: the pointer over one)
	CheckGadgetClass *CheckButtons[2];				// +0x10C the check buttons ('check%02d', ids 10 / 11: not restricted, restricted)	// NAME 3 agree qwen+sonnet; was Unknown10C
	RefCountPtr<FontSys> Unknown114[7];					// +0x114 the rows' names (eh vector constructor 0x553A80, destructor 0x51C630)
	RefCountPtr<FontSys> Unknown130[7];					// +0x130 the rows' locations ('offline': 0.5 alpha)
};

#endif // UI_FRIENDS_H
