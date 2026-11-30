// Earth & Beyond client (reconstruction): app\client\ui_scan.cpp, the cockpit's scanner (per the client's asserts)
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string.h>
#include <string>
#include "sclient.h"
#include "client.h"
#include "rendobj.h"
#include "co.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "fontdatabase.h"
#include "ui_mesh.h"
#include "ui_verb.h"
#include "targeting.h"
#include "client_object_events.h"
#include "unknown_signalbase.h"
#include "aabox.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "ui_scan.h"
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (ClientClass::As_Space_Client; SpaceClientClass's returns itself)  // NAME 2 builder: the FAIL_IF's
};
#include "..\shared\auth_product.h"
extern unsigned int Unknown_BE5F34;		// (gadget.cpp's: the event mask)
extern KernelEventClass Unknown_BE5EB0;	// (gadget.cpp's: the last event)
static DurationClass UIScanInterruptDelay(2000);	// 0xBE5E10 (its initialiser 0x60D7D0): how long the threat's interrupt message stays  // NAME 1: neutral (D10)
// 0xB8892C (the two target buttons, ids 6 and 7)
static const char *UIScanButtonNames[] = {	// NAME 2: what it holds
	"PREV_TARGET", "NEXT_TARGET"
};

// @0x60D800
ScannerInterface::ScannerInterface(UIViewClass *view, LayerClass *layer) :
	Unknown5BE980Class(view, NULL, *layer),
	UIMesh(NULL),
	Unknown198(-1),
	Verb(NULL),
	InterruptInfo(NULL),
	Unknown1A4(0)
{
	memset(Buttons, 0, sizeof(Buttons));
}

// (exact with the threat's +0x14 / +0x30 as RefCountPtr members and a plain 'delete InterruptInfo', its null test the delete's own; TL1)
// @0x60DF90
ScannerInterface::~ScannerInterface()
{
	if (Object != NULL) {
		Unknown_4F7EF0().Remove(Object, this, &ScannerInterface::On_Relationship_Change, PlayerObjectRelationshipChangeEvent());
	}
	REF_PTR_RELEASE(Verb);
	delete InterruptInfo;
	InterruptInfo = NULL;


	if (UIMesh != NULL) {
		delete UIMesh;
		UIMesh = NULL;
	}
}

// exact (W9b): the sort level a block-scoped local after the frame lookup (its ebp / edi rotation; a function-scope sort swaps them)
// @0x60D8D0
void ScannerInterface::Unknown_54()
{
	Create_Mesh();









































































































	G_ASSERT(UIMesh);
	for (int i = 1; i < 3; i++) {
		RenderObjClass *robj = RObj->Get_Sub_Object_By_Name(UIScanButtonNames[i - 1]);




		G_ASSERT(robj);
		GadgetClass *gadget = Buttons[i] = new ButtonGadgetClass(robj, Layer, 0x55, 3);
		GadgetClass::Set_Tooltip(gadget, "UI_SCAN", UIScanButtonNames[i - 1]);
		robj->Release_Ref();
		Unknown64.Unknown_6870E0(gadget, i + 5, View, 1, 0);
	}
	AABoxClass box;
	RObj->Get_Obj_Space_Bounding_Box(box);
	Verb = new VerbInterface(View->Unknown_20(), Layer, UIMesh, 0);
	Verb->Unknown_54();
	View->Unknown_6B4940(Verb);
	UIScanThreatClass *interrupt = new UIScanThreatClass(this);
	RenderObjClass *robj = RObj;
	InterruptInfo = interrupt;

























	G_ASSERT(robj);
	ConFont = Create_Get(new FontSys("MFD_CON", robj, NULL));
	FactionFont = Create_Get(new FontSys("MFD_FACTION", robj, NULL));
	int level = robj->Get_Sort_Level();

	if (level == 0) {
		RefCountPtr<RenderObjClass> frame = Create_Get(robj->Get_Sub_Object_By_Name("FRAME_SELECT"));
		if (frame) {
			level = frame->Get_Sort_Level();
		}
	}
	{	int sort = 8;
		if (level != 0 && level > 1) { sort = level - 1; }
		ConFont->Set_Sort_Level(sort);
		FactionFont->Set_Sort_Level(sort);
	}
	Unknown5BE980Class::Unknown_54();
}

