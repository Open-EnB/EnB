// Earth & Beyond client (reconstruction): app\client\ui_pterm.cpp (PROVISIONAL file name, D137). Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "sclient.h"
#include "rendobj.h"
#include "refcount.h"
#include "gd_uimesh.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "control_key_list.h"
#include "ui_mesh.h"
#include "..\audio\soundlib.h"
#include "ui_ptmis.h"
#include "ui_ptnew.h"
#include "ui_ptppl.h"
#include "unknown_5de6e0.h"
#include "ui_pterm.h"
#include "..\shared\auth_product.h"
extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

static const char *Unknown_B84C30[UIPTermClass::MAX_BUTTONS] = { "not used", "TLI10A.BUTTON00", "TLI10A.BUTTON01", "TLI10A.BUTTON02", "TLI10A.EXIT" };	// NAME 1: neutral (D10)

// 0x5DDCA0
UIPTermClass::UIPTermClass(UIViewClass *view, LayerClass *layer) :
	Unknown5BB320Class(new UIMeshClass("TLI10A", 2), view, *layer),
	CurrentPage(0),
	OpenAnimation(NULL),
	ExitPressed(false)
{
	for (int i = 1; i < MAX_BUTTONS; i++) {
		int flags = (i != 4) ? 3 : 0;
		ButtonGadgetClass *button = new ButtonGadgetClass(InterfaceMesh, Unknown_B84C30[i], Layer, 0x55, flags);
		Buttons[i] = button;
		Unknown64.Unknown_6870E0(button, i, View, 1, 0);
		Unknown_5BB4F0(button);
	}
	((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x1B), (void *)4);
	Unknown_BE67BC->Load("fa_pterm.ini");
	Unknown_BE67BC->Load("fa_ptmis.ini");
	Unknown_BE67BC->Load("fa_ptppl.ini");
	Unknown_BE67BC->Load("fa_ptnews.ini");
}

// 0x5DDEF0
UIPTermClass::~UIPTermClass()
{
	REF_PTR_RELEASE(NewsPage);
	REF_PTR_RELEASE(MissionsPage);
	REF_PTR_RELEASE(PeoplePage);
	Unknown_BE67BC->Unload("fa_pterm.ini");
	Unknown_BE67BC->Unload("fa_ptmis.ini");
	Unknown_BE67BC->Unload("fa_ptppl.ini");
	Unknown_BE67BC->Unload("fa_ptnews.ini");
}

// 0x5DE030
void UIPTermClass::Unknown_54()
{
	InterfaceClass::Unknown_54();
	NewsPage = new UIPTNewClass(View, &Layer);
	NewsPage->Unknown_54();
	View->Unknown_6B4940(NewsPage);
	MissionsPage = new UIPTMisClass(View, &Layer);
	MissionsPage->Unknown_54();
	View->Unknown_6B4940(MissionsPage);
	PeoplePage = new UIPTPplClass(View, &Layer);
	PeoplePage->Unknown_54();
	View->Unknown_6B4940(PeoplePage);
}

// 0x5DE1C0
void UIPTermClass::Unknown_7C(UIViewClass *view, bool arg)
{
	InterfaceClass::Unknown_7C(view, arg);
	NewsPage->Unknown_7C(view, false);
	MissionsPage->Unknown_7C(view, false);
	PeoplePage->Unknown_7C(view, false);
}

// 0x5DE230
void UIPTermClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass scope(this);
		ExitPressed = false;
		TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
		SoundLibrary::Play_2D_Sound("SN_SCIFI_BEEP_6.wav", 2);
		OpenAnimation = new MeshAnimationClass("icl01a", Layer.Scene);
		OpenAnimation->Unknown_5DE7F0();
		Show_Page(1);
		InterfaceClass::Activate();
	}
}

// 0x5DE350
void UIPTermClass::Deactivate()
{
	if (Active) {
		if (CurrentPage == 0) {
			InterfaceClass::Deactivate();
		} else {
			Show_Page(0);
			Unknown5BB320Class::Deactivate();
		}
		TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
		SoundLibrary::Play_2D_Sound("SN_SCIFI_TEXT_CLICK_2.wav", 2);
		OpenAnimation->Unknown_5DE830();
		delete OpenAnimation;
		OpenAnimation = NULL;
	}
}

