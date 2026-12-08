// Earth & Beyond client (reconstruction): app\client\ui_pda_cargo.h, the PDA's cargo window (the client's ui_pda_cargo.cpp
// per its asserts, 'e:\build\beta\G\app\Client\ui_pda_cargo.cpp' at 0xB839B4; this header's name is provisional, NAME 1,
// D137). Laid out from the constructor 0x5CF9B0, the destructor 0x5CFCE0 and the set-up 0x5CFE40 (PW1, 2026-11-09).
#ifndef UI_PDA_CARGO_H  // NAME 1 [ui_pda_cargo.h]: provisional header name for ui_pda_cargo.cpp
#define UI_PDA_CARGO_H

#include <string>
#include "ui_inv.h"		// InventoryInterface, ui_inv.cpp's inventory window base
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;
class RenderObjClass;
class UIMeshBttnClass;		// gd_uimesh.h's buttons
class ComboboxInterface;			// ui_combobox.h's combo box (the filter)
class GadgetInvSlider;		// gd_inv_slider.h's inventory slider
class PDAInterface;		// pdaint.h's PDA

// The cargo window (0x10C bytes, tables 0xAF4AD4 / 0xAF4AC8 / 0xAF4ABC; pdaint.cpp's set-up 0x693230 makes it: the key
// 'Cargo', the PDA's window 0): the 'TSI04A' mesh, twelve slots 'TSI04A.C%02d', five buttons, the filter combo box and
// the slider; the sort and the filter in the options 'Inv_Sort_Cargo', 'Inv_Sort_Cargo_Reverse', 'Inv_Filter_Cargo'
class PDACargoInterface : public InventoryInterface  // NAME 5 thunk C: binary.md 5.11
{
public:
	enum { NUM_BUTTONS = 5 };							// NAME 3 agree qwen+sonnet: the set-up's loop over 0xB83820 (gadgets 13..17)
	PDACargoInterface(SpaceClientClass *client, PDAInterface *pda);	// 0x5CF9B0 (the kind 10; deleting 0x5CFCB0)  // NAME 5 thunk C [client 1, pda 1]: what the PDA passes
	virtual ~PDACargoInterface();							// 0x5CFCE0	// NAME 5 thunk C
	virtual void One_Time();							// +0x54 0x5CFE40 (FAIL_IFs '!InterfaceMesh' l.118, '!first_bttn' l.129; G_ASSERT 'font' l.167)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D03E0 (FAIL_IFs '!InterfaceMesh' l.184, '!Get_Client()' l.185, '!sc' l.187)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D05E0 (the options saved, the combo's, the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D09B0 (every frame: the credits when changed, the combo's, the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5D0620 (the buttons 13..17, the filter 20 / 21)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D09E0 (the base's and the combo's onto a new view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5D0A20(bool on);						// 0x5D0A20 (0x695DC0: the base's +0xB8 bit 0)  // NAME 1 [on]: neutral
	void Update_Credits(bool all);						// 0x5D0A50 (the 'Credits' text; all: whatever changed)  // NAME 3 agree qwen+sonnet [all 3 agree]; was Unknown_5D0A50: as ui_attrb.cpp's 0x547C20
	// (Get_Client: InterfaceMemberClass's inline; the FAIL_IF '!Get_Client()')
	void Unknown_5D0D20(bool reverse);					// 0x5D0D20 (the next sort, or the order reversed: 'Inv_Sort%d_Name', the INVENTORY_SORT packet)  // NAME 3 agree qwen+sonnet [reverse]: what it toggles

	PDAInterface *PDA;								// +0xD0 (the constructor's)  // NAME 2: what it is
	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0xD4 ('TSI04A'; FAIL_IF '!InterfaceMesh')  // NAME 5 assert: ui_pda_cargo.cpp l.118
	UIMeshBttnClass *Buttons5[NUM_BUTTONS];			// +0xD8 ('BUTTON01' vault, 'BUTTON02' equipment, 'BUTTON03' sort / reverse, 'EXIT')  // NAME 1: neutral (the base has Buttons)
	RefCountPtr<ComboboxInterface> Filter;				// +0xEC ('filter', 'Combo01'; the items 0xB83834)  // NAME 3 agree qwen+sonnet: its sub-object's name
	GadgetInvSlider *Slider;							// +0xF0 (gadget 19)  // NAME 3 agree qwen+sonnet: its type's file
	int SortIndex;										// +0xF4 (0..2: 'Inv_Sort%d_Name'; the option 'Inv_Sort_Cargo')  // NAME 3 agree qwen+sonnet: what it holds
	bool SortReverse;									// +0xF8 (the option 'Inv_Sort_Cargo_Reverse')  // NAME 3 agree qwen+sonnet: the option's
	std::string FilterName;								// +0xFC (the option 'Inv_Filter_Cargo')  // NAME 2: the option's
};

#endif // UI_PDA_CARGO_H
