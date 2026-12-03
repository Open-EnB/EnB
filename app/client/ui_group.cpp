// Earth & Beyond client (reconstruction): app\Client\ui_group.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "ui_group.h"
#include "client.h"
#include "..\packets\pkclientchat.h"
#include "..\packets\pkaction.h"
#include "..\audio\soundlib.h"
#include "rendobj.h"
#include "control_keys_manager.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_group.h"				// (after auxdata.h: its Type_Name(int) for kv_pair.h, C2665 without)
#include "..\shared\g_assert.h"
#include "..\..\wwlib\nstrdup.h"
#include "..\packets\pkcta_request.h"
#include "..\packets\pkrequesttarget.h"
#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "ui_power.h"		// UIPowerClass (the members' +0x2C)
#include "..\shared\auth_product.h"


#include "avatar.h"	// AvatarClass: SpaceClientClass 0x74C7B0's avatar, whose Desc.First_Name (+0xF8 + 0xD4 = +0x1CC) 0x595530 shows
// gadget.cpp's gadget and the buttons (gd_uimesh.h's ButtonGadgetClass: 0x675240 / 0x675310)
#include "gadget.h"
#include "gd_uimesh.h"




























#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)

// (the icon gadget, 0x675310 over a render object: gd_uimesh.h's ButtonGadgetClass)






// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)






#include "..\shared\ro_funcs.h"
#include "..\shared\message.h"

// The member rows' bars (0xB7F4B8 / 0xB7F4C4): 0x597310 sorts them above or below the row's 'main'
static const char *Unknown_B7F4B8[] = { "hull_bar0", "shield_bar0", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B7F4C4[] = { "hull_bar1", "shield_bar1", NULL };	// NAME 1: neutral (D10)

// (the button gadget, 0x675240 over a render object and a layer: gd_uimesh.h's ButtonGadgetClass)






// The formation buttons' bones, string ids and font styles (0xB7F4D0, 0xB7F4F4, 0xB7F518; 0x594040)
static const char *Unknown_B7F4D0[] = { "FORMATION_BTN", "target", "disband_icon", "form_up", "leave", "disband", "formation01", "formation02", "formation03" };	// NAME 1: neutral (D10)
static const char *Unknown_B7F4F4[] = { "FORMATION", "GROUP_HELP", "GRP_LEAVE", "FORM", "LEAVE", "BREAK", "SLOT", "PIPE", "BLOCK" };	// NAME 1: neutral (D10)
static const char *Unknown_B7F518[] = { NULL, NULL, NULL, "FORM_UP_TSI03A", "LEAVE_TSI03A", "DISBAND_TSI03A", NULL, NULL, NULL };	// NAME 1: neutral (D10)

// The SignalMap the group events go to: a function-static instance (co.cpp's 0x4F7EF0), not rebuilt

#include "client_object_events.h"

























































// 0x592910

UIGroupUnknownE8Class::UIGroupUnknownE8Class(GroupInterface *owner) :
	Owner(owner)
{
	int *p = &Unknown20;
	p[0] = 0;
	p[1] = 0;
	p[2] = 0;
	Unknown2C = -1;
	Unknown30 = 0;
	for (int i = 0; i < 6; i++) {
		ShipModels[i] = NULL;
	}
	Build_Formation_Model();
}


// 0x5929E0
UIGroupUnknownE8Class::~UIGroupUnknownE8Class()
{
	Unknown_592BB0();
}


// 0x592A80
void UIGroupUnknownE8Class::Update_Highlight()
{
	int index = Unknown2C;
	if (index >= 0 && index < 6 && ShipModels[index] != NULL && Unknown30 > 0.0f) {
		Unknown30 -= (WW3D::Get_Frame_Time()) * 0.001f;
		float fraction = Unknown30 - (int)Unknown30;
		if (Unknown30 < 0.0f) {
			if (Unknown2C == 0) {
				Unknown_496110(ShipModels[index].Peek(), 1.0f, 0.6f, 0.0f);
			} else {
				Unknown_496110(ShipModels[index].Peek(), 1.0f, 1.0f, 1.0f);
			}
			Unknown30 = 0;
			Unknown2C = -1;
			return;
		}
		Unknown_496110(ShipModels[index].Peek(), fraction, 0.0f, 0.0f);
	}
}





// 0x592BB0
void UIGroupUnknownE8Class::Unknown_592BB0()
{
	for (int i = 0; i < 6; i++) {
		if (ShipModels[i]) {
			if (FormationModel) {
				FormationModel->Remove_Sub_Object(ShipModels[i].Peek());
			}
			ShipModels[i] = NULL;
		}
	}
	if (FormationModel) {
		FormationModel->Remove();
		FormationModel = NULL;
	}
	Unknown20 = 0;
	Unknown24 = 0;
	Unknown28 = 0;
	Unknown2C = -1;
	Unknown30 = 0;
}




// 0x592C50
// NOT EXACT: register / frame (residue 3: the client keeps one temporary's slot for all five Create_NEW results and compares group / ChangeState with the zero in ebx; ours gives the loop's its own slot and tests)
void UIGroupUnknownE8Class::Build_Formation_Model()
{
	Unknown_592BB0();
	DeltaContainer *aux = (DeltaContainer *)((Owner->Client)->As_Space_Client())->AuxData;	// NAME 2 builder: holds ((Owner->Client)->As_Space_Client())->AuxData

	if (!aux) {
		FormationModel = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi03a_form0"));
		Unknown_496AE0(FormationModel.Peek(), 1);
		FormationModel->Set_Hidden(1);
		return;
	}
	DeltaGroupContainer *group = Unknown_Find_Set_Field<DeltaGroupContainer>(aux, "GroupInfo");	// NAME 2 builder: the set GroupInfo field (auxdata.h's set find: the find out of line, 0x5927E0, as the client)
	if (group) { int formation = 0;	// NAME 2 builder [formation 2]
		if (group->Formation.Value) {
			const char *name = group->FormationName.String;
			if (!stricmp(name, "Slot Back")) {
				formation = 1;
			} else if (!stricmp(name, "Block")) {
				formation = 2;
			} else if (!stricmp(name, "Pipe")) {
				formation = 3;
			}
		}
		char model[64];	// NAME 3 agree qwen+sonnet
		_snprintf(model, sizeof(model), "tsi03a_form%d", formation);
		FormationModel = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
		Unknown_496AE0(FormationModel.Peek(), 1);
		if (formation) {
			char bone[64];
			int position = group->Position.Value;
			if (position >= 0) {
				ShipModels[position] = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi03a_ShipLrg"));
				Unknown_496AE0(ShipModels[position].Peek(), 0);
				if (position == 0) {
					Unknown_496110(ShipModels[0].Peek(), 1.0f, 0.6f, 0.0f);
				} else {
					Unknown_496110(ShipModels[position].Peek(), 1.0f, 1.0f, 1.0f);
				}
				_snprintf(bone, sizeof(bone), "ship_bone%02d", position);
				FormationModel->Add_Sub_Object_To_Bone(ShipModels[position].Peek(), bone);
			}
			for (int i = 0; i < 5; i++) {
				DeltaGroupMember *member = (DeltaGroupMember *)group->Members.Children[i]; position = member->Position.Value;
				if (position >= 0) {
					ShipModels[position] = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi03a_ShipSml"));
					Unknown_496AE0(ShipModels[position].Peek(), 0);
					if (position == 0) {
						Unknown_496110(ShipModels[0].Peek(), 1.0f, 0.6f, 0.0f);
					} else {
						Unknown_496110(ShipModels[position].Peek(), 1.0f, 1.0f, 1.0f);
					}
					_snprintf(bone, sizeof(bone), "ship_bone%02d", position);
					FormationModel->Add_Sub_Object_To_Bone(ShipModels[position].Peek(), bone);
				}
			}
		}
	}
}











// 0x593180
void UIGroupUnknownE8Class::Highlight_Ship(int index)
{
	if (index >= 0 && index < 6 && ShipModels[index] != NULL) {
		if (Unknown2C >= 0 && ShipModels[Unknown2C] != NULL) {
			if (Unknown2C == 0) {
				Unknown_496110(ShipModels[Unknown2C].Peek(), 1.0f, 0.6f, 0.0f);
			} else {
				Unknown_496110(ShipModels[Unknown2C].Peek(), 1.0f, 1.0f, 1.0f);
			}
		}
		Unknown2C = index;
		Unknown30 = 2.0f;
	}


}



// 0x593200
GroupMemberInfoClass::GroupMemberInfoClass(GroupInterface *owner) :  // NAME 5 thunk A: binary.md 5.11
	Owner(owner),
	Name(""),
	ID(0),
	Unknown18(-1),
	Unknown1C(true),
	Unknown1D(false),
	Unknown20(0),
	Unknown24(0),
	Unknown28(NULL),
	Unknown2C(NULL),
	SymbolButton(NULL),
	InfoButton(NULL),
	TargetButton(NULL),
	Unknown48(NULL),
	HelpButton(NULL)
{
}





// 0x5932E0
// (the members released through the uncalled 0x593790, inlined here as the client's layer: its RefCountPtr operator=(NULL) 0x5988A0 for +0x38 / +0x30 stays a call)
GroupMemberInfoClass::~GroupMemberInfoClass()  // NAME 5 thunk A: binary.md 5.11
{
	bool active = Get_Interface()->Is_Active();
	if (active) {
		Get_Interface()->Deactivate();
	}
	Unknown_593790();














	if (Unknown28) {
		delete Unknown28;
		Unknown28 = NULL;
	}
	Unknown_5934A0();
	if (active) {
		Get_Interface()->Activate();
	}
}




























// 0x5934A0
void GroupMemberInfoClass::Unknown_5934A0()  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	G_ASSERT(Get_Interface()->Is_Partially_Deactivated() || !Get_Interface()->Is_Active());
	if (InfoButton) {
		Get_Interface()->Unknown64.Remove_Gadget(InfoButton);
		GadgetClass::Destroy(InfoButton);
		InfoButton = NULL;
	}
	if (TargetButton) {
		Get_Interface()->Unknown64.Remove_Gadget(TargetButton);
		GadgetClass::Destroy(TargetButton);
		TargetButton = NULL;
	}
	if (Unknown48) {
		Get_Interface()->Unknown64.Remove_Gadget(Unknown48);
		GadgetClass::Destroy(Unknown48);
		Unknown48 = NULL;
	}
	if (HelpButton) {
		Get_Interface()->Unknown64.Remove_Gadget(HelpButton);
		GadgetClass::Destroy(HelpButton);
		HelpButton = NULL;
	}
	if (Unknown34) {
		Unknown34->Remove();
		Unknown34 = NULL;
	}
}

















