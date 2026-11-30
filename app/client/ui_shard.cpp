// Earth & Beyond client (reconstruction): app\Client\ui_shard.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <vector>
#include <list>
#include <string>
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "camera.h"
#include "layer.h"
#include "assetmgr.h"
#include "texture.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\shared\avatar_desc.h"
#include "..\audio\soundlib.h"
#include "tutorial_manager.h"
#include "ui_shard.h"
#include "charview.h"
#include "avatar.h"
#include "gadget.h"
#include "gd_robj.h"
#include "textgadg.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "fontmanager.h"
#include "fontdatabase.h"
extern FontManagerClass *TheFontManager;
extern const int TextGadgetFlags;					// 0xB08C9C (8: or'ed with textgadg.h's Unknown_B08CAC for the name's gadget)  // NAME 3 agree qwen+sonnet [TheFontManager 1 neutral]; was Unknown_B08C9C: neutral (D10) / 0xBE67C4
#include "..\shared\auth_product.h"
// The control keys event the constructor registers (0x10 bytes) and what InterfaceClass +0x4C is (as ui_class.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp)
bool Unknown_495FD0(RenderObjClass *robj, TextureClass *texture, int stage);	// 0x495FD0 (ro_funcs.cpp, cdecl): the texture onto the model  // NAME 3 agree qwen+sonnet [robj, texture, stage]; was unknown: as ui_manu.cpp's
#include "..\shared\unknown_4be9d0.h"	// 0x4BE9D0: a name turned into another

static const char *Unknown_B8901C[] = { "button_shard00", "button_shard01", "button_shard02", "button_shard03", "button_shard04", "button_shard05", "skip", "name", "button_cancel", "exit" };	// NAME 1: neutral (D10)
static const char *Unknown_B89048[] = { "Galaxy00_fe02a", "Galaxy01_fe02a", "Galaxy02_fe02a", "Galaxy03_fe02a", "Galaxy04_fe02a", "Galaxy05_fe02a", "Skip_fe02a", "Name_fe02a", "Accept_fe02a", "Back_fe02a" };	// NAME 1: neutral (D10)
static const char *Unknown_B89074[] = { "Pop00_fe02a", "Pop01_fe02a", "Pop02_fe02a", "Pop03_fe02a", "Pop04_fe02a", "Pop05_fe02a" };	// NAME 1: neutral (D10)
static const char *Arrow_Names[] = { "button_up", "button_down" };	// NAME 3 agree qwen+sonnet; was Unknown_B89090: neutral (D10)
static const char *Default_Name_Text = "Click to set Name";	// NAME 3 agree qwen+sonnet; was Unknown_B8909C: neutral (D10)
static char Unknown_BDA908[1];						// 0xBDA908 (.bss: an empty row's text)  // NAME 1: neutral (D10)


// The camera read through an inline accessor: the client loads it into eax and copies it to ecx (a member read
// straight into ecx does not).
static inline CameraClass *Camera_Of(CharacterViewClass *view) { return(view->Unknown068); }	// NAME 1: neutral (D10)

