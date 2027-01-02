// Earth & Beyond client (reconstruction): app\Client\ui_analyze.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "ui_analyze.h"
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
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/aux_manu.h"
#include "sbaseview.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "sclient.h"
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (read inline, as ui_manu.cpp's)
#include "..\shared\auth_product.h"
class StarbaseViewClass;










#include "..\shared\ro_funcs.h"

#include "fontmanager.h"	// FontSys, FontManager (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)



// the PDA's window calls: sclient.h's PDAInterface 0x695780 (open window 'index') / 0x695A00 (close it)
// and SpaceClientClass 0x744560 (slot +0x58 passes 0x19, slot +0x5C 0x1A)

// The window's buttons (0xB79660: [0] 'not used', slot +0x54's ids 1..6; [2..4] the category columns, their icons '%sf')
static const char *Unknown_B79660[] = { "not used", "exit", "item00", "cat00", "sub00", "go", "inv" };	// NAME 1: neutral (D10)
// The names of the window's texts (0xB7967C)
static const char *Unknown_B7967C[] = { "Credits_tsm02a", "Go_tsm02a", "inv_tsm02a", "Cost_tsm02a", "Chance_tsm02a", "Critical_tsm02a", "Attempt_tsm02a", "Result_tsm02a", "Succ_tsm02a", "Crit_tsm02a", "" };	// NAME 1: neutral (D10)
// The texts shown (0xB796A8)
static const char *Unknown_B796A8[] = { "Analyzing Target", "Dismantling Target", "Critical Success!", "Attempt Succeeded", "Attempt Failed.  Item Damaged", "Attempt Failed", "Formula Added", "Target Dismantled", "Analyze", "Dismantle", "Retry", "Success:", "Critical:", "Recover One:", "Recover All:" };	// NAME 1: neutral (D10)
static const float Unknown_AEF0EC = 2.0f;			// NAME 1: neutral (D10): what 0x546090 stores (read from .rdata)
static const char *Unknown_B796E4[] = { " ", "Very Easy", "Easy", "Moderate", "Hard", "Very Hard", "Impossible" };	// 0xB796E4: the difficulty names (as ui_manu.cpp's 0xB8188C and manufacturing_defs.cpp's _DifficultyNames); nothing reads the table  // NAME 1 neutral: never read in the client; placeholder kept
// The control keys event slot +0x54 registers (0x10 bytes) and what InterfaceMemberClass +0x4C is (as ui_manu.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass











// The item's fields this file reads (as ui_manu.cpp's)
// 'Validity': ManufacturingLabAuxData's DeltaTemplate<ManufacturingValidityEnum> (aux_roots.h; its per-class global 0xC41640)






// 'Mode': ManufacturingLabAuxData's DeltaTemplate<ManufacturingModeEnum> (aux_roots.h; its per-class global 0xC41634)







// @0x5435D0
AnalyzeDismantleInterface::AnalyzeDismantleInterface(StarbaseViewClass *view, LayerClass &layer) :
	MeshInterfaceClass(new UIMeshClass("TSM02A", true), (UIViewClass *)view, layer),
	Unknown0AC(layer),
	Unknown0D0(view),
	State(UI_CLOSED),
	TargetAuxData(0),
	IsAnalyzing(false),
	Unknown114(0),
	Unknown118(false)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(CategoryIcons, 0, sizeof(CategoryIcons));
	Unknown_BE67BC->Load("FA_TSM02A.INI");
}

















// @0x5437C0
AnalyzeDismantleInterface::~AnalyzeDismantleInterface()  // NAME 2 builder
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
void AnalyzeDismantleInterface::One_Time()
{
	for (int id = 1; id < 7; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B79660[id]));
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[id] = new UIMeshBttnClass(robj.Peek(), Unknown0AC, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[id], id, View, 1, 0);
		Unknown_5BB4F0(Buttons[id]);
	}
	GadgetClass::Set_Tooltip(Buttons[5], "UI_ANALYZE", "ICON_GO");
	GadgetClass::Set_Tooltip(Buttons[6], "UI_ANALYZE", "ICON_INV");
	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	SpaceClientClass *sclient = Client->As_Space_Client();
	Unknown0D4 = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 6, "TSM02A.E%02d", 12));
	Unknown0D4->One_Time();
	Unknown0D4->Change_View(View, 0);
	ResultStrip = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 1, "TSM02A.RESULT", 13));
	ResultStrip->One_Time();
	ResultStrip->Change_View(View, 0);
	OverStrip = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 1, "TSM02A.OVER", 14));
	OverStrip->One_Time();
	OverStrip->Change_View(View, 0);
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