// 0x5935C0
void GroupMemberInfoClass::Unknown_5935C0()  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	if (Unknown2C) {
		Unknown2C->Unknown_10();
	}
	float elapsed = (WW3D::Get_Frame_Time()) * 0.001f;
	if (Unknown24 > 0.0f) {
		Unknown24 -= elapsed;
		if (Unknown24 < 0.0f) {
			G_ASSERT(Get_Interface()->Is_Active());
			Get_Interface()->Deactivate();
			Clear_Symbol();








			Get_Interface()->Activate();
			if (Unknown28) {
				delete Unknown28;
				Unknown28 = NULL;
			}
			Unknown24 = 0.0f;
			Unknown1D = false;
		}
	}
	if (Unknown20 > 0.0f) {
		Unknown20 -= elapsed;
		if (Unknown20 < 0.0f) {
			Unknown20 = 0.0f;
			Unknown48->IsSelected = false;
			Unknown48->Stop_Flashing();
		}
	}
}







// 0x593750
bool GroupMemberInfoClass::Unknown_593750()  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	ClientClass *client = Get_Interface()->Client;	// NAME 3 agree qwen+sonnet
	ClientObjectClass *object = client->Find_Object(ID);	// NAME 3 agree qwen+sonnet
	if ((Unknown1C && object == NULL) || (!Unknown1C && object != NULL)) { return(true); }
	return(false);
}


// 0x593790
void GroupMemberInfoClass::Unknown_593790()  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	Clear_Symbol();

	if (Unknown2C) { Unknown2C->Unknown_5DCAE0(); delete Unknown2C; Unknown2C = NULL; }
	Unknown30 = NULL;
}


// 0x593830
void GroupMemberInfoClass::Unknown_593830(const RefCountPtr<RenderObjClass> &object)  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	Unknown30 = object;
}

























// 0x5938A0
void GroupMemberInfoClass::Show_Symbol(const char *text, float time, int index)
{
	if (Unknown28 == NULL || strcmp(Unknown28, text) != 0) {
		if (Unknown28) { delete Unknown28; Unknown28 = NULL; }
		Unknown28 = nstrdup(text);
	}
	Clear_Symbol();

	SymbolModel = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown28));
	if (SymbolModel != NULL && Unknown30 != NULL) {
		Unknown_496AE0(SymbolModel.Peek(), 0);
		Unknown30->Add_Sub_Object_To_Bone(SymbolModel.Peek(), "icon");
		if (Unknown1D) {
			SymbolButton = new ButtonGadgetClass(SymbolModel.Peek(), 5, 3);
			Get_Interface()->Unknown64.Unknown_6870E0(SymbolButton, index + 0x17, Get_Interface()->View, 1, 1);
			SymbolButton->Set_Sort_Order(-1);
			GadgetClass::Set_Tooltip(SymbolButton, "UI_GROUP", "CONTEXT");
		}
		Unknown24 = time;
	} else {
		Message_Error("Group Inteface", "", __FILE__, __LINE__, "Invalid Symbol name or missing renderobj");
		Unknown24 = 0;
		Unknown1D = false;
	}
}


// 0x593B50
void GroupMemberInfoClass::Clear_Symbol()
{
	if (SymbolButton) {
		Get_Interface()->Unknown64.Remove_Gadget(SymbolButton);
		GadgetClass::Destroy(SymbolButton);
		SymbolButton = NULL;
	}
	if (SymbolModel) {
		SymbolModel->Remove();
		SymbolModel = NULL;
	}
}

















