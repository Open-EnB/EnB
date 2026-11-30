// Earth & Beyond client (reconstruction): app\client\ui_attrb_skills.cpp, the character info window's attributes tab (the
// client's file per its asserts, 'e:\build\beta\G\app\Client\ui_attrb_skills.cpp'). Notes at the end of the file.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include "sclient.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "..\shared\g_assert.h"
#include "ui_attrb_skills.h"
#include "avatar.h"
extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4
#include "gd_attrb_skills.h"
#include "..\shared\auth_product.h"










// What the skill base's 0x62D710 returns, as far as this file calls it
class SkillDataPeekClass  // NAME 1: neutral (D10)
{
public:
	bool Unknown_6A5440();								// 0x6A5440
};
class SlotDataClass { public: int Unknown_6A7990(); void Unknown_6A7860(); int Unknown_6A7A00(unsigned int index); char Unknown00[0x50]; };	// +0x00; 0x6A7990 (0x54A200: zero, then 0x6A7860) / 0x6A7860 / 0x6A7A00 (+0x44's element, else -1)  // NAME 3 agree qwen+sonnet [index]: neutral
class SkillDataClass : public SlotDataClass  // NAME 2 builder: skill_data.cpp
{
public:
	SkillDataPeekClass Unknown50;						// +0x50
};

// intrlist.cpp's list (InterfaceClass +0x58; intrface.h declares it only under __INTRFACE_MEMBERS), as far as this file calls it
class InterfaceUnknown58Class  // NAME 1: neutral (D10)
{
public:
	void Add_Render_Object(RenderObjClass *robj, SceneClass *scene);	void Unknown_686DD0(RenderObjClass *robj);	// 0x686CC0 / 0x686DD0	// NAME 3 agree qwen+sonnet; was Unknown_686CC0
};

// 0x549640
AttributeSkillsInterface::AttributeSkillsInterface(SpaceClientClass *client) :
	SkillsInterfaceClass(client),
	UnknownD4(NULL),
	UnknownD8(NULL),
	MaximizeButton(NULL),
	MinimizeButton(NULL),
	UnknownE4(false),
	UnknownE8(0),
	SelectedSkill(-1),
	UnknownF0(0),
	SkillPoints(0),
	UnknownF8(0)
{
}

// 0x549830
AttributeSkillsInterface::~AttributeSkillsInterface()
{
	((InterfaceUnknown58Class *)&Unknown4C[0x58 - 0x4C])->Unknown_686DD0(InterfaceMesh.Peek());	// (InterfaceClass +0x58)
	Unknown_54B050();
	UnknownFC = NULL;
	if (UnknownD4) {
		UnknownD4->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
		UnknownD4 = NULL;
	}
	if (UnknownD8) {
		UnknownD8->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
		UnknownD8 = NULL;
	}
	MaximizeButton = NULL;
	MinimizeButton = NULL;
	TheFontManager->Remove(InterfaceMesh.Peek());
	Unknown_BE67BC->Unload("fa_att.ini");
}

// What InterfaceClass's +0x40 points to, as far as this file calls it (as ui_cinfo.cpp declares it)
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (as ui_manu.cpp's)  // NAME 2 builder: the FAIL_IF's in ui_manu.cpp
};
#include "..\audio\soundlib.h"
int Unknown_82F350(int race, int prof);				// chartemplate.cpp's 0x82F350 (race and profession to the class index)  // NAME 1: neutral (D10), as chartemplate.cpp's
#include "ui_attrb.h"














#include "assetmgr.h"
#include "gd_robj.h"
#include "gd_uimesh.h"