// @0x60DEA0 (out of line, no caller; inline in 0x60D8D0): the 'TSI08A' mesh, placed at the screen's lower right, as the display's model
void ScannerInterface::Create_Mesh()
{
























	G_ASSERT(!UIMesh);
	UIMesh = new UIMeshClass("TSI08A", 5);
	RenderObjClass *robj = UIMesh->Peek_Mesh_Object();
	if (robj != NULL) {
		robj->Set_Position(Vector3(248.0f, -162.0f, 0.0f));
		Set_RObj(robj);
	}
}

// @0x60E1E0
void ScannerInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		RObj->Get_Bone_Transform("RIGHT_BUTTON");
		RObj->Get_Bone_Transform("verb_menu");
		SceneClass *scene = Layer.Scene;
		if (RObj->Peek_Scene() == NULL && scene != NULL) {
			RObj->Add(scene);
		}
		MFDInterface::Activate();
	}
}

// @0x60E2C0
void ScannerInterface::Deactivate()
{
	if (Active) {
		if (RObj->Peek_Scene() != NULL) {
			RObj->Remove();
		}
		MFDInterface::Deactivate();
	}
}


// @0x60E300
bool ScannerInterface::Process_Input(int key)
{
	bool modifier = (Unknown_BE5F34 & 0x70) != 0;
	bool control = (Unknown_BE5F34 & 0x800) != 0;
	bool next;
	bool plain;
	switch ((unsigned)key - 5u) {
		case 1: next = false; plain = !modifier; break;
		case 2: next = true; plain = !modifier; break;
		default:
			if (Unknown_BE5EB0.Key == 0x101) { next = true; plain = !control; }
			else if (Unknown_BE5EB0.Key == 0x102) { next = false; plain = !control; }
			else return(MFDInterface::Process_Input(key));
	}



	TargetSelectClass *ts = Get_Targeting();
	if (ts != NULL) {
		SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
		if (next) {
			if (plain) {
				ts->Select_Next_Target_Filtered();
			} else {
				ts->Select_Next_Target();
			}
		} else {
			if (plain) {
				ts->Select_Prev_Target_Filtered();
			} else {
				ts->Select_Prev_Target();
			}
		}
		return(true);
	}






























































































































	G_ASSERT(false);
	return(false);
}

// (exact with the gadget's Is_Unknown2C_08(): its bool return gives the client's shr / test dl, 1; TL1)
// @0x60E480
void ScannerInterface::Unknown_60()
{
	Client->As_Space_Client();
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (sclient != NULL) {
		RadarSystemClass *radar = sclient->MainView->Radar;
		if (radar != NULL) {	// (+0x48: radar_system.h's GutterCount; sclient.h declares the class as far as cpacket.cpp calls it)
			if (Buttons[2]->Is_Unknown2C_08()) {
				GadgetClass::Set_Tooltip(Buttons[2], "UI_SCAN", UIScanButtonNames[1], *(int *)&radar->Unknown00[0x48]);
			} else if (Buttons[1]->Is_Unknown2C_08()) {
				GadgetClass::Set_Tooltip(Buttons[1], "UI_SCAN", UIScanButtonNames[0], *(int *)&radar->Unknown00[0x48]);
			}
		}
	}
	Unknown_60F1A0(false);
	UIMesh->Process();
	MFDInterface::Unknown_60();
}

// @0x60E540
void ScannerInterface::Unknown_60E540(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level)
{
	Unknown_88(target);
	Unknown_60ED60(target, assessment, sound, level);
}