// 0x593BD0
GroupInterface::GroupInterface(SpaceClientClass *client) :
	Unknown5BB320Class(new UIMeshClass("TSI03A", true), client),
	Members(0),
	Unknown0E8(NULL),
	Unknown0EC(0),
	Unknown0F0(false),
	Unknown0F1(false)
{
	for (int i = 0; i < 9; i++) {
		FormationButtons[i] = NULL;
	}
	Unknown_BE67BC->Load("FA_TSI03A.INI");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}

// 0x593D70
GroupInterface::~GroupInterface()
{
	Deactivate();
	for (int i = 0; i < 9; i++) {
		if (FormationButtons[i]) {
			GadgetClass::Destroy(FormationButtons[i]);
			FormationButtons[i] = NULL;
		}
	}
	SymbolChatUI = NULL;
	for (std::vector<GroupMemberInfoClass *>::iterator it = Members.begin(); it != Members.end(); it++) {  // NAME 2 builder
		delete *it;
	}
	Members.clear();
	Unknown_5954C0();
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("FA_TSI03A.INI");
	delete Unknown0E8;
	Unknown0E8 = NULL;
}





// 0x594040
// (the view through InterfaceClass::Get_View(): the client's registers for 0x6870E0 / 0x5BB4F0's arguments)
void GroupInterface::Unknown_54()
{
	SymbolChatUI = Create_NEW(new UISymbolChatClass(Client->As_Space_Client()));
	SymbolChatUI->Unknown_54();
	SymbolChatUI->Unknown_64B2C0();
	Unknown0E8 = new UIGroupUnknownE8Class(this);
	for (int i = 0; i < 9; i++) {
		RefCountPtr<RenderObjClass> model;	// NAME 3 agree qwen+sonnet
		if (i == 0) {
			model = Unknown0E8->Get_Formation_Model();
			Unknown_496AE0(model.Peek(), 0);
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(model.Peek(), "formation_bone");
		} else {
			model = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B7F4D0[i]));
		}
		if (model != NULL) {
			Unknown_496AE0(model.Peek(), 0);
			FormationButtons[i] = new ButtonGadgetClass(model.Peek(), Layer, 0x55, 3);
			if (Unknown_B7F4F4[i]) {
				GadgetClass::Set_Tooltip(FormationButtons[i], "UI_FORMATION", Unknown_B7F4F4[i]);
			}
			Unknown64.Unknown_6870E0(FormationButtons[i], i + 1, Get_View(), 1, 1);
			Unknown_5BB4F0(FormationButtons[i]);
			if (Unknown_B7F518[i]) {
				FontSys *style = TheFontManager->Get_Style(Unknown_B7F518[i], InterfaceMesh->Peek_Mesh_Object());
				if (style) {
					FormationButtons[i]->Set_Font_Style(style);
				}
			}
		}
		FormationButtons[i]->Enable(false);
		FormationButtons[i]->Unknown_8C(true);
	}
	Unknown0E4 = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("formation_butto"));
	Unknown0E4->Set_Hidden(1);
}

// 0x5944A0
RefCountPtr<RenderObjClass> UIGroupUnknownE8Class::Get_Formation_Model()
{
	return(FormationModel);
}


// 0x5944D0

void GroupInterface::Unknown_60()
{
	Unknown_596770(false);
	Unknown0E8->Update_Highlight();
	Unknown_5966A0();
	Process_Symbol_Chat();
	Unknown_597650();
	if (Unknown0EC > 0.0f) {
		Unknown0EC -= (WW3D::Get_Frame_Time()) * 0.001f;
		if (Unknown0EC < 0.0f) {
			Unknown0EC = 0;
			ButtonGadgetClass **buttons = FormationButtons;
			(*buttons)->IsSelected = false;
			(*buttons)->Stop_Flashing();
			Unknown5BB320Class::Unknown_60();
			return;
		}
		FormationButtons[0]->Start_Flashing(0, NULL);
	}
	Unknown5BB320Class::Unknown_60();
}














#include "target_find.h"	// (0x7C43A0; SClient +0x12A4 derives from it: constructor 0x7C6120)




// 0x5946D0
// Exact (attempts.py 0x5946D0), no goto: each break case (11-15, 41-45, 29-33, 35-39) ends with its own sound + 'if (SymbolChatUI) ..' tail (VC6 merges the four into the one after 35-39, 0x594A72; 11-15's SymbolChatUI temporaries leave eax free for case 17-21), the modifier test wraps the body and the sound, case 47 breaks to the return(true) after the switch (0x5950AE, where every return(true) jump goes); case 23-27 plain (three Members[key - 23] reads); case 11-15 index local k (add edi,-0xb); case 47 single-use ClientClass *c; 0x593180 kept out of line by its own statement shape (Unknown2C and ShipModels[Unknown2C] read at each use, no locals; D302 (d), its two dead Peek()s gone)
bool GroupInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	G_ASSERT(sclient);
	bool modifier = (Unknown_BE5F34 & 0x50) != 0;


	switch (key) {
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:

			{ int k = key - 11; if (Members[k]) {
				TargetFindClass *targeting = (TargetFindClass *)sclient->Targeting;



				FAIL_IF(!targeting) return(false);
				targeting->Select_Group_Member(k);
				Unknown0E8->Highlight_Ship(Members[k]->Unknown18);
			} }
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2); if (SymbolChatUI) { SymbolChatUI->Deactivate(); } break;
		default:
			return(false);
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
			SymbolChatUI->Activate();
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 23:
		case 24:
		case 25:
		case 26:
		case 27:

			{ if (Members[key - 23] && strcmp(Members[key - 23]->Unknown28, "G_TARGET") == 0) {

				Client->Send_Packet(&RequestTargetTargetPacketClass(Client->Get_Avatar_ID(), Members[key - 23]->ID));
			} }
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			if (!SymbolChatUI) return(true);
			SymbolChatUI->Deactivate();
			return(true);


		case 41:
		case 42:
		case 43:
		case 44:
		case 45:
			if (!modifier) {
			if (Members[key - 41]) {

				Client->Send_Packet(&RequestTargetTargetPacketClass(Client->Get_Avatar_ID(), Members[key - 41]->ID));

				if (Members[key - 41] && Members[key - 41]->Unknown48) {
					Members[key - 41]->Unknown48->IsSelected = false;
					Members[key - 41]->Unknown48->Stop_Flashing();
					Members[key - 41]->Unknown20 = 0;
				}
			}
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2); } if (SymbolChatUI) { SymbolChatUI->Deactivate(); } break;
		case 29:
		case 30:
		case 31:
		case 32:
		case 33:
			if (!modifier) {
			if (Members[key - 29]) {

				Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), Members[key - 29]->ID, 12));
			}
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2); } if (SymbolChatUI) { SymbolChatUI->Deactivate(); } break;
		case 35:
		case 36:
		case 37:
		case 38:
		case 39:
			if (!modifier) {

			if (Members[key - 35]) {

				if (Members[key - 35]->Unknown1C) {
					Client->Send_Packet(&ActionPacketClass(Client->Get_Avatar_ID(), 15, Members[key - 35]->ID, 0));
				} else {
					Client->Send_Packet(&Action2PacketClass(Client->Get_Avatar_ID(), 15, Members[key - 35]->Name.c_str(), 0));
				}
			}
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2); } if (SymbolChatUI) { SymbolChatUI->Deactivate(); } break;
		case 1:
			if (modifier) return(true);
			if (!Unknown0F1 && FormationButtons[0]) {
				FormationButtons[0]->IsSelected = false;
				FormationButtons[0]->Stop_Flashing();
				Unknown0EC = 0;
			}
			Update_Formation_Display();
			Set_Formation_Buttons_Visible(!Unknown0F0);
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 2:
			if (!modifier) {

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), -1, 12));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			}	return(true);
		case 3:
			if (!modifier) {
				if (Client->As_Space_Client()->Is_Group_Leader()) {
					View->Get_Unknown34()->Unknown_588A70("GROUP_LEAVE", 0, "Are you sure you want to disband this group?", 0x140, 0, 0);
					return(true);
				}
				View->Get_Unknown34()->Unknown_588A70("GROUP_LEAVE", 0, "Are you sure you want to leave this group?", 0x140, 0, 0);
			}
			return(true);
		case 6:
			if (modifier || !sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 9));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 4:
			if (modifier || sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 7));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 5:
			if (modifier || sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 8));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 7:
			if (modifier || !sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 4));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 9:
			if (modifier || !sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 5));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 8:
			if (modifier || !sclient->Is_Group_Leader()) return(true);
			Set_Formation_Buttons_Visible(false);

			Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 6));
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		case 47:
			if (modifier || !sclient->Is_In_Group() || sclient->Is_Group_Leader()) return(true);
			if (!Unknown_597A60() && Unknown_5979A0()) {
				Set_Formation_Buttons_Visible(false);

				ClientClass *c = Client; Client->Send_Packet(&CTARequestPacketClass(c->Get_Avatar_ID(), 0, 7));	// NAME 2 builder: the client
			} else if (Unknown_597A60()) {

				Set_Formation_Buttons_Visible(false);

				Client->Send_Packet(&CTARequestPacketClass(Client->Get_Avatar_ID(), 0, 8));
			} else return(true);
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			break;
	}
	return(true);
}

























































































