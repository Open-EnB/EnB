// Earth & Beyond client (reconstruction): app\client\gd_warp.cpp. PROVISIONAL file name (D137). Notes at the end of the file.
#include <math.h>
#include "gd_warp.h"
#include "rendobj.h"
#include "vector2.h"
#include "vector3.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\shared\ro_funcs.h"

WarpGadgetClass::WarpGadgetClass(RenderObjClass *robj, RenderObjClass *bar, const LayerClass &layer) :  // NAME 2 builder
	Unknown_671300Class(robj, bar, layer, 0, 0, 3),
	Bar(Create_Peek(bar)),
	State(0),
	Duration(0.0f),
	EndTime(0),
	Flash(0.0f)
{
	if (Bar) {
		Unknown_496110(Bar.Peek(), 1.0f, 0.0f, 0.0f);
	}
}







void WarpGadgetClass::Set_State(int state, unsigned int end_time)
{
	State = state;
	unsigned int now = WW3D::Get_Sync_Time();  // NAME 2 builder
	EndTime = end_time;
	ScrollTime = 0.0f;
	if (state == 1 || state == 4) {
		Unknown70 = 0.0f;
		if (end_time < 0x80000000 && end_time > now) {
			Duration = (end_time - now) * 0.001f;
		} else {
			State = 0;
		}
	} else if (state == 2 || state == 3) {
		Flash = 1.0f;
	}
	if (UVController) {
		if (State == 5) {
			UVController->Set_UV_Offset(Vector2(0.0f, 0.46f));
		} else if (State == 0) {
			UVController->Set_UV_Offset(Vector2(0.0f, 0.0f));
		}
	}
}

// 0x6762B0: the two colour calls in if / else (one shared return temporary, the call merged), not a ?: (D252)
void WarpGadgetClass::On_Frame_Update()
{
	float time = WW3D::Get_Frame_Time() * 0.001f;  // NAME 2 builder
	if (Flash > 0.0f) {
		float fade = 1.0f - Flash;  // NAME 2 builder
		Set_Emissive(1.0f, fade, fade);
		float flash = Flash - time;  // NAME 2 builder
		if (0.0f > flash) {
			flash = 0.0f;
		}
		Flash = flash;
		if (Flash == 0.0f) {
			if (Is_Enabled()) {
				Set_Emissive(Unknown_A0());
			} else {
				Set_Emissive(Unknown_9C());
			}
		}
	}
	if (UVController && IsScrolling) {
		if (State == 1) {
			ScrollTime += time;
			float progress = ScrollTime / Duration;  // NAME 2 builder; was f
			if (1.0f < progress) {
				progress = 1.0f;
			}
			UVController->Set_UV_Offset(Vector2(0.0f, progress * 0.46f));
			return;
		}
		if (State == 4) {
			ScrollTime += time;
			float progress = ScrollTime / Duration;  // NAME 2 builder; was f
			if (1.0f < progress) {
				progress = 1.0f;
			}
			UVController->Set_UV_Offset(Vector2(0.0f, (1.0f - progress) * 0.46f));
			Unknown_496110(Bar.Peek(), 1.0f, 0.0f, 0.0f);
			return;
		}
		ScrollTime += time * Unknown70 * 8.0f;
		Unknown_496110(Bar.Peek(), (float)((cos(ScrollTime) + 1.0) * 0.5), 0.0f, 0.0f);
	}
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Its own object, client 0x676000-0x67648B: no __FILE__ or assert, and acticon.cpp's static initialiser 0x676510 and
**	its first function 0x6765D0 (assert line 15) follow it, so it is not part of acticon.cpp (as it was until 2026-12-08).
**
**	The warp button (gd_warp.h): 0x676000-0x67648B, table 0xAFBB58. Its destructor 0x676100 is the implicit one: the
**	client's stores no table pointer (a declared empty destructor stores it). Set_State's time test is unsigned
**	(end_time < 0x80000000, then above the sync time); slot +0xAC's clamps have the constant first (1.0f < progress).
*/
