// Earth & Beyond client (reconstruction): app\Client\tooltip.cpp (__FILE__ 0xB91938). Notes at the end of the file.
#include "tooltip.h"
#include "sclient.h"
#include "client.h"
#include "dynamic_window_class.h"
#include "dynamic_window_render_object.h"
// fontmanager.h (with fontdatabase.h; its 0xBE67B8 is tsk_game.h's since P-H12-3)
#include "..\shared\auth_product.h"
#include "fontmanager.h"
#include "..\shared\split_string_font.h"

#include "gadget.h"
#include "local_interface_sort.h"
#include "unknown_signalbase.h"
#include "option.h"
#include "tasks\tsk_login.h"
#include "..\packets\pkgadget.h"
#include "..\shared\g_assert.h"
#include "aabox.h"
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds alone: the client's tooltip.obj has no _PermStringInit initialiser (auxdata.h's permstr.h)
#include "..\input\input.h"	// Unknown_42EC60


// 0x51C800's element: unknown_51c800.h (the line count kept for the FAIL_IFs below)
#include "unknown_51c800.h"





// The SignalMap (0x4F9740 / 0x4F98D0), as intrface.cpp's InterfaceSignalMapClass
// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)






























ToolTipClass::ToolTipClass(UIViewClass *view) :
	View(view),
	CurGadget(NULL),
	ShowTime(0),
	Unknown0C(false),
	Unknown0D(false),
	Unknown0E(false),
	NoDelayScale(false),
	Hides(0),
	Window(),
	Unknown18(0.0f, 0.0f)
{
	memset(Lines, 0, sizeof(Lines));
	Window = Create_NEW(new DynamicWindowClass("TOOLTIPS", MAX_LINES));
	Window->Set_Sort_Level(2);
	for (int i = 0; i < MAX_LINES; i++) {
		Lines[i] = new FontSys("TOOLTIP_FONT", 0, NULL);
	}
}


ToolTipClass::~ToolTipClass()
{
	Set_Current_Gadget(NULL);
	for (int i = 0; i < MAX_LINES; i++) {
		REF_PTR_RELEASE(Lines[i]);
	}
	Window = NULL;
}



void ToolTipClass::Update() {
	if (Hides != 0 || View == NULL || View->Unknown2C == NULL) {
		return; }
	GadgetClass *gadget = GadgetClass::Unknown_65F5F0(View->Unknown2C, false, true);	// NAME 3 agree qwen+sonnet
	if (gadget == NULL) {
		UIViewClass *view = View;
		gadget = GadgetClass::Unknown_65F5F0(view->Unknown2C, false, false);
	}
	if (gadget != NULL) {
		const char *text = Unknown0E ? gadget->Unknown24 : gadget->Get_Tooltip_Text();
		if (text == NULL) {
			gadget = NULL;
		} }
	if (gadget != CurGadget) {
		Set_Current_Gadget(gadget);
		return; }
	if (CurGadget == NULL) {
		return;
	}
	if (!Unknown0D && (LeftStuckOn == gadget || RightStuckOn == gadget)) {
		Hide_Window();
		ShowTime = Get_Milliseconds();
		int delay = (gadget->Is_Unknown2C_06() ? 30 : 1200) * 2;
		if (!NoDelayScale) {
			delay = OptionManagerClass::Instance->Get_Float("Interface_Tooltip_Delay") * delay * 0.01f;
		}
		ShowTime += delay;
	}
	if (Unknown0C) {
		CurGadget->Update_Tooltip(false);
		if (CurGadget->Is_Tooltip_Changed()) {
			Hide_Window();
			Show_Window();
		} else {
			Update_Position();
		}
		LocalInterfaceSort sort(View, true);
		if (Window->Peek_Scene() == NULL) {
			Window->Add_Scene((SceneClass *)View->Unknown_50());
		}
	} else if (ShowTime <= Get_Milliseconds()) {
		Show_Window();
	}
	CurGadget->TooltipChanged = false;
}







































bool ToolTipClass::Unknown_6AB850()
{
	FAIL_IF(!Hides) {
		return(false);
	}
	return(--Hides == 0);
}


