// Earth & Beyond client (reconstruction): app\client\unknown_73fa60.h, unknown_73fa60.cpp's classes (PROVISIONAL name, D137)
// client.exe 0x73FA60-0x73FE38: the object watcher's base and ClientObjectClass's +0x8C list of watch nodes.
#ifndef UNKNOWN_73FA60_H  // NAME 1 [unknown_73fa60.h]: named after unknown_73fa60.cpp, whose name is provisional
#define UNKNOWN_73FA60_H

#include "..\..\wwlib\listnode.h"

class ClientObjectClass;

// An object watcher: vtable 0xAF0DD0 (its deleting destructor 0x57DBC0 first emitted in ui_cpit.cpp; slot +0x04 is
// _purecall). The base of eff_o.h's effects, client.h's Unknown86CRecordClass and ui_cpit.h's ObjectWatchClass.
class UnknownAF0DD0Class								// NAME 1: neutral (D10), vtable 0xAF0DD0
{
public:
	virtual ~UnknownAF0DD0Class() {}	// NAME 1 neutral: the placeholder class's destructor
	virtual void Unknown_04(int node) = 0;				// +0x04 (_purecall in 0xAF0DD0; 0x73FB20 passes the node going)  // NAME 1 neutral [node 3 agree]; was arg
	void Unknown_73FDB0(DataNode<UnknownAF0DD0Class *> *node, ClientObjectClass *object);	// 0x73FDB0 (the node out of its list, then into the object's (0x6F5090) with this as its value)  // NAME 1 neutral [node 2 builder, object 2 builder]: what the effects pass
};

// ClientObjectClass's +0x8C object (0x1C bytes; 0x6F5090 news it on first use, the object's destructor deletes it
// through slot +0x00): a List of the watchers' nodes, vtable 0xB03194 over GenericList's 0xAE8014 (List's destructor
// 0x73FCE0, thunk 0x40130C, is the second copy of ~GenericList's bytes)
class ReportList : public List<DataNode<UnknownAF0DD0Class *> *>			// NAME 5 thunk confirmed; was Unknown8CClass: co.h +0x8C list (vtable 0xB03194)
{
public:
	ReportList();									// 0x73FA60  // NAME 5 thunk confirmed
	virtual ~ReportList();							// 0x73FB20 (scalar deleting dtor 0x73FAF0)  // NAME 5 thunk confirmed
};

#endif // UNKNOWN_73FA60_H
