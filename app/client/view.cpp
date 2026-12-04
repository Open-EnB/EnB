// Earth & Beyond client (reconstruction)
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "..\shared\g_assert.h"
#include <vector>

// local_interface_sort.cpp's sort object (8 bytes) over one interface object (0x541980; the main view's 0x512A00
// makes it from the view)
#include "local_interface_sort.h"	// InterfaceSortScopeClass (0x541980 / 0x6E18B0)
















// (RefCountPtr<InterfaceMemberClass> instantiated here, so that its friend Create_Peek is found)
enum { VIEW_INTERFACE_PTR_SIZE = sizeof(RefCountPtr<InterfaceMemberClass>) };	// NAME 1: neutral (D10)

// 0x6B4480 NOT EXACT (D64): not byte-exact (attempts.py show 0x6B4480); the input dispatcher (0x18 bytes) to +0x04
ViewClass::ViewClass()
{
	Unknown04 = new InputDispatcherClass;
}



// 0x6B45D0 (deleting 0x6B45A0)
ViewClass::~ViewClass()
{
	G_ASSERT(!InterfaceObjects.Head());
	delete Unknown04;
	Unknown04 = NULL;
}






















// 0x6B46F0: slot +0x10: every interface object's +0x7C with 0, 0 (it takes itself off the list, 0x6B4990)
void ViewClass::Shutdown()
{
	std::vector<RefCountPtr<InterfaceMemberClass> > objects;  // NAME 2 builder
	SLNode<InterfaceMemberClass> *node;  // NAME 2 builder
	for (node = InterfaceObjects.Head(); node != NULL; node = node->Next()) {
		objects.push_back(Create_Peek(node->Data()));
	}
	for (std::vector<RefCountPtr<InterfaceMemberClass> >::iterator i = objects.begin(); i != objects.end(); i++) {  // NAME 2 builder
		(*i)->Change_View(NULL, 0);
	}
	node = InterfaceObjects.Head();
	G_ASSERT(!node);
}

// 0x6B4860: slot +0x14: every interface object's +0x64, or its +0x60 under a sort object when its +0x7C is set
void ViewClass::Process()
{
	for (SLNode<InterfaceMemberClass> *node = InterfaceObjects.Head(); node != NULL; node = node->Next()) {  // NAME 2 builder
		InterfaceMemberClass *inter = node->Data();  // NAME 2 builder
		if (inter->Active) {
			InterfaceSortScopeClass sort(inter);
			inter->Update_Render();
		} else {
			inter->Unknown_64();
		}
	}
}

// 0x6B4900: every interface object's +0x6C with the ini (SpaceClientClass 0x745080: settings.ini)
void ViewClass::Unknown_6B4900(INIClass &ini)
{
	for (SLNode<InterfaceMemberClass> *node = InterfaceObjects.Head(); node != NULL; node = node->Next()) {  // NAME 2 builder
		node->Data()->Unknown_6C(ini);
	}
}

// 0x6B4940: onto the list, referenced
void ViewClass::Unknown_6B4940(InterfaceMemberClass *inter)  // NAME 1 neutral
{
	FAIL_IF(!inter) {return;}
	InterfaceObjects.Add_Tail(inter);
	inter->Add_Ref();
}
// 0x6B4990: off the list, released
bool ViewClass::Unknown_6B4990(InterfaceMemberClass *inter)  // NAME 1 neutral
{
	FAIL_IF(!inter) {return(false);}
	if (InterfaceObjects.Remove(inter)) {
		inter->Release_Ref();
		return(true);
	}
	return(false);
}

/*
**	Notes (LD4, 2026-10-29)
**
**	view.cpp is ViewClass (sclient.h), UIViewClass's base: client 0x6B4480-0x6B4AD0 and the SList<> instances after
**	it (appfile.py show app\client\view.cpp); its asserts' __FILE__ 'e:\build\beta\G\app\client\view.cpp' (lines 40,
**	78, 106, 113). +0x04 is the input dispatcher (inpdsp.cpp, 0x18 bytes), +0x08 the interface objects, a WWLib
**	SList (table 0xAFDFF0) of intrface.cpp's objects (intrface.h's InterfaceMemberClass, UI1: its +0x7C Active,
**	its +0x6C taking the ini 0x6B4900 passes).
*/
