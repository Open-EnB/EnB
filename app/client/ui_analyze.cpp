// Earth & Beyond client (reconstruction): app\Client\ui_analyze.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "sclient.h"
#include "client.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "layer.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "texture.h"
#include "textureloader.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\packets\pkmanufactureitemcatagorypacket.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_manu.h"
#include "sbaseview.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "ui_analyze.h"
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (read inline, as ui_manu.cpp's)
#include "..\shared\auth_product.h"
class StarbaseViewClass;










#include "..\shared\ro_funcs.h"

#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)



// the PDA's window calls: sclient.h's PDAInterface 0x695780 (open window 'index') / 0x695A00 (close it)
// and SpaceClientClass 0x744560 (slot +0x58 passes 0x19, slot +0x5C 0x1A)

// The window's buttons (0xB79660: [0] 'not used', slot +0x54's ids 1..6; [2..4] the category columns, their icons '%sf')
static const char *Unknown_B79660[] = { "not used", "exit", "item00", "cat00", "sub00", "go", "inv" };	// NAME 1: neutral (D10)
// The names of the window's texts (0xB7967C)
static const char *Unknown_B7967C[] = { "Credits_tsm02a", "Go_tsm02a", "inv_tsm02a", "Cost_tsm02a", "Chance_tsm02a", "Critical_tsm02a", "Attempt_tsm02a", "Result_tsm02a", "Succ_tsm02a", "Crit_tsm02a", "" };	// NAME 1: neutral (D10)
// The texts shown (0xB796A8)
static const char *Unknown_B796A8[] = { "Analyzing Target", "Dismantling Target", "Critical Success!", "Attempt Succeeded", "Attempt Failed.  Item Damaged", "Attempt Failed", "Formula Added", "Target Dismantled", "Analyze", "Dismantle", "Retry", "Success:", "Critical:", "Recover One:", "Recover All:" };	// NAME 1: neutral (D10)
static const float Unknown_AEF0EC = 2.0f;			// NAME 1: neutral (D10): what 0x546090 stores (read from .rdata)

// The control keys event slot +0x54 registers (0x10 bytes) and what InterfaceClass +0x4C is (as ui_manu.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass











// The item's fields this file reads (as ui_manu.cpp's)
// 'Validity': ManufacturingLabAuxData's DeltaTemplate<UnknownB01394Enum> (aux_roots.h; its per-class global 0xC41640)

template<class C> static inline C *Find_Root_Field(DeltaContainer *root, AuxDataName &name) { if (!root) return(NULL); C *t = Unknown_Find_Field<C>(root, name); if (!t) return(NULL); return(t); }	// device (D302): inline-helper, holds 0x5443F0 0x546090 0x5469C0	// NAME 3 agree qwen+sonnet [root 1 neutral, name 1 neutral, t 1]; was Unknown_Find_Root_Field: neutral (D10): the find with its own root test (0x546090 calls the Cast out of line inside it, as the client) / neutral
// The field if it is set, else NULL, through two inline layers: with them the client's finds 0x546780 / 0x5467F0 stay out of line in 0x545E40 (the root copied after the AuxDataName: the client's registers; IB1) // device (D302): inline-layer x2, holds 0x5458B0 0x545E40
template<class C> inline C *Unknown_Find_Valid_Field(DeltaContainer *const &root, const char *name) { AuxDataName n(name); DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); if (t && t->Is_Valid()) return(t); return(NULL); }	// NAME 1: neutral (D10)  // NAME 1 [root, name, n, r, t]: neutral
template<class C> inline C *Unknown_Find_Valid(DeltaContainer *const &root, const char *name) { return(Unknown_Find_Valid_Field<C>(root, name)); }	// NAME 1: neutral (D10)  // NAME 1 [root, name]: neutral

// 'Mode': ManufacturingLabAuxData's DeltaTemplate<UnknownB013ECEnum> (aux_roots.h; its per-class global 0xC41634)
template<class C> inline C *Unknown_Find_Changed_Field(DeltaContainer *const &root, const char *name) { AuxDataName n(name); DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); if (t && t->Is_Changed()) return(t); return(NULL); } template<class C> inline C *Unknown_Find_Changed(DeltaContainer *const &root, const char *name) { return(Unknown_Find_Changed_Field<C>(root, name)); }	// device (D302): inline-helper x2, holds 0x545190	// NAME 1 neutral [Unknown_Find_Changed 1]: neutral (D10): Unknown_Find_Valid's two layers with the changed test (> 1): the client's out-of-line finds in 0x545190  // NAME 1 [root, name, n, r, t]: neutral