// 0x595480
void GroupInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		Unknown5BB320Class::Unknown_7C(view, arg);
		SymbolChatUI->Unknown_7C(view, 0);
	}
}


// 0x5954C0
void GroupInterface::Unknown_5954C0()
{
	char name[32];
	for (int i = 0; i < 5; i++) {
		_snprintf(name, sizeof(name), "NAME%02d_TSI03A", i);
		TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object())->Set_Hidden(1);
	}
}
// 0x595530
// (the view through InterfaceClass::Get_View() at each read: the client's expansion of 0x593790 and its out-of-line calls)
void GroupInterface::Unknown_595530()
{
	Partial_Deactivate();
	Unknown_5954C0();
	int index = 0;
	for (std::vector<GroupMemberInfoClass *>::iterator it = Members.begin(); it != Members.end(); it++) {  // NAME 2 builder
		GroupMemberInfoClass *member = *it;  // NAME 2 builder
		member->Unknown_5934A0();
		member->Unknown34 = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi03a_frame"));
		if (member->Unknown34) {
			char bone[32];
			Unknown_496AE0(member->Unknown34.Peek(), 0);
			_snprintf(bone, sizeof(bone), "group%02d", index);
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(member->Unknown34.Peek(), bone);
			RefCountPtr<RenderObjClass> frame = Create_Get(member->Unknown34->Get_Sub_Object_By_Name("group"));
			member->InfoButton = new ButtonGadgetClass(frame.Peek(), Layer, 5, 3);
			member->InfoButton->Set_Sort_Order(-1);
			Unknown64.Unknown_6870E0(member->InfoButton, index + 11, Get_View(), 1, 1);
			Unknown_5BB4F0(member->InfoButton);
			GadgetClass::Set_Tooltip(member->InfoButton, "UI_GROUP", "INFO");
			if (Unknown0F1) {
				member->InfoButton->Enable(false);
			}
			member->TargetButton = new ButtonGadgetClass(frame.Peek(), Layer, 0x50, 3);
			member->TargetButton->Set_Sort_Order(-1);
			Unknown64.Unknown_6870E0(member->TargetButton, index + 17, Get_View(), 1, 1);
			Unknown_5BB4F0(member->TargetButton);
			if (Unknown0F1) {
				member->TargetButton->Enable(false);
			}
			RefCountPtr<RenderObjClass> target = Create_Get(member->Unknown34->Get_Sub_Object_By_Name("p_intarget01"));
			Unknown_496AE0(target.Peek(), 1);
			member->Unknown48 = new ButtonGadgetClass(target.Peek(), Layer, 0x55, 3);
			member->Unknown48->Set_Sort_Order(-1);
			GadgetClass::Set_Tooltip(member->Unknown48, "UI_FORMATION", "ASSIST");
			Unknown64.Unknown_6870E0(member->Unknown48, index + 41, Get_View(), 1, 1);
			Unknown_5BB4F0(member->Unknown48);
			if (Unknown0F1) {
				member->Unknown48->Enable(false);
			}
			target = Create_Get(member->Unknown34->Get_Sub_Object_By_Name("p_outtarget01"));
			Unknown_496AE0(target.Peek(), 1);
			member->HelpButton = new ButtonGadgetClass(target.Peek(), Layer, 0x55, 3);
			member->HelpButton->Set_Sort_Order(-1);
			GadgetClass::Set_Tooltip(member->HelpButton, "UI_FORMATION", "HELP");
			Unknown64.Unknown_6870E0(member->HelpButton, index + 29, Get_View(), 1, 1);
			Unknown_5BB4F0(member->HelpButton);
			if (Unknown0F1) {
				member->HelpButton->Enable(false);
			}
			target = Create_Get(member->Unknown34->Get_Sub_Object_By_Name("p_boot01"));
			Unknown_496AE0(target.Peek(), 1);
			member->BootButton = new ButtonGadgetClass(target.Peek(), Layer, 0x55, 3);
			member->BootButton->Set_Sort_Order(-1);
			Unknown64.Unknown_6870E0(member->BootButton, index + 35, Get_View(), 1, 1);
			Unknown_5BB4F0(member->BootButton);
			if (Client->As_Space_Client()->Is_Group_Leader()) {
				GadgetClass::Set_Tooltip(member->BootButton, "UI_FORMATION", "BOOT");
			} else {
				member->BootButton->Unknown_8C(true);
				member->BootButton->Enable(false);
			}
			member->Unknown_593790();
			member->Unknown_593830(member->Unknown34);
			member->Unknown2C = new UIPowerClass(member->Unknown34.Peek(), &Layer, (CockpitInterface *)this, -1);
			ClientObjectClass *object = Client->Find_Object(member->ID);	// NAME 3 agree qwen+sonnet
			if (object) {
				member->Unknown2C->Unknown_08(object);
				Unknown_597310(member->Unknown34, false);
				member->Unknown1C = true;
			} else {
				member->Unknown2C->Unknown_5DC390();
				Unknown_597310(member->Unknown34, true);
				member->Unknown1C = false;
			}
			if (member->Unknown28 && member->Unknown24 != 0.0f) {
				member->Show_Symbol(member->Unknown28, member->Unknown24, index);
				if (member->SymbolButton) {
					member->SymbolButton->Unknown_28(&Layer);
					Unknown_5BB4F0(member->SymbolButton);
				}
			}
			char name[32];
			_snprintf(name, sizeof(name), "NAME%02d_TSI03A", index);
			FontSys *text = TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object());
			RefCountPtr<AvatarClass> avatar = Create_NEW(Client->As_Space_Client()->Unknown_74C7B0(member->ID));	// NAME 2 builder: the group member's avatar
			if (avatar) {
				text->Change_Text(avatar->Desc.First_Name, 0);
			} else {
				text->Change_Text(member->Name.c_str(), 0);
			}
			text->Set_Hidden(0);
			text->Set_Sort_Level(Get_Main_Sort_Level(member->Unknown34) - 1);
			index++;
		}
	}
	SoundLibrary::Play_2D_Sound("SR_ziprollover02.wav", 2);
	Unknown_84();
}
// 0x596040
int GroupInterface::Unknown_596040(int id)
{
	for (unsigned int i = 0; i < Members.size(); i++) {
		if (Members[i]->ID == id) {
			return(i);
		}
	}
	return(-1);
}




