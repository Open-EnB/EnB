// Earth & Beyond client (reconstruction): app\client\ui_slot_data.cpp, the slot windows' base (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\ui_slot_data.cpp' at 0xB8A4F4). Notes at the end of the file.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <stdio.h>

#include "ui_slot_data.h"
#include "sclient.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "slot_data.h"
#include "slot_data_render.h"
#include "gd_slot_data.h"
#include "gd_uiback.h"
#include "ui_scut_gadgets.h"
#include "ui_scut.h"
#include "local_interface_sort.h"
#include "..\kernel\kernel.h"
#include "..\shared\g_assert.h"








#include "..\shared\auth_product.h"
#include "drag_slot_data.h"	// DragSlotDataClass (+0xA0)











#include "ui_slot_info.h"	// SlotInfoInterface (+0x9C) and Create_Slot_Info 0x630280


















#include "ui_slot_scut.h"	// SlotDataShortcutInterface (0x630490; 0x62E150 news it)














#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)

#include "inv_render.h"	// InventoryRenderClass: what a button's render's slot +0x18 answers (itself), its Unknown44 (+0x44) as 0x62F620 writes it
// (the stand-in SlotDataRenderUnknown18Struct went, 2026-12-02; blank lines keep the asserts' __LINE__ values)





// 0x62DD20
SlotDataInterface::SlotDataInterface(UIViewClass *view, SceneClass *scene) :	// NAME 1 neutral [view 1, scene 2]: the header's
	InterfaceMemberClass(view, scene),
	ShortcutUI(NULL),
	Buttons(0),
	SlotData(NULL),
	SlotInfo(NULL),
	SlotDrag(NULL),
	SelectedHilight(NULL),
	UnknownA8(0),
	VisibleButtons(0),
	UnknownB0(-1),
	SelectedSlot(-1)
{
	ClickSelects = false;
	DropTractors = false;
	AllowDrag = false;
	UnknownB8_3 = true;
}

// 0x62DE30
bool SlotDataInterface::Unknown_9C(int slot, bool arg)
{
	return(false);
}

// 0x62DE80

SlotDataInterface::SlotDataInterface(SpaceClientClass *client) :
	InterfaceMemberClass(client),
	ShortcutUI(NULL),
	Buttons(0),
	SlotData(NULL),
	SlotInfo(NULL),
	SlotDrag(NULL),
	SelectedHilight(NULL),
	UnknownA8(0),
	VisibleButtons(0),
	UnknownB0(-1),
	SelectedSlot(-1),
	ClickSelects(false),
	DropTractors(false),
	AllowDrag(false),
	UnknownB8_3(true)
{
}

static inline int Get_Button_Count(SlotDataInterface *window) { return(window->Buttons.size()); }	// NAME 3 agree qwen+sonnet; was Unknown_Button_Count: what it returns (the layer that leaves size() 0x62F7E0 out of line in 0x62E320)
static inline void Unknown_Destroy_Buttons(SlotDataInterface *window)	// device (D302): inline-helper, holds 0x62E320 0x62FB00 0x62F7E0	// NAME 1 [window 2]: what it does (inline in 0x62E320; copy 0x62FB00 / _Destroy 0x62F840 out of line under it)
{
	int count = Get_Button_Count(window);
	for (int i = 0; i < count; i++) {
		window->Unknown64.Remove_Gadget((GadgetClass *)window->Buttons[i]);
		GadgetClass::Destroy((GadgetClass *)window->Buttons[i]);
		window->Buttons[i] = NULL;
	}
	window->Buttons.clear();
}




// 0x62DF90
void SlotDataInterface::One_Time()
{
	InterfaceMemberClass::One_Time();
	G_ASSERT(!SlotData);
	SlotData = Unknown_88();
	SlotDataRenderClass *render = Unknown_6A90A0(2, this, NULL);	// NAME 2 builder
	SlotDrag = new DragSlotDataClass(Client->As_Space_Client(), render);
	if (render) {
		render->Release_Ref();
	}
	SelectedHilight = WW3DAssetManager::Get_Instance()->Create_Render_Obj("select01");



	G_ASSERT(SelectedHilight);
	SlotInfo = Create_Slot_Info(Client->As_Space_Client(), SlotData);
	SlotInfo->One_Time();
	SlotDataClass::Get_Signal_Map().connect(SlotData, this, &SlotDataInterface::Slot_Data_Changed);
}




