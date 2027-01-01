// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\viewbttn.h (name assumed from viewbttn.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\viewbttn.cpp' (0xB91D5C); the client holds no string of this header)
**
**	The main view's full-screen mouse gadget (CockpitInterface::One_Time 0x57DD20 makes it with 0, 0, 640, 480 and
**	the main view): a right drag turns and tilts the avatar towards the pointer, with the option
**	'Cpit_ThrottleRightMouse' the pointer inside the screen's middle moves it forward; the pointer over an object
**	targets it (the avatar: the camera block). 0x5C bytes; constructor 0x6B56A0, table 0xAFE0C4 (30 slots),
**	deleting destructor 0x6B57D0, destructor 0x6B5800.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef VIEWBTTN_H  // NAME 2 d24 [viewbttn.h]: header name assumed from the client's viewbttn.cpp
#define VIEWBTTN_H

#include "gadget.h"

class MainViewClass;

// The drag's pointer on a grid (table 0xAFE0B8, 2 slots, 0x14 bytes; no destructor: the gadget's destructor frees it
// with a plain delete): slot +0x00 tells whether the pointer moved to another cell
class UnknownAFE0B8Class	// NAME 1: neutral (D10)
{
public:
	UnknownAFE0B8Class();								// (inline in viewbttn.cpp: its assert folds away and leaves the new's EH frame)  // NAME 1: neutral (D10): the class's
	virtual bool Unknown_00(unsigned time, float x, float y);	// +0x00 0x6B5ED0 (G_ASSERTs 'x >= 0.0f && x <= 1.0f' l.389, 'y >= ...' l.390: the cell of x / +0x0C, y / +0x10)  // NAME 1 [time, x, y]: what the gadget passes (the client's +0x10BC)
	virtual void Unknown_04();							// +0x04 0x6B5FB0 (no cell)

	int Unknown04;										// +0x04 (the cell's column, -1 none)
	int Unknown08;										// +0x08 (the cell's row, -1 none)
	float CellWidth;									// +0x0C (1/32: a cell's width)	// NAME 3 agree qwen+sonnet; was Unknown0C
	float CellHeight;									// +0x10 (1/32: a cell's height)	// NAME 3 agree qwen+sonnet; was Unknown10
};

class ViewButton : public Gadget2DClass  // NAME 5 thunk confirmed; was ViewButtonClass: 3 of 3 slots land, chance 7.2e-08 (FS 2026-12-04)
{
public:
	ViewButton(int x, int y, int width, int height, MainViewClass *view);	// 0x6B56A0 (mask 0xFF)  // NAME 3 agree qwen+sonnet [x 1 neutral, y 1 neutral, width 1 neutral, height 1 neutral, view 1 neutral]: what the cockpit passes (0, 0, 640, 480)
	virtual ~ViewButton();							// +0x00 0x6B5800 (the option saved; 0x6B57D0)  // NAME 5 thunk confirmed
	virtual GadgetClass *As_ViewButton() { return(this); }	// +0x18 0x6B57B0  // NAME 2 builder: answers itself; was Unknown_18
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x6B58A0 (FAIL_IF '!targeting' l.237)  // NAME 1 [event, x, y, mask]: GadgetClass's
	virtual bool Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x34 0x6B5E40 (the base's; unanswered, mask 0x44 to slot +0x2C)  // NAME 2 builder [event 2, x 1 neutral, y 1 neutral, mask 2]; was Unknown_34: GadgetClass's Clicked_On (RA's)

	bool Unknown_6B5E90();								// 0x6B5E90 (no caller: no throttle, or the cockpit's +0x144 set)  // NAME 1 neutral

	int Unknown40;										// +0x40 (the constructor leaves it)
	MainViewClass *View;								// +0x44 (its client +0x4C, radar +0x80, cockpit +0x1D0)  // NAME 2: what it holds
	bool ThrottleRightMouse;							// +0x48  // NAME 3 agree qwen+sonnet: the option 'Cpit_ThrottleRightMouse' it holds
	bool IsMovingForward;										// +0x49 (moving forward; the cockpit's 0x584A60 reads it)	// NAME 3 agree qwen+sonnet; was Unknown49
	bool IsTurning;										// +0x4A (turning)	// NAME 3 agree qwen+sonnet; was Unknown4A
	UnknownAFE0B8Class *Unknown4C;						// +0x4C
	int Unknown50;										// +0x50
	int Unknown54;										// +0x54
	float Unknown58;									// +0x58 (1)
};

UnknownAFE0B8Class *Unknown_6B5FD0();					// 0x6B5FD0 (no caller: a new UnknownAFE0B8Class)

class StarbaseViewClass;

// What 0x634140 news for the starbase interface's +0xB8 (0x44 bytes, constructor 0x6B6050, table 0xAFE174): a
// full-screen Gadget2DClass that keeps the view
class StarbaseViewButton : public Gadget2DClass	// NAME 5 thunk confirmed; was UIStarbaseGadget6B6050Class: constructor 0x6B6050, destructor 0x6B60F0 and ??_E 0x6B60C0 land (chance 3.3e-3 / 7.3e-4 / 1.5e-3)
{
public:
	StarbaseViewButton(int x, int y, int width, int height, StarbaseViewClass *view);	// 0x6B6050 (0, 0, 640, 480, the view)  // NAME 5 thunk confirmed [x 2, y 2, width 2, height 2, view 2]: what 0x634140 passes
	virtual ~StarbaseViewButton();				// 0x6B60F0 (deleting 0x6B60C0)	// NAME 5 thunk confirmed
	virtual GadgetClass *As_StarbaseViewButton() { return(this); }					// +0x1C 0x6B60A0 (itself)  // NAME 2 builder: answers itself; was Unknown_1C
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x6B6110 (a mask bit of its own, no event)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	virtual bool Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x34 0x6B6130 (bits 0x44 the base left: slot +0x2C, not handled)  // NAME 2 builder [event 2, x 1 neutral, y 1 neutral, mask 2]; was Unknown_34: GadgetClass's Clicked_On (RA's)

	StarbaseViewClass *View;							// +0x40	// NAME 3 agree qwen+sonnet; was Unknown40
};

#endif // VIEWBTTN_H
