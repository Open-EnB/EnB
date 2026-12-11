// Earth & Beyond client (reconstruction): acticon.cpp. Notes at the end of the file.
#include <math.h>
#include "acticon.h"
#include "rendobj.h"
#include "vector2.h"
#include "vector3.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\shared\g_assert.h"
#include "vector.h"
#include <stdio.h>
#include "ini.h"
VectorClass<ActionIconClass *> ActionIconClass::Actions;				// 0xBE6000 (acticon.h)
ActionIconClass::ActionIconClass(int id, INIClass &ini, char *section) : IconClass(id, ini, section)  // NAME 2 builder
{
	int group = ini.Get_Int(section, "Group", 0); G_ASSERT((group >= 0) && (group < 256));
	Group = (unsigned char)group;
}

ActionIconClass::~ActionIconClass()  // NAME 2 builder
{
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
		if (count >= ActionIconClass::Actions.Length()) {
			int len = ActionIconClass::Actions.Length();  // NAME 2 builder
			ActionIconClass::Actions.Resize(count + 10);
			for (int i = len; i < count + 10; i++) {
				ActionIconClass::Actions[i] = NULL;
			}
		}
		ActionIconClass::Actions[count] = new ActionIconClass(count, ini, section);
		count++;
	}
	ActionIconClass::Actions.Resize(count);
}

void Unload_Actions()	// NAME 3 agree qwen+sonnet; was Unknown_676A00
{
	for (int i = 0; i < ActionIconClass::Actions.Length(); i++) {  // NAME 2 builder
		if (ActionIconClass::Actions[i]) {
			delete ActionIconClass::Actions[i];
		}
	}
}

// 0x676A50 (no caller in the client)
int Get_Action_Count()	// NAME 3 agree qwen+sonnet; was Unknown_676A50: neutral (D10); it returns the entries' count
{
	return(ActionIconClass::Actions.Length());
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\acticon.cpp (the client's own string: G_ASSERT
**	'(group >= 0) && (group < 256)' l.15 of 0x6765D0)
**
**	The action entries (acticon.h's ActionIconClass, table 0xAFBC48): constructor 0x6765D0 with the assert on line 15:
**	the object starts at 0x676510 and holds no warp button (gd_warp.cpp); destructor 0x6766C0 (deleting 0x676690) over the class of
**	0x685E80 / 0x685F90 (icon.cpp). 0x6766E0, SpaceClientClass::Load_INIs' 'action.ini' reader, fills the VectorClass at
**	0xBE6000 (static initialiser 0x676510; its Resize inline, the entry's constructor inline): its loop is a
**	top-tested 'while (true)' (a 'for (;;)', 'for (;; count++)' or goto form is rotated, 0.54); 0x676A00 deletes
**	them (SpaceClientClass::Unload_INIs).
**	2026-11-17 (U1): 0x676A50 (no caller) returns the VectorClass's length (its +8, 0xBE6008), after 0x676A00.
*/
