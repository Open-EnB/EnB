// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_dynamicwindow.h (name assumed from gd_dynamicwindow.cpp,
**	whose __FILE__ is 0xB8CF58; the client holds no string of this header)
**
**	gd_dynamicwindow.cpp's gadget: a button gadget over a dynamic window's model (FAIL_IF '!DynamicObject'
**	l.61). Table 0xAF9FD4, 0x6C bytes; constructors 0x668860 / 0x6689C0, destructor 0x668B20 (deleting
**	0x668990). The message box (unknown_msgbox.cpp) makes one over its window and one per option.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_DYNAMICWINDOW_H  // NAME 2 d24 [gd_dynamicwindow.h]: header name assumed from the client's gd_dynamicwindow.cpp
#define GD_DYNAMICWINDOW_H

#include "gd_uimesh.h"
#include "..\..\wwlib\ref_ptr.h"

class RenderObjectDynamicWindow;

class DynamicWindowGadgetClass : public UIMeshBttnClass  // NAME 3 agree qwen+sonnet: class-from-file (D24) for app\Client\gd_dynamicwindow.cpp
{
public:
	DynamicWindowGadgetClass(const RefCountPtr<RenderObjectDynamicWindow> &object, unsigned int mask, unsigned int flags, bool highlight);	// 0x668860  // NAME 3 agree qwen+sonnet [object 1 neutral, mask 1 neutral, flags 1 neutral, highlight 1 neutral]: the base's and what it does
	DynamicWindowGadgetClass(RenderObjectDynamicWindow *object, unsigned int mask, unsigned int flags, bool highlight);	// 0x6689C0 (the message box passes 0x55, 3)  // NAME 1 [object, mask, flags, highlight]: the base's and what it does
	virtual ~DynamicWindowGadgetClass();								// +0x00 0x668B20 (deleting 0x668990)  // NAME 5 thunk confirmed: public virtual destructor (??1DynamicWindowGadgetClass@@UAE)
	virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator) { return(NULL); }	// +0x24 0x668970  // NAME 2 builder [position 2, frame 2, indicator 2]: GadgetClass's; was Unknown_24
	virtual bool Is_Over(float x, float y);							// +0x30 0x668C80 (FAIL_IF '!DynamicObject': the pointer inside the window's bounds)  // NAME 5 thunk confirmed [x 1, y 1]

	void Set_Dynamic_Object(const RefCountPtr<RenderObjectDynamicWindow> &object);	// 0x668BE0 (the window's model becomes the gadget's)  // NAME 1 [Set_Dynamic_Object, object]: the FAIL_IF's DynamicObject

	RefCountPtr<RenderObjectDynamicWindow> DynamicObject;						// +0x64 (FAIL_IF '!DynamicObject' l.61)  // NAME 5 assert: gd_dynamicwindow.cpp l.61
	bool Highlight;														// +0x68 (0.6 grey, white while the pointer is over it)  // NAME 3 agree qwen+sonnet: what it does
};

#endif
