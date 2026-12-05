// Earth & Beyond client (reconstruction): app\client\drag_slot_data.cpp, a slot window's drag (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\drag_slot_data.cpp' at 0xB8FC84). Notes at the end of the file.
#include "drag_slot_data.h"
#include "sclient.h"
#include "slot_data_render.h"
#include "local_interface_sort.h"
#include "vector3.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"












































// 0x6851B0
DragSlotDataClass::DragSlotDataClass(SpaceClientClass *client, SlotDataRenderClass *render) :  // NAME 5 thunk confirmed
	SMouseDragClass(client->Mouse),
	Client(client),
	SlotRender(NULL),
	Unknown1C(0),
	Unknown20(false)
{
	REF_PTR_SET(SlotRender, render);
	FAIL_IF(!SlotRender) return;
	SlotRender->Set_Sort_Level(6);
	SlotRender->Unknown_6A8EC0();
}

// 0x6852F0
DragSlotDataClass::~DragSlotDataClass()
{
	REF_PTR_RELEASE(SlotRender);
}




















// 0x685380
// functional (D64), from the pseudocode; the view Y is scaled first and the 240 added after (the client's fmul -480 / fadd 240, not 240 - y * 480)
bool DragSlotDataClass::Update(float x, float y)  // NAME 2 builder
{
	bool moved = Update_Drag(x, y);
	FAIL_IF(!SlotRender) return(moved);
	if (State == 2) {
		if (moved) {
			SoundLibrary::Play_2D_Sound("SR_ziprollover02.wav", 2);
			UIViewClass *view = Client->CurrentView;
			SceneClass *scene = NULL;
			if (view) {
				view = view->Unknown_1C();
				if (view) {
					scene = (SceneClass *)view->Unknown_50();
				}
			}


			FAIL_IF(!scene) return(moved);
			LocalInterfaceSort sort(scene, true);
			SlotRender->Add_To_Scene(scene);
		}
		Vector3 position(x * 640.0f - 320.0f, y * -480.0f, -1.0f); position.Y += 240.0f;
		SlotRender->Set_Position(position);
	}
	return(moved);
}


























// 0x685500

void DragSlotDataClass::Unknown_685500(int slot, int mode, bool arg)  // NAME 1 neutral
{
	SMouseDragClass::Begin();
	Unknown1C = mode;
	Unknown20 = arg;
	FAIL_IF(!SlotRender) return;
	SlotRender->Set_Slot(slot);
}

// 0x685570
bool DragSlotDataClass::Drop()
{
	if (SMouseDragClass::Drop()) {
		SoundLibrary::Play_2D_Sound("TextClick02.wav", 2);
		return(true);
	}
	return(false);
}
























// 0x6855A0
bool DragSlotDataClass::Cancel()
{
	if (SMouseDragClass::Cancel()) {
		FAIL_IF(!SlotRender) return(true);
		SlotRender->Remove_From_Scene();
		SlotRender->Set_Slot(-1);
		return(true);
	}
	return(false);
}




// 0x685610
int DragSlotDataClass::Get_Slot()
{
	FAIL_IF(!SlotRender) return(-1);
	return(SlotRender->Get_Slot());
}


/*
**	Notes (SK1, 2026-11-09).
**	The object runs from 0x6851B0 to 0x685680 (0x685290, the table's +0x04, is drag_slot_data.h's inline Begin: its
**	G_ASSERT 'false' names the header, line 44). MessageCount from the pseudocode, the asserts on the client's lines; the
**	functions so marked (D64) are functional only.
*/
