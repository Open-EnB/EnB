// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL, D137: a neutral name; notes in ui_pship.cpp)
**
**	A display over PlayerMFDInterface (ui_mfd.h) with three buttons 'face_button', 'target_button' and
**	'orient_button' (ids 6 / 7 / 8), each of which only says it is not implemented. Tables 0xAF5E60 / 0xAF5E54 /
**	0xAF5E48 / 0xAF5E34; nothing in the client makes one.
*/
#ifndef UI_PSHIP_H  // NAME 2 builder [ui_pship.h]; was unknown_5dd960.h: by convention from its class PlayerShipInterface (thunk order) and its place in retail's object order (between ui_proc and ui_pterm)
#define UI_PSHIP_H

#include "ui_mfd.h"

class UIViewClass;
class UIMeshClass;
class LayerClass;
class GadgetClass;

class PlayerShipInterface : public PlayerMFDInterface  // NAME 5 thunk confirmed; was Unknown5DD960Class: 7 of 8 slots land, chance 2.9e-15 over 1.29M (NS 2026-12-04)
{
public:
	PlayerShipInterface(UIViewClass *view, UIMeshClass *mesh, const LayerClass &layer);	// 0x5DD960  // NAME 5 thunk confirmed [view 2, mesh 2, layer 2]
	virtual ~PlayerShipInterface();						// 0x5DDAE0 (deleting 0x5DDAB0)  // NAME 5 thunk confirmed
	virtual void Activate();							// 0x5DDB20  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5DDB40	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5DDC20  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5DDB60 (ids 6 / 7 / 8: facing, tracking, orient)  // NAME 2 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual int Unknown_8C() { return(10); }			// +0x8C 0x5DDA90

	GadgetClass *Buttons[4];							// +0x188 (the constructor's [1..3]: face, target, orient)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif
