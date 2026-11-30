// Earth & Beyond client (reconstruction): app\client\gd_inv_slider.cpp, the inventory windows' slider (the client's
// __FILE__ 'e:\build\beta\G\app\Client\gd_inv_slider.cpp', 0x669FB0-0x66A6D0 by its asserts and its table 0xAFA3F4).
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include "ui_inv.h"
#include "gd_inv_slider.h"
#include "slot_data.h"
#include "unknown_signalbase.h"
#include "..\shared\g_assert.h"
// inv_data.cpp's inventory, as this file calls it (as ui_inv.cpp declares it)
class InvDataClass : public SlotDataClass	// NAME 3 agree qwen+sonnet: Peek_Inv_Data, inv_data's __FILE__ 0xB90004
{
public:
	InvDataClass(int inv_type, SpaceClientClass *client);		// 0x688410 (0x18C bytes)  // NAME 1 [inv_type, client]: what 0x59FA00 passes
	virtual bool Unknown_18();
	virtual DeltaContainer *Unknown_1C();
	virtual bool Unknown_20();
};



// 0x669FB0
GadgetInvSlider::GadgetInvSlider(UIInvClass *inventory, LayerClass *layer) :
	GadgetSlider(false, layer),
	Inventory(inventory),
	SlotData(),
	SlotsPerNotch(0),
	VisibleNotches(0),
	LastCount(0)
{




	FAIL_IF(!Inventory) return;
	SlotDataClass *slot_data = Inventory->SlotData; SlotData = Create_Peek(slot_data);

	FAIL_IF(!SlotData) return;
	SlotDataClass::Get_Signal_Map().connect(SlotData.Peek(), this, &GadgetInvSlider::Unknown_66A4E0);
}


// 0x66A190: SlotData's own destructor releases it (no explicit release)
GadgetInvSlider::~GadgetInvSlider()
{
	if (SlotData) {
		SlotDataClass::Get_Signal_Map().disconnect(SlotData.Peek(), this, &GadgetInvSlider::Unknown_66A4E0, SlotDataEventDataChange(0));
	}
	Inventory = NULL;




}


// 0x66A280
bool GadgetInvSlider::Is_Over(float x, float y)
{
	Unknown_66A3C0(false);
	return(GadgetSlider::Is_Over(x, y));
}


// 0x66A2B0
void GadgetInvSlider::Set_Value(float val, bool arg2)
{
	GadgetSlider::Set_Value(val, arg2);
	if (SlotsPerNotch) {
		Inventory->Scroll_To_Notch((int)(Value + 0.5f), SlotsPerNotch);
	}
}















// 0x66A300
void GadgetInvSlider::Unknown_66A300(int a, int b)
{
	FAIL_IF(!Inventory) return;
	FAIL_IF(!Is_Attached()) return;
	if (IsHorizontal) {
		SlotsPerNotch = a;
		VisibleNotches = b;
	} else {
		SlotsPerNotch = b;
		VisibleNotches = a;
	}
	Unknown_66A3C0(true);
}


// 0x66A3C0
void GadgetInvSlider::Unknown_66A3C0(bool force)
{
	FAIL_IF(!Is_Attached()) return;

	FAIL_IF(!Inventory) return;
	FAIL_IF(SlotsPerNotch <= 0) return;
	FAIL_IF(VisibleNotches <= 0) return;
	int count = ((SlotDataClass *)Inventory->Unknown_59FE10())->Unknown_6A7990();
	if (force || count != LastCount) {
		LastCount = count;
		Set_Range((float)((SlotsPerNotch - 1 + count) / SlotsPerNotch), (float)VisibleNotches, true);
	}
}


// 0x66A4E0: the switch (sub eax, 2) and Get_Value (fld / fstp)
void GadgetInvSlider::Unknown_66A4E0(SlotDataEventDataChange *event, SlotDataClass *slot_data)
{





	FAIL_IF(!event) return;
	switch (event->Value) {
		case 2: Set_Value(Get_Value(), true); break;	// NAME 2 d24: override of the NAME 5 virtual
	}
}

/*
**	Reconstruction notes (PW1, 2026-11-10)
**
**	Functional from Ghidra's pseudocode (D64), the asserts on the client's lines (34, 37, 90, 91, 106, 108, 109, 110,
**	127). The constructor takes the inventory's SlotData referenced (0x66A530 / 0x66A560 are that reference's
**	helpers) and connects 0x66A4E0 to SlotDataClass's signal map (MemberCallback table 0xAFA3D8); the destructor
**	disconnects it. 0x66A2B0 scrolls the inventory by the slider's rounded value (0x62E940).
**
**	Builder O6 (2026-11-14): SlotData is a RefCountPtr<SlotDataClass> (the constructor assigns Create_Peek's 0x66A530
**	temporary: copy, old release, temporary release; the destructor's EH state 1 is the member, its inline
**	destructor the release); 0x66A190 and 0x66A4E0 exact, the constructor register-only.
*/
