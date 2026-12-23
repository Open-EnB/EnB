// Earth & Beyond client (reconstruction)
#include "unknown_671300.h"
#include "..\..\ww3d2\ww3d.h"
// @0x671300
Unknown_671300Class::Unknown_671300Class(RenderObjClass *robj, RenderObjClass *bar_model, LayerClass &layer, int scroll_x, int scroll_y, int flags) :
	UIMeshBttnClass(robj, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE, flags),
	Unknown64(false), Unknown65(false), MiddleButtonHeld(false), UVController(NULL), ScrollTime(0), Unknown70(0), IsScrolling(false),
	Unknown78(scroll_x), ScrollV(scroll_y)
{
	if (bar_model) {
		UVController = new UVControllerClass(bar_model, 0, 0);
	}
}
// @0x671410
Unknown_671300Class::Unknown_671300Class(RenderObjClass *robj, RenderObjClass *bar_model, int scroll_x, int scroll_y, int flags) :
	UIMeshBttnClass(robj, GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE, flags),
	Unknown64(false), Unknown65(false), MiddleButtonHeld(false), UVController(NULL), ScrollTime(0), Unknown70(0), IsScrolling(false),
	Unknown78(scroll_x), ScrollV(scroll_y)
{
	if (bar_model) {
		UVController = new UVControllerClass(bar_model, 0, 0);
	}
}
// @0x6714F0
Unknown_671300Class::~Unknown_671300Class()	// NAME 2 builder: the class's destructor
{
	if (UVController) {
		delete UVController;
		UVController = NULL;
	}
}
// @0x671570
bool Unknown_671300Class::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			RenderObjButtonClass::Action(event, x, y, mask);
			Unknown64 = true;
			return true;
		}
		if (mask & (LEFTHELD | RIGHTHELD)) {
			RenderObjButtonClass::Action(event, x, y, mask);
			Unknown65 = true;
			return true;
		}
		if (mask & (LEFTRELEASE | RIGHTRELEASE)) {
			RenderObjButtonClass::Action(event, x, y, mask);
			MiddleButtonHeld = true;
			return true;
		}
	}
	return false;
}
// @0x671630
void Unknown_671300Class::Clear_Button_Flags()
{
	Unknown64 = false;
	Unknown65 = false;
	MiddleButtonHeld = false;
}
// @0x671650
void Unknown_671300Class::Set_Alpha(float speed)
{
	IsScrolling = true;
	Unknown70 = speed;
}
// @0x671670
void Unknown_671300Class::Unknown_A8()	// NAME 1 neutral: stops the texture scroll (IsScrolling off, time and offset zeroed); slot +0xA8, interim header (rename proposed: Stop_Scrolling)
{
	IsScrolling = false;
	ScrollTime = 0;
	Unknown70 = 0;
	UVController->Set_UV_Offset(Vector2(0, 0));
}
// @0x6716B0
void Unknown_671300Class::On_Frame_Update()
{
	if (UVController && IsScrolling) {
		ScrollTime += WW3D::Get_Frame_Time() / 1000.0f;
		float offset = ScrollTime * Unknown70;	// NAME 2 builder
		UVController->Set_UV_Offset(Vector2(Unknown78 * offset, ScrollV * offset));
	}
}
// @0x671740
void Unknown_671300Class::Unknown_671740(bool on, float speed)	// NAME 1 neutral [on 2, speed 2]: starts (slot +0xA4, 0x66C2D0) or stops (slot +0xA8, 0x66C360) the scroll; interim header (rename proposed: Set_Scrolling)
{
	if (on) {
		Set_Alpha(speed);
		Unknown_66C2D0();
		return;
	}
	Unknown_A8();
	Unknown_66C360();
}

/*
**	Reconstruction notes (unknown_671300.cpp, client 0x671300-0x671790; interim file name, D137, as its header).
**
**	Its own object between gd_slot_data.cpp's and gd_text_editor.cpp's: the class's table 0xAFB278 follows
**	SlotDataShortcutGadget's 0xAFB1A4 and comes before gd_text_editor.cpp's __stl_prime_list copy 0xAFB34C in .rdata;
**	VC6 puts an object's plain .rdata before every vtable COMDAT it emits (synthetic VC6, 2026-12-13), so the table
**	is not the editor's. No <string> initialiser lies between 0x6712D0 and 0x673EB0: the file includes none.
*/
