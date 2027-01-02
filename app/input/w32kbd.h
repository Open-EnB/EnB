// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\input\w32kbd.h (name assumed from w32kbd.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\input\w32kbd.cpp')
**
**	The keyboard handler for the window's messages (vtable 0xAE7228, 4 bytes; its state is in
**	w32kbd.cpp's statics). Only what input.cpp uses so far; w32kbd.cpp is not rebuilt yet.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __W32KBD_H	// NAME 2 d24 [w32kbd.h]: header name assumed from the client's w32kbd.cpp
#define __W32KBD_H

#include "input.h"
#include "winmsg.h"

class Win32KeyboardHandlerClass : public KeyboardHandlerClass	// NAME 3 agree qwen+sonnet: after w32mouse.cpp's Win32MouseHandlerClass
{
public:
	Win32KeyboardHandlerClass(KeyQueueClass *queue);								// 0x430490	// NAME 3 agree qwen+sonnet
	virtual ~Win32KeyboardHandlerClass();											// 0x430600 (scalar deleting)
	virtual void Add_Message_Handlers();														// 0x430700  // NAME 2 builder: the base's; was Unknown_04
	virtual void Remove_Message_Handlers();														// 0x430750  // NAME 2 builder: the base's; was Unknown_08
	virtual bool Is_Key_Down(int key_code, int check_modifiers);							// 0x430CA0  // NAME 2 builder [key_code 2, check_modifiers 2]; was Unknown_0C
	virtual bool Set_Key_Repeat(bool enable);											// 0x4306D0	// NAME 5 thunk probable [enable 3 agree]; was Set_Repeat
};


#endif //__W32KBD_H
