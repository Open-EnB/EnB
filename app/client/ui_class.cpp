// Earth & Beyond client (reconstruction): app\Client\ui_class.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "camera.h"
#include "layer.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "dx8renderer.h"
#include "vector4.h"
#include "tutorial_manager.h"
#include "ui_class.h"
#include "charview.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "tooltip.h"
#include "..\shared\unknown_signalbase.h"
#include "..\shared\auth_product.h"
#include "fontmanager.h"

#include "env_map_manager.h"	// EnvironmentMapManagerClass (0x760770)

// The control keys event the constructor registers (0x10 bytes) and what InterfaceMemberClass +0x4C is (as ui_avsel.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass

#include "gd_slider.h"
#include "ww3d.h"
//
//
//
//
//
//



#include "..\shared\ro_funcs.h"	// 0x496AE0, 0x496DB0, 0x497300

#include "..\input\input.h"	// Unknown_42ECF0 (0x42ECF0)

#include "..\common\chartemplate.h"	// Unknown_82F3C0 (0x82F3C0)

// The classes of the selection (0xB7DB60), by the planet's order: [n][0] the race, [n][1] the profession, [n][2] the
// planet's angle. Plain arrays, here and below: the client's section begins at 0xB7DB5C (alignment 4), and VC6
// aligns an array of structs to 8.
//
//

static int ClassSelectClasses[9][3] = {	// NAME 2 builder: what it holds; was Unknown_B7DB60
	{ 0, 0, 20 },
	{ 0, 2, 0 },
	{ 0, 1, 340 },
	{ 2, 2, 260 },
	{ 2, 1, 240 },
	{ 2, 0, 220 },
	{ 1, 0, 140 },
	{ 1, 1, 120 },
	{ 1, 2, 100 }
};

// The buttons (0xB7DBCC) and the skill gadgets (0xB7DC44): [n][0] the gadget's name, [n][1] its text's. One empty
// row more than their entries: the client has 8 zero bytes behind each (0xB7DC3C, 0xB7DC84), the tail of the
// initialised table.
//

static const char *ClassSelectButtonNames[15][2] = {	// NAME 2 builder: what it holds; was Unknown_B7DBCC
	{ "confirm", "confirm_fe_class00" },
	{ "exit", "back_fe_class00" },
	{ "shirt_style_lef", NULL },
	{ "shirt_style_rig", NULL },
	{ "detail", "skill_fe_class00" },
	{ "enforcer", "enforcer_fe_class00" },
	{ NULL, "scout_fe_class00" },
	{ "tradesman", "tradesman_fe_class00" },
	{ "sentinel", "sentinel_fe_class00" },
	{ NULL, "privateer_fe_class00" },
	{ "warrior", "warrior_fe_class00" },
	{ "defender", "defender_fe_class00" },
	{ NULL, "seeker_fe_class00" },
	{ "explorer", "explorer_fe_class00" }
};

static const char *ClassSelectSkillNames[9][2] = {	// NAME 2 builder: what it holds; was Unknown_B7DC44
	{ "skill00", "skill00_fe_class00" },
	{ "skill01", "skill01_fe_class00" },
	{ "skill02", "skill02_fe_class00" },
	{ "skill03", "skill03_fe_class00" },
	{ "skill04", "skill04_fe_class00" },
	{ "skill05", "skill05_fe_class00" },
	{ "skill06", "skill06_fe_class00" },
	{ "skill07", "skill07_fe_class00" }
};

// ClassTitles: per class [0] the title (0x82F3C0's name for the class) and [1] the subtitle ('Terran Warrior' ...),
// both shown by 0x5779D0. A pointer array, not an array of a two-pointer struct: VC6 puts a struct-typed variable
// in an 8-aligned .bss section, and the client's table is at 0xBE5B6C, right after ui_chat_panel.obj's slot
// (until 2026-12-16 ClassSelectTitleStruct { Title; Subtitle; }).

