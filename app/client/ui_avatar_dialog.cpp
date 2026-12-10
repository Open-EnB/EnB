// Earth & Beyond client (reconstruction): app\client\ui_avatar_dialog.cpp, the avatar dialog over the cockpit
// ('TLI01A'). The client's asserts name the file. The asserts sit on the client's lines (D25). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "ui_avatar_dialog.h"
#include "sclient.h"
#include "client.h"
#include "ui_mesh.h"
#include "avatar.h"
#include "avatar_pip.h"
#include "gd_uimesh.h"
#include "gd_robj.h"
#include "gd_uiback.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "rendobj.h"
#include "..\audio\soundlib.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\split_string_font.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"



// (0x552FC0 reads the environment maps through SpaceClientClass::Peek_Environment_Map_Manager)
// The buttons Unknown_54 makes (ids 1-9): their models' names and their font styles (0xB7AD28 / 0xB7AD54; entry 0 "not used": the client's .data holds it before MORE)
static const char *Unknown_B7AD28[11] = { "not used", "MORE", "SKILL", "TRADE", "EXIT", "ANSWER00", "ANSWER01", "ANSWER02", "ANSWER03", "ANSWER04", NULL };	// NAME 1: neutral (D10); was Unknown_B7AD2C
static const char *Unknown_B7AD54[9] = { "More_TLI01A_AV", "Skill_TLI01A_AV", "Trade_TLI01A_AV", NULL, "WRAP_Answer00_TLI01A_AV", "WRAP_Answer01_TLI01A_AV", "WRAP_Answer02_TLI01A_AV", "WRAP_Answer03_TLI01A_AV", "WRAP_Answer04_TLI01A_AV" };	// 0xB7AD54: nine entries (One_Time reads [id - 1] for id 1 .. 9; the section ends 0xB7AD78)  // NAME 1 neutral: the gadgets' text names by id - 1; placeholder kept (D10)

// 0x551FB0
AvatarDialogInterface::AvatarDialogInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	MeshInterfaceClass(new UIMeshClass("TLI01A", true), client),
	Pip(NULL),
	State(UI_CLOSED),
	Answer(-1),
	Unknown0E0(false),
	Split(NULL),
	Text("")
{
	memset(Buttons, 0, sizeof(Buttons));
	for (int i = 0; i < NUM_ANSWERS; i++) {
		Answers[i] = "";
		Replies[i] = "";
	}
	for (int j = 0; j < 6; j++) {
		Talk[j] = NULL;
	}
	Unknown_BE67BC->Load("fc_TLI01A.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}




























// 0x552310
AvatarDialogInterface::~AvatarDialogInterface()
{
	G_ASSERT(State == UI_CLOSED);
	delete Pip;
	Pip = NULL;
	delete Split;
	Split = NULL;
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fc_TLI01A.ini");
}













// 0x5524F0
void AvatarDialogInterface::One_Time()
{
	for (int id = 1; id < 10; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B7AD28[id]));	// NAME 3 agree qwen+sonnet
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[id] = new UIMeshBttnClass(robj.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[id], id, View, 1, 0);
		Unknown_5BB4F0(Buttons[id]);
		if (Unknown_B7AD54[id - 1]) {
			RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(Unknown_B7AD54[id - 1], InterfaceMesh->Peek_Mesh_Object()));
			G_ASSERT(font);
			if (font) {
				font->Set_Sort_Level(robj->Get_Sort_Level() - 1);
				Buttons[id]->Set_Font_Style(font.Peek());
			}
		}
		if (id < 4) {
			Buttons[id]->Enable(false);
			Buttons[id]->Unknown_8C(true);
		}
	}
	for (int j = 0; j < 6; j++) {
		char name[32];
		_snprintf(name, sizeof(name), "Talk%02d_TLI01A_AV", j);
		Talk[j] = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Object()));
	}
	Split = new SplitStringFontClass(Talk[0]->Font);
	GadgetClass *gadget = new UIBackGadget(Create_Peek(InterfaceMesh->Peek_Mesh_Object()));	// NAME 2 builder: the back gadget it makes
	Unknown64.Unknown_6870E0(gadget, 0xB, View, 1, 0);
	Pip = new AvatarPIPClass;
	Initialize();
}

// NOT EXACT: register (the client keeps this in edi and the button pointer / the space client in esi, ours the other way round; tried: an early return, a 5-based loop, a button pointer, the space client declared first)
// 0x552980
void AvatarDialogInterface::Activate()
{
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass scope(this);
		State = UI_OPEN;
		for (int i = 0; i < NUM_ANSWERS; i++) {
			if (Answers[i].length()) {
				Buttons[i + 5]->Unknown34->Change_Text(Answers[i].c_str(), 0);
				Buttons[i + 5]->Enable(true);
				Buttons[i + 5]->RObj->Set_Hidden(false);
			} else {
				Buttons[i + 5]->Unknown34->Change_Text("", 0);
				Buttons[i + 5]->Enable(false);
				Buttons[i + 5]->RObj->Set_Hidden(true);
			}
		}
		RefCountPtr<FontSys> reply = Create_Peek(TheFontManager->Get_Style("Reply_TLI01A_AV", InterfaceMesh->Peek_Object()));
		if (reply) {
			reply->Set_Hidden(false);
		}
		SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
		Pip->Init(sclient, Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("PICTURE")), false);
		Pip->Update_Avatar(Text.c_str(), 0, AvatarRObj.Peek());
		Unknown0E0 = false;
		Answer = -1;
		SoundLibrary::Play_2D_Sound("message_1.wav", 2);
		Buttons[1]->Enable(false);
		Buttons[1]->Unknown_8C(true);
		MeshInterfaceClass::Activate();
	}
}

