// Earth & Beyond client (reconstruction)
#include "gd_uiback.h"
#include "..\..\ww3d2\ww3d.h"
// @0x673EE0
ThrustButtonClass::ThrustButtonClass(RenderObjClass *robj, RenderObjClass *bar_model, LayerClass &layer, int scroll_x, int scroll_y) :
	Unknown_671300Class(robj, bar_model, layer, scroll_x, scroll_y, 3), Unknown80(0), Unknown84(0) {}
// @0x673F60
ThrustButtonClass::~ThrustButtonClass() {}	// NAME 2 builder: the class's destructor
// @0x673F80
bool ThrustButtonClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			UIMeshBttnClass::Action(event, x, y, mask);
			Unknown84 = 0;
			if (Unknown80 == 0 || Unknown80 == 2) Unknown64 = true;
			return(true);
		}
		if (mask & (LEFTHELD | RIGHTHELD)) {
			UIMeshBttnClass::Action(event, x, y, mask);
			if (Unknown80 == 1) Unknown84 += WW3D::Get_Frame_Time() / 1000.0f;
			return(true);
		}
		if (mask & (LEFTRELEASE | RIGHTRELEASE)) {
			UIMeshBttnClass::Action(event, x, y, mask);
			Unknown84 = 0;
			if (Unknown80 == 0 || Unknown80 == 1) MiddleButtonHeld = true;
			return(true);
		}
		Unknown84 = 0;
	}
	return(false);
}
// @0x6740E0
bool ThrustButtonClass::Unknown_6740E0(float seconds)	// NAME 1 neutral [seconds 2]: true (and the hold time reset) once mode 1 has been held longer than seconds; header shared (rename proposed: Is_Hold_Repeat_Due)
{
	if (Unknown80 == 1 && Unknown84 > seconds) { Unknown84 = 0; return(true); }
	return(false);
}
// @0x674120
void ThrustButtonClass::Unknown_674120(bool on) { if (on) { Unknown80 = 1; } else { Unknown80 = 0; } }	// NAME 1 neutral [on 2]: mode 1 on / off (Unknown80); what mode 1 means not shown here
// @0x674160
void ThrustButtonClass::Unknown_674160(bool on) { if (on) { Unknown80 = 2; } else { Unknown80 = 0; } }	// NAME 1 neutral [on 2]: mode 2 on / off (Unknown80); what mode 2 means not shown here

/*
**	Reconstruction notes (unknown_673ee0.cpp, client 0x673EE0-0x6741A0; interim file name, D137: no string names it).
**
**	Its own object between gd_text_editor.cpp's and gd_uiback.cpp's: ThrustButtonClass's table 0xAFB498 follows
**	TextEditorGadget's 0xAFB3D4 and comes before gd_uiback.cpp's __stl_prime_list copy 0xAFB56C in .rdata; VC6 puts an
**	object's plain .rdata before every vtable COMDAT it emits (synthetic VC6, 2026-12-13), so the table is not gd_uiback's.
**	No <string> initialiser lies between 0x673EB0 and 0x674F60: the file includes none.
*/
