// Earth & Beyond client (reconstruction): app\client\intrlist.cpp (__FILE__ 0xB8FD5C). Notes at the end of the file.

#include "intrface.h"
#include "sclient.h"
#include "gadget.h"
#include "rendobj.h"
#include "scene.h"
#include "layer.h"
#include "..\input\inpdsp.h"
#include "..\kernel\kernel.h"
#include "..\shared\g_assert.h"
// What InterfaceUnknown58Class's list holds (8 bytes): a render object and the scene it goes into
class InterfaceRenderObjClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 15 of 20 slots (dictionary, 1.8e6 names), 1e-42 expected false; was InterfaceRenderObjEntryStruct
{ public:
	RenderObjClass *RObj;		// +0x00 (G_ASSERT 'RObj'; FAIL_IF 'RObj->Peek_Scene()')
	SceneClass *Scene;			// +0x04 (FAIL_IF '!Scene')
	InterfaceRenderObjClass(RenderObjClass *robj, SceneClass *scene);	// 0x686740  // NAME 2 builder [robj 2, scene 2]
	~InterfaceRenderObjClass();											// 0x6867C0  // NAME 2 builder
	void Add();																	// 0x686840: the object into its scene  // NAME 2: RenderObjClass::Add's
	void Remove();																// 0x686880  // NAME 2: RenderObjClass::Remove's
	void Set_Scene(SceneClass *scene);											// 0x6868A0  // NAME 3 agree qwen+sonnet: what it does
};
// What InterfaceUnknown64Class's list holds (0x10 bytes, 0x6870E0 fills it): a gadget, its key's data, its view
class InterfaceGadgetClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 14 of 15 slots, 5e-39 expected false; was InterfaceGadgetEntryStruct
{ public:
	GadgetClass *Gadget;		// +0x00 (slot +0x54 onto the view's manager; slot +0x5C its id, the key)
	int Data;					// +0x04 (non-zero: a key record pushed with it)
	UIViewClass *View;			// +0x08 (FAIL_IF '!View')  // NAME 2 builder: the FAIL_IF's
	bool Active;				// +0x0C  // NAME 3 agree qwen+sonnet: describes what it gates
	bool OwnsGadget;				// +0x0D	// NAME 3 agree qwen+sonnet; was Unknown0D
	InterfaceGadgetClass(GadgetClass *gadget, int data, UIViewClass *view, bool active, bool unknown);	// 0x686920  // NAME 2 builder [gadget 2, data 2, view 2, active 2, unknown 2]
	~InterfaceGadgetClass();											// 0x686960: the gadget destroyed unless Unknown0D  // NAME 2 builder
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *parent);	// 0x686990: InterfaceUnknown64Class::Activate's step  // NAME 3 agree qwen+sonnet [dispatcher 2, handler 2, parent 2]; was Unknown_686990: neutral (D10)
	void Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *parent);	// 0x686A60: Unknown_6872A0's step  // NAME 3 agree qwen+sonnet [dispatcher 2, parent 2]; was Unknown_686A60: neutral (D10)
	void Set_View(UIViewClass *view, LayerClass *layer);						// 0x686B20: Unknown_687360's step  // NAME 3 agree qwen+sonnet: what it does
};
InterfaceRenderObjClass::InterfaceRenderObjClass(RenderObjClass *robj, SceneClass *scene) : RObj(NULL), Scene(NULL) { REF_PTR_SET(RObj, robj); REF_PTR_SET(Scene, scene); }	// NAME 2 builder [robj 2, scene 2]
InterfaceRenderObjClass::~InterfaceRenderObjClass()	// NAME 2 builder
{ G_ASSERT(RObj); REF_PTR_RELEASE(RObj); REF_PTR_RELEASE(Scene); }
struct InterfaceUnknown64NodeStruct  // the list node (wwlib's SLNode: next, data; the SList's table 0xAFC8DC, head +0x04)  // NAME 1: neutral (D10)
{
	InterfaceUnknown64NodeStruct *Next;
	InterfaceGadgetClass *Data;	// NAME 2 builder
};
void InterfaceRenderObjClass::Add()
{ FAIL_IF(!Scene) return; RObj->Add(Scene); }
void InterfaceRenderObjClass::Remove() { RObj->Remove(); }









