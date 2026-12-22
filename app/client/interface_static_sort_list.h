// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\interface_static_sort_list.h (name assumed from
**	interface_static_sort_list.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\interface_static_sort_list.cpp';
**	the client holds no string of this header)
**
**	The interface scene's static sort list (InterfaceSceneClass +0x9C, the asserts' 'ssl'; 0x74 bytes, vtable
**	0xAFF314): one DefaultStaticSortListClass per interface (InterfaceRenderClass, 0x34C bytes, vtables 0xAFF304 /
**	0xAFF2F8), kept in InterfaceVector in drawing order between the back and the front list; the render objects
**	are sorted into the list of the interface that was current when they were added (RenderObjMap), and each
**	interface's list draws its picture-in-picture scenes (PIPScenes) between its sort levels.
**	The member names are the asserts' (InterfaceVector, InterfaceMap, RenderObjMap, PIPScenes, PIPPolyBudget,
**	FrontInterface, CurrentInterface, LastInterface); the classes' and the rest are neutral (D10, D24).
*/


#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INTERFACE_STATIC_SORT_LIST_H  // NAME 2 d24 [interface_static_sort_list.h]: header name assumed from the client's interface_static_sort_list.cpp
#define __INTERFACE_STATIC_SORT_LIST_H

#include <vector>
#include <string>	// std::string with its streams (hash_map.h brings only <xstring>): ctype<unsigned short>::id's initialiser, which the client's objects including this header have
#include <hash_map.h>
#include "unknown_robj_hash.h"	// hash<RenderObjClass *>
#include "gadget_list_manager.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\static_sort_list.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"

class InterfaceMemberClass;
class RenderObjClass;
class SimpleSceneClass;
class SceneClass;
class CameraClass;

// InterfaceRenderClass: InterfaceStaticSortListClass's (nested, the thunk order)

__STL_BEGIN_NAMESPACE
__STL_TEMPLATE_NULL struct hash<SimpleSceneClass *> {  // the key's address (as co_data.h's)
	size_t operator()(SimpleSceneClass *scene) const { return((size_t)scene); }
};
__STL_END_NAMESPACE

// Before InterfaceRenderClass: the client emits Render_And_Clear 0x6DACF0 and this class's containers (0x6DCF10-0x6DDC30)
// ahead of InterfaceRenderClass's destructor 0x6DAD10 and its PIPScenes vector (0x6DD0F0, 0x6DDC70)
class InterfaceStaticSortListClass : public StaticSortListClass  // NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\client\interface_static_sort_list.cpp
{
public: class PIPSceneClass; class InterfaceRenderClass;
	typedef std::hash_map<InterfaceMemberClass *, RefCountPtr<InterfaceRenderClass> > InterfaceMapType;	// NAME 3 agree qwen+sonnet: neutral
	typedef std::hash_map<RenderObjClass *, RefCountPtr<InterfaceRenderClass> > RenderObjMapType;	// NAME 3 agree qwen+sonnet: neutral
	typedef std::hash_map<SimpleSceneClass *, PIPSceneClass *> PIPSceneMapType;					// NAME 3 agree qwen+sonnet: neutral

	InterfaceStaticSortListClass();							// 0x6DA930  // NAME 5 thunk confirmed
	virtual ~InterfaceStaticSortListClass();				// 0x6DB010 (scalar deleting 0x6DADB0)  // NAME 2 builder

	virtual void Add_To_List(RenderObjClass *robj, unsigned int sort_level);	// 0x6DB2C0 (FAIL_IF '!LastInterface')  // NAME 2 builder [robj 1, sort_level 2]: StaticSortListClass's virtual
	virtual void Render_And_Clear(RenderInfoClass &rinfo) {}					// 0x6DACF0 (the lists render in Render)  // NAME 2 builder [rinfo 2]: StaticSortListClass's virtual

	void Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera);	// 0x6DB330 (interface_scene.cpp's 0x6DA760; slot 0x40187F NEAR with RefCountPtr<SimpleSceneClass>, the SceneClass form misses)  // NAME 5 thunk probable [scene 2, camera 2]: Render hits slot 0x40187F with the SimpleSceneClass scene
	void Add_Interface(InterfaceMemberClass *ui);					// 0x6DB380 (intrface.cpp's)  // NAME 3 agree qwen+sonnet [ui 2]: neutral
	void Remove_Interface(InterfaceMemberClass *ui);				// 0x6DB6D0  // NAME 3 agree qwen+sonnet [ui 2]: neutral
	void Interface_To_Front(InterfaceMemberClass *ui);			// 0x6DB950  // NAME 3 agree qwen+sonnet [ui 2]: neutral
	InterfaceMemberClass *Set_Current_Interface(InterfaceMemberClass *ui);	// 0x6DBC00 (local_interface_sort.cpp's; the previous one)  // NAME 3 agree qwen+sonnet [ui 2]: neutral
	InterfaceMemberClass *Set_Current_Front();					// 0x6DBD70  // NAME 3 agree qwen+sonnet: neutral
	InterfaceMemberClass *Set_Current_Back();						// 0x6DBDE0  // NAME 3 agree qwen+sonnet: neutral
	void Add_Render_Object(RenderObjClass *robj);			// 0x6DBE50 (interface_scene.cpp's 0x6DA650)  // NAME 3 agree qwen+sonnet [robj 1]: neutral
	void Remove_Render_Object(RenderObjClass *robj);		// 0x6DBF40 (interface_scene.cpp's 0x6DA680)  // NAME 3 agree qwen+sonnet [robj 1]: neutral
	bool Add_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level);	// 0x6DC0A0  // NAME 3 agree qwen+sonnet [scene 2, camera 2, poly_budget 2, sort_level 2]: neutral
	bool Remove_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene);	// 0x6DC380  // NAME 3 agree qwen+sonnet [scene 2]: neutral
	InterfaceMemberClass *Find_Interface(RenderObjClass *robj);	// 0x6DC5F0 (sets LastInterface)  // NAME 3 agree qwen+sonnet [robj 2]: neutral

	RefCountPtr<InterfaceRenderClass> CurrentInterface;		// +0x04  // NAME 3 agree qwen+sonnet: the asserts'
	RefCountPtr<InterfaceRenderClass> FrontInterface;		// +0x08  // NAME 5 assert: interface_static_sort_list.cpp l.288
	RefCountPtr<InterfaceRenderClass> BackInterface;		// +0x0C  // NAME 3 agree qwen+sonnet: neutral (FrontInterface's opposite)
	std::vector<RefCountPtr<InterfaceRenderClass> > InterfaceVector;	// +0x10  // NAME 5 assert: interface_static_sort_list.cpp l.206
	InterfaceMapType InterfaceMap;							// +0x20  // NAME 5 assert: interface_static_sort_list.cpp l.210
	RenderObjMapType RenderObjMap;							// +0x38  // NAME 5 assert: interface_static_sort_list.cpp l.211
	RenderObjClass *LastRenderObj;							// +0x50 (Find_Interface's last top container)  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<InterfaceRenderClass> LastInterface;		// +0x54  // NAME 5 assert: interface_static_sort_list.cpp l.237
	PIPSceneMapType PIPScenes;								// +0x58  // NAME 2: the asserts'
	float PIPPolyBudget;									// +0x70  // NAME 5 assert: interface_static_sort_list.cpp l.214
