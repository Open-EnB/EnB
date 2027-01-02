// Earth & Beyond client (reconstruction): app\client\gadget.cpp. Notes at the end of the file.
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <vector>
#include "gadget.h"
#include "..\kernel\kernel.h"
#include "sclient.h"
#include "uiview.h"
#include "control_keys_manager.h"
#include "rendobj.h"
#include "ww3d.h"
#include "aabox.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\nstrdup.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
SpaceClientClass *Unknown_BE5F20 = NULL;	// 0xBE5F20 (sclient.cpp's /art name sets it; inside this object's .bss in the client)  // NAME 1: neutral (D10)
GadgetClass *LeftStuckOn = NULL;	// NAME 2 builder (RA's StuckOn); was Unknown_BE5F24
GadgetClass *RightStuckOn = NULL;	// NAME 2 builder (RA's StuckOn); was Unknown_BE5F28
GadgetClass *LastEventGadget = NULL;		// 0xBE5F2C (slot +0x2C: the last gadget an event went to)  // NAME 3 agree qwen+sonnet; was Unknown_BE5F2C: neutral (D10)
GadgetClass *TopmostGadgetUnderPointer = NULL;		// 0xBE5F30 (0x65F780: the gadget under the pointer)  // NAME 2 builder: Process_Input keeps the first gadget under the pointer; was Unknown_BE5F30
unsigned int LastEventMask = 0;		// 0xBE5F34 (slot +0x2C: its mask)  // NAME 2 builder: the mask of the last event a gadget took; was Unknown_BE5F34
static char LastTooltipName[32];			// 0xBE5EC4 (0x65F340: the last tooltip name)  // NAME 3 agree qwen+sonnet; was Unknown_BE5EC4: neutral (D10)
static int TooltipNameCount = 0;			// 0xBE5F38 (0x65F340: its count)  // NAME 2 builder: numbers repeated tooltip names; was Unknown_BE5F38
#include "..\shared\auth_product.h"
static int NextGadgetId = 0x8000;		// 0xB8C9E0 (the gadgets' ids, from 0x8000 as the client's .data: above every key code the key lists match)  // NAME 2 builder: the constructor hands it out as the id; was Unknown_B8C9E0
#include "..\dbgmgr\dbgmgr.h"

#include "user_click_indicator.h"	// UserClickIndicatorClass (0x6B3A90-0x6B4470)










// the input (input.cpp's neighbourhood, cdecl)
#include "..\input\input.h"



#include "shared/auxdata/unknown_root_time.h"	// Get_Milliseconds alone: the client's gadget.obj has no _PermStringInit initialiser (auxdata.h's permstr.h); PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown
KernelEventClass LastProcessedEvent;										// 0xBE5EB0 (0x65F780: the last event; gd_slider.cpp reads it)  // NAME 2 builder; was Unknown_BE5EB0: order-fit, 25 names tried

// ro_funcs.cpp's (cdecl)
#include "..\shared\ro_funcs.h"






// local_interface_sort.cpp's sort object over a model (constructor 0x6E1730, destructor 0x6E18B0)
#include "local_interface_sort.h"	// InterfaceSortClass (0x6E0E80-0x6E18B0) and the windows' scope 0x541980








SignalMap &GadgetClass::Get_Gadget_Signals()
{
	static SignalMap _signals;	// NAME 2 builder; was _map: order-fit, 7 names tried
	return(_signals);
}

// 0x65ED50
GadgetClass::GadgetClass(unsigned int mask) :
	Id(NextGadgetId++),
	Interface(NULL),
	SortOrder(0),
	Flags(mask),
	Tooltip(NULL),
	Peer(NULL),
	Unknown1C(0),
	Flash(NULL),
	TooltipName(NULL),
	DoubleClickTimer(0)
{
	IsDoubleClicked = false;
	InList = false;
	IsMouseOver = false;
	IsFrontHover = false;
	IsTopmostUnderPointer = false;
	Enabled = true;
	IsTooltipQuick = false;
	TooltipChanged = false;
	IsTooltipShown = false;
	Destroyed = false;
	HighlightDisabled = false;
	IsSelected = false;
	FirstSortGroup = false;
	LastSortGroup = false;
}















































GadgetClass::~GadgetClass()
{
	G_ASSERT(Destroyed);
	delete Tooltip;
	Tooltip = NULL;
	delete TooltipName;
	TooltipName = NULL;
}