// 0x596090
std::vector<GroupMemberInfoClass *>::iterator GroupInterface::Get_Member(const std::string &name)  // NAME 2 builder [name 2]
{
	std::vector<GroupMemberInfoClass *>::iterator it;  // NAME 2 builder
	for (it = Members.begin(); it != Members.end(); it++) {
		if ((*it)->Name == name) {
			break;
		}
	}
	return(it);
}
















// 0x596130
void GroupInterface::Add_Member(const std::string &name, int id, int position)
{
	GroupMemberInfoClass *member;  // NAME 2 builder
	FAIL_IF(Get_Member(name) != Members.end()) return;


	FAIL_IF(Members.size() >= MAX_VISIBLE_GROUP_MEMBERS) return;
	if (Members.size() == 0) {
		Unknown_597BF0();
	}
	member = new GroupMemberInfoClass(this);
	member->Name = name;
	member->ID = id;
	member->Unknown18 = position;
	Members.push_back(member);
	Unknown_597820(id);
}






// 0x596390
void GroupInterface::Remove_Member(const std::string &name)
{
	Remove_Member(Get_Member(name));
}





// 0x596560
std::vector<GroupMemberInfoClass *>::iterator GroupInterface::Remove_Member(const std::vector<GroupMemberInfoClass *>::iterator &it)
{
	FAIL_IF(it == Members.end()) return(it);
	int id = (*it)->ID;	// NAME 3 agree qwen+sonnet
	delete *it;
	std::vector<GroupMemberInfoClass *>::iterator next = Members.erase(it);  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
	Unknown_597820(id);
	if (Members.size() == 0) {
		Unknown_597D10();
	}
	return(next);
}


// 0x5966A0
void GroupInterface::Unknown_5966A0()
{
	int changed = false;
	std::vector<GroupMemberInfoClass *>::iterator it;  // NAME 2 builder
	for (it = Members.begin(); it != Members.end() && !changed; it++) {
		changed = (*it)->Unknown_593750();
	}
	if (changed) {
		Unknown_595530();
	}
	for (it = Members.begin(); it != Members.end(); it++) {
		(*it)->Unknown_5935C0();
	}
}





























template<class C> inline C *Unknown_Find_Aux_Field(DeltaContainer *const &root, const char *name) { AuxDataName n(name); DeltaContainer *r = root; return(Unknown_Find_Field<C>(r, n)); } template<class C> inline C *Find_Aux(DeltaContainer *const &root, const char *name) { return(Unknown_Find_Aux_Field<C>(root, name)); } static inline DeltaGroupMember *Get_Group_Member(DeltaGroupContainer *g, int i) { return((DeltaGroupMember *)g->Members.Children[i]); }	// device (D302): inline-helper x2, holds 0x596770 0x598920 (Unknown_Find_Aux_Field, Find_Aux; Get_Group_Member is the client's shape at six sites)	// NAME 3 agree qwen+sonnet [root 2, name 2, n 1, r 1, Find_Aux 2, Get_Group_Member 2, g 1, i 1, root 2, name 2]; was Unknown_Find_Aux: neutral (D10): auxdata.h's find through two inline layers (ui_manu.cpp's form): out of line as the client in both branches; Get_Group_Member: the group's i-th member through one inline layer (0x596770's second loop: the client's inline cut, no dead read)
// 0x596770
// exact (W9b): both loops read the group's i-th member through Get_Group_Member (the first loop's compare and the second loop's head are the client's) and the count as a const local (BD1; it replaced a discarded sum) gives the two std::string temporaries the client's inline cut (night 2026-11-28 lever: dead spenders + growers, 0x44C900); attempts.py show 0x596770
void GroupInterface::Unknown_596770(bool arg)
{
	ClientClass *client = Client;	// NAME 3 agree qwen+sonnet
	FAIL_IF(!client) return;
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return;
	DeltaContainer *aux = (DeltaContainer *)sclient->AuxData;	// NAME 2 builder: the space client's AuxData, the player root

	FAIL_IF(!aux) return;
	DeltaGroupContainer *group;  // NAME 2 builder
	if (arg) {
		DeltaGroupContainer *t = Find_Aux<DeltaGroupContainer>(aux, "GroupInfo");  // NAME 1 neutral: the field the aux lookup found (named by its type)
		group = (t && t->Is_Valid()) ? t : NULL;
	} else {
		DeltaGroupContainer *t = Find_Aux<DeltaGroupContainer>(aux, "GroupInfo");  // NAME 1 neutral: the field the aux lookup found (named by its type)
		group = (t && t->Is_Changed()) ? t : NULL;
	}
	if (group) {
		int old_count = Members.size();
		std::vector<GroupMemberInfoClass *>::iterator it = Members.begin();  // NAME 2 builder
		while (it != Members.end()) {
			bool found = false;
			for (int i = 0; i < 5; i++) {
				if ((*it)->Name == Get_Group_Member(group, i)->Name.String) {
					found = true;
					break;
				}
			}
			if (!found) {
				it = Remove_Member(it);
			} else {
				it++;
			}
		}
		for (int i = 0; i < 5; i++) {
			int id = Get_Group_Member(group, i)->GameID.Value;	// NAME 3 agree qwen+sonnet
			const char *name = Get_Group_Member(group, i)->Name.String;
			int position = Get_Group_Member(group, i)->Position.Value;
			int formation = Get_Group_Member(group, i)->Formation.Value;
			if (!name || !*name) break;
			if (!position && formation) {
				Unknown_597B70(true);
			}
			it = Get_Member(name);
			if (it == Members.end()) {
				Add_Member(name, id, position);
			} else {
				(*it)->ID = id;
			}
		}
		const int count = Members.size();	// NAME 2 builder: the member count after the update (old_count before it)
		if (old_count != count) {
			if (count == MAX_VISIBLE_GROUP_MEMBERS) {
				SoundLibrary::Play_2D_Sound("Group_Max", 2);
			} else if (count == 0) {
				SoundLibrary::Play_2D_Sound("Group_Empty", 2);
			} else if (old_count > count) {
				SoundLibrary::Play_2D_Sound("Group_Decrease", 2);
			} else {
				SoundLibrary::Play_2D_Sound("Group_Increase", 2);
			}
		}
		Unknown_595530();
		if (count > 0) {
			Update_Formation_Display();
		}
	}
}


































