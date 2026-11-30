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
GadgetClass *Unknown_BE5F24 = NULL;
GadgetClass *Unknown_BE5F28 = NULL;
GadgetClass *LastEventGadget = NULL;		// 0xBE5F2C (slot +0x2C: the last gadget an event went to)  // NAME 3 agree qwen+sonnet; was Unknown_BE5F2C: neutral (D10)
GadgetClass *Unknown_BE5F30 = NULL;		// 0xBE5F30 (0x65F780: the gadget under the pointer)  // NAME 1: neutral (D10)
unsigned int Unknown_BE5F34 = 0;		// 0xBE5F34 (slot +0x2C: its mask)  // NAME 1: neutral (D10)
static char LastTooltipName[32];			// 0xBE5EC4 (0x65F340: the last tooltip name)  // NAME 3 agree qwen+sonnet; was Unknown_BE5EC4: neutral (D10)
static int Unknown_BE5F38;				// 0xBE5F38 (0x65F340: its count)  // NAME 1: neutral (D10)
#include "..\shared\auth_product.h"
static int Unknown_B8C9E0 = 0x8000;		// 0xB8C9E0 (the gadgets' ids, from 0x8000 as the client's .data: above every key code the key lists match)  // NAME 1: neutral (D10)
void Unknown_Debug_Print(const char *text);			// NAME 1 [Unknown_Debug_Print]: 0x509E30 (dbgmgr.cpp), the log line

#include "user_click_indicator.h"	// UserClickIndicatorClass (0x6B3A90-0x6B4470)











// the input (input.cpp's neighbourhood, cdecl)
bool Unknown_42EA80(KernelEventClass *event);						// 0x42EA80 (the queue's next event, kept)  // NAME 3 agree qwen+sonnet [event]: neutral
void Unknown_42E8A0(KernelEventClass *event);						// 0x42E8A0 (taken)  // NAME 3 agree qwen+sonnet [event]: neutral
void Unknown_42ECF0(float *x, float *y);							// 0x42ECF0 (the pointer's position, 0..1)  // NAME 1 [x, y]: as scriptedmovie.cpp's
bool Unknown_42EC60(int key, int arg);							// 0x42EC60 (a button down)  // NAME 1 [button, arg]: neutral
unsigned int Get_Milliseconds();										// (unknown_root.h's)	// NAME 5 thunk probable; was Unknown_Get_Ticks
KernelEventClass Unknown_BE5EB0;										// 0xBE5EB0 (0x65F780: the last event; gd_slider.cpp reads it)  // NAME 1: neutral (D10)

