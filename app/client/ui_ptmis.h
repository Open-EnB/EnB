// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_ptmis.h (PROVISIONAL, D137: the header of ui_ptmis.cpp)
**
**	The petition terminal's missions page ui_ptmis.cpp rebuilds (0x5DE8A0-0x5DF960); ui_pterm.cpp's 0x5DE030
**	makes it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_PTMIS_H  // NAME 1 [ui_ptmis.h]: provisional header name for ui_ptmis.cpp
#define UI_PTMIS_H

#include "intrface.h"
#include "layer.h"
#include <vector>

class UIViewClass;
class RenderObjClass;
class FontSys;
class UISliderGadget;
class Unknown696320Class;

// One row of the missions list (0x0C bytes): its three text styles
struct UIPTMisRowStruct  // NAME 1: neutral (D10)
{
	FontSys *Mission;									// +0x00 ('Mission_%02d_PT_MIS')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Request;									// +0x04 ('Request_%02d_PT_MIS')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Payout;									// +0x08 ('Payoutval_%02d_PT_MIS')  // NAME 3 agree qwen+sonnet: the style's name
};

// The missions page (0xD4 bytes, tables 0xAF6100 / 0xAF60F4 / 0xAF60E8)
class UIPTMisClass : public InterfaceMemberClass	// NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\Client\ui_ptmis.cpp
{
public:
	UIPTMisClass(UIViewClass *view, LayerClass *layer);	// 0x5DE8A0  // NAME 3 agree qwen+sonnet [view 1 neutral, layer 1 neutral]: as LoginInterface's
	virtual ~UIPTMisClass();							// 0x5DEAE0 (deleting 0x5DEAB0)
	virtual void One_Time();							// 0x5DECF0 (the slot +0x10, as the base's)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5DED10 (opens: the rows' styles and the buttons)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5DF120 (closes)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5DF200 (empty)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5DF220 (the buttons: 1 the list, 5.. a row)  // NAME 2 d24: override of the NAME 5 virtual
	void Select_Mission(int index);						// 0x5DF340: a mission selected  // NAME 3 agree qwen+sonnet [index 3 agree]; was Unknown_5DF340: neutral
	void Unknown_5DF410();								// 0x5DF410: the rows filled from the list
	void Create_Rows();							// (inline in 0x5DED10: a row per 'Mission_%02d_PT_MIS' style)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Rows: neutral (D10)
	void Create_Buttons();						// (inline in 0x5DED10: the rows' and the page's buttons, once)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Buttons: neutral (D10)

	LayerClass Layer;									// +0x84 (a copy of the constructor's layer)  // NAME 3 agree qwen+sonnet: what it holds
	RenderObjClass *ListScreen;							// +0xA8 ('TLI03A')  // NAME 3 agree qwen+sonnet: the G_ASSERT's
	RenderObjClass *DescScreen;							// +0xAC ('TLI06A')  // NAME 2 builder: the G_ASSERT's
	UISliderGadget *ScrollBar;				// +0xB0 (the list's scroll bar)	// NAME 3 agree qwen+sonnet; was Unknown0B0
	Unknown696320Class *Unknown0B4;						// +0xB4 (pt_data.cpp's missions list)
	std::vector<UIPTMisRowStruct *> Rows;			// +0xB8 (the rows)	// NAME 3 agree qwen+sonnet; was Unknown0B8
	int SelectedMission;										// +0xC8 (the selected mission, -1 none)	// NAME 3 agree qwen+sonnet; was Unknown0C8
	int SelectedRow;										// +0xCC (the selected row)	// NAME 3 agree qwen+sonnet; was Unknown0CC
	bool ButtonsMade;									// +0xD0 (the buttons made)	// NAME 3 agree qwen+sonnet; was Unknown0D0
};

#endif
