// Earth & Beyond client (reconstruction): app\client\viewbttn.cpp (__FILE__ 0xB91D5C). Notes at the end of the file.
#include "shared/auxdata/permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <stddef.h>
#include "viewbttn.h"
#include "radar_system.h"
#include "sclient.h"
#include "ui_cpit.h"
#include "targeting.h"
#include "option.h"
#include "tasks\tsk_login.h"
#include "..\packets\pkturn.h"
#include "..\packets\pktilt.h"
#include "..\packets\pkmove.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\input\input.h"	// Is_Key_Down
inline bool Is_Cockpit_Moving(MainViewClass *view) { CockpitInterface *cpit = view->Cpit; if (cpit != NULL) return(cpit->Unknown144 != 0); return(false); }	// (inline: the bool the client tests with setne)  // NAME 3 agree qwen+sonnet; was Unknown_Cpit_Moving: neutral (D10)
inline UnknownAFE0B8Class::UnknownAFE0B8Class() : Unknown04(-1), Unknown08(-1), CellWidth(0.03125f), CellHeight(0.03125f) { G_ASSERT(CellWidth > 0.0f); }	// NAME 1: neutral (D10): the class's
ViewButton::ViewButton(int x, int y, int width, int height, MainViewClass *view) :
	Gadget2DClass(x, y, width, height, 0xFF),
	View(view),
	ThrottleRightMouse(true),
	IsMovingForward(false),
	IsTurning(false),
	Unknown4C(NULL),
	Unknown50(0),
	Unknown54(0),
	Unknown58(1.0f)
{
	Unknown4C = new UnknownAFE0B8Class;
	ThrottleRightMouse = OptionManagerClass::Instance->Get_Bool("Cpit_ThrottleRightMouse");
}
ViewButton::~ViewButton()
{
	OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Cpit_ThrottleRightMouse");  // NAME 2 builder
	if (option) option->Set_Value(ThrottleRightMouse);
	OptionManagerClass::Instance->Save_Options();
	delete Unknown4C;
}
#include "..\shared\auth_product.h"
// (the starbase view's button 0x6B6050-0x6B619F, this object's tail, is viewbttn.h's)























































































































