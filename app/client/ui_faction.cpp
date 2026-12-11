// Earth & Beyond client (reconstruction): app\client\ui_faction.cpp, the character info window's faction tab (the client's
// file per its asserts, 'e:\build\beta\G\app\Client\ui_faction.cpp'). Notes at the end of the file.
#include "shared/auxdata/permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string>
#include "sclient.h"
#include "rendobj.h"
#include "texture.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_uimesh.h"
#include <stdio.h>
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "assetmgr.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\shared\g_assert.h"
#include "cfaction_database.h"
#include "ui_faction.h"
// (the FAIL_IFs' InterfaceMesh is the interface base's +0x84, MeshInterfaceClass::InterfaceMesh: sclient.h)

#include "..\shared\auth_product.h"









#include "ui_faction_panel.h"	// ui_faction_panel.cpp's panel (0x58EB50)








#include "gd_gauge.h"	// GaugeGadget (the love / hate bars)
// The faction buttons (0x7C bytes, tables 0xAF1820; 0x58D400 makes six): the faction's name and two gauges
class Unknown58E210Class : public UIMeshBttnClass  // NAME 1: neutral (D10)
{
public:
	Unknown58E210Class(UIMeshClass *mesh, int index);	// 0x58E210 (FAIL_IFs '!uimesh' / '!robj' / '!sobj': 'HIGHLIGHT%02d', 'LOVE_BAR%02d', 'HATE_BAR%02d', 'NAME%02d_TSI30A')  // NAME 1 [mesh, index]: neutral
	virtual ~Unknown58E210Class();						// 0x58E620 (deleting 0x58E5F0)
	virtual void Enable(bool on);					// +0x40 0x58E6F0 (the gauges hidden when off, then the base's)  // NAME 3 agree qwen+sonnet [on]: GadgetClass's
	void Set_Faction(const std::string &faction, float reaction);	// 0x58E740 (the faction's name, the reaction / 10000 on the two gauges)  // NAME 3 agree qwen+sonnet [faction 1 neutral, reaction 1 neutral]; was Unknown_58E740: neutral

	std::string FactionName;								// +0x64 (the faction: what 0x58EFC0 takes)	// NAME 3 agree qwen+sonnet; was Unknown64
	GaugeGadget *LoveBar;						// +0x74 ('LOVE_BAR%02d')	// NAME 3 agree qwen+sonnet; was Unknown74
	GaugeGadget *HateBar;						// +0x78 ('HATE_BAR%02d')	// NAME 3 agree qwen+sonnet; was Unknown78
};
// 0x58D080
FactionInterface::FactionInterface(SpaceClientClass *client) :
	MeshInterfaceClass(new UIMeshClass("tsi30a", 2), client),
	Slider(NULL),
	UnknownC0(0),
	SelectedFaction(-1)
{
	FactionDatabaseClass::Init();
	memset(FactionButtons, 0, sizeof(FactionButtons));


	Unknown_BE67BC->Load("fa_tsi30a.ini");
}

// 0x58D1E0
FactionInterface::~FactionInterface()
{
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fa_tsi30a.ini");
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	FactionPanel = NULL;
	FactionDatabaseClass::Shutdown();
}

// 0x58D3C0
void FactionInterface::Change_View(UIViewClass *view, bool arg)
{
	FactionPanel->Change_View(view, false);
	MeshInterfaceClass::Change_View(view, arg);
}



























// 0x58D400
void FactionInterface::One_Time()
{
	FAIL_IF(!InterfaceMesh) return;
	RefCountPtr<RenderObjClass> mesh = Create_Peek(InterfaceMesh->Peek_Mesh_Object());
	FAIL_IF(!mesh) return;

	FactionPanel = Create_NEW(new FactionPanelInterface(Client->As_Space_Client()));
	FactionPanel->One_Time();

	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
	AffiliationFont = Create_Peek(TheFontManager->Get_Style("AFFILIATED_TSI30A", InterfaceMesh->Peek_Mesh_Object()));

	Unknown58E210Class *button;
	for (int i = 0; i < 6; i++) {
		button = new Unknown58E210Class(InterfaceMesh, i);
		FactionButtons[i] = button;
		Unknown64.Unknown_6870E0(button, i + 1, View, 1, 0);
		Unknown_5BB4F0(button);
	}



	StandardBttnTexture = Create_Peek(button->Peek_Texture());
	G_ASSERT(StandardBttnTexture);


	SelectedBttnTexture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("I_blank_SEL.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
	G_ASSERT(SelectedBttnTexture);

	RefCountPtr<RenderObjClass> frame = Create_Get(mesh->Get_Sub_Object_By_Name("new_frame"));
	GadgetClass *gadget = new UIBackGadget(frame);
	Unknown64.Unknown_6870E0(gadget, 9, View, 1, 0);

	Slider = new GadgetSlider(false);
	Slider->Attach(Create_Peek(InterfaceMesh->Peek_Object()), 0, 0);
	Unknown64.Unknown_6870E0(Slider, 8, View, 1, 0);

	Initialize();
}




// 0x58D9F0
void FactionInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		Unknown_58DC20(true);
		MeshInterfaceClass::Activate();
	}
}