// @0x5435D0
UIAnalyzeClass::UIAnalyzeClass(StarbaseViewClass *view, const LayerClass &layer) :
	Unknown5BB320Class(new UIMeshClass("TSM02A", true), (UIViewClass *)view, layer),
	Unknown0AC(layer),
	Unknown0D0(view),
	State(UI_CLOSED),
	Unknown10C(0),
	IsAnalyzing(false),
	Unknown114(0),
	Unknown118(false)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(CategoryIcons, 0, sizeof(CategoryIcons));
	Unknown_BE67BC->Load("FA_TSM02A.INI");
}

















// @0x5437C0
UIAnalyzeClass::~UIAnalyzeClass()
{
	G_ASSERT(State == UI_CLOSED);
	for (int i = 0; i < 3; i++) {
		if (CategoryIcons[i]) CategoryIcons[i] = NULL;
	}
	Unknown0D4 = NULL;
	ResultStrip = NULL;
	OverStrip = NULL;
	Unknown_BE67BC->Unload("FA_TSM02A.INI");
}

// 0x5439F0: the 1-based button table 0xB79660 ([0] 'not used', matching client .data) gives Unknown_B79660[id] and the client's loop-init order
// @0x5439F0
void UIAnalyzeClass::Unknown_54()
{
	for (int id = 1; id < 7; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B79660[id]));
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[id] = new ButtonGadgetClass(robj.Peek(), Unknown0AC, 0x55, 3);
		Unknown64.Unknown_6870E0(Buttons[id], id, View, 1, 0);
		Unknown_5BB4F0(Buttons[id]);
	}
	GadgetClass::Set_Tooltip(Buttons[5], "UI_ANALYZE", "ICON_GO");
	GadgetClass::Set_Tooltip(Buttons[6], "UI_ANALYZE", "ICON_INV");
	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	SpaceClientClass *sclient = Client->As_Space_Client();
	Unknown0D4 = Create_Get(new UIInvRobjStripClass(sclient, InterfaceMesh->Peek_Object(), 6, "TSM02A.E%02d", 12));
	Unknown0D4->Unknown_54();
	Unknown0D4->Unknown_7C(View, 0);
	ResultStrip = Create_Get(new UIInvRobjStripClass(sclient, InterfaceMesh->Peek_Object(), 1, "TSM02A.RESULT", 13));
	ResultStrip->Unknown_54();
	ResultStrip->Unknown_7C(View, 0);
	OverStrip = Create_Get(new UIInvRobjStripClass(sclient, InterfaceMesh->Peek_Object(), 1, "TSM02A.OVER", 14));
	OverStrip->Unknown_54();
	OverStrip->Unknown_7C(View, 0);
	char name[64];
	for (int i = 0; i < 3; i++) {
		sprintf(name, "%sf", Unknown_B79660[i + 2]);
		CategoryIcons[i] = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(name));
		CategoryIcons[i]->Set_Hidden(true);
	}
	RefCountPtr<RenderObjClass> tutorial = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("tutorial"));
	if (tutorial) {
		tutorial->Set_Hidden(true);
	}
	Initialize();
}

// (the player id through client.h's Get_Unknown1138(), the accessor 0x74EDB0 reads; BD3, was an inline helper of this file)

// @0x544020
void UIAnalyzeClass::Unknown_7C(UIViewClass *view, bool arg)
{
	InterfaceClass::Unknown_7C(view, arg);
	if (Unknown0D4) {
		Unknown0D4->Unknown_7C(view, arg);
	}
	if (ResultStrip) {
		ResultStrip->Unknown_7C(view, arg);
	}
	if (OverStrip) {
		OverStrip->Unknown_7C(view, arg);
	}
}