// 0x596DB0
void GroupInterface::Process_Symbol_Chat()
{
	if (SymbolChatUI->Active) {
		char text[32];
		bool leader = false;
		if (SymbolChatUI->Get_Selected_Symbol(text, &leader)) {
			Unknown_596E20(text, leader);
			SymbolChatUI->Deactivate();
		}
	}
}










// 0x596E20

void GroupInterface::Unknown_596E20(const char *text, bool leader)
{
	if (!Unknown0F1) {
		ClientObjectClass *avatar = Client->Get_Avatar();	// NAME 2 builder: holds Client->Get_Avatar()
		FAIL_IF(!avatar) return;
		AuxDataName owner("Owner");	// NAME 2 builder: the Owner field's name
		DeltaString *d_name = Unknown_Find_Set_Field<DeltaString>((DeltaContainer *)avatar->AuxData, owner);	// NAME 2 builder: the set Owner field
		FAIL_IF(!d_name) return;
		const char *name = d_name->String;
		const char *space = strchr(name, ' ');
		if (space) {
			name = space + 1;
		}
		char message[128];
		_snprintf(message, sizeof(message), "<S>%d%s`%s", leader ? 1 : 0, name, text);
		int id = Client->AvatarID;	// NAME 3 agree qwen+sonnet
		Client->Send_Packet(&ClientChatPacketClass(id, message, 1, NULL));
	}
}

















// 0x597000
void GroupInterface::Unknown_597000(bool on)
{
	for (std::vector<GroupMemberInfoClass *>::iterator it = Members.begin(); it != Members.end(); it++) {  // NAME 2 builder
		GroupMemberInfoClass *member = *it;  // NAME 2 builder
		member->InfoButton->Enable(on);
		member->TargetButton->Enable(on);
		member->Unknown48->Enable(on);
		member->HelpButton->Enable(on);
	}
}

// 0x597080
void GroupInterface::Unknown_597080(const char *text, const char *name, int index)
{
	if (text && name && index >= 0) {
		int i = 0;
		for (std::vector<GroupMemberInfoClass *>::iterator it = Members.begin(); it != Members.end(); it++, i++) {  // NAME 2 builder
			GroupMemberInfoClass *member = *it;  // NAME 2 builder
			if (name == member->Name) {	// (name on the left: the client loads it first with any headers; the other way round the order follows the symbol count)
				InterfaceClass::Deactivate();
				member->Unknown1D = (index != 0);
				member->Show_Symbol(text, 5.0f, i);
				if (member->SymbolButton) {
					member->SymbolButton->Unknown_28(&Layer);
					Unknown_5BB4F0(member->SymbolButton);
				}
				InterfaceClass::Activate();
				SoundLibrary::Play_2D_Sound("symbol_chat_1.wav", 2);
				return;
			}
		}
	}
}



// 0x597200
int GroupInterface::Get_Main_Sort_Level(RefCountPtr<RenderObjClass> model)
{
	if (model == NULL) {
		return(0);
	}
	int level = 0;
	RefCountPtr<RenderObjClass> main = Create_Get(model->Get_Sub_Object_By_Name("main"));
	if (main != NULL) {
		level = main->Get_Sort_Level();
	}
	return(level);
}


// 0x597310

void GroupInterface::Unknown_597310(RefCountPtr<RenderObjClass> model, bool raise)
{
	if (model == NULL) {
		return;
	}
	int level = Get_Main_Sort_Level(model);
	RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name("main"));
	int i;
	for (i = 0; Unknown_B7F4B8[i]; i++) {
		sub = Create_Get(model->Get_Sub_Object_By_Name(Unknown_B7F4B8[i]));
		if (sub != NULL) {
			if (raise) {
				sub->Set_Sort_Level(level + 2);
			} else {
				sub->Set_Sort_Level(level - 2);
			}
		}
	}
	for (i = 0; Unknown_B7F4C4[i]; i++) {
		sub = Create_Get(model->Get_Sub_Object_By_Name(Unknown_B7F4C4[i]));
		if (sub != NULL) {
			if (raise) {
				sub->Set_Sort_Level(level + 1);
			} else {
				sub->Set_Sort_Level(level - 1);
			}
		}
	}
}












// 0x5975D0
void GroupInterface::Unknown_5975D0()
{
	if (Client->As_Space_Client()->Is_Group_Leader()) {
		View->Unknown34->Unknown_588A70("GROUP_LEAVE", 0, "Are you sure you want to disband this group?", 320, 0, 0);
	} else {
		View->Unknown34->Unknown_588A70("GROUP_LEAVE", 0, "Are you sure you want to leave this group?", 320, 0, 0);
	}
}




// 0x597650
// (the view through InterfaceClass::Get_View() at each read: the client's Active test in cl and the pointer read again)
void GroupInterface::Unknown_597650()
{
	if (!Get_View()->Get_Unknown34()->Is_Active()) return;
	int button = Get_View()->Get_Unknown34()->Unknown_5890B0("GROUP_INVITE");
	if (button) {
		if (button == 1) {
			Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 11, Client->AvatarID, 0));
		} else if (button == 2) {
			Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 12, Client->AvatarID, 0));
		}
		Get_View()->Unknown34->Deactivate();
	}
	button = Get_View()->Get_Unknown34()->Unknown_5890B0("GROUP_LEAVE");
	if (button) {
		if (button == 1) {
			if (Client->As_Space_Client()->Is_Group_Leader()) {
				Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 13, Client->AvatarID, 0));
			} else {
				Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 14, Client->AvatarID, 0));
			}
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
		}
		Get_View()->Unknown34->Deactivate();
	}
}















// 0x597820
void GroupInterface::Unknown_597820(unsigned int id)
{
	Emit_Group_Event(id, true);
}

// 0x5978A0
void GroupInterface::Unknown_5978A0(unsigned int id)
{
	Emit_Group_Event(id, true);
}









// 0x597920
void GroupInterface::Emit_Group_Event(unsigned int id, bool value)
{
	ClientClass *client = Client;	// NAME 3 agree qwen+sonnet
	FAIL_IF(!client) return;
	ClientObjectClass *object = client->Find_Object(id);	// NAME 3 agree qwen+sonnet
	if (!object) return;
	ClientGroupEvent event(value);
	Unknown_4F7EF0().emit(object, event);
}






// 0x5979A0
bool GroupInterface::Unknown_5979A0()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	DeltaContainer *aux = (DeltaContainer *)sclient->AuxData;	// NAME 2 builder: the space client's AuxData, the player root
	if (aux) {
		DeltaGroupContainer *group = Unknown_Find_Set_Field<DeltaGroupContainer>(aux, "GroupInfo");	// NAME 2 builder: the set GroupInfo field
		if (group) {
			if (stricmp(group->FormationName.String, "")) return(true); else return(false);
		}
	}
	return(false);
}





