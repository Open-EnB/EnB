// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\input\w32mouse.h (name assumed from w32mouse.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\input\w32mouse.cpp')
**
**	The mouse handler for the window's messages (vtable 0xAE7248, 4 bytes; the client's string
**	'Win32MouseHandlerClass: capturing mouse input.'). Only what input.cpp uses so far;
**	w32mouse.cpp is not rebuilt yet.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __W32MOUSE_H	// NAME 2 d24 [w32mouse.h]: header name assumed from the client's w32mouse.cpp
#define __W32MOUSE_H

#include "input.h"

class Win32MouseHandlerClass : public MouseHandlerClass
{
public:
	Win32MouseHandlerClass(KeyQueueClass *queue);									// 0x430D90
	virtual ~Win32MouseHandlerClass();												// 0x430EB0 (scalar deleting)
	virtual void Add_Message_Handlers();														// 0x430F50  // NAME 2 builder: the base's; was Unknown_04
	virtual void Remove_Message_Handlers();														// 0x4310E0  // NAME 2 builder: the base's; was Unknown_08
	protected: virtual void Get_Pixel_Pos(int *x, int *y); public:								// 0x431900  // NAME 5 thunk probable [x 1, y 1] ; was Get_Pixel_Position
	virtual void Get_Position(float *x, float *y);									// 0x431950
	virtual void Set_Pixel_Position(int x, int y);									// 0x431C30
	virtual void Set_Pos(float x, float y);									// 0x431B70  // NAME 5 thunk probable [x 1, y 1] ; was Set_Position
	virtual void Confine_Mouse();															// 0x431AA0  // NAME 5 thunk probable; was Update
};

#endif //__W32MOUSE_H