// @0x544090
void UIAnalyzeClass::Activate()
{
	InterfaceSortScopeClass scope(this);
	SpaceClientClass *sclient = Client->As_Space_Client();
	Client->Send_Packet(&ManufactureItemCatagoryPacketClass(sclient->Get_Unknown1138(), 2));
	if (State == UI_CLOSED) {
		State = UI_OPEN;
		Unknown118 = sclient->PDAWindow->Open_Window(false);
		TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
		Unknown_545610();
		Unknown0D0->Unknown_69DC40();
		Unknown0D4->Activate();
		ResultStrip->Activate();
		OverStrip->Activate();
		Unknown5BB320Class::Activate();
		Unknown_544D80();
		ClientObjectClass *target = Client->As_Space_Client()->Unknown_74BF80();
		if (target) {
			Unknown10C = (DeltaContainer *)target->AuxData;
		}
		Buttons[2]->Enable(false);
		Buttons[3]->Enable(false);
		Buttons[4]->Enable(false);
		sclient->Unknown_744560(0x19);
	}
}

// @0x544270
void UIAnalyzeClass::Deactivate()
{
	if (State == UI_OPEN) {
		State = UI_CLOSED;
		Client->Send_Packet(&ManufactureActionPacketClass(Client->As_Space_Client()->Get_Unknown1138(), 0));
		Unknown_546000();
		SpaceClientClass *sclient = Client->As_Space_Client();
		Client->Send_Packet(&ManufactureItemCatagoryPacketClass(sclient->Get_Unknown1138(), 0));
		Unknown0D0->Unknown_69DC60();
		Unknown0D4->Deactivate();
		ResultStrip->Deactivate();
		OverStrip->Deactivate();
		if (Unknown118) {
			sclient->PDAWindow->Unknown_695A00(0, 1);
		}
		TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
		Unknown5BB320Class::Deactivate();
		sclient->Unknown_744560(0x1A);
	}
}





















































































// 0x5443F0: a named packet with its id read first (the client's lea [esp+S] argument; 0x545D30's local). The Unknown110 branch before the refresh and the cases 17..14 in the client's order (its blocks, its jump table); 'Validity' / 'Mode' through Find_Root_Field with named AuxDataName locals (the Casts 0x5468D0 / 0x546920 out of line), the last find (Unknown_Find_Field, the name a temporary, and the open Is_Changed: the client inlines its Cast) in its own block; every pointer test written != NULL (the result block's 0x544C50 copies as the client's with no dead read: any one test back to the bare form loses 0x5443F0, D1) (0x5443F0)
// @0x5443F0
void UIAnalyzeClass::Unknown_60()
{
	Update_Changed_Texts();
	if (Unknown114 != 0.0f) {
		Unknown114 -= (float)(__int64)(WW3D::Get_Frame_Time()) * 0.001f;
		if (Unknown114 < 0.0f) {
			Unknown114 = 0;
			Unknown_544C50(6, true, Unknown_B7967C[10]);
			Unknown_544C50(7, true, Unknown_B7967C[10]);
			if (!IsAnalyzing) {
				if (ResultStrip != NULL) {
					ResultStrip->Set_Drag_Enabled(true);
				}
				if (OverStrip != NULL) {
					OverStrip->Set_Drag_Enabled(true);
				}
			}
			DeltaTemplate<UnknownB01394Enum> *validity = Unknown_Find_Valid<DeltaTemplate<UnknownB01394Enum> >(Unknown10C, "Validity");  // NAME 2 builder
			if (validity != NULL && validity->Value == 15) {
				int player = ((SpaceClientClass *)Client)->PlayerID; ManufactureActionPacketClass packet(player, 1); Client->Send_Packet(&packet);	// NAME 2 builder [player, packet]: player holds ((SpaceClientClass *)Client)->PlayerID, packet built from (player, 1)
			}
		}
	} else if (IsAnalyzing) {




		AuxDataName name("Validity"); DeltaTemplate<UnknownB01394Enum> *validity = Find_Root_Field<DeltaTemplate<UnknownB01394Enum> >(Unknown10C, name);  // NAME 2 builder [name, validity]
		if (validity != NULL && validity->Is_Valid() && validity->Value != 13) {
			IsAnalyzing = false;
			Unknown114 = Unknown_AEF0EC;
			Unknown_545610();
			AuxDataName mode_name("Mode"); DeltaTemplate<UnknownB013ECEnum> *mode = Find_Root_Field<DeltaTemplate<UnknownB013ECEnum> >(Unknown10C, mode_name);  // NAME 2 builder [mode_name, mode]
			if (mode != NULL && mode->Is_Valid()) {
				bool analyze = mode->Value == 2;
				const char *result = NULL;
				const char *text;
				const char *sound;
				bool success;
				switch (validity->Value) {
					case 17:
						result = Unknown_B796A8[2];
						text = analyze ? Unknown_B796A8[6] : Unknown_B796A8[7];
						sound = "success_1.wav";
						success = true;
						break;
					case 16:
						result = Unknown_B796A8[3];
						text = analyze ? Unknown_B796A8[6] : Unknown_B796A8[7];
						sound = "success_1.wav";
						success = true;
						break;
					case 15:
						result = Unknown_B796A8[4];
						text = "";
						sound = "failure_1.wav";
						success = false;
						break;
					case 14:
						result = Unknown_B796A8[5];
						text = "";
						sound = "failure_1.wav";
						success = false;
						break;
					default:
						G_ASSERT(0);
						break;
				}
				if (result != NULL) {
					Unknown_544C50(6, true, result);
					Unknown_544C50(7, true, text);
					if (analyze && success) {
						Unknown_545E40();
					}
					SoundLibrary::Play_2D_Sound(sound, 2);
				}
			}
		}
	} else if (Unknown10C->Is_Changed()) { Unknown_545610(); }
	{ DeltaTemplate<UnknownB01394Enum> *validity = Unknown_Find_Field<DeltaTemplate<UnknownB01394Enum> >(Unknown10C, "Validity");  // NAME 2 builder [validity]
	if (validity != NULL && validity->Is_Changed()) {
		Unknown_545610();
		Show_Failure_Message();
	} }
	Unknown5BB320Class::Unknown_60();	// (the two dead Peek_Mesh_Object() reads that stood here went when the four ChangeState tests became Is_Valid / Is_Changed: the member calls spend that budget; 1-3 here lose 0x5443F0, KD)
}

