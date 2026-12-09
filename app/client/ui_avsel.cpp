// Earth & Beyond client (reconstruction): app\Client\ui_avsel.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "sclient.h"

#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "camera.h"
#include "layer.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "dx8renderer.h"
#include "vector4.h"
#include "tutorial_manager.h"
#include "ui_avsel.h"
#include "..\shared\auth_product.h"
// gadget.cpp's gadget: gadget.h, and gd_robj.h's gadget its slot +0x08 answers with
#include "gadget.h"
#include "gd_robj.h"



































#include "gd_uimesh.h"







#include "ui_group.h"
#include "..\shared\ro_funcs.h"
#include "..\input\input.h"

// (FlashingGadgetEvent, the client's RTTI name 0xB7C068: gadget.h)






// fontmanager.h's FontManagerClass at 0xBE67C4 and its text style; fontdatabase.h's FontStringFilesClass at 0xBE67BC
// fontmanager.h (with fontdatabase.h; its 0xBE67B8 is tsk_game.h's since P-H12-3)

#include "fontmanager.h"














// local_interface_sort.cpp's sort object (8 bytes; as ui_cpit.cpp declares it)
#include "local_interface_sort.h"	// InterfaceSortScopeClass (0x541980 / 0x6E18B0)








// The control keys event the constructor registers (0x10 bytes) and what InterfaceMemberClass +0x4C is (as ui_manu.cpp's)
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










// charview.h's CharacterViewClass (the view's slot +0x28), avatar.h's AvatarClass (the five avatars)
// and env_map_manager.h's EnvironmentMapManagerClass (the view's +0x3A4)
#include "charview.h"
#include "env_map_manager.h"





































































































// The window's FlashingGadgetEvent callback: SignalBaseClass::MemberCallback (vtable 0xAEFAEC over 0xAEDB58; its
// members out of line after the galaxy list's: the destructor 0x560250, 0x560270, 0x560290, 0x5602B0, 0x560330 and
// the deleting destructor 0x560390)
#include "unknown_signalbase.h"
typedef SignalBaseClass::MemberCallback<GadgetClass, AvatarSelectionInterface, void (AvatarSelectionInterface::*)(FlashingGadgetEvent *, GadgetClass *), FlashingGadgetEvent> UIAvselCallbackClass;	// NAME 1 [UIAvselCallbackClass]: neutral (D10)
typedef SignalBaseClass::CallbackClass UIAvselCallbackBaseClass;	// NAME 1 [UIAvselCallbackBaseClass]: neutral (D10)

// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)





// (0x65ECE0: gadget.h's GadgetClass::Get_Signal_Map)

// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)







#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)