// @0x615A50
ShardInterface::ShardInterface(UIViewClass *view, LayerClass *layer) :
	InterfaceClass(view, (int)layer->Peek_Scene()),
	CharacterView(NULL),
	LoginTask(NULL),
	FirstRow(0),
	ShardSelection(-1),
	ExitMode(0),
	NameGadget(NULL),
	NameSet(false),
	SkipTutorial(false),
	Unknown9E(false),
	UnknownD0(false),
	QuitBoxUp(false),
	NarratorIntroRunning(false),
	NarratorOutroRunning(false),
	UnknownD4(false),
	UnknownD5(false),
	UnknownE8(false)
{
	int i;
	for (i = 0; i < 10; i++) {
		Buttons[i] = NULL;
	}
	Arrows[0] = NULL;
	Arrows[1] = NULL;
	CharacterView = (CharacterViewClass *)View->Unknown_28();
	LoginTask = (LoginTaskClass *)CharacterView->Unknown14->Unknown_08();
	InterfaceSortScopeClass sort(this);
	CharacterView->Unknown_67A250();
	CharacterView->Unknown_67AB20(0, "FE02A");
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	Camera_Of(CharacterView)->Set_Clip_Planes(1.0f, 1000.0f);
	int step = LoginTask->Previous_Step;
	if (step == 2) {
		CharacterView->Unknown_67AB20(3, "comp00a");
		CharacterView->Unknown_67C440(CharacterView->Unknown088.Race, 1);
		CharacterView->Unknown_67AB20(4, "FE_NAR_AGG");
		CharacterView->Unknown_67B4F0(0);
	}
	CharacterView->Create_Narrator();
	if (CharacterView->NarratorRObj->Unknown_7863E0()) {
		CharacterView->Unknown_67A8D0(0);
	}
	Unknown_BE67BC->Load("fa_fe02a.ini");
	TheFontManager->Add(model);
	for (i = 0; i < 10; i++) {
		RenderObjClass *sub = model->Get_Sub_Object_By_Name(Unknown_B8901C[i]);
		Unknown_496AE0(sub, 0);
		Buttons[i] = new ButtonGadgetClass(sub, *layer, 0x55, 3);
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, View, 1, 1);
		sub->Release_Ref();
	}
	for (i = 0; i < 2; i++) {
		RenderObjClass *sub = model->Get_Sub_Object_By_Name(Arrow_Names[i]);
		Unknown_496AE0(sub, 0);
		Arrows[i] = new ButtonGadgetClass(sub, *layer, 0x55, 3);
		Unknown64.Unknown_6870E0(Arrows[i], i + 13, View, 1, 1);
		sub->Release_Ref();
	}
	NameGadget = new UnknownTextGadgetClass(this, 0x14, "Name_fe02a", model, TextGadgetFlags | Unknown_B08CAC, 0);
	NameGadget->Set_Text(Default_Name_Text, 0);
	NameGadget->Unknown_28(layer);
	Unknown64.Unknown_6870E0(NameGadget, 15, View, 1, 1);
	((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x1B), (void *)12);
	((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x0D), (void *)9);
	Unknown_6176F0();
	if (CharacterView->Unknown_67AD30(0, "FE02A.FE02A-1")) {
		CharacterView->Unknown_67AE20(0);
	}
	SoundLibrary::Play_2D_Sound("fontshoosh.wav", 2);
	NarratorIntroRunning = true;
	Disable_Buttons();
	LoginTaskClass *task = LoginTask;
	task->Unknown0020 = 0;
	task->Error = 0;
	Unknown9E = TutorialManagerClass::TheTutorialManager->Read_Completed_File(true);
}


// @0x616090
ShardInterface::~ShardInterface()
{
	Deactivate();
	int i;
	for (i = 0; i < 10; i++) {
		if (Buttons[i]) {
			GadgetClass::Destroy(Buttons[i]);
			Buttons[i] = NULL;
		}
	}
	for (i = 0; i < 2; i++) {
		if (Arrows[i]) {
			GadgetClass::Destroy(Arrows[i]);
			Arrows[i] = NULL;
		}
	}
	if (NameGadget) {
		GadgetClass::Destroy(NameGadget);
		NameGadget = NULL;
	}
	TheFontManager->Remove(CharacterView->Peek_Model());
	Unknown_BE67BC->Unload("fa_fe02a.ini");
	CharacterView->Unknown_67A9B0(0);
}