void GadgetClass::Destroy(GadgetClass *del_me)
{
	FAIL_IF(!del_me) return;
	Get_Gadget_Signals().emit(del_me, DestroyGadgetEvent());
	del_me->Enable(false);
	del_me->Destroyed = true;
	del_me->On_Destroy();
	delete del_me;
}

void GadgetClass::On_Destroy()
{
}































void GadgetClass::Set_Tooltip(GadgetClass *gadget, const char *section, const char *entry, ...)
{
	if (!section) {
		if (gadget->Tooltip) {
			delete gadget->Tooltip;
			gadget->Tooltip = NULL;
			gadget->TooltipChanged = true;
		}
		return;
	}
	if (!gadget->TooltipName) {
		Set_Tooltip_Name(gadget, "%s_%s", section, entry);
	}
	static INIClass _ini;
	if (!_ini.Is_Loaded()) {
		_ini.Load("tooltip.ini");
	}
	enum { _max = 1023 };
	char def[_max + 1];
	def[_max] = '\0';
	sprintf(def, "ToolTip [%s]:%s not found!", section, entry);
	FAIL_IF(def[_max]) {
		def[_max] = '\0';
	}
	char *text;
	char *newtip = _ini.Get_Alloc_String(section, entry, def);
	if (newtip) {
		va_list args;
		va_start(args, entry);
		_vsnprintf(def, _max, newtip, args);




		G_ASSERT(!def[_max]);
		if (def[0] != '\0' && strcmp(def, newtip) != 0) {
			text = nstrdup(def);
		} else {
			text = nstrdup(newtip);
		}
		free(newtip);
	} else {



		G_ASSERT(newtip);
		text = nstrdup(def);
	}
	if (gadget->Tooltip && strcmp(gadget->Tooltip, text) == 0) {
		delete text;
		return;
	}
	delete gadget->Tooltip;
	gadget->Tooltip = text;
	gadget->TooltipChanged = true;
}

void GadgetClass::Set_ToolTip(const char *text)  // NAME 5 thunk probable [text 2]
{
	if (Tooltip) {
		delete Tooltip;
		Tooltip = NULL;
	}
	if (text && *text) {
		Tooltip = nstrdup(text);
	}
	TooltipChanged = true;
}

const char *GadgetClass::Get_Tooltip_Text()
{
	return(Tooltip);
}

void GadgetClass::Set_Tooltip_Name(GadgetClass *gadget, const char *format, ...)
{
	if (format && *format) {
		if (gadget->TooltipName) {
			delete gadget->TooltipName;
		}
		char name[36];
		va_list args;
		va_start(args, format);
		_vsnprintf(name, 31, format, args);
		name[31] = '\0';
		if (strcmp(LastTooltipName, name) != 0) {
			TooltipNameCount = 0;
			strcpy(LastTooltipName, name);
		}
		char suffix[8];
		sprintf(suffix, "_%d", TooltipNameCount++);
		strcat(name, suffix);
		gadget->TooltipName = nstrdup(name);
	}
}

bool GadgetClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, x 2, y 2, mask 2]
{
	if (Peer) {
		Peer->Peer_To_Peer(mask, event, this);
	}
	event->Key = (unsigned short)Id;
	LastEventMask = mask;
	LastEventGadget = this;
	return(true);
}

bool GadgetClass::Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask)
{
	mask &= Flags;
	if (DoubleClickTimer > 0.0f) {
		DoubleClickTimer -= WW3D::Get_Frame_Time() / 1000.0f;
		DoubleClickTimer = (0.0f > DoubleClickTimer) ? 0.0f : DoubleClickTimer;
	}
	if (mask & LEFTPRESS) {
		Update_Double_Click();
	}
	if (mask) {
		return(Action(event, x, y, mask));
	}
	return(false);
}




























































































GadgetClass *GadgetClass::Find_Under_Pointer(GadgetListManager *manager, bool enabled_only, bool topmost)
{
	FAIL_IF(!manager) return(NULL);
	return(manager->Unknown_661AA0(enabled_only, topmost));
}

void GadgetClass::Enable(bool on)
{
	Enabled = on;
	if (!on) {
		if (LeftStuckOn == this) {
			LeftStuckOn = NULL;
		}
		if (RightStuckOn == this) {
			RightStuckOn = NULL;
		}
		Stop_Flashing();
	}
}

