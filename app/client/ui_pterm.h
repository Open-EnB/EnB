// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_pterm.h (PROVISIONAL, D137: the header of ui_pterm.cpp)
**
**	The public terminal ui_pterm.cpp rebuilds (0x5DDCA0-0x5DE88A): a mesh window ('TLI10A') with three pages,
**	ui_ptmis.cpp's missions, ui_ptnew.cpp's news and ui_ptppl.cpp's people, chosen by its buttons.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_PTERM_H  // NAME 1 [ui_pterm.h]: provisional header name for ui_pterm.cpp
#define UI_PTERM_H

#include "ui_mesh_interface.h"

class UIViewClass;
class ButtonGadgetClass;
class UIPTMisClass;
class UIPTNewClass;
class UIPTPplClass;
class MeshAnimationClass;

// The public terminal (PT = public terminal, fa_pterm.ini) (0xD8 bytes, tables 0xAF5FB4 / 0xAF5FA8 / 0xAF5F9C; nothing in the client makes one)
class PublicTerminalInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was UIPTermClass: 8 of 10 slots land, chance 1.0e-18 over 18,743 (NS3 2026-12-04)
{
public:
	enum { MAX_BUTTONS = 5 };							// NAME 3 agree qwen+sonnet: the constructor's loop (buttons 1..4)

	PublicTerminalInterface(UIViewClass *view, LayerClass &layer);	// 0x5DDCA0  // NAME 3 agree qwen+sonnet [view 1 neutral, layer 1 neutral]: as its pages'
	virtual ~PublicTerminalInterface();							// 0x5DDEF0 (deleting 0x5DDEC0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x5DE030 (makes the three pages)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5DE230 (opens: the 'icl01a' animation, the missions page)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5DE350 (closes)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5DE410 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5DE480 (the buttons: 1..3 a page, 4 exit)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x5DE1C0 (InterfaceMemberClass's, then the pages')  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Show_Page(int page);						// 0x5DE500: a page shown ('MISSIONS_PTERM', 'NEWS_PTERM', 'PEOPLE_PTERM')  // NAME 3 agree qwen+sonnet [page 3 agree]; was Unknown_5DE500: neutral

	int CurrentPage;										// +0xAC (the page shown: 0 none, 1 missions, 2 news, 3 people)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	UIPTMisClass *MissionsPage;							// +0xB0 (the missions page)	// NAME 3 agree qwen+sonnet; was Unknown0B0
	UIPTNewClass *NewsPage;							// +0xB4 (the news page)	// NAME 3 agree qwen+sonnet; was Unknown0B4
	UIPTPplClass *PeoplePage;							// +0xB8 (the people page)	// NAME 3 agree qwen+sonnet; was Unknown0B8
	ButtonGadgetClass *Buttons[MAX_BUTTONS];			// +0xBC (the constructor fills 1..4: 'TLI10A.BUTTON00'..'02', 'TLI10A.EXIT')	// NAME 3 agree qwen+sonnet; was Unknown0BC
	MeshAnimationClass *OpenAnimation;						// +0xD0 (the 'icl01a' animation while open)	// NAME 3 agree qwen+sonnet; was Unknown0D0
	bool ExitPressed;									// +0xD4 (exit pressed)	// NAME 3 agree qwen+sonnet; was Unknown0D4
};

#endif