// The button models and their texts (0xB7B8E0, 0xB7B904: the five slots, delete, continue / confirm, cancel / exit)
static const char *Unknown_B7B8E0[9] = { "name00", "name01", "name02", "name03", "name04", "delete", "continue", "cancel", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B7B904[9] = { "fe12_Name_00", "fe12_Name_01", "fe12_Name_02", "fe12_Name_03", "fe12_Name_04", "fe12_Delete", "fe12_confirm", "fe12_exit", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B7B928[3] = { "Race: Terran", "Race: Jenquai", "Race: Progen" };	// NAME 1: neutral (D10)
static const char *Unknown_B7B934[9] = { "Class: Enforcer", "Class: Tradesman", "Class: Scout", "Class: Defender", "Class: Seeker", "Class: Explorer", "Class: Warrior", "Class: Privateer", "Class: Sentinel" };	// NAME 1: neutral (D10)
static const char *Unknown_B7B958[2] = { "CANCEL_BUTTON", "OK_BUTTON" };	// NAME 1: neutral (D10)
static const char *Unknown_B7B960[2] = { "CANCEL_BUTTON_BUDDYREF1", "OK_BUTTON_BUDDYREF1" };	// NAME 1: neutral (D10)

class LoginTaskClass;
// (LoginTaskClass's two accessors slot +0x68 calls out of line, 0x55D860 and 0x55D880 in this file's window: tsk_login.h)






// The edit box (the referral's name): textgadg.cpp's FontSysEditGadget (0x80 bytes, constructor 0x6AA810); its cursor
// +0x4C is fontsys_cursor.h's FontSysCursor (Rectangle3DClass::Set_Color 0x6E2A20)
#include "textgadg.h"
#include "fontsys_cursor.h"



























// 0x55C650
AvatarSelectionInterface::AvatarSelectionInterface(UIViewClass *view, LayerClass &layer) :	// a reference: retail's ...@PAVUIViewClass@@AAVLayerClass@@@Z (thunk order, IM3 / N1)
	InterfaceMemberClass(view, layer.Peek_Scene()),
	CharacterView(NULL), LoginTask(NULL), PendingAction(0), SelectedSlot(-1),
	Unknown094(false), Unknown095(false), Unknown096(false), Unknown097(false), Unknown098(false),
	DeleteCountdown(0), CooldownTimer(0), DeletingSlot(-1),
	Unknown0F8(false), Unknown0F9(false), Unknown0FA(false), Unknown0FB(false), Unknown0FC(false), Unknown0FD(false),
	HighlightedSlot(-1), Layer(&layer), ReferralButton(NULL), ReferralPending(false)
{
	InterfaceSortScopeClass sort(this);
	memset(Buttons, 0, sizeof(Buttons));
	int i;
	for (i = 0; i < 2; i++) {
		ReferralButtons[i] = NULL;
	}
	ReferralEditBox = NULL;
	for (i = 0; i < 5; i++) {
		Avatars[i] = NULL;
		AvatarGadgets[i] = NULL;
		SlotUsed[i] = false;
	}
	CharacterView = View->Unknown_28();
	LoginTask = CharacterView->Unknown14->As_Login_Task();
	CharacterView->Unknown_67A250();
	CharacterView->Unknown_67ACE0(0);
	CharacterView->Unknown_67AB20(0, "FE12A");
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	CharacterView->Unknown_67AB20(1, "FE01C");
	CharacterView->Unknown_67AB20(2, "FE_ROOM");
	CharacterView->Unknown_67B7A0(1);
	CharacterView->Unknown_67A290(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, -90.0f, -90.0f), 45.0f);
	CharacterView->SceneCamera->Set_Clip_Planes(1.0f, 500.0f);
	Unknown_BE67BC->Load("FA_FE12A.ini");
	TheFontManager->Add(model);
	for (i = 0; i < 8; i++) {
		char name[64];
		strcpy(name, Unknown_B7B8E0[i]);
		RenderObjClass *robj = model->Get_Sub_Object_By_Name(name);
		Unknown_496AE0(robj, 0);
		GadgetClass *gadget = new UIMeshBttnClass(robj, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);	// NAME 2 builder
		Buttons[i] = gadget;
		Unknown64.Unknown_6870E0(gadget, i + 1, View, 1, 1);
		robj->Release_Ref();
	}
	KeyList.Add(KernelEventClass(0x1B), (void *)10);
	KeyList.Add(KernelEventClass(0x0D), (void *)7);
	if (LoginTask->ReferralAvailable) {
		RenderObjClass *robj = model->Get_Sub_Object_By_Name("click_me");
		Unknown_496AE0(robj, 0);
		ReferralButton = new UIMeshBttnClass(robj, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(ReferralButton, 0x11, View, 1, 1);
		robj->Release_Ref();
	} else {
		ReferralButton = NULL;
		Show_Referral_Button(false);
	}
	Update_Avatars(1);
	if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-1")) {
		CharacterView->Unknown_67AE20(1);
	}
	Unknown0FC = true;
	Disable_Buttons();
	CharacterView->Peek_Environment_Map_Manager()->Unknown_760770(100001, true);
	GadgetClass::Get_Signal_Map().connect((GadgetClass *)NULL, this, &AvatarSelectionInterface::On_Button_Flash);


}

// 0x55CCC0
AvatarSelectionInterface::~AvatarSelectionInterface()
{
	Deactivate();
	int i;
	for (i = 0; i < 8; i++) {
		if (Buttons[i]) {
			GadgetClass::Destroy(Buttons[i]);
			Buttons[i] = NULL;
		}
	}
	if (ReferralButton) {
		GadgetClass::Destroy(ReferralButton);
		ReferralButton = NULL;
	}
	for (i = 0; i < 5; i++) {
		if (AvatarGadgets[i]) {
			GadgetClass::Destroy(AvatarGadgets[i]);
			AvatarGadgets[i] = NULL;
		}
		if (Avatars[i]) {
			Avatars[i]->Remove();
			Avatars[i]->Release_Ref();
			Avatars[i] = NULL;
		}
	}
	TheFontManager->Remove(CharacterView->Peek_Model());
	Unknown_BE67BC->Unload("FA_FE12A.ini");
	CharacterView->Unknown_67A9B0(0);
	void (AvatarSelectionInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &AvatarSelectionInterface::On_Button_Flash;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	UIAvselCallbackClass callback(this, function);
	notifier->disconnect(0, callback);
}

// 0x55CEA0
void AvatarSelectionInterface::Update_Render()
{
	Update_Highlight();
	Update_Referral_Result();
	if (ReferralEditBox) {
		ReferralEditBox->Update();
	}
	float elapsed = (WW3D::Get_Frame_Time()) * 0.001f;
	if (CooldownTimer > 0.0f && (CooldownTimer -= elapsed) < 0.0f) {
		CooldownTimer = 0.0f;
		if (!Unknown0F9) {
			Enable_Buttons();
		}
	}
	if (DeleteCountdown > 0.0f) {
		DeleteCountdown -= elapsed;
		if (DeleteCountdown < 0.0f) {
			DeleteCountdown = 0.0f;
			if (DeletingSlot > -1) {
				LoginTask->Selected = DeletingSlot;
				LoginTask->Unknown_50();
				DeletingSlot = -1;
				CooldownTimer = 30.0f;
				Disable_Buttons();
				return;
			}
		} else if (DeleteCountdown < 0.7f && DeletingSlot > -1) {
			if (!Avatars[DeletingSlot]->Is_Avatar_Hidden()) {
				Avatars[DeletingSlot]->Hide_Avatar(true);
			}
		}
		Disable_Buttons();
	}
}

// (cases 7 and 8 are if / else arms under one return true each, with the FE01C block as the uncalled 0x55F680, inlined in both, and the function ends in return false: VC6 then loads 1 per case, holds -1 in esi and the key in ebx, and cross-jumps the copies as the client)
// 0x55D060
bool AvatarSelectionInterface::Process_Input(int key)
{
	if (DeletingSlot > -1 || CooldownTimer != 0.0f) {
		Disable_Buttons();
		return true;
	}
	if (Unknown0F8 || Unknown0F9 || Unknown0FA || Unknown0FB || Unknown0FC || Unknown0FD || Unknown095 || Unknown094) {
		return false;
	}
	if (!BuddyReferralUI) {
		int previous;
		switch (key) {
			case AVSEL_BTN_REFERRAL:
				Disable_Buttons();
				Open_Referral_Dialog();
				return false;
			case AVSEL_BTN_SLOT_1: case AVSEL_BTN_SLOT_2: case AVSEL_BTN_SLOT_3: case AVSEL_BTN_SLOT_4: case AVSEL_BTN_SLOT_5:
				SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
				if (Unknown096) {
					Avatars[SelectedSlot]->Play_Chat_Command("/normal", 0, 0);
				}
				previous = SelectedSlot;
				SelectedSlot = key - 1;
				Enable_Buttons();
				if (SelectedSlot != previous) Update_Selection(); return true;
			case AVSEL_BTN_SLOT_KEY_1: case AVSEL_BTN_SLOT_KEY_2: case AVSEL_BTN_SLOT_KEY_3: case AVSEL_BTN_SLOT_KEY_4: case AVSEL_BTN_SLOT_KEY_5:
				SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
				if (Unknown096) {
					Avatars[SelectedSlot]->Play_Chat_Command("/normal", 0, 0);
				}
				previous = SelectedSlot;
				SelectedSlot = key - 11;
				Enable_Buttons();
				if (SelectedSlot != previous) Update_Selection(); return true;
			case AVSEL_BTN_DELETE:
				SoundLibrary::Play_2D_Sound("Avatar_Delete_Character", 2);
				if (SelectedSlot >= 0) {
					Avatars[SelectedSlot]->Play_Chat_Command("/angry please no", 1, 0);
					CharacterView->Get_Message_Box()->Unknown_588A70("YES_NO", 0, "Confirm deletion of the character?", 0x140, 0, 0);
					Unknown097 = true;
					Unknown0F9 = true;
					Disable_Buttons();
				}
				return true;
			case AVSEL_BTN_CONFIRM:
				SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
				if (SelectedSlot >= 0) {
					PendingAction = AVSEL_BTN_CONFIRM;
					LoginTask->Selected = SelectedSlot;
					if (SlotUsed[SelectedSlot]) {

						if (LoginTask->Is_Registered_Character()) {
							TutorialManagerClass::TheTutorialManager->Write_Completed_File();
							LoginTask->Unknown_5C();
						} else {
							CharacterView->Set_Avatar_Description(LoginTask->Get_Avatar_Descs()[LoginTask->Get_Selected()]);
							CharacterView->Set_Ship_Desc(LoginTask->ShipDescs[LoginTask->Selected]);
							CharacterView->Unknown_67ACE0(1);
							CharacterView->Unknown1CC[1] = true;
							CharacterView->Unknown1CC[2] = true;
							LoginTask->Go_Next_Step();
						}
					} else {
						Start_Exit_Animation();




					}
				}
				return true;
			case AVSEL_BTN_CANCEL:
				SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
				if (Unknown096) {
					if (Avatars[SelectedSlot]) {
						Avatars[SelectedSlot]->Play_Chat_Command("/normal", 0, 0);
					}
					SelectedSlot = -1;
					Zoom_Out();
				} else {
					PendingAction = AVSEL_BTN_CANCEL;
					Start_Exit_Animation();




				}
				return true;

			case AVSEL_BTN_QUIT:
				SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
				CharacterView->Unknown_67B270();
				Unknown0F9 = true;
				Disable_Buttons();
				return true;


		}



	} else {
		SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
		switch (key) {
			case REFERRAL_BTN_CANCEL: case AVSEL_BTN_CANCEL:
				ReferralName = "";
				Close_Referral_Dialog();
				Enable_Buttons();
				return false;
			case REFERRAL_BTN_EDIT:
				ReferralEditBox->Activate(true);
				return false;
			case REFERRAL_BTN_OK:
				{
					char *text = ReferralEditBox->Get_String();  // NAME 2 builder
					ReferralName = text;
					ReferralName.Trim();
					delete text;
				}
				if (strcmp(ReferralName, "") == 0) {
					CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Please enter a valid EA Member Name.", 0x140, 0, 0);
					return false;
				}
				if (stricmp(ReferralName, LoginTask->Ticket_Info.EA_Customer.c_str()) == 0) {
					CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Sorry, you cannot refer yourself.", 0x140, 0, 0);
					return false;
				}
				Close_Referral_Dialog();
				LoginTask->Send_Referrer(ReferralName);
				ReferralPending = true;
				return false;
		}

	}	return false;
}

// 0x55D9C0
void AvatarSelectionInterface::Update_Referral_Result()
{
	if (ReferralPending && LoginTask->Referrer_Result) {
		switch (LoginTask->Referrer_Result) {
			case REFERRAL_ALREADY_REFERRED:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Sorry, you have already been referred by someone.  You cannot be referred more than once.", 0x140, 0, 0);
				break;
			case REFERRAL_NO_SUCH_ACCOUNT:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Sorry, that account does not exist.  Please check the name and try again.", 0x140, 0, 0);
				break;
			case REFERRAL_SYSTEM_ERROR:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "A system error occurred.  Please try again later.", 0x140, 0, 0);
				break;
			case REFERRAL_EXPIRING:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Sorry, your account is about to expire.", 0x140, 0, 0);
				break;
			case REFERRAL_SELF:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Sorry, you cannot refer yourself.", 0x140, 0, 0);
				break;
			case REFERRAL_SUCCESS:
				CharacterView->Get_Message_Box()->Unknown_588A70("OK", 0, "Your referral was registered successfully.  The person who referred you has received credit for your referral.", 0x140, 0, 0);
				break;
		}
		if (!LoginTask->ReferralAvailable) {
			ReferralButton = NULL;
			Show_Referral_Button(false);
		}
		Enable_Buttons();
		ReferralPending = false;
	}
	if (Unknown095 || Unknown094) {
		Disable_Buttons();
	}
	for (int i = 0; i < 5; i++) {
		if (Avatars[i]) {
			Avatars[i]->Unknown_1C4();
		}
	}
	if (Unknown095 && CharacterView->Unknown_67AEA0(1)) {
		Unknown095 = false;
		Unknown096 = true;
		Avatars[SelectedSlot]->Play_Chat_Command("/happy at your service", 1, 0);
		Enable_Buttons();
	}
	if (Unknown094 && CharacterView->Unknown_67AEA0(1)) {
		Unknown094 = false;
		Show_Referral_Button(true);
		if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-10")) {
			CharacterView->Unknown_67ADD0(1);
		}
		if (SelectedSlot < 0) {
			Enable_Buttons();
			Update_Selection();
		} else if (PendingAction != 7 && PendingAction != 8) {
			if (SlotUsed[SelectedSlot]) {
				Zoom_In();
				Disable_Buttons();
			} else if (SelectedSlot < 5 && Unknown098) {
				PendingAction = 7;
				if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-1")) {
					CharacterView->Unknown_67AE60(1);
				}
				Unknown0FD = true;
				Disable_Buttons();
			} else {
				SelectedSlot = -1;
				PendingAction = 0;
				Enable_Buttons();
			}
		} else {
			if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-1")) {
				CharacterView->Unknown_67AE60(1);
			}
			Unknown0FD = true;
			Disable_Buttons();
		}
	}
	if (LoginTask->Unknown001D) {
		Update_Avatars(false);
		LoginTask->Unknown001D = false;
		Disable_Buttons();
		CooldownTimer = 3.0f;
	}
	if (Unknown0FA && CharacterView->Unknown_67AEA0(0)) {
		Unknown0FA = false;
	}
	if (Unknown0FB && CharacterView->Unknown_67AEA0(0)) {
		Unknown0FB = false;
	}
	if (!Unknown0FA && Unknown0FC && CharacterView->Unknown_67AEA0(1)) {
		Unknown0FC = false;
		Enable_Buttons();
		if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-10")) {
			CharacterView->Unknown_67ADD0(1);
		}
	}
	if (!Unknown0FB && Unknown0FD && CharacterView->Unknown_67AEA0(1)) {
		CharacterView->Unknown_67ACE0(1);
		CharacterView->Unknown1CC[1] = true;
		CharacterView->Unknown1CC[2] = true;
		if (DeletingSlot > -1) {
			LoginTask->Selected = DeletingSlot;
			LoginTask->Unknown_50();
			DeletingSlot = -1;
		}
		if (PendingAction == 7) {
			LoginTask->Go_Next_Step();
		} else {
			LoginTask->Go_Back_Step();
		}
	}
	if (CharacterView->Unknown_67B2B0()) {
		Unknown0F9 = false;
		if (!Unknown095 && !Unknown094) {
			Enable_Buttons();
		}
	}
	if (Unknown097) {
		int answer = CharacterView->Get_Message_Box()->Unknown_5890B0("YES_NO");	// NAME 1: neutral (D10)
		if (answer) {
			CharacterView->Get_Message_Box()->Deactivate();
			Unknown0F9 = false;
			Unknown097 = false;
			if (answer == 1) {
				SlotUsed[SelectedSlot] = false;
				Avatars[SelectedSlot]->Play_Chat_Command("you'll pay for this", 1, 0);
				Avatars[SelectedSlot]->Trigger_Teleport(1);
				DeleteCountdown = 3.2f;
				DeletingSlot = SelectedSlot;
				Zoom_Out();
			} else {
				Avatars[SelectedSlot]->Play_Chat_Command("/happy yeah", 1, 0);
				Enable_Buttons();
			}
		}
	}
	if (CharacterView->Get_Message_Box()->Is_Active() && !Unknown0F9) {
		Unknown0F9 = true;
		Disable_Buttons();
	} else if (!CharacterView->Get_Message_Box()->Is_Active() && Unknown0F9) {
		Unknown0F9 = false;
		if (!Unknown095 && !Unknown094) {
			Enable_Buttons();
		}
		if (PendingAction == 7) {
			PendingAction = 0;
		}
	}
}