// (0x616220: exact once 0x617660 names its robj local, 2026-11-28)
// @0x616220
void ShardInterface::Unknown_60()
{
	if (!UnknownD0 && !QuitBoxUp && !NarratorIntroRunning && !NarratorOutroRunning && !UnknownD4 && !UnknownD5 && !UnknownE8) {
		if (Buttons[8]->Is_Enabled()) {
			if (NameGadget->Get_Text_Length() == 0) {
				NameSet = false;
				Unknown_617660(false);
				Enable_Buttons();
			}
		}
		if (!Buttons[8]->Is_Enabled()) {
			if (NameGadget->Get_Text_Length() != 0 && strcmp(NameGadget->Get_Text(), Default_Name_Text) != 0) {
				NameSet = true;
				Unknown_617660(true);
				Enable_Buttons();
			}
		}
	}
	Unknown_616A10();
	if (NameGadget) {
		if (NameGadget->Active) {
			NameGadget->Set_Text(Unknown_4BE9D0(NameGadget->Get_Text()).c_str(), 0);
		}
		NameGadget->Update();
	}
}


// @0x6164E0
bool ShardInterface::Process_Input(int key)
{
	if (UnknownD0 || QuitBoxUp || NarratorIntroRunning || NarratorOutroRunning || UnknownD4 || UnknownD5 || UnknownE8) {
		return false;
	}
	SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
	switch (key) {
		case 8:
			NameGadget->Unknown_74(true);
			NameGadget->Set_Text(NULL, 0);
			NameSet = false;
			Unknown_617660(false);
			Enable_Buttons();
			return true;

		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			Unknown_6179D0(key - 1);
			return true;

		case 13:
			Scroll_Up();
			return true;

		case 14:
			Scroll_Down();
			return true;

		case 9:
			if (NameSet && ShardSelection >= 0 && ShardSelection < (int)SortedGalaxies.size() && !UnknownE8) {
				ExitMode = 9;
				NameGadget->Unknown_74(false);
				Disable_Buttons();
				char name[0x14];
				NameGadget->Unknown_6AA340(name, sizeof(name), NULL, NULL, NULL, false);
				CharacterView->Unknown088.Set_First_Name(name, true);
				LoginTask->Unknown_48(&CharacterView->Unknown088, &CharacterView->Unknown244, Unknown_617A10(), SkipTutorial);
				UnknownE8 = true;
			}
			return true;

		case 10:
			ExitMode = 10;
			if (CharacterView->Unknown_67AD30(0, "FE02A.FE02A-1")) {
				CharacterView->Unknown_67AE60(0);
			}
			NameGadget->Unknown_74(false);
			NarratorOutroRunning = true;
			CharacterView->NarratorRObj->Unknown_784E00();
			CharacterView->Unknown_67A8D0(1);
			Disable_Buttons();
			return true;

		case 12:
			CharacterView->Unknown_67B270();
			QuitBoxUp = true;
			return true;

		case 7:
			Unknown_617AA0();
			return true;
	}
	return false;
}


static inline void Clear_Result(LoginTaskClass *task) { task->Unknown0020 = 0; task->Error = 0; }	// NAME 3 agree qwen+sonnet: neutral (D10): the client loads the task once for both stores

