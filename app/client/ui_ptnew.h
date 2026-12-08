// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_ptnew.h (PROVISIONAL, D137: the header of ui_ptnew.cpp)
**
**	The petition terminal's news page ui_ptnew.cpp rebuilds (0x5DF970-0x5E09C0); ui_pterm.cpp's 0x5DE030
**	makes it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_PTNEW_H  // NAME 1 [ui_ptnew.h]: provisional header name for ui_ptnew.cpp
#define UI_PTNEW_H

#include "intrface.h"
#include "layer.h"
#include <vector>

class UIViewClass;
class RenderObjClass;
class FontSys;
class UISliderGadget;
class NewsListClass;

// One row of the news list (0x0C bytes): its three text styles
struct UIPTNewRowStruct  // NAME 1: neutral (D10)
{
	FontSys *Date;										// +0x00 ('Date_%02d_PT_NEWS')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Location;									// +0x04 ('Location_%02d_PT_NEWS')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Title;										// +0x08 ('Title_%02d_PT_NEWS')  // NAME 3 agree qwen+sonnet: the style's name
};

// The news page (0xD4 bytes, tables 0xAF6244 / 0xAF6238 / 0xAF622C)
class UIPTNewClass : public InterfaceMemberClass	// NAME 2 d24: class-from-file (D24) for app\Client\ui_ptnew.cpp
{
public:
	UIPTNewClass(UIViewClass *view, LayerClass *layer);	// 0x5DF970  // NAME 1 [view, layer]: as LoginInterface's
	virtual ~UIPTNewClass();							// 0x5DFBB0 (deleting 0x5DFB80)
	virtual void One_Time();							// 0x5DFDC0 (the slot +0x10, as the base's)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5DFDE0 (opens: the rows' styles and the buttons)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5E0180 (closes)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5E0260 (empty)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5E0280 (the buttons: 1 the list, 5.. a row)  // NAME 2 d24: override of the NAME 5 virtual
	void Select_Item(int index);						// 0x5E03A0: an item selected  // NAME 3 agree qwen+sonnet [index 3 agree]; was Unknown_5E03A0: neutral
	void Unknown_5E0470();								// 0x5E0470: the rows filled from the list
	void Make_Rows();							// (inline in 0x5DFDE0: a row per 'Date_%02d_PT_NEWS' style)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Rows: neutral (D10)
	void Make_Buttons();						// (inline in 0x5DFDE0: the rows' and the page's buttons, once)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Buttons: neutral (D10)

	LayerClass Layer;									// +0x84 (a copy of the constructor's layer)  // NAME 3 agree qwen+sonnet: what it holds
	RenderObjClass *ListScreen;							// +0xA8 ('TLI11A')  // NAME 5 assert: ui_ptnew.cpp l.92
	RenderObjClass *DescScreen;							// +0xAC ('TLI07A')  // NAME 5 assert: ui_ptnew.cpp l.93
	UISliderGadget *ScrollBar;				// +0xB0 (the list's scroll bar)	// NAME 3 agree qwen+sonnet; was Unknown0B0
	NewsListClass *NewsList;						// +0xB4 (pt_data.cpp's news list)	// NAME 3 agree qwen+sonnet; was Unknown0B4
	std::vector<UIPTNewRowStruct *> Rows;			// +0xB8 (the rows)	// NAME 3 agree qwen+sonnet; was Unknown0B8
	int SelectedItem;										// +0xC8 (the selected item, -1 none)	// NAME 3 agree qwen+sonnet; was Unknown0C8
	int SelectedRow;										// +0xCC (the selected row)	// NAME 3 agree qwen+sonnet; was Unknown0CC
	bool ButtonsMade;									// +0xD0 (the buttons made)	// NAME 3 agree qwen+sonnet; was Unknown0D0
};

#endif