// 0x65F780 (the button bits as Westwood's GadgetClass::Input (C&C / Red Alert) sets its LEFTPRESS / RIGHTPRESS / LEFTRELEASE / RIGHTRELEASE flags, one if per bit testing the key and the release bit together: the client's repeated cmp ax,bp and the wheel test reached only for other keys; the input's next event to the
// manager's gadgets: the held gadget first, then every gadget under the pointer)
KernelEventClass GadgetClass::Process_Input(GadgetListManager *manager)
{
	KernelEventClass event;	// NAME 3 agree qwen+sonnet
	LastEventGadget = NULL;
	LastEventMask = 0;
	bool got = Peek_Event(&event);  // NAME 2 builder
	while (got) {
		Get_Event(&event);
		if (event.Key != 0x10 && event.Key != 0x11 && event.Key != 0x12) {
			break;
		}
		got = Peek_Event(&event);
	}
	if (event.Key == 0) {
		event.Key = 0;
		event.Flags = 0;
		Get_Pointer_Position(&event.Unknown04, &event.Unknown08);
		event.Unknown0C = 0;
	}
	LastProcessedEvent = event;
	float x = (event.Unknown04 < 0.0f) ? 0.0f : ((event.Unknown04 > 1.0f) ? 1.0f : event.Unknown04);
	float y = (event.Unknown08 < 0.0f) ? 0.0f : ((event.Unknown08 > 1.0f) ? 1.0f : event.Unknown08);

	unsigned int mask = 0;	// NAME 3 agree qwen+sonnet
	if (event.Key != 0) {
		if (event.Key == 1 && !(event.Flags & 0x1000)) { mask |= LEFTPRESS; }
		if (event.Key == 2 && !(event.Flags & 0x1000)) { mask |= RIGHTPRESS; }
		if (event.Key == 1 && (event.Flags & 0x1000)) { mask |= LEFTRELEASE; }
		if (event.Key == 2 && (event.Flags & 0x1000)) { mask |= RIGHTRELEASE; }
		if (event.Key == 0x101 || event.Key == 0x102) { mask |= WHEEL; }
		if (mask == 0) { mask = KEYBOARD; }
		if (event.Is_Shift())
			mask |= SHIFTHELD;

		if (event.Is_Ctrl())
			mask |= CTRLHELD;

		if ((bool)event.Alt)
			mask |= ALTHELD;

	}
	if (event.Key == 0 || event.Key == 1 || event.Key == 2 || event.Key == 0x10 || event.Key == 0x11 || event.Key == 0x12) {
		if (Is_Key_Down(1, 0)) { mask |= LEFTHELD; } else { mask |= LEFTUP; }
		if (Is_Key_Down(2, 0)) { mask |= RIGHTHELD; } else { mask |= RIGHTUP; }
	}

	GadgetClass *handled = NULL;
	bool over = false;
	bool front = false;
	GadgetClass *held = NULL;
	GadgetClass **sticky = NULL;
	if ((mask & (LEFTPRESS | LEFTRELEASE)) && LeftStuckOn) {
		sticky = &LeftStuckOn;
	} else if ((mask & (RIGHTPRESS | RIGHTRELEASE)) && RightStuckOn) {
		sticky = &RightStuckOn;
	} else if ((mask & LEFTHELD) && LeftStuckOn) {
		sticky = &LeftStuckOn;
	} else if ((mask & RIGHTHELD) && RightStuckOn) {
		sticky = &RightStuckOn;
	} else if ((mask & LEFTUP) && LeftStuckOn) {
		sticky = &LeftStuckOn;
	} else if ((mask & RIGHTUP) && RightStuckOn) {
		sticky = &RightStuckOn;
	}
	if (sticky && *sticky) {
		held = *sticky;
		(*sticky)->Is_Over(x, y);
		(*sticky)->Clicked_On(&event, x, y, mask);
		if (*sticky) {
			handled = *sticky;
			front = true;
			over = true;
		}
	}

	static std::vector<GadgetClass *> _gadgets_under_pointer;	// NAME 2 builder; was _under: order-fit, 12 names tried; swapped into the manager's GadgetsUnderPointer
	_gadgets_under_pointer.clear();
	GadgetClass *last_over = TopmostGadgetUnderPointer;  // NAME 2 builder
	TopmostGadgetUnderPointer = NULL;
	GadgetListIteratorClass it(manager);
	GadgetClass *gadget = NULL;
	for (gadget = it.Get(); gadget != NULL; gadget = it.Get()) {
		++it;
		if (gadget->Flash) {
			gadget->Update_Flash();
		}
		if (gadget == held) {
			continue;
		}
		if (gadget->Is_Over(x, y)) {
			_gadgets_under_pointer.push_back(gadget);
			gadget->IsMouseOver = true;
			if (!over) {
				over = true;
				gadget->IsTopmostUnderPointer = true;
				TopmostGadgetUnderPointer = gadget;
			} else {
				gadget->IsTopmostUnderPointer = false;
			}
			gadget->IsFrontHover = false;
			if (!handled && gadget->Enabled) {
				if (!front) {
					gadget->IsFrontHover = true;
					front = true;
					if (last_over == gadget && !gadget->Flash) {
						gadget->Start_Flashing(false, NULL);
					}
				}
				if (gadget->Clicked_On(&event, x, y, mask)) {
					handled = gadget;
					if (handled) {
						if (gadget->Flash) {
							gadget->Stop_Flashing();
						} else {
							gadget->Start_Flashing(false, NULL);
						}
					}
				}
			}
		} else {
			gadget->IsMouseOver = false;
			if (!handled && (gadget->Flags & mask & KEYBOARD) && gadget->Enabled && gadget->Clicked_On(&event, x, y, mask)) {
				handled = gadget;
			}
		}
	}
	manager->GadgetsUnderPointer.swap(_gadgets_under_pointer);
	if (handled && (mask & (LEFTPRESS | RIGHTPRESS | KEYBOARD | WHEEL)) && manager->Has_Gadgets(handled->Interface)) {
		Get_Gadget_Signals().emit((void *)handled->Interface, GadgetGroupToFrontEvent(handled->Interface));
	}
	return(event);
}