// 0x597A60
bool GroupInterface::Unknown_597A60()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	DeltaContainer *aux = (DeltaContainer *)sclient->AuxData;	// NAME 2 builder: the space client's AuxData, the player root
	if (aux) {
		DeltaGroupContainer *group = Unknown_Find_Set_Field<DeltaGroupContainer>(aux, "GroupInfo");	// NAME 2 builder: the set GroupInfo field
		if (group) {
			if (group->Formation.Value) return(true); else return(false);
		}
	}
	return(false);
}











// 0x597B00
bool GroupInterface::Is_Group_Leader()
{
	ClientClass *client = Client;	// NAME 3 agree qwen+sonnet
	FAIL_IF(!client) return(false);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(false);
	return(sclient->Is_Group_Leader());
}



// 0x597B70
void GroupInterface::Unknown_597B70(bool value)
{
	ClientClass *client = Client;	// NAME 3 agree qwen+sonnet
	FAIL_IF(!client) return;
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return;
	sclient->Unknown13C0 = value;
}









// 0x597BF0
void GroupInterface::Unknown_597BF0()
{
	Unknown0E4->Set_Hidden(0);
	Update_Formation_Display();
	for (int i = 1; i <= 3; i++) {
		if (Unknown0F1) {
			if (i == 3) {
				FormationButtons[2]->Enable(true);
			} else {
				FormationButtons[i - 1]->Enable(false);
			}
		} else {
			FormationButtons[i - 1]->Enable(true);
		}
		FormationButtons[i - 1]->Unknown_8C(false);
	}
	if (FormationButtons[2] && Client->As_Space_Client()->Is_Group_Leader()) {
		GadgetClass::Set_Tooltip(FormationButtons[2], "UI_FORMATION", "GRP_DISBAND");
		Set_Formation_Buttons_Visible(0);
		return;
	}
	GadgetClass::Set_Tooltip(FormationButtons[2], "UI_FORMATION", "GRP_LEAVE");
	Set_Formation_Buttons_Visible(0);
}






// 0x597D10
void GroupInterface::Unknown_597D10()
{
	FAIL_IF(!SymbolChatUI) return;
	if (SymbolChatUI->Active) {
		SymbolChatUI->Deactivate();
	}
	Update_Formation_Display();
	for (int i = 0; i < 3; i++) {
		FormationButtons[i]->Enable(false);
		FormationButtons[i]->Unknown_8C(true);
	}
	if (FormationButtons[0]) {
		FormationButtons[0]->IsSelected = false;
		FormationButtons[0]->Stop_Flashing();
	}
	Unknown0EC = 0;
	Unknown0E4->Set_Hidden(1);
	Set_Formation_Buttons_Visible(0);
	Unknown_597B70(false);
}






// 0x597E40's GroupInfo lookups: auxdata.h's find, NULL unless set (+0x70); the dead Children.size() reads (6 / 4 / 3, D272) spend the
// inline budget so A's two sites call the find out of line (0x5927E0) and B / C's sites rtti.h's cast (0x598D80) as the client
template<class C> inline C *Unknown_Group_FieldA(DeltaContainer *root, const AuxDataName &name) { root->Children.size(); root->Children.size(); root->Children.size(); root->Children.size(); root->Children.size(); root->Children.size(); C *t = Unknown_Find_Field<C>(root, name); return((t && t->Is_Valid()) ? t : NULL); }	// device (D302): inline-helper + dead-read x6, holds 0x597E40  // NAME 1 neutral [root 2, name 2, t 1]: neutral (D10)
template<class C> inline C *Unknown_Group_FieldB(DeltaContainer *root, const AuxDataName &name) { root->Children.size(); root->Children.size(); root->Children.size(); root->Children.size(); C *t = Unknown_Find_Field<C>(root, name); return((t && t->Is_Valid()) ? t : NULL); }	// device (D302): inline-helper + dead-read x4, holds 0x597E40  // NAME 1 neutral [root 2, name 2, t 1]: neutral (D10)
template<class C> inline C *Unknown_Group_FieldC(DeltaContainer *root, const AuxDataName &name) { root->Children.size(); root->Children.size(); root->Children.size(); C *t = Unknown_Find_Field<C>(root, name); return((t && t->Is_Valid()) ? t : NULL); }	// device (D302): inline-helper + dead-read x3, holds 0x597E40  // NAME 1 neutral [root 2, name 2, t 1]: neutral (D10)





// 0x597E40

void GroupInterface::Set_Formation_Buttons_Visible(bool value)
{
	ClientClass *client = Client;	// NAME 3 agree qwen+sonnet
	FAIL_IF(!client) return;
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return;
	if (Unknown0F1) {
		value = false;
	}
	Unknown0F0 = value;
	for (int i = 3; i < 9; i++) {
		FormationButtons[i]->Enable(Unknown0F0);
		FormationButtons[i]->Unknown_8C(!Unknown0F0);
	}
	if (!value) return;
	if (sclient->Is_Group_Leader()) {
		FormationButtons[3]->Enable(false);
		FormationButtons[4]->Enable(false);
		DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;	// NAME 2 builder: the space client's AuxData
		if (aux) {
			DeltaGroupContainer *group = Unknown_Group_FieldA<DeltaGroupContainer>(aux, "GroupInfo");  // NAME 2 builder
			if (group && group->Formation.Value) return;
		}
		FormationButtons[5]->Enable(false);
		return;
	}
	FormationButtons[5]->Enable(false);
	FormationButtons[6]->Enable(false);
	FormationButtons[8]->Enable(false);
	FormationButtons[7]->Enable(false);
	DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;	// NAME 2 builder: the space client's AuxData
	DeltaGroupContainer *group;  // NAME 2 builder
	if (!aux || !(group = Unknown_Group_FieldA<DeltaGroupContainer>(aux, "GroupInfo")) || !group->Formation.Value) {
		FormationButtons[4]->Enable(false);
	}
	aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	if (aux) {
		DeltaGroupContainer *info = Unknown_Group_FieldB<DeltaGroupContainer>(aux, "GroupInfo");  // NAME 2 builder
		if (info && info->Formation.Value) goto set;
	}
	aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	if (aux) {
		DeltaGroupContainer *named = Unknown_Group_FieldC<DeltaGroupContainer>(aux, "GroupInfo");  // NAME 2 builder
		if (named) {
			const char *formation = named->FormationName.String;
			if (stricmp(formation, "")) return;
		}
	}
set:
	FormationButtons[3]->Enable(false);
}



// 0x5981B0
void GroupInterface::Unknown_5981B0()
{
	if (!Unknown0F1) {
		if (FormationButtons[0]) {
			FormationButtons[0]->IsSelected = false;
			FormationButtons[0]->Stop_Flashing();
		}
		Unknown0EC = 0;
		Set_Formation_Buttons_Visible(0);
	}
}

