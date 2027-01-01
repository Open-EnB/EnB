
// Earth & Beyond client (reconstruction): gd_proxy.cpp. Notes at the end of the file.
#include "gd_proxy.h"
#include "rendobj.h"
#include "vector3.h"
#include "..\shared\g_assert.h"


GadgetProxyClass::GadgetProxyClass(RenderObjClass *robj, LayerClass &layer, unsigned int mask) :  // NAME 2 builder
	UIMeshBttnClass(robj, layer, mask, 3),
	Target(NULL),
	ProxyMask(mask),
	Pressed(false),
	StickySave(NULL)
{
}


GadgetProxyClass::~GadgetProxyClass()  // NAME 2 builder
{
}


void GadgetProxyClass::Set_Target(RenderObjGadgetClass *target)
{
	Target = target;
}


bool GadgetProxyClass::Is_Over(float x, float y)
{
	if (!Target && Peek_Render_Obj()->Is_Hidden()) {
		return(false);
	}
	bool over = UIMeshBttnClass::Is_Over(x, y);  // NAME 2 builder
	if (Target) {
		Target->IsMouseOver = over;
	}
	return(over);
}


bool GadgetProxyClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (Target) {
		return(Target->Action(event, x, y, mask));
	}
	return(UIMeshBttnClass::Action(event, x, y, mask));
}


int GadgetProxyClass::Get_Proxy_Id()
{
	return(Id);
}

















































void GadgetProxyClass::Set_Sticky(bool on)
{
	G_ASSERT(!StickySave);
	GadgetClass *gadget = on ? (Target ? (GadgetClass *)Target : this) : NULL;
	GadgetClass *sticky = LeftStuckOn;	// NAME 2 builder
	LeftStuckOn = gadget;
	StickySave = sticky;
}


void GadgetProxyClass::Restore_Sticky()
{
	LeftStuckOn = StickySave;
	StickySave = NULL;
}


RObjProxyGadgetClass::RObjProxyGadgetClass(RenderObjClass *robj, LayerClass &layer, unsigned int mask) :
	GadgetProxyClass(robj, layer, mask),
	TargetModel(NULL)
{
}


RObjProxyGadgetClass::~RObjProxyGadgetClass()
{
	if (TargetModel) {
		TargetModel->Release_Ref();
	}
	TargetModel = NULL;
}


RenderObjClass *RObjProxyGadgetClass::Get_Flash_Model(Vector3 *position, float *frame, bool indicator)
{
	if (Target) {
		RenderObjClass *model = Target->Get_Flash_Model(position, frame, indicator);  // NAME 2 builder
		*position = Peek_Render_Obj()->Get_Position();
		return(model);
	}
	if (indicator) {
		return(GadgetProxyClass::Get_Flash_Model(position, frame, indicator));
	}
	return(NULL);
}


void RObjProxyGadgetClass::Set_Target(RenderObjGadgetClass *target)
{
	GadgetProxyClass::Set_Target(target);
	if (TargetModel) {
		TargetModel->Remove();
		TargetModel->Release_Ref();
		TargetModel = NULL;
		Flags = ProxyMask;
	}
	if (Target) {
		TargetModel = Target->Peek_Render_Obj();
		if (TargetModel) {
			while (TargetModel->Get_Container()) {
				TargetModel = TargetModel->Get_Container();
			}
			TargetModel->Add_Ref();
			TargetModel->Set_Transform(Peek_Render_Obj()->Get_Transform());
			TargetModel->Add(Peek_Render_Obj()->Peek_Scene());
		}
		Flags = Target->Flags;
	}
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_proxy.cpp (the client's own string: the assert '!StickySave'
**	l.107 of 0x66B420)
**
**	The proxy buttons (gd_proxy.h): 0x66B240-0x66B740, tables 0xAFA6E8 (GadgetProxyClass) and 0xAFA7BC
**	(RObjProxyGadgetClass). The class's inline slots sit between its functions: 0x66B290 (slot +0xA8) after the
**	first constructor, 0x66B510 (slot +0x0C) after the second. The shortcut bar's proxy button (table 0xAFAC78,
**	constructor 0x66C9C0, gd_scut_proxy.cpp after gd_robj.cpp) derives from RObjProxyGadgetClass.
*/