// 0x5DE410
void UIPTermClass::Unknown_60()
{
	OpenAnimation->Unknown_5DE860();
	if (CurrentPage == 0) {
		Show_Page(1);
		if (CurrentPage == 0) return;
		InterfaceClass::Deactivate();
		Unknown5BB320Class::Activate();
	}
	Unknown5BB320Class::Unknown_60();
}

// 0x5DE480
bool UIPTermClass::Process_Input(int key)
{
	switch (key) {
		case 2:
			Show_Page(2);
			return(true);
		case 1:
			Show_Page(1);
			return(true);
		case 3:
			Show_Page(3);
			return(true);
		case 4:
			ExitPressed = true;
			return(true);
	}
	return(false);
}

// 0x5DE500
void UIPTermClass::Show_Page(int page)
{
	if (!OpenAnimation->Unknown_5DE880()) return;
	if (page == CurrentPage) return;
	FontSys *font = NULL;
	switch (CurrentPage) {
		case 1:
			font = TheFontManager->Get_Style("MISSIONS_PTERM", InterfaceMesh->Peek_Mesh_Object());
			MissionsPage->Deactivate();
			break;
		case 2:
			NewsPage->Deactivate();
			font = TheFontManager->Get_Style("NEWS_PTERM", InterfaceMesh->Peek_Mesh_Object());
			break;
		case 3:
			font = TheFontManager->Get_Style("PEOPLE_PTERM", InterfaceMesh->Peek_Mesh_Object());
			PeoplePage->Deactivate();
			break;
	}
	if (font) {
		font->Unknown301 = false;
		font = NULL;
	}
	CurrentPage = page;
	switch (page) {
		case 1:
			MissionsPage->Activate();
			font = TheFontManager->Get_Style("MISSIONS_PTERM", InterfaceMesh->Peek_Mesh_Object());
			break;
		case 2:
			NewsPage->Activate();
			font = TheFontManager->Get_Style("NEWS_PTERM", InterfaceMesh->Peek_Mesh_Object());
			break;
		case 3:
			PeoplePage->Activate();
			font = TheFontManager->Get_Style("PEOPLE_PTERM", InterfaceMesh->Peek_Mesh_Object());
			break;
	}
	if (font) {
		font->Unknown301 = true;
	}
}

/*
**	Reconstruction notes (app\client\ui_pterm.cpp, the petition terminal; PROVISIONAL file name, D137: no assert
**	names it; the strings fa_pterm.ini, MISSIONS_PTERM / NEWS_PTERM / PEOPLE_PTERM and the link order between
**	ui_proc.cpp and ui_ptmis.cpp do).
**
**	The object runs from the constructor 0x5DDCA0 (after ui_proc.cpp's thunks 0x5DDC80 / 0x5DDC90) through the
**	guarded <string> initialiser 0x5DE690 and the adjustor thunks 0x5DE6C0 / 0x5DE6D0; the mesh animation it plays
**	(0x5DE6E0-0x5DE88A) is compiled apart, unknown_5de6e0.cpp (none of it is inlined here). Tables 0xAF5FB4 /
**	0xAF5FA8 / 0xAF5F9C over unknown_5bb250.h's base: the destructor, +0x54 (the pages), +0x58 open, +0x5C close,
**	+0x60 every frame, +0x68 the buttons, +0x7C. Nothing in the client makes a UIPTermClass (no reference to the
**	constructor 0x5DDCA0 or its tables outside it).
**
**	Forms: the buttons' table starts at the pooled 'not used' (0xB84C30) and is indexed by id; the buttons' flags
**	are a local computed before the new; slot +0x68 has a return per case, case 2 first (the client's case order in
**	the jump table's targets); 0x5DE500 keeps one style pointer, reset inside the first test; the styles and fonts
**	take the mesh's model through Peek_Mesh_Object() and the animation the layer's Scene directly.
*/
