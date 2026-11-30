// Earth & Beyond client (reconstruction): app\client\ui_slot_info.cpp, the slot information screens' base (the client's
// file per its asserts, 'e:\build\beta\G\app\Client\ui_slot_info.cpp' at 0xB8A6DC). Notes at the end of the file.
#include "ui_slot_info.h"
#include "sclient.h"
#include "slot_data.h"
#include "gadget.h"
#include "ui_item_examination.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
void Unknown_42ECF0(float *x, float *y);				// 0x42ECF0 (input.h: the pointer's position, 0..1)  // NAME 1 [x, y]: as input.h's

#include "ui_skill_info.h"	// ui_skill_info.cpp's window (0x630280 makes it)
#include "inv_data.h"	// InvDataClass (0x630280's window holds it)








SlotInfoInterfaceClass *SlotInfoInterfaceClass::_ActiveInterface = NULL;	// 0xBE5E5C  // NAME 2 builder: the asserts' '_ActiveInterface'

// 0x62FDF0
SlotInfoInterfaceClass::SlotInfoInterfaceClass(LineDisplayClientClass *client, const char *name) :
	DynamicWindowInterfaceClass(client, name, 8),
	UnknownAC(0)
{
	Get_Main_Gadget()->Set_Sort_Order(-1);
}

















































// 0x62FEC0
SlotInfoInterfaceClass::~SlotInfoInterfaceClass()
{
	FAIL_IF(Is_Active()) {
		Deactivate();
	}
}





















// 0x62FFB0
void SlotInfoInterfaceClass::Activate()
{
	if (!Active) {
		if (_ActiveInterface) {
			G_ASSERT(_ActiveInterface != this);
			_ActiveInterface->Deactivate();
		}
		_ActiveInterface = this;
		DynamicWindowInterfaceClass::Activate();
	}
}




// 0x630020
void SlotInfoInterfaceClass::Deactivate()
{
	if (Active) {
		G_ASSERT(this == _ActiveInterface);
		_ActiveInterface = NULL;
		DynamicWindowInterfaceClass::Deactivate();
	}
}

// 0x630070

bool SlotInfoInterfaceClass::Show_Slot_Info(UIViewClass *view, int slot, bool a, bool b)
{
	if (Active) {
		if (UnknownAC == slot) {
			Unknown_7C(NULL, false);
			return(false);
		}
		a = true;
	}
	Unknown_7C(NULL, false);
	UnknownAC = slot;
	if (slot == -1) return(false);
	if (!Unknown_94()) return(false);
	Vector2 position(0.0f, 0.0f);
	Set_Position(position);
	Vector2 half(0.0f, 0.0f);
	if (MainWindow) {
		half = MainWindow->Get_Size();
		half.X *= 0.5f;
		half.Y *= 0.5f;
	}
	if (!b) {
		float x, y;
		Unknown_42ECF0(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		if (x < 0.0f) {
			if (y < 0.0f) { position.X = x + half.X; position.Y = y + half.Y; }
			else { position.X = x + half.X; position.Y = y - half.Y; }
		} else {
			if (y < 0.0f) { position.X = x - half.X; position.Y = y + half.Y; }
			else { position.X = x - half.X; position.Y = y - half.Y; }
		}
	} else {
		Get_Center(position);
	}
	Set_Position(position);
	Unknown_7C(view, a);
	return(true);
}

































































// 0x630280
SlotInfoInterfaceClass *Create_Slot_Info(SpaceClientClass *client, SlotDataClass *slot_data)
{
	InvDataClass *inv = slot_data->Unknown_10();
	if (inv) {
		return(new ItemExaminationInterface((LineDisplayClientClass *)client, Create_Peek(inv)));
	}
	SkillDataClass *skill = slot_data->Unknown_14();
	if (skill) {
		return(new SkillInfoInterfaceClass((LineDisplayClientClass *)client, skill));
	}
	G_ASSERT(false);
	return(NULL);
}


/*
**	Notes (SK1, 2026-11-09).
**	The object runs from 0x62FDF0 to the adjustor thunks 0x630460-0x630480. MessageCount from the pseudocode, the
**	asserts on the client's lines (the ones so marked, D64, are functional only); 0x62FEC0 inlines 0x630020 (G_ASSERT l.128 inside the FAIL_IF l.83).
*/
