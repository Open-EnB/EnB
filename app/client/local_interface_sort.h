// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\local_interface_sort.h (name assumed from
**	local_interface_sort.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\local_interface_sort.cpp';
**	the client holds no string of this header)
**
**	The sort scope (8 bytes): while it lives, the render objects added to the interface scene go to one
**	interface's sort list (the static sort list's current interface); its destructor puts the previous one back.
**	The member name SortList is the asserts' ('!SortList'); the rest are neutral (D10).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __LOCAL_INTERFACE_SORT_H  // NAME 2 d24 [local_interface_sort.h]: header name assumed from the client's local_interface_sort.cpp
#define __LOCAL_INTERFACE_SORT_H

#include "..\..\wwlib\ref_ptr.h"

class InterfaceMemberClass;
class InterfaceStaticSortListClass;
class InterfaceSceneClass;
class SceneClass;
class UIViewClass;
class RenderObjClass;

class LocalInterfaceSort  // NAME 5: thunk order A, binary.md 5.11
{
public:
	LocalInterfaceSort(InterfaceMemberClass *ui);					// 0x6E0E80 (FAIL_IF '!ui')  // NAME 2 builder [ui 2]: the FAIL_IF's
	LocalInterfaceSort(InterfaceStaticSortListClass *sort_list, bool front);	// 0x6E1090 (the front or the back list)  // NAME 3 agree qwen+sonnet [front, sort_list 1 neutral]: neutral
	LocalInterfaceSort(InterfaceSceneClass *ui_scene, bool front);		// 0x6E1200 (FAIL_IF '!ui_scene')  // NAME 3 agree qwen+sonnet [front, ui_scene 2 builder]: the FAIL_IF's / neutral
	LocalInterfaceSort(SceneClass *castable_ui_scene, bool front);		// 0x6E1390 (FAIL_IF '!castable_ui_scene')  // NAME 3 agree qwen+sonnet [front, castable_ui_scene 2 builder]: the FAIL_IF's / neutral
	LocalInterfaceSort(UIViewClass *uiview, bool front);				// 0x6E1560 (FAIL_IF '!uiview')  // NAME 3 agree qwen+sonnet [front, uiview 2 builder]: the FAIL_IF's / neutral
	LocalInterfaceSort(const RefCountPtr<RenderObjClass> &robj);		// 0x6E1730 (the interface the object was sorted into)  // NAME 3 agree qwen+sonnet [robj]: neutral
	~LocalInterfaceSort();									// 0x6E18B0

	protected: void Change_Current_Position(bool front); public:						// 0x6E1940 (onto the front or the back list; the previous one kept)  // NAME 5 thunk [front 3 agree]: as the constructors' / thunk order probable, binary.md 5.11

	InterfaceStaticSortListClass *SortList;					// +0x00 (the interface's view's scene's static sort list)  // NAME 3 agree qwen+sonnet: the asserts' '!SortList'
	RefCountPtr<InterfaceMemberClass> Previous;					// +0x04 (the current interface before this scope)  // NAME 3 agree qwen+sonnet: neutral
};

// The windows' sort scope over an interface (0x541980) or a RefCountPtr to one (0x5419B0), emitted in intrface.cpp:
// a constructor that only passes its argument to LocalInterfaceSort's (the client's 90 windows call 0x541980)
class InterfaceSortScopeClass : public LocalInterfaceSort  // NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	InterfaceSortScopeClass(InterfaceMemberClass *ui);			// 0x541980  // NAME 2 builder [ui 2]: LocalInterfaceSort's
	InterfaceSortScopeClass(const RefCountPtr<InterfaceMemberClass> &ui);	// 0x5419B0  // NAME 2 builder [ui 2]: LocalInterfaceSort's
};

#endif