// NOT EXACT: order (WE9; similarity 0.85): the client builds the old target's Remove arguments before calling 0x4F7EF0, ours after
// @0x60E580
void ScannerInterface::Unknown_88(ClientObjectClass *object)
{
	ClientObjectClass *old = Object;
	if (object != old) {
		Partial_Deactivate();
		if (old != NULL) {
			Unknown_4F7EF0().Remove(old, this, &ScannerInterface::On_Relationship_Change, PlayerObjectRelationshipChangeEvent());
			InterruptInfo->Unknown_60FEE0();
		}
		MFDInterface::Unknown_88(object);
		if (object != NULL) {
			Unknown_4F7EF0().Add(object, this, &ScannerInterface::On_Relationship_Change, PlayerObjectRelationshipChangeEvent());
		}
		Unknown_60EFE0(object);
		Verb->Set_Client_Object(Object);
		Unknown_60F1A0(true);
		Unknown_84();
	}
}

// (inline in ScannerInterface's destructor 0x60DF90)
UIScanThreatClass::~UIScanThreatClass()
{
	bool active = Owner->Is_Active();
	if (active) {
		Owner->Deactivate();
	}
	Unknown_60FEE0();
	if (active) {
		Owner->Activate();
	}


}

#include "..\shared\auxdata\auxdata.h"
#include "aux_faction.h"				// (after auxdata.h, as ui_faction.cpp)
#include "cfaction_database.h"
#include <stdio.h>
#include "co_player_relationship.h"
template<class C> inline C *Unknown_Scan_Find_Field(char *const &root, const char *name) { AuxDataName n(name); DeltaContainer *r = (DeltaContainer *)root; C *t = Unknown_Find_Field<C>(r, n); if (t && t->Unknown70) return(t); return(NULL); } template<class C> inline C *Unknown_Scan_Find(char *const &root, const char *name) { return(Unknown_Scan_Find_Field<C>(root, name)); } template<class C> inline C *Unknown_Scan_Find_Field(DeltaContainer *const &root, const AuxDataName &n) { DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); return(t); } template<class C> inline C *Unknown_Scan_Find(DeltaContainer *const &root, const AuxDataName &name) { C *t = Unknown_Scan_Find_Field<C>(root, name); if (!t || !t->Unknown70) return(NULL); return(t); } template<class C> inline C *Unknown_Scan_Changed_Field(DeltaContainer *const &root, const AuxDataName &n) { DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); return(t); } template<class C> inline C *Unknown_Scan_Changed(DeltaContainer *const &root, const AuxDataName &name) { C *t = Unknown_Scan_Changed_Field<C>(root, name); if (!t || t->Unknown70 <= 1) return(NULL); return(t); }	// NAME 1: neutral (D10): two inline layers (ui_analyze.cpp's form) send the finds out of line as the client (0x60E6A0, the char * root: 0x610290 / 0x514BD0; 0x60F1A0: 0x610370); auxdata.h's Unknown_Find_Set_Field, and one changed since (+0x70 above 1): ui_faction.cpp's

static inline DurationClass Scan_Clock(ClientClass *client) { return(DurationClass((unsigned int)client->Unknown10BC)); }	// not the client's name: the client clock as a value-returning one-line layer (0x60E6A0 takes the argument slot's address, its return slot, before the +0x10BC load)  // NAME 1: neutral (D10)
template<class C> inline C *Unknown_Find_Changed_Field(DeltaContainer *root, const AuxDataName &name)	// NAME 1: neutral (D10)
{ C *t = Unknown_Find_Field<C>(root, name); return((t && t->Unknown70 > 1) ? t : NULL); }
#include "..\..\ww3d2\assetmgr.h"
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl: avatar.cpp's)
void Unknown_496730(RenderObjClass *robj, int sort_level, bool dec_if_match);	// 0x496730 (ro_funcs.cpp, cdecl)  // NAME 3 agree qwen+sonnet [robj, sort_level 1 neutral, dec_if_match 1 neutral]: ui_cpit.cpp's

