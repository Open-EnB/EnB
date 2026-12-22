// Earth & Beyond client (reconstruction): ui_web.cpp (PROVISIONAL, D137). Notes at the end of the file.
#include <string.h>
#include "ui_web.h"
#include "sbaseview.h"
#include "gadget.h"
#include "gd_uiback.h"
#include "gd_uimesh.h"
#include "rendobj.h"
#include "control_keys_manager.h"
#include "tasks\tsk_login.h"
#include "tasks\tsk_game.h"
#include "..\audio\soundlib.h"
#include "fontmanager.h"	// FontManager (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "..\shared\auth_product.h"
#include "tasks\settings_store.h"










#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)

// The window's buttons (0xB8C58C: slot +0x54's ids 1, 2)
static const char *Unknown_B8C58C[] = { "exit", "exit_button" };	// NAME 1: neutral (D10)

// @0x65A020
WebInterface::WebInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	MeshInterfaceClass(new UIMeshClass("JWEB00", true), client),
	Unknown0B4(0)
{
	memset(Unknown0AC, 0, sizeof(Unknown0AC));
	Unknown_BE67BC->Load("FA_JWEB00.INI");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}

// @0x65A160
WebInterface::~WebInterface()
{
	Deactivate();
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("FA_JWEB00.INI");
}

// @0x65A250
void WebInterface::One_Time()
{
	for (int id = 0; id < 2; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B8C58C[id]));
		if (robj) {
			Unknown_496AE0(robj.Peek(), 0);
			Unknown0AC[id] = new UIMeshBttnClass(robj.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
			Unknown64.Unknown_6870E0(Unknown0AC[id], id + 1, View, 1, 0);
			Unknown_5BB4F0(Unknown0AC[id]);
		}
	}
	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	RefCountPtr<RenderObjClass> box = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("Box01"));
	Unknown64.Unknown_6870E0(new UIBackGadget(box), 4, View, 1, 0);
	Initialize();
}

// @0x65A4A0
void WebInterface::Activate()
{
	Client->As_Space_Client()->Mouse->Unknown_5153B0();
	Unknown0B4 = 20;
	MeshInterfaceClass::Activate();
}

// @0x65A4E0
void WebInterface::Deactivate()
{
	if (Get_Settings_Instance()->Unknown_7CA570(BROWSER_PIT)) {
		Get_Settings_Instance()->Unknown_7CB240(BROWSER_PIT);
	}
	MeshInterfaceClass::Deactivate();
	Client->As_Space_Client()->Mouse->Unknown_515400();
}

// @0x65A530
void WebInterface::Update_Render()
{
	if (Unknown0B4 && --Unknown0B4 == 0) {
		RefCountPtr<RenderObjClass> browser = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("BROWSER"));
		Get_Settings_Instance()->Open_Browser(BROWSER_PIT, browser.Peek(), NULL);
	}
	MeshInterfaceClass::Update_Render();
}

// @0x65A620
bool WebInterface::Process_Input(int key)
{
	if (key > 0 && key <= 2) {
		SoundLibrary::Play_2D_Sound("INTERFACE_MenuSlide01C.wav", 2);
		(View->Unknown_30())->Unknown_69F440();
		return(true);
	}
	return(false);
}

/*
**	Reconstruction notes (client 0x65A020-0x65A6C0; PROVISIONAL file, D137).
**
**	* The object: VerbInterface's destructor 0x65A010 ends ui_verb.cpp's; this one's functions 0x65A020-0x65A657, the
**	  guarded std::ctype<unsigned short>::id initialiser 0x65A670 (the end of an object including <string>), then the
**	  adjustors 0x65A6A0 / 0x65A6B0 of the tables 0xAF96A4 / 0xAF9698; uiview.cpp's UIViewClass constructor
**	  follows at 0x65A6C0. Its data: the button names 0xB8C58C, 'FA_JWEB00.INI' 0xB8C598, 'JWEB00' 0xB8C5A8,
**	  'Box01' 0xB8C5B0. No assert or string names the file; by link order it sorts between ui_verb.cpp and
**	  uiview.cpp (the mesh 'JWEB00' suggests ui_web.cpp, not taken without the client's own name).
**	* The sibling is ui_jobs.cpp's JobsInterface (mesh 'JNEWS00'): the same slots overridden (+0x54, +0x58, +0x5C,
**	  +0x60, +0x68) over MeshInterfaceClass.
**	* The destructor's body is slot +0x5C's (the browser shut, the base's +0x5C, the mouse released): a virtual
**	  call in a destructor binds statically and inlines.
**	* The browser is the settings store's id 3 (tsk_game.h's BROWSER_PIT; Net-7's URL 'http://www.net-7.org/browser').
*/