// (the player id through client.h's Get_Player_ID(), the accessor 0x74EDB0 reads; BD3, was an inline helper of this file)

// @0x544020
void AnalyzeDismantleInterface::Change_View(UIViewClass *view, bool arg)
{
	InterfaceMemberClass::Change_View(view, arg);
	if (Unknown0D4) {
		Unknown0D4->Change_View(view, arg);
	}
	if (ResultStrip) {
		ResultStrip->Change_View(view, arg);
	}
	if (OverStrip) {
		OverStrip->Change_View(view, arg);
	}
}

// @0x544090
void AnalyzeDismantleInterface::Activate()
{
	InterfaceSortScopeClass scope(this);
	SpaceClientClass *sclient = Client->As_Space_Client();
	Client->Send_Packet(&ManufactureSetModePacketClass(sclient->Get_Player_ID(), 2));
	if (State == UI_CLOSED) {
		State = UI_OPEN;
		Unknown118 = sclient->PDAWindow->Open_Window(false);
		TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
		Unknown_545610();
		Unknown0D0->Show_Backdrop();
		Unknown0D4->Activate();
		ResultStrip->Activate();
		OverStrip->Activate();
		MeshInterfaceClass::Activate();
		Unknown_544D80();
		ClientObjectClass *target = Client->As_Space_Client()->Get_Manufacturing_Object();	// NAME 2 builder
		if (target) {
			TargetAuxData = target->AuxData;
		}
		Buttons[2]->Enable(false);
		Buttons[3]->Enable(false);
		Buttons[4]->Enable(false);
		sclient->Send_UI_Trigger(0x19);
	}
}

// @0x544270
void AnalyzeDismantleInterface::Deactivate()
{
	if (State == UI_OPEN) {
		State = UI_CLOSED;
		Unknown_545D30();

		SpaceClientClass *sclient = Client->As_Space_Client();
		Client->Send_Packet(&ManufactureSetModePacketClass(sclient->Get_Player_ID(), 0));
		Unknown0D0->Hide_Backdrop();
		Unknown0D4->Deactivate();
		ResultStrip->Deactivate();
		OverStrip->Deactivate();
		if (Unknown118) {
			sclient->PDAWindow->Unknown_695A00(0, 1);
		}
		TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
		MeshInterfaceClass::Deactivate();
		sclient->Send_UI_Trigger(0x1A);
	}
}





















































