// 0xBE5B6C (the dynamic initialiser 0x5745B0 fills it: 0x82F3C0(0, 2, 1, 8, 7, 6, 3, 4, 5) in ClassSelectClasses's order)
static const char *ClassTitles[9][2] = {	// NAME 3 agree qwen+sonnet; was Unknown_BE5B6C
	{ Unknown_82F3C0(0), "Terran Warrior" },
	{ Unknown_82F3C0(2), "Terran Explorer" },
	{ Unknown_82F3C0(1), "Terran Tradesman" },
	{ Unknown_82F3C0(8), "Progen Explorer" },
	{ Unknown_82F3C0(7), "Progen Tradesman" },
	{ Unknown_82F3C0(6), "Progen Warrior" },
	{ Unknown_82F3C0(3), "Jenquai Warrior" },
	{ Unknown_82F3C0(4), "Jenquai Tradesman" },
	{ Unknown_82F3C0(5), "Jenquai Explorer" }
};

static unsigned char Unknown_B7DC8C[9] = { 0, 0, 1, 0, 1, 0, 0, 1, 0 };	// the client's bytes: 0x577B80 hides Scout, Seeker, Privateer (0x82F3C0's order)
static unsigned char Unknown_B7DC98[9] = { 0, 1, 0, 0, 1, 0, 0, 1, 0 };	// the client's bytes: 0x575660's arrows skip the same three (ClassSelectClasses's order)

// The arrows in Process_Input (0x575660) take one step each and call 0x5746C0 only to skip a hidden class.
// VC6 inlines the first step and turns the tail calls in the helper into jumps back to the direction test.
// @0x5746C0
int Unknown_5746C0(int index, bool forward)  // NAME 1 neutral [index 2, forward 2]: next selectable class in the requested direction, original name unknown
{
	if (forward) {
		index = (index + 1) % 9;
		if (Unknown_B7DC98[index]) {
			return(Unknown_5746C0(index, forward));
		}
		return(index);
	} else {
		int prev = index - 1;	// NAME 2 builder: previous class before wrapping to the last
		index = (prev < 0) ? 8 : prev;
		if (Unknown_B7DC98[index]) {
			return(Unknown_5746C0(index, forward));
		}
		return(index);
	}
}

// The camera read through CharacterViewClass::Peek_Camera (an inline layer)
inline void ClassSelectInterface::Unknown_Dialog(const char *name) { CharacterView->Queue_Speech(name); }	// device (D302): inline-helper, holds 0x574710 (Queue_Speech called at the four sites loses it, DV1)
// The four dialog calls go through the inline Unknown_Dialog (FB7: that layer sends _Grow out of line, _Tidy / _Copy / _Eos inline); the buttons through a GadgetClass *& slot reference (W3b: gives the first dialog string's _Eos the client's form)
// @0x574710
ClassSelectInterface::ClassSelectInterface(UIViewClass *view, LayerClass &layer) :	// NAME 5 thunk confirmed [view 2 builder, layer 2 builder]: ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	InterfaceMemberClass(view, layer.Peek_Scene()),
	CharacterView(NULL),
	LoginTask(NULL),
	CurrentClassIndex(0),
	CurrentPlanetAngle((float)ClassSelectClasses[0][2]),
	TargetPlanetAngle((float)ClassSelectClasses[0][2]),
	PlanetTurnTimeLeft(0),
	MoonAngle(0),
	Slider(NULL),
	SliderValue(0)
	// Flags (+0x13C): its own constructor (ui_class.h)