// 0x62E150
void SlotDataInterface::Create_Shortcut_UI()
{
	FAIL_IF(ShortcutUI) return;
	G_ASSERT(!Is_Active());
	ShortcutUI = new SlotDataShortcutInterface(this, std::string(Unknown_A8()), Client->As_Space_Client());
}

// 0x62E320

SlotDataInterface::~SlotDataInterface()
{
	SlotDataInterface::Change_View(NULL, false);
	if (ShortcutUI) {
		delete ShortcutUI;
		ShortcutUI = NULL;
	}
	if (SlotInfo) {
		SlotInfo->Release_Ref();
	}
	SlotInfo = NULL;
	if (SlotDrag) {
		delete SlotDrag;
	}
	SlotDrag = NULL;
	Unknown_Destroy_Buttons(this);






	SlotDataClass::Get_Signal_Map().Remove(SlotData, this, &SlotDataInterface::Slot_Data_Changed, SlotDataEventDataChange(0));
	REF_PTR_RELEASE(SelectedHilight);
	REF_PTR_RELEASE(SlotData);
}

// 0x62E580
void SlotDataInterface::Unknown_CC()
{
	UnknownA8 = 0;
	Unknown_B0();
}

// 0x62E5B0
void SlotDataInterface::Unknown_D0()
{
	Set_Buttons_Enabled(false);
}















// 0x62E5D0
void SlotDataInterface::Slot_Data_Changed(SlotDataEventDataChange *event, SlotDataClass *slot_data)
{
	FAIL_IF(!event) return;
	FAIL_IF(SlotData != slot_data) return;
	switch (event->Value) {
		case 1:
			Unknown_D0();
			break;
		case 2:
			Unknown_CC();
			break;
	}
}

// 0x62E660
void SlotDataInterface::Change_View(UIViewClass *view, bool arg)
{
	if (View != view) {
		MainViewClass *main_view = Client->As_Space_Client()->MainView;
		if (ShortcutUI) {
			ShortcutUI->Clear_UI();
		}
		InterfaceMemberClass::Change_View(view, arg);
		if (SlotInfo) {
			SlotInfo->Change_View(NULL, false);
		}
		if (ShortcutUI) {
			if (!view) return;
			if (view == main_view) {
				ShortcutUI->Set_UI(Create_Peek((ShortcutInterface *)main_view->Unknown_514400()));
			}
		}
		if (view) {
			SlotData->Unknown_6A7860();
		}
	} else {
		InterfaceMemberClass::Change_View(view, arg);
	}
}

// 0x62E7C0
void SlotDataInterface::Activate()
{
	InterfaceMemberClass::Activate();
	if (!Unknown_94()) {
		SlotData->Unknown_6A7860();
	}
}

// 0x62E800
void SlotDataInterface::Deactivate()
{
	SlotInfo->Deactivate();
	SlotDrag->Cancel();
	SelectedSlot = -1;
	Highlight_Selected();
	InterfaceMemberClass::Deactivate();
}

// 0x62E850
bool SlotDataInterface::Process_Input(int key)
{
	return(true);
}

// 0x62E870
void SlotDataInterface::Update_Render()
{
	SlotData->Unknown_6A7730();
}

// 0x62E890
void SlotDataInterface::Unknown_64()
{
	SlotData->Unknown_6A7730();
}

// 0x62E8B0
bool SlotDataInterface::Unknown_98(SlotDataGadget *gadget, KernelEventClass *event, unsigned int mask)
{
	bool right = (mask & (GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE | GadgetClass::RIGHTUP)) != 0;  // NAME 2 builder: a right-button event (any RIGHT* flag)
	if (right) {
		bool up = event->Up;
		if (up && Unknown_A0(gadget)) {
			UIViewClass *view = View;
			SlotInfo->Show_Slot_Info(view, gadget->Get_Slot(), true, false);
			Client->As_Space_Client()->Unknown_744560(0xE);
			return(true);
		}
	}
	return(false);
}



























































































































// 0x62E940
bool SlotDataInterface::Scroll_To_Notch(unsigned int notches, unsigned int notch_size)
{
	FAIL_IF(notch_size == 0) return(false);
	FAIL_IF((VisibleButtons % notch_size) != 0) return(false);
	if (notches * notch_size != UnknownA8) {
		UnknownA8 = -1;
		return(Scroll_Down(notches, notch_size));
	}
	return(false);
}
















