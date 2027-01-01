// Earth & Beyond client (reconstruction): app\Client\gd_slot_data.cpp (__FILE__ 0xB8D684). Notes at the end of the file.
#include "gd_slot_data.h"
#include "ui_scut.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "gadget.h"
#include "ui_slot_data.h"	// SlotIFace's class (its slot +0x98)


























































SlotDataGadget::SlotDataGadget(SlotDataInterface *slot_iface, SlotDataRenderClass *slot_render) :	// NAME 5 thunk A [slot_iface 2 builder, slot_render 2 builder]: the class's; the asserts' members
	UIMeshGadgetClass(slot_render->Mesh, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE | GadgetClass::SHIFTHELD | GadgetClass::CTRLHELD | GadgetClass::ALTHELD), SlotIFace(slot_iface), SlotRender(slot_render), ReportEvents(true)
{
	G_ASSERT(SlotIFace);
	FAIL_IF(!SlotRender) return;
	SlotRender->Add_Ref();
	Set_Tooltip(this, "GD_SLOT_DATA", "NORMAL_SLOT", "Unused Slot");
	IsTooltipQuick = false;
}

SlotDataGadget::~SlotDataGadget()
{
	Set_Slot(-1);
	REF_PTR_RELEASE(SlotRender);
	SlotIFace = NULL;
}














void SlotDataGadget::Set_Slot(int slot)
{
	FAIL_IF(!SlotRender) return;
	SlotRender->Set_Slot(slot);
	if (slot == -1) {
		Set_Tooltip(this, "GD_SLOT_DATA", "NORMAL_SLOT", "Unused Slot");
	} else {
		Set_Tooltip(this, "GD_SLOT_DATA", "NORMAL_SLOT", "Empty Slot");
	}
}


int SlotDataGadget::Get_Slot()
{
	FAIL_IF(!SlotRender) return(-1);
	return(SlotRender->Unknown20);
}













SlotDataClass *SlotDataGadget::Unknown_670950()	// NAME 1 neutral: the header's
{
	FAIL_IF(!SlotRender) return(0);
	return(SlotRender->SlotData);
}





void SlotDataGadget::Update_Tooltip(bool current)
{
	FAIL_IF(!SlotRender) return;
	std::string text;
	const char *entry = SlotRender->Get_Tooltip_String(&text);	// NAME 2 builder: the entry of tooltip.ini's GD_SLOT_DATA section
	if (entry) {
		Set_Tooltip(this, "GD_SLOT_DATA", entry, text.c_str());
	}
}











void SlotDataGadget::Enable(bool on)
{
	if (on) {
		Unknown_66C360();
	} else {
		Unknown_66C2D0();
	}
	GadgetClass::Enable(on);
}











bool SlotDataGadget::Is_Over(float x, float y)
{
	return(RenderObjGadgetClass::Is_Over(x, y));
}











bool SlotDataGadget::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
{
	bool handled = false;
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			Unknown_66C2D0();
			GadgetClass::Action(event, x, y, mask);
			Sticky_Acquire();
			handled = true;
			if (SlotRender) {
				SlotRender->Unknown_3C();
			}
		}
		if (((mask & LEFTRELEASE) && LeftStuckOn == this) || ((mask & RIGHTRELEASE) && RightStuckOn == this)) {
			Unknown_66C360();
			GadgetClass::Action(event, x, y, mask);
			Sticky_Release();
			handled = true;
		}
		if (((mask & LEFTHELD) && LeftStuckOn == this) || ((mask & RIGHTHELD) && RightStuckOn == this)) {
			GadgetClass::Action(event, x, y, mask);
			handled = true;
		}
		if (handled && ReportEvents) {










			FAIL_IF(!SlotIFace) return(true);
			SlotIFace->Unknown_98(this, event, mask);
		}
	}
	return(handled);
}

void SlotDataGadget::Unknown_670C90(bool on)
{
	ReportEvents = on;
}

void SlotDataGadget::Update_Render(bool arg)  // NAME 5 thunk probable [arg 1]
{
	FAIL_IF(!SlotRender) return;
	SlotRender->Update_Render(arg);
}









RenderObjClass *SlotDataGadget::Get_Flash_Model(Vector3 *position, float *frame, bool indicator)
{
	return(RenderObjGadgetClass::Get_Flash_Model(position, frame, indicator));
}








void SlotDataGadget::Set_Texture(class TextureClass *texture)
{
	G_ASSERT(false);
}

Vector3 SlotDataGadget::Unknown_9C()
{
	Vector3 color = RenderObjGadgetClass::Unknown_9C();
	if (SlotRender && SlotRender->Unknown_38(color)) {
		color.X *= 0.35f;
		color.Y *= 0.35f;
		color.Z *= 0.35f;
	}
	return(color);
}

Vector3 SlotDataGadget::Unknown_A0()
{
	Vector3 color = RenderObjGadgetClass::Unknown_A0();
	if (SlotRender) {
		SlotRender->Unknown_38(color);
	}
	return(color);
}





SlotDataShortcutGadget::SlotDataShortcutGadget(SlotDataInterface *slot_iface, SlotDataRenderClass *slot_render, LayerClass &layer) :	// NAME 5 thunk A [slot_iface 2 builder, slot_render 2 builder, layer 3 agree]: the class's; as the header's
	SlotDataGadget(slot_iface, slot_render),
	ShortcutOwner(NULL)
{
	RenderObjGadgetClass::Set_Layer(&layer);
	FAIL_IF(!SlotRender) return;
	SlotRender->Unknown_6A8EC0();
}








void SlotDataShortcutGadget::On_Destroy()
{
	if (ShortcutOwner) {
		ShortcutOwner->Clear_Shortcut(this);
		G_ASSERT(!ShortcutOwner);
	}
}







void SlotDataShortcutGadget::Unknown_7C(int arg)
{
	G_ASSERT(!ShortcutOwner);
	ShortcutOwner = (UIScutBarClass *)arg;
	SlotDataGadget::Update_Render(1);
}









void SlotDataShortcutGadget::Unknown_80(int arg)
{
	G_ASSERT(ShortcutOwner);
	ShortcutOwner = NULL;
}






void SlotDataShortcutGadget::Unknown_84(GadgetClass *scut_gadg)	// NAME 1 neutral [scut_gadg 5 assert]: the header's
{

	FAIL_IF(!scut_gadg) return;
	FAIL_IF(!SlotRender) return;
	Update_Render(0);
	if (scut_gadg->Is_Tooltip_Shown()) {
		std::string text;
		const char *entry = SlotRender->Get_Tooltip_String(&text);	// NAME 2 builder: the entry of tooltip.ini's GD_SLOT_DATA section
		if (entry) {
			Set_Tooltip(scut_gadg, "GD_SLOT_DATA", entry, text.c_str());
		}
	}
}
/*
**	Reconstruction notes.
**
**	The object: __FILE__ 0xB8D684 from 0x670650 to 0x671150's end; the guarded initialiser of
**	std::ctype<unsigned short>::id that closes every object including <string> sits at 0x671150's tail, and 0x671300
**	starts the next object (a UIMeshBttnClass over a UV control, table 0xAFB278: no __FILE__ of its own, left out).
**	0x670600 and the initialiser before 0x670650 are gd_slider.cpp's.
*/