{
	InterfaceSortScopeClass sort(this);
	int i;
	for (i = 0; i < 14; i++) {
		Buttons[i] = NULL;
	}
	for (i = 0; i < 8; i++) {
		SkillGadgets[i] = NULL;
	}
	for (i = 0; i < 7; i++) {
		Models[i] = NULL;
	}
	CharacterView = View->Unknown_28();
	LoginTask = CharacterView->Get_Unknown14()->As_Login_Task();
	CharacterView->Unknown_67A250();
	CharacterView->Unknown_67ACE0(0);
	CharacterView->Unknown_67ACE0(1);
	CharacterView->Unknown_67AB20(0, "fe_class00");
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	CharacterView->Peek_Camera()->Set_Clip_Planes(10.0f, 10000.0f);
	if (CharacterView->ViewRObjs[1] == NULL) {
		CharacterView->Unknown_67AB20(1, "fe_class01");
		CharacterView->Unknown_67A290(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, -90.0f, -90.0f), 90.0f);
		CharacterView->Unknown_67B7A0(0);
		Unknown_577B80();
	}
	if (CharacterView->ViewRObjs[3] == NULL) {
		CharacterView->Unknown_67AB20(3, "comp00a");
		CharacterView->Unknown_67AB20(4, "FE_NAR_AGG");
	}
	CharacterView->Unknown_67B4F0(1);
	INI.Load("fa_fe_class00.ini");
	Unknown_BE67BC->Load("fa_fe_class00.ini");
	TheFontManager->Add(model);

	for (i = 0; i < 14; i++) {
		if (ClassSelectButtonNames[i][0] != NULL) {
			RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name(ClassSelectButtonNames[i][0]));  // NAME 2 builder
			Unknown_496AE0(sub.Peek(), 0);
			GadgetClass *&slot = Buttons[i]; slot = new UIMeshBttnClass(sub.Peek(), layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);  // NAME 1 [slot]: neutral
			Unknown64.Unknown_6870E0(slot, i + 1, View, 1, 0);
		}
	}

	for (i = 0; i < 8; i++) {
		if (ClassSelectSkillNames[i][0] != NULL) {
			RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name(ClassSelectSkillNames[i][0]));  // NAME 2 builder
			Unknown_496AE0(sub.Peek(), 0);
			SkillGadgets[i] = new UIMeshBttnClass(sub.Peek(), layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
			Unknown64.Unknown_6870E0(SkillGadgets[i], i + 0x11, View, 1, 0);
			if (ClassSelectSkillNames[i][1] != NULL) {
				FontSys *style = TheFontManager->Get_Style(ClassSelectSkillNames[i][1], model); ((RenderObjGadgetClass *)SkillGadgets[i])->Set_Font_Style(style);  // NAME 2 builder
			}
		}
	}

	Slider = new GadgetSlider(false, &layer);
	((GadgetSlider *)Slider)->Attach(Create_Peek(model), 0, 0);
	Unknown64.Unknown_6870E0(Slider, 0x1A, View, 1, 0);

	KeyList.Add(KernelEventClass(0x1B), (void *)0x10);
	KeyList.Add(KernelEventClass(0x0D), (void *)1);

	Enable_Buttons(true);

	for (i = 0; i < 9; i++) {
		if (ClassSelectClasses[i][0] == CharacterView->Unknown088.Race &&
		    ClassSelectClasses[i][1] == CharacterView->Unknown088.Profession) {
			CurrentClassIndex = i;
			break;
		}
	}

	TargetPlanetAngle = CurrentPlanetAngle = (float)ClassSelectClasses[CurrentClassIndex][2];
	CharacterView->Unknown_67C440(ClassSelectClasses[CurrentClassIndex][0], 1);
	Unknown_5779D0();
	Unknown_576A80();
	CharacterView->EnvironmentMapManager->Unknown_760770(100000, 1);
	CharacterView->Stop_Speech();

	if (!TutorialManagerClass::TheTutorialManager->Is_Completed("ClassSelectionIntro")) {
		Unknown_Dialog("1492_00_328se.mp3");
		TutorialManagerClass::TheTutorialManager->Set_Completed("ClassSelectionIntro");
	}

	bool back = LoginTask->Previous_Step == 4; if (!back && CurrentClassIndex == 0) {
		Unknown_Dialog("1492_00_344se.mp3");
		Unknown_Dialog("1492_00_345se.mp3");
		Unknown_Dialog("1492_00_346se.mp3");
	}

	GadgetClass::Get_Signal_Map().connect((GadgetClass *)NULL, this, &ClassSelectInterface::Unknown_577DA0);



	CharacterViewClass *cv = CharacterView; cv->ToolTip->NoDelayScale = true;
}

// @0x575220
ClassSelectInterface::~ClassSelectInterface()
{
	Unknown_576A60();
	Deactivate();
	Descriptions.clear();
	SkillDescriptions.clear();
	TheFontManager->Remove(CharacterView->Peek_Model());
	Unknown_BE67BC->Unload("fa_fe_class00.ini");
	CharacterView->Unknown_67A9B0(0);

	GadgetClass::Get_Signal_Map().disconnect((GadgetClass *)NULL, this, &ClassSelectInterface::Unknown_577DA0, FlashingGadgetEvent(NULL));



}

// @0x5754E0
void ClassSelectInterface::Update_Render()
{
	Update_Planet_Rotation();
	Unknown_577D30();
	Update_List_Slider();
	Unknown_577F20();
	Unknown_575CD0();
}

