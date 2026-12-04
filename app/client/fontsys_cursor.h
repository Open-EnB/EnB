// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\fontsys_cursor.h (PROVISIONAL, after fontsys_cursor.cpp's
**	__FILE__ 'e:\build\beta\G\app\Client\fontsys_cursor.cpp' 0xB8FD0C; the client holds no string of this header)
**
**	fontsys_cursor.cpp's FontSysCursor: the edit boxes' text cursor, a Rectangle3DClass (0xFC bytes, vtable
**	0xAFC53C) drawn into a scene at a FontSys line's cursor position: an underline when inserting,
**	else a bar the line's height. textgadg.cpp's UnknownTextGadgetClass holds one (0x685680 makes it).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef FONTSYS_CURSOR_H  // NAME 2 d24 [fontsys_cursor.h]: the header of fontsys_cursor.cpp
#define FONTSYS_CURSOR_H

#include "rect3d.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\scene.h"

class InterfaceMemberClass;
class FontSys;

class FontSysCursor : public Rectangle3DClass  // NAME 5: thunk order A, binary.md 5.11; NAME 1 [FontSysCursor]: neutral (D10): what it is
{
public:
	FontSysCursor(InterfaceMemberClass *iface, const RefCountPtr<RenderObjClass> &unknown);	// 0x685860 (inlined in 0x685680; ret 8, unknown unused)  // NAME 3 agree qwen+sonnet [unknown 1, iface 2]: what it stores; neutral
	private: virtual ~FontSysCursor(); public:														// 0x685960  // NAME 5: thunk order confirmed, binary.md 5.11

	void Set_Scene(const RefCountPtr<SceneClass> &scene);						// 0x685A30 (taken out of its scene; the scene it is drawn into)  // NAME 3 agree qwen+sonnet [scene 3 agree]; was Unknown_685A30: what 0x6AB0F0 passes
	void Unknown_685AB0(const RefCountPtr<FontSys> &line, int cursorpos, bool insert, bool center);	// 0x685AB0: into the scene, at the line's cursor position  // NAME 2 [line]: the FAIL_IF's '!line'  // NAME 1 [cursorpos, insert, center]: what it does with them
	void Hide();															// 0x685DD0 (hidden: out of its scene)  // NAME 5: thunk order probable, binary.md 5.11

	RefCountPtr<SceneClass> Scene;													// +0xF4  // NAME 3 agree qwen+sonnet: what it holds
	InterfaceMemberClass *Interface;															// +0xF8: for the sort scope (local_interface_sort.cpp's 0x6E0E80)  // NAME 3 agree qwen+sonnet; was Iface: what it holds
};

RefCountPtr<FontSysCursor> Unknown_685680(InterfaceMemberClass *iface, const RefCountPtr<RenderObjClass> &unknown = NULL);	// 0x685680 (cdecl; the new cursor; unknown unused)  // NAME 3 agree qwen+sonnet [unknown 1, iface 2]: what 0x6AA810 passes

#endif