template DeltaTemplateClass<DurationClass> *Unknown_Find_Field<DeltaTemplateClass<DurationClass> >(DeltaContainer *root, const AuxDataName &name);	// (instantiated here, under auto_inline(off): the client calls it out of line, 0x610290)
template DeltaString *Unknown_Find_Field<DeltaString>(DeltaContainer *root, const AuxDataName &name);	// (instantiated here, under auto_inline(off): the client calls it out of line, 0x514BD0)
// The interrupt display: the 'tsi08c' model on the scanner's 'BONE_INTER' bone, its progress display (+0x2C) and
// the ability's name on 'MFD_INTERRUPT'; the faction line hidden meanwhile
// Exact (W3e 2026-11-29): the clock through Scan_Clock (its return slot gives the client's mov eax, esp before the +0x10BC load), the
// fallback name as assign(s, strlen(s)) (0x42D050), the ClientClass local for the clock read (S1); the finds out of line as the client
// (0x610290, 0x514BD0); the time read through 0x60ECD0 (the time field's Get_Value, delta_template.h, D3 2026-11-22)
// @0x60E6A0
void ScannerInterface::Unknown_60E6A0(ClientObjectClass *object)
{










	G_ASSERT(InterruptInfo);
	Partial_Deactivate();
	InterruptInfo->Unknown18 = false;
	if (!InterruptInfo->Unknown30) {
		InterruptInfo->Unknown30 = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi08c"));
		if (InterruptInfo->Unknown30) {
			Unknown_496AE0(InterruptInfo->Unknown30.Peek(), 0);
			UIMesh->Peek_Mesh_Object()->Add_Sub_Object_To_Bone(InterruptInfo->Unknown30.Peek(), "BONE_INTER");
			InterruptInfo->Clear();
			InterruptInfo->ProgressDisplay = new Unknown59E2C0Class(InterruptInfo->Unknown30.Peek(), &Layer, this, object, -1);
			InterruptInfo->Set_Sort_Level(8);
		}
	}
	if (InterruptInfo->Unknown30) {
		ClientObjectClass *target = Object;
		if (!target || !target->AuxData) return;
		InterruptInfo->ProgressDisplay->Unknown_59E600();
		{ ClientClass *client = (ClientClass *)Client; InterruptInfo->ProgressDisplay->Set_Start_Time(Scan_Clock(client)); }
		DeltaTemplateClass<DurationClass> *time = Unknown_Scan_Find<DeltaTemplateClass<DurationClass> >(target->AuxData, "InterruptibleActivationTime");
		if (time) {
			InterruptInfo->ProgressDisplay->Set_Activation_Time(time->Get_Value());
		}
		RenderObjClass *robj = RObj;


















		G_ASSERT(robj);
		DeltaString *name = Unknown_Scan_Find<DeltaString>(object->AuxData, "InterruptibleAbilityName");
		if (name) {
			InterruptInfo->AbilityName = name->String;
		} else {
			{ std::string &text = InterruptInfo->AbilityName; text.assign("Unknown Skill", strlen("Unknown Skill")); }
		}
		if (!InterruptInfo->InterruptFont) {
			InterruptInfo->InterruptFont = Create_Get(new FontSys("MFD_INTERRUPT", robj, NULL));
			InterruptInfo->InterruptFont->Set_Sort_Level(8);
		}
		InterruptInfo->InterruptFont->Change_Text(InterruptInfo->AbilityName.c_str(), 0);
		InterruptInfo->InterruptFont->Set_Hidden(0);
		FactionFont->Set_Hidden(1);
	}
	Unknown_84();
}

// @0x60EC70
void Unknown59E2C0Class::Set_Start_Time(DurationClass time)
{
	StartTime = time;
}

// @0x60ECA0
void Unknown59E2C0Class::Set_Activation_Time(DurationClass time)
{
	ActivationTime = time;
}


// @0x60ECF0
SpaceClientClass *ScannerInterface::Get_Space_Client()
{
	return(Client->As_Space_Client());
}










// @0x60ED10
void ScannerInterface::On_Relationship_Change(PlayerObjectRelationshipChangeEvent *event, ClientObjectClass *object)
{
	FAIL_IF(object != Peek_Object()) return;
	Unknown_60EFE0(object);
}













