// Earth & Beyond client (reconstruction): app\client\ui_petition_player_entry.cpp, the petition's page about other
// players over the entry window (ui_petition_entry.cpp) and its name box. The client's asserts name the file; they
// sit on the client's lines (D25). Notes at the end.
#include <string>
#include "ui_petition_player_entry.h"
#include "client.h"
#include "co.h"
#include "gadget.h"
#include "textgadg.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_string.h"
#include "..\shared\unknown_4be9d0.h"
#include "..\packets\pkpetitionstuck.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"


// 0x5D6080
PetitionPlayerEntryInterface::PetitionPlayerEntryInterface(SpaceClientClass *client, int unknown0B8) :  // NAME 5 thunk confirmed
	PetitionEntryInterface(client),
	Unknown0B8(unknown0B8)
{
}

// 0x5D6100
PetitionPlayerEntryInterface::~PetitionPlayerEntryInterface()
{
	PlayerName = NULL;
}

// 0x5D61E0
void PetitionPlayerEntryInterface::One_Time()
{
	PetitionEntryInterface::One_Time();
	PlayerName = Create_NEW(new PetitionPlayerEntryInterface::NameInterface(Client->As_Space_Client()));
	PlayerName->Set_Parent(this);
	PlayerName->One_Time();
	PlayerName->NameEditor->Next = SubjectEditor;
	if (View) {
		View->Unknown_6B4940(PlayerName.Peek());
	}
}

// 0x5D6370
void PetitionPlayerEntryInterface::Unknown_88(const RefCountPtr<RenderObjClass> &robj, const char *bone_name)
{
	PlayerName->Unknown_88(robj, bone_name);
	ChatPanelUIBase::Unknown_88(PlayerName->InterfaceMesh, "TRANS_BONE");
}

// 0x5D63C0
void PetitionPlayerEntryInterface::Unknown_8C(const RefCountPtr<RenderObjClass> &robj)
{
	PlayerName->Unknown_8C(robj);
	ChatPanelUIBase::Unknown_8C(PlayerName->InterfaceMesh);
}

// 0x5D6400
void PetitionPlayerEntryInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	PlayerName->Change_View(view, 0);
	InterfaceMemberClass::Change_View(view, arg);
}

// 0x5D6440
void PetitionPlayerEntryInterface::Activate()
{
	if (!Active) {
		PetitionEntryInterface::Activate();
		if (Active) {
			PlayerName->Activate();
		}
	}
}

// 0x5D6480
void PetitionPlayerEntryInterface::Deactivate()
{
	if (Active) {
		PetitionEntryInterface::Deactivate();
		if (!Active) {
			PlayerName->Deactivate();
		}
	}
}
























































































// 0x5D64C0
void PetitionPlayerEntryInterface::Update_Render()
{
	if (Confirm) {
		int choice = Confirm->Unknown_5890B0("PETITION_PLAYER_ENTRY_NO_DATA");	// NAME 2 builder: the assert's
		if (choice) {
			G_ASSERT(choice == USER_SELECT_OK);
			Close_Dialog();
		}
	}
	PetitionEntryInterface::Update_Render();
}



// 0x5D6530
void PetitionPlayerEntryInterface::Update_Inactive()
{
	PetitionEntryInterface::Update_Inactive();
}


// 0x5D6550
bool PetitionPlayerEntryInterface::Unknown_A0()
{
	FAIL_IF(!Get_Client()) return(false);
	std::string names;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (!PlayerName->Get_Names(names)) {
		Show_Dialog("PETITION_PLAYER_ENTRY_NO_DATA");
		return(false);
	}
	std::string subject;
	std::string details;
	Get_Message(subject, details);
	(Get_Client())->Send_Packet(&PetitionPacketClass((Get_Client())->Get_Ship_ID(), Unknown0B8, subject.c_str(), details.c_str(), names.c_str())); // NAME 3 agree qwen+sonnet: neutral (D10)
	return(true);
}

// 0x5D6840
bool PetitionPlayerEntryInterface::Show_Dialog(const char *type)
{
	return(PetitionEntryInterface::Show_Dialog(type) ? true : false);
}

// 0x5D6870
bool PetitionPlayerEntryInterface::Close_Dialog()
{
	return(PetitionEntryInterface::Close_Dialog());
}

// 0x5D6890
bool PetitionPlayerEntryInterface::Has_Text(bool warn)
{
	std::string names;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (!PlayerName->Get_Names(names)) {
		if (warn) Show_Dialog("PETITION_PLAYER_ENTRY_NO_DATA");
		return(false);
	}
	return(PetitionEntryInterface::Has_Text(warn));
}


























