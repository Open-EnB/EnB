// Earth & Beyond client (reconstruction): one entry of the control keys' key list (client 0x721C70-0x721D3F).
// File PROVISIONAL (D137): no string; its own object, closed by <string>'s initialiser 0x721D20. Notes at the end.
#include "interface_key_entry.h"
#include "..\input\inpdsp.h"

// 0x721C70
InterfaceKeyEntryStruct::InterfaceKeyEntryStruct(const KernelEventClass &event, int data) :
	Event()
{
	Event = event;
	Data = data;
}

// 0x721CC0
void InterfaceKeyEntryStruct::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *iface)
{
	dispatcher->Unknown_429AF0(&Event, (InputActionClass *)handler, Data, iface);
}

// 0x721CF0
void InterfaceKeyEntryStruct::Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *iface)
{
	dispatcher->Unknown_429D90(&Event, iface);
}

/*
**	Reconstruction notes
**
**	The object 0x721C70-0x721D3F: the entry's constructor, Activate and Deactivate, closed by <string>'s initialiser
**	0x721D20 (the guard 0xC416FC, atexit 0x42B320), which sits before control_key_list.cpp's first function 0x721D50:
**	the list's object has its own run (0x721D50-0x722750, no initialiser). In their own file these three are what
**	the client's control_key_list.cpp sees: Add 0x721E60 calls the constructor out of line and keeps the new's EH
**	state (it can't know the constructor can't throw), 0x721F40 / 0x721F80 call Activate / Deactivate out of line.
**	File PROVISIONAL (D137: no string; the initialiser boundary above).
*/