// 0x55E070 (exact with the models read through gd_robj.h's inline Peek_Render_Obj(): read directly, the else branch's vtable load went to eax)
void AvatarSelectionInterface::Update_Highlight()
{
	bool highlighted = false;
	int highlight = -1;
	RenderObjClass *robj;
	if (!Unknown0F8 && !Unknown0F9 && !Unknown0FA && !Unknown0FB && !Unknown0FC && !Unknown0FD && DeletingSlot == -1 &&
		CooldownTimer == 0.0f && !Unknown095 && !Unknown094 && !BuddyReferralUI) {
		float x, y;
		Unknown_42ECF0(&x, &y);
		for (int i = 0; i < 5; i++) {
			if (AvatarGadgets[i] && AvatarGadgets[i]->Is_Over(x, y) && SelectedSlot != i && y < 0.85f) {
				highlighted = true;
				for (int j = 0; j < 5; j++) {
					GadgetClass *gadget = AvatarGadgets[j];
					if (j == i) {
						if (gadget) {
							robj = gadget->As_RObjGadget()->Peek_Render_Obj();
							Unknown_496490(robj, 0);
							highlight = j;
						}
					} else if (gadget) {
						robj = gadget->As_RObjGadget()->Peek_Render_Obj();
						Unknown_496110(robj, 0.0f, 0.0f, 0.0f);
					}
				}
			}
		}
	}
	if (!highlighted) {
		HighlightedSlot = -1;
		for (int i = 0; i < 5; i++) {
			if (AvatarGadgets[i]) {
				robj = AvatarGadgets[i]->As_RObjGadget()->Peek_Render_Obj();
				Unknown_496110(robj, 0.0f, 0.0f, 0.0f);
			}
		}
	} else if (HighlightedSlot != highlight) {
		HighlightedSlot = highlight;
		SoundLibrary::Play_2D_Sound("Avatar_Highlight", 2);
	}
}