bool ViewButton::Action(KernelEventClass *event, float x, float y, unsigned int mask)  // NAME 1 neutral
{
	if (!(Flags & mask)) return(false);
	SpaceClientClass *sclient = View->Client;
	LoginUnknown18Class *mouse = sclient->Mouse;
	int shift = Is_Key_Down(0x10, 0);				// VK_SHIFT  // NAME 2 builder
	unsigned avatar = sclient->AvatarID;
	if (mouse->DragObject) return(false);
	GadgetClass::Action(event, x, y, mask);
	if ((mask & LEFTPRESS) || (mask & RIGHTPRESS)) {
		if (!Sticky_Acquire()) return(false);
	} else if (mask & (LEFTRELEASE | RIGHTRELEASE)) {
		Sticky_Release();
	}
	RadarSystem *radar = View->Radar; ClientObjectClass *hover = radar->Hover;	// NAME 2 builder [radar 2, hover 2]: the view's Radar and its Hover
	bool turn = (!shift && ((mask & RIGHTHELD) || ((mask & RIGHTPRESS) && hover == NULL)));  // NAME 2 builder: the view turns (right button held, or pressed off the hover)
	bool lock_speed = false;
	bool lock_orient = false;
	Get_Lock_States(sclient, &lock_speed, &lock_orient);
	if (!turn || (lock_orient && lock_speed)) {
		mouse->Set_Cursor(2);
	} else {
		IsTurning = true;
		if (!lock_orient && Unknown4C->Unknown_00(sclient->CurrentTime, x, y)) {
			float turn_intensity = (x - 0.5f) + (x - 0.5f);
			float tilt_intensity = (y - 0.5f) * -2.0f;
			sclient->Send_Packet(&TurnPacketClass(avatar, turn_intensity));
			sclient->Send_Packet(&TiltPacketClass(avatar, tilt_intensity));
			sclient->Set_Turn_And_Tilt(turn_intensity, tilt_intensity);
		}
		if (!lock_speed) {
			if (!ThrottleRightMouse || Is_Cockpit_Moving(View)) {
				IsMovingForward = false;
			} else if (x > 0.25f && x < 0.75 && y > 0.2f && y < 0.8) {
				if (!IsMovingForward) {
					sclient->Send_Packet(&MovementPacketClass(sclient->Get_Avatar_ID(), MOVE_TYPE_FORWARD));
					sclient->Set_Move_Direction(1, false);
					IsMovingForward = true;
				}
			} else if (IsMovingForward) {
				sclient->Send_Packet(&MovementPacketClass(sclient->Get_Avatar_ID(), MOVE_TYPE_STOP));
				sclient->Set_Move_Direction(0, false);
				IsMovingForward = false;
			}
		}
		int cursor = (int)(x * 7.0f);
		if (cursor < 0) {
			cursor = 0;
		} else if (cursor > 6) {
			cursor = 6;
		}
		if (IsMovingForward) {
			mouse->Set_Cursor(cursor + 15);
		} else {
			mouse->Set_Cursor(cursor + 8);
		}
	}
	if (!turn && IsTurning) {
		Unknown4C->Unknown_04();
		sclient->Send_Packet(&TurnPacketClass(avatar, 0.0f));
		sclient->Send_Packet(&TiltPacketClass(avatar, 0.0f));
		sclient->Level_Out();
		IsTurning = false;
		if (IsMovingForward) {
			if (ThrottleRightMouse && !Is_Cockpit_Moving(View) && !lock_speed) {
				sclient->Send_Packet(&MovementPacketClass(sclient->Get_Avatar_ID(), MOVE_TYPE_STOP));
				sclient->Set_Move_Direction(0, false);
			}
			IsMovingForward = false;
		}
	}
	if (hover != NULL) {
		if (hover->GameID != sclient->AvatarID) {
			mouse->Set_Cursor(2);
			if (mask & LEFTPRESS) {
				TargetSelectClass *targeting = sclient->Targeting;
				FAIL_IF(!targeting) return(true);
				targeting->Select_Object(hover);
				SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
			}
		} else {
			mouse->Set_Cursor(2);
			if (mask & LEFTPRESS) {
				sclient->Select_Self();
			}
		}
	}
	return(true);
}

bool ViewButton::Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask)
{
	bool result = GadgetClass::Clicked_On(event, x, y, mask);  // NAME 2 builder
	if (!result && (mask & (LEFTRELEASE | RIGHTRELEASE))) {
		Action(event, x, y, mask & (LEFTRELEASE | RIGHTRELEASE));
		return(false);
	}
	return(result);
}

bool ViewButton::Unknown_6B5E90()
{
	if (ThrottleRightMouse) {
		CockpitInterface *cpit = View->Cpit;
		if (cpit != NULL) return(cpit->Unknown144 != 0);
		return(false);
	}
	return(true);
}





















































































































bool UnknownAFE0B8Class::Unknown_00(unsigned time, float x, float y)
{
	G_ASSERT(x >= 0.0f && x <= 1.0f);
	G_ASSERT(y >= 0.0f && y <= 1.0f);
	int column = (int)(x / CellWidth);
	int row = (int)(y / CellHeight);
	if (column == Unknown04 && row == Unknown08) return(false);
	Unknown04 = column;
	Unknown08 = row;
	return(true);
}

void UnknownAFE0B8Class::Unknown_04()
{
	Unknown04 = -1;
	Unknown08 = -1;
}
UnknownAFE0B8Class *Unknown_6B5FD0()
{
	return(new UnknownAFE0B8Class);
}


// @0x6B6050
StarbaseViewButton::StarbaseViewButton(int x, int y, int width, int height, StarbaseViewClass *view) :	// NAME 5 thunk confirmed [x 2, y 2, width 2, height 2, view 2]: viewbttn.h's class
	Gadget2DClass(x, y, width, height, 0xFF),
	View(view)
{
}