// @0x544BB0
bool UIAnalyzeClass::Process_Input(int key)
{
	if (!IsAnalyzing) {
		switch (key) {
			case 1:
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Unknown0D0->Unknown_69F440();
				return(true);
			case 5:
				SoundLibrary::Play_2D_Sound("analyze_1.wav", 2);
				Start_Analysis();
				return(true);
			case 6:
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Unknown_545D30();
				return(true);
		}
	}
	return(false);
}























































// @0x544C50
void UIAnalyzeClass::Unknown_544C50(int index, bool show, const char *text)
{
	int i = index; const char *name = Unknown_B7967C[i]; RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));	// the index local (as ui_manu.cpp's 0x5B1AF0): the same code out of line, its inline copies in 0x5443F0 load the name first as the client's
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!show);
}

// 0x544D80: all three finds through auxdata.h's Unknown_Find_Set_Field with two dead reads of 0x544C50's accessor before copy 3 (D272): NegotiatedCost/Critical out of line, Success Cast out of line, copies 1-2 FAIL_IF releases out, copy 3's inline
// @0x544D80
void UIAnalyzeClass::Unknown_544D80()
{
	MoneyType cost;	// NAME 2 builder
	DeltaTemplate<MoneyType> *negotiated = Unknown_Find_Set_Field<DeltaTemplate<MoneyType> >(Unknown10C, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Value;
	}
	Unknown_544C50(3, true, cost.Amount_As_Text(false).c_str());
	char text[32];
	float success = 0;
	DeltaTemplate<float> *success_probability = Unknown_Find_Set_Field<DeltaTemplate<float> >(Unknown10C, "SuccessProbability");  // NAME 2 builder
	if (success_probability) {
		success = success_probability->Value * 100.0f;
	}
	sprintf(text, "%1.0f%%", success);
	Unknown_544C50(4, true, text);
	float critical = 0;
	DeltaTemplate<float> *critical_probability = Unknown_Find_Set_Field<DeltaTemplate<float> >(Unknown10C, "CriticalSuccessProbability");  // NAME 2 builder
	if (critical_probability) {
		critical = critical_probability->Value * 100.0f;
	} InterfaceMesh->Peek_Mesh_Object(); InterfaceMesh->Peek_Mesh_Object();
	sprintf(text, "%1.0f%%", critical);
	Unknown_544C50(5, true, text);
}

