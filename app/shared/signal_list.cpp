// Earth & Beyond client (reconstruction): SignalList (callbacks by the event's type) and the two function-local
// static dispatchers.
// PLACEMENT: provisional (D137): no __FILE__; client 0x4F8000-0x4F9350 in app/shared, an object of its own (SG: the two dispatchers
// 0x4F7EF0 / 0x4F7F60 precede <string>'s guard 0x4F7FD0, CRT entry 135, and are unknown_signalbase.cpp's): its template instances
// 0x4F8910-0x4F9320 follow SignalList::emit and precede SignalMap's constructor).
#include "unknown_signalbase.h"

#ifndef ENABLE_WWPROFILE
#define ENABLE_WWPROFILE
#endif
#include "wwprofile.h"


// @0x4F8000
SignalList::SignalList()
{
}


// @0x4F81E0
SignalList::~SignalList()
{
	for (SignalHashMap::iterator entry = Map.begin(); entry != Map.end(); ++entry) {
		Delete_All((*entry).second);
	}
	Map.clear();
}


// @0x4F84C0
void SignalList::Add(SignalBaseClass::Callback *callback)
{
	WWPROFILE("SignalList::Add");
	Map[(unsigned int)&callback->Get_Event_Type()].push_back(callback);
}


// @0x4F8650
bool SignalList::remove(const SignalBaseClass::Callback &callback)
{
	WWPROFILE("SignalList::remove");
	SignalHashMap::iterator entry = Map.find((unsigned int)&callback.Get_Event_Type());  // NAME 2 builder
	if (entry == Map.end()) {
		return(false);
	}
	CallbackList &list = (*entry).second;
	bool removed = Remove_From(list, callback);
	if (list.empty()) {
		Invalidate(list.end());
		Map.erase(entry);
	}
	return(removed);
}


// @0x4F8820
void SignalList::emit(void *sender, const void *event, const type_info &sender_type, const type_info &event_type)
{
	WWPROFILE("SignalList::emit");
	SignalHashMap::iterator entry = Map.find((unsigned int)&event_type);
	if (entry == Map.end()) {
		return;
	}
	Emit_To((*entry).second, sender, event, sender_type, event_type);
}
