// Earth & Beyond client (reconstruction): a model gadget with modes (PROVISIONAL file, D137). Notes at the end of the file.
#include "unknown_66b770.h"

RenderObjButtonClass::RenderObjButtonClass(RenderObjClass *robj, const LayerClass &layer, unsigned int mask, unsigned int flags) :  // NAME 5 thunk confirmed [robj 1, layer 1, mask 1, flags 1]
	RenderObjGadgetClass(robj, layer, mask),
	Unknown60(flags)
{
}

RenderObjButtonClass::RenderObjButtonClass(RenderObjClass *robj, unsigned int mask, unsigned int flags) :  // NAME 5 thunk confirmed [robj 1, mask 1, flags 1]
	RenderObjGadgetClass(robj, mask),
	Unknown60(flags)
{
}

RenderObjButtonClass::~RenderObjButtonClass()  // NAME 5 thunk confirmed
{
}

void RenderObjButtonClass::Enable(bool on)
{
	if (on) {
		if ((Unknown60 & 4) == 4) {
			Unknown_8C(false);
		}
		if ((Unknown60 & 2) == 2) {
			Unknown_66C360();
		}
	} else {
		if ((Unknown60 & 2) == 2) {
			Unknown_66C2D0();
		} else if ((Unknown60 & 1) == 1 && (LeftStuckOn == this || RightStuckOn == this)) {
			Unknown_66C360();
		}
		if ((Unknown60 & 4) == 4) {
			Unknown_8C(true);
		}
	}
	GadgetClass::Enable(on);
}

// 0x66B910
bool RenderObjButtonClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (!Is_Enabled()) {
		return(false);
	}
	if (mask & (LEFTPRESS | RIGHTPRESS)) {
		GadgetClass::Action(event, x, y, mask);
		do {
			if (mask & LEFTPRESS) {
				if (!(Flags & LEFTRELEASE)) break;
			} else {
				if (!(Flags & RIGHTRELEASE)) break;
			}
			Sticky_Acquire();
			if ((Unknown60 & 1) == 1) {
				Unknown_66C2D0();
			}
		} while (0);
	} else if (((mask & LEFTRELEASE) && LeftStuckOn == this) || ((mask & RIGHTRELEASE) && RightStuckOn == this)) {
		if ((Unknown60 & 1) == 1) {
			Unknown_66C360();
		}
		GadgetClass::Action(event, x, y, mask);
		Sticky_Release();
	} else if (((mask & LEFTHELD) && LeftStuckOn == this) || ((mask & RIGHTHELD) && RightStuckOn == this) || (mask & WHEEL)) {
		GadgetClass::Action(event, x, y, mask);
	} else {
		return(false);
	}
	return(true);
}





/*
**	Reconstruction notes (GAD4, 2026-11-01). Client 0x66B770-0x66BA10, table 0xAFA890: no string, no assert.
**	Placement (D137, interim): it sits between gd_proxy.cpp (assert 'StickySave' at 0x66B420, its proxy's slots to
**	0x66B690) and gd_resize.cpp (from 0x66BA50), and its tables likewise (0xAFA7BC proxy, 0xAFA890 this, 0xAFA954
**	resize). gd_resize.cpp's FAIL_IF on line 64 leaves no room for it there; it is gd_proxy.cpp's tail or a file of
**	its own between the two. Its derived button (0x675240 / 0x675170) lives at 0x675xxx.
*/