// 0x549AA0
void AttributeSkillsInterface::Unknown_54()
{
	InterfaceMesh = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("TSI12B"));
	FAIL_IF(!InterfaceMesh) return;

	((InterfaceUnknown58Class *)&Unknown4C[0x58 - 0x4C])->Add_Render_Object(InterfaceMesh.Peek(), (SceneClass *)Unknown44);	// (InterfaceClass +0x58)
	Unknown_BE67BC->Load("fa_att.ini");
	TheFontManager->Add(InterfaceMesh.Peek());

	UnknownC0 = Create_NEW(new AttributesPanelClass(Client->As_Space_Client(), InterfaceMesh));
	UnknownC0->Set_Parent(this);
	UnknownC0->Unknown_54();

	UnknownFC = Create_NEW(new SkillPanelClass(Client->As_Space_Client()));
	UnknownFC->Set_Parent(this);
	UnknownFC->Unknown_54();

	UnknownD4 = new GadgetSlider(false);
	UnknownD4->Attach(Create_Peek(InterfaceMesh.Peek()), false, 1);
	Unknown64.Unknown_6870E0(UnknownD4, 0x138A, View, 1, 0);

	UnknownD8 = new GadgetSlider(false);
	UnknownD8->Attach(Create_Peek(InterfaceMesh.Peek()), false, 0);
	Unknown64.Unknown_6870E0(UnknownD8, 0x138B, View, 1, 0);

	RefCountPtr<RenderObjClass> robj;
	robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("MINUS"));


	G_ASSERT(robj);
	MinimizeButton = new ButtonGadgetClass(robj.Peek(), 5, 5);
	Unknown64.Unknown_6870E0(MinimizeButton, 0x1388, View, 1, 0);
	GadgetClass::Set_Tooltip(MinimizeButton, "UI_ATTRB_SKILLS", "MINIMIZE");



	robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("PLUS_00"));
	G_ASSERT(robj);
	MaximizeButton = new ButtonGadgetClass(robj.Peek(), 5, 5);
	Unknown64.Unknown_6870E0(MaximizeButton, 0x1389, View, 1, 0);
	GadgetClass::Set_Tooltip(MaximizeButton, "UI_ATTRB_SKILLS", "MAXIMIZE");

	RefCountPtr<RenderObjClass> frame = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("new_frame"));
	Unknown_62F4D0(frame, 0x138C);
	SkillsInterfaceClass::Unknown_54();
}












#include "..\shared\auxdata\auxdata.h"
#include "aux_skill.h"				// (after auxdata.h, as ui_buff.cpp)
// auxdata.h's find, set (+0x70) or changed since (+0x70 above 1), else NULL, through two inline layers (AuxDataName and the root copy inner, ui_analyze.cpp's form; IB2: in place of a dead size() read): the find is called out of line, as the client's
template<class C> inline C *Unknown_Find_Set_Field_Inner(DeltaContainer * root, const char *name) { AuxDataName n(name); DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); return((t && t->Unknown70) ? t : NULL); } template<class C> inline C *Unknown_Find_Set_Field(DeltaContainer * root, const char *name) { return(Unknown_Find_Set_Field_Inner<C>(root, name)); }	// NAME 1: neutral (D10)
template<class C> inline C *Unknown_Find_Changed_Field_Inner(DeltaContainer * root, const char *name) { AuxDataName n(name); DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, n); return((t && t->Unknown70 > 1) ? t : NULL); } template<class C> inline C *Unknown_Find_Changed_Field(DeltaContainer * root, const char *name) { return(Unknown_Find_Changed_Field_Inner<C>(root, name)); }	// NAME 1: neutral (D10)
// 0x54A640
// The text and the font in the found block (if (points) { ... }): the client's frame (0x54) shares one AuxDataName slot between the finds and puts the font in arg's slot
void AttributeSkillsInterface::Update_Skill_Points(bool arg)
{
	DeltaContainer *aux_data = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	DeltaTemplateClass<int> *points;
	if (arg) {
		points = Unknown_Find_Set_Field<DeltaTemplateClass<int> >(aux_data, "RPGInfo.SkillPoints");
	} else {
		points = Unknown_Find_Changed_Field<DeltaTemplateClass<int> >(aux_data, "RPGInfo.SkillPoints");
	}
	if (points) {

		SkillPoints = points->Value;
		char text[32];
		_snprintf(text, 32, "%d", SkillPoints);
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("SKILL_VAL_ATT", InterfaceMesh.Peek()));
		if (font) {
			font->Change_Text(text, 0);
		}
		if (UnknownFC->Active && SelectedSkill >= 0) {
			Unknown_54B400();



		}
	}
}

// 0x54A860
void AttributeSkillsInterface::Unknown_54A860(int skill)
{
	SelectedSkill = skill;
	Unknown_54B400();
	Unknown_54A900();
}



// 0x54ACE0
void AttributeSkillsInterface::Unknown_54ACE0()
{
	bool active = Active;
	if (active) {
		SkillsInterfaceClass::Deactivate();
	}
	Unknown_54B050();
	unsigned id = ((ClientClass *)Client)->AvatarID; AvatarClass *avatar = Client->As_Space_Client()->Unknown_74C840(id);
	if (avatar) {
		int index = Unknown_82F350(avatar->Desc.Race, avatar->Desc.Profession);
		SkillDataClass *list = Get_Skill_Data();
		int count = list->Unknown_6A7990();
		for (int i = 0; i < count; i++) {
			int skill = list->Unknown_6A7A00(i);
			AttributeSkillsGadget *gadget = new AttributeSkillsGadget();
			gadget->Unknown_663DF0(this, skill, index);
			Unknown64.Unknown_6870E0(gadget, i + 5005, View, 1, 1);
			UnknownC4.push_back(gadget);
		}
		if (active) {
			SkillsInterfaceClass::Activate();
		}
	}
}



































































