// key 7 alone sets the class under `!= 1` and returns in place (the others break to the end): the client's per-case ebx = 1
// @0x575660
bool ClassSelectInterface::Process_Input(int key)
{
	if (Flags.Unknown13C || Flags.Unknown13D || Flags.Unknown13E || Flags.Unknown13F || Flags.Unknown140 || Flags.Unknown141) {
		return(false);
	}
	GadgetClass *skill = NULL;
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Unknown1CC[1] = true;
			Unknown_575D50();
			LoginTask->Go_Next_Step();
			CharacterView->Stop_Speech();
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (LoginTask->Previous_Step == 1) {
				LoginTask->Set_Step(1, false);
			} else {
				LoginTask->Go_Back_Step();
			}
			CharacterView->Unknown_67ACE0(1);
			CharacterView->Unknown1CC[1] = true;
			CharacterView->Unknown1CC[3] = true;
			CharacterView->Unknown1CC[4] = true;
			CharacterView->Stop_Speech();
			return(true);
		case 3: {
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CurrentClassIndex = Unknown_5746C0(CurrentClassIndex, false);
			Unknown_5779D0();
			return(true);
		}
		case 4: {
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CurrentClassIndex = Unknown_5746C0(CurrentClassIndex, true);
			Unknown_5779D0();
			return(true);
		}
		case 5:
			break;
		case 16:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Unknown_67B270();
			Flags.Unknown13D = true;
			CharacterView->Stop_Speech();
			return(true);
		case 6:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 0) {
				break;
			}
			CurrentClassIndex = 0;
			Unknown_5779D0();
			return(true);
		case 7:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex != 1) {
				CurrentClassIndex = 1;
				Unknown_5779D0();
			}
			return(true);

		case 8:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 2) {
				break;
			}
			CurrentClassIndex = 2;
			Unknown_5779D0();
			return(true);
		case 9:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 3) {
				break;
			}
			CurrentClassIndex = 3;
			Unknown_5779D0();
			return(true);
		case 10:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 4) {
				break;
			}
			CurrentClassIndex = 4;
			Unknown_5779D0();
			return(true);
		case 11:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 5) {
				break;
			}
			CurrentClassIndex = 5;
			Unknown_5779D0();
			return(true);
		case 12:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 6) {
				break;
			}
			CurrentClassIndex = 6;
			Unknown_5779D0();
			return(true);
		case 13:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 7) {
				break;
			}
			CurrentClassIndex = 7;
			Unknown_5779D0();
			return(true);
		case 14:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			if (CurrentClassIndex == 8) {
				break;
			}
			CurrentClassIndex = 8;
			Unknown_5779D0();
			return(true);
		case 17:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[0];
			break;
		case 18:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[1];
			break;
		case 19:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[2];
			break;
		case 20:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[3];
			break;
		case 21:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[4];
			break;
		case 22:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[5];
			break;
		case 23:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[6];
			break;
		case 24:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			skill = SkillGadgets[7];
			break;
		default:
			return(false);
	}
	if (skill) {
		skill->Unknown2C_06 = 1;
	}
	return(true);
}

// Unknown_60 inlines it
// @0x575CD0
void ClassSelectInterface::Unknown_575CD0()
{
	if (CharacterView->Unknown_67B2B0()) {
		Flags.Unknown13D = false;
	}

	if (CharacterView->Unknown34->Active && !Flags.Unknown13D) {
		Flags.Unknown13D = true;
		Enable_Buttons(false);
		return;
	}
	if (!CharacterView->Unknown34->Active && Flags.Unknown13D) {
		Flags.Unknown13D = false;
		Enable_Buttons(true);
	}
}

// @0x575D50
void ClassSelectInterface::Unknown_575D50()
{
	AvatarDescriptionClass *desc = &CharacterView->Unknown088;
	CharacterView->Unknown088 = AvatarDescriptionClass(ClassSelectClasses[CurrentClassIndex][0], ClassSelectClasses[CurrentClassIndex][1], desc->Gender);
}

// @0x5760C0
void ClassSelectInterface::Enable_Buttons(bool arg)
{
	for (int i = 0; i < 14; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(arg);
			if (ClassSelectButtonNames[i][1]) {
				FontSys *font = TheFontManager->Get_Style(ClassSelectButtonNames[i][1], CharacterView->Peek_Model());  // NAME 2 builder
				if (font) {
					if (arg) {
						font->Set_Alpha(1.0f);
					} else {
						font->Set_Alpha(0.33f);
					}
				}
			}
		}
	}
	Buttons[4]->Enable(false);
	((RenderObjGadgetClass *)Buttons[4])->Unknown_8C(true);
	TheFontManager->Get_Style("skill_fe_class00", CharacterView->Peek_Model())->Set_Hidden(1);
}

