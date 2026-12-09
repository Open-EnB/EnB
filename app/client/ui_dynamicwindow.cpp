// Earth & Beyond client (reconstruction): app\Client\ui_dynamicwindow.cpp (__FILE__ 0xB7EF24). Notes at the end of the file.

#include "gd_dynamicwindow.h"
#include "ui_dynamicwindow.h"
#include "sclient.h"
#include "dynamic_window_class.h"
#include "dynamic_window_text.h"
#include "gadget.h"
#include "local_interface_sort.h"
#include "..\shared\unknown_signalbase.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\shared\g_assert.h"
#include <string>
#include <vector>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>

// 0x589D30
DynamicWindowInterface::DynamicWindowInterface(ClientClass *client, const char *name, int level) :	// NAME 2 builder: the class's constructor (the header's tag)
	InterfaceMemberClass(client),
	MainGadget(NULL),
	NextGadgetId(0x457),
	UnknownA4(0),
	UnknownA8(true),
	UnknownA9(true)
{
	if (name == NULL || *name == '\0') {
		name = "STANDARD_BLANK_WINDOW";
	}
	MainWindow = Create_NEW(new DynamicWindowClass(name, 4));
	MainWindow->Set_Sort_Level(level);
	MainGadget = new DynamicWindowGadgetClass(MainWindow, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3, false);
	MainGadget->Set_Sort_Order(1000);
	MainGadget->Set_Dynamic_Object(MainWindow);
	Unknown64.Unknown_6870E0(MainGadget, 0xFFFFFF, View, 1, 1);
}

// 0x58A0B0
DynamicWindowInterface::~DynamicWindowInterface()
{
	Unknown_58ADA0();
	MainWindow->Remove_All_Objects(false);
	if (MainGadget) {
		Unknown64.Remove_Gadget(MainGadget);
		GadgetClass::Destroy(MainGadget);
		MainGadget = NULL;
	}
	MainWindow = NULL;
}

// 0x58A2C0
void DynamicWindowInterface::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		UnknownA4 = 0;
		Vector2 size = MainWindow->Get_Min_Size();
		MainWindow->Layout_Size(size);
		MainWindow->Add_Scene((SceneClass *)View->Unknown_50());
		InterfaceMemberClass::Activate();
	}
}

// 0x58A390
void DynamicWindowInterface::Deactivate()
{
	MainWindow->Remove_Scene();
	InterfaceMemberClass::Deactivate();
}

// 0x58A3C0
bool DynamicWindowInterface::Process_Input(int key)
{
	if (key != 0xFFFFFF) {
		InterfaceSortScopeClass sort(this);
		GadgetEvent event;
		event.Id = key;
		Unknown_4F7EF0().emit((GadgetCollectionInterface *)this, event);
		return(false);
	}
	if (UnknownA9) {
		Deactivate();
	}
	return(true);
}

// 0x58A4B0
void DynamicWindowInterface::Update_Render()
{
	if (UnknownA8) {
		if ((bool)Peek_Main_Gadget()->Unknown2C_02) {
			UnknownA4 = 0;
			return;
		}
		UnknownA4 += WW3D::Get_Frame_Time();
		if (UnknownA4 > 1000) {
			Deactivate();
		}
	}
}

// 0x58A530
RefCountPtr<RenderObjClass> DynamicWindowInterface::Get_Render_Object()
{
	if (!MainWindow) {
		return(NULL);
	}
	return(MainWindow->Get_Render_Object());
}

// 0x58A580
void DynamicWindowInterface::Set_Position(Vector2 position)
{
	if (View) {
		InterfaceSortScopeClass sort(this);
		MainWindow->Set_Center(position);
		return;
	}
	MainWindow->Set_Center(position);
}

// 0x58A640
void DynamicWindowInterface::Get_Center(Vector2 &center)
{
	MainWindow->Get_Center(center);
}

























































































































// 0x58A670
void DynamicWindowInterface::Add_Object(DynamicWindowElement *object, int row_index)
{
	FAIL_IF(!object) return;
	MainWindow->Add_Object(object, row_index);
}
// 0x58A6C0
void DynamicWindowInterface::Remove_Object(DynamicWindowElement *object)
{
	FAIL_IF(!object) return;
	RefCountPtr<DynamicWindowElement> element = RefCountPtr<DynamicWindowElement>(Create_Peek(object));
	MainWindow->Remove(element);
}
// 0x58A7E0
void DynamicWindowInterface::Add_Object(DynamicWindowRenderObjectClass *object, int row_index)
{
	FAIL_IF(!object) return;
	MainWindow->Add_Object(object, row_index);
}
// 0x58A830
void DynamicWindowInterface::Remove_Object(DynamicWindowRenderObjectClass *object)
{
	FAIL_IF(!object) return;
	RefCountPtr<DynamicWindowElement> element = Create_Peek(object);
	MainWindow->Remove(element);
}
// 0x58A950
void DynamicWindowInterface::Add_Element(const RefCountPtr<DynamicWindowElement> &element, int row_index)
{
	FAIL_IF(!MainWindow) return;
	MainWindow->Add_Element(element, row_index);
}
// 0x58A9A0
void DynamicWindowInterface::Remove_All(bool recursive)
{
	FAIL_IF(!MainWindow) return;
	MainWindow->Remove_All_Objects(recursive);
}
// 0x58A9F0
void DynamicWindowInterface::Remove_Element(const RefCountPtr<DynamicWindowElement> &element)
{
	FAIL_IF(!MainWindow) return;
	MainWindow->Remove_Element(element, -1);
}