bool ToolTipClass::Unknown_6AB890()
{
	Hides++;
	Set_Current_Gadget(NULL);
	return(Hides == 1);
}


void ToolTipClass::Play_Hover_Sound()
{
	if (CurGadget) {
		ShowTime = Get_Milliseconds();
		Unknown0D = true;
	}
}





void ToolTipClass::On_Destroy_Gadget(DestroyGadgetEvent *event, GadgetClass *gadget)
{
	FAIL_IF(CurGadget != gadget) {
		return;
	}
	Set_Current_Gadget(NULL);
}
static inline void Unknown_Remove_Callback(SignalMap &map, GadgetClass *gadget, ToolTipClass *view) { SignalBaseClass::MemberCallback<GadgetClass, ToolTipClass, void (ToolTipClass::*)(DestroyGadgetEvent *, GadgetClass *), DestroyGadgetEvent> callback(view, &ToolTipClass::On_Destroy_Gadget); map.Remove(gadget, callback); } static inline void Remove_Destroy_Callback(GadgetClass *gadget, ToolTipClass *view) { Unknown_Remove_Callback(GadgetClass::Get_Signal_Map(), gadget, view); }	// device (D302): inline-helper x2, holds 0x6AB930 0x6AC050	// NAME 3 agree qwen+sonnet [Unknown_Remove_Callback 1 neutral, callback 1 neutral, gadget 3 agree, map 2, view 2, Remove_Destroy_Callback 2, gadget 2, view 2]; was Unknown_Remove_Destroy: neutral (D10); two inline layers and a named callback: the client calls the callback's constructor 0x6AC050 out of line and passes its address by lea


void ToolTipClass::Set_Current_Gadget(GadgetClass *gadget)
{
	if (CurGadget) {
		if (Unknown0E) {
			UIViewClass *view = View->Unknown_20();
			if (view && ((UIClientViewClass *)view)->Client) {
				SpaceClientClass *client = ((UIClientViewClass *)view)->Client;  // NAME 2 builder
				char *name = CurGadget->Unknown24; client->Send_Packet(&RequestGadgetPacketClass(client->Get_Avatar_ID(), 0x10, name)); // NAME 3 agree qwen+sonnet: the gadget's packet name

			}
		}
		Hide_Window();
		Remove_Destroy_Callback(CurGadget, this);
	}
	Unknown0D = false;
	Unknown0E = false;
	CurGadget = gadget;
	if (gadget) {
		gadget->Update_Tooltip(true);
		LoginUnknown18Class *mouse = View->Unknown_44();	// NAME 2 builder: the view's mouse (slot +0x44 returns the client's Mouse)
		if (mouse) {
			Vector2 pos(mouse->Unknown14, mouse->Y);
			if (Unknown18 != pos) {
				Unknown18 = pos;
				CurGadget = NULL;
				ShowTime = 0;
				return;
			}
		}
		ShowTime = Get_Milliseconds();
		int delay = gadget->Is_Unknown2C_06() ? 30 : 1200;
		if (!NoDelayScale) {
			delay = OptionManagerClass::Instance->Get_Float("Interface_Tooltip_Delay") * delay * 0.01f;
		}
		ShowTime += delay;
		GadgetClass::Get_Signal_Map().Add(CurGadget, this, &ToolTipClass::On_Destroy_Gadget);
		if (Unknown_42EC60(0x12, 0)) {
			if (CurGadget->Unknown24) {
				UIViewClass *view = View->Unknown_20();
				if (view && ((UIClientViewClass *)view)->Client) {
					Unknown0E = ((UIClientViewClass *)view)->Client->DebugMode;
				}
			}
			Play_Hover_Sound();
		}
	} else {
		ShowTime = 0;
	}
}



void ToolTipClass::Hide_Window()
{
	if (Unknown0C) {
		Window->Remove_All_Objects(false);
		Window->Remove_Scene();
		if (CurGadget) {
			CurGadget->Unknown2C_08 = false;
		}
		Unknown0C = false;
		Unknown0D = false;
	}
}

