void InterfaceRenderObjClass::Set_Scene(SceneClass *scene)	// NAME 2 builder [scene 2]
{ FAIL_IF(RObj->Peek_Scene()) RObj->Remove(); REF_PTR_SET(Scene, scene); }

InterfaceGadgetClass::InterfaceGadgetClass(GadgetClass *gadget, int data, UIViewClass *view, bool active, bool unknown) :	// NAME 2 builder [gadget 2, data 2, view 2, active 2, unknown 2]
	Gadget(gadget), Data(data), View(view), Active(active), OwnsGadget(unknown) {}

InterfaceGadgetClass::~InterfaceGadgetClass()	// NAME 2 builder
{
	if (!OwnsGadget) { GadgetClass::Destroy(Gadget); Gadget = NULL; }
}




















void InterfaceGadgetClass::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *parent)  // NAME 2 builder [dispatcher 2, handler 2, parent 2]
{ FAIL_IF(!View) return; if (Active) { Gadget->Unknown_54(View->Unknown2C, parent); if (Data != 0) { KernelEventClass event((unsigned short)Gadget->Get_ID()); dispatcher->Unknown_429AF0(&event, (InputActionClass *)handler, Data, parent); } } }  // NAME 2 builder [event]: the event carrying the gadget's id








void InterfaceGadgetClass::Deactivate(InputDispatcherClass *dispatcher, InterfaceMemberClass *parent)  // NAME 2 builder [dispatcher 2, parent 2]
{
	FAIL_IF(!View) return;
	if (Active) {
		Gadget->Unknown_58(View->Unknown2C);
		if (Data != 0) {
			KernelEventClass event((unsigned short)Gadget->Get_ID());  // NAME 2 builder: the event carrying the gadget's id
			dispatcher->Unknown_429D90(&event, parent);
		}
	}
}

void InterfaceGadgetClass::Set_View(UIViewClass *view, LayerClass *layer)	// NAME 2 builder [view 2, layer 2]
{
	View = view;
	Gadget->Unknown_28(layer);
}