// 0x545190: the four finds out of line under Unknown_Find_Changed's two layers, one dead read (D272); the cases in the client's body order (its jump table)
// @0x545190
void UIAnalyzeClass::Update_Changed_Texts()
{
	MoneyType cost;	// NAME 2 builder
	DeltaTemplate<MoneyType> *negotiated = Unknown_Find_Changed<DeltaTemplate<MoneyType> >(Unknown10C, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Value;
		Unknown_544C50(3, true, cost.Amount_As_Text(false).c_str());
	}
	char text[32];
	DeltaTemplate<float> *success_probability = Unknown_Find_Changed<DeltaTemplate<float> >(Unknown10C, "SuccessProbability");  // NAME 2 builder
	if (success_probability) {
		sprintf(text, "%1.0f%%", success_probability->Value * 100.0f);
		Unknown_544C50(4, true, text);
	}
	DeltaTemplate<float> *critical_probability = Unknown_Find_Changed<DeltaTemplate<float> >(Unknown10C, "CriticalSuccessProbability");  // NAME 2 builder
	if (critical_probability) {
		sprintf(text, "%1.0f%%", critical_probability->Value * 100.0f);
		Unknown_544C50(5, true, text);
	}
	DeltaTemplate<UnknownB01394Enum> *validity = Unknown_Find_Changed<DeltaTemplate<UnknownB01394Enum> >(Unknown10C, "Validity");  // NAME 2 builder
	if (validity) {
		const char *message = NULL;
		switch (validity->Value) {
			case 4:
				message = "Insufficient credits to analyze or dismantle item.";
				break;
			case 6:
				message = "More empty cargo space required to dismantle item.";
				break;
			case 12:
				message = "Dismantling may result in a duplicate unique item.";
				break;
			case 8:
				message = "Item too difficult to analyze or dismantle.";
				break;
			case 7:
				message = "Not qualified to analyze or dismantle this item.";
				break;
			case 1:
				message = "Item may not be analyzed, dismantled or manufactured.";
				break;
			case 2:
				message = "Item may not be dismantled.";
				break;
		}
		if (message) {
			Client->As_Space_Client()->Unknown_74D990(0x11, (char *)message, 0);
		}
	} InterfaceMesh->Peek_Mesh_Object();
}

// 0x545610: Unknown_Find_Set_Field on both finds (the names temporaries), early !validity return, hoisted go = NULL, bool analyze = (mode && mode->Value == 2), five dead reads of 0x544C50's accessor (D272) send both Casts (0x5468D0 / 0x546920) out of line
// @0x545610
void UIAnalyzeClass::Unknown_545610()
{
	Buttons[6]->Enable(true);
	Buttons[1]->Enable(true);
	Buttons[2]->Unknown_8C(true);
	Buttons[3]->Unknown_8C(true);
	Buttons[4]->Unknown_8C(true);
	CategoryIcons[0]->Set_Hidden(true);
	CategoryIcons[1]->Set_Hidden(true);
	CategoryIcons[2]->Set_Hidden(true);
	DeltaTemplate<UnknownB01394Enum> *validity = Unknown_Find_Set_Field<DeltaTemplate<UnknownB01394Enum> >(Unknown10C, "Validity");  // NAME 2 builder
	if (!validity) {
		Buttons[5]->Enable(false);
		Unknown_544C50(1, true, "");
		return;
	}
	const char *go = NULL;
	DeltaTemplate<UnknownB013ECEnum> *mode = Unknown_Find_Set_Field<DeltaTemplate<UnknownB013ECEnum> >(Unknown10C, "Mode"); InterfaceMesh->Peek_Mesh_Object(); InterfaceMesh->Peek_Mesh_Object(); InterfaceMesh->Peek_Mesh_Object(); InterfaceMesh->Peek_Mesh_Object(); InterfaceMesh->Peek_Mesh_Object();  // NAME 2 builder	// device (D302): dead-read x5, holds 0x545610 (the Mode Cast 0x546920 out of line; by string under D29's header too)
	bool analyze = (mode && mode->Value == 2);
	if (analyze) {
		Unknown_544C50(8, true, Unknown_B796A8[11]);
		Unknown_544C50(9, true, Unknown_B796A8[12]);
	} else {
		Unknown_544C50(8, true, Unknown_B796A8[13]);
		Unknown_544C50(9, true, Unknown_B796A8[14]);
	}
	bool on = false;
	switch (validity->Value) {
		case 13:
			on = true;
			go = analyze ? Unknown_B796A8[8] : Unknown_B796A8[9];
			break;
		case 15:
			on = false;
			go = Unknown_B796A8[10];
			break;
	}
	Unknown_544C50(1, true, go);
	Buttons[5]->Enable(on);
}