// Unknown_5779D0 inlines it
// @0x5761D0
void ClassSelectInterface::Unknown_5761D0()
{
	FontSys *title = TheFontManager->Get_Style("title_fe_class00", CharacterView->Peek_Model());
	if (title) {
		title->Change_Text(ClassTitles[CurrentClassIndex][0], 0);
	}
	FontSys *subtitle = TheFontManager->Get_Style("subtitle_fe_class00", CharacterView->Peek_Model());
	if (subtitle) {
		subtitle->Change_Text(ClassTitles[CurrentClassIndex][1], 0);
	}
}

// the bit clear written in both branches (tail-merged): VC6 then keeps its mask in ebp, as the client
// @0x576270
void ClassSelectInterface::Unknown_576270()
{
	for (int i = 0; i < 8; i++) {
		if (SliderValue + i < (int)Descriptions.size()) {
			((RenderObjGadgetClass *)SkillGadgets[i])->FontStyle->Change_Text(Descriptions[SliderValue + i].c_str(), 0);
			SkillGadgets[i]->Set_ToolTip(SkillDescriptions[SliderValue + i].c_str());
			SkillGadgets[i]->Unknown2C_06 = 0;
		} else {
			((RenderObjGadgetClass *)SkillGadgets[i])->FontStyle->Change_Text("", 0);
			SkillGadgets[i]->Set_ToolTip("");
			SkillGadgets[i]->Unknown2C_06 = 0;
		}
	}
}
static inline RenderObjClass *Planet_Of(ClassSelectInterface *c) { return c->CharacterView->ViewRObjs[1]; }	// device (D302): inline-helper, holds 0x576AC0 (N36 2026-12-06: written out at the site residue 19, with the reads gone too 67)  // NAME 1 neutral [c 1]: (D10)
// 0xBDA908 (the description's "") is the pooled empty string literal
// @0x576360
void ClassSelectInterface::Update_Skill_Info()
{
	char section[64];
	char entry[64];
	_snprintf(section, sizeof(section), "CLASS-%d%d", ClassSelectClasses[CurrentClassIndex][0], ClassSelectClasses[CurrentClassIndex][1]);
	Descriptions.clear();
	SkillDescriptions.clear();
	int i = 0;
	while (true) {
		_snprintf(entry, sizeof(entry), "Info%d", i);
		if (INI.Find_Entry(section, entry) == NULL) {
			Setup_List_Slider(Descriptions.size());
			Unknown_576270();
			return;
		} else {
			StringClass text;
			StringClass tip;
			INI.Get_String(text, section, entry, " ");
			if (!text.Is_Empty()) {
				std::string name = (const char *)text;
				Descriptions.push_back(name);
				std::string key = name + " " + ClassTitles[CurrentClassIndex][0];	// NAME 3 agree qwen+sonnet
				if (INI.Find_Entry("SKILL_TOOL_TIPS", key.c_str()) != NULL) {
					INI.Get_String(tip, "SKILL_TOOL_TIPS", key.c_str(), " ");
				} else {
					INI.Get_String(tip, "SKILL_TOOL_TIPS", name.c_str(), " ");
				}
				std::string description = "";
				if (!tip.Is_Empty()) {
					description = (const char *)tip;
				}
				SkillDescriptions.push_back(description);
			}
		}
		i++;
	}
}

// @0x5767F0
void ClassSelectInterface::Unknown_5767F0()
{
	char section[64];
	char entry[64];
	char name[64];
	char bone[64];
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	_snprintf(section, sizeof(section), "CLASS-%d%d", ClassSelectClasses[CurrentClassIndex][0], ClassSelectClasses[CurrentClassIndex][1]);
	for (int i = 0; i < 7; i++) {
		if (Models[i]) {
			model->Remove_Sub_Object(Models[i].Peek());
			Models[i] = NULL;
		}
		_snprintf(entry, sizeof(entry), "Stat%d", i);
		if (INI.Find_Entry(section, entry) != NULL) {
			_snprintf(name, sizeof(name), "fe_stats%02d", INI.Get_Int(section, entry, 0));
			Models[i] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
			if (Models[i]) {
				_snprintf(bone, sizeof(bone), "stats%02d", i + 1);
				model->Add_Sub_Object_To_Bone(Models[i].Peek(), bone);
			}
		}
	}
}

