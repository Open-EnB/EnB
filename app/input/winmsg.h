// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	PROVISIONAL file name (D10, interim placement D137): the object between input.cpp and w32kbd.cpp
**	(0x42F880-0x430450) has no __FILE__.
**
**	The window-message handler list: the main window's procedure (0x431DE0) asks it first; a
**	handler's result other than -1 is the message's result.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __WINMSG_H	// NAME 1 [winmsg.h]: provisional file name (D10)
#define __WINMSG_H

// One handler of a message (8 bytes)
struct MessageHandlerData  // NAME 5 thunk A: binary.md 5.11
{
	MessageHandlerData(int message, int (*handler)(int, int)) : Message(message), Handler(handler) {}  // NAME 5 thunk confirmed [message 2, handler 2]

	int Message;					// +0x00  // NAME 3 agree qwen+sonnet: what it holds
	int (*Handler)(int, int);		// +0x04: called with (message, wParam, lParam)  // NAME 2 builder [Handler 2]: what it holds
};

void Unknown_42F940(int message, int (*handler)(int, int));	// 0x42F940: adds a window-message handler  // NAME 1 [Unknown_42F940, message, handler]: as main_client.cpp
void Remove_Message_Handler(int message, int (*handler)(int, int));	// 0x42FAC0: removes it  // NAME 3 agree qwen+sonnet [message 1 neutral, handler 1 neutral]; was Unknown_42FAC0: as main_client.cpp
int Unknown_42FBA0(int message, int wparam, int lparam);	// 0x42FBA0: the last handler's result, -1 when none takes it  // NAME 1 [Unknown_42FBA0, message, wparam, lparam]: neutral (D10)

#endif //__WINMSG_H
