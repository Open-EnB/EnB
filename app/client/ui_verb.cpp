// Earth & Beyond client (reconstruction): app\client\ui_verb.cpp, the verb window. Notes at the end of the file.
#include <stdio.h>
#include <algorithm>
#include <set>
#include <vector>
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "rendobj.h"
#include "gadget.h"
#include "assetmgr.h"
#include "gd_uimesh.h"
#include "..\common\unknown_verb.h"
#include "..\packets\pkaction.h"
#include "..\packets\pkmove.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "verbmanager.h"
#include "ui_verb.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"

#include "camera_manager.h"







inline VerbEnum Verb_Type(VerbEnum verb) { return((VerbEnum)(verb & 0xFFFF0000)); }		// NAME 5: the client's assert

// The test std::find_if takes (0x659F80)
struct UIVerbButtonMatchStruct	// NAME 3 agree qwen+sonnet: neutral (D10)
{
	UIVerbButtonMatchStruct(VerbEnum type) : Type(type) {}		// NAME 2 [type]: Verb_Type's
	bool operator () (UIVerbButtonClass *vb) { return(Verb_Type(vb->Get_Verb()) == Type); }
	VerbEnum Type;												// NAME 2: what it holds
};



















































VerbInterface::VerbInterface(UIViewClass *view, const LayerClass &layer, UIMeshClass *mesh, int arg) :
	InterfaceMemberClass(view, layer.Scene),
	Mesh(mesh),
	UnknownA0(arg),
	Layer(layer),
	VerbMangerPtr(NULL),
	ButtonCount(0)
{
	VerbMangerPtr = ((SpaceClientClass *)((UIClientViewClass *)view)->Client->As_Space_Client())->VerbManager;







	G_ASSERT(VerbMangerPtr);
}


VerbInterface::~VerbInterface() { Set_Client_Object(NULL); }


void VerbInterface::One_Time() { Initialize(); }


void VerbInterface::Activate()
{
	if (!Is_Active()) {
		InterfaceMemberClass::Activate();
	}
}


void VerbInterface::Deactivate()
{
	if (Is_Active()) {
		InterfaceMemberClass::Deactivate();
	}
}


void VerbInterface::Update_Render() {}


bool VerbInterface::Process_Input(int event)
{
	SpaceClientClass *client = (SpaceClientClass *)View->Unknown_20()->Get_Client()->As_Space_Client();	// NAME 2 builder: what it holds
	MainViewClass *main_view = (MainViewClass *)View->As_Main_View();
	UIVerbButtonClass *vb = Find_Button((VerbEnum)event);









	G_ASSERT(vb);
	if (vb == NULL) {
		return(false);
	}
	VerbEnum verb = vb->Get_Verb();

	G_ASSERT(Verb_Type(verb) == (VerbEnum) event);
	if ((verb & 0xFFFF) == 0) {
		switch (event) {
			case VERB_SCAN:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x1E, client->Get_Avatar_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_LAND:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x1D, Get_Object()->Get_Game_ID(), 0));
				client->CameraManager->Unknown_79B2B0(8);
				client->LandTargetID = Get_Object()->Get_Game_ID();
				SoundLibrary::Play_2D_Sound("Landing_Init", 2);
				client->Get_Ship()->Unknown_6FC950(true);
				client->Get_Ship()->Stop_Warp_Effects();
				break;
			case VERB_LOOT:
				main_view->Cpit->Unknown_581E60();
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_GROUP:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 10, Get_Object()->Get_Game_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_MESSAGE:
				client->Unknown_744E70(false);
				SoundLibrary::Play_2D_Sound("message_1.wav", 2);
				break;
			case VERB_TRADE:
				if (client->Get_Avatar_ID() == Get_Object()->Get_Game_ID()) {
					client->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Cannot trade with yourself.", 0);
					SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				} else if (!client->Is_In_Space() && client->MainView != NULL && client->MainView->Unknown1E4 != NULL && !client->MainView->Unknown1E4->Is_Active()) {
					client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x14, Get_Object()->Get_Game_ID(), 0));
					SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				}
				break;
			case VERB_TRACTOR:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 1, client->Get_Avatar_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_DOCK:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x1C, Get_Object()->Get_Game_ID(), 0));
				client->Get_Ship()->Stop_Warp_Effects();
				break;
			case VERB_PROSPECT:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x11, Get_Object()->Get_Game_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_GATE:
				{
					bool on = !client->CameraManager->Is_State_Allowed(3);
					client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x12, Get_Object()->Get_Game_ID(), on));
				}
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				client->Get_Ship()->Stop_Warp_Effects();
				break;
			case VERB_REGISTER:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x19, Get_Object()->Get_Game_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_JUMPSTART:
				client->Send_Packet(&ActionPacketClass(client->Get_Avatar_ID(), 0x1A, Get_Object()->Get_Game_ID(), 0));
				SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				break;
			case VERB_FOLLOW:
				if (Get_Object() != NULL && Get_Object()->Get_Game_ID() == client->Get_Avatar_ID()) {
					client->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Cannot autofollow self.", 0);
				} else {
					client->Send_Packet(&MovementPacketClass(client->Get_Avatar_ID(), MOVE_TYPE_AUTOFOLLOW_TOGGLE));
					SoundLibrary::Play_2D_Sound("SR_scifielectronic40.wav", 2);
				}
				break;
			default:





















				G_ASSERT(false);
				return(false);
		}
		vb->Stop_Flashing();
		return(true);
	}
	char text[129];
	Value_To_String(text, 128, verb);
	client->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, text, 0);
	return(false);
}

