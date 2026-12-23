// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\input\inpdsp.h (name assumed from inpdsp.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\input\inpdsp.cpp')
**
**	The input dispatcher (0x18 bytes): an SGI hash_map (100 buckets, D87) from an input event's
**	first dword (key and flags) to a stack of records; the top record's action takes the event.
**	LoginTaskClass +0x0C and SpaceClientClass +0x1270 own one; the interface list (intrlist.cpp) pushes and
**	removes records. tsk_login.h includes this header (its opaque char[0x18] copy went with
**	P-H18-1, 2026-11-03).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INPDSP_H  // NAME 2 d24 [inpdsp.h]: header name assumed from the client's inpdsp.cpp
#define __INPDSP_H

#include <string>
#include <hash_map.h>
#include "..\shared\g_assert.h"
#include "..\..\wwlib\refcount.h"
#include "..\kernel\kernel.h"

// What a record calls with its data when its key's event arrives (slot +0x08 after RefCountClass's two)
class InputActionClass : public RefCountClass	// NAME 1 [InputActionClass]: neutral (D10): the record's 'Action' (inpdsp.cpp's assert)
{
public:
	virtual bool Unknown_08(int data) = 0;			// +0x08: true when it took the event  // NAME 1 [Unknown_08]: neutral (D10)
};

// One entry of a key's stack (0x10 bytes, allocated by 0x429AF0)
struct InputActionRecord  // NAME 5 thunk confirmed: 8 of 13 slots; was InputRecordStruct
{
	InputActionRecord(void *owner, int data, InputActionClass *action) : Owner(owner), Data(data), Action(action), Next(NULL) { action->Add_Ref(); }	// NAME 1 neutral [owner 1 neutral, data 1 neutral, action 1 neutral]: constructor of InputActionRecord
	~InputActionRecord() { REF_PTR_RELEASE(Action); Next = NULL; }	// NAME 1 neutral: destructor of InputActionRecord

	void *Owner;						// +0x00: who pushed it (0x429D90 / 0x429E50 remove by it)  // NAME 3 agree qwen+sonnet: what it holds
	int Data;							// +0x04: passed to the action  // NAME 2: what it holds
	InputActionClass *Action;			// +0x08: the client's 'rec->Action' (counted reference)
	InputActionRecord *Next;			// +0x0C: the record below it  // NAME 2: what it holds
};

class InputDispatcherClass	// NAME 3 agree qwen+sonnet; was LoginUnknown0CClass: neutral (D10): what LoginTaskClass +0x0C points to (inpdsp.cpp)
{
public:
	InputDispatcherClass();																// 0x429630 (0x18 bytes)
	~InputDispatcherClass();																// 0x429800
	InputDispatcherClass(const InputDispatcherClass &src) : Stacks(src.Stacks) {}	// in class, never called: the client emits ~hash_map 0x42B340 last, behind the ctype $E, as a .pch header inline's implicit member  // NAME 2 builder [src 2]: the copy constructor  // PLACEMENT: provisional (D137): uncalled copy constructor by emission order alone
	bool Process_Event(KernelEventClass *event);										// 0x429A20: the top record's action takes the event  // NAME 3 agree qwen+sonnet; was Unknown_429A20: neutral (D10)
	bool Unknown_429AF0(KernelEventClass *event, InputActionClass *action, int data, void *owner);	// 0x429AF0: pushes a record (false: the owner has one)  // NAME 1 [Unknown_429AF0]: neutral (D10)
	bool Unknown_429D90(KernelEventClass *event, void *owner);							// 0x429D90: removes the owner's record of a key  // NAME 1 [Unknown_429D90]: neutral (D10)
	int Unknown_429E50(void *owner);													// 0x429E50: removes the owner's records of every key  // NAME 1 [Unknown_429E50]: neutral (D10)
	bool Unknown_429F60(InputActionRecord *stack, unsigned int key, void *owner);		// 0x429F60: removes the owner's record from a stack  // NAME 1 [Unknown_429F60, stack, key, owner]: neutral (D10)

	unsigned int Get_Key(KernelEventClass *event) const;							// 0x42A170: the key of an event, (Flags << 16) | Key (inlined at every client call)  // NAME 3 agree qwen+sonnet; was Unknown_42A170: neutral (D10)

	void Set_Stack(unsigned int key, InputActionRecord *stack) { Stacks[key] = stack; }	// inline only: 0x429AF0's push onto a stack  // NAME 3 agree qwen+sonnet [key 2, stack 2]: describes what it does

	std::hash_map<unsigned int, InputActionRecord *> Stacks;							// +0x00: 100 buckets  // NAME 2: what it holds
};

class INIClass;

KernelEventClass Unknown_42A1A0(INIClass &ini, const char *section, const char *entry);	// 0x42A1A0: a key event from an ini entry ('^', '$', '@' prefixes)  // NAME 1 [Unknown_42A1A0]: neutral (D10)
// KernelEventClass's Flags as the ini writer 0x42A410 reads them (bit fields: shr / test 1)
struct InputFlagsStruct		// NAME 3 agree qwen+sonnet: neutral (D10)
{
	unsigned short Unknown00 : 8;
	unsigned short Unknown08 : 1;	// 0x100: '$'
	unsigned short Unknown09 : 1;	// 0x200: '^'
	unsigned short Unknown0A : 1;	// 0x400: '@'
	unsigned short Unknown0B : 5;

	bool Is_08() const { return Unknown08; }	// NAME 1 [Is_08]: neutral (D10)
	bool Is_Ctrl() const { return Unknown09; }	// NAME 3 agree qwen+sonnet; was Is_09: neutral (D10)
	bool Is_0A() const { return Unknown0A; }	// NAME 1 [Is_0A]: neutral (D10)
};


bool Unknown_42A410(INIClass &ini, const char *section, const char *entry, const KernelEventClass &event);	// 0x42A410: writes a key event to an ini entry (INIClass::Put_String; no registry)  // NAME 1 [Unknown_42A410]: neutral (D10)

#endif //__INPDSP_H
