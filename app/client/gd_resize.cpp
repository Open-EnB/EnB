// Earth & Beyond client (reconstruction): app\Client\gd_resize.cpp (__FILE__ 0xB8D340). Notes at the end of the file.
#include "gd_resize.h"
#include "rendobj.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"

ResizeGadget::ResizeGadget(const RefCountPtr<RenderObjClass> &robj) :
	UIMeshGadgetClass(robj.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE),
	Origin(0.0f, 0.0f),
	Unknown68(0.0f, 0.0f),
	Unknown70(0.0f, 0.0f),
	Unknown78(0.0f, 0.0f),
	GrabOffset(0.0f, 0.0f),
	Unknown88(false)
{
}

ResizeGadget::~ResizeGadget()
{
}








































// 0x66BB10
bool ResizeGadget::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	FAIL_IF(!Peek_Render_Obj()) {
		return(false);
	}
	if (!GadgetClass::Action(event, x, y, mask)) {
		return(false);
	}
	Vector2 pos(x * 640.0f - 320.0f, 240.0f - y * 480.0f);
	if (mask & RIGHTPRESS) {
		Sticky_Acquire();
		return(true);
	}
	if ((mask & RIGHTRELEASE) && Unknown_BE5F28 == this) {
		Sticky_Release();
		return(true);
	}
	if (mask & LEFTPRESS) {
		Vector3 robjpos = RObj->Get_Position();
		GrabOffset.Set(robjpos.X, robjpos.Y);
		GrabOffset -= pos;
		Unknown88 = true;
		Sticky_Acquire();
	} else if ((mask & LEFTRELEASE) && Unknown_BE5F24 == this) {
		Unknown88 = false;
		Sticky_Release();
	} else if (!(mask & LEFTHELD) || Unknown_BE5F24 != this) {
		return(false);
	}
	float ox = Origin.X;
	Vector2 delta(pos.X - ox, Origin.Y - pos.Y);
	Unknown68.X = WWMath::Clamp(delta.X, Unknown70.X, Unknown78.X);
	Unknown68.Y = WWMath::Clamp(delta.Y, Unknown70.Y, Unknown78.Y);
	return(true);
}

void ResizeGadget::Enable(bool on)
{
	Unknown_8C(!on);
	GadgetClass::Enable(on);
}

void ResizeGadget::Unknown_66BDA0()
{
	if (RObj) {
		Vector3 robjpos = RObj->Get_Position();
		Origin = Vector2(robjpos.X, robjpos.Y);
	}
}



/*
**	Reconstruction notes (GAD4, 2026-11-01). Client 0x66BA50-0x66BDD1 (table 0xAFA954; __FILE__ 0xB8D340, FAIL_IF
**	'!Peek_Render_Obj()' on the client's line 64 in 0x66BB10). gd_robj.cpp follows at 0x66BDF0. The file starts at
**	the constructor 0x66BA50: the model gadget with modes before it (0x66B770-0x66BA10, unknown_66b770.cpp) cannot
**	be the start of this file, since its five functions would not fit above line 64 (D137 placement there).
**
**	The drag (0x66BB10): the pointer to 640 x 480 coordinates around the centre; a press takes the model's offset
**	from it and holds the gadget (slot +0x68), a release lets go (+0x6C); every accepted event clamps the pointer's
**	offset from the origin +0x60 to the corners +0x70 / +0x78 into +0x68 (WWMath::Clamp inlined). Its caller is
**	0x5723B0. UIMeshGadgetClass: gd_uimesh.cpp (interim, D137).
*/
