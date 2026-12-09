// Earth & Beyond client (reconstruction): acticon.cpp. Notes at the end of the file.
#include <math.h>
#include "acticon.h"
#include "rendobj.h"
#include "vector2.h"
#include "vector3.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\shared\g_assert.h"

#include <stdio.h>
#include "ini.h"

ActionIconClass::ActionIconClass(int id, INIClass &ini, const char *section) : IconClass(id, ini, section)  // NAME 2 builder
{
	int group = ini.Get_Int(section, "Group", 0); G_ASSERT((group >= 0) && (group < 256));
	Group = (unsigned char)group;
}

ActionIconClass::~ActionIconClass()  // NAME 2 builder
{
}
#include "vector.h"
static VectorClass<ActionIconClass *> Actions;				// 0xBE6000 (table 0xAFBC2C; action.ini's sections by number)  // NAME 2: what 0x6766E0 fills

#include "..\shared\ro_funcs.h"








WarpGadgetClass::WarpGadgetClass(RenderObjClass *robj, RenderObjClass *bar, const LayerClass &layer) :  // NAME 2 builder
	Unknown_671300Class(robj, (int)bar, layer, 0, 0, 3),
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
	unsigned int now = WW3D::Get_Sync_Time();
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
	float time = WW3D::Get_Frame_Time() * 0.001f;
	if (Flash > 0.0f) {
		float fade = 1.0f - Flash;
		Set_Emissive(1.0f, fade, fade);
		float flash = Flash - time;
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
			float f = ScrollTime / Duration;
			if (1.0f < f) {
				f = 1.0f;
			}
			UVController->Set_UV_Offset(Vector2(0.0f, f * 0.46f));
			return;
		}
		if (State == 4) {
			ScrollTime += time;
			float f = ScrollTime / Duration;
			if (1.0f < f) {
				f = 1.0f;
			}
			UVController->Set_UV_Offset(Vector2(0.0f, (1.0f - f) * 0.46f));
			Unknown_496110(Bar.Peek(), 1.0f, 0.0f, 0.0f);
			return;
		}
		ScrollTime += time * Unknown70 * 8.0f;
		Unknown_496110(Bar.Peek(), (float)((cos(ScrollTime) + 1.0) * 0.5), 0.0f, 0.0f);
	}
}

void Load_Actions(const char *filename)	// NAME 3 agree qwen+sonnet; was Unknown_6766E0
{
	INIClass ini;
	ini.Load(filename);
	char section[256];
	int count = 0;
	while (true) {
		sprintf(section, "Action%04d", count);
		if (ini.Find_Section(section) == NULL) {
			break;
		}
		if (count >= Actions.Length()) {
			int len = Actions.Length();
			Actions.Resize(count + 10);
			for (int i = len; i < count + 10; i++) {
				Actions[i] = NULL;
			}
		}
		Actions[count] = new ActionIconClass(count, ini, section);
		count++;
	}
	Actions.Resize(count);
}

void Unload_Actions()	// NAME 3 agree qwen+sonnet; was Unknown_676A00
{
	for (int i = 0; i < Actions.Length(); i++) {
		if (Actions[i]) {
			delete Actions[i];
		}
	}
}

// 0x676A50 (no caller in the client)
int Get_Action_Count()	// NAME 3 agree qwen+sonnet; was Unknown_676A50: neutral (D10); it returns the entries' count
{
	return(Actions.Length());
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\acticon.cpp (the client's own string: G_ASSERT
**	'(group >= 0) && (group < 256)' l.15 of 0x6765D0)
**
**	The warp button (acticon.h): 0x676000-0x67648B, table 0xAFBB58. Its destructor 0x676100 is the implicit one: the
**	client's stores no table pointer (a declared empty destructor stores it). Set_State's time test is unsigned
**	(end_time < 0x80000000, then above the sync time); slot +0xAC's clamps have the constant first (1.0f < f).
**
**	The action entries (acticon.h's ActionIconClass, table 0xAFBC48): constructor 0x6765D0 with the assert on line 15,
**	so it sits above the button in the source; destructor 0x6766C0 (deleting 0x676690) over the class of
**	0x685E80 / 0x685F90 (icon.cpp). 0x6766E0, SpaceClientClass::Load_INIs' 'action.ini' reader, fills the VectorClass at
**	0xBE6000 (static initialiser 0x676510; its Resize inline, the entry's constructor inline): its loop is a
**	top-tested 'while (true)' (a 'for (;;)', 'for (;; count++)' or goto form is rotated, 0.54); 0x676A00 deletes
**	them (SpaceClientClass::Unload_INIs).
**	2026-11-17 (U1): 0x676A50 (no caller) returns the VectorClass's length (its +8, 0xBE6008), after 0x676A00.
*/
