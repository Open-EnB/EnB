// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL, D137: the client holds no string of this file; notes in gd_screen.cpp)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_SCREEN_H  // NAME 2 [gd_screen.h]: after its one class, ScreenGadget; the link order puts the file between gd_robj.cpp and gd_scut_proxy.cpp
#define GD_SCREEN_H

#include "gadget.h"

// A gadget over the whole screen, sorted last (0x40 bytes, table 0xAFAB64)
class ScreenGadget : public Gadget2DClass  // NAME 5 thunk confirmed; was FullScreenGadgetClass: 3 of 3 slots land, chance 5.0e-7 over 560 (NS 2026-12-04)
{
public:
	ScreenGadget(int arg);										// 0x66C8F0 (0, 0, 640, 480 and the argument to the base 0x660D30, then Set_Last_Sort_Group)  // NAME 5 thunk confirmed [arg 2]
	protected: virtual ~ScreenGadget(); public:					// +0x00 0x66C9A0 (deleting 0x66C970)  // NAME 5 thunk confirmed: protected virtual destructor (MAE; its scalar deleting destructor with it), NS-7 slots 3 of 3
};

#endif
