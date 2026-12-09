// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\event.h (the header's name by convention, D24, from event.cpp).
*/
#ifndef EVENT_H	// NAME 2 d24 [event.h]: by convention from event.cpp (D24)
#define EVENT_H

#include <list>
#include <vector>

class Event;		// NAME 2: what EventSubjectClass::Send_Event hands each EventListenerClass (never dereferenced in event.cpp)
class EventSubjectClass;		// NAME 2: the client's asserts "Is_Subject(s)", "Data->Subjects"
class EventListenerClass;	// NAME 2: the client's asserts "Is_Listener(l)", "Data->Listeners"

struct EventListenerData;	// NAME 2: the heap block behind EventListenerClass::Data (assert "Data->Subjects.size() != 0")
struct EventSubjectData;	// NAME 2: the heap block behind EventSubjectClass::Data (assert "Data->Listeners")

// Receives a EventSubjectClass's events; remembers the Subjects it is registered with (vtable 0xAEC630)
class EventListenerClass  // NAME 5 thunk confirmed; was Listener
{
public:
	EventListenerClass();  // NAME 2 builder: 0x4E81B0
	virtual ~EventListenerClass();  // NAME 2 builder: 0x4E8370
	virtual void On_Event(Event *event) = 0;		// NAME 3 agree qwen+sonnet: what Send_Event calls (vtable slot 1, pure)
	virtual void Remove_Subject(EventSubjectClass *s);		// 0x4E8590  // NAME 3 agree qwen+sonnet [s 1] : what it does (slot 2, called from ~EventSubjectClass)

	bool Is_Subject(const EventSubjectClass *s) const;  // NAME 5 thunk probable [s 1]: 0x4E8520, const param on order
	void Remove_All_Subjects();						// 0x4E84B0  // NAME 2: what it does

	EventListenerData *Data;
};

// Sends events to its Listeners; safe against Listeners leaving during Send_Event (vtable 0xAEC640)
class EventSubjectClass  // NAME 5 thunk confirmed; was Subject
{
public:
	EventSubjectClass();  // NAME 2 builder: 0x4E8730
	virtual ~EventSubjectClass();  // NAME 2 builder: 0x4E8830

	void Add_Listener(EventListenerClass *l);					// 0x4E89D0  // NAME 3 agree qwen+sonnet [l 1] : what it does
	void Remove_Listener(EventListenerClass *l);				// 0x4E8BA0  // NAME 3 agree qwen+sonnet [l 1] : what it does
	bool Is_Listener(const EventListenerClass *l) const;  // NAME 5 thunk probable [l 1]: 0x4E8DD0, const param on order
	void Send_Event(Event *event);					// 0x4E8E40  // NAME 2: what it does

	EventSubjectData *Data;
};

#endif // EVENT_H
