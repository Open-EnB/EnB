// Earth & Beyond client (reconstruction): the control keys' key list, InterfaceMemberClass +0x4C (client 0x721D50-0x722750).
// File PROVISIONAL (D137): no string; after interface_key_entry.cpp's object (to 0x721D3F). Notes at the end.
#include "control_key_list.h"
#include "interface_key_entry.h"

// 0x721D50
ControlKeyListClass::ControlKeyListClass()
{
}

// 0x721D80
ControlKeyListClass::~ControlKeyListClass()
{
	SLNode<KeyInfo> *next;  // NAME 2 builder
	for (SLNode<KeyInfo> *node = List.Head(); node != NULL; node = next) {  // NAME 2 builder
		KeyInfo *entry = node->Data();  // NAME 2 builder
		next = node->Next();
		List.Remove(entry);
		delete entry;
	}
}

// 0x721E60
void ControlKeyListClass::Add(const KernelEventClass &event, void *handler)
{
	List.Add_Head(new KeyInfo(event, (int)handler));
}

// 0x721EF0
void ControlKeyListClass::Remove(const KernelEventClass &event)
{
	SLNode<KeyInfo> *next;  // NAME 2 builder
	for (SLNode<KeyInfo> *node = List.Head(); node != NULL; node = next) {  // NAME 2 builder
		KeyInfo *entry = node->Data();  // NAME 2 builder
		next = node->Next();
		if (entry->Event.Key == event.Key) {
			List.Remove(entry);
			delete entry;
		}
	}
}

// 0x721F40
void ControlKeyListClass::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *iface)
{
	for (SLNode<KeyInfo> *node = List.Head(); node != NULL; node = node->Next()) {  // NAME 2 builder
		node->Data()->Activate(dispatcher, handler, iface);
	}
}

// 0x721F80
void ControlKeyListClass::Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *iface)
{
	for (SLNode<KeyInfo> *node = List.Head(); node != NULL; node = node->Next()) {  // NAME 2 builder
		node->Data()->Deactivate(dispatcher, iface);
	}
}

/*
**	Reconstruction notes
**
**	client.exe: ControlKeyListClass (control_keys_manager.h's ControlKeyListClass: Add 0x721E60,
**	Remove 0x721EF0), an SList of key entries (0x14 bytes).
**	0x721D50, 0x721D80, 0x721E60, 0x721EF0, 0x721F40, 0x721F80, 0x721FC0 exact. The entries' own functions
**	(0x721C70-0x721CF0) are interface_key_entry.cpp's: the client's <string> initialiser 0x721D20 closes their object
**	before 0x721D50, and this object has none (no <string> included).
**	File PROVISIONAL (D137: no string; after interface_key_entry.cpp's object).
*/