void GadgetClass::Set_Sort_Order(int order)
{
	SortOrder = order;
}

void GadgetClass::Set_Relative_Sort_Order(int offset, GadgetClass *gadget)
{
	if (!gadget) {
		gadget = this;
	}
	SortOrder = gadget->SortOrder + offset;
}


































































































































void GadgetClass::Set_First_Sort_Group(bool on)
{
	FAIL_IF(InList) return;
	FAIL_IF(LastSortGroup) return;
	FirstSortGroup = on;
}

void GadgetClass::Set_Last_Sort_Group(bool on)
{
	FAIL_IF(InList) return;
	FAIL_IF(FirstSortGroup) return;
	LastSortGroup = on;
}

void GadgetClass::Add_To_Manager(GadgetListManager *manager, InterfaceMemberClass *iface)  // NAME 2 builder [manager 2, iface 2]
{
	FAIL_IF(!manager) return;
	Interface = iface;
	manager->Add_Gadget(this);
	InList = true;
}

void GadgetClass::Remove(GadgetListManager *manager)
{
	FAIL_IF(!manager) return;
	manager->Remove_Gadget(this);
	Interface = NULL;
	InList = false;
	if (LeftStuckOn == this) {
		LeftStuckOn = NULL;
	}
	if (RightStuckOn == this) {
		RightStuckOn = NULL;
	}
	if (LastEventGadget == this) {
		LastEventGadget = NULL;
		LastEventMask = 0;
	}
}

bool GadgetClass::Sticky_Acquire()
{
	GadgetClass **sticky;
	if (LastEventMask & RIGHTPRESS) {
		sticky = &RightStuckOn;
	} else if (LastEventMask & (LEFTPRESS | LEFTHELD | LEFTRELEASE | LEFTUP)) {
		sticky = &LeftStuckOn;
	} else if (LastEventMask & (RIGHTPRESS | RIGHTHELD | RIGHTRELEASE | RIGHTUP)) {
		sticky = &RightStuckOn;
	} else {
		return(false);
	}
	if (*sticky != NULL) {
		G_ASSERT(*sticky == NULL);
		*sticky = NULL;
		return(false);
	}
	*sticky = this;
	return(true);
}