// @0x60ED60
void ScannerInterface::Unknown_60ED60(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level)
{
	if (!target) {
		ConFont->Set_Hidden(1);
		return;
	}
	if (target->AuxData && !strcmp(((DeltaClass *)target->AuxData)->FullName.Get_String(), "Earth")) {
		ConFont->Set_Hidden(1);
		return;
	}
	if (assessment.empty()) {
		ConFont->Set_Hidden(1);
		ConFont->Unknown_6CE7D0(1);
		return;
	}
	ConFont->Unknown_6CE7D0(2);
	ConFont->Set_Hidden(0);
	std::string text = assessment;
	if (level >= 0) {
		char buf[64];
		_snprintf(buf, 64, "Combat Level %d", level);
		text = buf;
	}
	ConFont->Change_Text(text.c_str(), 0);
	if (!sound.empty()) {
		SoundLibrary::Play_2D_Sound(sound.c_str(), 2);
	}
}


// @0x60EFE0
void ScannerInterface::Unknown_60EFE0(ClientObjectClass *object)
{
	if (!object) {
		ConFont->Set_Hidden(1);
		ConFont->Unknown_6CE7D0(1);
		return;
	}

	LineDisplayClientClass *client = Client;


	FAIL_IF(!client) return;
	SpaceClientClass *sclient = client->As_Space_Client();

	FAIL_IF(!sclient) return;
	GutterColorsClass colors = Unknown_70B0A0(sclient, object);
	GutterColorStruct color = colors.Target;
	ConFont->Set_Color(color.Color1);
}

TargetSelectClass *ScannerInterface::Get_Targeting()	// @0x60F110 (out of line, no caller; inline in 0x60E300): the cockpit's targeting, through the client
{


	FAIL_IF(!Client) return(NULL);
	SpaceClientClass *sclient = Client->As_Space_Client();

	FAIL_IF(!sclient) return(NULL);
	TargetSelectClass *ts = sclient->Targeting;

	FAIL_IF(!ts) return(NULL);
	return(ts);
}





