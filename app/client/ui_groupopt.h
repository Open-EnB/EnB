// Earth & Beyond client (reconstruction): app\client\ui_groupopt.h, the group options window (the client's
// ui_groupopt.cpp per its asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x59AD10
// and the destructor 0x59AEE0 (O7, 2026-11-13).
#ifndef UI_GROUPOPT_H  // NAME 1 [ui_groupopt.h]: provisional header name for ui_groupopt.cpp
#define UI_GROUPOPT_H

#include "ui_chat_panel_base.h"
#include "ui_groupfind.h"

class GadgetClass;			// gadget.cpp's
class CheckGadgetClass;	// unknown_7e7e00.h's check box (0x7E8030: checked or not; +0x64)

// ui_groupopt.cpp's window (0xD4 bytes; constructor 0x59AD10 over ui_chat_panel_base.cpp's 0x56D280, destructor
// 0x59AEE0, tables 0xAF1EE0 / 0xAF1ED4 / 0xAF1EC8; ui_chat_panel.cpp's 0x569A00 makes it): look for a group, the
// list of players looking (ui_groupfind.cpp's window), leave or disband, and the group's options ('tsi24a').
class GroupOptionsInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIGroupOptClass: 8 of 10 slots land, chance 1.2e-17 (FS 2026-12-04)
{
public:
	GroupOptionsInterface(SpaceClientClass *client);					// 0x59AD10  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~GroupOptionsInterface();							// 0x59AEE0 (deleting 0x59AEB0)  // NAME 5 thunk confirmed
	virtual void Unknown_54();							// +0x54 0x59AFF0 ('tsi24a', 'fa_tsi24a.ini': the buttons, the check buttons)  // NAME 1 neutral
	virtual void Activate();							// +0x58 0x59B150 (activated: the buttons and checks from GroupInfo)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x59B1F0 (deactivated: the list window too)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Unknown_60();							// +0x60 0x59B220 (every frame: GroupInfo's members, the avatar, the find button's text; FAIL_IF '!sclient')  // NAME 1 neutral
	virtual bool Process_Input(int key);					// +0x68 0x59B380 (1 exit, 2 look for a group, 3 the list, 4 leave, 5 disband, 7-10 the options)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_7C(UIViewClass *view, bool arg);	// +0x7C 0x59B8D0 (the list window moved too)  // NAME 1 neutral [view 1, arg 1]: InterfaceMemberClass's
	virtual GroupOptionsInterface *Unknown_90() { return(this); }	// +0x90 0x59AE90 (cpacket.cpp's FIND_MEMBER 83 reaches GroupFindWindow through it)  // NAME 1 neutral: itself (was int)
	void Unknown_59B910(bool on);						// 0x59B910: the buttons and checks' slot +0x40, then 0x59B990  // NAME 1 [on]: neutral
	void Update_Button_States();								// 0x59B990: the buttons and checks as the player is in a group and leads it	// NAME 3 agree qwen+sonnet; was Unknown_59B990
	bool Unknown_59BBC0();								// 0x59BBC0: the player is in a group (SpaceClientClass 0x74D570; FAIL_IF '!sclient')  // NAME 1 neutral
	bool Unknown_59BC00();								// 0x59BC00: the player leads its group (SpaceClientClass 0x74D690; FAIL_IF '!sclient')  // NAME 1 neutral
	void Update_From_Group_Info();								// 0x59BC40: LookingForGroup and the options from GroupInfo (FAIL_IFs '!sclient', '!sclient->AuxData')	// NAME 3 agree qwen+sonnet; was Unknown_59BC40

	bool Unknown0A0;									// +0xA0 GroupInfo.LookingForGroup (key 2 toggles it)
	unsigned LastAvatarID;								// +0xA4 the avatar's game id last seen (slot +0x60)	// NAME 3 agree qwen+sonnet; was Unknown0A4
	RefCountPtr<UIGroupFindClass> GroupFindWindow;				// +0xA8 the list of players looking for a group (0x154 bytes, 0x598DF0)  // NAME 3 agree qwen+sonnet; was FindUI: what it holds
	GadgetClass *Buttons[5];							// +0xAC the buttons 'exit', 'looking', 'find', 'leave', 'disband' (ids 1-5)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	CheckGadgetClass *CheckButtons[5];					// +0xC0 the check buttons 'invites_check' .. 'looting_check' (ids 7-11)	// NAME 3 agree qwen+sonnet; was Unknown0C0
};

#endif // UI_GROUPOPT_H
