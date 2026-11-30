// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\nav_list_line_draw.h (name assumed from nav_list_line_draw.cpp,
**	whose __FILE__ is 'e:\build\beta\G\app\client\nav_list_line_draw.cpp' 0xB9EF98; the client holds no string
**	of this header)
**
**	A navigation path drawn as lines on the star map: the list a NavigationListBuilder built, one Line3D per leg,
**	drawn one more leg at a time (0x7B9DC0's 'lines_drawn < CurLine'). 0x40 bytes, no table; StarmapPIPClass's
**	constructor 0x7BF930 news two (TargetPath +0x8C, WarpPath +0x90).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __NAV_LIST_LINE_DRAW_H  // NAME 2 d24 [nav_list_line_draw.h]: header name assumed from the client's nav_list_line_draw.cpp
#define __NAV_LIST_LINE_DRAW_H

#include <vector>
#include "always.h"
#include "ref_ptr.h"
#include "vector3.h"

class SpaceClientClass;
class SceneClass;
class Unknown_466920Class;
class ClientObjectClass;
class NavigationListClass;
class NavigationListBuilder;

class NavListLineDrawClass  // NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\client\nav_list_line_draw.cpp
{
public:
	NavListLineDrawClass(SpaceClientClass *client, float width, int sort, const Vector3 &color, float opacity);	// 0x7B97F0  // NAME 3 agree qwen+sonnet [width 1 neutral, sort 1 neutral, color 1 neutral, opacity 1 neutral]: what 0x7B99C0 hands the lines (0x466920's arguments, +0x108)
	~NavListLineDrawClass();							// 0x7B98E0
	void Set_Path(ClientObjectClass *avatar, NavigationListBuilder *path, const RefCountPtr<SceneClass> &scene, bool arg);	// 0x7B99C0 (the path's lines made anew; StarmapPIPClass 0x7C0910)  // NAME 3 agree qwen+sonnet [avatar 1 neutral, path 1 neutral, scene 1 neutral, arg 1 neutral]; was Unknown_7B99C0: what 0x7C0910 passes
	void Clear();								// 0x7B9CD0 (the lines out of the scene and released; StarmapPIPClass 0x7C2D30)	// NAME 3 agree qwen+sonnet; was Unknown_7B9CD0
	void Update(int index);						// 0x7B9DC0 (FAIL_IF '!Client' l.137, '!sdata' l.149; G_ASSERTs l.172-210; StarmapPIPClass 0x7C0910)  // NAME 3 agree qwen+sonnet [index 3 agree]; was Unknown_7B9DC0: the list's Index that 0x7C0910 passes

	SpaceClientClass *Client;									// +0x00  // NAME 3 agree qwen+sonnet: 0x7B9DC0's FAIL_IF '!Client'
	ClientObjectClass *Avatar;						// +0x04 (0x7B99C0's avatar; 0x7B9CD0 clears it; 0x7B9DC0 draws only with it set)	// NAME 3 agree qwen+sonnet; was Unknown04
	NavigationListClass *List;							// +0x08 (the constructor news it; 0x7B99C0 copies the path into it)  // NAME 2: what it holds
	std::vector<RefCountPtr<Unknown_466920Class> > Lines;	// +0x0C (the lines: 0x7B9CD0 reads their +0x7C, the scene, directly)  // NAME 3 agree qwen+sonnet: 0x7B9DC0's G_ASSERT 'line == Lines.end()'
	int CurLine;										// +0x1C (0x7B99C0: the list's size, or 0)  // NAME 2 builder: 0x7B9DC0's G_ASSERT 'lines_drawn < CurLine'
	float Unknown20;									// +0x20 (0x7B9DC0 adds the frame time to it)
	RefCountPtr<SceneClass> Scene;						// +0x24 (0x7B99C0's scene)  // NAME 3 agree qwen+sonnet: what it holds
	Vector3 Color;										// +0x28  // NAME 3 agree qwen+sonnet: what the constructor's callers pass (green, red)
	float Opacity;										// +0x34 (0.5)  // NAME 3 agree qwen+sonnet: 0x466920's last argument
	float Width;										// +0x38 (0.75)  // NAME 3 agree qwen+sonnet: 0x466920's first argument
	int Sort;											// +0x3C (1, 2: the line's +0x108)  // NAME 3 agree qwen+sonnet: what the line keeps
};

#endif // __NAV_LIST_LINE_DRAW_H
