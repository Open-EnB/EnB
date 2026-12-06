// Earth & Beyond client (reconstruction): app\Client\camctl.cpp (the client's __FILE__), the camera control gadget.
// Notes at the end.
#include <string.h>
#include "camctl.h"
#include "..\shared\g_assert.h"

#include "..\input\input.h"



// @0x65B930
// The rectangles are TRect<float> (each built in a 16-byte temporary and copied whole, 0x65BA41); Inside is cleared after the inner one (its store before the inner copy, 0x65BAAE)
CamCtlGadgetClass::CamCtlGadgetClass(CamCtlControlClass *control, const Rect &outer, const Rect &inner) :
	RectangleGadgetClass(outer.X, outer.Y, outer.Width, outer.Height, 0x80),
	Control(control),
	Inside(false),
	OuterRect(0.0f, 0.0f, 0.0f, 0.0f),
	InnerRect(0.0f, 0.0f, 0.0f, 0.0f)






{




	G_ASSERT(outer.X <= inner.X);
	G_ASSERT(outer.Y <= inner.Y);
	G_ASSERT(outer.X + outer.Width >= inner.X + inner.Width);
	G_ASSERT(outer.Y + outer.Height >= inner.Y + inner.Height);
	OuterRect = TRect<float>((float)outer.X * 0.0015625f, (float)outer.Y * 0.0020833334f, (float)(outer.Width + 1) * 0.0015625f, (float)(outer.Height + 1) * 0.0020833334f);
	InnerRect = TRect<float>((float)inner.X * 0.0015625f, (float)inner.Y * 0.0020833334f, (float)(inner.Width + 1) * 0.0015625f, (float)(inner.Height + 1) * 0.0020833334f);
	Inside = false;
}

void CamCtlGadgetClass::Unknown_50() { Control->Unknown_04(); }	// 0x65BC00  // NAME 1 neutral
// @0x65BC20
bool CamCtlGadgetClass::Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask)
{
	if ((x < InnerRect.X || x >= InnerRect.X + InnerRect.Width || y < InnerRect.Y || y >= InnerRect.Y + InnerRect.Height) &&
		(x >= OuterRect.X && x < OuterRect.X + OuterRect.Width && y >= OuterRect.Y && y < OuterRect.Y + OuterRect.Height)) {
		if (RightStuckOn == this || RightStuckOn == NULL) {
			if (!Inside) {
				Sticky_Acquire();
				Inside = true;
			}
			float dx = 0.0f;
			float dy = 0.0f;
			if (x < InnerRect.X) {
				dx = -1.0f;
			} else if (x > InnerRect.X + InnerRect.Width) {
				dx = 1.0f;
			}
			if (y < InnerRect.Y) {
				dy = 1.0f;
			} else if (y > InnerRect.Y + InnerRect.Height) {
				dy = -1.0f;
			}
			unsigned int keys = 0;
			if (Unknown_42EC60(0x10, 0)) {
				keys = 0x100;
			}
			if (Unknown_42EC60(0x11, 0)) {
				keys |= 0x200;
			}
			if (Unknown_42EC60(0x12, 0)) {
				keys |= 0x400;
			}
			Control->Unknown_00(dx, dy, keys);
			return(true);
		}
	} else if (Inside) {
		Unknown_50();
		Sticky_Release();
		Inside = false;
		return(true);
	}
	return(false);
}

/*
** Reconstruction notes
** - The object: 0x65B930-0x65BDD4 (__FILE__ 'e:\build\beta\G\app\Client\camctl.cpp', the constructor's four
**   asserts on lines 30-33), after uiview.cpp's (to 0x65B920) and before chatgadg.cpp's, which opens with its
**   PermStringInit initialiser 0x65BE50. Its table 0xAF98C4 overrides RectangleGadgetClass's slots +0x00, +0x34
**   and +0x50; the rest are GadgetClass's and RectangleGadgetClass's. 0x65BBC0 (RectangleGadgetClass's implicit
**   destructor, the constructor's unwind) and 0x65BBE0 (this class's) are each a jmp to ~GadgetClass: the class
**   declares no destructor (a declared empty one stores the table first: 11 bytes).
** - Nothing in the client constructs it (no caller of 0x65B930 or of its thunk): a gadget left in.
** - The rectangles: OuterRect / Inner hold X and Y over 640 / 480 and (Width + 1), (Height + 1) the same way, in a
**   TRect<float>'s X, Y, Width, Height (the band test adds the width to X).
** - Unknown_34's form: one return(false) at the end for both the band held by another gadget and the pointer outside
**   when not Inside (the client's shared exit); early returns put an exit after each test.
** - The constructor: each rectangle is built in a 16-byte temporary and copied whole (TRect<float> has no operator=
**   of its own; RectClass's wrote the first value in place); Inside is cleared after the inner rectangle.
*/