// 0x54A900
void AttributeSkillsInterface::Unknown_54A900()
{
	for (std::vector<AttributeSkillsGadget *>::iterator it = UnknownC4.begin(); it != UnknownC4.end(); it++) {
		(*it)->Hide();
	}
	Get_Skill_Data();
	int skip = 0;
	int index = UnknownE8;
	int level = 10 - UnknownF0;
	int count = UnknownC4.size();
	for (int i = 0; i < UnknownF0 && index < count; i++) {
		if (skip == 0) {
			AttributeSkillsGadget *gadget = UnknownC4[index];
			FAIL_IF(!gadget) continue;
			gadget->Unknown_28(&Layer);
			if (gadget->Unknown_6645A0(level, level < 9)) {
				skip = 1;
			}
			if (SelectedSkill == index) {
				gadget->Unknown_664890(true);
			}
			index++;
		} else {
			skip--;
		}
		level++;
	}
	if (UnknownE4) {
		UnknownD4->Set_Range((float)(UnknownF8 + UnknownC4.size()), (float)UnknownF0, true);
	} else {
		UnknownD8->Set_Range((float)(UnknownF8 + UnknownC4.size()), (float)UnknownF0, true);
	}
}















#pragma auto_inline(off)		// (+0x60 calls it out of line: VC6 would inline it)
// 0x54AB20
void AttributeSkillsInterface::Unknown_54AB20()
{
	if (Get_Skill_Data()->Unknown50.Unknown_6A5440()) {
		int index = UnknownE8;
		int count = UnknownC4.size();
		for (int i = 0; i < UnknownF0 && index < count; i++, index++) {
			AttributeSkillsGadget *gadget = UnknownC4[index];
			FAIL_IF(!gadget) continue;
			gadget->Unknown_A4(false);
		}
	}
}
#pragma auto_inline(on)










#include "local_interface_sort.h"
// 0x54A200
// NOT EXACT: shape (0x54B370's gadget as a reference to *it gives the client's edx count / ecx gadget, but keeps current - 4 where the client reads [eax - 4])
void AttributeSkillsInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		SkillsInterfaceClass::Activate();
		if (!Get_Skill_Data()->Unknown_6A7990()) {
			Get_Skill_Data()->Unknown_6A7860();
		}
		SelectedSkill = -1;
		UnknownF0 = 5;
		UnknownE4 = false;
		MaximizeButton->Enable(true);
		MinimizeButton->Enable(false);
		UnknownD4->Enable(false);
		UnknownD8->Enable(true);
		UnknownC0->Activate();
		Unknown_54B370();
		Unknown_54A900();
		Update_Skill_Points(true);
	}
}









// 0x54A480
bool AttributeSkillsInterface::Process_Input(int key)
{
	switch (key) {
		case 5000:
			UnknownE4 = false;
			Unknown_54A900();
			break;
		case 5001:
			UnknownE4 = true;
			Unknown_54A900();
			break;
		case 5002:
		case 5003:
			break;
		default:
			if (key >= 5005) {
				SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
				SelectedSkill = key - 5005;
				Unknown_54B400();




				Unknown_54A900();
				return(true);
			}
	}
	return(SkillsInterfaceClass::Process_Input(key));
}

#pragma auto_inline(off)		// (the destructor calls it out of line: VC6 would inline it)
// 0x54B050
void AttributeSkillsInterface::Unknown_54B050()
{
	G_ASSERT(!Is_Active());


	for (std::vector<AttributeSkillsGadget *>::iterator it = UnknownC4.begin(); it != UnknownC4.end(); it++) {
		AttributeSkillsGadget *gadget = *it;
		FAIL_IF(!gadget) continue;
		gadget->Unknown_664430();
		Unknown64.Remove_Gadget(gadget);
		GadgetClass::Destroy(gadget);
	}
	UnknownC4.clear();
	Unknown_BC();
}
#pragma auto_inline(on)


