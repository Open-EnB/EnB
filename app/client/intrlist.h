// Earth & Beyond client (reconstruction): app\client\intrlist.h, intrlist.cpp's lists of an interface's render
// objects and gadgets (intrlist.cpp's __FILE__ 0xB8FD5C; this header's name is provisional, D137). intrface.h includes it for
// InterfaceMemberClass +0x58 and +0x64. The render objects' class first: intrlist.obj emits SList<InterfaceRenderObjEntryStruct>'s members
// (0x687430, 0x6875B0-0x687C70) before SList<InterfaceGadgetEntryStruct>'s (0x687480, 0x687CA0-0x688360).
#ifndef INTRLIST_H  // NAME 1 [intrlist.h]: named after intrlist.cpp (D137)
#define INTRLIST_H

#include "slist.h"

class RenderObjClass;
class SceneClass; template<class T> class RefCountPtr;
struct InterfaceRenderObjEntryStruct;
class RefCountClass;
class GadgetClass;
class InputDispatcherClass;
class InterfaceMemberClass;
class UIViewClass;
struct InterfaceGadgetEntryStruct;  // intrlist.cpp's list entry

// intrlist.cpp's (InterfaceMemberClass +0x58, 0x0C bytes)
class InterfaceUnknown58Class  // NAME 1: neutral (D10)
{
public:
	InterfaceUnknown58Class();																// 0x686B50  // NAME 1 neutral: the placeholder class's constructor
	~InterfaceUnknown58Class();																// 0x686B80  // NAME 1 neutral: the placeholder class's destructor
	void Add_Render_Object(RenderObjClass *robj, SceneClass *scene);							// 0x686CC0	// NAME 3 agree qwen+sonnet [robj 1 neutral, scene 3 agree]; was Unknown_686CC0
	void Unknown_686DA0(const RefCountPtr<RenderObjClass> &robj, SceneClass *scene);		// 0x686DA0 (reads the pointer through its argument: ui_pda_equip / ui_starmap pass their RefCountPtr InterfaceMesh)	// NAME 1 neutral [robj 2 builder, scene 3 agree]
	void Unknown_686DD0(RenderObjClass *robj);												// 0x686DD0  // NAME 1 neutral [robj 1 neutral]
	void Activate();																	// 0x686E90 (activated)	// NAME 3 agree qwen+sonnet; was Unknown_686E90
	void Deactivate();																	// 0x686EE0 (deactivated)	// NAME 3 agree qwen+sonnet; was Unknown_686EE0
	void Unknown_686F10(SceneClass *scene);													// 0x686F10 (onto a new view: its scene)  // NAME 1 neutral [scene 3 agree]: what intrface.cpp passes


	SList<InterfaceRenderObjEntryStruct> List;												// +0x00 (0x0C bytes)  // NAME 1 neutral: its type
};

// What InterfaceMemberClass holds at +0x64 (0x0C bytes, constructor 0x686FA0; intrlist.cpp's functions), as far as ui_group.cpp calls it
class InterfaceUnknown64Class  // NAME 1: neutral (D10)
{
public:
	InterfaceUnknown64Class();																// 0x686FA0	// NAME 1 neutral: the class's name
	~InterfaceUnknown64Class();																// 0x686FD0	// NAME 1 neutral: the class's name
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *parent);	// 0x6871D0 (activated: the view's dispatcher, +0x70, +0x78)  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, handler 1 neutral, parent 1 neutral]; was Unknown_6871D0: what intrface.cpp passes
	void Unknown_6872A0(InputDispatcherClass *dispatcher, InterfaceMemberClass *parent);			// 0x6872A0 (deactivated)  // NAME 1 neutral [dispatcher 1, parent 1]: what intrface.cpp passes
	void Unknown_687360(UIViewClass *view);													// 0x687360 (onto a new view)  // NAME 1 neutral [view 2]: what intrface.cpp passes
	void Unknown_6870E0(GadgetClass *gadget, int id, UIViewClass *view, bool active, bool unknown);	// 0x6870E0: the gadget put in (ui_group.cpp: an id, the view, 1, 1)  // NAME 1 neutral [gadget 2, id 2, view 2, active 2, unknown 1]: the entry's members (stored as bytes)
	void Remove_Gadget(GadgetClass *gadget);												// 0x687150: the gadget taken out (before its delete)  // NAME 3 agree qwen+sonnet [gadget 1 neutral]; was Unknown_687150: what ui_group.cpp passes
	SList<InterfaceGadgetEntryStruct> List;								// +0x00 (table 0xAFC8DC: 0x6870E0 Add_Head, 0x687150 Remove)  // NAME 1: its type
};

#endif // INTRLIST_H
