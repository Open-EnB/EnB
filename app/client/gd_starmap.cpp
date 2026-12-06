// Earth & Beyond client (reconstruction): gd_starmap.cpp. Notes at the end of the file.
#include "gd_starmap.h"
#include "starmap_pip.h"
#include "..\shared\g_assert.h"
#include "..\kernel\kernel.h"
#include "aux_group.h"	// the group constructors (0x7B4E60 / 0x7B4E90 number them)

















































StarmapGadgetClass::StarmapGadgetClass(StarmapPIPClass *pip) :  // NAME 5 thunk confirmed
	PIPSceneGadget(pip),
	StarmapPIP(pip)
{
	G_ASSERT(StarmapPIP);
}


StarmapGadgetClass::~StarmapGadgetClass()  // NAME 5 thunk confirmed
{
	StarmapPIP = NULL;
}





bool StarmapGadgetClass::Unknown_2C(KernelEventClass *event, float x, float y, unsigned int mask)  // NAME 1 neutral
{
	FAIL_IF(!StarmapPIP) return(false);
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			PIPSceneGadget::Unknown_2C(event, x, y, mask);
			Sticky_Acquire();
			if (!StarmapPIP->Unknown_7C1060()) {
				Set_Cursor((mask & LEFTPRESS) ? 0x18 : 0x16);
			}
			WrapPosition = Position;
			return(true);
		}
		if (((mask & LEFTRELEASE) && Unknown_BE5F24 == this) || ((mask & RIGHTRELEASE) && Unknown_BE5F28 == this)) {
			PIPSceneGadget::Unknown_2C(event, x, y, mask);
			Sticky_Release();
			if (!WrapPointer) {
				if (mask & LEFTRELEASE) {
					StarmapPIP->Unknown_7C0FA0();
				} else if (!StarmapPIP->Unknown_7C10D0()) {
					Unknown_7B4BD0();
				}
			} else {
				WrapPointer = false;
			}
			Set_Cursor(2);
			return(true);
		}
		if (((mask & LEFTHELD) && Unknown_BE5F24 == this) || ((mask & RIGHTHELD) && Unknown_BE5F28 == this)) {
			PIPSceneGadget::Unknown_2C(event, x, y, mask);
			if (mask & LEFTHELD) {
				Unknown_7B4C50();
			} else {
				Unknown_7B4D80();
			}
			return(true);
		}
		if ((mask & LEFTUP) && Unknown_BE5F24) {
			PIPSceneGadget::Unknown_2C(event, x, y, mask);
			return(true);
		}
	}
	return(false);
}


































void StarmapGadgetClass::Unknown_7B4BD0()  // NAME 1 neutral
{
	FAIL_IF(!StarmapPIP) return;
	Vector2 pos = StarmapPIP->Screen_To_Map(Position);
	StarmapPIP->Unknown_7C0EA0(false);
	StarmapPIP->Set_Center(pos.X, pos.Y);
}


void StarmapGadgetClass::Unknown_7B4C50()  // NAME 1 neutral
{
	Vector2 delta = WrapPosition - Position;
	if (delta.X != 0.0f || delta.Y != 0.0f) {
		if (WrapPointer) {
			WrapPosition = Position;
			Position.X = delta.X + 0.5f;
			Position.Y = delta.Y + 0.5f;
			Unknown_7B4BD0();
			Position = WrapPosition;
		} else {
			WrapPointer = true;
			Set_Cursor(0x18);
		}
	}
}















void StarmapGadgetClass::Unknown_7B4D80()  // NAME 1 neutral
{
	FAIL_IF(!StarmapPIP) return;
	Vector2 delta = WrapPosition - Position;
	if (delta.X != 0.0f || delta.Y != 0.0f) {
		if (WrapPointer) {
			WrapPosition = Position;
			StarmapPIP->Unknown_7C1120(delta.Y);
			if (delta.Y > 0.0f) {
				Set_Cursor(0x16);
			} else {
				Set_Cursor(0x17);
			}
		} else {
			WrapPointer = true;
		}
	}
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\gd_starmap.cpp (the client's own string: the G_ASSERT
**	'StarmapPIP' l.60, the FAIL_IFs '!StarmapPIP' l.75 / 153 / 193)
**
**	The star map PIP's gadget (gd_starmap.h): 0x7B4700-0x7B4E2C, table 0xB05F54 (slot +0x2C its own, +0x30
**	PIPSceneGadget's). 0x7B4BD0 (l.153: the map centred on the pointer) is inlined into slot +0x2C and
**	0x7B4C50; 0x7B4C50 (the first button's drag: the map panned by the pointer's move) has a copy inline in
**	slot +0x2C too. The asserts sit on the client's lines (D25); the blank lines keep them there. The statics
**	after the code (0x7B4E60: three ids from the gadget counter 0xBE3B44) are a header's, not this file's.
*/