// 0x5443F0: a named packet with its id read first (the client's lea [esp+S] argument; 0x545D30's local). The Unknown110 branch before the refresh and the cases 17..14 in the client's order (its blocks, its jump table); the three set finds through auxdata.h's Find_Valid (the names temporaries, the Casts 0x5468D0 / 0x546920 out of line), the values through Get_Value() and the packet's player id through ClientClass::Get_Player_ID() (the client reads +0x1138 of Client itself, no As_Space_Client); the last find (Find and the open Is_Changed: the client inlines its Cast and calls the name's destructor, which the changed find inlines) in its own block; every pointer test written != NULL (the result block's 0x544C50 copies as the client's with no dead read: any one test back to the bare form loses 0x5443F0, D1) (0x5443F0)
// @0x5443F0
void AnalyzeDismantleInterface::Update_Render()
{
	Update_Changed_Texts();
	if (Unknown114 != 0.0f) {
		Unknown114 -= (float)(__int64)(WW3D::Get_Frame_Time()) / 1000.0f;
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
			const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Valid<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");  // NAME 2 builder
			if (validity != NULL && validity->Get_Value() == MANUFACTURING_VALIDITY_ATTEMPT_NEAR_SUCCESS) {
				int player = Client->Get_Player_ID(); ManufactureActionPacketClass packet(player, 1); Client->Send_Packet(&packet);	// NAME 2 builder [player, packet]: player holds ((SpaceClientClass *)Client)->PlayerID, packet built from (player, 1)
			}
		}
	} else if (IsAnalyzing) {




		const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Valid<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");  // NAME 2 builder [name, validity]
		if (validity != NULL && validity->Get_Value() != MANUFACTURING_VALIDITY_VALID) {
			IsAnalyzing = false;
			Unknown114 = Unknown_AEF0EC;
			Unknown_545610();
			const DeltaTemplate<ManufacturingModeEnum> *mode = Find_Valid<DeltaTemplate<ManufacturingModeEnum> >(TargetAuxData, "Mode");  // NAME 2 builder [mode_name, mode]
			if (mode != NULL) {
				bool analyze = mode->Get_Value() == MODE_ANALYZE;	// NAME 2 builder: whether the item's Mode is analysis (2)
				const char *result = NULL;
				const char *text;
				const char *sound;
				bool success;
				switch (validity->Get_Value()) {
					case MANUFACTURING_VALIDITY_ATTEMPT_CRITICAL_SUCCESS:
						result = Unknown_B796A8[2];
						text = analyze ? Unknown_B796A8[6] : Unknown_B796A8[7];
						sound = "success_1.wav";
						success = true;
						break;
					case MANUFACTURING_VALIDITY_ATTEMPT_NORMAL_SUCCESS:
						result = Unknown_B796A8[3];
						text = analyze ? Unknown_B796A8[6] : Unknown_B796A8[7];
						sound = "success_1.wav";
						success = true;
						break;
					case MANUFACTURING_VALIDITY_ATTEMPT_NEAR_SUCCESS:
						result = Unknown_B796A8[4];
						text = "";
						sound = "failure_1.wav";
						success = false;
						break;
					case MANUFACTURING_VALIDITY_ATTEMPT_TOTAL_FAILURE:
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
	} else if (TargetAuxData->Is_Changed()) { Unknown_545610(); }
	{ const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Changed<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");  // NAME 2 builder [validity]
	if (validity != NULL) {
		Unknown_545610();
		Show_Failure_Message();
	} }
	MeshInterfaceClass::Update_Render();
}

// @0x544BB0
bool AnalyzeDismantleInterface::Process_Input(int key)
{
	if (!IsAnalyzing) {
		switch (key) {
			case 1:
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				Unknown0D0->Request_Close();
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
void AnalyzeDismantleInterface::Unknown_544C50(int index, bool show, const char *text)  // NAME 1 neutral
{
	int i = index; const char *name = Unknown_B7967C[i]; RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));	// the index local (as ui_manu.cpp's 0x5B1AF0): the same code out of line, its inline copies in 0x5443F0 load the name first as the client's
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!show);
}

// 0x544D80: all three finds through auxdata.h's Find_Valid: NegotiatedCost / Critical out of line, the Success find inline with its Cast out of line, copies 1-2's FAIL_IF releases out of line, copy 3's inline. The cost and all three values through Get_Value() (as 0x545190's four): the success read's inline accessor spends the call the dead Peek_Mesh_Object() after the critical value stood for (DV1, run 2026-12-04; F4 e5 measured that accessor with the dead read still in place)
// @0x544D80
void AnalyzeDismantleInterface::Unknown_544D80()  // NAME 1 neutral
{
	MoneyType cost;	// NAME 2 builder
	const DeltaMoney *negotiated = Find_Valid<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Get_Value();
	}
	Unknown_544C50(3, true, cost.Amount_As_Text(false).c_str());
	char text[32];
	float success = 0;
	const DeltaTemplate<float> *success_probability = Find_Valid<DeltaTemplate<float> >(TargetAuxData, "SuccessProbability");  // NAME 2 builder
	if (success_probability) {
		success = success_probability->Get_Value() * 100.0f;
	}
	sprintf(text, "%1.0f%%", success);
	Unknown_544C50(4, true, text);
	float critical = 0;
	const DeltaTemplate<float> *critical_probability = Find_Valid<DeltaTemplate<float> >(TargetAuxData, "CriticalSuccessProbability");  // NAME 2 builder
	if (critical_probability) {
		critical = critical_probability->Get_Value() * 100.0f;
	}
	sprintf(text, "%1.0f%%", critical);
	Unknown_544C50(5, true, text);
}

// 0x545190: the four finds through auxdata.h's Find_Changed, the values through Get_Value() (out of line as the client's); the cases in the client's body order (its jump table)
// @0x545190
void AnalyzeDismantleInterface::Update_Changed_Texts()
{
	MoneyType cost;	// NAME 2 builder
	const DeltaMoney *negotiated = Find_Changed<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Get_Value();
		Unknown_544C50(3, true, cost.Amount_As_Text(false).c_str());
	}
	char text[32];
	const DeltaTemplate<float> *success_probability = Find_Changed<DeltaTemplate<float> >(TargetAuxData, "SuccessProbability");  // NAME 2 builder
	if (success_probability) {
		sprintf(text, "%1.0f%%", success_probability->Get_Value() * 100.0f);
		Unknown_544C50(4, true, text);
	}
	const DeltaTemplate<float> *critical_probability = Find_Changed<DeltaTemplate<float> >(TargetAuxData, "CriticalSuccessProbability");  // NAME 2 builder
	if (critical_probability) {
		sprintf(text, "%1.0f%%", critical_probability->Get_Value() * 100.0f);
		Unknown_544C50(5, true, text);
	}
	const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Changed<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");  // NAME 2 builder
	if (validity) {
		const char *message = NULL;
		switch (validity->Get_Value()) {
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
			Client->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, (char *)message, 0);
		}
	}
}

