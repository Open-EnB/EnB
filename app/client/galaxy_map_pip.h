// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\galaxy_map_pip.h (name assumed from galaxy_map_pip.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\galaxy_map_pip.cpp'; the client holds no string of this header)
**
**	The galaxy map picture-in-picture: the map's renderer and a focal point the camera eases between two
**	others, over a map PIP (map_pip.h). Constructor 0x53F390, table 0xAEEE94, 0x11C bytes.
**	Callers: ui_starmap.cpp's 0x7C63D0 news it and 0x7C8980 runs it, gd_galaxy_map.cpp's gadget steers it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GALAXY_MAP_PIP_H  // NAME 2 d24 [galaxy_map_pip.h]: header name assumed from the client's galaxy_map_pip.cpp
#define __GALAXY_MAP_PIP_H

#include "always.h"
#include "ref_ptr.h"
#include "vector2.h"
#include "sphere.h"
#include "matrix3d.h"
#include "map_pip.h"
#include "galaxy_map_focal_point.h"
#include "galaxy_map_render.h"

class GalaxyMapClient;
class SceneClass;

// gd_galaxy_map.cpp's gadget, which slot +0x18 news (the blank lines keep the inline asserts below on their lines, D25)
#include "gd_galaxy_map.h"











class GalaxyMapPIPClass : public MapPIPClass  // NAME 5 thunk confirmed
{
public:
	GalaxyMapPIPClass(SpaceClientClass *client);					// 0x53F390  // NAME 3 agree qwen+sonnet [client]: neutral
	virtual ~GalaxyMapPIPClass();						// +0x00 0x53F540 (deleting 0x53F510)
	virtual bool Unknown_04(const RefCountPtr<InterfaceMemberClass> &iface_ptr, const RefCountPtr<RenderObjClass> &vp, int arg);	// +0x04 0x53F770  // NAME 1 neutral [iface_ptr 1, vp 1, arg 1]
	virtual bool Unknown_08();							// +0x08 0x53F7E0
	virtual bool Activate(bool on);					// +0x0C 0x53F800  // NAME 5 thunk probable [on 1] ; was Unknown_0C
	virtual GadgetClass *Unknown_18();					// +0x18 0x53F6F0 (news the 0x50-byte gadget 0x668E30)
	virtual void Unknown_1C(bool modified);					// +0x1C 0x53F920 (the grid in or out of the scene)  // NAME 1 neutral [modified 2]: a different action per map (grid, coordinates mode); thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)
	virtual void Unknown_20(bool modified) { Unknown_5404E0(false); }					// +0x20 0x53F4F0  // NAME 1 neutral [modified 2]: the starmap's re-centre, the galaxy map's reset; thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)
	virtual void Unknown_24(bool modified);					// +0x24 0x5408B0 (FAIL_IF '!map': toggles the map's ShowAll and says so)  // NAME 1 neutral [modified 2]: a different toggle per map (ShowAll, label mode); thunk misses; modified: ui_starmap.cpp's modifier keys held (Unknown_BE5F34 & 0x70)

	void Unknown_53F9E0();								// 0x53F9E0 (per frame: the ease, the renderer; ui_starmap.cpp's 0x7C8980)
	void Unknown_53FCA0(float arg);						// 0x53FCA0 (ui_starmap's 0x7C8980, gd_galaxy_map's 0x669460)  // NAME 1 [arg]: neutral
	void Unknown_53FD10(const Vector2 &arg);			// 0x53FD10 (gd_galaxy_map's 0x668F20, 0x6693A0)  // NAME 1 [arg]: neutral
	void Unknown_53FD60(const Vector2 &arg);			// 0x53FD60 (gd_galaxy_map's 0x668F20, 0x6692E0)  // NAME 1 [arg]: neutral
	void Unknown_53FDA0(bool arg);						// 0x53FDA0 (gd_galaxy_map's 0x668F20)  // NAME 1 [arg]: neutral
	bool Unknown_53FE10();								// 0x53FE10 (gd_galaxy_map's 0x668F20: the renderer's 0x7A6A70, tail-called)
	void Unknown_53FE30();								// 0x53FE30 (loads the background and the grid)
	void Unknown_5404E0(bool arg);						// 0x5404E0  // NAME 1 [arg]: neutral
	void Unknown_5406A0(const SphereClass &sphere, float angle);	// 0x5406A0 (where the ease goes)  // NAME 2 [sphere]: Center, then Radius / tan(fov / 2)  // NAME 1 [angle]: what it does with it
	GalaxyMapRendererClass *Get_Renderer() { return(Renderer); }	// (inline)  // NAME 2 builder: what it returns
	bool Debug;											// +0x50 (-GALAXY_MAP_DEBUG)  // NAME 2: the command line's
	GalaxyMapRendererClass *Renderer;						// +0x54  // NAME 3 agree qwen+sonnet; was Render: what it holds
	GalaxyMapFocalPoint FocalPoint;				// +0x58 (the camera's, this frame)  // NAME 2: what it holds
	GalaxyMapFocalPoint Target;					// +0x94 (the ease's end)  // NAME 2: what it holds
	GalaxyMapFocalPoint Start;						// +0xD0 (the ease's start)  // NAME 2: what it holds
	float Ease;											// +0x10C (0 .. 1 while easing, else -1)  // NAME 2: what it holds
	float EaseSpeed;										// +0x110 (0x5406A0: 0.001)  // NAME 3 agree qwen+sonnet; was EaseRate: what it holds
	RefCountPtr<RenderObjClass> GalaxyBackground;		// +0x114  // NAME 5 assert: galaxy_map_pip.cpp l.357
	RefCountPtr<RenderObjClass> Grid;					// +0x118  // NAME 5 assert: galaxy_map_pip.cpp l.367
};

#endif // __GALAXY_MAP_PIP_H
