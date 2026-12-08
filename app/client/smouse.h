// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Interim placement (D137): smouse.cpp's software mouse, out of tsk_login.h: the client's drag_mouse.obj has no <string>
**	initialiser, so it never saw tsk_login.h (tsk_game.h). tsk_login.h includes this header where the class stood.
*/
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SMOUSE_H	// NAME 1 [smouse.h]: neutral, what it declares (D10)
#define __SMOUSE_H


class RenderObjClass; class SceneClass; class ClientClass;
class SMouseDragClass;  // smouse.cpp's: what +0x2C holds (0x685190's class)
class LoginUnknown18Class	// NAME 1: neutral (D10): what LoginTaskClass +0x18 points to (smouse.cpp's software mouse)
{
public:
	LoginUnknown18Class(ClientClass *client);			// 0x514FE0 (0x30 bytes; SpaceClientClass::Init passes itself, LoginTaskClass 0)  // NAME 1 neutral [client 2]: what SpaceClientClass::Init passes
	~LoginUnknown18Class();								// 0x515030
	RenderObjClass *Create_Cursor_Model(int cursor);			// 0x515080: a Bitmap2DObjClass of the cursor's texture (0x515120 passes the cursor; ret 4, unread: +0x0C is)  // NAME 3 agree qwen+sonnet [cursor 3 agree]; was Unknown_515080: what 0x515120 passes
	int Set_Cursor(int cursor);						// 0x515120 (the constructor passes 1): the cursor set, the old one returned  // NAME 3 agree qwen+sonnet [cursor 3 agree]; was Unknown_515120: an index into mousetbl.cpp's table 0xBE7C70
	int Get_Cursor();								// 0x515320: the cursor (+0x0C)	// NAME 3 agree qwen+sonnet; was Unknown_515320
	SceneClass *Set_Scene(SceneClass *scene);					// 0x515340: the scene set, the old one returned  // NAME 3 agree qwen+sonnet [scene 3 agree]; was Unknown_515340: what the callers pass (the view's slot +0x3C)
	void Unknown_5153B0();								// 0x5153B0: hidden
	void Unknown_515400();								// 0x515400: shown again
	void Update();								// 0x515440: every LoginTaskClass::Run	// NAME 3 agree qwen+sonnet; was Unknown_515440
	bool Unknown_515510(SMouseDragClass *drag);			// 0x515510 (FAIL_IF '!drag')  // NAME 2 builder [drag]: the FAIL_IF's
	bool End_Drag(SMouseDragClass *drag);			// 0x5155A0 (FAIL_IF 'DragObject != drag')  // NAME 3 agree qwen+sonnet [drag 2 builder]; was Unknown_5155A0: the FAIL_IF's

	float Get_X() { return(Unknown14); }				// (inline: gutter_radar.cpp's 0x7B6E40 reads it through the FPU)  // NAME 3 agree qwen+sonnet: what it does
	float Get_Y() { return(Y); }				// (as Get_X)  // NAME 3 agree qwen+sonnet: what it does

	ClientClass *Unknown00;								// +0x00 (the constructor's argument)  // NAME 1 neutral: the constructor's client, unread
	RenderObjClass *CursorModel;							// +0x04: the cursor's model	// NAME 3 agree qwen+sonnet; was Unknown04
	SceneClass *Scene;								// +0x08: the scene it is in (the cursor model is Added to it)	// NAME 3 agree qwen+sonnet; was Unknown08
	int CursorIndex;										// +0x0C: the cursor (-1: none)	// NAME 3 agree qwen+sonnet; was Unknown0C
	int Unknown10;										// +0x10 (-1)
	float Unknown14;									// +0x14: the pointer's x (0..1)
	float Y;									// +0x18: the pointer's y	// NAME 3 agree qwen+sonnet; was Unknown18
	float HotSpotX;									// +0x1C: the hot spot's x offset (-1/640 per pixel)	// NAME 3 agree qwen+sonnet; was Unknown1C
	float Unknown20;									// +0x20: the hot spot's y offset (-1/480 per pixel)
	bool Unknown24;										// +0x24: hidden
	int NestingCount;									// +0x28 (ui_scut.cpp 0x6120E0 raises it around a shortcut's use)  // NAME 3 agree qwen+sonnet; was Unknown28: neutral (D10): +0x28 a nesting count (0x6120E0)
	SMouseDragClass *DragObject;						// +0x2C  // NAME 5 assert: smouse.cpp l.269
};

#endif