// 0x62E9E0
bool SlotDataInterface::Scroll_Up(int notches, unsigned int notch_size)
{
	FAIL_IF(notch_size == 0) return(false);
	FAIL_IF((VisibleButtons % notch_size) != 0) return(false);
	int old = UnknownA8;
	UnknownA8 -= notches * notch_size;
	if (UnknownA8 < 0) {
		UnknownA8 = 0;
	}
	if (UnknownA8 != old) {
		Unknown_B0();
		return(true);
	}
	return(false);
}
















// 0x62EAA0
bool SlotDataInterface::Scroll_Down(unsigned int notches, unsigned int notch_size)
{
	FAIL_IF(notch_size == 0) return(false);
	FAIL_IF((VisibleButtons % notch_size) != 0) return(false);
	unsigned int visible = VisibleButtons / notch_size;
	int top = UnknownA8;
	unsigned int rows = (SlotData->Unknown_6A7990() - 1 + (notch_size - top)) / notch_size;
	if (rows > visible) {
		rows -= visible;
		if (notches >= rows) {
			notches = rows;
		}
		if (top == -1) {
			UnknownA8 = notches * notch_size;
		} else {
			if (notches == 0) {
				return(false);
			}
			UnknownA8 = notches * notch_size + top;
		}
		Unknown_B0();
		return(true);
	}
	return(false);
}



























// 0x62EB90
void SlotDataInterface::Unknown_B4(int slot, int index)
{
	SlotDataGadget *gadget = Buttons[index];
	FAIL_IF(!gadget) return;
	if (index < VisibleButtons && slot != -1) {
		gadget->Enable(true);
		gadget->Unknown_8C(false);
		gadget->Set_Slot(slot);
	} else {
		gadget->Enable(false);
		if (UnknownB8_3) {
			gadget->Unknown_8C(true);
		}
		gadget->Set_Slot(-1);
	}
	std::string name;
	Unknown_A4(name, slot, index);
	GadgetClass::Set_Tooltip_Name(gadget, name.c_str());
}

// 0x62ED40
void SlotDataInterface::Unknown_B0()
{
	int count = Buttons.size();
	for (int i = 0; i < count; i++) {
		int slot = SlotData->Unknown_6A7A00(UnknownA8 + i);
		Unknown_B4(slot, i);
	}
	Highlight_Selected();
}

// 0x62EDC0
void SlotDataInterface::Set_Visible_Button_Count(int count)
{
	int size = Buttons.size();
	if (count > size) {
		count = size;
	}
	VisibleButtons = count;
	Unknown_B0();
}














































// 0x62EE10
void SlotDataInterface::Set_Buttons_Enabled(bool arg)
{
	int count = Buttons.size();
	for (int i = 0; i < count; i++) {
		SlotDataGadget *gadget = Buttons[i];
		FAIL_IF(!gadget) continue;
		gadget->Update_Render(arg);
	}
}

// 0x62EEA0
void SlotDataInterface::Remove_Buttons()
{
	int count = Buttons.size();
	for (int i = 0; i < count; i++) {
		Unknown64.Remove_Gadget((GadgetClass *)Buttons[i]);
		GadgetClass::Destroy((GadgetClass *)Buttons[i]);
		Buttons[i] = NULL;
	}
	Buttons.erase(Buttons.begin(), Buttons.end());
}



























// 0x62EF80
SlotDataGadget *SlotDataInterface::Unknown_AC(RenderObjClass *robj, const int *slot)
{
	FAIL_IF(!robj) return(NULL);
	SlotDataRenderClass *slot_render = Unknown_6A90A0(0, this, robj);	// NAME 2 builder

	FAIL_IF(!slot_render) return(NULL);
	int index = Buttons.size();
	SlotDataGadget *bttn = new SlotDataGadget(this, slot_render);	// NAME 5 assert: the FAIL_IF '!bttn'
	slot_render->Release_Ref();



	FAIL_IF(!bttn) return(NULL);
	Buttons.push_back(bttn);
	bttn->Set_Sort_Order(UnknownB0);
	Unknown64.Unknown_6870E0(bttn, index + 1, View, true, true);
	VisibleButtons = Buttons.size();
	UnknownA8 = 0;
	if (slot) {
		Unknown_B4(*slot, index);
	} else {
		Unknown_B4(SlotData->Unknown_6A7A00(index), index);
	}
	return(bttn);
}






