// 0x58DA80
void FactionInterface::Deactivate()
{
	if (Active) {
		FactionPanel->Deactivate();
		MeshInterfaceClass::Deactivate();
	}
}

// 0x58DAB0
void FactionInterface::Update_Render()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return;

	PlayerAuxDataClass *ad_player = sclient->AuxData;  // NAME 2 builder
	FAIL_IF(!ad_player) return;

	Unknown_58DC20(false);
	MeshInterfaceClass::Update_Render();
}

// 0x58DB30
bool FactionInterface::Process_Input(int key)
{
	if (key >= 1 && key <= 6) {
		int index = key - 1;
		if (index == SelectedFaction) {
			Unknown_Select(-1);
		} else {
			Unknown_Select(index);
		}
		return(true);
	}
	switch (key) {
		case 8:
			{
				int value = Slider->Value;
				if (UnknownC0 != value) {
					UnknownC0 = value;
					Unknown_58DC20(true);
				}
			}
			break;
		case 9:
			return(true);
	}
	return(false);
}


#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/aux_player.h"				// (after auxdata.h, as ui_buff.cpp)

// A field under root that is set (+0x70), else NULL (auxdata.h's Find_Valid); and one changed since (+0x70 above 1): auxdata.h's Find_Changed





// 0x58DC20
// (exact: the element reads through DeltaItemArrayClass::Get_Item, the slider through its inline Get_Value(), listed zeroed before shown; attempts.py 0x58DC20)
void FactionInterface::Unknown_58DC20(bool arg)
{
	FAIL_IF(!Get_Client()) return;
	SpaceClientClass *sclient = Get_Client()->As_Space_Client();
	FAIL_IF(!sclient) return;

	PlayerAuxDataClass *aux_data = sclient->AuxData;  // NAME 2 builder
	FAIL_IF(!aux_data) return;

	const DeltaReputationContainer *reputation;  // NAME 2 builder
	if (arg) {
		reputation = Find_Valid<DeltaReputationContainer>((AuxDataClass *)aux_data, "Reputation");
	} else {
		reputation = Find_Changed<DeltaReputationContainer>((AuxDataClass *)aux_data, "Reputation");
	}
	if (!reputation) return;

	const char *affiliation = reputation->Affiliation.Get(); AffiliationFont->Change_Text(affiliation, 0);	// NAME 2 [affiliation]: what it holds
	int count = reputation->Faction.Items.size();	// NAME 2 builder
	int listed = 0;
	int shown = 0;	// NAME 2 builder: the buttons filled so far
	int order = 0;
	for (int i = 0; i < count; i++) {
		int index = -1;
		while (index < 0) {
			if (order >= 22) break;
			for (int j = 0; j < count; j++) {
				if (reputation->Faction.Get_Item(j)->Order.Value == order) {
					index = j;
					break;
				}
			}
			order++;
		}
		if (index < 0) break;
		const char *name = reputation->Faction.Get_Item(index)->Name.Get();	// NAME 2 builder
		if (name && *name) {
			listed++;
			if (i >= UnknownC0 && shown < 6) {
				float reaction = reputation->Faction.Get_Item(index)->Reaction.Value;	// NAME 2 builder
				FactionButtons[shown]->Set_Faction(name, reaction);
				FactionButtons[shown]->Enable(true);
				char text[32];
				_snprintf(text, 32, "Reaction : %1.1f", reaction);
				FactionButtons[shown]->Set_ToolTip(text);
				shown++;
			}
		}
	}
	for (; shown < 6; shown++) {
		FactionButtons[shown]->Enable(false);
	}

	if (UnknownC0 && UnknownC0 + 6 > listed) {
		UnknownC0 = 0;
		Unknown_58DC20(true);
		return;
	}
	Slider->Set_Range((float)listed, 6.0f, true);
	if ((int)Slider->Get_Value() != UnknownC0) {
		Slider->Set_Value((float)UnknownC0, false);
	}

}










