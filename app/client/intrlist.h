// Earth & Beyond client (reconstruction): app\client\intrlist.h, intrlist.cpp's list of an interface's render objects
// (intrlist.cpp's __FILE__ 0xB8FD5C; this header's name is provisional, D137). intrface.h includes it for InterfaceMemberClass +0x58.
#ifndef INTRLIST_H  // NAME 1 [intrlist.h]: named after intrlist.cpp (D137)
#define INTRLIST_H

#include "slist.h"

class RenderObjClass;
class SceneClass; template<class T> class RefCountPtr;
struct InterfaceRenderObjEntryStruct;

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
	void Unknown_686F10(int scene) { Unknown_686F10((SceneClass *)scene); }	// NAME 1 neutral [scene 3 agree]: the int form, cast

	SList<InterfaceRenderObjEntryStruct> List;												// +0x00 (0x0C bytes)  // NAME 1 neutral: its type
};

#endif // INTRLIST_H
