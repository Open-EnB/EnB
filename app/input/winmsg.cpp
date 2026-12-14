// Earth & Beyond client (reconstruction): app\input\winmsg.cpp (PROVISIONAL name). Notes at the end of the file.
#include "winmsg.h"
#include <windows.h>
#include "..\..\wwlib\slist.h"

// One handler of a message (8 bytes)
struct MessageHandlerData  // NAME 5 thunk A: binary.md 5.11
{
	MessageHandlerData(int message, int (*handler)(int, int)) : Message(message), Handler(handler) {}  // NAME 5 thunk confirmed [message 2, handler 2]

	int Message;					// +0x00  // NAME 3 agree qwen+sonnet: what it holds
	int (*Handler)(int, int);		// +0x04: called with (message, wParam, lParam)  // NAME 2: what it holds
};

// The list is a class's static member: the client destroys it through a guarded atexit function (0x42F8C0, guard 0xBDAAE4)
class MessageHandlerListClass	// NAME 2 builder: the holder of the handler list; the client has no name for it
{
public:
	static SList<MessageHandlerData> Handlers;	// 0xBDAAD8  // NAME 2 builder; was Unknown_BDAAD8
};

SList<MessageHandlerData> MessageHandlerListClass::Handlers;

void Unknown_42F940(int message, int (*handler)(int, int))
{
	MessageHandlerListClass::Handlers.Add_Head(new MessageHandlerData(message, handler));
}

// The head read into its own local first: the client copies it into the loop register and tests the copy, so Remove's HeadNode test stays
void Remove_Message_Handler(int message, int (*handler)(int, int))
{
	SLNode<MessageHandlerData> *head = MessageHandlerListClass::Handlers.Head();	// NAME 2 builder
	for (SLNode<MessageHandlerData> *node = head; node != NULL; node = node->Next()) {  // NAME 2 builder
		MessageHandlerData *entry = node->Data();  // NAME 2 builder
		if (entry->Message == message && entry->Handler == handler) {
			MessageHandlerListClass::Handlers.Remove(entry);
			delete entry;
			return;
		}
	}
}

int Unknown_42FBA0(int message, int wparam, int lparam)
{
	int result = -1;
	for (SLNode<MessageHandlerData> *node = MessageHandlerListClass::Handlers.Head(); node != NULL; node = node->Next()) {	// NAME 2 builder
		if (node->Data()->Message == message) {
			result = ((int (*)(int, int, int))node->Data()->Handler)(message, wparam, lparam);
		}
	}
	return result;
}
/*
**	Reconstruction notes
**
**	client.exe: the object after input.cpp's, 0x42F880-0x430450 (no __FILE__, no assert: the file's
**	name and its place beside w32kbd.cpp are provisional, D137): the list's dynamic initializer and
**	its atexit destructor 0x42F880 / 0x42F8C0, the add 0x42F940 and dispatch 0x42FBA0 exact, the
**	remove 0x42FAC0 exact (the head in its own local before the loop), then wwlib's SList<T> instances 0x42FBF0-0x430340 and the node
**	pool's Allocate_Object_Memory / Free_Object_Memory 0x430370 / 0x430450. Its statics are the
**	list 0xBDAAD8 (vtable, head 0xBDAADC, tail 0xBDAAE0) and its guard byte 0xBDAAE4: the destructor 0x42F8C0
**	tests and sets it, the initializer 0x42F880 does not, VC6's form for a class's static data member (IMB,
**	run 2026-12-09: a file static gave an unguarded destructor 16 bytes of slot shorter). The handlers are called with (message,
**	wParam, lParam) through the two-argument type the callers declare.
**	Forms that matched: 0x42F940 with the entry's constructor in the Add_Head call (new's null test
**	and Add_Head's merge; assigning the members after new keeps Add_Head out of line).
**	<windows.h> ahead of slist.h (builder YX3): the file is in the input /YX stretch and creates its
**	own precompiled header, whose inline bodies come out late by the inline functions ahead of them;
**	windows.h's put ~LockClass 0x42FCF0 (mutex.h) where the client has it. inpkeys.cpp fits with the same
**	first include; measured as 14-22 inline definitions ahead of mutex.h (pchorder.py variants). Not first:
**	<windows.h> then "winmsg.h" are w32window.cpp's leading lines, so in an alphabetical build this file
**	would use w32window's .pch (in place, no lag) and lose the fit; after "winmsg.h" it fits in both orders.
*/