public:
	// One interface's sort list (the asserts' 'ui_render'; 0x34C bytes)
	class InterfaceRenderClass : public DefaultStaticSortListClass, public RefCountClass  // NAME 5 thunk confirmed: nested in InterfaceStaticSortListClass, 5 of 16 contained slots land (IM8 ccs.py, owner forced, 3e-7 expected false); was the global InterfaceRenderClass; the asserts' ui_render
	{
	public:
		InterfaceRenderClass(InterfaceMemberClass *ui, int index) :	// inline (0x6DA930, 0x6DB380)  // NAME 2 builder [ui 2, index 2]: the asserts'
			Interface(ui),
			Index(index),
			MinSortLevel(MAX_SORT_LEVEL),
			MaxSortLevel(0)
		{
		}
		// Implicit destructor: 0x6DAD40 (scalar deleting 0x6DAD10).

		virtual void Add_To_List(RenderObjClass *robj, unsigned int sort_level);	// 0x6DC8B0 (the levels used)  // NAME 2 builder [robj 2, sort_level 2]

		void Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera);	// 0x6DC8F0 (the levels used, around the PIP scenes; 0x6DB330 passes its scene reference through)  // NAME 1 neutral [scene 2, camera 2]: the method name misses the thunk order in either scene type
		void Add_PIP(PIPSceneClass *ps);						// 0x6DCAD0 (FAIL_IF '!ps', by the sort level)  // NAME 3 agree qwen+sonnet [ps 2]: neutral
		void Remove_PIP(PIPSceneClass *ps);					// 0x6DCD50 (FAIL_IF '!ps', 'find == PIPScenes.end()')  // NAME 3 agree qwen+sonnet [ps 2]: neutral

		InterfaceMemberClass *Interface;								// +0x32C (the key of InterfaceMap)  // NAME 3 agree qwen+sonnet: neutral
		std::vector<PIPSceneClass *> PIPScenes;				// +0x330 (by the sort level, highest first)  // NAME 2: the asserts' 'find == PIPScenes.end()'
		int Index;												// +0x340 (the place in InterfaceVector)  // NAME 3 agree qwen+sonnet: neutral
		unsigned int MinSortLevel;								// +0x344 (the lowest level added since the last render)  // NAME 3 agree qwen+sonnet: neutral
		unsigned int MaxSortLevel;								// +0x348 (the highest)  // NAME 3 agree qwen+sonnet: neutral
	};
};

// A picture-in-picture scene (the asserts' 'pip_scene', 'ps'; 0x14 bytes)
class InterfaceStaticSortListClass::PIPSceneClass	// NAME 5 thunk confirmed; was PIPSceneStruct: the asserts' pip_scene
{ public:
	PIPSceneClass(RefCountPtr<InterfaceStaticSortListClass::InterfaceRenderClass> owner, const RefCountPtr<SimpleSceneClass> &scene,	// 0x6DC2F0  // NAME 2 builder [owner 1, scene 1]: the parameters neutral
		const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level) :	// NAME 1 [camera, poly_budget, sort_level]: neutral
		Owner(owner),
		Scene(scene),
		Camera(camera),
		PolyBudget(poly_budget),
		SortLevel(sort_level)
	{
	}

	void Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera);	// 0x6DC7C0 (InterfaceRenderClass::Render's arguments, unused; passed through as 0x6DB330's)  // NAME 1 neutral [scene 2, camera 2]: the method name misses the thunk order in either scene type

	RefCountPtr<InterfaceStaticSortListClass::InterfaceRenderClass> Owner;				// +0x00  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<SimpleSceneClass> Scene;					// +0x04  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<CameraClass> Camera;						// +0x08  // NAME 3 agree qwen+sonnet: neutral
	float PolyBudget;										// +0x0C (summed in PIPPolyBudget)  // NAME 3 agree qwen+sonnet: neutral
	unsigned int SortLevel;									// +0x10  // NAME 3 agree qwen+sonnet: neutral
};


#endif
