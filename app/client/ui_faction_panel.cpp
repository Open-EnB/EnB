// Earth & Beyond client (reconstruction): app\Client\ui_faction_panel.cpp (__FILE__ 0xB7F1F8). Notes at the end of the file.
#include <string>
#include "sclient.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "fontmanager.h"
#include "..\audio\soundlib.h"
#include "cfaction_database.h"
#include "ui_faction_panel.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"




FactionPanelInterface::FactionPanelInterface(SpaceClientClass *client) :  // NAME 5 thunk C: binary.md 5.11
	MeshInterfaceClass(new UIMeshClass("TSI30B", 1), client),
	UnknownBC(0),
	ExitButton(NULL),
	WrapGroup(NULL)
{
	Unknown_BE67BC->Load("fa_tsi30a.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}

FactionPanelInterface::~FactionPanelInterface()  // NAME 5 thunk C: binary.md 5.11
{
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fa_tsi30a.ini");
}










































void FactionPanelInterface::One_Time()  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	ExitButton = new ButtonGadgetClass(InterfaceMesh, "EXIT01", GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
	Unknown64.Unknown_6870E0(ExitButton, 1, View, 1, 0);
	WrapGroup = TheFontManager->Find(InterfaceMesh->Peek_Mesh_Object());
	G_ASSERT(WrapGroup);
	GadgetClass *gadget = new UIBackGadget(Create_Peek(InterfaceMesh->Peek_Object()));
	Unknown64.Unknown_6870E0(gadget, 2, View, 1, 0);
	Initialize();
}

bool FactionPanelInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			return(true);
	}
	return(false);
}

void FactionPanelInterface::Set_Faction(const std::string &faction)
{
	if (WrapGroup) {
		WrapGroup->Unknown_6D0A70("WRAP_NAME_TSI30B", FactionDatabaseClass::Get_Name(faction).c_str());
		WrapGroup->Unknown_6D0A70("WRAP_DESC_TSI30B", FactionDatabaseClass::Get_Description(faction).c_str());
	}
	Activate();
}

/*
**	Reconstruction notes (O1, 2026-11-10)
**
**	Client 0x58EB50-0x58F08F (__FILE__ 0xB7F1F8; G_ASSERT 'WrapGroup' on the client's line 81, D25): the constructor
**	0x58EB50 (after ui_faction.cpp's adjustor thunks 0x58EB30 / 0x58EB40), the deleting destructor 0x58EC80, the
**	destructor 0x58ECB0, slot +0x54 0x58EDC0, slot +0x68 0x58EF80, Set_Faction 0x58EFC0 (ui_faction.cpp's 0x58D400
**	family calls it with a faction button's name) and the deleting destructor's adjustor thunk 0x58F080 (-4).
**	The panel keeps the mesh interface base's slots +0x58 / +0x5C / +0x60 / +0x7C (table 0xAF1988).
*/