// @0x616A10
void ShardInterface::Unknown_616A10()
{
	if (NarratorIntroRunning && CharacterView->Unknown_67AEA0(0)) {
		NarratorIntroRunning = false;
		Enable_Buttons();
		CharacterView->NarratorRObj->Unknown_784C90("ChooseShard", false);
	}
	if (CharacterView->NarratorRObj->Is_Tutorial_Done("AllGood")) {
		if (CharacterView->Unknown_67AD30(0, "FE02A.FE02A-2")) {
			CharacterView->Unknown_67AE20(0);
		}
		SoundLibrary::Play_2D_Sound("fontshoosh.wav", 2);
		NarratorOutroRunning = true;
		CharacterView->Unknown_67A8D0(1);
	}
	if (NarratorOutroRunning && CharacterView->Unknown_67AEA0(0)) {
		NarratorOutroRunning = false;
		if (ExitMode == 10) {
			if (LoginTask->Previous_Step == 2) {
				LoginTask->Set_Step(2, false);
				CharacterView->Remove_Narrator();
			} else {
				LoginTask->Go_Back_Step();
				CharacterView->Remove_Narrator();
			}
		} else if (ExitMode == 9) {
			LoginTask->Go_Next_Step();
			TutorialManagerClass::TheTutorialManager->Write_Completed_File();
		}
	}
	if (LoginTask->Unknown0020 != 0) {
		if (LoginTask->Unknown0020 != 1) {
			NameGadget->Set_Text(Default_Name_Text, 0);
			Unknown_617660(false);
			NameSet = false;
			switch (LoginTask->Error) {
				case 8: CharacterView->NarratorRObj->Unknown_784C90("NameTaken", true); break;
				case 9: CharacterView->NarratorRObj->Unknown_784C90("NameWithNumbers", true); break;
				case 10: CharacterView->NarratorRObj->Unknown_784C90("NameTooShort", true); break;
				case 11: CharacterView->NarratorRObj->Unknown_784C90("NameNoVowels", true); break;
				case 12: CharacterView->NarratorRObj->Unknown_784C90("NameRepeatCharacters", true); break;
				case 13: CharacterView->NarratorRObj->Unknown_784C90("NameRestricted", true); break;
			}
			Clear_Result(LoginTask);
		} else {
			if (LoginTask->Unknown001D) {
				Clear_Result(LoginTask);
				CharacterView->NarratorRObj->Unknown_784C90("AllGood", true);
			}
		}
	}
	if (CharacterView->Unknown_67B2B0()) {
		UnknownE8 = false;
	}
	if (CharacterView->Unknown34->Active && !QuitBoxUp) {
		QuitBoxUp = true;
		Disable_Buttons();
	} else if (!CharacterView->Unknown34->Active && QuitBoxUp) {
		QuitBoxUp = false;
		Enable_Buttons();
		UnknownE8 = false;
	}
}


// @0x616DA0
void ShardInterface::Unknown_616DA0()
{
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	char name[32];
	char text[32];
	int row;	// NAME 3 agree qwen+sonnet
	if ((int)SortedGalaxies.size() <= FirstRow) {
		for (row = 0; row < 6; row++) {
			sprintf(name, "Galaxy%02d_fe02a", row);
			TheFontManager->Set_Text(name, Unknown_BDA908, model, 0);
			sprintf(name, "Pop%02d_fe02a", row);
			TheFontManager->Set_Text(name, Unknown_BDA908, model, 0);
			Buttons[row]->Stop_Flashing();
			Buttons[row]->Unknown2C_0B = 0;
		}
		Update_Arrows();
		return;
	}
	row = 0;
	for (int index = FirstRow; index < (int)SortedGalaxies.size() && row < 6; row++, index++) {
		sprintf(name, "Galaxy%02d_fe02a", row);
		TheFontManager->Set_Text(name, SortedGalaxies[index].Name, model, 0);
		sprintf(name, "Pop%02d_fe02a", row);
		float capacity = (float)(unsigned int)SortedGalaxies[index].Unknown58 * 0.9f;
		if (capacity == 0.0f) {
			capacity = 1.0f;
		}
		float full = ((float)(unsigned int)SortedGalaxies[index].Unknown54 / capacity) * 100.0f;
		if (full >= 100.0f) {
			_snprintf(text, sizeof(text), "FULL");
		} else {
			_snprintf(text, sizeof(text), "%.0f%% full", (double)full);
		}
		TheFontManager->Set_Text(name, text, model, 0);
		if (ShardSelection == row + FirstRow) {
			Buttons[row]->Start_Flashing(false, NULL);
			Buttons[row]->Unknown2C_0B = 1;
		} else {
			Buttons[row]->Stop_Flashing();
			Buttons[row]->Unknown2C_0B = 0;
		}
	}
	if (row < 6) {
		int count = 6 - row;
		do {
			sprintf(name, "Galaxy%02d_fe02a", row);
			TheFontManager->Set_Text(name, Unknown_BDA908, model, 0);
			sprintf(name, "Pop%02d_fe02a", row);
			TheFontManager->Set_Text(name, Unknown_BDA908, model, 0);
			Buttons[row]->Stop_Flashing();
			Buttons[row]->Unknown2C_0B = 0;
			row++;
		} while (--count != 0);
	}
	Update_Arrows();
}


