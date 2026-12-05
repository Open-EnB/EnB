// Earth & Beyond client (reconstruction): app\shared\observer.h, a subject's list of observers (the client's
// app\shared\observer.cpp per its assert; this header's name is provisional, NAME 1). Laid out from 0x49E890 / 0x49E950 /
// 0x49EAB0, UIMeshClass, which derives from the subject at +0x04 (UM1, UP1, 2026-11-07), and the observers' table
// 0xAEEA88 (the shortcut bar, bridge_int.cpp's interface and the 3-D movie view derive from it; L16, 2026-11-11).
#ifndef OBSERVER_H  // NAME 1 [observer.h]: provisional header name for observer.cpp
#define OBSERVER_H

#include "vector.h"

class ObserverSubjectClass;

// What a subject calls (4 bytes, table 0xAEEA88: slot +0x00 pure, +0x04 0x53B310, first emitted in bridge_int.cpp)
class ObserverClass	// NAME 1: neutral, after the file (D10)
{
public:
	virtual void Unknown_00(ObserverSubjectClass *subject, void *event) = 0;	// +0x00: an event (0x49EAB0)  // NAME 1 [subject, event]: neutral
	virtual void Unknown_04(ObserverSubjectClass *subject);		// +0x04 0x53B310: the subject going away: out of its list (0x49EA60's assert)  // NAME 1 [subject]: neutral
};

// 0x18 bytes, no table of its own
class ObserverSubjectClass  // NAME 5: thunk order C, binary.md 5.11
{
public:
	ObserverSubjectClass(int initial_size);								// 0x49E890 (UIMeshClass passes 2)  // NAME 3 agree qwen+sonnet [initial_size]; was size: what the vector's constructor does with it
	~ObserverSubjectClass();									// 0x49E950
	void Attach(ObserverClass *observer) { Observers.Add(observer); } void Detach(ObserverClass *observer) { Observers.Delete(observer); }	// (inline: the 3-D movie view's 0x7EFD00 calls the vector's Add out of line with a copy of the pointer; the shortcut bar's destructor 0x611220 inlines the Delete on its mesh with no null test, a member call)  // NAME 3 agree qwen+sonnet [observer 1 neutral]: what they do / what it is
	void Unknown_49EA60();								// 0x49EA60: every observer told to detach, last first (inlined in the destructor)
	void Notify_Observers(void *event);					// 0x49EAB0: event to each observer, last first (ui_proc.cpp's 0x5DCCE0 passes { process, event, arg })  // NAME 5 thunk probable [event 2 builder]; was Unknown_49EAB0: chance 0.0027 (SL, run 2026-12-04; tryname.py hits)

	DynamicVectorClass<ObserverClass *> Observers;		// +0x00  // NAME 3 agree qwen+sonnet: the assert's 'Observers.Count()' (l.102)
};

inline void ObserverClass::Unknown_04(ObserverSubjectClass *subject) { subject->Detach(this); }

extern int Frame_Toggle;	// 0xBE350C (observer.cpp): SpaceClientClass::Do_Frame sets it to the base's toggled +0x1128 for the frame  // NAME 3 agree qwen+sonnet; was Unknown_BE350C: neutral (D10)

#endif