static inline float Slider_Value(GadgetSlider *slider) { return(slider->Value); }	// NAME 1: neutral (D10): the value through x87, as the client passes it
// 0x54B140
void AttributeSkillsInterface::Unknown_54B140()
{
	bool slider = false;
	bool common = false;
	if (UnknownE4) {
		if (UnknownF0 == 10) return;
		UnknownF0++;
		if (UnknownF0 == 6) {
			slider = true;
		} else if (UnknownF0 == 10) {
			UnknownC0->Deactivate();
			common = true;
		}
	} else {
		if (UnknownF0 == 5) return;
		UnknownF0--;
		if (UnknownF0 == 5) {
			common = true;
		} else if (UnknownF0 == 9) {
			UnknownC0->Activate();
			slider = true;
		}
	}
	if (slider) {
			if (UnknownE4) {
				UnknownD4->Set_Value(Slider_Value(UnknownD8), false);
			} else {
				UnknownD8->Set_Value(Slider_Value(UnknownD4), false);
			}
			MaximizeButton->Enable(false);
			MinimizeButton->Enable(false);
			UnknownD4->Enable(false);
			UnknownD8->Enable(false);
		Unknown_54A900();
		return;
	}
	if (common) {
			Unknown_54B370();
			MaximizeButton->Enable(!UnknownE4);
			MinimizeButton->Enable(UnknownE4);
			UnknownD4->Enable(UnknownE4);
			UnknownD8->Enable(!UnknownE4);
	}
	Unknown_54A900();
}





















// 0x54B370
void AttributeSkillsInterface::Unknown_54B370()
{
	UnknownF8 = 0;
	int count = UnknownF0;
	for (std::vector<AttributeSkillsGadget *>::reverse_iterator it = UnknownC4.rbegin(); it != UnknownC4.rend(); it++) {
		AttributeSkillsGadget *&gadget = *it;
		FAIL_IF(!gadget) return;
		if (gadget->Unknown110) {
			count--;
			UnknownF8++;
		}
		count--;
		if (count <= 0) {
			break;
		}
	}
}
// 0x54B400
void AttributeSkillsInterface::Unknown_54B400()
{
	unsigned id = ((ClientClass *)Client)->AvatarID; AvatarClass *avatar = Client->As_Space_Client()->Unknown_74C840(id);
	if (avatar) {
		int index = Unknown_82F350(avatar->Desc.Race, avatar->Desc.Profession);
		((SkillPanelClass *)UnknownFC.Peek())->Unknown_548D60(Get_Skill_Data(), Get_Skill_Data()->Unknown_6A7A00(SelectedSkill), index);
	}
}

// 0x54A3C0
void AttributeSkillsInterface::Deactivate()
{
	if (Active) {
		UnknownFC->Deactivate();
		UnknownC0->Deactivate();
		SkillsInterfaceClass::Deactivate();
	}
}

// 0x54A400
void AttributeSkillsInterface::Unknown_60()
{
	SkillsInterfaceClass::Unknown_60();
	Unknown_54B140();
	int value = UnknownE4 ? UnknownD4->Value : UnknownD8->Value;
	if (UnknownE8 != value) {
		UnknownE8 = value;
		Unknown_54A900();
	}
	Update_Skill_Points(false);
	Unknown_54AB20();
}

// 0x54A5B0
void AttributeSkillsInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (view) {
		Layer.Set_Scene((SceneClass *)view->Unknown_50());
		Layer.Set_Camera((CameraClass *)view->Unknown_54());
	} else {
		Layer.Set_Scene(NULL);
		Layer.Set_Camera(NULL);
	}
	UnknownFC->Unknown_7C(view, false);
	UnknownC0->Unknown_7C(view, false);
	SkillsInterfaceClass::Unknown_7C(view, arg);
}

// 0x54ABE0
void AttributeSkillsInterface::Unknown_54ABE0()
{
	int value = UnknownE4 ? UnknownD4->Value : UnknownD8->Value;
	if (UnknownE8 != value) {
		UnknownE8 = value;
		Unknown_54A900();
	}
}

// 0x54AC50
void AttributeSkillsInterface::Unknown_B0()
{
}

// 0x54AC70
void AttributeSkillsInterface::Unknown_CC()
{
	Unknown_54ACE0();
}

// 0x54AC90
void AttributeSkillsInterface::Unknown_D0()
{
	for (std::vector<AttributeSkillsGadget *>::iterator it = UnknownC4.begin(); it != UnknownC4.end(); it++) {
		AttributeSkillsGadget *gadget = *it;
		if (gadget->Is_Enabled()) {
			gadget->Unknown_664500();
		}
	}
}
/*
**	Notes (TB1, 2026-11-05)
**
**	The client's object 0x549640-~0x54B75F: the constructor 0x549640 first, right after ui_attrb.cpp's PermStringInit
**	static (0x5495F0 / atexit 0x549620, the end of ui_attrb.obj); its destructor 0x549830 (deleting 0x549800) and the
**	slots 0x549AA0.. carry ui_attrb_skills.cpp's asserts; the adjustor thunks 0x54B740 (-4) / 0x54B750 (-0x38) of the
**	deleting destructor close it. 0x5738B0 (ui_cinfo.cpp) makes it, the character info window's first tab. The
**	constructor's byte store to +0xC4 is the vector's allocator copied from an uninitialised temporary (VC6's
**	vector(const _A& = _A())), not an argument.
*/
