// Earth & Beyond client (reconstruction): app\client\ui_cinfo.cpp, the character info window (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\ui_cinfo.cpp'). Notes at the end of the file.
#include "sclient.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "fontmanager.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "ui_bio.h"
#include "ui_attrb_skills.h"
#include "ui_faction.h"
#include "ui_missn.h"
#include "ui_cinfo.h"
#include "..\shared\auth_product.h"
extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

// What InterfaceClass's +0x40 points to, as far as this file calls it (as ui_avatar_cust.cpp declares it)
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (as ui_manu.cpp's)  // NAME 2 builder: the FAIL_IF's in ui_manu.cpp
};


















#include "gd_uiback.h"		// UIBackGadget (0x674260)






static const char *ButtonNames[CharacterInfoInterface::MAX_BUTTONS] = { "not used", "TSI15A.BUTTON00", "TSI15A.BUTTON01", "TSI15A.BUTTON02", "TSI15A.EXIT" };	// 0xB7DA4C  // NAME 3 agree qwen+sonnet: neutral (D10)
static const char *MenuNames[] = { "ATTRIBUTES_MENU", "MISSIONS_MENU", "FACTION_MENU", NULL };	// 0xB7DA60 (the tooltips of buttons 1..3 and the menu fonts)  // NAME 3 agree qwen+sonnet: neutral (D10)

// 0x5734D0
CharacterInfoInterface::CharacterInfoInterface(SpaceClientClass *client) :
	Unknown5BB320Class(new UIMeshClass("TSI15A", 2), client),
	CurrentTab(0),
	PendingTab(1)
{
	for (int i = 1; i < MAX_BUTTONS; i++) {
		ButtonGadgetClass *button = new ButtonGadgetClass(InterfaceMesh, ButtonNames[i], 0x55, 3);
		Buttons[i] = button;
		Unknown64.Unknown_6870E0(button, i, View, 1, 0);
		Unknown_5BB4F0(button);
		if (i == 4) {
			GadgetClass::Set_Tooltip(button, "UI_CINFO", "EXIT");
		} else {
			GadgetClass::Set_Tooltip(button, "UI_CINFO", MenuNames[i - 1]);
		}
	}
	GadgetClass *gadget = new UIBackGadget(Create_Peek(InterfaceMesh->Peek_Object()));
	Unknown64.Unknown_6870E0(gadget, 6, View, 1, 0);
	Unknown_BE67BC->Load("fa_cinfo.ini");
}

// 0x573770
CharacterInfoInterface::~CharacterInfoInterface()
{
	Unknown_BE67BC->Unload("fa_cinfo.ini");
}

// 0x5738B0
void CharacterInfoInterface::Unknown_54()
{
	InterfaceClass::Unknown_54();
	AttributesTab = Create_NEW(new AttributeSkillsInterface(Client->As_Space_Client()));
	AttributesTab->Set_Parent(this);
	AttributesTab->Unknown_54();
	MissionTab = Create_NEW(new MissionInterface(Client->As_Space_Client()));
	MissionTab->Set_Parent(this);
	MissionTab->Unknown_54();
	FactionTab = Create_NEW(new FactionInterface(Client->As_Space_Client()));
	FactionTab->Set_Parent(this);
	FactionTab->Unknown_54();
	UnknownC0 = Create_NEW(new BioInterface(Client->As_Space_Client()));
	UnknownC0->Set_Parent(this);
	UnknownC0->Unknown_54();
}

// 0x573C70
void CharacterInfoInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	Unknown5BB320Class::Unknown_7C(view, arg);
	AttributesTab->Unknown_7C(view, false);
	MissionTab->Unknown_7C(view, false);
	FactionTab->Unknown_7C(view, false);
	UnknownC0->Unknown_7C(view, false);
}

// 0x573CE0
void CharacterInfoInterface::Activate()
{
	if (!Active) {
		Unknown5BB320Class::Activate();
		TheFontManager->Add(InterfaceMesh->InterfaceMesh);
		Unknown_573E80(PendingTab);
		Buttons[4]->Enable(true);
	}
}

// 0x573D50
void CharacterInfoInterface::Deactivate()
{
	if (Active) {
		PendingTab = CurrentTab;
		Unknown_573E80(0);
		TheFontManager->Remove(InterfaceMesh->InterfaceMesh);
		Unknown5BB320Class::Deactivate();
	}
}

// 0x573DA0
void CharacterInfoInterface::Unknown_60()
{
	Unknown5BB320Class::Unknown_60();
}

// 0x573DC0
bool CharacterInfoInterface::Process_Input(int key)
{
	switch (key) {
	case 1:
	case 2:
	case 3:
		SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
		Unknown_573E80(key);
		return(true);
	case 4:
		SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
		{
			SpaceClientClass *client = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet
			client->PDAWindow->Unknown_695A00(2, 1);
		}
		return(true);
	case 6:
		return(true);
	}
	return(false);
}






























