void ToolTipClass::Show_Window()
{
	if (Unknown0C || CurGadget == NULL || View == NULL) {
		return;
	}
	const RefCountPtr<Font32Bit> &font = Lines[0]->Font; // NAME 3 agree qwen+sonnet: alias of the first line's font for the splitter
	SplitStringFontClass split(font);	// NAME 2 builder
	int width = 100;
	GadgetClass *gadget; // NAME 3 agree qwen+sonnet: selected current gadget, read in the chosen branch
	const char *text;
	if (Unknown0E) {
		gadget = CurGadget;
		text = gadget->Unknown24;
	} else {
		gadget = CurGadget;
		text = gadget->Get_Tooltip_Text();
	}
	int lines = MAX_LINES;
	int tries;
	for (tries = 0; tries < MAX_LINES;) {
		split.Split_String(text, (float)width, 0);
		lines = split.Count();
		tries++;
		if (lines <= tries || split.Get_New_Lines() + 1 >= lines) {
			FAIL_IF(lines > MAX_LINES) {
				lines = MAX_LINES;
			}
			goto fits;
		}
		if (width < 600) {
			width += 50;
		}
		lines = MAX_LINES;
	}
fits:
	for (int i = 0; i < lines; i++) {
		Lines[i]->Change_Text(split.Get(i), 2);
		Lines[i]->Set_Has_Focus(!CurGadget->Is_Enabled());
		DynamicWindowElement *element = new Unknown51C800Class(Lines[i], 6);
		Window->Add_Object(element, i);
		element->Release_Ref();
	}
	Update_Position();
	Unknown0C = true;
	if (CurGadget) {
		CurGadget->Unknown2C_08 = true;
	}
}


void ToolTipClass::Update_Position()
{
	LoginUnknown18Class *mouse = View->Unknown_44();	// NAME 2 builder: the view's mouse (slot +0x44 returns the client's Mouse)
	if (mouse) {
		Vector2 coords;
		View->Unknown_65B650(Vector2(mouse->Unknown14, mouse->Y), &coords);
		Vector2 size = Window->Get_Min_Size();
		Window->Layout_Size(size);
		coords.X = size.X * 0.5f + coords.X;
		coords.Y = size.Y * 0.5f + coords.Y;
		coords.X -= 3.0f;
		coords.Y -= 3.0f;
		Window->Set_Center(coords);
		return;
	}
	if (Window->Peek_Scene() == NULL) {
		AABoxClass box;
		CurGadget->Get_Bounding_Box(box);
		Vector2 size = Window->Get_Min_Size();
		Window->Layout_Size(size);
		Vector2 center(box.Center.X, size.Y * 0.5f + box.Center.Y + box.Extent.Y);
		Window->Set_Center(center);
	}
}

/*
**	Reconstruction notes
**
**	The file: tooltip.cpp's __FILE__ (0xB91938) is cited by 0x6AB850 ('!Hides', line 181), 0x6AB8F0
**	('CurGadget != gadget', line 210) and 0x6ABC60 ('lines > MAX_LINES', line 331); the constructor
**	0x6AB320 and the destructor 0x6AB4D0 come before them, with the EH handlers 0xAC14A9 / 0xAC14CB in
**	the same block as 0x6AB930's and 0x6ABC60's (textgadg.cpp's end at 0xAC13xx).
**	Every frame (0x6AB5B0) the gadget under the pointer (gadget.cpp's 0x65F5F0) with a tooltip text
**	(its +0x14, or its name +0x24 in the debug mode) becomes CurGadget (0x6AB930: the DestroyGadgetEvent
**	callback 0x6AB8F0 connected, the delay 1200 ms (30 with the gadget's bit 6) scaled by the option
**	'Interface_Tooltip_Delay' in percent); after the delay 0x6ABC60 splits the text into up to 20 lines
**	(widths 100 to 600 by 50) and 0x6ABE90 places the window at the pointer. 0x6ABBF0 is RequestGadgetPacketClass's
**	inline destructor (0x6AB930 sends it in the debug mode), 0x6ABC10 the inline hide.
*/
