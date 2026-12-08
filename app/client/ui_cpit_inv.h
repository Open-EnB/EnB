// Earth & Beyond client (reconstruction): app\client\ui_cpit_inv.h, the cockpit's inventory windows (the client's
// ui_cpit_inv.cpp per its FAIL_IFs, 'e:\build\beta\G\app\Client\ui_cpit_inv.cpp' at 0xB7EB18; this header's name is
// provisional, NAME 1, D137). Laid out from the constructor 0x5850E0 and the destructor 0x585210 (O15, 2026-11-13).
#ifndef UI_CPIT_INV_H  // NAME 1 [ui_cpit_inv.h]: provisional header name for ui_cpit_inv.cpp
#define UI_CPIT_INV_H

#include "ui_inv.h"

class SpaceClientClass;
class CockpitInterface;
class UIMeshClass;
class UIMeshBttnClass;
class GadgetInvSlider;	// gd_inv_slider.h's

// The cockpit's hulk (+0xC8, kind 2) and harvest (+0xCC, kind 4) windows (0xE4 bytes, tables 0xAF0E80 / 0xAF0E74 /
// 0xAF0E68): an inventory window on the model 'PSI09A' with its eight slots 'PSI09A.s%02d', the button X_SPECIALS
// (id 9: the cockpit's 0x581CE0) and a slider (id 10); its animation 'PSI09A.PSI09A-1' opens and closes it
class CockpitInventoryInterface : public InventoryInterface  // NAME 5 thunk confirmed; was UICpitInvClass: 7 of 8 slots land, chance 1e-15 (FS 2026-12-04)
{
public:
	CockpitInventoryInterface(CockpitInterface *cpit, SpaceClientClass *sclient, int kind);	// 0x5850E0 (the cockpit's 0x57DD20 passes 2 / 4)  // NAME 5 thunk confirmed [cpit 2, sclient 2, kind 2]
	virtual ~CockpitInventoryInterface();							// 0x585210 (deleting 0x5851E0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x585500 (the model, its slots, the button and the slider; FAIL_IF '!robj' l.102)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5852D0 (FAIL_IF '!View' l.76: the model into the view's scene, opened)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x585440 (closed, the model out of its scene, then InventoryInterface's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5857C0 (the animation's frame; the slider laid out when it ends, then InventoryInterface's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x585780 (9: the cockpit's 0x581CE0; 10: nothing)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_585840();								// 0x585840 (the animation turned: open / closed)  // NAME 1 neutral

	CockpitInterface *Cpit;									// +0xD0  // NAME 2: what it holds
	UIMeshClass *Mesh;								// +0xD4 ('PSI09A'; the destructor deletes it)  // NAME 3 agree qwen+sonnet; was UIMesh: its type
	UIMeshBttnClass *Unknown0D8;  // NAME 1 neutral: +0xD8 ('X_SPECIALS', id 9)
	GadgetInvSlider *Slider;							// +0xDC (id 10)  // NAME 3 agree qwen+sonnet: its type (as ui_pda_cargo.cpp's)
	bool Unknown0E0;									// +0xE0 (open: 0x585840 turns it)
	bool Unknown0E1;									// +0xE1 (the animation running: 0x5857C0 clears it at its end)
};

#endif