// 0x58AA40
GadgetClass *DynamicWindowInterface::Peek_Main_Gadget()
{
	return(MainGadget);
}

// 0x58AA60
void DynamicWindowInterface::Add_Gadget(GadgetClass *gadget, int arg1, int arg2)  // NAME 2 builder [gadget 2, arg1 2, arg2 2]
{
	FAIL_IF(Is_Active()) return;

	FAIL_IF(!gadget) return;
	gadget->Unknown_65FFC0(arg2, MainGadget);
	Unknown64.Unknown_6870E0(gadget, arg1, View, 1, 1);
	Gadgets.push_back(gadget);
}

// 0x58AD00
void DynamicWindowInterface::Unknown84_0C(GadgetClass *gadget)  // NAME 2 builder [gadget 2]
{
	std::vector<GadgetClass *>::iterator i = std::find(Gadgets.begin(), Gadgets.end(), gadget);
	if (i != Gadgets.end()) {
		Gadgets.erase(i);
	}
	Unknown64.Remove_Gadget(gadget);
}

// 0x58AD80
int DynamicWindowInterface::Get_Next_Gadget_Id()
{
	return(NextGadgetId++);
}









// 0x58ADA0
void DynamicWindowInterface::Unknown_58ADA0()
{
	FAIL_IF(Is_Active()) return;
	for (std::vector<GadgetClass *>::iterator i = Gadgets.begin(); i != Gadgets.end(); ++i) {
		Unknown64.Remove_Gadget(*i);
		GadgetClass::Destroy(*i);
	}
	Gadgets.clear();
}

// 0x58AE70
void DynamicWindowInterface::Update_Layout()
{
	MainWindow->Update_Layout();
}
static inline const std::string &Unknown_58AE90_Pass(const std::string &text) { return(text); } // NAME 3 agree qwen+sonnet [text]: neutral (D10); evaluated right after font_name's temporary to push only its _Eos out of line (0x58AE90)
void DynamicWindowInterface::Add_Text(DynamicWindowClass *window, const char *font_name, int row_index, unsigned int flags, const char *format, ...)
{
	FAIL_IF(!window) return;
	char text[512];	// NAME 3 agree qwen+sonnet
	text[0] = '\0';
	if (format) {
		va_list args;
		va_start(args, format);
		_vsnprintf(text, 511, format, args);
		va_end(args);
	}
	RefCountPtr<DynamicWindowTextClass> element = DynamicWindowTextClass::Create(Unknown_58AE90_Pass(font_name), text, flags | 6);
	window->Add_Element(element, row_index);
}


// (the dead element.Peek() after the Create spends the inline budget: both strings' _Eos called out of line, as the client's; D272)
// 0x58B160
void DynamicWindowInterface::Add_Text(const char *font_name, int row_index, unsigned int flags, const char *format, ...)
{
	FAIL_IF(!MainWindow) return;
	char text[512];	// NAME 3 agree qwen+sonnet
	text[0] = '\0';
	if (format) {
		va_list args;
		va_start(args, format);
		_vsnprintf(text, 511, format, args);
		va_end(args);
	}
	RefCountPtr<DynamicWindowTextClass> element = DynamicWindowTextClass::Create(font_name, text, flags | 6); element.Peek();	// device (D302): dead-read, holds 0x58B160 (N36 2026-12-06: without it residue 7, the conversion written out 7, this class's own Add_Element 19, a base-typed local 80)  // NAME 2 builder: the text element created
	MainWindow->Add_Element(element, row_index);
}


/*
**	Reconstruction notes (ui_dynamicwindow.cpp, client 0x589D30-0x58B62F)
**
**	The object: the constructor 0x589D30 opens it (DialogBoxInterface's adjustor thunks 0x589D10 / 0x589D20 close the
**	message box's object before it); GadgetCollectionInterface's inline destructor 0x58A030 / 0x58A050, the destructor
**	0x58A080 / 0x58A0B0, the members in source order, the template instances 0x58B420-0x58B5A0 (the two Create_Peek,
**	vector<GadgetClass *>'s destructor and helpers, std::copy, _Construct), the guarded <string> initialiser 0x58B5D0
**	and the adjustor thunks 0x58B600 / 0x58B610 / 0x58B620 (+0x04, +0x38, +0x84) close it; 0x58B630's PermStringInit
**	static opens the next object. The asserts sit on the client's lines 252-373 (blank lines above 0x58A670 keep them).
**	Unknown_68 emits a GadgetEvent with the gadget id on Unknown_4F7EF0's map, GadgetCollectionInterface as sender
**	(dynamic_window_toggle.cpp's ToggleButtonDynamicWindow listens). 0x58B160 is a variadic member (cdecl, this first):
**	ui_starmap.cpp's 'STARMAP_HOW_TO' lines.
*/