// 0x62F190
bool SlotDataInterface::Create_Buttons(RenderObjClass *robj, const char *format, int count)
{
	for (int i = 0; i < count; i++) {
		char name[32];
		sprintf(name, format, i);
		RenderObjClass *bttn = robj->Get_Sub_Object_By_Name(name);
		FAIL_IF(!bttn) return(false);
		Unknown_496AE0(bttn, false);
		Unknown_AC(bttn, NULL);
		bttn->Release_Ref();
	}
	return(true);
}

// 0x62F260
bool SlotDataInterface::Unknown_C0(RefCountPtr<RenderObjClass> &robj, const char *format, int count)
{
	return(Create_Buttons(robj.Peek(), format, count));
}



// 0x62F290
SlotDataGadget *SlotDataInterface::Get_Button(unsigned int idx)
{
	FAIL_IF(idx >= Buttons.size()) return(NULL);
	return(Buttons[idx]);
}

// 0x62F300
void SlotDataInterface::Highlight_Selected()
{
	if (SelectedHilight->Peek_Scene()) {
		SelectedHilight->Remove();
	}
	if (SelectedSlot != -1) {
		int index = SlotData->Unknown_6A79C0(SelectedSlot) - UnknownA8;
		if (index >= 0 && index < VisibleButtons) {
			InterfaceSortScopeClass sort(this);
			Matrix3D tm = Buttons[index]->Get_Transform();
			SelectedHilight->Add(Scene);
			SelectedHilight->Set_Sort_Level(Buttons[index]->RObj->Get_Sort_Level() - 3);
			tm[2][3] = -1.0f;
			SelectedHilight->Set_Transform(tm);
			SelectedHilight->Set_Hidden(false);
		}
	}
}
















// 0x62F4D0
void SlotDataInterface::Unknown_62F4D0(RefCountPtr<RenderObjClass> &robj, int id)  // NAME 1 neutral
{
	FAIL_IF(!robj) return;
	Unknown64.Unknown_6870E0(new UIBackGadget(robj), id, View, true, false);
}

// 0x62F5B0
void SlotDataInterface::Set_Drag_Enabled(bool on)
{
	AllowDrag = on;
	for (std::vector<SlotDataGadget *>::iterator it = Buttons.begin(); it != Buttons.end(); it++) {
		if (*it) {
			(*it)->Unknown_670C90(on);
		}
	}
}

// 0x62F620
void SlotDataInterface::Set_Filter(const char *name)
{
	if (!name) return;
	int count = Buttons.size();
	for (int i = 0; i < count; i++) {
		SlotDataGadget *gadget = Buttons[i];
		if (gadget && gadget->SlotRender) {
			InventoryRenderClass *data = (InventoryRenderClass *)gadget->SlotRender->Unknown_18();	// NAME 1 neutral: the render as its InventoryRenderClass (slot +0x18), or 0
			if (data) {
				data->Unknown44 = name;
			}
		}
	}
}


/*
**	Notes (SK1, 2026-11-09).
**	The object runs from its PermStringInit static (0x62DCD0, 0xBE5E54) to the adjustor thunks 0x62FD80 / 0x62FD90;
**	the vector helpers 0x62F7A0-0x62FB00 and the callback's members 0x62FB40-0x62FD60 come with it. The class name is
**	the client's RTTI (MemberCallback<SlotDataClass, SlotDataInterface, ...>), as ui_slot_scut.h's declaration has it.
**	MessageCount from the pseudocode, the asserts on the client's lines; the functions so marked (D64) are
**	functional only. 0x62DD20 (a second constructor, over InterfaceMemberClass's (view, unknown)) has no caller found.
**	2026-11-17 (U1): the destructor 0x62E320 exact: the buttons' loop and clear() in a file-local inline
**	(Unknown_Destroy_Buttons) with size() through one more layer (Get_Button_Count), and the callback taken off
**	through SignalMap::Remove (as ui_avatar_cust.cpp's 0x54BAB0): the client's out-of-line size 0x62F7E0, copy 0x62FB00,
**	_Destroy 0x62F840 and EventCallbackClass<SlotDataEventDataChange>'s constructor 0x62FCD0 come with it.
*/