// 0x55E2E0
void AvatarSelectionInterface::Set_Slot_Text(int text, const char *string, bool selected)
{
	FontSys *textptr = TheFontManager->Get_Style(Unknown_B7B904[text], CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	textptr->Change_Text(string, 0);
	textptr->Set_Has_Focus(selected);
}




// 0x55E370
void AvatarSelectionInterface::Update_Avatars(bool active)
{
	CharacterInfoClass *chars = LoginTask->Characters;	// NAME 2 builder
	AvatarDescriptionClass *descs = LoginTask->Get_Avatar_Descs();	// NAME 1: neutral (D10)
	G_ASSERT(chars);
	TheDX8MeshRenderer.Invalidate();
	if (!active) {
		InterfaceMemberClass::Deactivate();
	}
	for (int i = 0; i < 5; i++) {
		if (!SlotUsed[i]) {
			if (Avatars[i]) {
				Avatars[i]->Remove();
				Avatars[i]->Release_Ref();
				Avatars[i] = NULL;
			}
			if (AvatarGadgets[i]) {
				Unknown64.Remove_Gadget(AvatarGadgets[i]);
				GadgetClass::Destroy(AvatarGadgets[i]);
				AvatarGadgets[i] = NULL;
			}
			if (chars[i].ID != 0) {
				Set_Slot_Text(i, descs[i].Get_Full_Name().c_str(), i == SelectedSlot);
				SlotUsed[i] = true;
				AvatarDescriptionClass *desc = new AvatarDescriptionClass(descs[i]);
				Avatars[i] = new AvatarClass(desc, true, false, CharacterView->Peek_Environment_Map_Manager());
				if (Avatars[i]) {
					char name[64];
					sprintf(name, "DUDE%02d", i);
					CharacterView->ViewRObjs[1]->Add_Sub_Object_To_Bone(Avatars[i], name);
					Avatars[i]->Set_Update_Mode(1);
					AvatarGadgets[i] = new UIMeshBttnClass(Avatars[i]->Peek_Body_Obj(), *CharacterView->Get_Layer(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);
					AvatarGadgets[i]->Unknown2C_0A = true;
					AvatarGadgets[i]->Set_Last_Sort_Group(true);
					Unknown64.Unknown_6870E0(AvatarGadgets[i], i + 11, View, 1, 1);
				}
				delete desc;
			} else {
				Set_Slot_Text(i, "New Character", i == SelectedSlot);
				SlotUsed[i] = false;
			}
		}
	}
	if (!active) {
		InterfaceMemberClass::Activate();
	}
}

// 0x55E8E0
void AvatarSelectionInterface::Update_Selection()
{
	AvatarDescriptionClass *descs = LoginTask->Get_Avatar_Descs();	// NAME 1: neutral (D10)
	Enable_Buttons();
	for (int i = 0; i < 5; i++) {
		if (SlotUsed[i]) {
			if (i == SelectedSlot) {
				if (Unknown096) {
					Zoom_Out();
				} else {
					Zoom_In();
				}
			}
			Set_Slot_Text(i, descs[i].Get_Full_Name().c_str(), i == SelectedSlot);
		} else {
			if (i == SelectedSlot) {
				PendingAction = 7;
				LoginTask->Selected = SelectedSlot;
				if (Unknown096) {
					Unknown098 = true;
					Zoom_Out();
				} else {
					if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-1")) {
						CharacterView->Unknown_67AE60(1);
					}
					Unknown0FD = true;
					Disable_Buttons();
				}
			}
			Set_Slot_Text(i, "New Character", i == SelectedSlot);
		}
	}
}

// 0x55EBD0
void AvatarSelectionInterface::Zoom_In()
{
	if (SelectedSlot >= 0 && SlotUsed[SelectedSlot]) {
		Show_Referral_Button(false);
		char name[32];
		sprintf(name, "FE01C.FE01C-%d", SelectedSlot + 5);
		if (CharacterView->Unknown_67AD30(1, name)) {
			CharacterView->Unknown_67AE20(1);
			Unknown095 = true;
			Disable_Buttons();
			Unknown0F9 = true;
			CharacterView->Unknown_67AD30(0, "FE12A.FE12A-1");
			CharacterView->Unknown_67AE20(0);
		}
		Update_Character_Info();
	}
}

// 0x55ECB0
void AvatarSelectionInterface::Zoom_Out()
{
	if (CharacterView->Animations[1].Anim) {
		CharacterView->Unknown_67AE60(1);
		Unknown094 = true;
		Unknown096 = false;
		Disable_Buttons();
		Unknown0F9 = true;
		CharacterView->Unknown_67AE60(0);
	}
}

// 0x55ED20
void AvatarSelectionInterface::Enable_Buttons()
{
	int i;
	FontSys *text;
	if (BuddyReferralUI) {
		for (i = 0; i < 2; i++) {
			if (ReferralButtons[i]) {
				ReferralButtons[i]->Enable(true);
				text = TheFontManager->Get_Style(Unknown_B7B960[i], BuddyReferralUI.Peek());
				if (text) {
					text->Set_Alpha(1.0f);
				}
			}
		}
		return;
	}
	for (i = 0; i < 8; i++) {
		if (Buttons[i] && !Buttons[i]->Is_Enabled()) {
			Buttons[i]->Enable(true);
			text = TheFontManager->Get_Style(Unknown_B7B904[i], CharacterView->Peek_Model());
			if (text) {
				text->Set_Alpha(1.0f);
			}
		}
	}
	if (ReferralButton && !ReferralButton->Is_Enabled()) {
		ReferralButton->Enable(true);
		text = TheFontManager->Get_Style("fe12_ReferralButton", CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(1.0f);
		}
		text = TheFontManager->Get_Style("fe12_ReferralText", CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(1.0f);
		}
	}
	if (SelectedSlot < 0 || !SlotUsed[SelectedSlot]) {
		Buttons[5]->Enable(false);
		text = TheFontManager->Get_Style(Unknown_B7B904[5], CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(0.33f);
		}
	}
	if (SelectedSlot < 0) {
		Buttons[6]->Enable(false);
		text = TheFontManager->Get_Style(Unknown_B7B904[6], CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(0.33f);
		}
	}
	Unknown0F9 = false;
}

// 0x55EF90
void AvatarSelectionInterface::Disable_Buttons()
{
	int i;
	FontSys *text;
	if (BuddyReferralUI) {
		for (i = 0; i < 2; i++) {
			if (ReferralButtons[i]) {
				ReferralButtons[i]->Enable(false);
				text = TheFontManager->Get_Style(Unknown_B7B960[i], BuddyReferralUI.Peek());
				if (text) {
					text->Set_Alpha(0.33f);
				}
			}
		}
		return;
	}
	for (i = 0; i < 8; i++) {
		if (Buttons[i] && Buttons[i]->Is_Enabled()) {
			Buttons[i]->Enable(false);
			text = TheFontManager->Get_Style(Unknown_B7B904[i], CharacterView->Peek_Model());
			if (text) {
				text->Set_Alpha(0.33f);
			}
		}
	}
	if (ReferralButton && ReferralButton->Is_Enabled()) {
		ReferralButton->Enable(false);
		text = TheFontManager->Get_Style("fe12_ReferralButton", CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(0.33f);
		}
		text = TheFontManager->Get_Style("fe12_ReferralText", CharacterView->Peek_Model());
		if (text) {
			text->Set_Alpha(0.33f);
		}
	}
}





















































// NOT EXACT: register (0.78; the profession index: the client adds race * 2 to the profession, then race)
// 0x55F140
void AvatarSelectionInterface::Update_Character_Info()
{
	CharacterInfoClass *chars = LoginTask->Characters;	// NAME 2 builder
	if (SelectedSlot == -1 || !SlotUsed[SelectedSlot]) {
		return;
	}
	FontSys *textptr = TheFontManager->Get_Style("fe12_Race_Title", CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	int race = Avatars[SelectedSlot]->Get_Desc()->Race;	// NAME 2 builder: the avatar description's Race
	textptr->Change_Text(Unknown_B7B928[race], 0);


	textptr = TheFontManager->Get_Style("fe12_Prof_Title", CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	textptr->Change_Text(Unknown_B7B934[Avatars[SelectedSlot]->Get_Desc()->Profession + race * 3], 0);



	textptr = TheFontManager->Get_Style("fe12_Level_Title", CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	char level[64];
	sprintf(level, "Level: %d", chars[SelectedSlot].Level_Combat + chars[SelectedSlot].Level_Explore + chars[SelectedSlot].Level_Trade);
	textptr->Change_Text(level, 0);

	FontGroup *font = TheFontManager->Find(CharacterView->Peek_Model());  // NAME 2 builder
	if (font) {
		const char *sector = chars[SelectedSlot].Sector_Name;
		if (strlen(sector)) {
			char location[0x78];
			_snprintf(location, sizeof(location), "Location: %s", sector);
			font->Unknown_6D0A70("WRAP_fe12_Location_Title", location);
		} else {
			font->Unknown_6D0A70("WRAP_fe12_Location_Title", "");
		}
	}









	std::list<GalaxyInfoClass> galaxies = LoginTask->Galaxies;	// NAME 2 builder
	std::list<GalaxyInfoClass>::const_iterator it;	// NAME 2 builder (N14 2026-12-05: the walk's const_iterator declared here stands for the dead size() read that held 0x560160 0x5601B0, D302; code identical)
				// (the FAIL_IF's ~list inlines erase(first, last) and calls it++ 0x5601B0 / erase(it) 0x560160 out of line, as the client; the race / profession through Get_Desc() are the other read's, code-identical, AV)
	textptr = TheFontManager->Get_Style("fe12_Server_Title", CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	textptr->Change_Text("", 0);
	for (it = galaxies.begin(); it != galaxies.end(); it++) {
		if ((*it).ID == chars[SelectedSlot].Galaxy_ID && strlen((*it).Name)) {
			float capacity = (unsigned int)(*it).Unknown58 * 0.9f;
			if (capacity == 0.0f) {
				capacity = 1.0f;
			}
			float full = (unsigned int)(*it).Unknown54 / capacity * 100.0f;
			char galaxy[0x68];
			if (full >= 100.0f) {
				_snprintf(galaxy, sizeof(galaxy), "Galaxy: %s (FULL)", (*it).Name);
			} else {
				_snprintf(galaxy, sizeof(galaxy), "Galaxy: %s (%.0f%% full)", (*it).Name, full);
			}
			textptr->Change_Text(galaxy, 0);
		}
	}
}











// 0x55F680
void AvatarSelectionInterface::Start_Exit_Animation()
{
	if (CharacterView->Unknown_67AD30(1, "FE01C.FE01C-1")) {
		CharacterView->Unknown_67AE60(1);
	}
	Unknown0FD = true;
	Disable_Buttons();
}

// 0x55F6D0
void AvatarSelectionInterface::On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender)
{
	FAIL_IF(!event)
		return;

	GadgetClass *gadget = event->Gadget;
	FAIL_IF(!gadget)
		return;
	if (gadget->Flash && gadget->Is_Mouse_Over()) {
		SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
	}
}












// 0x55F760
void AvatarSelectionInterface::Open_Referral_Dialog()
{
	Deactivate();
	ReferralName = "";
	RenderObjClass *model = CharacterView->Peek_Model();
	BuddyReferralUI = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("BUDDYREF1"));
	G_ASSERT(BuddyReferralUI);
	model->Add_Sub_Object(BuddyReferralUI.Peek());
	Unknown_BE67BC->Load("fc_buddyref1.ini");
	TheFontManager->Add(BuddyReferralUI);
	for (int i = 0; i < 2; i++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(BuddyReferralUI->Get_Sub_Object_By_Name(Unknown_B7B958[i]));
		Unknown_496AE0(robj.Peek(), 0);
		ReferralButtons[i] = new UIMeshBttnClass(robj.Peek(), *Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(ReferralButtons[i], i + 1, View, 1, 0);
	}
	ReferralEditBox = new FontSysEditGadget(this, 20, "ENTRY_NAME_BUDDYREF1", BuddyReferralUI.Peek(), Unknown_B08CAC | Unknown_B08CBC | Unknown_B08CC0, 0);
	ReferralEditBox->Unknown_28(Layer);
	ReferralEditBox->Cursor->Set_Color(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	ReferralEditBox->Set_String("", false);
	ReferralEditBox->Unknown5C = false;
	ReferralEditBox->TextChanged = true;
	ReferralEditBox->Activate(true);
	Unknown64.Unknown_6870E0(ReferralEditBox, 4, View, 1, 0);
	KeyList.Add(KernelEventClass(0x0D), (void *)2);
	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	InterfaceMemberClass::Activate();
	Activate();
}



















// 0x55FBB0
void AvatarSelectionInterface::Close_Referral_Dialog()
{
	Deactivate();
	Unknown64.Remove_Gadget(ReferralEditBox);
	ReferralEditBox = NULL;
	for (int i = 0; i < 2; i++) {
		Unknown64.Remove_Gadget(ReferralButtons[i]);
		ReferralButtons[i] = NULL;
	}
	TheFontManager->Remove(BuddyReferralUI.Peek());
	Unknown_BE67BC->Unload("fc_buddyref1.ini");
	RenderObjClass *model = CharacterView->Peek_Model();
	G_ASSERT(BuddyReferralUI);
	model->Remove_Sub_Object(BuddyReferralUI.Peek());
	BuddyReferralUI = NULL;
	KeyList.Remove(KernelEventClass(0x0D));
	KeyList.Remove(KernelEventClass(0x1B));
	KeyList.Add(KernelEventClass(0x0D), (void *)7);
	KeyList.Add(KernelEventClass(0x1B), (void *)10);
	InterfaceMemberClass::Activate();
	Activate();
}









// 0x55FDC0
void AvatarSelectionInterface::Enable_Referral_Buttons(bool enabled)
{
	for (int i = 0; i < 2; i++) {
		if (ReferralButtons[i]) {
			ReferralButtons[i]->Enable(enabled);
			FontSys *text = TheFontManager->Get_Style(Unknown_B7B960[i], BuddyReferralUI.Peek());
			if (text) {
				text->Set_Alpha(enabled ? 1.0f : 0.33f);
			}
		}
	}
}

// 0x55FE50
void AvatarSelectionInterface::Show_Referral_Button(bool enabled)
{
	int hidden = !enabled;
	if (!LoginTask->ReferralAvailable) hidden = true;
	RefCountPtr<RenderObjClass> robj = Create_Get(CharacterView->Peek_Model()->Get_Sub_Object_By_Name("click_me"));
	G_ASSERT(robj);
	robj->Set_Hidden(hidden);

	FontSys *textptr = TheFontManager->Get_Style("fe12_ReferralText", CharacterView->Peek_Model());
	G_ASSERT(textptr);
	textptr->Set_Hidden(hidden);

	textptr = TheFontManager->Get_Style("fe12_ReferralButton", CharacterView->Peek_Model());
	G_ASSERT(textptr);
	textptr->Set_Hidden(hidden);
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_avsel.cpp (its __FILE__, 0xB7BEA0: 15 asserts, lines
**	769-1262)
**
**	The character select window, AvatarSelectionInterface (the client's RTTI: the type name of its
**	FlashingGadgetEvent callback, 0xB7C068, sits in this file's literals), charview.cpp's step 2 (0x679160).
**	Its base is intrface.cpp's InterfaceMemberClass (the constructor calls 0x540A90 itself and puts no mesh at
**	+0x84, so not sclient.h's MeshInterfaceClass). The file's code starts at the constructor 0x55C650:
**	0x55C490-0x55C640 before it are ui_avatr.cpp's (0x55C630 / 0x55C640 the adjustor thunks into
**	AvatarCreationInterface's deleting destructor).
**
**	So far (LG2, claim in run PR #139): the constructor 0x55C650 (the 2-entry +0x10C cleared in a loop,
**	the camera's two vectors as temporaries, the key events' +4 / +8 floats), the destructor 0x55CCC0
**	(0x55CC90 its deleting one), slot +0x60 0x55CEA0 (every frame), +0x88 0x55EBD0, +0x8C 0x55ECB0,
**	0x55E2E0 (a text of Unknown_B7B904 changed: FAIL_IF line 769; inlined in its callers), 0x55F680, the
**	FlashingGadgetEvent callback 0x55F6D0 (the gadget's +0x2C bit 2 read through a bool getter of a
**	bitfield: the client shifts and tests), 0x55FDC0 and 0x55FE50 (the referral button; the hidden flag
**	set to !on, then to true without the task's +0x1138) exact; 0x55E8E0 (the five names, 0x55E2E0
**	inlined), 0x55ED20 / 0x55EF90 (the buttons lit / dimmed), 0x55F760 (the referral dialog opened:
**	G_ASSERT line 1160; its edit box is textgadg.cpp's) and 0x55FBB0 (closed: line 1215) exact.
**	0x55E070 (the avatar under the pointer highlighted) exact through Peek_Render_Obj(). 0x55E370 (the
**	slots' avatars made, G_ASSERT 'chars' line 782) exact through inline accessors (the view's +0x3A4 and
**	+0x70, the avatar's +0x2BC): read directly, the arguments land in other registers. 0x55D9C0 (every frame: the referral's
**	result boxes, the emotes, the delete question's answer) exact; slot +0x68 0x55D060 (the buttons
**	1-17 and the referral dialog's) exact: it assigns the selected character's ship descriptor
**	through charview.h's setter, so ShipCustomizationDesc's implicit operator= is called out of line
**	(0x55D8A0) as the client does (three dead reads hold the budget); 0x55F140 (the selected character's
**	texts: race, profession, level, location, galaxy; FAIL_IFs 1047 / 1053 / 1059 / 1088; the
**	galaxies' list copied) NOT EXACT (0x55F140, register, 0.78). The class is declared in ui_avsel.h (a
**	provisional name: with it in this file the functions before line 769 do not fit above it), the
**	other types only as far as these functions use them; the character view, its avatars and the env maps are
**	charview.h's, avatar.h's and env_map_manager.h's (S1, run 2026-11-14).
*/