// 0x658C90: the release branch reads the old target's GameID itself (no Get_Game_ID layer there): its Clear_Buttons copy then calls size() and inlines erase's copy() as the client does
void VerbInterface::Set_Client_Object(ClientObjectClass *set_target)
{
	ClientObjectClass *old = Object;	// NAME 2 [old]: what it holds (the target before this call)
	if (set_target != old) {
		if (old != NULL) {
			Deactivate();
			Clear_Buttons();
			VerbMangerPtr->Unknown_81F6A0(old->GameID, this);
		}
		ObjectWatchClass::operator = (set_target);
		if (set_target != NULL) {


















			G_ASSERT(Buttons.empty());
			Clear_Buttons();
			VerbMangerPtr->Unknown_81F610(set_target->Get_Game_ID(), this);
			Activate();
		}
	}
}


void VerbInterface::Set_Verbs(const std::set<VerbEnum> &verbs)
{
	bool is_active = Is_Active();






	G_ASSERT(is_active);
	if (is_active) {
		Deactivate();
	}
	for (std::set<VerbEnum>::const_iterator it = verbs.begin(); it != verbs.end(); it++) {	// NAME 2 builder: the walk over the set
		Add_Verb_Button(*it);
	}
	if (is_active) {
		Activate();
	}
}


void VerbInterface::Update_Verbs(const std::set<VerbEnum> &adds, const std::set<VerbEnum> &drops)
{
	bool is_active = Is_Active();
	if (is_active) {
		Deactivate();
	}
	for (std::set<VerbEnum>::const_iterator it = drops.begin(); it != drops.end(); it++) {	// NAME 2 builder: the walk over the set
		int arg = (*it) & 0xFFFF;
		if (arg == 0 || arg >= 0xFFFF) {
			arg = 0xFFFF;
		}
		Refresh_Verb((VerbEnum)(Verb_Type(*it) + arg));
	}
	for (std::set<VerbEnum>::const_iterator it2 = adds.begin(); it2 != adds.end(); it2++) {	// NAME 2 builder: the walk over the set
		Add_Verb_Button(*it2);
	}
	if (is_active) {
		Activate();
	}
}


UIVerbButtonClass *VerbInterface::Find_Button(VerbEnum verb)
{
	std::vector<UIVerbButtonClass *>::iterator it = std::find_if(Buttons.begin(), Buttons.end(), UIVerbButtonMatchStruct(Verb_Type(verb)));
	if (it == Buttons.end()) {
		return(NULL);
	}
	return(*it);
}


void VerbInterface::Add_Verb_Button(VerbEnum verb)
{

















	G_ASSERT(!Is_Active());
	UIVerbButtonClass *vb = Find_Button(verb);
	if (vb == NULL) {
		char name[128];
		char text[64];
		Value_To_String(name, 128, Verb_Type(verb));
		sprintf(text, "vb_%s", name);
		RenderObjClass *robj = WW3DAssetManager::Get_Instance()->Create_Render_Obj(text);
		if (robj == NULL) {
			robj = WW3DAssetManager::Get_Instance()->Create_Render_Obj("vb_def");
		}







		G_ASSERT(robj);
		if (robj != NULL && ButtonCount < 5) {
			sprintf(text, "button%02d", ButtonCount);
			RenderObjClass *scan_obj = Mesh->Peek_Object();

			FAIL_IF(!scan_obj) {
				REF_PTR_RELEASE(robj);
				return;
			}
			scan_obj->Add_Sub_Object_To_Bone(robj, text);
			Unknown_496AE0(robj, 0);
			vb = new UIVerbButtonClass(verb, robj, Layer);
			Buttons.push_back(vb);
			Get_Unknown64().Unknown_6870E0(vb, Verb_Type(verb), Get_View(), 1, 1);
			vb->Unknown2C_06 = 0;
			robj->Release_Ref();
			sprintf(text, "%s.%s-%d", scan_obj->Get_Name(), scan_obj->Get_Name(), ButtonCount);
			Mesh->Queue_Animation(ButtonCount, ButtonCount, text, 0, 0, 0, 0, -1);
			ButtonCount++;
		}
	}
	Refresh_Verb(verb);
}


