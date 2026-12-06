// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ctrngadg.h (name assumed from ctrngadg.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\ctrngadg.cpp' (0xB76294); the client holds no string of this header)
**
**	The cockpit's full-screen gadget (CockpitInterface::One_Time 0x57DD20 makes it with 0, 0, 640, 480 and its
**	client, 0x57E014): a deactivation gadget whose pointer drags turn the camera (camera_manager.cpp's
**	0x79B370-0x79B410) and whose wheel zooms it. 0x50 bytes; constructor 0x50A850, table 0xAECDE4 (29 slots:
**	GadgetClass's one-line slots 0x50A8C0-0x50AAC0 are emitted in this object), deleting destructor 0x50AAE0,
**	destructor 0x50AB10.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CTRNGADG_H  // NAME 2 d24 [ctrngadg.h]: header name assumed from the client's ctrngadg.cpp
#define CTRNGADG_H

#include "gadget.h"

class ClientClass;

class CockpitCameraGadgetClass : public RectangleGadgetClass  // NAME 3 agree qwen+sonnet; was CtrnGadgetClass: (2 d24) / class-from-file (D24) for app\client\ctrngadg.cpp
{
public:
	CockpitCameraGadgetClass(int x, int y, int width, int height, ClientClass *client);	// 0x50A850 (mask 0x1080)  // NAME 2 builder [x 1, y 1, width 1, height 1, client 1]: what the cockpit passes (0, 0, 640, 480)
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x50ABC0 (assert 'false' line 162: the wheel; drags turn the camera)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
	virtual bool Is_Over(float x, float y);							// +0x30 0x50AB30 (the base's hit test; with +0x44 set, Alt off and Shift or Ctrl down)  // NAME 1 [x, y]: GadgetClass's  // NAME 2 d24: override of the NAME 5 virtual

	ClientClass *Client;										// +0x40 (slot +0x2C: its slot +0x18's)  // NAME 3 agree qwen+sonnet: neutral (D10), as InterfaceMemberClass's +0x40
	bool Unknown44;														// +0x44 (the constructor sets it; slot +0x30 tests it)
	float LastX;													// +0x48 (slot +0x2C: the last x)	// NAME 3 agree qwen+sonnet; was Unknown48
	float LastY;													// +0x4C (slot +0x2C: the last y)	// NAME 3 agree qwen+sonnet; was Unknown4C
};

#endif // CTRNGADG_H