// no code callers
// @0x576A40
void ClassSelectInterface::Unknown_576A40()
{
}

// Unknown_5779D0 and the destructor inline it
// @0x576A60
void ClassSelectInterface::Unknown_576A60()
{
	CharacterView->Unknown_67B320();
}

// the constructor inlines it
// @0x576A80
void ClassSelectInterface::Unknown_576A80()
{
	CharacterView->Unknown_67B390(ClassSelectClasses[CurrentClassIndex][0], ClassSelectClasses[CurrentClassIndex][1]);
}

// @0x576AC0
void ClassSelectInterface::Update_Planet_Rotation()
{


	float frame = (float)((float)WW3D::Get_Frame_Time() * 0.001f);
	Matrix3D tm(true);
	RefCountPtr<RenderObjClass> model = Create_Peek(Planet_Of(this));	// NAME 2 builder: the render object it peeks
	int bone = model->Get_Bone_Index("planet");
	Enable_Buttons(true); float angle;
	if (PlanetTurnTimeLeft > 0.0f) {
		Enable_Buttons(false);

		PlanetTurnTimeLeft -= frame;
		if (PlanetTurnTimeLeft < 0.0f) {
			CurrentPlanetAngle = TargetPlanetAngle;
			PlanetTurnTimeLeft = 0.0f;
			if (CurrentPlanetAngle > 360.0f) {
				CurrentPlanetAngle -= 360.0f;
			} else if (CurrentPlanetAngle < 0.0f) {
				CurrentPlanetAngle += 360.0f;
			}
			int idx = CurrentClassIndex; angle = CurrentPlanetAngle;
			CharacterView->Unknown_67B390(ClassSelectClasses[idx][0], ClassSelectClasses[idx][1]);
			CharacterView->Stop_Speech();
			switch (CurrentClassIndex) {
				case 0:
					CharacterView->Queue_Speech("1492_00_344se.mp3");
					CharacterView->Queue_Speech("1492_00_345se.mp3");
					CharacterView->Queue_Speech("1492_00_346se.mp3");
					break;
				case 2:
					CharacterView->Queue_Speech("1492_00_335se.mp3");
					CharacterView->Queue_Speech("1492_00_336se.mp3");
					CharacterView->Queue_Speech("1492_00_337se.mp3");
					break;
				case 3:
					CharacterView->Queue_Speech("1492_00_338se.mp3");
					CharacterView->Queue_Speech("1492_00_339se.mp3");
					CharacterView->Queue_Speech("1492_00_340se.mp3");
					break;
				case 5:
					CharacterView->Queue_Speech("1492_00_329se.mp3");
					CharacterView->Queue_Speech("1492_00_330se.mp3");
					CharacterView->Queue_Speech("1492_00_331se.mp3");
					break;
				case 6:
					CharacterView->Queue_Speech("1492_00_341se.mp3");
					CharacterView->Queue_Speech("1492_00_342se.mp3");
					CharacterView->Queue_Speech("1492_00_343se.mp3");
					break;
				case 8:
					CharacterView->Queue_Speech("1492_00_332se.mp3");
					CharacterView->Queue_Speech("1492_00_333se.mp3");
					CharacterView->Queue_Speech("1492_00_334se.mp3");
					break;
			}
		} else {
			float t = Unknown_77B7D0(PlanetTurnTimeLeft);	// NAME 3 agree qwen+sonnet
			angle = t * CurrentPlanetAngle + (1.0f - t) * TargetPlanetAngle;
		}
		angle /= 180.0f;
		tm.Rotate_Z(angle * WWMATH_PI);
	} else {
		angle = CurrentPlanetAngle / 180.0f;
		tm.Rotate_Z(angle * WWMATH_PI);
	}
	model->Capture_Bone(bone);
	model->Control_Bone(bone, tm, false);
	MoonAngle += frame * 0.33f;
	for (int i = 0; i < 9; i++) {
		Matrix3D moon(true);
		int moon_bone = model->Get_Bone_Index(Unknown_82F3C0(i));
		moon.Rotate_Z(MoonAngle);
		model->Capture_Bone(moon_bone);
		model->Control_Bone(moon_bone, moon, false);
	}
}

