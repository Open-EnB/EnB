// Earth & Beyond client (reconstruction): SignalBaseClass, what SignalList and SignalMap share: the callback lists'
// own code (delete, emit, remove) and the iterators of the emits in progress, so that callbacks may connect and
// disconnect while their signal is emitted.
// PLACEMENT: provisional (D137): no __FILE__; client 0x4F7930-0x4F7EF0 in app/shared (after shipcust_desc.cpp), an object of its own
// that ends with its one template instance 0x4F7C50 and has no <string> guard (signal_base.h; the two dispatchers
// 0x4F7EF0 / 0x4F7F60 behind it are unknown_4f7ef0.cpp's).
#include "signal_base.h"


// @0x4F7930
SignalBaseClass::SignalBaseClass()
{
}


// @0x4F7960
SignalBaseClass::~SignalBaseClass()
{
}


// @0x4F79A0
void SignalBaseClass::Delete_All(CallbackList &list)
{
	for (CallbackList::iterator position = list.begin(); position != list.end(); ++position) {
		Invalidate(position);
		delete *position;
	}
	list.clear();
}


// @0x4F7A60
void SignalBaseClass::Emit_To(CallbackList &list, void *sender, const void *event, const type_info &sender_type, const type_info &event_type)
{
	CallbackList::iterator position = list.begin();
	while (position != list.end()) {
		SignalBaseClass::Callback *callback = *position;  // NAME 2 builder
		if (callback->Get_Event_Type() == event_type) {
			++position;
			ActiveIterators.push_back(&position);
			callback->Execute(sender, (void *)event);
			if (!Pop_Iterator()) {
				return;
			}
		} else {
			++position;
		}
	}
}


// @0x4F7B80
bool SignalBaseClass::Remove_From(CallbackList &list, const SignalBaseClass::Callback &callback)
{
	for (CallbackList::iterator position = list.begin(); position != list.end(); ++position) {
		if (callback.Is_Equal(**position)) {
			for (IteratorVector::iterator active = ActiveIterators.begin(); active != ActiveIterators.end(); ++active) {
				if (*active != NULL && **active == position) {
					++**active;
				}
			}
			delete *position;
			list.erase(position);
			return(true);
		}
	}
	return(false);
}
