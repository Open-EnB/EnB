// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_resize.h (name assumed from gd_resize.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\gd_resize.cpp'; the client holds no string of this header)
**
**	gd_resize.cpp's drag handle: a model gadget that follows the pointer between two corners (table 0xAFA954,
**	0x8C bytes; constructor 0x66BA50, destructor 0x66BAF0). Its base is the model gadget that stays out of the
**	scene (constructor 0x675120, table 0xAFB870: gd_uimesh.h).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_RESIZE_H  // NAME 2 d24 [gd_resize.h]: header name assumed from the client's gd_resize.cpp
#define GD_RESIZE_H

#include "gd_robj.h"
#include "vector2.h"
#include "..\..\wwlib\ref_ptr.h"

#include "gd_uimesh.h"

class ResizeGadget : public UIMeshGadgetClass  // NAME 5: thunk order A, binary.md 5.11; NAME 2 d24 [ResizeGadget]: class-from-file (D24) for app\Client\gd_resize.cpp
{
public:
	ResizeGadget(const RefCountPtr<RenderObjClass> &robj);		// 0x66BA50 (mask 0x77)  // NAME 3 agree qwen+sonnet [robj]: neutral
	protected: virtual ~ResizeGadget(); public:										// +0x00 0x66BAF0 (deleting 0x66BAC0)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x66BB10 (FAIL_IF '!Peek_Render_Obj()' l.64: the drag)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
	virtual void Enable(bool on);									// +0x40 0x66BD60 (hidden while off)  // NAME 5 thunk [on 3 agree]: the base's / thunk order confirmed, binary.md 5.11
	void Unknown_66BDA0();												// 0x66BDA0 (+0x60 from the model's position)
	void Set_Min(float x, float y) { Unknown70.X = x; Unknown70.Y = y; }	// inline (ui_chat_window_split.cpp's set-up 0x5723B0 stores off the gadget)  // NAME 3 agree qwen+sonnet; was Set_Unknown70: neutral (D10)
	void Set_Unknown78(float x, float y) { Unknown78.X = x; Unknown78.Y = y; }	// inline (as Set_Min)  // NAME 1: neutral (D10)

	Vector2 Origin;													// +0x60: the origin (the model's x, y; 0x66BDA0)  // NAME 3 agree qwen+sonnet; was Unknown60: neutral (D10)
	Vector2 Unknown68;													// +0x68: the pointer from the origin, clamped to +0x70 .. +0x78  // NAME 1: neutral (D10)
	Vector2 Unknown70;													// +0x70: the low corner  // NAME 1: neutral (D10)
	Vector2 Unknown78;													// +0x78: the high corner  // NAME 1: neutral (D10)
	Vector2 GrabOffset;													// +0x80: the model's position less the pointer at the press  // NAME 3 agree qwen+sonnet; was Unknown80: neutral (D10)
	bool Unknown88;														// +0x88: dragging (set at the press, cleared at the release)  // NAME 1: neutral (D10)
};

#endif
