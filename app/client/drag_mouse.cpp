// Earth & Beyond client (reconstruction): app\client\drag_mouse.cpp, a drag of the software mouse (the client's file per
// its asserts, 'e:\build\beta\G\app\Client\drag_mouse.cpp' at 0xB8FC14). Notes at the end of the file.
#include "drag_mouse.h"
#include "smouse.h"
#include "..\shared\g_assert.h"































// 0x684F20

SMouseDragClass::SMouseDragClass(LoginUnknown18Class *mouse) :
	Mouse(mouse),
	StartPosition(0.0f, 0.0f),
	State(STATE_INACTIVE)
{

	G_ASSERT(Mouse);
}

// 0x684FB0
SMouseDragClass::~SMouseDragClass()
{
	Mouse = NULL;
}


// 0x684FD0
void SMouseDragClass::Begin()
{
	G_ASSERT(State == STATE_INACTIVE);
	State = 1;
	if (Mouse) {
		Mouse->Unknown_515510(this);
		float y = Mouse->Get_Y();
		StartPosition.X = Mouse->Get_X();
		StartPosition.Y = y;
	}
}

// 0x685040
float SMouseDragClass::Get_Drag_Threshold()
{
	return(0.0009f);
}

// 0x685060
bool SMouseDragClass::Update_Drag(float x, float y)
{
	if (State == 1) {
		Vector2 delta(x, y); // NAME 3 agree qwen+sonnet: displacement from the drag origin
		delta -= StartPosition;
		if (delta.Length2() > Get_Drag_Threshold()) {
			State = 2;
			return(true);
		}
	}
	if (State == 2 && Mouse) {
		Mouse->Unknown_5153B0();
	}
	return(false);
}
// 0x6850E0
bool SMouseDragClass::Drop()
{
	G_ASSERT(State != STATE_INACTIVE);
	if (State == 2) {
		State = 3;
		if (Mouse) {
			Mouse->Unknown_515400();
		}
		return(true);
	}
	Cancel();
	return(false);
}

// 0x685150
bool SMouseDragClass::Cancel()
{
	if (State != STATE_INACTIVE) {
		State = STATE_INACTIVE;
		if (Mouse) {
			Mouse->Unknown_5155A0(this);
			Mouse->Unknown_515400();
		}
		return(true);
	}
	return(false);
}

// 0x685190
void SMouseDragClass::Unknown_685190()
{
	if (State != STATE_INACTIVE) {
		Cancel();
	}
}


/*
**	Notes (SK1, 2026-11-09).
**	The object runs from 0x684F20 to 0x6851A0 (0x684D10-0x684E00 before it are rawfile.cpp's and a palette loader's).
**	SMouseDragClass is smouse.cpp's name for the object (its local declaration, 0x515510's parameter type).
**	Reconstructed from the pseudocode, with the asserts on the client's lines; all functions now match.
**	Representing the coordinates at +0x08 and +0x0C as a Vector2 reproduces 0x684F20's zeroing register,
**	Mouse reload and store order exactly through its inline constructor. Separate scalar initializers differ.
**	0x685060 matches with an in-place Vector2 subtraction followed by Length2; direct scalar expressions
**	square the deltas in the other x87 order.
*/