// 0x58E1C0
void FactionInterface::Unknown_Select(int index)
{
	if (SelectedFaction != -1) {
		FactionPanel->Deactivate();
	}
	SelectedFaction = index;
	if (index != -1) {
		FactionPanel->Set_Faction(FactionButtons[index]->FactionName);
	}
}












// 0x58E210
Unknown58E210Class::Unknown58E210Class(UIMeshClass *uimesh, int index) :
	UIMeshBttnClass((RenderObjClass *)NULL, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 5),
	LoveBar(NULL),
	HateBar(NULL)
{
	FAIL_IF(!uimesh) return;

	char name[32];
	sprintf(name, "HIGHLIGHT%02d", index);

	RefCountPtr<RenderObjClass> robj = Create_Peek(uimesh->Peek_Object());
	FAIL_IF(!robj) return;

	RefCountPtr<RenderObjClass> sobj = Create_Get(robj->Get_Sub_Object_By_Name(name));
	FAIL_IF(!sobj) return;
	Change_Render_Obj(sobj.Peek());

	sprintf(name, "LOVE_BAR%02d", index);
	LoveBar = new GaugeGadget(robj.Peek(), name);
	LoveBar->Force_Value(0);
	sprintf(name, "HATE_BAR%02d", index);
	HateBar = new GaugeGadget(robj.Peek(), name);
	HateBar->Force_Value(0);

	sprintf(name, "NAME%02d_TSI30A", index);
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, robj.Peek()));
	Set_Font_Style(font.Peek());
}










// 0x58E620
Unknown58E210Class::~Unknown58E210Class()
{
	GadgetClass::Destroy(LoveBar);
	LoveBar = NULL;
	GadgetClass::Destroy(HateBar);
	HateBar = NULL;
}

// 0x58E6F0
void Unknown58E210Class::Enable(bool on)
{
	LoveBar->Unknown_8C(!on);
	HateBar->Unknown_8C(!on);
	GadgetClass::Enable(on);
}

// 0x58E740
void Unknown58E210Class::Set_Faction(const std::string &faction, float reaction)
{
	FactionName = faction;
	const std::string &name = FactionDatabaseClass::Get_Name(faction);
	if (Unknown34 != NULL) {
		Unknown34->Change_Text(name.c_str(), 0);
	}

	float value = WWMath::Clamp(reaction / 10000.0f, -1.0f, 1.0f);	// NAME 2 builder: the faction standing, -1 (hate) to 1 (love)
	if (value >= 0.0f && value < 0.1f) {
		LoveBar->Force_Value(value + 0.05f);
		HateBar->Force_Value(0.05f - value);
	} else if (value < 0.0f && -value < 0.1f) {
		HateBar->Force_Value(0.05f - value);
		LoveBar->Force_Value(value + 0.05f);
	} else if (value >= 0.0f) {
		LoveBar->Force_Value(value);
		HateBar->Force_Value(0.0f);
	} else {
		LoveBar->Force_Value(0.0f);
		HateBar->Force_Value(-value);
	}
	faction.size();		// a dead read (no code): it spends the inline budget so the assign above is called out of line, as in the client	// device (D302): dead-read, holds 0x58E740 0x42CAB0 0x42CD30 0x42D120 (DV3 2026-12-09: no real form in 5 tries: the name not a local, a copy, assign(), the name from FactionName, Min / Max for Clamp)
}

/*
**	Notes (TB1, 2026-11-05)
**
**	The client's object 0x58D080-0x58EB4F: the constructor 0x58D080 first (its strings 'tsi30a' 0xB7F0B4 and
**	'fa_tsi30a.ini' 0xB7F0A4 come before the __FILE__ string 0xB7F120), after ui_experience.cpp's 0x58CF60;
**	ui_faction_panel.cpp's constructor 0x58EB50 follows the adjustor thunks 0x58EB30 (-4) / 0x58EB40 (-0x38) of the
**	deleting destructor 0x58D1B0. 0x5738B0 (ui_cinfo.cpp) makes it, the character info window's third tab.
*/