InterfaceUnknown58Class::InterfaceUnknown58Class() {}
InterfaceUnknown58Class::~InterfaceUnknown58Class() { SLNode<InterfaceRenderObjClass> *next; for (SLNode<InterfaceRenderObjClass> *n = List.Head(); n; n = next) { InterfaceRenderObjClass *e = n->Data(); next = n->Next(); List.Remove(e); delete e; } }	// NAME 2 builder [next 2, n 2, e 2]
void InterfaceUnknown58Class::Add_Render_Object(RenderObjClass *r, SceneClass *s) { List.Add_Head(new InterfaceRenderObjClass(r, s)); }	// NAME 2 builder [r 2, s 2]
void InterfaceUnknown58Class::Unknown_686DA0(const RefCountPtr<RenderObjClass> &robj, SceneClass *scene) { Add_Render_Object(robj.Peek(), scene); }
void InterfaceUnknown58Class::Unknown_686DD0(RenderObjClass *r) { SLNode<InterfaceRenderObjClass> *next; for (SLNode<InterfaceRenderObjClass> *n = List.Head(); n; n = next) { InterfaceRenderObjClass *e = n->Data(); next = n->Next(); if (r == e->RObj) List.Remove(e); delete e; } }	// NAME 2 builder [r 2, next 2, n 2, e 2]
// @0x686E90
void InterfaceUnknown58Class::Activate() { for (SLNode<InterfaceRenderObjClass> *n = List.Head(); n; n = n->Next()) { n->Data()->Add(); } }	// NAME 2 builder [n 2]
// @0x686EE0
void InterfaceUnknown58Class::Deactivate()
{
	for (SLNode<InterfaceRenderObjClass> *node = List.Head(); node != NULL; node = node->Next()) {	// NAME 2 builder
		node->Data()->Remove();
	}
}
// @0x686F10
void InterfaceUnknown58Class::Unknown_686F10(SceneClass *s)
{ for (SLNode<InterfaceRenderObjClass> *node = List.Head(); node != NULL; node = node->Next()) { node->Data()->Set_Scene(s); } }	// NAME 2 builder
// @0x686FA0
InterfaceUnknown64Class::InterfaceUnknown64Class() {}
// @0x686FD0
InterfaceUnknown64Class::~InterfaceUnknown64Class()
{
	SLNode<InterfaceGadgetClass> *next;	// NAME 2 builder
	for (SLNode<InterfaceGadgetClass> *node = List.Head(); node != NULL; node = next) {	// NAME 2 builder
		InterfaceGadgetClass *entry = node->Data(); next = node->Next(); List.Remove(entry);	// NAME 2 builder
		delete entry;
	}
}
// @0x6870E0
void InterfaceUnknown64Class::Unknown_6870E0(GadgetClass *gadget, int id, UIViewClass *view, bool active, bool unknown)
{
	List.Add_Head(new InterfaceGadgetClass(gadget, id, view, active, unknown));
}
// @0x687150
void InterfaceUnknown64Class::Remove_Gadget(GadgetClass *gadget)
{
	SLNode<InterfaceGadgetClass> *next;	// NAME 2 builder
	for (SLNode<InterfaceGadgetClass> *node = List.Head(); node != NULL; node = next) {	// NAME 2 builder
		InterfaceGadgetClass *entry = node->Data(); next = node->Next();	// NAME 2 builder
		if (gadget == entry->Gadget) {
			List.Remove(entry);
			delete entry;
		}
	}
}
// @0x6871D0
void InterfaceUnknown64Class::Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *parent) { for (InterfaceUnknown64NodeStruct *node = (InterfaceUnknown64NodeStruct *)List.Head(); node != NULL; node = node->Next) { node->Data->Activate(dispatcher, handler, parent); } }  // NAME 2 builder [node 2]
// @0x6872A0
void InterfaceUnknown64Class::Unknown_6872A0(InputDispatcherClass *dispatcher, InterfaceMemberClass *parent)  // NAME 1 neutral
{
	for (InterfaceUnknown64NodeStruct *node = (InterfaceUnknown64NodeStruct *)List.Head(); node != NULL; node = node->Next) {
		node->Data->Deactivate(dispatcher, parent);
	}
}
// @0x687360
void InterfaceUnknown64Class::Unknown_687360(UIViewClass *view)
{
	LayerClass layer;
	if (view != NULL) {
		layer.Set_Scene(view->Unknown_50());
		layer.Set_Camera(view->Unknown_54());
	}
	for (InterfaceUnknown64NodeStruct *node = (InterfaceUnknown64NodeStruct *)List.Head(); node != NULL; node = node->Next) {
		node->Data->Set_View(view, &layer);
	}
}

/*
**	Reconstruction notes
**
**	client.exe: intrlist.cpp's two list entries (0x686740-0x686B20: their constructors, destructors and
**	steps, out of line with no callers, the lists' loops inline them), InterfaceUnknown58Class
**	(0x686B50-0x686F10) and InterfaceUnknown64Class (0x686FA0-0x687360). The entries' methods hold the
**	asserts: line 39 (0x27) RObj (the first entry's destructor), line 46 (0x2e) !Scene (Add), line 58 (0x3a)
**	RObj->Peek_Scene() (Set_Scene), line 88 (0x58) and line 99 (0x63) !View (the second entry's two steps).
**	0x6865E0 (a float clamp, called from 0x6863E0 / 0x686010 / 0x515980) is the object before.
*/
