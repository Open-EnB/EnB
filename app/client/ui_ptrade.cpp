// Earth & Beyond client (reconstruction): app\client\ui_ptrade.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_ptrade.cpp', 0x5E1B90-0x5E3EEF by its asserts and its callers).
// Every function 0x5E1BE0-0x5E40A1 is rebuilt, the credits button 0x5E3EF0 / 0x5E3F40 and its destructors 0x5E4010 / 0x5E4040 included (PT1, PT2).
#include <stdlib.h>
#include <string.h>
#include "shared/auxdata/aux_item.h"	// the item family's constructors (0x5E40D0 numbers them); <stdio.h> through aux_roots.h
#include <string>
#include "sclient.h"
#include "ui_manu.h"
#include "..\shared\money.h"
#include "client.h"
#include "co.h"
#include "gadget.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\packets\pkaction.h"
#include "..\shared\avatar_desc.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/lookup.h"
#include "shared/auxdata/delta_money.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (0xBFAE3C - 0xBFAE40, read inline)
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "..\shared\auth_product.h"









// (money.cpp's free operators: money.h)	// money.cpp's arithmetic and comparisons: + 0x4F0500, >= 0x4F0740, > 0x4F0700






#include "avatar.h"	// CharacterViewAvatarClass: what SClient 0x74C7B0 returns (its ~RefCountPtr 0x53CF80 is the unwind funclets' jmp; Desc at +0xF8)


#include "avatar_pip.h"	// AvatarPipClass: PlayerPIP / OtherPIP (0x3C bytes; 0x7E31B0, 0x7E3410, 0x7E36B0, 0x7E3A20, 0x7E4350)









// 0x5E1BE0
PlayerTradeInterface::PlayerTradeInterface(SpaceClientClass *client) :
	MeshInterfaceClass(new UIMeshClass("TRADE00A", 1), client),
	PlayerPIP(NULL),
	OtherPIP(NULL),
	State(UI_CLOSED),
	CloseTimer(0),
	PDAWasOpen(false),
	AwaitingConfirmation(false),
	TradeConfirmed(false)
{
	memset(&Unknown0B8, 0, sizeof(Unknown0B8) + sizeof(Buttons));
	Unknown_BE67BC->Load("fa_trade00a.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}









// 0x5E1D80
PlayerTradeInterface::~PlayerTradeInterface()
{
	G_ASSERT(State == UI_CLOSED);
	Unknown0AC = NULL;
	Unknown0B0 = NULL;
	CreditsEntry = NULL;
	delete PlayerPIP;
	delete OtherPIP;
	PlayerPIP = NULL;
	OtherPIP = NULL;
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fa_trade00a.ini");
}

#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)

// The four buttons' sub-objects and their styles (0xB850AC / 0xB850C4; entry 0 "not used": the client's .data holds it before exit)
static const char *Unknown_B850AC[] = { "not used", "exit", "cancel", "confirm", "money", NULL };	// NAME 1: neutral (D10); was Unknown_B850B0
static const char *Unknown_B850C4[4] = { NULL, "CANCEL_TRADE00", "CONFIRM_TRADE00", "MONEY_TRADE00" };	// NAME 1: neutral (D10)

// The credits button (0x64 bytes, table 0xAF6578, over 0x674260's gadget): pressed, it counts only while the credits entry is closed
class UIPTradeCreditsGadgetClass : public UIBackGadget	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	UIPTradeCreditsGadgetClass(const RefCountPtr<RenderObjClass> &model, RefCountPtr<StringEntryInterface> credits);	// 0x5E3F40  // NAME 3 agree qwen+sonnet [model 1 neutral, credits 1 neutral]: what the set-up passes
	virtual bool Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x34 0x5E3EF0 (the base's, false while the credits entry is Active)  // NAME 2 builder [event 2, x 1 neutral, y 1 neutral, mask 2]; was Unknown_34: GadgetClass's Clicked_On (RA's)

	RefCountPtr<StringEntryInterface> Credits;		// +0x60	// NAME 3 agree qwen+sonnet; was Unknown60
};





// 0x5E1FA0
void PlayerTradeInterface::One_Time()
{
	for (int id = 1; id < 5; id++) {
		RefCountPtr<RenderObjClass> robj = Create_NEW(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B850AC[id]));	// NAME 2 builder [robj 2]: the button's sub-object
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[id - 1] = new UIMeshBttnClass(robj.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[id - 1], id, View, 1, 0);
		Unknown_5BB4F0(Buttons[id - 1]);
		if (Unknown_B850C4[id - 1]) {
			RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(Unknown_B850C4[id - 1], InterfaceMesh->Peek_Mesh_Object()));
			font->Set_Sort_Level(robj->Get_Sort_Level() - 1);
			((UIMeshBttnClass *)Buttons[id - 1])->Set_Font_Style(font.Peek());
		}
	}
	GadgetClass::Set_Tooltip(Buttons[1], "UI_PTRADE", "CANCEL");
	GadgetClass::Set_Tooltip(Buttons[0], "UI_PTRADE", "CANCEL");
	GadgetClass::Set_Tooltip(Buttons[2], "UI_PTRADE", "CONFIRM");
	GadgetClass::Set_Tooltip(Buttons[3], "UI_PTRADE", "CREDITS");
	SpaceClientClass *sclient = Client->As_Space_Client();
	Unknown0AC = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 6, "TRADE00A.C%02d", 15));
	Unknown0AC->Set_Parent(this);
	Unknown0AC->One_Time();
	Unknown0B0 = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 6, "TRADE00A.X%02d", 16));
	Unknown0B0->Set_Parent(this);
	Unknown0B0->One_Time();
	CreditsEntry = Create_NEW(new StringEntryInterface(sclient, 0, 9));
	CreditsEntry->One_Time();
	CreditsEntry->Unknown_64A270("Enter Amount of Credits");
	GadgetClass *credits = new UIPTradeCreditsGadgetClass(Create_Peek(InterfaceMesh->Unknown_5E26D0()), CreditsEntry);
	Unknown64.Unknown_6870E0(credits, 6, View, 1, 0);
	FAIL_IF(PlayerPIP) return;
	FAIL_IF(OtherPIP) return;
	PlayerPIP = new AvatarPIPClass;
	OtherPIP = new AvatarPIPClass;
	Initialize();
}