void VerbInterface::Refresh_Verb(VerbEnum verb)  // NAME 5 thunk probable [verb 2]
{
	UIVerbButtonClass *vb = Find_Button(verb);








	G_ASSERT(vb);
	if (vb == NULL) {
		return;
	}
	vb->Set_Verb(verb);
	char text[129];
	Value_To_String(text, 128, verb);
	GadgetClass::Set_Tooltip_Name(vb, " ", text);
	GadgetClass::Set_Tooltip_Name(vb, "UI_VERB_%s", text);
	GadgetClass::Set_Tooltip(vb, "UI_VERB", "STRING", text);
}

static inline unsigned int Verb_Count(const std::vector<UIVerbButtonClass *> &buttons) { return(buttons.size()); }	// device (D302): inline-layer, holds 0x658C90 0x659BF0	// NAME 1 [buttons 2]: neutral (D10): one inline layer over size(), so Set_Client_Object's first Clear_Buttons copy calls size() (0x659BF0) as the client does
void VerbInterface::Clear_Buttons()
{
	if (Verb_Count(Buttons) != 0) {
		for (std::vector<UIVerbButtonClass *>::iterator it = Buttons.begin(); it != Buttons.end(); it++) {
			Mesh->Peek_Object()->Remove_Sub_Object((*it)->Peek_Render_Obj());
			Unknown64.Remove_Gadget(*it);
			GadgetClass::Destroy(*it);
		}
		Buttons.clear();
		ButtonCount = 0;
		Mesh->Unknown_5B9930(-1);
		Mesh->Unknown_5B9830();
	}
}


UIVerbButtonClass::UIVerbButtonClass(VerbEnum verb, RenderObjClass *robj, const LayerClass &layer) :
	UIMeshBttnClass(robj, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3),
	HasFlashed(false)
{
	Set_Verb(verb);
}


UIVerbButtonClass::~UIVerbButtonClass()
{
}


void UIVerbButtonClass::Set_Verb(VerbEnum verb)
{
	Verb = verb;
	if ((verb & 0xFFFF) == 0) {
		Enable(true);
		Start_Flash();
	} else {
		Enable(false);
		Stop_Flash();
	}
}


VerbEnum UIVerbButtonClass::Get_Verb()
{
	return(Verb);
}


void UIVerbButtonClass::Start_Flash()
{
	if (Verb == VERB_LOOT && !HasFlashed) {
		Start_Flashing(false, NULL);
		HasFlashed = true;
	}
}


void UIVerbButtonClass::Stop_Flash()
{
	Stop_Flashing();
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4), from its asserts'
**	'e:\build\beta\G\app\Client\ui_verb.cpp' (0xB8C43C). The object is 0x6580B0-0x65A01A: the literals start
**	with 'VerbMangerPtr' (0xB8C42C), the adjustor thunks 0x659FF0 / 0x65A000 / 0x65A010 close it before the
**	JWEB window (0x65A020). The thunks 0x658090 / 0x6580A0 before it go to 0x6572C0: ui_vault.cpp's object.
**	Clear_Buttons, Find_Button and Refresh_Verb have no callers: the client inlines them everywhere, and they stay
**	non-inline definitions. Clear_Buttons sits at VC6's auto-inline limit: Buttons.clear() keeps it inlinable,
**	erase(begin, end) or one more call stops it. char text[129] with a size of 128 gives the frame's 0x84.
**	2026-11-28 (E5): Clear_Buttons tests Verb_Count (a one-line layer over size()): Set_Client_Object's first copy then
**	calls size() out of line, as the client does (its COMDAT 0x659BF0 exact). 2026-11-30 (NX2B): with the release
**	branch's id read as old->GameID (one inline layer less after that copy) its erase inlines copy() as the client does,
**	and the dead Buttons.size() read at the top is no longer needed: 0x658C90 exact.
*/
