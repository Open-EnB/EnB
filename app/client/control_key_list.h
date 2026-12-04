// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	File PROVISIONAL (D137), as control_key_list.cpp (client 0x721D50-0x722750, no string).
**
**	The key list of a screen (InterfaceMemberClass +0x4C): the key events a screen answers and the
**	handler id of each. ControlKeysManager::Add_Keys_To_List / Remove_Keys_From_List fill it from the user's key
**	mappings; the screens add their fixed keys (Escape_Text, Return) themselves. The keys are the
**	kernel's input events (kernel.h's KernelEventClass, 16 bytes): the entry 0x721C70 copies one
**	whole and hands it to the input dispatcher (0x429AF0 / 0x429D90).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __CONTROL_KEY_LIST_H  // NAME 2 d24 [control_key_list.h]: header name assumed from control_key_list.cpp (PROVISIONAL)
#define __CONTROL_KEY_LIST_H

#include "slist.h"
#include "..\kernel\kernel.h"	// KernelEventClass

class InputDispatcherClass;
class RefCountClass;
class InterfaceMemberClass;
struct InterfaceKeyEntryStruct;

class ControlKeyListClass  // NAME 3 agree qwen+sonnet: neutral (D10): the screen's key list Add_Keys_To_List / Remove_Keys_From_List fill ('keylist')
{
public:
	ControlKeyListClass();																	// 0x721D50	// NAME 3 agree qwen+sonnet
	~ControlKeyListClass();																	// 0x721D80
	void Add(const KernelEventClass &event, void *handler);									// 0x721E60  // NAME 2: describes what it does
	void Remove(const KernelEventClass &event);												// 0x721EF0  // NAME 3 agree qwen+sonnet: describes what it does
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *iface);	// 0x721F40 (activated)  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, handler 1 neutral, iface 1 neutral]; was Unknown_721F40: what intrface.cpp passes
	void Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *iface);			// 0x721F80 (deactivated)  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, iface 1 neutral]; was Unknown_721F80: what intrface.cpp passes

	SList<InterfaceKeyEntryStruct> List;													// +0x00 (0x0C bytes)
};
typedef ControlKeyListClass InterfaceKeyListClass;

#endif //__CONTROL_KEY_LIST_H