// 0x545610: Find_Valid on both finds (the names temporaries), early !validity return, hoisted go = NULL, bool analyze = (mode && mode->Get_Value() == 2), the values through Get_Value(); the six hides are 0x546000 (inline here) and the early exit is the class's inline Disable_Go(): with them both Casts (0x5468D0 / 0x546920) go out of line as the client's, no dead read (F4 p7: the hides written out or the exit written out lose it)
// @0x545610
void AnalyzeDismantleInterface::Unknown_545610()  // NAME 1 neutral
{
	Buttons[6]->Enable(true);
	Buttons[1]->Enable(true);
	Hide_Categories();





	const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Valid<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");  // NAME 2 builder
	if (!validity) {
		Disable_Go();

		return;
	}
	const char *go = NULL;
	const DeltaTemplate<ManufacturingModeEnum> *mode = Find_Valid<DeltaTemplate<ManufacturingModeEnum> >(TargetAuxData, "Mode");  // NAME 2 builder
	bool analyze = (mode && mode->Get_Value() == 2);	// NAME 2 builder: whether the item's Mode is analysis (2)
	if (analyze) {
		Unknown_544C50(8, true, Unknown_B796A8[11]);
		Unknown_544C50(9, true, Unknown_B796A8[12]);
	} else {
		Unknown_544C50(8, true, Unknown_B796A8[13]);
		Unknown_544C50(9, true, Unknown_B796A8[14]);
	}
	bool on = false;
	switch (validity->Get_Value()) {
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



// 0x5458B0: the 'Mode' find through Find_Valid and Get_Value(): out of line (0x546630) as the client's
// @0x5458B0
void AnalyzeDismantleInterface::Start_Analysis()
{
	IsAnalyzing = true;
	Unknown114 = Unknown_AEF0EC;
	if (ResultStrip) {
		ResultStrip->Set_Drag_Enabled(false);
	}
	if (OverStrip) {
		OverStrip->Set_Drag_Enabled(false);
	}
	const DeltaTemplate<ManufacturingModeEnum> *mode = Find_Valid<DeltaTemplate<ManufacturingModeEnum> >(TargetAuxData, "Mode");  // NAME 2 builder
	if (mode) {
		if (mode->Get_Value() == 2) {
			Unknown_544C50(6, true, Unknown_B796A8[0]);
			Unknown_544C50(8, true, Unknown_B796A8[11]);
			Unknown_544C50(9, true, Unknown_B796A8[12]);
		} else if (mode->Get_Value() == 3) {
			Unknown_544C50(6, true, Unknown_B796A8[1]);
			Unknown_544C50(8, true, Unknown_B796A8[13]);
			Unknown_544C50(9, true, Unknown_B796A8[14]);
		}
	}
	Client->Send_Packet(&ManufactureActionPacketClass(Client->As_Space_Client()->Get_Player_ID(), 2));
	Hide_Categories();
	Disable_Go();

}

// @0x545D30
void AnalyzeDismantleInterface::Unknown_545D30()
{
	int player = Client->As_Space_Client()->Get_Player_ID();	// NAME 2 builder: the player's id for the packet (through client.h's accessor, as the file's other packets; with the direct read Deactivate's inline copy of this function expands 0x546000 too, F4 p6)
	Client->Send_Packet(&ManufactureActionPacketClass(player, 0));
	Hide_Categories();





}

// 0x545E40: both finds through Find_Valid (out of line as the client's 0x546780 / 0x5467F0), the values through Get_Value(), the three icons through the class's inline Update_Category_Icons
// @0x545E40
void AnalyzeDismantleInterface::Unknown_545E40()  // NAME 1 neutral
{
	const DeltaTemplate<MfgSubCategoryEnum> *current = Find_Valid<DeltaTemplate<MfgSubCategoryEnum> >(TargetAuxData, "CurrentItemCategory");  // NAME 2 builder
	if (current) {
		const DeltaItemVector<DeltaPrimaryCategoryClass> *categories = Find_Valid<DeltaItemVector<DeltaPrimaryCategoryClass> >(TargetAuxData, "PrimaryCategories");	// NAME 2 builder: the PrimaryCategories field
		if (categories) {
			for (unsigned int a = 0; a < categories->Items.size(); a++) {	// NAME 1 neutral: a filler name
				DeltaPrimaryCategoryClass *primary = (DeltaPrimaryCategoryClass *)categories->Items[a];	// NAME 2 builder
				for (unsigned int b = 0; b < primary->Categories.Items.size(); b++) {	// NAME 1 neutral: a filler name
					ItemCategoryData *category = (ItemCategoryData *)primary->Categories.Items[b];  // NAME 2 builder
					for (unsigned int c = 0; c < category->Subcategories.Items.size(); c++) {	// NAME 1 neutral: a filler name
						if (current->Get_Value() == ((ItemSubcategoryData *)category->Subcategories.Items[c])->ID.Get_Value()) {
							Update_Category_Icons(a, b, c);
							return;
						}
					}
				}
			}
		}
	}
}




// @0x546000
void AnalyzeDismantleInterface::Hide_Categories()
{
	Buttons[2]->Unknown_8C(true);
	Buttons[3]->Unknown_8C(true);
	Buttons[4]->Unknown_8C(true);
	CategoryIcons[0]->Set_Hidden(true);
	CategoryIcons[1]->Set_Hidden(true);
	CategoryIcons[2]->Set_Hidden(true);
}


// 0x546090: auxdata.h's Find_Valid (the name a temporary): the client's Cast out of line inside the inlined find
// @0x546090
void AnalyzeDismantleInterface::Show_Failure_Message()
{
	const DeltaString *failure = Find_Valid<DeltaString>(TargetAuxData, "FailureMessage");	// NAME 2 builder: the FailureMessage field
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
void AnalyzeDismantleInterface::Unknown_5461C0(int level, int a, int b, int c)  // NAME 1 neutral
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
	Buttons[level + 2]->IsTooltipQuick = 0;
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
// 0xC41634, VM1: ui_manu.cpp shares the Cast 0x5468D0). 0x545D30 and 0x545610 call 0x546000 for the six hides (inline there, as the client's); slot +0x5C calls 0x545D30
// (inline: its packet is the slot's first), whose 0x546000 stays out of line there as the client's: no pragma (F4 p7). AnalyzeDismantleInterface is laid out from the constructor. The client calls the finds of
// 'CurrentItemCategory' / 'PrimaryCategories' out of line (0x546780 / 0x5467F0, Find over aux_roots.h's
// own types: ui_manu.cpp's 0x5B4680 calls the same copies, so it uses the same types) and inlines the 'FailureMessage'
// find but not its Cast: a whole-file inlining decision, not reproduced with only these functions (tried: 0x545E40
// kept out of line by pragma, an explicit instantiation, one to six more inline calls: no change; an inline depth of 0
// around it puts the vector reads out of line too).
// JD (2026-11-15): the destructor clears the three icon columns only when set (`if (Unknown0FC[i]) Unknown0FC[i] =
// NULL;`: the client's je at +0x6B skips the store), the three strips unconditionally; 0x5437C0 exact.
// IMB (run 2026-12-09): Unknown_B796E4, the seven pointers 0xB796E4 .. 0xB796FC behind Unknown_B796A8: the client's .data
// section of this object is 164 bytes (its literals start at 0xB79720), ours was 136, and its first six literals are the table's
// ("Impossible" 0xB79720 .. "Very Easy" 0xB79758, reversed as inside one initialiser) in front of "Recover All:" 0xB79764.
// IM5 (run 2026-12-11): the object's tail in the client's order (0x546480-0x5468D0). VC6 generates a class template's
// inline members (RefCountPtr's in-class friends Create_NEW / Create_Peek too) grouped by class, in the order the classes
// were instantiated: the client's RefCountPtr<RObjInventoryInterface> group (0x546480, 0x5464B0) comes before
// RefCountPtr<RenderObjClass>'s (0x5464F0) and FontSys's (0x546510), so the class's own header comes first and holds
// its base's header, not sclient.h (whose co.h / ui_avatar_dialog.h instantiate the other two first). Deferred
// template functions come in passes, the template statics' one initialiser 0x546540 at the end of its pass: Update_Render's
// 'Validity' test through Find_Changed (Find reached only through an inline) puts Find<B01394> 0x5465C0 behind it.