// @0x6B60F0
StarbaseViewButton::~StarbaseViewButton()	// NAME 5 thunk confirmed: viewbttn.h's class
{
}

// @0x6B6110
bool StarbaseViewButton::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
{
	if (mask & Flags) {
		return(true);
	}
	return(false);
}

// @0x6B6130
bool StarbaseViewButton::Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask)
{
	bool handled = GadgetClass::Clicked_On(event, x, y, mask);  // NAME 2 builder
	if (!handled && (mask & (LEFTRELEASE | RIGHTRELEASE))) {
		Action(event, x, y, mask & (LEFTRELEASE | RIGHTRELEASE));
		handled = false;
	}
	return(handled);
}


/*
**	Notes (reconstruction)
**
**	The client's viewbttn.obj from 0x6B5650 to 0x6B61A0: PermStringInit's initialiser 0x6B5650, the button, the starbase
**	view's full-screen gadget 0x6B6050-0x6B619F (table 0xAFE174, viewbttn.h; it was unknown_6b6050.cpp until
**	2026-12-09) and <string>'s guarded initialiser 0x6B6180: the client's CRT table lists exactly those two initialisers
**	in this stretch (0xB6CAD8, 0xB6CADC), as this one object compiles them; two objects gave three. __FILE__ is 'e:\build\beta\G\app\client\viewbttn.cpp' (0xB91D5C):
**	FAIL_IF '!targeting' on line 237, G_ASSERTs 'x >= 0.0f && x <= 1.0f' / 'y >= 0.0f && y <= 1.0f' on 389 / 390.
**	The option 'Cpit_ThrottleRightMouse' (0xB91D40) is read by the constructor and saved by the destructor.
**	Emitted here as well: GadgetClass's one-line slots and Unknown_18 0x6B57B0 (inline), the deleting destructor
**	0x6B57D0. 0x6B5E90 and 0x6B5FD0 have no caller in the client.
**
**	Forms: slot +0x2C compares x with 0.75 and y with 0.8 as doubles (qword constants) and 0.25 / 0.2 as floats; the
**	cockpit test is an inline with two returns (the client's setne / test); the hover branch tests 'not the avatar'
**	first; the cursor calls are one per branch (the client pushes each and shares the call); shift is an int
**	(and eax, 0xFF). The new UnknownAFE0B8Class carries an EH state in the client (the constructor's byte state
**	store at 0x6B5745, 0x6B5FD0's frame with no state store): VC6 decides the new's cleanup frame after inlining
**	(a constructor without a body at the new gives none) and drops dead state stores later, so the inlined
**	constructor still held a call when the frame was decided. An assert that folds once the constructor's
**	constants are known gives exactly that (FX6, 2026-12-01: 0x6B56A0 and 0x6B5FD0 exact); the assert's text is
**	a stand-in (PROVISIONAL: the client keeps no string of it; any assert on the constructor's own values
**	gives the same code). The constructor is defined in this file, not in the class: the client has no
**	viewbttn.h path string, as it has pk.h's (0xB91D8C) for pk.h's dead asserts. Tried before without the
**	frame: the constructor inline in the class, inline or out of line after its callers, assignments in its
**	body, Vector2i / Vector2 members, a pure base, a class operator new / delete, a template factory.
**	<string> (sclient.h through client.h, option.h, soundlib.h) gives the object its guarded std::ctype<unsigned short>::id
**	initialiser at its end, 0x6B6180 (after the starbase gadget), not after 0x6B602D.
*/
static char Unknown_BE66D4[21];  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBE66D4-0xBE66F0 in viewbttn.obj's .bss slot 0xBE66D0-0xBE66F0 (32: S 25-27). PLACEMENT: provisional (D137): viewbttn, wnd_file, bar2d, bar3d ... (the objects before debris) could own it