void GadgetClass::Sticky_Release()
{
	GadgetClass **sticky;
	if (LastEventMask & RIGHTRELEASE) {
		sticky = &RightStuckOn;
	} else if (LastEventMask & (LEFTPRESS | LEFTHELD | LEFTRELEASE | LEFTUP)) {
		sticky = &LeftStuckOn;
	} else if (LastEventMask & (RIGHTPRESS | RIGHTHELD | RIGHTRELEASE | RIGHTUP)) {
		sticky = &RightStuckOn;
	} else {
		return;
	}
	if (*sticky == this) {
		*sticky = NULL;
	} else if (*sticky != NULL) {
		G_ASSERT(*sticky == this);
		Unknown_Debug_Print("warning: tried to release sticky, but belonged to another gadget.");
	}
}

void GadgetClass::Clear_Sticky()
{
	if (LeftStuckOn) {
		LeftStuckOn->Sticky_Release();
	}
	if (RightStuckOn) {
		RightStuckOn->Sticky_Release();
	}
}

void GadgetClass::Get_Bounding_Box(AABoxClass &box) const
{
	box.Center.X = 0; box.Center.Y = 0; box.Center.Z = 0; box.Extent.X = 0; box.Extent.Y = 0; box.Extent.Z = 0;
}

GadgetFlashStruct::~GadgetFlashStruct()
{
	REF_PTR_RELEASE(Model);
	REF_PTR_RELEASE(Clone);
	if (Indicator) {
		delete Indicator;
		Indicator = NULL;
	}
}
















// 0x6603A0
void GadgetClass::Start_Flashing(bool indicator, UIViewClass *view)
{
	float frame = 0.0f;
	Vector3 position;
	RenderObjClass *model = HighlightDisabled ? NULL : Get_Flash_Model(&position, &frame, indicator);  // NAME 2 builder
	if (Flash) {
		if (model == Flash->Model) {
			return;
		}
		//
		// Stop the old flash first.
		//
		Stop_Flashing();
		G_ASSERT(!Flash);
	}
	if (model) {
		SceneClass *scene = model->Peek_Scene();
		LocalInterfaceSort sort(Create_Peek(model));	// NAME 2 builder: the sort it holds for the scope
		Flash = new GadgetFlashStruct;
		Flash->Clone = model->Clone();
		model->Add_Ref();
		if (Flash->Model) {
			Flash->Model->Release_Ref();
		}
		Flash->Model = model;
		if (!Unknown_496620(Flash->Clone) && !indicator) {
			Stop_Flashing();
		} else {
			Adjust_Sort_Level(Flash->Clone, -1, Flash->Model);
			Unknown_496AE0(Flash->Clone, 0);
			HAnimClass *anim = model->Peek_Animation();
			if (anim) {
				Flash->Clone->Set_Animation(anim, frame, RenderObjClass::ANIM_MODE_MANUAL);
			}
			Flash->Clone->Add(scene);
			if (indicator) {
				Flash->Indicator = new UserClickIndicatorClass;
				if (!Flash->Indicator->Initialize(view)) {
					delete Flash->Indicator;
					Flash->Indicator = NULL;
				}
			}
			Get_Gadget_Signals().emit((GadgetClass *)NULL, FlashingGadgetEvent(this));
			Update_Flash();
		}
	}
}

void GadgetClass::Stop_Flashing()
{
	if (Flash) {
		Flash->Clone->Remove();
		delete Flash;
		Flash = NULL;
		Get_Gadget_Signals().emit((GadgetClass *)NULL, FlashingGadgetEvent(this));
	}
}

void GadgetClass::Update_Flash_Transform()
{
	if (Flash && Flash->Clone) {
		RenderObjClass *model = Flash->Model;
		if (model) {
			Flash->Clone->Set_Transform(model->Get_Transform());
		}
	}
}

bool GadgetClass::Is_Double_Clicked() const
{
	return(IsDoubleClicked);
}

void GadgetClass::Update_Double_Click()
{
	if (DoubleClickTimer > 0.0f) {
		IsDoubleClicked = true;
		DoubleClickTimer = 0.0f;
	} else {
		IsDoubleClicked = false;
		DoubleClickTimer = 0.5f;
	}
}



































































