// 0x552C20
void AvatarDialogInterface::Deactivate()
{
	if (State == UI_OPEN) {
		State = UI_CLOSED;
		MeshInterfaceClass::Deactivate();
		Pip->Remove_Avatar();
	}
}

// 0x552C60
void AvatarDialogInterface::Update_Render()
{
	Pip->Update_Avatar(NULL, 0, AvatarRObj.Peek());
	if (Unknown0E0 && Pip->Avatar->IsIdle) {
		Deactivate();
	}
	MeshInterfaceClass::Update_Render();
}

// 0x552CD0
bool AvatarDialogInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	switch (key) {
		case 1:
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			return(true);
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Select_Answer(key - 5);
			return(true);
	}
	return(false);
}

// 0x552D90
void AvatarDialogInterface::Select_Answer(int answer)
{
	Answer = answer;
	for (int i = 0; i < NUM_ANSWERS; i++) {
		Buttons[i + 5]->Unknown34->Change_Text("", 0);
		Buttons[i + 5]->Enable(false);
		Buttons[i + 5]->RObj->Set_Hidden(true);
	}
	RefCountPtr<FontSys> reply = Create_Peek(TheFontManager->Get_Style("Reply_TLI01A_AV", InterfaceMesh->Peek_Object()));
	if (reply) {
		reply->Set_Hidden(true);
	}
	if (!Replies[Answer].empty()) {
		Set_Text(Replies[Answer].c_str());
		Pip->Update_Avatar(Text.c_str(), 0, AvatarRObj.Peek());
		Unknown0E0 = true;
		Buttons[1]->Enable(true);
		Buttons[1]->Unknown_8C(false);
	} else {
		Deactivate();
	}
}





























































// 0x552FC0
void AvatarDialogInterface::Unknown_552FC0(AvatarDescriptionClass *desc)  // NAME 1 neutral
{
	AvatarRObj = Create_NEW(new AvatarClass(desc, 1, 0, Client->As_Space_Client()->Peek_Environment_Map_Manager()));
	FAIL_IF(!AvatarRObj) return;



	int level = Buttons[4]->RObj->Get_Sort_Level() - 1;
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("NAME_TLI01A_AV", InterfaceMesh->Peek_Object()));
	FAIL_IF(!font) return;
	std::string name;
	(AvatarRObj.Peek())->Desc.Get_Full_Name(name);
	font->Set_Sort_Level(level);
	font->Change_Text(name.c_str(), 0);
	font = Create_Peek(TheFontManager->Get_Style("Reply_TLI01A_AV", InterfaceMesh->Peek_Object()));



	FAIL_IF(!font) return;
	font->Set_Sort_Level(level);
}

// 0x553370
void AvatarDialogInterface::Set_Text(std::string text)
{
	Text = text;
	RefCountPtr<RenderObjClass> talk = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("TALK00"));
	if (talk) {
		const AABoxClass &box = talk->Get_Bounding_Box();
		float width = (box.Extent.X + box.Extent.X) * 0.95f;
		Split->Split_String(Text.c_str(), width, 0);
	}
	for (int i = 0; i < 6; i++) {
		const char *line = Split->Get(i);
		if (line) {
			Talk[i]->Change_Text(line, 0);
		} else {
			Talk[i]->Change_Text(NULL, 0);
		}
	}
}






// 0x553500
void AvatarDialogInterface::Set_Answers(std::vector<std::string> lines)
{
	int num = lines.size();
	FAIL_IF(num > NUM_ANSWERS) num = NUM_ANSWERS;
	for (int i = 0; i < num; i++) {
		Answers[i] = lines[i];
	}
	for (; num < NUM_ANSWERS; num++) {
		Answers[num] = "";
	}
}







// 0x5537A0
void AvatarDialogInterface::Set_Replies(std::vector<std::string> lines)
{
	int num = lines.size();
	FAIL_IF(num > NUM_ANSWERS) num = NUM_ANSWERS;
	for (int i = 0; i < num; i++) {
		Replies[i] = lines[i];
	}
	for (; num < NUM_ANSWERS; num++) {
		Replies[num] = "";
	}
}

// 0x553A40
int AvatarDialogInterface::Get_Response()
{
	return(Answer);
}

/*
**	Notes.
**	Object 0x551FB0-0x553AEF: the constructor 0x551FB0 (StarbaseAvatarCreationInterface's adjustor thunk 0x551FA0
**	precedes it), the deleting destructor 0x5522B0, std::string's default constructor 0x5522E0 (out of line: the
**	answer arrays' vector constructor iterator), the slots and functions in the client's order, then the out-of-line
**	std::string::c_str 0x553A60 (0x552D90's), RefCountPtr<FontSys>'s default constructor 0x553A80 (the Talk array's
**	iterator) and the adjustor thunks 0x553AD0 / 0x553AE0 of the second and third tables. The ui_analyze.cpp pattern
**	(MeshInterfaceClass, the buttons over the model's sub-objects, State); the PIP as ui_petition_avatar_pip.cpp's.
**	The incapacitance packet (ui_cpit.cpp's 0x584690) gives the avatar, its text, the answers and the replies.
*/