// @0x60F1A0
void ScannerInterface::Unknown_60F1A0(bool arg)
{
	if (arg) {
		FactionFont->Set_Hidden(1);
	}
	ClientObjectClass *object = Object;
	if (!object || !object->AuxData) return;
	bool expired = false;
	DeltaTemplateClass<InterruptStateType> *state = Unknown_Find_Set_Field<DeltaTemplateClass<InterruptStateType> >((DeltaContainer *)object->AuxData, "InterruptState");
	if (state) {
		switch (state->Value) {
			case 0:
				break;
			case 1:
				if (InterruptInfo->InterruptState != 1) {
					InterruptInfo->InterruptState = 1;
					Unknown_60E6A0(object);
				}
				break;
			case 2:
				if (InterruptInfo->InterruptState == 1) {
					InterruptInfo->InterruptState = 2;
					InterruptInfo->InterruptFont->Change_Text("Interrupted!", 0);
					InterruptInfo->Unknown18 = true;
					InterruptInfo->Unknown20 = DurationClass((unsigned int)((ClientClass *)Get_Client())->Unknown10BC);
				}
				break;
			case 3:
				if (InterruptInfo->InterruptState == 1) {
					InterruptInfo->InterruptState = 3;
					InterruptInfo->InterruptFont->Change_Text("Interruption Failed!", 0);
					InterruptInfo->Unknown18 = true;
					InterruptInfo->Unknown20 = DurationClass((unsigned int)((ClientClass *)Get_Client())->Unknown10BC);
				}
				break;
			case 4:
				if (InterruptInfo->InterruptState == 1) {
					InterruptInfo->InterruptState = 4;
					InterruptInfo->InterruptFont->Change_Text("Skill Activated!", 0);
					InterruptInfo->Unknown18 = true;
					InterruptInfo->Unknown20 = DurationClass((unsigned int)((ClientClass *)Get_Client())->Unknown10BC);
				}
				break;
			case 5:
				if (InterruptInfo->InterruptState == 1) {
					InterruptInfo->InterruptState = 5;
					InterruptInfo->InterruptFont->Change_Text("Skill Deactivated", 0);
					InterruptInfo->Unknown18 = true;
					InterruptInfo->Unknown20 = DurationClass((unsigned int)((ClientClass *)Get_Client())->Unknown10BC);
				}
				break;
			default:







				G_ASSERT(false);
		}
	}

	if (InterruptInfo->ProgressDisplay) {
		if (InterruptInfo->Unknown18 && DurationClass((unsigned int)((ClientClass *)Get_Client())->Unknown10BC) - InterruptInfo->Unknown20 >= UIScanInterruptDelay) {
			InterruptInfo->Unknown18 = false;
			InterruptInfo->Unknown_Refresh();
			expired = true;
		}
		if (InterruptInfo->ProgressDisplay) {
			DeltaTemplateClass<float> *progress = Unknown_Find_Set_Field<DeltaTemplateClass<float> >((DeltaContainer *)object->AuxData, "InterruptProgress");
			InterruptInfo->ProgressDisplay->Unknown40 = progress ? progress->Value : 0.0f;
			InterruptInfo->Update();



			return;
		}
	}

	DeltaString *faction = Unknown_Find_Set_Field<DeltaString>((DeltaContainer *)object->AuxData, "FactionIdentifier");
	if (faction) {



		FAIL_IF(!Get_Client()) return;
		SpaceClientClass *sclient = Get_Client()->As_Space_Client();
		FAIL_IF(!sclient) return;

		DeltaPlayerClass *aux_data = sclient->AuxData;
		FAIL_IF(!aux_data) return;

		DeltaReputationClass *reputation = (!arg && !expired) ?
			Unknown_Scan_Changed<DeltaReputationClass>((DeltaContainer *)aux_data, "Reputation") :
			Unknown_Scan_Find<DeltaReputationClass>((DeltaContainer *)aux_data, "Reputation");


		if (reputation) {
			FactionFont->Set_Hidden(0);
			FactionFont->Change_Text("", 0);
			int count = reputation->Faction.Children.size();
			const std::string &name = FactionDatabaseClass::Get_Name(std::string(faction->String));
			FactionFont->Set_Color(Vector3(0.7f, 0.7f, 0.7f));
			for (int i = 0; i < count; i++) {
				const char *faction_name = ((DeltaFaction *)reputation->Faction.Children[i])->Name.Get(); // NAME 3 agree qwen+sonnet; was entry_name: the faction entry string used by the null check and comparison
				if (faction_name && strcmp(faction_name, faction->String) == 0) {
					int reaction = (int)((DeltaFaction *)reputation->Faction.Children[i])->Reaction.Value;
					if (reaction >= 2000) {
						FactionFont->Set_Color(Vector3(0.1f, 1.0f, 0.1f));
					} else if (reaction >= -2000) {
						FactionFont->Set_Color(Vector3(1.0f, 1.0f, 0.1f));
					} else {
						FactionFont->Set_Color(Vector3(1.0f, 0.1f, 0.1f));
					}
					break;
				}
			}
			FactionFont->Change_Text(name.c_str(), 0);
		}
	}

	DeltaTemplateClass<int> *tech = (!arg && !expired) ?
		Unknown_Find_Changed_Field<DeltaTemplateClass<int> >((DeltaContainer *)object->AuxData, "TechLevel") :
		Unknown_Find_Set_Field<DeltaTemplateClass<int> >((DeltaContainer *)object->AuxData, "TechLevel");


	if (tech && tech->Value) {
		char text[128];
		sprintf(text, "Tech Level: %d", tech->Value);
		FactionFont->Change_Text(text, 0);
		FactionFont->Set_Color(Vector3(0.7f, 0.7f, 0.7f));
		FactionFont->Set_Hidden(0);
	}
}























































































































// @0x60FBA0
UIScanThreatClass::UIScanThreatClass(ScannerInterface *owner) : Owner(owner), AbilityName(""), Unknown18(false), Unknown20(0), InterruptState(0), ProgressDisplay(NULL)
{
}

// @0x60FD50
void UIScanThreatClass::Unknown_Refresh()
{
	bool active = Owner->Is_Active();
	if (active) {
		Owner->Deactivate();
	}
	Unknown_60FEE0();
	if (active) {
		Owner->Activate();
	}
}

