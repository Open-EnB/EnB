// Earth & Beyond client (reconstruction): app\Client\ui_shard.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <vector>
#include <list>
#include <string>
#include "sclient.h"
#include "ui_shard.h"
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
#include "charview.h"
#include "avatar.h"
#include "gadget.h"
#include "gd_robj.h"
#include "textgadg.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "..\shared\ro_funcs.h"
#include <utility>
#include "..\shared\auth_product.h"
// The control keys event the constructor registers (0x10 bytes) and what InterfaceMemberClass +0x4C is (as ui_class.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass












#include "..\shared\unknown_4be9d0.h"	// 0x4BE9D0: a name turned into another

static const char *Unknown_B8901C[11] = { "button_shard00", "button_shard01", "button_shard02", "button_shard03", "button_shard04", "button_shard05", "skip", "name", "button_cancel", "exit", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B89048[11] = { "Galaxy00_fe02a", "Galaxy01_fe02a", "Galaxy02_fe02a", "Galaxy03_fe02a", "Galaxy04_fe02a", "Galaxy05_fe02a", "Skip_fe02a", "Name_fe02a", "Accept_fe02a", "Back_fe02a", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B89074[7] = { "Pop00_fe02a", "Pop01_fe02a", "Pop02_fe02a", "Pop03_fe02a", "Pop04_fe02a", "Pop05_fe02a", NULL };	// NAME 1: neutral (D10)
static const char *Arrow_Names[3] = { "button_up", "button_down", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B89090: neutral (D10)
static const char *Default_Name_Text = "Click to set Name";	// NAME 3 agree qwen+sonnet; was Unknown_B8909C: neutral (D10)
static char Unknown_BDA908[1];						// 0xBDA908 (.bss: an empty row's text)  // NAME 1: neutral (D10)


// The camera read through the inline CharacterViewClass::Peek_Camera: the client loads it into eax and copies it to
// ecx (a member read straight into ecx does not).


// @0x615A50
ShardInterface::ShardInterface(UIViewClass *view, LayerClass &layer) :	// NAME 5 thunk confirmed [view 2 builder, layer 2 builder]: ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	InterfaceMemberClass(view, layer.Peek_Scene()),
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
	CharacterView = View->Unknown_28();
	LoginTask = CharacterView->Unknown14->As_Login_Task();
	InterfaceSortScopeClass sort(this);
	CharacterView->Unknown_67A250();
	CharacterView->Unknown_67AB20(0, "FE02A");
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	CharacterView->Peek_Camera()->Set_Clip_Planes(1.0f, 1000.0f);
	int step = LoginTask->Previous_Step;
	if (step == 2) {
		CharacterView->Unknown_67AB20(3, "comp00a");
		CharacterView->Unknown_67C440(CharacterView->Unknown088.Race, 1);
		CharacterView->Unknown_67AB20(4, "FE_NAR_AGG");
		CharacterView->Unknown_67B4F0(0);
	}
	CharacterView->Create_Narrator();
	if (CharacterView->NarratorRObj->Is_Avatar_Hidden()) {
		CharacterView->Unknown_67A8D0(0);
	}
	Unknown_BE67BC->Load("fa_fe02a.ini");
	TheFontManager->Add(model);
	for (i = 0; i < 10; i++) {
		RenderObjClass *sub = model->Get_Sub_Object_By_Name(Unknown_B8901C[i]);
		Unknown_496AE0(sub, 0);
		Buttons[i] = new UIMeshBttnClass(sub, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, View, 1, 1);
		sub->Release_Ref();
	}
	for (i = 0; i < 2; i++) {
		RenderObjClass *sub = model->Get_Sub_Object_By_Name(Arrow_Names[i]);
		Unknown_496AE0(sub, 0);
		Arrows[i] = new UIMeshBttnClass(sub, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Arrows[i], i + 13, View, 1, 1);
		sub->Release_Ref();
	}
	NameGadget = new FontSysEditGadget(this, 0x14, "Name_fe02a", model, TextGadgetFlags | Unknown_B08CAC, 0);
	NameGadget->Set_String(Default_Name_Text, 0);
	NameGadget->Unknown_28(&layer);
	Unknown64.Unknown_6870E0(NameGadget, 15, View, 1, 1);
	KeyList.Add(KernelEventClass(0x1B), (void *)12);
	KeyList.Add(KernelEventClass(0x0D), (void *)9);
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
void ShardInterface::Update_Render()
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
			if (NameGadget->Get_Text_Length() != 0 && strcmp(NameGadget->Get_String(), Default_Name_Text) != 0) {
				NameSet = true;
				Unknown_617660(true);
				Enable_Buttons();
			}
		}
	}
	Unknown_616A10();
	if (NameGadget) {
		if (NameGadget->Active) {
			NameGadget->Set_String(Unknown_4BE9D0(NameGadget->Get_String()).c_str(), 0);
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
			NameGadget->Activate(true);
			NameGadget->Set_String(NULL, 0);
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
				NameGadget->Activate(false);
				Disable_Buttons();
				char name[0x14];
				NameGadget->Unknown_6AA340(name, sizeof(name), NULL, NULL, NULL, false);
				CharacterView->Unknown088.Set_First_Name(name, true);
				LoginTask->Unknown_48(&CharacterView->Unknown088, &CharacterView->ShipDesc, Unknown_617A10(), SkipTutorial);
				UnknownE8 = true;
			}
			return true;

		case 10:
			ExitMode = 10;
			if (CharacterView->Unknown_67AD30(0, "FE02A.FE02A-1")) {
				CharacterView->Unknown_67AE60(0);
			}
			NameGadget->Activate(false);
			NarratorOutroRunning = true;
			CharacterView->NarratorRObj->Stop_Tutorial();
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


static inline void Clear_Result(LoginTaskClass *task) { task->Unknown0020 = 0; task->Error = 0; }	// device (D302): inline-helper, holds 0x616A10 (written out at both sites: residue 8; DV5)	// NAME 3 agree qwen+sonnet [task 2]: neutral (D10): the client loads the task once for both stores

// @0x616A10
void ShardInterface::Unknown_616A10()
{
	if (NarratorIntroRunning && CharacterView->Unknown_67AEA0(0)) {
		NarratorIntroRunning = false;
		Enable_Buttons();
		CharacterView->NarratorRObj->Start_Tutorial("ChooseShard", false);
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
			NameGadget->Set_String(Default_Name_Text, 0);
			Unknown_617660(false);
			NameSet = false;
			switch (LoginTask->Error) {
				case 8: CharacterView->NarratorRObj->Start_Tutorial("NameTaken", true); break;
				case 9: CharacterView->NarratorRObj->Start_Tutorial("NameWithNumbers", true); break;
				case 10: CharacterView->NarratorRObj->Start_Tutorial("NameTooShort", true); break;
				case 11: CharacterView->NarratorRObj->Start_Tutorial("NameNoVowels", true); break;
				case 12: CharacterView->NarratorRObj->Start_Tutorial("NameRepeatCharacters", true); break;
				case 13: CharacterView->NarratorRObj->Start_Tutorial("NameRestricted", true); break;
			}
			Clear_Result(LoginTask);
		} else {
			if (LoginTask->Unknown001D) {
				Clear_Result(LoginTask);
				CharacterView->NarratorRObj->Start_Tutorial("AllGood", true);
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
			Buttons[row]->IsSelected = 0;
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
			Buttons[row]->IsSelected = 1;
		} else {
			Buttons[row]->Stop_Flashing();
			Buttons[row]->IsSelected = 0;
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
			Buttons[row]->IsSelected = 0;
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


// 0x6177F5 skips keys equal to the current population. The insertion at 0x617887 can invalidate both iterators.
// 0x61788C advances the list after the two stack copies. The list destructor calls postincrement at 0x6178D9.
// @0x6176F0
void ShardInterface::Unknown_6176F0()
{
	SortedGalaxies.clear();
	std::list<GalaxyInfoClass> galaxies(LoginTask->Galaxies);	// NAME 2 builder: 0x617736 takes a snapshot of +0xF6C
	if (galaxies.begin() != galaxies.end()) {
		std::list<GalaxyInfoClass>::iterator it = galaxies.begin();	// NAME 2 builder: ebp at 0x617781
		do {
			{
				GalaxyInfoClass galaxy = *it;	// NAME 2 builder: the first copy at 0x61778B
				typedef std::vector<GalaxyInfoClass>::iterator GalaxyIterator;	// NAME 2 builder: 0x6177F7 advances by 0x60
				GalaxyIterator first = SortedGalaxies.begin();	// NAME 2 builder: 0x6177E2 loads +0xDC first
				std::pair<GalaxyIterator, GalaxyIterator> range(first, SortedGalaxies.end());	// NAME 2 builder: eax and ecx at 0x6177EE
				while (range.first != range.second && (unsigned int)range.first->Unknown54 <= (unsigned int)galaxy.Unknown54) {
					range.first++;
				}
				GalaxyInfoClass entry(galaxy);	// NAME 2 builder: 0x617805 addresses the second copy
				if (entry.Unknown5C != 0) SortedGalaxies.insert(range.first, entry);
			}
			it++;
		} while (it != galaxies.end());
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
**	0x615A50-0x617AF0 (then the vector<GalaxyInfoClass> members it instantiates, 0x617B20-0x618050). __FILE__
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
