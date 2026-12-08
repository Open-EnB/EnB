// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tasks\ (file name unknown; see tsk_menu.cpp)
**
**	MenuTask (its strings: 'MenuTask: accepting focus.', 'MenuTask: Starting Login Task.'): the
**	task between the movies and the login. As the focused task it hands itself event 0x43 every
**	cycle, which starts a LoginTaskClass, gives it the focus and removes the MenuTask; event 0x51
**	stops the kernel. Vtable 0xB04228, 0x10 bytes (docs/kernel-map.md 3).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TSK_MENU_H  // NAME 1 [tsk_menu.h]: as tsk_menu.cpp
#define TSK_MENU_H

#include "..\..\kernel\kernel.h"

class MainMenuTaskClass : public KernelTaskClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	MainMenuTaskClass();									// 0x76BC50 (the implicit destructor 0x76BCF0, scalar deleting 0x76BCC0)
	virtual bool Accept_Focus();						// +0x28 0x76BD10
	virtual bool Yield_Focus();							// +0x2C 0x76BD30: only once the login task is started
	virtual bool Should_Delete() { return true; }	// +0x44 0x76BC80	// NAME 5 thunk confirmed; was Delete_On_Remove
	virtual int Get_Run_Interval() { return 0; }			// +0x34 0x76BCA0	// NAME 3 agree qwen+sonnet; was Get_Interval
	virtual void Pre_Run();								// +0x38 0x76BD70: event 0x43 to Handle_Input

	void Handle_Input(KernelEventClass *event);			// 0x76BDB0  // NAME 2: what it does

	bool Done;											// +0x0C NAME 2: the login task is started (Yield_Focus)
};

#endif
