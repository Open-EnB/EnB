// Earth & Beyond client (reconstruction): app\Client\ui_chat_panel_base.cpp. Notes at the end of the file.
#define __INTRFACE_MEMBERS
#include <string.h>
#include "ui_chat_panel.h"
#include "client.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "gadget.h"
#include "gd_slider.h"
#include "gd_uiback.h"
#include "unknown_7e7e00.h"
#include "gd_uimesh.h"
#include "unknown_signalbase.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl: effect.ini's ResetMappers)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: as dynamic_window_background.cpp
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)
extern FontStringFilesClass *Unknown_BE67BC;	// NAME 1: neutral (D10)



// 0x56D280
ChatPanelUIBase::ChatPanelUIBase(SpaceClientClass *client) :
	InterfaceClass((LineDisplayClientClass *)client),
	InterfaceMesh(NULL),
	Closed(0),
	MovableBackGadget(0)
{
}

// 0x56D330
ChatPanelUIBase::~ChatPanelUIBase()
{
	if (MovableBackGadget != NULL) {
		GadgetClass::Get_Signal_Map().disconnect(MovableBackGadget, this, &ChatPanelUIBase::On_Back_Gadget_Moved, MovableUIBackGadgetMoved());
	}
	const char *name = FontIniName.c_str();
	if (name != NULL) {
		TheFontManager->Remove(InterfaceMesh.Peek());
		Unknown_BE67BC->Unload(name);
	}
	if (InterfaceMesh->Get_Container() != NULL) {
		InterfaceMesh->Remove();
	}
}

// 0x56D4F0
void ChatPanelUIBase::Activate()
{
	Closed = 0;
	InterfaceClass::Activate();
}




































// 0x56D510
ButtonGadgetClass *ChatPanelUIBase::Add_Button(int id, const char *bttn_name, const char *text)
{
	FAIL_IF(!bttn_name || !*bttn_name) return(NULL);

	RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(bttn_name));
	FAIL_IF(!robj) return(NULL);
	Unknown_496AE0(robj.Peek(), false);
	ButtonGadgetClass *gadget = new ButtonGadgetClass(robj.Peek(), 0x55, 3);
	Unknown64.Unknown_6870E0(gadget, id, View, true, false);
	if (text != NULL) {
		FontSys *style = TheFontManager->Get_Style(text, InterfaceMesh.Peek());
		gadget->Set_Font_Style(style);
	}
	return(gadget);
}



// 0x56D6F0
CheckBoxGadgetClass *ChatPanelUIBase::Add_Check_Button(int id, const char *bttn_name, const char *text)
{
	FAIL_IF(!bttn_name || !*bttn_name) return(NULL);

	RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(bttn_name));
	FAIL_IF(!robj) return(NULL);
	Unknown_496AE0(robj.Peek(), false);
	CheckBoxGadgetClass *gadget = new CheckBoxGadgetClass(robj.Peek(), 0x55);
	Unknown64.Unknown_6870E0(gadget, id, View, true, false);
	gadget->Set_Sort_Order(-1);
	if (text != NULL) {
		FontSys *style = TheFontManager->Get_Style(text, InterfaceMesh.Peek());
		gadget->Set_Font_Style(style);
	}
	return(gadget);
}

// 0x56D8D0
GadgetSlider *ChatPanelUIBase::Add_Slider(int id, bool unknown)
{
	GadgetSlider *gadget = new GadgetSlider(unknown, 0);
	Unknown64.Unknown_6870E0(gadget, id, View, true, false);
	return(gadget);
}



// 0x56D970
UIBackGadget *ChatPanelUIBase::Add_Back_Gadget(bool movable, const Vector3 &offset)
{
	FAIL_IF(MovableBackGadget) return(NULL);
	UIBackGadget *gadget;
	if (movable) {
		gadget = MovableBackGadget = new MovableUIBackGadget(InterfaceMesh, offset);
		if (MovableBackGadget) {
			GadgetClass::Get_Signal_Map().connect(MovableBackGadget, this, &ChatPanelUIBase::On_Back_Gadget_Moved);
		}
	} else {
		gadget = new UIBackGadget(InterfaceMesh);
	}
	Unknown64.Unknown_6870E0(gadget, 0, View, true, false);
	gadget->Set_Sort_Order(1000);
	return(gadget);
}



// 0x56DB20
bool ChatPanelUIBase::Load_Interface_Mesh(const char *name, const char *ini)
{
	InterfaceMesh = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	FAIL_IF(!InterfaceMesh) return(false);
	if (InterfaceMesh->Get_Container() == NULL && InterfaceMesh->Peek_Scene() == NULL) {
		Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);
	}
	if (ini != NULL) {
		FontIniName = ini;
		Unknown_BE67BC->Load(ini);
		TheFontManager->Add(InterfaceMesh.Peek());
	}
	return(true);
}



// 0x56DD80
void ChatPanelUIBase::Unknown_88(const RefCountPtr<RenderObjClass> &robj, const char *bone_name)
{
	FAIL_IF(!robj) return;
	FAIL_IF(!bone_name || !*bone_name) return;
	Unknown58.Unknown_686DD0(InterfaceMesh.Peek());
	InterfaceMesh->Remove();
	int bone_idx = robj->Add_Sub_Object_To_Bone(InterfaceMesh.Peek(), bone_name);






	G_ASSERT(bone_idx);
}
// 0x56DE60
void ChatPanelUIBase::Unknown_8C(const RefCountPtr<RenderObjClass> &robj)
{
	FAIL_IF(robj.Peek() != InterfaceMesh->Get_Container()) return;
	InterfaceMesh->Remove();
	Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);
}

// 0x56DEE0
void ChatPanelUIBase::On_Back_Gadget_Moved(MovableUIBackGadgetMoved *event, MovableUIBackGadget *sender)
{
	if (sender == MovableBackGadget) {
		Unknown_9C();
	}
}
/*
** Reconstruction notes (WE1, 2026-11-06; L13, 2026-11-11)
**
** The base of the chat panel, the chat window and every window the chat panel opens (33 constructors call
** 0x56D280): InterfaceClass and the window's model InterfaceMesh at +0x84, the name of its font .ini at +0x88,
** Closed at +0x98 (a window sets it when it is done; the chat panel releases it) and the movable back gadget at
** +0x9C. A window's Unknown_98 override loads the model, then makes its gadgets from the model's sub-objects by name
** (0x56D510 a button, 0x56D6F0 a check button, 0x56D8D0 a slider) and its back gadget (0x56D970).
** The FAIL_IFs fix the lines: 94 / 97 (0x56D510), 113 / 116 (0x56D6F0), 141 (0x56D970), 162 (0x56DB20).
** 0x56DEE0 handles MovableUIBackGadgetMoved (the client's RTTI 0xB7D5E8 names the callback
** MemberCallback<MovableUIBackGadget, ChatPanelUIBase, ..., MovableUIBackGadgetMoved>); the earlier guess (DestroyGadgetEvent,
** GadgetClass) compiled to the same bytes but its Event_Type never matched the move signal (Emit_To 0x4F7A60 compares it)
** and matched GadgetClass::Destroy's: R6, run 2026-11-24-night (the callback's functions 0x56DF10-0x56E130 renamed).
*/
