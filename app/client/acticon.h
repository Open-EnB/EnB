// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\acticon.h (name assumed from acticon.cpp, whose __FILE__ is
**	'e:\build\beta\G\app\Client\acticon.cpp'; the client holds no string of this header)
**
**	action.ini's entries. The cockpit's warp button, once here too, is gd_warp.h's: its object ends before this file's
**	static initialiser 0x676510.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef ACTICON_H  // NAME 2 d24 [acticon.h]: header name assumed from the client's acticon.cpp
#define ACTICON_H

#include "icon.h"

template<class T> class VectorClass;

/*
**	One 'Action%04d' section of action.ini (table 0xAFBC48: the deleting destructor 0x676690), 0x18 bytes.
*/
class ActionIconClass : public IconClass  // NAME 5 thunk confirmed; was ActionClass
{
public:
	ActionIconClass(int id, INIClass &ini, char *section);	// 0x6765D0 (acticon.cpp line 15's assert)  // NAME 5 thunk probable [id 1, ini 1, section 1]: char * on order
	virtual ~ActionIconClass();  // NAME 2 builder: 0x6766C0 (deleting 0x676690)

	static VectorClass<ActionIconClass *> Actions;	// 0xBE6000 (table 0xAFBC2C): action.ini's sections by number; a class static member by its guarded atexit destructor 0x676550 (guard 0xBE6010)  // NAME 2 builder: what Load_Actions 0x6766E0 fills

	unsigned char Group;								// +0x14 ('Group', 0..255 by the assert's 'group')  // NAME 3 agree qwen+sonnet: the INI entry and the assert
};

void Load_Actions(const char *filename);	// 0x6766E0: 'action.ini'  // NAME 3 agree qwen+sonnet [filename 2 builder]; was Unknown_6766E0
void Unload_Actions();	// 0x676A00: Load_Actions undone  // NAME 3 agree qwen+sonnet; was Unknown_676A00
int Get_Action_Count();	// 0x676A50: the entries' count (extern with no caller in the client: declared for other files)  // NAME 3 agree qwen+sonnet; was Unknown_676A50

#endif
