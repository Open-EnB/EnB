// Earth & Beyond client (reconstruction): an interface with a gauge of the avatar's height (client 0x515640-0x515A53).
// File and header names PROVISIONAL (D137): no string; between smouse.cpp (to 0x51562F, its last static
// initializer) and the dynawin.ini file at 0x515A60 (its INIClass's initializer, then 0x515AB0), before
// dynamic_window_background.cpp (0x515F00).
#ifndef UNKNOWN_515640_H
#define UNKNOWN_515640_H

#include "intrface.h"
#include "vector2.h"
#include "vector4.h"
#include "unknown_686010.h"

// What +0x84 points to: GaugeClass (unknown_686010.h, 0x686010-0x68672F)

// The interface (table 0xAED2B4; 0xAED2A8 at +0x04, 0xAED29C at +0x38): InterfaceMemberClass with slots +0x58 /
// +0x5C / +0x60 of its own. Nothing constructs it in client.exe (0x515640 has no caller and no reference).
class HeightGaugeInterfaceClass : public InterfaceMemberClass  // NAME 3 agree qwen+sonnet; was Unknown515640Class: neutral (D10)
{
public:
	HeightGaugeInterfaceClass(UIViewClass *view, SceneClass *scene);			// 0x515640  // NAME 3 agree qwen+sonnet [scene 2 builder, view 1 neutral]; was unknown: InterfaceMemberClass's (scene was int layer)
	virtual ~HeightGaugeInterfaceClass();										// 0x5157A0 (scalar deleting 0x515770; thunks 0x515A40 / 0x515A50)
	virtual void Activate();											// +0x58 0x515840: the gauge made, then InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();											// +0x5C 0x515930: the gauge deleted, then InterfaceMemberClass's	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();											// +0x60 0x515980: the gauge set to the avatar's height within the client's bounds  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses

	GaugeClass *Gauge;										// +0x84	// NAME 3 agree qwen+sonnet; was Unknown84
};

#endif
