// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL, D137: the client holds no string of this file; notes in gd_scut_proxy.cpp)
**
**	Two gadget classes of the run 0x66C8F0-0x66CBF0, between gd_robj.cpp and gd_selct.cpp:
**	  ScreenGadget   table 0xAFAB64, constructor 0x66C8F0, 0x40 bytes: a rectangle gadget over the whole
**	                          640 x 480 screen in the last sort group (no caller in the client)
**	  UIScutProxyGadgetClass  table 0xAFAC78, constructor 0x66C9C0, 0x80 bytes: the shortcut bar's proxy button
**	                          (ui_scut.cpp makes one a button, 'bttn_%d_%02d'), over gd_proxy.h's RObjProxyGadgetClass:
**	                          its table has that class's 0x66B510 / 0x66B5F0 / 0x66B690.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_SCUT_PROXY_H  // NAME 2 [gd_scut_proxy.h]: the link order puts the file between gd_robj.cpp and gd_selct.cpp; what it holds
#define GD_SCUT_PROXY_H

#include "gd_proxy.h"

class UIScutBarClass;

// A gadget over the whole screen, sorted last (0x40 bytes, table 0xAFAB64)
class ScreenGadget : public RectangleGadgetClass  // NAME 5 thunk confirmed; was FullScreenGadgetClass: 3 of 3 slots land, chance 5.0e-7 over 560 (NS 2026-12-04)
{
public:
	ScreenGadget(int arg);										// 0x66C8F0 (0, 0, 640, 480 and the argument to the base 0x660D30, then Set_Last_Sort_Group)  // NAME 5 thunk confirmed [arg 2]
	protected: virtual ~ScreenGadget(); public:					// +0x00 0x66C9A0 (deleting 0x66C970)  // NAME 5 thunk confirmed: protected virtual destructor (MAE; its scalar deleting destructor with it), NS-7 slots 3 of 3
};

// The shortcut bar's proxy button: shows the shortcut (an RenderObjGadgetClass) at its place on the bar (0x80 bytes, table 0xAFAC78)
class UIScutProxyGadgetClass : public RObjProxyGadgetClass  // NAME 3 agree qwen+sonnet: neutral (D10): after ui_scut.cpp, its maker
{
public:
	UIScutProxyGadgetClass(UIScutBarClass *owner, RenderObjClass *robj, const LayerClass &layer, unsigned int mask, int bttn_idx);	// 0x66C9C0 (ui_scut.cpp's 0x610F80: the bar, its 'bttn_%d_%02d' model, the layer, 0x55, the button)  // NAME 3 agree qwen+sonnet [owner 2 builder, robj 1 neutral, layer 1 neutral, mask 1 neutral, bttn_idx 2 builder]: the assert's 'Owner' / the base's / 0x611BD0's asserts
	virtual ~UIScutProxyGadgetClass();									// +0x00 0x66CA60 (deleting 0x66CA30)
	virtual UIScutProxyGadgetClass *As_UIScutProxyGadget() { return(this); }						// +0x14 0x66CA10 (inline; itself: 'are you a shortcut button')
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x66CA80 (the base's; bit 0 makes this the bar's active shortcut, bit 2 clears it)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C

	void Set_Shortcut(GadgetClass *gadget);								// 0x66CB20 (ui_scut_gadgets.cpp's Create_Shortcut 0x614360: the gadget onto the bar at this button, 0x611BD0)  // NAME 2: what it does; NAME 1 [gadget]: what 0x614360 passes
	void Unknown_66CB50();												// 0x66CB50 (ui_scut.cpp's 0x612430, every frame: the target's slot +0x84 with this button)
	static bool Can_Be_Shortcut(GadgetClass *gadget);					// 0x66CB80 (no caller: a model gadget with a model that is no shortcut button)  // NAME 2: what it answers; NAME 1 [gadget]: neutral

	UIScutBarClass *Owner;												// +0x78 (G_ASSERT 'ActiveShortcut->Owner == this' l.904 of ui_scut.cpp)  // NAME 2 builder: the assert's
	int ButtonIndex;														// +0x7C (the button on the bar: 0x66CB20 passes it as 0x611BD0's bttn_idx)  // NAME 3 agree qwen+sonnet; was BttnIdx: 0x611BD0's asserts' 'bttn_idx'
};

#endif