// 0x5E26D0
RenderObjClass *UIMeshClass::Unknown_5E26D0()
{
	return(InterfaceMesh);
}













// 0x5E26F0
void PlayerTradeInterface::Activate()
{
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass sort(this);
		State = UI_OPEN;
		SpaceClientClass *sclient = Client->As_Space_Client();
		PDAWasOpen = sclient->PDAWindow->Open_Window(false);
		PlayerPIP->Init(sclient, Create_NEW(InterfaceMesh->Get_Sub_Object("AVATAR_YOU")), 0);
		OtherPIP->Init(sclient, Create_NEW(InterfaceMesh->Get_Sub_Object("AVATAR_THEM")), 0);
		MeshInterfaceClass::Activate();
		Update_Credits_Text();
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("PLAYER_NAME_TRADE00", InterfaceMesh->Peek_Object()));
		int id = Client->AvatarID; RefCountPtr<AvatarClass> avatar = Create_Get(sclient->Get_Avatar_Object(id));	// NAME 2 builder [id, avatar]: id the client's AvatarID, avatar holds Create_NEW(sclient->Get_Avatar_Object(id))
		if (avatar && font) {
			std::string name;
			avatar->Desc.Get_Full_Name(name);
			font->Change_Text(name.c_str(), 0);
		} else {
			G_ASSERT(0);
		}
		font = Create_Peek(TheFontManager->Get_Style("RECIPIENT_NAME_TRADE00", InterfaceMesh->Peek_Object()));
		if (font) font->Change_Text("", 0);
		Enable_Buttons(true);
		Set_Awaiting_Confirmation(false);
		OfferedCredits = MoneyType();
		CloseTimer = 0;
	}
}

// 0x5E2B30
void PlayerTradeInterface::Deactivate()
{
	if (State == UI_OPEN) {
		State = UI_CLOSED;
		Unknown0AC->Deactivate();
		Unknown0B0->Deactivate();
		CreditsEntry->Deactivate();
		SpaceClientClass *sclient = Client->As_Space_Client();
		if (PDAWasOpen) {
			sclient->PDAWindow->Unknown_695A00(0, 1);
		}
		Set_Awaiting_Confirmation(false);
		Set_Trade_Confirmed(false);
		MeshInterfaceClass::Deactivate();
		PlayerPIP->Remove_Avatar();
		OtherPIP->Remove_Avatar();
	}
}

