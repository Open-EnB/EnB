// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\map_pip.h (name assumed from map_pip.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\map_pip.cpp'; the client holds no string of this header)
**
**	The base of the map picture-in-picture views. Constructor 0x6927C0, table 0xAFD078, 0x50 bytes.
**	Its first 0x34 bytes come from pip_scene.cpp's constructor 0x7BA9C0 (pip_scene.h).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __MAP_PIP_H  // NAME 2 d24 [map_pip.h]: header name assumed from the client's map_pip.cpp
#define __MAP_PIP_H

#include "always.h"
#include "ref_ptr.h"
#include "point.h"
#include "vector2.h"
#include "gadget.h"
#include "pip_scene.h"

class SpaceClientClass;
class InterfaceMemberClass;
class SimpleSceneClass;
class CameraClass;
class RenderObjClass;
class UIViewClass;
class StarmapIndicatorLineClass;

// The gadget a map PIP makes in slot +0x18: gd_pip_scene.h's PIPSceneGadget (0x66ACE0)
#include "gd_pip_scene.h"









class MapPIPClass : public PIPSceneClass  // NAME 5 thunk confirmed
{
public:
	MapPIPClass(SpaceClientClass *client, bool arg);				// 0x6927C0 (arg: the two 0x118-byte objects at +0x48 / +0x4C)  // NAME 1 [client, arg]: neutral
	virtual ~MapPIPClass();								// +0x00 0x692A60 (deleting 0x692A30)
	virtual bool Unknown_04(const RefCountPtr<InterfaceMemberClass> &iface, const RefCountPtr<RenderObjClass> &vp, int arg);	// +0x04 0x692B30 (FAIL_IF 'Interface', '!iface_ptr', '!vp', '!view', '!ViewportGadget'; arg: the gadget's id in the interface)  // NAME 2 builder [iface 2, vp 2, arg 1]: the FAIL_IFs' iface_ptr is its Peek
	virtual bool Unknown_08();							// +0x08 0x692D40 (FAIL_IF 'ViewportGadget')
	virtual bool Activate(bool on);					// +0x0C 0x692E00 (FAIL_IF '!Interface')  // NAME 5 thunk probable [on]; was Unknown_0C
	virtual bool Update_Viewport(const RefCountPtr<RenderObjClass> &vp);	// +0x10 0x692EF0 (0x53F770 passes the vp)	// NAME 5 thunk confirmed [vp 2]; was Unknown_10
	virtual void Unknown_14();							// +0x14 0x693000 (empty)
	virtual GadgetClass *Unknown_18() = 0;				// +0x18 pure (0x53F6F0)
	virtual void Unknown_1C(bool modified) {}				// +0x1C 0x6929D0 (empty; 0x53F920)  // NAME 1 neutral [Unknown_1C, modified 2]: a different action per map (grid, coordinates mode); thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)
	virtual void Unknown_20(bool modified) {}				// +0x20 0x6929F0 (empty; 0x53F4F0)  // NAME 1 neutral [Unknown_20, modified 2]: the starmap's re-centre, the galaxy map's reset; thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)
	virtual void Unknown_24(bool modified) {}				// +0x24 0x692A10 (empty; 0x5408B0)  // NAME 1 neutral [Unknown_24, modified 2]: a different toggle per map (ShowAll, label mode); thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)

	bool Is_Visible();								// 0x693020 (ViewportGadget's +0x49)	// NAME 3 agree qwen+sonnet; was Unknown_693020
	bool Is_Active();								// 0x693040 (+0x40; 0x7C8C20, 0x7C8DB0, 0x7C8E50, 0x7C91A0)  // NAME 5 thunk probable; was Unknown_693040: chance 0.0027 (SL, run 2026-12-04)

	SpaceClientClass *Client;									// +0x34 (0x6927C0's client)  // NAME 3 agree qwen+sonnet: neutral (D10): what it holds
	PIPSceneGadget *ViewportGadget;				// +0x38  // NAME 5 assert: map_pip.cpp l.121
	RefCountPtr<InterfaceMemberClass> Interface;				// +0x3C  // NAME 5 assert: map_pip.cpp l.105
	bool Unknown40;										// +0x40
	int SortLevel;										// +0x44	// NAME 3 agree qwen+sonnet; was Unknown44
	RefCountPtr<StarmapIndicatorLineClass> Unknown48;  // NAME 1 neutral: +0x48 (arg's: 0x7C3AC0)
	RefCountPtr<StarmapIndicatorLineClass> Unknown4C;  // NAME 1 neutral: +0x4C (arg's: 0x7C3AC0)
};

#endif // __MAP_PIP_H
