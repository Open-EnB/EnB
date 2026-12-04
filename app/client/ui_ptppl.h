// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_ptppl.h (PROVISIONAL, D137: the header of ui_ptppl.cpp)
**
**	The petition terminal's people page ui_ptppl.cpp rebuilds (0x5E09D0-0x5E1B88); ui_pterm.cpp's 0x5DE030
**	makes it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_PTPPL_H  // NAME 1 [ui_ptppl.h]: provisional header name for ui_ptppl.cpp
#define UI_PTPPL_H

#include "intrface.h"
#include "layer.h"
#include <vector>

class UIViewClass;
class RenderObjClass;
class RefCountClass;
class TextureClass;
class FontSys;
class UISliderGadget;
class PeopleListClass;

// One row of the people list (0x10 bytes): its four text styles
struct UIPTPplRowStruct  // NAME 1: neutral (D10)
{
	FontSys *Name;										// +0x00 ('Name_%02d_PT_PEOPLE')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Prof;										// +0x04 ('Prof_%02d_PT_PEOPLE')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Loc;										// +0x08 ('Loc_%02d_PT_PEOPLE')  // NAME 3 agree qwen+sonnet: the style's name
	FontSys *Level;										// +0x0C ('Level_%02d_PT_PEOPLE')  // NAME 3 agree qwen+sonnet: the style's name
};

// The people page (0xE4 bytes, tables 0xAF6388 / 0xAF637C / 0xAF6370)
class UIPTPplClass : public InterfaceMemberClass	// NAME 2 d24: class-from-file (D24) for app\Client\ui_ptppl.cpp
{
public:
	UIPTPplClass(UIViewClass *view, LayerClass *layer);	// 0x5E09D0  // NAME 1 [view, layer]: as LoginInterface's
	virtual ~UIPTPplClass();							// 0x5E0C60 (deleting 0x5E0C30)
	virtual void One_Time();							// 0x5E0DE0 (the slot +0x10, as the base's)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5E0E00 (opens: the rows' styles and the buttons)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5E11E0 (closes)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5E12F0 (empty)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5E1310 (the buttons: 1 the list, 6.. a row)  // NAME 2 d24: override of the NAME 5 virtual
	void Select_Person(int index);						// 0x5E1390: a person selected  // NAME 3 agree qwen+sonnet [index 3 agree]; was Unknown_5E1390: neutral
	void Unknown_5E15F0();								// 0x5E15F0: the rows filled from the list
	void Create_Rows();							// (inline in 0x5E0E00: a row per 'Name_%02d_PT_PEOPLE' style)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Rows: neutral (D10)
	void Create_Buttons();						// (inline in 0x5E0E00: the rows' and the page's buttons, once)  // NAME 3 agree qwen+sonnet; was Unknown_Make_Buttons: neutral (D10)

	LayerClass Layer;									// +0x84 (a copy of the constructor's layer)  // NAME 3 agree qwen+sonnet: what it holds
	RenderObjClass *ListScreen;							// +0xA8 ('TLI08A')  // NAME 3 agree qwen+sonnet: the G_ASSERT's
	RenderObjClass *DescScreen;							// +0xAC ('TLI09A')  // NAME 2 builder: the G_ASSERT's
	PeopleListClass *PeopleList;						// +0xB0 (pt_data.cpp's people list)	// NAME 3 agree qwen+sonnet; was Unknown0B0
	std::vector<UIPTPplRowStruct *> Rows;			// +0xB4 (the rows)	// NAME 3 agree qwen+sonnet; was Unknown0B4
	UISliderGadget *ScrollBar;				// +0xC4 (the list's scroll bar)	// NAME 3 agree qwen+sonnet; was Unknown0C4
	RefCountClass *Unknown0C8;							// +0xC8 (released on close; nothing here sets it)
	int Unknown0CC;										// +0xCC
	TextureClass *TerrainTexture;							// +0xD0 ('IF_TERR.TGA')	// NAME 3 agree qwen+sonnet; was Unknown0D0
	TextureClass *CircleTexture;							// +0xD4 ('IF_CIR20.TGA')	// NAME 3 agree qwen+sonnet; was Unknown0D4
	int SelectedPerson;										// +0xD8 (the selected person, -1 none)	// NAME 3 agree qwen+sonnet; was Unknown0D8
	int SelectedRow;										// +0xDC (the selected row)	// NAME 3 agree qwen+sonnet; was Unknown0DC
	bool Unknown0E0;									// +0xE0 (the buttons made)
};

#endif