// 0x5E2BF0
void PlayerTradeInterface::Update_Render()
{
	Update_Recipient_Name();
	Process_Credits_Entry();
	Update_Offer();
	PlayerPIP->Update_Avatar(0, Client->AvatarID, 0);
	OtherPIP->Update_Avatar(0, Client->Get_Trade_Partner_ID(), 0);
	MeshInterfaceClass::Update_Render();
	if (CloseTimer > 0.0f) {
		CloseTimer -= WW3D::Get_Frame_Time() / 1000.0f;
		if (CloseTimer < 0.0f) {
			CloseTimer = 0.0f;
			Deactivate();
		}
	}
}

// 0x5E2CE0

bool PlayerTradeInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = Client->As_Space_Client(); int avatar; int id; // NAME 1 [avatar, id]: neutral (D10)
	switch (key) {
		case 1:
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			id = Client->TradePartnerID; avatar = sclient->AvatarID; sclient->Send_Packet(&ActionPacketClass(avatar, 0x16, id, 0));
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			id = Client->TradePartnerID; avatar = sclient->AvatarID; sclient->Send_Packet(&ActionPacketClass(avatar, 0x15, id, 0));
			return(true);
		case 4:
		{
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			CreditsEntry->Activate();
			char text[0x14];
			if (OfferedCredits > MoneyType()) {
				_snprintf(text, sizeof(text), "%d", OfferedCredits.Amount);
				CreditsEntry->Unknown_64A2B0(text);
			} else {
				CreditsEntry->Unknown_64A2B0("");
			}
			Enable_Buttons(false);
			return(true);
		}
	}
	return(false);
}

// 0x5E2F00
void PlayerTradeInterface::Change_View(UIViewClass *view, bool arg)
{
	if (CreditsEntry) CreditsEntry->Change_View(view, false);
	if (Unknown0AC) Unknown0AC->Change_View(view, arg);
	if (Unknown0B0) Unknown0B0->Change_View(view, arg);
	MeshInterfaceClass::Change_View(view, arg);
}

// 0x5E2F70
void PlayerTradeInterface::Set_Awaiting_Confirmation(bool on)
{
	AwaitingConfirmation = on;
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) {
		if (AwaitingConfirmation) font->Change_Text("Awaiting Trade Confirmation", 0);
		else font->Change_Text("", 0);
	}
}

// 0x5E3050
void PlayerTradeInterface::Set_Trade_Confirmed(bool on)	// NAME 2 builder [on 2]
{
	TradeConfirmed = on;
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) {
		if (TradeConfirmed) font->Change_Text("Trade has been confirmed", 0);
		else font->Change_Text("", 0);
	}
}

// 0x5E3130
void PlayerTradeInterface::Show_Trade_Completed()
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) font->Change_Text("Trading has successfully completed.", 0);
	CloseTimer = 2.0f;
	Enable_Buttons(false);
}














































































// 0x5E3210
void PlayerTradeInterface::Set_Text(const char *name, bool visible, const char *text)
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!visible);
}

// The money lookups: auxdata.h's set find with the literal at both of 0x5E3340's sites; the found value goes into the local through MoneyType::Set (money.h: the inline call the client's count shows after each find, N1 2026-12-03; with the plain assignment ours inlines the TradeMoney find where the client calls 0x5466A0 out of line, res 56)



// 0x5E3340
void PlayerTradeInterface::Update_Credits_Text()
{
	MoneyType money;	// NAME 2 builder
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 2 builder
	const DeltaMoney *t = Find_Valid<DeltaMoney>(aux, "Money");	// NAME 1 neutral: a filler name
	if (t) money.Set(t->Get_Value());
	Set_Text("CREDITS_TRADE00", true, money.Amount_As_Text(false).c_str());
	Set_Text("CRED1_TRADE00", true, OfferedCredits.Amount_As_Text(false).c_str());
	if (Client->Find_Object(Client->TradePartnerID)) {
		money = MoneyType();
		AuxDataClass *other = Client->Find_Object(Client->TradePartnerID)->AuxData;	// NAME 2 builder: holds (AuxDataClass *)Client->Find_Object(Client->TradePartnerID)->AuxData
		t = Find_Valid<DeltaMoney>(other, "TradeMoney");
		if (t) money.Set(t->Get_Value());
		Set_Text("CRED2_TRADE00", true, money.Amount_As_Text(false).c_str());
	}
}