// 0x573E80
// The mesh through UIMeshClass::Peek_Mesh_Object() (the accessor ui_attrb_skill_panel.cpp's Get_Style calls use): the client loads the font manager into ecx before the mesh's +0x1C
void CharacterInfoInterface::Unknown_573E80(int tab)
{
	if (tab == CurrentTab) {
		return;
	}
	FontSys *font = NULL;
	switch (CurrentTab) {
	case 1:
		AttributesTab->Deactivate();
		font = TheFontManager->Get_Style("ATTRIBUTES_MENU", InterfaceMesh->Peek_Mesh_Object());
		break;
	case 2:
		font = TheFontManager->Get_Style("MISSIONS_MENU", InterfaceMesh->Peek_Mesh_Object());
		MissionTab->Deactivate();
		break;
	case 3:
		font = TheFontManager->Get_Style("FACTION_MENU", InterfaceMesh->Peek_Mesh_Object());
		FactionTab->Deactivate();
		break;
	}
	if (font) {
		font->Unknown301 = false;
		font = NULL;
	}
	CurrentTab = tab;
	FAIL_IF(!Get_Client()) return;
	SpaceClientClass *client = Get_Client()->As_Space_Client();	// NAME 3 agree qwen+sonnet
	switch (CurrentTab) {
	case 1:
		AttributesTab->Activate();
		font = TheFontManager->Get_Style("ATTRIBUTES_MENU", InterfaceMesh->Peek_Mesh_Object());
		Update_Menu_Fonts();
		client->Unknown_744560(4);
		break;
	case 2:
		MissionTab->Activate();
		font = TheFontManager->Get_Style("MISSIONS_MENU", InterfaceMesh->Peek_Mesh_Object());
		Update_Menu_Fonts();
		client->Unknown_744560(5);
		break;
	case 3:
		FactionTab->Activate();
		font = TheFontManager->Get_Style("FACTION_MENU", InterfaceMesh->Peek_Mesh_Object());
		Update_Menu_Fonts();
		client->Unknown_744560(6);
		break;
	}
	if (font) {
		font->Unknown301 = true;
	}
}

// 0x5741A0
// The mesh through Peek_Mesh_Object() as 0x573E80's (this and the index then take the client's ebx / edi)
void CharacterInfoInterface::Update_Menu_Fonts()
{
	for (int i = 0; i < 4; i++) {
		const char *name = MenuNames[i];
		if (name) {
			FontSys *font = TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object());
			if (font) {
				if (CurrentTab - 1 == i) {
					font->Unknown_6CE7D0(0);
				} else {
					font->Unknown_6CE7D0(1);
				}
			}
		}
	}
}


























// 0x574220
bool CharacterInfoInterface::Unknown_574220(int index)
{
	int tab;	// NAME 3 agree qwen+sonnet
	switch (index) {
	case 0:
		tab = 1;
		break;
	case 1:
		tab = 2;
		break;
	case 2:
		tab = 3;
		break;
	default:
		G_ASSERT(false);
		return(false);
	}
	if (Active) {
		return(tab == CurrentTab);
	}
	return(tab == PendingTab);
}









// 0x5742B0
void CharacterInfoInterface::Unknown_5742B0(int index)
{
	if (Unknown_574220(index)) {
		return;
	}
	int tab;	// NAME 3 agree qwen+sonnet
	switch (index) {
	case 0:
		tab = 1;
		break;
	case 1:
		tab = 2;
		break;
	case 2:
		tab = 3;
		break;
	default:
		G_ASSERT(false);
		return;
	}
	if (Active) {
		Unknown_573E80(tab);
	} else {
		PendingTab = tab;
	}
}

/*
**	Notes (BF1, 2026-11-05)
**
**	The client's object 0x5734D0-0x5745AF: the constructor 0x5734D0 uses 'fa_cinfo.ini' and the 'TSI15A' button names, which
**	come before the __FILE__ string 0xB7DCA4 (first used by 0x573E80's FAIL_IF); ui_chat_window_split.cpp's code ends before
**	it, ui_class.cpp's 0x574710 follows. Vtable 0xAF06E4: the deleting destructor 0x573740, slots +0x54 0x5738B0, +0x58
**	0x573CE0, +0x5C 0x573D50, +0x60 0x573DA0, +0x68 0x573DC0, +0x7C 0x573C70. 0x5741A0 is defined after 0x573E80 and
**	still inlined into it, three times. 0x5742B0 inlines 0x574220 (its G_ASSERT on line 336). After the code the COMDATs:
**	Create_NEW for each tab (0x5743A0, 0x574410, 0x574480, 0x5744F0) and the adjustor thunks 0x574590 / 0x5745A0.
**
**	Forms the client needs: the constructor's tooltip and 0x5741A0's font switch are if / else with a call in each
**	branch (a ?: gives a cmov-like load); key 4 reads the SpaceClientClass into a local before the PDA call; 0x5742B0 tests
**	Active first.
*/
