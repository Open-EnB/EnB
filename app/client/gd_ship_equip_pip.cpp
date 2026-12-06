// Earth & Beyond client (reconstruction): gd_ship_equip_pip.cpp. Notes at the end of the file.
#include "gd_ship_equip_pip.h"
#include "ship_equip_pip.h"
#include "..\shared\g_assert.h"
#include "..\kernel\kernel.h"

GadgetShipEquipPipClass::GadgetShipEquipPipClass(ShipEquipPipClass *pip) :
	PIPSceneGadget(pip),
	ShipPIP(pip),
	Point(0.0f, 0.0f)
{
}


GadgetShipEquipPipClass::~GadgetShipEquipPipClass()
{
}


bool GadgetShipEquipPipClass::Is_Over(float x, float y)
{
	Point.X = x;
	Point.Y = y;
	return(PIPSceneGadget::Is_Over(x, y));
}

































bool GadgetShipEquipPipClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	FAIL_IF(!ShipPIP) return(false);
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			PIPSceneGadget::Action(event, x, y, mask);
			Sticky_Acquire();
			if (mask & LEFTPRESS) {
				Set_Cursor(0x18);
			} else {
				Set_Cursor(0x16);
			}
			WrapPosition = Position;
			return(true);
		}
		if (((mask & LEFTRELEASE) && Unknown_BE5F24 == this) || ((mask & RIGHTRELEASE) && Unknown_BE5F28 == this)) {
			PIPSceneGadget::Action(event, x, y, mask);
			Sticky_Release();
			Set_Cursor(2);
			WrapPointer = false;
			return(true);
		}
		if (((mask & LEFTHELD) && Unknown_BE5F24 == this) || ((mask & RIGHTHELD) && Unknown_BE5F28 == this)) {
			PIPSceneGadget::Action(event, x, y, mask);
			if (mask & LEFTHELD) {
				Unknown_66DE10();
			} else {
				Unknown_66DED0();
			}
			return(true);
		}
		if ((mask & LEFTUP) && Unknown_BE5F24) {
			PIPSceneGadget::Action(event, x, y, mask);
			return(true);
		}




















		if (mask & WHEEL) {
			switch (event->Key) {
				case 0x101:
					ShipPIP->Zoom_Camera(0.05f);
					break;
				case 0x102:
					ShipPIP->Zoom_Camera(-0.05f);
					break;
				default:
					G_ASSERT(false);
					return(false);
			}
			PIPSceneGadget::Action(event, x, y, mask);
			return(true);
		}
	}
	return(false);
}








void GadgetShipEquipPipClass::Unknown_66DE10()
{
	FAIL_IF(!ShipPIP) return;
	Vector2 delta = WrapPosition - Position;
	if (delta.X != 0.0f || delta.Y != 0.0f) {
		if (WrapPointer) {
			ShipPIP->Rotate_Ship(Point, false);
			WrapPosition = Position;
		} else {
			ShipPIP->Rotate_Ship(Point, true);
			WrapPointer = true;
		}
	}
}





void GadgetShipEquipPipClass::Unknown_66DED0()
{
	FAIL_IF(!ShipPIP) return;
	Vector2 delta = WrapPosition - Position;
	if (delta.X != 0.0f || delta.Y != 0.0f) {
		if (WrapPointer) {
			WrapPosition = Position;
			ShipPIP->Zoom_Camera(-delta.Y);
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
**	Original location: e:\build\beta\G\app\Client\gd_ship_equip_pip.cpp (the client's own string: the FAIL_IFs
**	'!ShipPIP' l.61 / 142 / 161 and the G_ASSERT 'false' l.123)
**
**	The ship PIP's gadget (gd_ship_equip_pip.h): 0x66DA50-0x66DF82, table 0xAFAE64; gd_slider.cpp's GadgetSlider
**	follows at 0x66DFC0. 0x66DE10 (the first button's drag) has no caller: slot +0x2C inlines it. The FAIL_IFs and the
**	assert sit on the client's lines (D25); the blank lines keep them there. The pointer's move is a Vector2
**	(WrapPosition - Position) tested member by member; the cursor and the zoom are passed per branch (the client
**	pushes each constant in its own branch before one shared call).
*/