// 0x5458B0: the 'Mode' find out of line (0x546630) under Unknown_Find_Valid's two layers, as the client
// @0x5458B0
void UIAnalyzeClass::Start_Analysis()
{
	IsAnalyzing = true;
	Unknown114 = Unknown_AEF0EC;
	if (ResultStrip) {
		ResultStrip->Set_Drag_Enabled(false);
	}
	if (OverStrip) {
		OverStrip->Set_Drag_Enabled(false);
	}
	DeltaTemplate<UnknownB013ECEnum> *mode = Unknown_Find_Valid<DeltaTemplate<UnknownB013ECEnum> >(Unknown10C, "Mode");  // NAME 2 builder
	if (mode) {
		if (mode->Value == 2) {
			Unknown_544C50(6, true, Unknown_B796A8[0]);
			Unknown_544C50(8, true, Unknown_B796A8[11]);
			Unknown_544C50(9, true, Unknown_B796A8[12]);
		} else if (mode->Value == 3) {
			Unknown_544C50(6, true, Unknown_B796A8[1]);
			Unknown_544C50(8, true, Unknown_B796A8[13]);
			Unknown_544C50(9, true, Unknown_B796A8[14]);
		}
	}
	Client->Send_Packet(&ManufactureActionPacketClass(Client->As_Space_Client()->Get_Unknown1138(), 2));
	Unknown_546000();
	Buttons[5]->Enable(false);
	Unknown_544C50(1, true, "");
}

// @0x545D30
void UIAnalyzeClass::Unknown_545D30()
{
	int player = Client->As_Space_Client()->PlayerID;
	Client->Send_Packet(&ManufactureActionPacketClass(player, 0));
	Buttons[2]->Unknown_8C(true);
	Buttons[3]->Unknown_8C(true);
	Buttons[4]->Unknown_8C(true);
	CategoryIcons[0]->Set_Hidden(true);
	CategoryIcons[1]->Set_Hidden(true);
	CategoryIcons[2]->Set_Hidden(true);
}

// The finds through Unknown_Find_Valid (two inline layers, the file's top): out of line as the client's // device (D302): inline-layer x2, holds 0x545E40
// @0x545E40
void UIAnalyzeClass::Unknown_545E40()
{
	DeltaTemplate<UnknownB0122CEnum> *current = Unknown_Find_Valid<DeltaTemplate<UnknownB0122CEnum> >(Unknown10C, "CurrentItemCategory");  // NAME 2 builder
	if (current) {
		DeltaItemArrayClass<DeltaPrimaryCategoryClass> *categories = Unknown_Find_Valid<DeltaItemArrayClass<DeltaPrimaryCategoryClass> >(Unknown10C, "PrimaryCategories");
		if (categories) {
			for (unsigned int a = 0; a < categories->Children.size(); a++) {
				DeltaPrimaryCategoryClass *primary = (DeltaPrimaryCategoryClass *)categories->Children[a];
				for (unsigned int b = 0; b < primary->Categories.Children.size(); b++) {
					ItemCategoryData *category = (ItemCategoryData *)primary->Categories.Children[b];  // NAME 2 builder
					for (unsigned int c = 0; c < category->Subcategories.Children.size(); c++) {
						if (current->Value == ((ItemSubcategoryData *)category->Subcategories.Children[c])->ID.Value) {
							Unknown_5461C0(0, a, -1, -1);
							Unknown_5461C0(1, a, b, -1);
							Unknown_5461C0(2, a, b, c);
							return;
						}
					}
				}
			}
		}
	}
}



#pragma auto_inline(off)
// @0x546000
void UIAnalyzeClass::Unknown_546000()
{
	Buttons[2]->Unknown_8C(true);
	Buttons[3]->Unknown_8C(true);
	Buttons[4]->Unknown_8C(true);
	CategoryIcons[0]->Set_Hidden(true);
	CategoryIcons[1]->Set_Hidden(true);
	CategoryIcons[2]->Set_Hidden(true);
}
#pragma auto_inline(on)

// 0x546090: auxdata.h's Unknown_Find_Set_Field (the name a temporary): the client's Cast out of line inside the inlined find
// @0x546090
void UIAnalyzeClass::Show_Failure_Message()
{
	DeltaString *failure = Unknown_Find_Set_Field<DeltaString>(Unknown10C, "FailureMessage");
	if (failure) {
		if (strcmp(failure->Get(), "") != 0) {
			Unknown_544C50(7, true, failure->Get());
			Unknown114 = Unknown_AEF0EC;
			if (ResultStrip) {
				ResultStrip->Set_Drag_Enabled(false);
			}
			if (OverStrip) {
				OverStrip->Set_Drag_Enabled(false);
			}
		}
	}
}