// 0x6609A0 (the flash's frame: a one-second pulse unless the gadget is held under the pointer)
void GadgetClass::Update_Flash()
{
	FAIL_IF(!Flash) return;
	float alpha = 1.0f;
	bool pulse = true;
	if (Is_Hovered_Front()) {
		if (Flash->WasHovered) {
			pulse = false;
		} else {
			Flash->WasHovered = true;
		}
	} else {
		if (Flash->WasHovered) {
			if (IsSelected) {
				Flash->WasHovered = false; return;
			}
			Stop_Flashing(); return;
		}
		float t = (float)(Get_Milliseconds() % 1000) / 1000.0f - 0.5f;	// NAME 2 builder
		alpha = (t < 0.0f) ? (t * -2.0f) : (t + t);
	}
	float frame = 0.0f;
	Vector3 position;
	RenderObjClass *model = Get_Flash_Model(&position, &frame, Flash->Indicator != NULL);  // NAME 2 builder
	if (model != Flash->Model || Unknown_4960C0(model, 0) != Unknown_4960C0(Flash->Clone, 0)) {
		Stop_Flashing();
		if (!model) {
			return;
		}
		Start_Flashing(false, NULL);
		if (!Flash) {
			return;
		}
	}
	Vector3 current = Flash->Clone->Get_Position();
	if (position != current) {
		Flash->Clone->Set_Position(position);
	}
	if (Flash->Indicator) {
		Flash->Indicator->Unknown_6B3F50(Flash->Clone->Get_Bounding_Sphere());
	}
	if (pulse && !Unknown_496110(Flash->Clone, alpha, alpha, alpha)) {
		Flash->Clone->Set_Hidden(alpha < 0.5f);
	}
}



// 0x660D30
Gadget2DClass::Gadget2DClass(int x, int y, int width, int height, int mask) :  // NAME 2 builder
	GadgetClass(mask)
{
	X = (float)x * 0.0015625f;
	Y = (float)y * 0.0020833334f;
	Width = (float)width * 0.0015625f;
	Height = (float)height * 0.0020833334f;
}

// 0x660DD0
bool Gadget2DClass::Is_Over(float x, float y)
{


	return(x >= X && x <= Width + X && y >= Y && y <= Height + Y);
}

// 0x660E40
void Gadget2DClass::Get_Bounding_Box(AABoxClass &box) const
{
	box.Center.X = Width * 0.5f + X;
	box.Center.Y = Height * 0.5f + Y;
	box.Center.Z = 0.0f;
	box.Extent.X = Width * 0.5f;
	box.Extent.Y = Height * 0.5f;
	box.Extent.Z = 0.0f;
}
/*
**	Reconstruction notes
**
**	The client's window (app-functions.json, __FILE__ 0xB8C9F4): the function-local SignalMap 0x65ECE0 and the
**	constructor 0x65ED50 first (no assert; the gadgets' id counter 0xB8C9E0), the destructor 0x65EE60 (line 151,
**	its deleting destructor 0x65EDD0 inlines it), Destroy 0x65EED0 (162), slot +0x04 0x65EF90, the tooltips
**	0x65EFB0 (tooltip.ini, 225-249), 0x65F2D0, 0x65F320, 0x65F340, slots +0x2C 0x65F4B0, +0x34 0x65F500, 0x65F5F0
**	(420), slot +0x40 0x65F640, the input 0x65F780, 0x65FFA0-0x660070 (the sort groups, 726-734), slots +0x54 /
**	+0x58 (740 / 748), the held gadgets +0x68 / +0x6C (777 / 805), +0x70, +0x64, the flash 0x660320-0x6609A0
**	(864, 1036). Functions VC6 inlines into callers earlier in the file (0x6607D0 into 0x65F640, 0x660960 into
**	0x65F500) are ordinary functions defined later: VC6's /Ob2 inlines forward within the file.
**	Set_Tooltip_Name's buffer is 36 bytes (the client's frame), 31 of them used. The flash's RenderObjClass slots, as
**	the client calls them: +0x9C Set_Animation, +0xA4 Peek_Animation, +0xF0 Get_Bounding_Sphere, +0x184 Set_Hidden.
*/
static int Unknown_BE5F3C[2] = {0};  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBE5F3C in gadget.obj's .bss slot 0xBE5E90-0xBE5F68 (S 178-180). PLACEMENT: provisional (D137): gadget or an object without .bss of ours before gd_attrb_skills could own it
