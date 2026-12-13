// Earth & Beyond client (reconstruction): app\client\shortcut_range_gauge.cpp, the range gauge on a shortcut's slot (the
// client's __FILE__ 'e:\build\beta\G\app\Client\shortcut_range_gauge.cpp', 0x6A3D60-0x6A4570). Notes at the end.
#include <math.h>
#include "shortcut_range_gauge.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "ww3d.h"
#include "..\shared\uvcontrl.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\shared\g_assert.h"
#include "..\shared\ro_funcs.h"	// Unknown_496AE0



























// 0x6A3D60
ShortcutRangeGauge::ShortcutRangeGauge(RenderObjClass &robj) :
	Unknown04(NULL),
	Frame(-1),
	Angle(0),
	SoundMode(0)
{
	RenderObject = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("if_targ"));
	FAIL_IF(!RenderObject) return;
	Unknown_496AE0(RenderObject.Peek(), false);
	RenderObjClass *container = robj.Get_Container();	// NAME 2 builder
	if (!container) container = &robj;
	int bone = container->Get_Sub_Object_Bone_Index(&robj);	// NAME 2 builder
	container->Add_Sub_Object_To_Bone(RenderObject.Peek(), bone);
	Unknown04 = new Unknown4A13F0Class(RenderObject.Peek(), 0, 0);
	Update(1.0f, 0.0f, 0, false);
}

// 0x6A3F10
ShortcutRangeGauge::~ShortcutRangeGauge()
{
	delete Unknown04;
	Unknown04 = NULL;
	RenderObject = NULL;
	Stop_Sound();
}

// 0x6A4020: the step is a local computed before the guarded closeness (the client evaluates the frame time first, CC2 2026-12-08)
// 0x6A4020
void ShortcutRangeGauge::Update(float distance, float range, int state, bool arg)
{
	if (!Unknown04) return;
	float double_range = range * 2;
	bool show = state != 0 && distance >= 0.0f && range > 0.0f;	// a local: the client's tests fall into the hidden case (an || test puts it after the rest)
	if (!show) {
		if (!RenderObject->Is_Hidden()) RenderObject->Set_Hidden(1);
		Stop_Sound();
		return;
	}
	if (RenderObject->Is_Hidden()) RenderObject->Set_Hidden(0);
	float old_angle = Angle;
	int old_frame = Frame;
	if (distance > double_range) {
		Frame = 0;
		Stop_Sound();
	} else if (distance > range) {
		Frame = (int)((1.0f - (distance - range) / range) * 15.0f);
		if (Angle > 0.0001f) {
			Angle *= 0.8f;
		} else {
			Angle = 0;
		}
		if (arg) Unknown_6A43D0(1);
	} else if (state == 1) {
		Frame = 14;
		if (arg) Unknown_6A43D0(state);
	} else {
		if (Frame != 15) Frame = 15;
		float step = WW3D::Get_Frame_Time() * 0.002f;	// NAME 2 builder: the turn per frame
		float closeness = (range > 0.0f) ? 1.0f - distance / range : 0.0f;	// NAME 2 builder: the division guard of eff_line.cpp / eff_o.cpp; range > 0 already holds here (provisional, D246: the client's product order shows a test VC6 drops late)
		Angle += step * closeness;
		if (Angle > WWMATH_PI / 2) {
			Angle = fmod(Angle, WWMATH_PI / 2);
		}
		if (arg) Unknown_6A43D0(2);
	}
	if (Frame != old_frame) {
		Unknown04->Unknown_4A1550(Frame);
	}
	if (Angle != old_angle) {
		Matrix3D tm(RenderObject->Get_Position());
		tm.Rotate_Z(-Angle);
		RenderObject->Set_Transform(tm);
	}
}
// 0x6A43D0
void ShortcutRangeGauge::Unknown_6A43D0(int mode)
{
	if (SoundMode != mode) {
		Stop_Sound();
		if (mode != 1) {
			Sound = Create_Get(SoundLibrary::Play_2D_Sound("weapon_range_green_1.wav", 1));
		}
		SoundMode = mode;
	}
}

// 0x6A4500 (no callers: the functions above inline it; defined last, the client emits it last)
void ShortcutRangeGauge::Stop_Sound()
{
	if (Sound) {
		Sound->Stop(1);
		Sound = NULL;
		SoundMode = 0;
	}
}


/*
**	Reconstruction notes (O18, 2026-11-13)
**
**	The object: ship_stats_display.cpp's <string> statics end at 0x6A3D46; this one runs from the constructor 0x6A3D60
**	to Stop_Sound 0x6A4500 (no callers: its three callers inline it) and its guarded <string> static 0x6A4550; the
**	next object opens with permstr.h's PermStringInit static 0x6A4580.
**	Not exact: Update takes 1 - distance / range before the frame time (the client: the frame time first; no
**	order, association, helper or double-typed factor moved it, B28 2026-11-27). The hidden case right after the tests
**	comes from the bool local (an || test, if / else, gotos and nesting all put it after the rest).
*/