// 0x598200
void GroupInterface::Unknown_598200(bool on)
{
	if (!Unknown0F1) {
		if (FormationButtons[0]) {
			FormationButtons[0]->IsSelected = on;
			if (on) {
				FormationButtons[0]->Start_Flashing(0, NULL);
				Unknown0EC = 15.0f;
			} else {
				FormationButtons[0]->Stop_Flashing();
				Unknown0EC = 0;
				return;
			}
		}
		if (on) {
			Set_Formation_Buttons_Visible(0);
		}
	}
}


// 0x5982A0
void GroupInterface::Unknown_5982A0(int avatar_id)
{
	if (!Unknown0F1) {
		int index = Unknown_596040(avatar_id);
		if (index != -1) {
			if (index < (int)Members.size()) {
				GroupMemberInfoClass *member = Members[index];  // NAME 2 builder
				if (member && member->Unknown48) {
					member->Unknown48->IsSelected = true;
					member->Unknown48->Start_Flashing(0, NULL);
					member->Unknown20 = 15.0f;
				}
			}
		}
	}
}



// 0x598370
// (its lookup through auxdata.h's Unknown_Find_Set_Field: rtti.h's cast 0x598D80 out of line, as the client's; D302 (d): the wrapper with one dead size() read it had held nothing)
void GroupInterface::Update_Formation_Display()
{
	if (!Unknown0F1) {
		if (FormationButtons[0]) {
			FormationButtons[0]->Set_Render_Obj(NULL);
			InterfaceMesh->Peek_Object()->Remove_Sub_Objects_From_Bone("formation_bone");
			Unknown0E8->Build_Formation_Model();
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(Unknown0E8->Get_Formation_Model().Peek(), "formation_bone");
			FormationButtons[0]->Set_Render_Obj(Unknown0E8->Get_Formation_Model().Peek());
		}
		SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
		DeltaContainer *aux = (DeltaContainer *)sclient->AuxData;	// NAME 2 builder: the space client's AuxData, the player root
		if (aux) {
			DeltaGroupContainer *group = Unknown_Find_Set_Field<DeltaGroupContainer>(aux, "GroupInfo");	// NAME 2 builder: the GroupInfo field (set)
			if (group) {
				for (unsigned int i = 0; i < Members.size(); i++) {
					Members[i]->Unknown18 = ((DeltaGroupMember *)group->Members.Children[i])->Position.Value;
				}
			}
		}
	}
}




// 0x5985A0
void GroupInterface::Add_Keys(ControlKeysManager *manager)
{
	FAIL_IF(!manager) return;
	if (!Unknown0F1) {
		manager->Add_Keys_To_List(&KeyList, std::string("Formation"), (void *)47, 0);
	}
}



// 0x598720
void GroupInterface::Remove_Control_Keys(ControlKeysManager *manager)
{
	FAIL_IF(!manager) return;
	if (!Unknown0F1) {
		manager->Remove_Keys_From_List(&KeyList, std::string("Formation"), 0);
	}
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_group.cpp (its __FILE__)
**
**	The group window (ui_group.h's GroupInterface, the main view's +0x1D8): the group's members (GroupMemberInfoClass,
**	one 0x54-byte object each, in Members), nine formation buttons, the symbol chat interface (+0xAC, FAIL_IF
**	'!SymbolChatUI') and the NAMEnn_TSI03A texts of FA_TSI03A.INI over the TSI03A mesh. The client's window runs
**	0x593180-0x598A60 (claims #27 / #28); the base under it (constructor 0x5BB320) has no file name yet.
**
**	Rebuilt (UG1, 2026-10-30), the asserts on the client's lines (D25), the functions without asserts between
**	their neighbours' lines in the client's order:
**	  the +0xE8 object (0x34 bytes; its strings 'tsi03a_form%d', 'ship_bone%02d' lie just before this file's
**	  in .rdata, so it is placed here pending evidence, D137): constructor 0x592910 (not exact), destructor
**	  0x5929E0, 0x592A80, 0x592BB0, 0x592C50 (the formation model and its ships; not exact), 0x593180;
**	  the member class: constructor 0x593200, destructor 0x5932E0 (not exact), 0x5934A0 (line 403), 0x5935C0
**	  (456), 0x593750, 0x593790, 0x593830, 0x5938A0 (563);
**	  the window: constructor 0x593BD0, destructor 0x593D70 (scalar deleting 0x593D40), slot +0x54 0x594040
**	  (not exact), the +0xE8 object's 0x5944A0, slot +0x60 0x5944D0 (not exact), slot +0x68 0x5946D0 (735, 751; the buttons' and keys' switch), slot +0x7C 0x595480, 0x5954C0, the member rows 0x595530 (not exact),
**	  0x596040, Get_Member 0x596090,
**	  Add_Member 0x596130 (1165, 1168), Remove_Member 0x596390 / 0x596560 (1198), 0x5966A0,
**	  0x596770 (1260-1266; not exact), 0x596DB0, 0x596E20 (1388, 1391; not exact), 0x597000, 0x597080, 0x597200, 0x597310 (not exact),
**	  0x5975D0, 0x597650 (not exact), the ClientGroupEvent emitters 0x597820 / 0x5978A0 / 0x597920 (1594),
**	  the GroupInfo tests 0x5979A0 / 0x597A60, 0x597B00 (1652, 1655), 0x597B70 (1665, 1668),
**	  0x597BF0, 0x597D10 (1714), 0x597E40 (1753, 1756; not exact, D130), 0x5981B0, 0x598200, 0x5982A0, 0x598370 (its find through auxdata.h's Unknown_Find_Set_Field), the control keys
**	  0x5985A0 (1891) / 0x598720 (1902).
**	All of the window's functions are written; 0x5927E0 is auxdata.h's find out of line (a COMDAT
**	this file's 0x592C50, 0x596770 and 0x597E40 call, and the object before it, 0x591C30).
**
**	Forms: the constructor zeroes the nine buttons with a loop (VC6 makes it the rep stosd; memset puts the lea
**	after the count); the members are initialised in the list, Members with a count of 0 (the new(0)); 0x597B00
**	ends in a jump to SpaceClientClass::Is_Group_Leader (Ghidra shows the callee's body inline); 0x5979A0 / 0x597A60 test
**	the aux root through a named local before the AuxDataName and return '? true : false' (setne); 0x598200 tests
**	on before off and reads +0xC0 again for the 0x6603A0 call; Get_Member reads Members.end() in the loop (the
**	cached form leaves Add_Member's expansion further off); 0x597BF0 writes the disabled case first with its
**	i == 3 branch on Unknown0C0[2]; 0x5938A0 tests 'Unknown28 == NULL || strcmp' so the inner null test stays.
**	intrface.h's slots +0x70 / +0x74 take control_keys_manager.h's ControlKeysManager (the client's RTTI;
**	intrface.h's stand-in ControlKeysManagerClass and its casts went on 2026-11-03).
**	0x597E40: exact with 6 / 4 / 3 dead Children.size() reads in its three lookup wrappers (13; 92a34cb8's form, back
**	under D272, which lifted D130's cap of 6): A's two sites call the find 0x5927E0 out of line, B / C's the cast 0x598D80;
**	the stricmp's string through a named local; its argument is a bool (stored in +0xF0 by byte).
*/
