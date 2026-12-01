// Earth & Beyond client (reconstruction): the control keys' key list, InterfaceClass +0x4C (client 0x721C70-0x721FC0).
// File PROVISIONAL (D137): no string; after control_keys_manager.cpp's container instances (to 0x721C00). Notes at the end.
#define __INTRFACE_MEMBERS	// intrface.h's members typed
#include "intrface.h"
#include "control_keys_manager.h"
#include "..\input\inpdsp.h"
#include "..\kernel\kernel.h"

// What InterfaceKeyListClass's list holds (0x14 bytes, 0x721E60 makes it with 0x721C70): a key event and its data
struct InterfaceKeyEntryStruct  // NAME 1: neutral (D10)
{
	InterfaceKeyEntryStruct(const KernelEventClass &event, int data);
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceClass *iface);	// 0x721CC0: its key pushed on the dispatcher  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, handler 1 neutral, iface 1 neutral]; was Unknown_721CC0: what 0x721F40 passes
	void Deactivate(InputDispatcherClass *dispatcher, InterfaceClass *iface);							// 0x721CF0: its key removed from the dispatcher	// NAME 3 agree qwen+sonnet; was Unknown_721CF0

	KernelEventClass Event;		// +0x00
	int Data;					// +0x10 (the handler's id: Add_Keys_To_List' handler)
};

#pragma auto_inline(off)	// 0x721CC0 / 0x721CF0 out of line: the client calls them from 0x721F40 / 0x721F80


// 0x721CC0
void InterfaceKeyEntryStruct::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceClass *iface)
{
	dispatcher->Unknown_429AF0(&Event, (InputActionClass *)handler, Data, iface);
}

// 0x721CF0
void InterfaceKeyEntryStruct::Deactivate(InputDispatcherClass *dispatcher, InterfaceClass *iface)
{
	dispatcher->Unknown_429D90(&Event, iface);
}

#pragma auto_inline(on)

// 0x721D50
ControlKeyListClass::ControlKeyListClass()
{
}

// 0x721D80
ControlKeyListClass::~ControlKeyListClass()
{
	SLNode<InterfaceKeyEntryStruct> *next;
	for (SLNode<InterfaceKeyEntryStruct> *node = List.Head(); node != NULL; node = next) {
		InterfaceKeyEntryStruct *entry = node->Data();
		next = node->Next();
		List.Remove(entry);
		delete entry;
	}
}

// 0x721E60 (the entry's constructor is defined after it: defined before, VC6 knows it can't throw and drops the new's EH state)
void ControlKeyListClass::Add(const KernelEventClass &event, void *handler)
{
	List.Add_Head(new InterfaceKeyEntryStruct(event, (int)handler));
}

#pragma auto_inline(off)	// the constructor 0x721C70 out of line: the client calls it from Add 0x721E60
// 0x721C70
InterfaceKeyEntryStruct::InterfaceKeyEntryStruct(const KernelEventClass &event, int data) :
	Event()
{
	Event = event;
	Data = data;
}
#pragma auto_inline(on)

// 0x721EF0
void ControlKeyListClass::Remove(const KernelEventClass &event)
{
	SLNode<InterfaceKeyEntryStruct> *next;
	for (SLNode<InterfaceKeyEntryStruct> *node = List.Head(); node != NULL; node = next) {
		InterfaceKeyEntryStruct *entry = node->Data();
		next = node->Next();
		if (entry->Event.Key == event.Key) {
			List.Remove(entry);
			delete entry;
		}
	}
}

// 0x721F40
void ControlKeyListClass::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceClass *iface)
{
	for (SLNode<InterfaceKeyEntryStruct> *node = List.Head(); node != NULL; node = node->Next()) {
		node->Data()->Activate(dispatcher, handler, iface);
	}
}

// 0x721F80
void ControlKeyListClass::Deactivate(InputDispatcherClass *dispatcher, InterfaceClass *iface)
{
	for (SLNode<InterfaceKeyEntryStruct> *node = List.Head(); node != NULL; node = node->Next()) {
		node->Data()->Deactivate(dispatcher, iface);
	}
}

/*
**	Reconstruction notes
**
**	client.exe: InterfaceKeyListClass (control_keys_manager.h's ControlKeyListClass: Add 0x721E60,
**	Remove 0x721EF0), an SList of key entries (0x14 bytes).
**	0x721C70, 0x721CC0, 0x721D50, 0x721D80, 0x721E60, 0x721EF0, 0x721F40, 0x721F80, 0x721FC0 exact; the constructor
**	0x721C70 is written after Add 0x721E60 so that Add keeps the client's EH state around the new.
**	File PROVISIONAL (D137: no string; after control_keys_manager.cpp's container instances).
*/
