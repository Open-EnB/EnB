// Earth & Beyond client (reconstruction): app\client\ui_stringentry.cpp, a text entry window ('TRADE01A'): the trade
// window's credits, a guild's name and message, a player to ignore. Interim placement (D137): no __FILE__ string; the
// name is the tooltips' section 'UI_STRINGENTRY' (NAME 2). Notes at the end of the file.
#include <string>
#include "sclient.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "textgadg.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "gd_uiback.h"		// MovableUIBackGadget (0x674310)
#include "..\audio\soundlib.h"
#include "..\shared\unknown_4be9d0.h"	// 0x4BE9D0: a name turned into another
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"







// The buttons Unknown_54 makes: their models' names (0xB8BA54), also the tooltips' keys
static const char *Unknown_B8BA54[5] = { "CANCEL", "EXIT", "CONFIRM", "VALUE_BUTTON", NULL };	// NAME 1: neutral (D10)

// 0x649890
StringEntryInterface::StringEntryInterface(SpaceClientClass *client, int a, int b) :  // NAME 5 thunk confirmed
	MeshInterfaceClass(new UIMeshClass("TRADE01A", 1), client),
	Entry(NULL),
	Result(0),
	Unknown0C4(a),
	MaxLength(b),
	Unknown0CC(false),
	ConvertText(false)
{
	for (int i = 0; i < 4; i++) {
		Buttons[i] = NULL;
	}
	Unknown_BE67BC->Load("FA_TRADE01A.INI");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}

// 0x649A00
StringEntryInterface::~StringEntryInterface()
{
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("FA_TRADE01A.INI");
}

// 0x649AA0
void StringEntryInterface::One_Time()
{
	for (int i = 0; i < 4; i++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Mesh_Object()->Get_Sub_Object_By_Name(Unknown_B8BA54[i]));	// NAME 3 agree qwen+sonnet
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[i] = new UIMeshBttnClass(robj.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, View, 1, 0);
		Buttons[i]->Set_Sort_Order(-1001);
		GadgetClass::Set_Tooltip(Buttons[i], "UI_STRINGENTRY", Unknown_B8BA54[i]);
	}
	RefCountPtr<RenderObjClass> model = Create_Get(InterfaceMesh->Peek_Mesh_Object()->Get_Sub_Object_By_Name("TEXT_BOX"));
	if (Unknown0C4 == 0) {
		Entry = new FontSysEditGadget(this, MaxLength, "VALUE_BUTTON01", model.Peek(), Unknown_B08C98 | Unknown_B08CA8 | Unknown_B08CAC, 0);
	} else if (Unknown0C4 == 1) {
		Entry = new FontSysEditGadget(this, MaxLength, "VALUE_BUTTON01", model.Peek(), TextGadgetFlags | Unknown_B08CAC, 0);
	} else {
		Entry = new FontSysEditGadget(this, MaxLength, "VALUE_BUTTON01", model.Peek(), Unknown_B08CAC, 0);
	}
	Entry->Set_String("", 0);
	Unknown64.Unknown_6870E0(Entry, 6, View, 1, 0);
	GadgetClass *back = new MovableUIBackGadget(Create_Peek(InterfaceMesh->Peek_Mesh_Object()), Vector3(0.0f, 0.0f, 0.0f));	// NAME 1: neutral (D10)
	Unknown64.Unknown_6870E0(back, 7, View, 1, 0);
	Initialize();
}

// 0x649E90
void StringEntryInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 1: neutral (D10)
		Result = 0;
		for (int i = 0; i < 4; i++) {
			Buttons[i]->Enable(true);
		}
		MeshInterfaceClass::Activate();
		Entry->Activate(true);
		Entry->Set_String("", 0);
		Unknown0CC = true;
	}
}

// 0x649F70
void StringEntryInterface::Deactivate()
{
	if (Active) {
		if (Entry) {
			Entry->Activate(false);
		}
		for (int i = 0; i < 4; i++) {
			Buttons[i]->Enable(false);
		}
		MeshInterfaceClass::Deactivate();
	}
}

// 0x649FE0
void StringEntryInterface::Update_Render()
{
	if (Entry) {
		if (ConvertText) {
			Entry->Set_String(Unknown_4BE9D0(Entry->Get_String()).c_str(), 0);
		}
		Entry->Dirty = true;
		Entry->Update();
	}
	if (Unknown0CC && !Entry->Active && Result == 0) {
		Result = 2;
	}
	MeshInterfaceClass::Update_Render();
}

// 0x64A110
bool StringEntryInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Entry->Activate(false);
			Result = 1;
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Entry->Activate(false);
			Result = 2;
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("message_1.wav", 2);
			Entry->Activate(true);
			Entry->Set_String("", 0);
			Unknown0CC = true;
			return(true);
	}
	return(false);
}

// 0x64A220
int StringEntryInterface::Unknown_64A220()
{
	return(Result);
}

// 0x64A240
const char *StringEntryInterface::Unknown_64A240()
{
	if (Entry) {
		return(Entry->Get_String());
	}
	return(NULL);
}

// 0x64A270
void StringEntryInterface::Unknown_64A270(const char *text)  // NAME 1 neutral
{
	FontSys *font = TheFontManager->Get_Style("TITLE01", InterfaceMesh->Peek_Mesh_Object());
	if (font) {
		font->Change_Text(text, 0);
	}
}

// 0x64A2B0
void StringEntryInterface::Unknown_64A2B0(const char *text)  // NAME 1 neutral
{
	if (Entry) {
		Entry->Set_String(text, 0);
	}
}

/*
** Reconstruction notes
**
** The object: 0x649890-0x64A2C8, then <string>'s guarded initialiser 0x64A2E0 (guard 0xC416FC, atexit 0x42B320) and
** the deleting destructor's two adjustor thunks 0x64A310 / 0x64A320 (tables 0xAF88B0, 0xAF88A4); sbaseview.json's
** 0x64A330 follows. No __FILE__ or assert string: the name is the tooltips' section (NAME 2, interim, D137); the class
** keeps the name its first user gave it (StringEntryInterface) until the coordinator renames it (D24 would give
** StringEntryInterface).
** 0x649FE0: Get_String's copy is never deleted (the client leaks it too).
*/
