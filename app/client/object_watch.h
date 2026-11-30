// Earth & Beyond client (reconstruction): app\client\object_watch.h, the object watcher over UnknownAF0DD0Class
// (header name PROVISIONAL, D137: the class's name; it was in ui_cpit.h, whose include of sclient.h comes first).
#ifndef OBJECT_WATCH_H  // NAME 2 builder [object_watch.h]: named after its class
#define OBJECT_WATCH_H

#include "unknown_73fa60.h"	// UnknownAF0DD0Class, its Unknown_73FDB0

class ClientObjectClass;

// A watched object pointer over UnknownAF0DD0Class (0x18 bytes before a subclass's own members; slots +0x04 / +0x08
// 0x57DC20 / 0x57DBF0 first emitted in ui_cpit.cpp, shared by the cockpit's two watchers and the 0x28-byte object
// 0x5DBFC0 at its +0xD0): slot +0x0C is the subclass's notice that the object goes (interim placement: D137)
class ObjectWatchClass : public UnknownAF0DD0Class	// NAME 3 agree qwen+sonnet; was UnknownObjectWatchClass: neutral (D10)
{
public:
	ObjectWatchClass() : Object(NULL) {}	// NAME 2 builder: its class's name
	virtual void Unknown_04(int arg) { Unknown_Watch_0C(); Unknown_08(NULL); }	// +0x04 0x57DC20 (the object's node goes)  // NAME 1 neutral [arg 1 neutral]: eff_o.h's
	virtual void Unknown_08(ClientObjectClass *object) { Object = object; Unknown_73FDB0(&Node, object); }	// +0x08 0x57DBF0  // NAME 1 neutral [object 2 builder]: what it holds
	virtual void Unknown_Watch_0C() = 0;						// +0x0C  // NAME 1 neutral: the subclass's notice that the object goes
	operator ClientObjectClass * () { return(Object); }	// (the asserts' 'CurrentHarvestable == 0' / '!= 0' read +0x04)  // NAME 2 builder: the watched object
	void operator = (ClientObjectClass *object) { Unknown_08(object); }	// (a virtual call to slot +0x08 where the member is set)  // NAME 2 builder [object 2 builder]: sets the watched object

	ClientObjectClass *Object;							// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	DataNode<UnknownAF0DD0Class *> Node;				// +0x08 (vtable 0xAF0DDC; constructor 0x584C50)  // NAME 2: eff_o.h's watch nodes'
};

#endif // OBJECT_WATCH_H