// 0x5D6AA0
PetitionPlayerEntryInterface::NameInterface::NameInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	ChatPanelUIBase(client),
	NameEditor(NULL)
{
}

// 0x5D6B20
PetitionPlayerEntryInterface::NameInterface::~NameInterface()
{
	GadgetClass::Destroy(NameEditor);
	NameEditor = NULL;
}

// (the name box's +0x3B / +0x58 / +0x38 through textgadg.h's setters: +0x58 and +0x38 through one load, as the client)
// 0x5D6BC0
void PetitionPlayerEntryInterface::NameInterface::One_Time()
{
	if (Load_Interface_Mesh("hsi03a", "fa_hsi03a.ini")) {
		GadgetClass *button = Add_Button(1, "exit_Import", NULL);	// NAME 3 agree qwen+sonnet: neutral (D10)
		GadgetClass::Set_Tooltip(button, "UI_PETITION_PLAYER_ENTRY", "IMPORT");
		button = Add_Button(2, "Entry_Field01", NULL);
		GadgetClass::Set_Tooltip(button, "UI_PETITION_PLAYER_ENTRY", "EDIT");
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
		RefCountPtr<RenderObjClass> entry = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("Entry_Field01"));
		NameEditor = new FontSysEditGadget(this, 0xFA, "PLAYER_NAME_hsi03a", entry.Peek(), TextGadgetFlags | Unknown_B08CB0, 0);
		NameEditor->Set_String("Enter name or click Import Name", 0);
		NameEditor->Set_Has_Text(false);
		NameEditor->Set_Unknown58(0.9f);

		Unknown64.Unknown_6870E0(NameEditor, 8, View, 1, 1);
	}
}

// 0x5D6DC0
void PetitionPlayerEntryInterface::NameInterface::Update_Render()
{
	FAIL_IF(!NameEditor) return;
	if (NameEditor->Active) NameEditor->Set_String(Unknown_4BE9D0(NameEditor->Get_String()).c_str(), 0);
	NameEditor->Update();
}


// 0x5D6EE0
bool PetitionPlayerEntryInterface::NameInterface::Process_Input(int key)
{
	FAIL_IF(!NameEditor) return(false);
	switch (key) {
		case 2:
			NameEditor->Activate(true);
			return(true);
		case 1:
			{

				SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the FAIL_IF's
				FAIL_IF(!sclient) return(true);
				ClientObjectClass *target = sclient->Get_Target();	// NAME 3 agree qwen+sonnet: neutral (D10)
				if (target && target->Type == OBJECT_TYPE_PC) {
					SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
					const DeltaString *t = Find_Valid<DeltaString>(target->AuxData, "Owner");	// NAME 1: neutral (D10)
					if (!t) {
						t = Find_Valid<DeltaString>(target->AuxData, "Name");
					}
					const char *name = t ? t->Get() : "Unknown";	// NAME 3 agree qwen+sonnet: neutral (D10)
					bool append = NameEditor->Has_Text();	// NAME 3 agree qwen+sonnet: neutral (D10)
					if (append) {
						NameEditor->Set_String("; ", true);
					}
					NameEditor->Set_String(name, append);
					NameEditor->Set_Has_Text(true);
					return(true);
				}
				sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Player target must be selected!", 0);
				SoundLibrary::Play_2D_Sound("failure_1.wav", 2);
			}
			return(true);
	}
	return(false);
}

// 0x5D7150
bool PetitionPlayerEntryInterface::NameInterface::Get_Names(std::string &names)
{
	if (!NameEditor->TextChanged) return(false);
	names = NameEditor->Get_String();
	if (!PetitionEntryInterface::Has_Printable(names.c_str(), 2)) {
		names.erase();
	}
	return(names.length() != 0);
}

/*
**	Notes.
**	Object 0x5D6080-0x5D736F: 0x5D7290 is Create_NEW<PetitionPlayerEntryInterface::NameInterface> (out of line), 0x5D72C0 the
**	RefCountPtr's destructor (the unwinds'), 0x5D7330-0x5D7360 the adjustor thunks of both classes' second and third
**	tables; ui_petition_stuck.cpp's 0x5D7370 follows. The name box's constructor and Get_Names have no callers: the
**	page inlines them (0x5D61E0, 0x5D6550, 0x5D6890).
**	0x5D6550 is exact with the ship ID read through ClientClass::Get_Ship_ID() at the packet argument (its
**	inline spends what the dead ship_id store did; DV3 2026-12-09, D302).
*/