// @0x617190
void ShardInterface::Update_Arrows()
{
	if (FirstRow == 0) {
		Arrows[0]->Enable(false);
		((RenderObjGadgetClass *)Arrows[0])->Unknown_8C(true);
	} else {
		Arrows[0]->Enable(true);
		((RenderObjGadgetClass *)Arrows[0])->Unknown_8C(false);
	}
	if (FirstRow >= (int)SortedGalaxies.size() - 6) {
		Arrows[1]->Enable(false);
		((RenderObjGadgetClass *)Arrows[1])->Unknown_8C(true);
	} else {
		Arrows[1]->Enable(true);
		((RenderObjGadgetClass *)Arrows[1])->Unknown_8C(false);
	}
}


// @0x617270
void ShardInterface::Scroll_Up()
{
	if (FirstRow != 0) {
		FirstRow--;
		Unknown_616DA0();
	}
}


// @0x6172A0
void ShardInterface::Scroll_Down()
{
	if (FirstRow < (int)SortedGalaxies.size() - 6) {
		FirstRow++;
		Unknown_616DA0();
	}
}


// @0x617310
void ShardInterface::Enable_Buttons()
{
	int i;
	for (i = 0; i < 10; i++) {
		if ((i != 6 || Unknown9E) && Buttons[i] != NULL) {
			Buttons[i]->Enable(true);
			TheFontManager->Get_Style(Unknown_B89048[i], CharacterView->Peek_Model())->Set_Alpha(1.0f);
		}
	}
	for (i = 0; i < 6; i++) {
		FontSys *pop = TheFontManager->Get_Style(Unknown_B89074[i], CharacterView->Peek_Model());
		if (FirstRow + i >= (int)SortedGalaxies.size()) {
			Buttons[i]->Enable(false);
			pop->Set_Hidden(1);
		} else {
			pop->Set_Hidden(0);
		}
	}
	NameGadget->Text->Set_Alpha(1.0f);
	for (i = 0; i < 2; i++) {
		if (Arrows[i]) {
			Arrows[i]->Enable(true);
		}
	}
	if (NameSet && ShardSelection >= 0 && ShardSelection < (int)SortedGalaxies.size()) {
		return;
	}
	Buttons[8]->Enable(false);
	TheFontManager->Get_Style("Accept_fe02a", CharacterView->Peek_Model())->Set_Alpha(0.33f);
}


// @0x617540
void ShardInterface::Disable_Buttons()
{
	int i;
	for (i = 0; i < 10; i++) {
		if (Buttons[i] != NULL) {
			Buttons[i]->Enable(false);
			TheFontManager->Get_Style(Unknown_B89048[i], CharacterView->Peek_Model())->Set_Alpha(0.33f);
		}
	}
	for (i = 0; i < 6; i++) {
		TheFontManager->Get_Style(Unknown_B89074[i], CharacterView->Peek_Model())->Set_Alpha(0.33f);
	}
	NameGadget->Text->Set_Alpha(0.33f);
	for (i = 0; i < 2; i++) {
		if (Arrows[i]) {
			Arrows[i]->Enable(false);
		}
	}
}


