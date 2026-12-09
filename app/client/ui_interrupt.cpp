// Earth & Beyond client (reconstruction): app\client\ui_interrupt.cpp, the scanner's interrupt progress display.
// Notes at the end of the file.
#include "..\shared\auxdata\permstr.h"
#include <string>
#include "ui_interrupt.h"
#include "ui_scan.h"
#include "gd_gauge.h"
#include "gadget.h"
#include "intrface.h"
#include "client.h"
#include "co.h"
#include "..\..\wwmath\wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// (duration.h's, not rebuilt there yet: interim placement, D137)
inline bool operator > (const DurationClass &a, const DurationClass &b) { return(a.Time > b.Time); }
inline DurationClass Millisecond(int ms) { return(DurationClass((__int64)ms)); }	// NAME 2 builder: the assert's

// (the view through InterfaceMemberClass::Get_View(): the client loads the bar into edx and the view into ecx for 0x6870E0)
// @0x59E2C0
InterruptDisplayClass::InterruptDisplayClass(RenderObjClass *robj, LayerClass *layer, ScannerInterface *owner, ClientObjectClass *object, int unknown) :  // NAME 2 builder
	Unknown59E2C0OwnerClass(owner),
	InterruptBar(NULL),
	SkillBar(NULL),
	StartTime(0),
	ActivationTime(0),
	Unknown38(INTERRUPT_STATE_NONE),
	SkillProgress(0),
	Unknown40(0)
{
	InterruptBar = new DelayGaugeGadget(robj, "inter_bar%d");
	InterruptBar->Unknown_28(layer);
	GadgetClass::Set_Tooltip(InterruptBar, "UI_INTERRUPT", "INT_PROGRESS", 0);
	InterruptBar->Set_Sort_Order(unknown);
	Owner->Unknown64.Unknown_6870E0(InterruptBar, 0, Owner->Get_View(), true, true);
	SkillBar = new DelayGaugeGadget(robj, "inter2_bar%d");
	SkillBar->Unknown_28(layer);
	GadgetClass::Set_Tooltip(SkillBar, "UI_INTERRUPT", "SKILL_PROGRESS", 0);
	SkillBar->Set_Sort_Order(unknown);
	Owner->Unknown64.Unknown_6870E0(SkillBar, 0, Owner->Get_View(), true, true);
	Unknown_08(object);
}

// @0x59E540
InterruptDisplayClass::~InterruptDisplayClass()  // NAME 2 builder
{
	GadgetClass::Destroy(SkillBar);
	GadgetClass::Destroy(InterruptBar);
}

// @0x59E600
void InterruptDisplayClass::Unknown_59E600()  // NAME 1 neutral
{
	SkillBar->Force_Value(0);
	GadgetClass::Set_Tooltip(SkillBar, "UI_INTERRUPT", "SKILL_PROGRESS", 0);
	InterruptBar->Force_Value(0);
	GadgetClass::Set_Tooltip(InterruptBar, "UI_INTERRUPT", "INT_PROGRESS", 0);
}

// @0x59E680
void InterruptDisplayClass::Unknown_Watch_0C()  // NAME 1 neutral
{
	Unknown_59E600();
}

// @0x59E700
void InterruptDisplayClass::Unknown_08(ClientObjectClass *object)  // NAME 1 neutral
{
	Unknown_59E600();
	ObjectWatchClass::Unknown_08(object);
}











































// @0x59E790
void InterruptDisplayClass::Unknown_10()  // NAME 1 neutral
{
	if (Object) {
		DurationClass now(Object->Client->CurrentTime);  // NAME 2 builder
		InterruptBar->Update_Render(WWMath::Clamp(Unknown40, 0.0f, 1.0f));
		if (InterruptBar->Is_Unknown2C_08()) {
			GadgetClass::Set_Tooltip(InterruptBar, "UI_INTERRUPT", "INT_PROGRESS", (int)(Unknown40 * 100.0f));
		}
		if (Unknown38 == INTERRUPT_STATE_POWERING_UP || Unknown38 == INTERRUPT_STATE_INTERRUPT_FAILED) {
			G_ASSERT((ActivationTime - StartTime) > Millisecond(0));
			SkillProgress = WWMath::Clamp((float)((double)(now - StartTime).Time / (double)(ActivationTime - StartTime).Time), 0.0f, 1.0f);
		}
		SkillBar->Update_Render(SkillProgress);
		if (SkillBar->Is_Unknown2C_08()) {
			GadgetClass::Set_Tooltip(SkillBar, "UI_INTERRUPT", "SKILL_PROGRESS", (int)(SkillProgress * 100.0f));
		}
	}
}

// @0x59E970
void InterruptDisplayClass::Unknown_59E970()  // NAME 1 neutral
{
	Owner->Unknown64.Remove_Gadget(InterruptBar);
	Owner->Unknown64.Remove_Gadget(SkillBar);
}

/*
**	Notes (O15, 2026-11-13)
**
**	The client's object 0x59E2C0-0x59EA1A: the constructor 0x59E2C0, the deleting destructor 0x59E510, the destructor
**	0x59E540, 0x59E600, the slots +0x0C 0x59E680 / +0x08 0x59E700 / +0x10 0x59E790 (G_ASSERT l.125), 0x59E970, then the
**	guarded <string> initialiser 0x59E9B0 and permstr.h's PermStringInit static 0x59E9E0 (destructor 0x59EA10);
**	ui_scan.cpp's two time setters 0x60EC70 / 0x60ECA0 stay there. The owner (+0x18) is a plain base declared first: the
**	constructor stores it before the watcher base (ui_experience.cpp 0x58C450's finding). The skill's share is a double
**	division ((double) both times: two fild qword and fdivp; (float) casts give fidiv). The constructor's residue: the
**	client loads the bar into edx and the view into ecx for 0x6870E0 (ours: ecx / edx), twice.
*/