// @0x5779D0
void ClassSelectInterface::Unknown_5779D0()
{
	Unknown_576A60();
	Unknown_5761D0();
	Update_Skill_Info();
	Unknown_5767F0();
	CharacterView->Unknown_67C440(ClassSelectClasses[CurrentClassIndex][0], false);
	int angle = ClassSelectClasses[CurrentClassIndex][2];  // NAME 2 builder
	if ((float)angle != CurrentPlanetAngle) {
		int delta = (int)((float)angle - CurrentPlanetAngle);
		if (delta > 180) {
			delta -= 360;
		} else if (delta < -180) {
			delta += 360;
		}
		PlanetTurnTimeLeft = 1.0f;
		TargetPlanetAngle = (float)delta + CurrentPlanetAngle;
		SoundLibrary::Play_2D_Sound("planet_spin.wav", 2);
	}
	CharacterView->Stop_Speech();
}

// @0x577B80
void ClassSelectInterface::Unknown_577B80()
{
	RenderObjClass *robj = CharacterView->ViewRObjs[1];
	RefCountPtr<RenderObjClass> model = Create_Peek(robj);	// NAME 2 builder: the render object it peeks
	for (int i = 0; i < 9; i++) {
		char buf[64];
		_snprintf(buf, sizeof(buf), "%s03", Unknown_82F3C0(i));
		int bone = model->Get_Bone_Index(buf);
		for (int j = 0; j < model->Get_Num_Sub_Objects_On_Bone(bone); j++) {
			RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_On_Bone(j, bone));
			if (Unknown_B7DC8C[i]) {
				sub->Set_Hidden(1);
			} else {
				sub->Set_Hidden(0);
				Unknown_496DB0(sub.Peek());
			}
		}
	}
}





















































































































































































































// Unknown_60 inlines it
// @0x577D30
void ClassSelectInterface::Unknown_577D30()
{
	for (int i = 0; i < 9; i++) {
		if (Buttons[i + 5]) {
			if (CurrentClassIndex == i) {
				Buttons[i + 5]->IsSelected = 1;
				Buttons[i + 5]->Start_Flashing(0, 0);
			} else {
				Buttons[i + 5]->IsSelected = 0;
				Buttons[i + 5]->Stop_Flashing();
			}
		}
	}
}


// @0x577DA0
void ClassSelectInterface::Unknown_577DA0(FlashingGadgetEvent *event, GadgetClass *sender)
{
	FAIL_IF(!event)
		return;

	GadgetClass *gadget = event->Gadget;
	FAIL_IF(!gadget)
		return;

	if (gadget->Flash != NULL && gadget->Is_Mouse_Over()) {
		// the client's last test compares the gadget with +0x8C itself (cmp eax, [ecx+0x8C]), not a button
		if (gadget == Buttons[0] || gadget == Buttons[1] || gadget == Buttons[2] ||
		    gadget == Buttons[3] || gadget == Buttons[4] || gadget == (GadgetClass *)CurrentClassIndex) {
			SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
		}
	}
}


// Update_Skill_Info inlines it
// @0x577E70
void ClassSelectInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Unknown_577E70
{
	((GadgetSlider *)Slider)->Set_Range((float)count, 8.0f, true);
	int value = (int)((GadgetSlider *)Slider)->Value;
	if (SliderValue != value) {
		SliderValue = value;
		Unknown_576270();
	}
}


// Unknown_60 inlines it; Setup_List_Slider has the same code
// @0x577EE0
void ClassSelectInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Unknown_577EE0
{
	int value = (int)((GadgetSlider *)Slider)->Value;
	if (SliderValue != value) {
		SliderValue = value;
		Unknown_576270();
	}
}


// Unknown_60 inlines it
// @0x577F20
void ClassSelectInterface::Unknown_577F20()
{
	float x, y;
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 8; i++) {
		if (SkillGadgets[i] && !SkillGadgets[i]->Is_Over(x, y)) {
			SkillGadgets[i]->Unknown2C_06 = 0;
		}
	}
}





























































































// Unknown_60, every frame: the planet turned toward UnknownE8, the class's dialog when it arrives, the moons
















































































