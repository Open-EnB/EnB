// Earth & Beyond client (reconstruction): app\client\unknown_5b7ab0.h, the menu window of the view at SpaceClientClass +0x1358
// (interim placement, D137: the client's object 0x5B7AB0-0x5B8120 has no __FILE__ string; file name provisional,
// NAME 1). Moved out of sclient.h, which includes it.

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __UNKNOWN_5B7AB0_H  // NAME 1 [unknown_5b7ab0.h]: interim placement (D137)
#define __UNKNOWN_5B7AB0_H

#include "ui_mesh_interface.h"

// the interface object of the view at SpaceClientClass +0x1358 (0xAC bytes, tables 0xAF30A8 / 0xAF309C / 0xAF3090): the mesh
// mu01 and its five option buttons MU01A.OPTION1..5 (ids 1..5), with the animations mu01a.mu01-idl / -on / -o1..o5
class MenuInterfaceClass : public MeshInterfaceClass	// NAME 3 agree qwen+sonnet; was Unknown5B7AB0Class: neutral (D10)
{
public:
	MenuInterfaceClass(UIViewClass *view, LayerClass &layer);	// 0x5B7AB0 (0x514E70 passes its view and a layer of the base's +0x1C / +0x20; the mesh made after the base)  // NAME 5 thunk probable [view 2 builder, layer 2 builder]: what 0x514E70 passes: ctors take a non-const LayerClass &, 7 of 21 slots, chance 9.0e-21 (sigpass family)
	virtual ~MenuInterfaceClass();						// +0x00 0x5B7BA0 (deletes the mesh first; the deleting destructor 0x5B7B70)
	virtual void One_Time();							// +0x54 0x5B7C40 (the five option buttons, then slot +0x10)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5B7EE0 (the base's under a sort scope, then the idle and on animations)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5B7FA0 (the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5B80B0 (the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5B7FC0 (keys 1..5: that option's animation, then the on one; false)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
};

#endif //__UNKNOWN_5B7AB0_H