// @0x617660
void ShardInterface::Unknown_617660(bool named)
{
	TextureClass *texture;
	if (named) {
		texture = WW3DAssetManager::Get_Instance()->Get_Texture("co0102nw_gd.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true);
	} else {
		texture = WW3DAssetManager::Get_Instance()->Get_Texture("co0102nw.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true);
	}
	if (texture) {
		RenderObjClass *robj = ((RenderObjGadgetClass *)Buttons[7])->RObj; Unknown_495FD0(robj, texture, 0);	// (robj local: 0x616220's two inlined copies load it into eax as the client does)
		texture->Release_Ref();
	}
}


// The four dead size() reads spend VC6's inline budget so that clear()'s erase and insert(at, 1, x) stay out of
// line (0x617F70, 0x617B70) as in the client (workflow.md 3.1: 4 or 5 reads match, 2-3 or 6 do not).
// @0x6176F0
void ShardInterface::Unknown_6176F0()
{
	SortedGalaxies.clear();
	SortedGalaxies.size();
	SortedGalaxies.size();
	SortedGalaxies.size();
	SortedGalaxies.size();
	std::list<LoginGalaxyClass> galaxies(LoginTask->Galaxies);
	for (std::list<LoginGalaxyClass>::iterator it = galaxies.begin(); it != galaxies.end(); it++) {
		LoginGalaxyClass galaxy = *it;
		std::vector<LoginGalaxyClass>::iterator at = SortedGalaxies.begin();
		while (at != SortedGalaxies.end() && (unsigned int)at->Unknown54 <= (unsigned int)galaxy.Unknown54) {
			at++;
		}
		LoginGalaxyClass entry(galaxy);
		if (entry.Unknown5C != 0) {
			SortedGalaxies.insert(at, 1, entry);
		}
	}
	Unknown_616DA0();
}


// @0x6179D0
void ShardInterface::Unknown_6179D0(int row)
{
	ShardSelection = FirstRow + row;
	Unknown_616DA0();
	Enable_Buttons();
}





































































































































































// @0x617A10
int ShardInterface::Unknown_617A10()
{
	FAIL_IF(ShardSelection < 0 || ShardSelection >= (int)SortedGalaxies.size()) return -1;
	return SortedGalaxies[ShardSelection].ID;
}


// @0x617AA0
void ShardInterface::Unknown_617AA0()
{
	SkipTutorial = !SkipTutorial;
	FontSys *skip = TheFontManager->Get_Style("Skip_fe02a", CharacterView->Peek_Model());
	if (skip) {
		if (SkipTutorial) {
			skip->Change_Text("Skipping Beginner Tutorial", 0);
			return;
		}
		skip->Change_Text("Playing with Beginner Tutorial", 0);
	}
}


/*
**	Notes
**
**	The galaxy select window of character creation (the character view's mode 5, LoginTaskClass step 5), client
**	0x615A50-0x617AF0 (then the vector<LoginGalaxyClass> members it instantiates, 0x617B20-0x618050). __FILE__
**	'e:\build\beta\G\app\Client\ui_shard.cpp' (0xB89390) from the FAIL_IF of 0x617A10 (line 707), inlined in the
**	Accept of slot +0x68. Functional (D64) for the POC client: written from the saved pseudocode and the
**	disassembly; the FAIL_IF sits on the client's line 707 through the blank lines above 0x617A10 (D25).
**
**	The Accept (event 9; its button is the model's 'button_cancel') names the character view's avatar (+0x88,
**	AvatarDescriptionClass::Set_First_Name with the text gadget's 0x14 characters) and calls LoginTaskClass slot +0x48
**	(0x7689E0) with the view's avatar, its ship (+0x244), the picked galaxy's ID and the tutorial skip: the
**	GlobalCreateCharacterPacketClass (opcode 114) on the global connection. The answer comes back through the
**	task's +0x20 (1: approved, then +0x1D) or its error +0x1090 (8-13: the narrator's 'NameTaken' ...).
**
**	Event ids: rows 1-6, skip 7, name 8, Accept 9, back 10 ('exit'), quit 12 (escape), up 13, down 14; the
**	name's text gadget 15; enter is 9.
*/