// @0x5461C0
void UIAnalyzeClass::Unknown_5461C0(int level, int a, int b, int c)
{
	char name[64];
	char file[64];
	switch (level) {
		case 0:
			sprintf(name, "ICON_%d", a);
			sprintf(file, "IM_%d.tga", a);
			break;
		case 1:
			sprintf(name, "ICON_%d%d", a, b);
			sprintf(file, "IM_%d%d.tga", a, b);
			break;
		case 2:
			sprintf(name, "ICON_%d%d%d", a, b, c);
			sprintf(file, "IM_%d%d%d.tga", a, b, c);
			break;
	}
	Buttons[level + 2]->Unknown2C_06 = 0;
	GadgetClass::Set_Tooltip(Buttons[level + 2], "UI_MANUFACTURE", name);
	RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(file, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	if (texture) {
		if (!texture->Is_Initialized()) {
			TextureLoader::Request_Foreground_Loading(texture.Peek());
		}
	}
	if (texture && !texture->Is_Missing_Texture()) {
		RenderObjClass *robj = Buttons[level + 2]->RObj; Unknown_495FD0(robj, texture.Peek(), 0);
		Buttons[level + 2]->Enable(true);
		Buttons[level + 2]->Unknown_8C(false);
		CategoryIcons[level]->Set_Hidden(false);
	} else {
		Buttons[level + 2]->Enable(false);
		Buttons[level + 2]->Unknown_8C(true);
		CategoryIcons[level]->Set_Hidden(true);
	}
}

// Notes (AN1, 2026-11-06). Rebuilt: slots +0x58 / +0x5C / +0x68 / +0x7C (0x544090 / 0x544270 / 0x544BB0 / 0x544020,
// as ui_manu.cpp's), 0x545D30-0x5461C0, the constructor 0x5435D0 (with it the deleting destructor 0x543790)
// and the text helper 0x544C50 on its line (483); the destructor 0x5437C0 on its G_ASSERT's line 116.
// AN2 (2026-11-08): slots +0x54 0x5439F0 and +0x60 0x5443F0 (its default G_ASSERT on line 381) and the text and
// validity functions 0x544D80-0x5458B0 written (exact); the functions now in the client's order.
// The 'Validity' / 'Mode' fields are ManufacturingLabAuxData's own types (aux_roots.h; per-class globals 0xC41640 /
// 0xC41634, VM1: ui_manu.cpp shares the Cast 0x5468D0). 0x545D30 repeats 0x546000's six hides (the client inlines them there but calls 0x546000 out of line
// from slot +0x5C; auto_inline(off) around 0x546000 gives both). UIAnalyzeClass is laid out from the constructor. The client calls the finds of
// 'CurrentItemCategory' / 'PrimaryCategories' out of line (0x546780 / 0x5467F0, Unknown_Find_Field over aux_roots.h's
// own types: ui_manu.cpp's 0x5B4680 calls the same copies, so it uses the same types) and inlines the 'FailureMessage'
// find but not its Cast: the inline budget of the whole file, not reproduced with only these functions (auto_inline(off)
// around 0x545E40, an explicit instantiation, dead inline calls 1..6: no change; inline_depth(0) around it puts the
// vector reads out of line too).
// JD (2026-11-15): the destructor clears the three icon columns only when set (`if (Unknown0FC[i]) Unknown0FC[i] =
// NULL;`: the client's je at +0x6B skips the store), the three strips unconditionally; 0x5437C0 exact.
template DeltaTemplate<UnknownB013ECEnum> *Unknown_Find_Field<DeltaTemplate<UnknownB013ECEnum> >(DeltaContainer *root, const AuxDataName &name);	// D164: not the client's form; emits auxdata.h's 'Mode' find out of line (0x546630, which the client's 0x5458B0 calls)
template class UnknownRTTIClass<DeltaTemplate<UnknownB013ECEnum> >;	// D164: not the client's form; emits rtti.h's 'Mode' Cast out of line (0x546920, which the client's 0x5443F0 / 0x545610 call)