// ro_funcs.cpp's (cdecl)
class TextureClass *Unknown_4960C0(RenderObjClass *robj, int arg);					// 0x4960C0  // NAME 3 agree qwen+sonnet [robj, arg 1 neutral]: neutral
bool Unknown_496110(RenderObjClass *robj, float a, float b, float c);	// 0x496110 (a model's highlight)  // NAME 3 agree qwen+sonnet [robj, a 1 neutral, b 1 neutral, c 1 neutral]: as ui_avsel.cpp's
bool Unknown_496620(RenderObjClass *robj);							// 0x496620  // NAME 3 agree qwen+sonnet [robj]: neutral
bool Adjust_Sort_Level(RenderObjClass *robj, int arg, RenderObjClass *model);	// 0x4967F0  // NAME 3 agree qwen+sonnet [robj 3 agree, arg 1 neutral, model 1 neutral]; was Unknown_4967F0: neutral
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (effect.ini's ResetMappers)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: as eff_o.cpp's
RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300  // NAME 3 agree qwen+sonnet [robj]: as ui_avatr.cpp's

// local_interface_sort.cpp's sort object over a model (constructor 0x6E1730, destructor 0x6E18B0)
#include "local_interface_sort.h"	// InterfaceSortClass (0x6E0E80-0x6E18B0) and the windows' scope 0x541980








SignalMap &GadgetClass::Get_Signal_Map()
{
	static SignalMap _map;
	return(_map);
}

// 0x65ED50
GadgetClass::GadgetClass(unsigned int mask) :
	Id(Unknown_B8C9E0++),
	Unknown08(NULL),
	Unknown0C(0),
	Mask(mask),
	Unknown14(NULL),
	Owner(NULL),
	Unknown1C(0),
	Flash(NULL),
	Unknown24(NULL),
	Unknown28(0)
{
	Unknown2C_00 = false;
	InList = false;
	Unknown2C_02 = false;
	Unknown2C_03 = false;
	Unknown2C_04 = false;
	Enabled = true;
	Unknown2C_06 = false;
	TooltipChanged = false;
	Unknown2C_08 = false;
	Destroyed = false;
	Unknown2C_0A = false;
	IsSelected = false;
	FirstSortGroup = false;
	LastSortGroup = false;
}















































GadgetClass::~GadgetClass()
{
	G_ASSERT(Destroyed);
	delete Unknown14;
	Unknown14 = NULL;
	delete Unknown24;
	Unknown24 = NULL;
}



void GadgetClass::Destroy(GadgetClass *del_me)
{
	FAIL_IF(!del_me) return;
	Get_Signal_Map().emit(del_me, DestroyGadgetEvent());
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
		if (gadget->Unknown14) {
			delete gadget->Unknown14;
			gadget->Unknown14 = NULL;
			gadget->TooltipChanged = true;
		}
		return;
	}
	if (!gadget->Unknown24) {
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
	if (gadget->Unknown14 && strcmp(gadget->Unknown14, text) == 0) {
		delete text;
		return;
	}
	delete gadget->Unknown14;
	gadget->Unknown14 = text;
	gadget->TooltipChanged = true;
}

void GadgetClass::Set_Unknown14(const char *text)
{
	if (Unknown14) {
		delete Unknown14;
		Unknown14 = NULL;
	}
	if (text && *text) {
		Unknown14 = nstrdup(text);
	}
	TooltipChanged = true;
}

const char *GadgetClass::Get_Tooltip_Text()
{
	return(Unknown14);
}

void GadgetClass::Set_Tooltip_Name(GadgetClass *gadget, const char *format, ...)
{
	if (format && *format) {
		if (gadget->Unknown24) {
			delete gadget->Unknown24;
		}
		char name[36];
		va_list args;
		va_start(args, format);
		_vsnprintf(name, 31, format, args);
		name[31] = '\0';
		if (strcmp(LastTooltipName, name) != 0) {
			Unknown_BE5F38 = 0;
			strcpy(LastTooltipName, name);
		}
		char suffix[8];
		sprintf(suffix, "_%d", Unknown_BE5F38++);
		strcat(name, suffix);
		gadget->Unknown24 = nstrdup(name);
	}
}

bool GadgetClass::Unknown_2C(KernelEventClass *event, float x, float y, unsigned int mask)
{
	if (Owner) {
		Owner->Unknown_44(mask, event, this);
	}
	event->Key = (unsigned short)Id;
	Unknown_BE5F34 = mask;
	LastEventGadget = this;
	return(true);
}

bool GadgetClass::Unknown_34(KernelEventClass *event, float x, float y, unsigned int mask)
{
	mask &= Mask;
	if (Unknown28 > 0.0f) {
		Unknown28 -= WW3D::Get_Frame_Time() * 0.001f;
		Unknown28 = (0.0f > Unknown28) ? 0.0f : Unknown28;
	}
	if (mask & 1) {
		Toggle_Unknown2C_00();
	}
	if (mask) {
		return(Unknown_2C(event, x, y, mask));
	}
	return(false);
}




























































































GadgetClass *GadgetClass::Unknown_65F5F0(GadgetListManagerClass *manager, bool a, bool b)
{
	FAIL_IF(!manager) return(NULL);
	return(manager->Unknown_661AA0(a, b));
}

void GadgetClass::Enable(bool on)
{
	Enabled = on;
	if (!on) {
		if (Unknown_BE5F24 == this) {
			Unknown_BE5F24 = NULL;
		}
		if (Unknown_BE5F28 == this) {
			Unknown_BE5F28 = NULL;
		}
		Stop_Flashing();
	}
}

// NOT EXACT: shape / order (masked residue 13 rows, 0x101/0x102 inline instead of after 0x42EC60 and the client's second cmp ax,bp in both Up tests; written from the client's 0x65F780 for the proof-of-concept client: the input's next event to the
// manager's gadgets: the held gadget first, then every gadget under the pointer)
KernelEventClass GadgetClass::Process_Input(GadgetListManagerClass *manager)
{
	KernelEventClass event;	// NAME 3 agree qwen+sonnet
	LastEventGadget = NULL;
	Unknown_BE5F34 = 0;
	bool got = Unknown_42EA80(&event);
	while (got) {
		Unknown_42E8A0(&event);
		if (event.Key != 0x10 && event.Key != 0x11 && event.Key != 0x12) {
			break;
		}
		got = Unknown_42EA80(&event);
	}
	if (event.Key == 0) {
		event.Key = 0;
		event.Flags = 0;
		Unknown_42ECF0(&event.Unknown04, &event.Unknown08);
		event.Unknown0C = 0;
	}
	Unknown_BE5EB0 = event;
	float x = (event.Unknown04 < 0.0f) ? 0.0f : ((event.Unknown04 > 1.0f) ? 1.0f : event.Unknown04);
	float y = (event.Unknown08 < 0.0f) ? 0.0f : ((event.Unknown08 > 1.0f) ? 1.0f : event.Unknown08);

	unsigned int mask = 0;	// NAME 3 agree qwen+sonnet
	if (event.Key != 0) {
		if (event.Key == 1) {
			if (!(event.Flags & 0x1000)) { mask |= 1; }
			if (event.Flags & 0x1000) { mask |= 4; }	// (the client tests Up twice)
		} else if (event.Key == 2) {
			if (!(event.Flags & 0x1000)) { mask |= 0x10; }
			if (event.Flags & 0x1000) { mask |= 0x40; }
		}
		if (mask == 0) {
			if (event.Key == 0x101 || event.Key == 0x102) {
				mask = 0x1000;
			} else { mask = 0x100; }
		}
		if (event.Is_Shift()) {
			mask |= 0x200;
		}
		if (event.Is_Ctrl()) {
			mask |= 0x400;
		}
		if ((bool)event.Alt) {
			mask |= 0x800;
		}
	}
	if (event.Key == 0 || event.Key == 1 || event.Key == 2 || event.Key == 0x10 || event.Key == 0x11 || event.Key == 0x12) {
		if (Unknown_42EC60(1, 0)) { mask |= 2; } else { mask |= 8; }
		if (Unknown_42EC60(2, 0)) { mask |= 0x20; } else { mask |= 0x80; }
	}

	GadgetClass *handled = NULL;
	bool over = false;
	bool front = false;
	GadgetClass *held = NULL;
	GadgetClass **sticky = NULL;
	if ((mask & 5) && Unknown_BE5F24) {
		sticky = &Unknown_BE5F24;
	} else if ((mask & 0x50) && Unknown_BE5F28) {
		sticky = &Unknown_BE5F28;
	} else if ((mask & 2) && Unknown_BE5F24) {
		sticky = &Unknown_BE5F24;
	} else if ((mask & 0x20) && Unknown_BE5F28) {
		sticky = &Unknown_BE5F28;
	} else if ((mask & 8) && Unknown_BE5F24) {
		sticky = &Unknown_BE5F24;
	} else if ((mask & 0x80) && Unknown_BE5F28) {
		sticky = &Unknown_BE5F28;
	}
	if (sticky && *sticky) {
		held = *sticky;
		(*sticky)->Is_Over(x, y);
		(*sticky)->Unknown_34(&event, x, y, mask);
		if (*sticky) {
			handled = *sticky;
			front = true;
			over = true;
		}
	}

	static std::vector<GadgetClass *> _under;
	_under.clear();
	GadgetClass *last_over = Unknown_BE5F30;
	Unknown_BE5F30 = NULL;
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
			_under.push_back(gadget);
			gadget->Unknown2C_02 = true;
			if (!over) {
				over = true;
				gadget->Unknown2C_04 = true;
				Unknown_BE5F30 = gadget;
			} else {
				gadget->Unknown2C_04 = false;
			}
			gadget->Unknown2C_03 = false;
			if (!handled && gadget->Enabled) {
				if (!front) {
					gadget->Unknown2C_03 = true;
					front = true;
					if (last_over == gadget && !gadget->Flash) {
						gadget->Start_Flashing(false, NULL);
					}
				}
				if (gadget->Unknown_34(&event, x, y, mask)) {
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
			gadget->Unknown2C_02 = false;
			if (!handled && (gadget->Mask & mask & 0x100) && gadget->Enabled && gadget->Unknown_34(&event, x, y, mask)) {
				handled = gadget;
			}
		}
	}
	manager->GadgetsUnderPointer.swap(_under);
	if (handled && (mask & 0x1111) && manager->Has_Gadgets(handled->Unknown08)) {
		Get_Signal_Map().emit((void *)handled->Unknown08, GadgetGroupToFrontEvent(handled->Unknown08));
	}
	return(event);
}




void GadgetClass::Set_Sort_Order(int arg)
{
	Unknown0C = arg;
}

void GadgetClass::Unknown_65FFC0(int arg, GadgetClass *gadget)
{
	if (!gadget) {
		gadget = this;
	}
	Unknown0C = gadget->Unknown0C + arg;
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

void GadgetClass::Unknown_54(GadgetListManagerClass *manager, InterfaceClass *iface)
{
	FAIL_IF(!manager) return;
	Unknown08 = iface;
	manager->Add_Gadget(this);
	InList = true;
}

void GadgetClass::Unknown_58(GadgetListManagerClass *manager)
{
	FAIL_IF(!manager) return;
	manager->Remove_Gadget(this);
	Unknown08 = NULL;
	InList = false;
	if (Unknown_BE5F24 == this) {
		Unknown_BE5F24 = NULL;
	}
	if (Unknown_BE5F28 == this) {
		Unknown_BE5F28 = NULL;
	}
	if (LastEventGadget == this) {
		LastEventGadget = NULL;
		Unknown_BE5F34 = 0;
	}
}

bool GadgetClass::Unknown_68()
{
	GadgetClass **sticky;
	if (Unknown_BE5F34 & 0x10) {
		sticky = &Unknown_BE5F28;
	} else if (Unknown_BE5F34 & 0x0F) {
		sticky = &Unknown_BE5F24;
	} else if (Unknown_BE5F34 & 0xF0) {
		sticky = &Unknown_BE5F28;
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






void GadgetClass::Unknown_6C()
{
	GadgetClass **sticky;
	if (Unknown_BE5F34 & 0x40) {
		sticky = &Unknown_BE5F28;
	} else if (Unknown_BE5F34 & 0x0F) {
		sticky = &Unknown_BE5F24;
	} else if (Unknown_BE5F34 & 0xF0) {
		sticky = &Unknown_BE5F28;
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

void GadgetClass::Delete()
{
	if (Unknown_BE5F24) {
		Unknown_BE5F24->Unknown_6C();
	}
	if (Unknown_BE5F28) {
		Unknown_BE5F28->Unknown_6C();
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
	RenderObjClass *model = Unknown2C_0A ? NULL : Unknown_24(&position, &frame, indicator);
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
		LocalInterfaceSort sort(Unknown_497300(model));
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
				Flash->Clone->Set_Animation(anim, frame, 0);
			}
			Flash->Clone->Add(scene);
			if (indicator) {
				Flash->Indicator = new UserClickIndicatorClass;
				if (!Flash->Indicator->Initialize(view)) {
					delete Flash->Indicator;
					Flash->Indicator = NULL;
				}
			}
			Get_Signal_Map().emit((GadgetClass *)NULL, FlashingGadgetEvent(this));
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
		Get_Signal_Map().emit((GadgetClass *)NULL, FlashingGadgetEvent(this));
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

bool GadgetClass::Is_Double_Clicked()
{
	return(Unknown2C_00);
}

void GadgetClass::Toggle_Unknown2C_00()
{
	if (Unknown28 > 0.0f) {
		Unknown2C_00 = true;
		Unknown28 = 0.0f;
	} else {
		Unknown2C_00 = false;
		Unknown28 = 0.5f;
	}
}


































































































static inline bool Is_Hovered_Front(GadgetClass *gadget) { return((bool)(gadget->Is_Mouse_Over() ? gadget->Unknown2C_03 : 0)); }	// (inline: one word load, as ui_talkt.cpp's)  // NAME 3 agree qwen+sonnet; was Is_Unknown2C_02_03: neutral (D10)
// 0x6609A0 (the flash's frame: a one-second pulse unless the gadget is held under the pointer)
void GadgetClass::Update_Flash()
{
	FAIL_IF(!Flash) return;
	float alpha = 1.0f;
	bool pulse = true;
	if (Is_Hovered_Front(this)) {
		if (Flash->Unknown0C) {
			pulse = false;
		} else {
			Flash->Unknown0C = true;
		}
	} else {
		if (Flash->Unknown0C) {
			if (IsSelected) {
				Flash->Unknown0C = false; return;
			}
			Stop_Flashing(); return;
		}
		float t = (float)(Get_Milliseconds() % 1000) * 0.001f - 0.5f;
		alpha = (t < 0.0f) ? (t * -2.0f) : (t + t);
	}
	float frame = 0.0f;
	Vector3 position;
	RenderObjClass *model = Unknown_24(&position, &frame, Flash->Indicator != NULL);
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
RectangleGadgetClass::RectangleGadgetClass(int a, int b, int c, int d, int e) :
	GadgetClass(e)
{
	X = (float)a * 0.0015625f;
	Y = (float)b * 0.0020833334f;
	Width = (float)c * 0.0015625f;
	Height = (float)d * 0.0020833334f;
}

// 0x660DD0
bool RectangleGadgetClass::Is_Over(float x, float y)
{


	return(x >= X && x <= Width + X && y >= Y && y <= Height + Y);
}

// 0x660E40
void RectangleGadgetClass::Get_Bounding_Box(AABoxClass &box) const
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

// Interim placement (D137): textgadg.h's flag constants (.rdata 0xB08C90-0xB08CC4, the client's values; their
// object is not known; a file that reads them would fold them, the client reads them from memory)
extern const int Unknown_B08C90 = 0x1;
extern const int Unknown_B08C94 = 0x2;
extern const int Unknown_B08C98 = 0x4;
extern const int TextGadgetFlags = 0x8;	// NAME 3 agree qwen+sonnet; was Unknown_B08C9C
extern const int Unknown_B08CA0 = 0x10;
extern const int Unknown_B08CA8 = 0x40;
extern const int Unknown_B08CAC = 0x80;
extern const int Unknown_B08CB0 = 0x100;
extern const int Unknown_B08CB4 = 0x200;
extern const int Unknown_B08CB8 = 0x400;
extern const int Unknown_B08CBC = 0x800;
extern const int Unknown_B08CC0 = 0x1000;
extern const int TEXT_GADGET_FLAGS = 0x2C0;
