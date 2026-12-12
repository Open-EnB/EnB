// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\view.h (PROVISIONAL, after view.cpp's __FILE__)
**
**	view.cpp's ViewClass (0x14 bytes; constructor 0x6B4480, destructor 0x6B45D0): UIViewClass's base,
**	split from sclient_views.h (D137) so view.cpp does not pull in client.h's ??_H before ViewClass::ViewClass.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef VIEW_H  // NAME 2 d24 [view.h]: the header of view.cpp (its __FILE__ 'e:\build\beta\G\app\Client\view.cpp')
#define VIEW_H

#include "slist.h"

class InputDispatcherClass;
class InterfaceMemberClass;
class INIClass;
class UIViewClass;
class UIClientViewClass;
class CharacterViewClass;
class StarbaseViewClass;
class Movie3DViewClass;
class SimpleSceneClass;

// view.cpp's view (0x14 bytes; constructor 0x6B4480, destructor 0x6B45D0): UIViewClass's base, as far as uiview.cpp
// calls it
class ViewClass			// NAME 2 d24: class-from-file (D24) for view.cpp
{
public:
	ViewClass();										// 0x6B4480 (table 0xAFDFA4)  // NAME 2 d24: class-from-file (D24) for view.cpp
	virtual ~ViewClass();								// +0x00 0x6B45D0 (G_ASSERT '!InterfaceObjects.Head()'; deleting 0x6B45A0)  // NAME 2 d24: class-from-file (D24) for view.cpp
	virtual void Init() = 0;						// +0x04  // NAME 5 thunk confirmed
	virtual void Init_Interface() {}						// +0x08 0x6B4540  // NAME 5 thunk confirmed
	virtual int Render(bool on) = 0;				// +0x0C  // NAME 5 thunk confirmed [on 1]: UIViewClass::Render override
	virtual void Shutdown();							// +0x10 0x6B46F0 (every interface object's +0x7C with 0, 0; G_ASSERT '!node')  // NAME 5 thunk confirmed
	virtual void Process();							// +0x14 0x6B4860 (every interface object's +0x64, or +0x60 under a sort object when its +0x7C is set)  // NAME 5 thunk confirmed
	virtual void On_Focus(bool arg) {}					// +0x18 0x514CF0 (bool: the overrides 0x67A210 / 0x69C5A0 read a byte)  // NAME 5 thunk confirmed [arg 1] ; was Unknown_18
	virtual UIViewClass *Unknown_1C() { return(NULL); }	// +0x1C 0x6B4560 (UIViewClass's 0x50B720 returns the view)  // NAME 1 neutral: cast slot to UIViewClass (placeholder kept from sclient_views.h)
	virtual UIClientViewClass *Unknown_20() { return(NULL); }	// +0x20 0x514D10 (UIClientViewClass's 0x50B7E0 returns the view)  // NAME 1 neutral: the view as an UIClientViewClass, or 0 (a cast slot; its class unnamed)
	virtual UIViewClass *As_Main_View() { return(NULL); }	// +0x24 0x514D30 (the main view's 0x50B800 returns the view)  // NAME 2 builder: ui_cpit.cpp's G_ASSERT 'View->As_Main_View()'
	virtual CharacterViewClass *Unknown_28() { return(NULL); }	// +0x28 0x50B680 (charview.h's 0x6787E0 returns the character view)  // NAME 1 neutral: the character view or 0
	virtual UIViewClass *Unknown_2C() { return(NULL); }	// +0x2C 0x50B6A0 (MenuViewClass's 0x514D90 returns the view)  // NAME 1 neutral: cast slot to MenuViewClass (placeholder kept from sclient_views.h)
	virtual StarbaseViewClass *Unknown_30() { return(NULL); }	// +0x30 0x50B6C0 (sbaseview.h's 0x69B050 returns the starbase view)  // NAME 1 neutral: the starbase view or 0
	virtual Movie3DViewClass *Unknown_34() { return(NULL); }	// +0x34 0x50B6E0 (mv3dview.h's 0x7EF170 returns the 3-D movie view)  // NAME 1 neutral: the 3-D movie view or 0
	virtual int Unknown_38() { return(0); }				// +0x38 0x50B700  // NAME 1 neutral: placeholder kept from sclient_views.h
	virtual SimpleSceneClass *Unknown_3C() { return(NULL); }	// +0x3C 0x6B4580 (UIViewClass's 0x50B7C0: its +0x24 scene; the software mouse's Set_Scene gets it)  // NAME 1 neutral: a scene, 0 here
	void Unknown_6B4900(INIClass &ini);					// 0x6B4900 (every interface object's +0x6C; SpaceClientClass 0x745080 passes settings.ini)  // NAME 1 neutral [ini 1]: what 0x745080 passes (placeholder kept from sclient_views.h)
	void Unknown_6B4940(InterfaceMemberClass *inter);	// 0x6B4940 (FAIL_IF '!inter': onto InterfaceObjects, referenced)  // NAME 2 builder [inter 2]: the FAIL_IF's
	bool Unknown_6B4990(InterfaceMemberClass *inter);	// 0x6B4990 (FAIL_IF '!inter': off InterfaceObjects, released)  // NAME 2 builder [inter 2]: the FAIL_IF's

	InputDispatcherClass *Get_Unknown04() { return(Unknown04); }	// inline (Do_Frame reads it into eax first)  // NAME 1: neutral (D10): the member it returns

	InputDispatcherClass *Unknown04;						// +0x04 (SpaceClientClass::Do_Frame: the current view's input dispatcher gets the event the client's +0x1270 didn't take, 0x429A20)  // NAME 1 neutral: placeholder kept from sclient_views.h
	SList<InterfaceMemberClass> InterfaceObjects;		// +0x08 (the destructor's G_ASSERT '!InterfaceObjects.Head()')  // NAME 2 builder: the assert's
};

#endif // VIEW_H