// @0x60FD90
void UIScanThreatClass::Update()
{
	ProgressDisplay->Unknown38 = (InterruptStateType)InterruptState;
	if (ProgressDisplay) {
		ProgressDisplay->Unknown_10();
	}
}

// @0x60FDC0
void UIScanThreatClass::Clear()
{
	if (ProgressDisplay) {
		ProgressDisplay->Unknown_59E970();
		delete ProgressDisplay;
		ProgressDisplay = NULL;
	}
	InterruptState = 0;
	AbilityName = "";
	Unknown18 = false;
}












// @0x60FEE0
void UIScanThreatClass::Unknown_60FEE0()
{
	G_ASSERT(Get_Interface()->Is_Partially_Deactivated() || !Get_Interface()->Is_Active());
	Clear();
	if (InterruptFont) {
		InterruptFont->Change_Text("", 0);
		InterruptFont->Set_Hidden(1);
	}
	if (Unknown30) {
		Unknown30->Remove();
		Unknown30 = NULL;
	}
}


// @0x610010
void UIScanThreatClass::Set_Sort_Level(int sort_level)
{
	Unknown_496730(Unknown30.Peek(), sort_level, 1);
}

/*
**	Notes (WE9, 2026-11-07)
**
**	The client's object runs 0x60D750-~0x610560 (__FILE__ 0xB8899C). Rebuilt for the POC's scanner (the radar panel and
**	the target box at the lower right): the constructor, the slots and 0x60E540; the threat object's 0x60ED60 / 0x60FEE0
**	and 0x60E6A0 are not rebuilt yet (TL1 added 0x60ED10, 0x60ED60). Blank lines keep the asserts on their client lines.
**
**	TL1 (2026-11-08): 0x60EFE0 (the con line's colour: exact only with the gutter set named and its Target copied) and
**	0x60F1A0 (the threat's interrupt message, the faction and tech-level lines; exact, claim 312) are rebuilt between
**	'#pragma auto_inline(off)' / '(on)' (on blank lines): without it /Ob2 inlines both into 0x60E580 (0.85 -> 0.36).
**	The threat's +0x14 / +0x30 are RefCountPtr members (the destructor's 0x51C630 / 0x4740B0 take [edi+0x14] /
**	[edi+0x30]), its +0x20 the DurationClass the interrupt message started at; 0xBE5E10 is a file static DurationClass
**	(its initialiser 0x60D7D0 matches).
**
**	TL2 (2026-11-08): 0x60E6A0 (the interrupt display; functional) and the progress display's two time setters 0x60EC70 /
**	0x60ECA0 (defined after it under auto_inline(off), as the client's addresses place them). +0x1A0 is InterruptInfo
**	(0x60E6A0's G_ASSERT l.571). The progress display (Unknown59E2C0Class) needs '#pragma pack(push, 4)': its times at
**	+0x28 / +0x30 would otherwise pad the vtable pointer (0x50 bytes, the client's new asks 0x48). Its by-value time
**	arguments are built in place (sub esp, 8; mov [esp+N], esp): a user-defined DurationClass copy constructor gives
**	that form (0.43 -> 0.46) but costs aux_roots 8 pairs and slot_data_render 0x6A7C00, so duration.h keeps the implicit one.
**	0x60ECD0 (lea eax, [ecx+0x88]) is the time field's value accessor Get_Value, out of line in 0x60E6A0: delta_template.h
**	declares it in the class and defines it inline after (in class it lost skill_data 0x6A4F40's window; D3, 2026-11-22).
**
**	TL3 (2026-11-08): 0x60FEE0 (the threat's clear-and-hide; exact) after 0x60F1A0 under the same auto_inline(off), its
**	G_ASSERT on l.1055; its body after the assert is TL2's inline Unknown_Clear, then +0x14's Change_Text('') / Set_Hidden(1)
**	and +0x30's Remove() and release. Get_Interface() (the assert's) returns Owner.
*/