// 0x5E3750
void PlayerTradeInterface::Enable_Buttons(bool on)
{
	for (int i = 0; i < 4; i++) {
		Buttons[i]->Enable(on);
	}
	if (on) {
		if (!Unknown0AC->Active) Unknown0AC->Activate();
		if (!Unknown0B0->Active) Unknown0B0->Activate();
	} else {
		if (Unknown0AC->Active) Unknown0AC->Deactivate();
		if (Unknown0B0->Active) Unknown0B0->Deactivate();
	}
}

// 0x5E37F0: the avatar's trade fields changed (its lookup's test), else the partner's TradeMoney (the client reads the partner's root before it builds the name)
void PlayerTradeInterface::Update_Offer()
{
	ClientClass *sclient = Client->As_Space_Client();
	ClientObjectClass *avatar = sclient->Get_Avatar();
	if (avatar && avatar->AuxData) {
		if (avatar->AuxData->Get_Lookup()->Is_Changed("Inventory.PlayerTrade") || avatar->AuxData->Get_Lookup()->Is_Changed("TradeMoney")) {
			int id = Client->TradePartnerID; sclient->Send_Packet(&ActionPacketClass(sclient->AvatarID, 0x17, id, 0));	// NAME 2 builder: the client's TradePartnerID
			Update_Credits_Text();
		} else if (Client->Find_Object(Client->TradePartnerID)) {
			AuxDataClass *other = Client->Find_Object(Client->TradePartnerID)->AuxData;	// NAME 2 builder: as Update_Credits_Text
			if (Find_Changed<DeltaMoney>(other, "TradeMoney")) {
				Update_Credits_Text();
			}
		}
	}
}


// 0x5E39F0
void PlayerTradeInterface::Process_Credits_Entry()
{
	if (CreditsEntry && CreditsEntry->Active) {
		int result = CreditsEntry->Unknown_64A220();
		if (result != 0) {
			if (result == 2) {
				int amount = atoi(CreditsEntry->Unknown_64A240());
				MoneyType money;	// NAME 2 builder
				AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 2 builder
				const DeltaMoney *t = Find_Valid<DeltaMoney>(aux, "Money");	// NAME 1 neutral: a filler name
				if (t) money = t->Get_Value();
				if (money + OfferedCredits >= MoneyType(amount)) {
					OfferedCredits.Amount = amount;
					SpaceClientClass *sclient = Client->As_Space_Client();
					__int64 offered = OfferedCredits.Amount; int id = Client->TradePartnerID; int avatar = sclient->AvatarID; sclient->Send_Packet(&ActionPacketClass(avatar, 0x18, id, (int)offered));	// NAME 2 builder [offered, id, avatar]: offered holds Unknown0E0.Amount, id the client's TradePartnerID, avatar holds sclient->AvatarID
					Update_Credits_Text();
				} else {
					std::string text("Insufficient credits.");
					Client->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, (char *)text.c_str(), 0);
				}
			}
			CreditsEntry->Deactivate();
			Enable_Buttons(true);
		}
	}
}


// 0x5E3C90
void PlayerTradeInterface::Update_Recipient_Name()
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("RECIPIENT_NAME_TRADE00", InterfaceMesh->Peek_Object()));
	const char *text = font->Peek_Text();	// NAME 2 builder [text 2]
	if (text && *text && *text != ' ') return;
	SpaceClientClass *sclient = Client->As_Space_Client();
	RefCountPtr<AvatarClass> avatar = Create_Get(sclient->Get_Avatar_Object(Client->Get_Trade_Partner_ID()));	// NAME 2 builder [avatar]: avatar holds Create_NEW(sclient->Get_Avatar_Object(the trade partner))
	if (!avatar) return;
	std::string name;
	avatar->Desc.Get_Full_Name(name);
	font->Change_Text(name.c_str(), 0);
}


// 0x5E3EF0
bool UIPTradeCreditsGadgetClass::Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask)
{
	if (GadgetClass::Clicked_On(event, x, y, mask)) {
		return(Credits->Active ? false : true);
	}
	return(false);
}

// 0x5E3F40
UIPTradeCreditsGadgetClass::UIPTradeCreditsGadgetClass(const RefCountPtr<RenderObjClass> &model, RefCountPtr<StringEntryInterface> credits) :
	UIBackGadget(model)
{
	Credits = credits;
}

// Reconstruction note: 0x5E2CE0 is exact when the avatar and partner IDs are assigned at the
// packet argument sites, preserving their reads after the sound call and the retail register choices.
