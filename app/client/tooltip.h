// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tooltip.h (name assumed from tooltip.cpp, whose __FILE__
**	is 0xB91938; the client holds no string of this header)
**
**	ToolTipClass: the gadgets' tooltip window, UIViewClass +0x30 (uiview.cpp's Init 0x65A820 makes
**	it, Shutdown deletes it). 0x70 bytes; constructor 0x6AB320 ('TOOLTIPS', 'TOOLTIP_FONT'), destructor
**	0x6AB4D0. Its code is tooltip.cpp's (0x6AB320-0x6ABE90: the EH handlers 0xAC14A9-0xAC1533 run in one
**	block; the asserts '!Hides' line 181, 'CurGadget != gadget' line 210, 'lines > MAX_LINES' line 331).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TOOLTIP_H  // NAME 2 d24 [tooltip.h]: header name assumed from the client's tooltip.cpp
#define TOOLTIP_H

#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwmath\vector2.h"

class UIViewClass;
class FontSys;
class GadgetClass;
class DynamicWindowClass;
class DestroyGadgetEvent;

class ToolTipClass	// NAME 5: the client's RTTI (the receiver of the callback 0xAFDB28: MemberCallback<GadgetClass, ToolTipClass, ...>)
{
public:
	enum { MAX_LINES = 20 };	// NAME 3 agree qwen+sonnet: tooltip.cpp's assert 'lines > MAX_LINES' (0x6ABC60); the constructor makes 20 fonts

	ToolTipClass(UIViewClass *view);			// 0x6AB320 (Init 0x65A820 passes the view)  // NAME 1 [view]: what Init passes
	~ToolTipClass();							// 0x6AB4D0
	void Update();								// 0x6AB5B0 (UIViewClass's +0x14 0x65B470: every frame; the gadget under the pointer)	// NAME 3 agree qwen+sonnet; was Unknown_6AB5B0
	bool Show();								// 0x6AB850 (FAIL_IF '!Hides': one hide less, true when none is left)  // NAME 5 thunk confirmed: the client's anchored thunk 0x41190F; was Unknown_6AB850
	bool Hide();								// 0x6AB890 (one hide more, the gadget dropped; true for the first)  // NAME 5 thunk confirmed: the client's anchored thunk 0x40D607; was Unknown_6AB890
	void Play_Hover_Sound();								// 0x6AB8C0 (the delay restarted, +0x0D set; inlined in 0x6AB930)	// NAME 3 agree qwen+sonnet; was Unknown_6AB8C0
	void On_Destroy_Gadget(DestroyGadgetEvent *event, GadgetClass *gadget);	// 0x6AB8F0 (FAIL_IF 'CurGadget != gadget': the gadget destroyed)  // NAME 5 thunk probable [gadget 3 agree, event 1 neutral]; was On_Gadget_Destroyed
	void Set_Current_Gadget(GadgetClass *gadget);			// 0x6AB930 (the gadget under the pointer changed; the destructor passes NULL)  // NAME 3 agree qwen+sonnet [gadget 3 agree]; was Unknown_6AB930: what 0x6AB5B0 passes
	void Hide_Window();								// 0x6ABC10 (the window hidden; inline, in 0x6AB5B0 / 0x6AB930)	// NAME 3 agree qwen+sonnet; was Unknown_6ABC10
	void Show_Window();								// 0x6ABC60 (the window shown: the text split into Lines, FAIL_IF 'lines > MAX_LINES')	// NAME 3 agree qwen+sonnet; was Unknown_6ABC60
	protected: void Update_Position(); public:								// 0x6ABE90 (the window placed: at the pointer, or under the gadget's box)  // NAME 5 thunk probable; was Unknown_6ABE90

	UIViewClass *View;									// +0x00  // NAME 3 agree qwen+sonnet: what the constructor stores
	GadgetClass *CurGadget;								// +0x04 (0x6AB8F0's assert 'CurGadget != gadget')
	unsigned int ShowTime;								// +0x08 (Get_Milliseconds plus the delay: when the window shows)	// NAME 3 agree qwen+sonnet; was Unknown08
	bool Unknown0C;										// +0x0C (shown)
	bool Unknown0D;										// +0x0D (0x6AB8C0; the held-button check skipped)
	bool Unknown0E;										// +0x0E (the client's DebugMode while Alt (0x12) is down: the gadget's name for the text, Packet_0068 when it goes)
	bool NoDelayScale;										// +0x0F (set: the delay not scaled by 'Interface_Tooltip_Delay')	// NAME 3 agree qwen+sonnet; was Unknown0F
	int Hides;											// +0x10 (0x6AB850's assert '!Hides'; 0x6AB890 counts it up)
	RefCountPtr<DynamicWindowClass> Window;				// +0x14 (DynamicWindowClass "TOOLTIPS", 20; level 2)  // NAME 1 [Window]
	Vector2 Unknown18;									// +0x18 (the pointer where the gadget was found)
	FontSys *Lines[MAX_LINES];					// +0x20 (TOOLTIP_FONT each)  // NAME 3 agree qwen+sonnet: 'lines > MAX_LINES'
};

#endif
