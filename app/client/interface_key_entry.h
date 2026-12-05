// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	File PROVISIONAL (D137), as interface_key_entry.cpp (client 0x721C70-0x721D3F, no string).
**
**	What the screen's key list (control_key_list.h's ControlKeyListClass) holds: one key event and the handler id
**	it was added with. interface_key_entry.cpp defines it; control_key_list.cpp makes, walks and deletes it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INTERFACE_KEY_ENTRY_H  // NAME 2 d24 [interface_key_entry.h]: header name assumed from interface_key_entry.cpp (PROVISIONAL)
#define __INTERFACE_KEY_ENTRY_H

#include "..\kernel\kernel.h"	// KernelEventClass

class InputDispatcherClass;
class RefCountClass;
class InterfaceMemberClass;

// What InterfaceKeyListClass's list holds (0x14 bytes, 0x721E60 makes it with 0x721C70): a key event and its data
struct InterfaceKeyEntryStruct  // NAME 1: neutral (D10)
{
	InterfaceKeyEntryStruct(const KernelEventClass &event, int data);	// 0x721C70  // NAME 2 builder [event 2 builder, data 1 neutral: the handler id Add passes]
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *iface);	// 0x721CC0: its key pushed on the dispatcher  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, handler 1 neutral, iface 1 neutral]; was Unknown_721CC0: what 0x721F40 passes
	void Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *iface);							// 0x721CF0: its key removed from the dispatcher	// NAME 3 agree qwen+sonnet [dispatcher 1 neutral, iface 1 neutral]; was Unknown_721CF0

	KernelEventClass Event;		// +0x00  // NAME 2 builder: the key event
	int Data;					// +0x10 (the handler's id: Add_Keys_To_List' handler)  // NAME 1 neutral: the handler id, a void * cast
};

#endif //__INTERFACE_KEY_ENTRY_H
