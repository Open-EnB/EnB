// Earth & Beyond client (reconstruction): app\client\ui_ptrade.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_ptrade.cpp', 0x5E1B90-0x5E3EEF by its asserts and its callers).
// Every function 0x5E1BE0-0x5E40A1 is rebuilt, the credits button 0x5E3EF0 / 0x5E3F40 and its destructors 0x5E4010 / 0x5E4040 included (PT1, PT2).
#include <stdlib.h>
#include <string.h>
#include "aux_item.h"	// the item family's constructors (0x5E40D0 numbers them); <stdio.h> through aux_roots.h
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
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\lookup.h"
#include "..\shared\auxdata\delta_money.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (0xBFAE3C - 0xBFAE40, read inline)
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "..\shared\auth_product.h"
// The client at InterfaceClass +0x40, as ui_chat_panel.cpp declares it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};

// money.cpp's arithmetic and comparisons (cdecl, not rebuilt)
MoneyClass operator+(const MoneyClass &a, const MoneyClass &b);	// 0x4F0500  // NAME 1 [a, b]: neutral
bool operator>=(const MoneyClass &a, const MoneyClass &b);	// 0x4F0740  // NAME 1 [a, b]: neutral
bool operator>(const MoneyClass &a, const MoneyClass &b);	// 0x4F0700  // NAME 1 [a, b]: neutral

extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

#include "avatar.h"	// CharacterViewAvatarClass: what SClient 0x74C7B0 returns (its ~RefCountPtr 0x53CF80 is the unwind funclets' jmp; Desc at +0xF8)


#include "avatar_pip.h"	// AvatarPipClass: PlayerPIP / OtherPIP (0x3C bytes; 0x7E31B0, 0x7E3410, 0x7E36B0, 0x7E3A20, 0x7E4350)









// 0x5E1BE0
PlayerTradeInterface::PlayerTradeInterface(SpaceClientClass *client) :
	Unknown5BB320Class(new UIMeshClass("TRADE00A", 1), client),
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

void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: as ui_manu.cpp's

// The four buttons' sub-objects and their styles (0xB850B0 / 0xB850C4)
static const char *Unknown_B850B0[] = { "exit", "cancel", "confirm", "money", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B850C4[] = { NULL, "CANCEL_TRADE00", "CONFIRM_TRADE00", "MONEY_TRADE00", NULL };	// NAME 1: neutral (D10)

// The credits button (0x64 bytes, table 0xAF6578, over 0x674260's gadget): pressed, it counts only while the credits entry is closed
class UIPTradeCreditsGadgetClass : public UIBackGadget	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	UIPTradeCreditsGadgetClass(const RefCountPtr<RenderObjClass> &model, RefCountPtr<UIStringEntryClass> credits);	// 0x5E3F40  // NAME 3 agree qwen+sonnet [model 1 neutral, credits 1 neutral]: what the set-up passes
	virtual bool Unknown_34(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x34 0x5E3EF0 (the base's, false while the credits entry is Active)  // NAME 1 [event, x, y, mask]: the base's

	RefCountPtr<UIStringEntryClass> Credits;		// +0x60	// NAME 3 agree qwen+sonnet; was Unknown60
};





// 0x5E1FA0
void PlayerTradeInterface::Unknown_54()
{
	for (int id = 1; id < 5; id++) {
		RefCountPtr<RenderObjClass> robj = Create_NEW(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B850B0[id - 1]));
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[id - 1] = new ButtonGadgetClass(robj.Peek(), Layer, 0x55, 3);
		Unknown64.Unknown_6870E0(Buttons[id - 1], id, View, 1, 0);
		Unknown_5BB4F0(Buttons[id - 1]);
		if (Unknown_B850C4[id - 1]) {
			RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(Unknown_B850C4[id - 1], InterfaceMesh->Peek_Mesh_Object()));
			font->Set_Sort_Level(robj->Get_Sort_Level() - 1);
			((ButtonGadgetClass *)Buttons[id - 1])->Set_Font_Style(font.Peek());
		}
	}
	GadgetClass::Set_Tooltip(Buttons[1], "UI_PTRADE", "CANCEL");
	GadgetClass::Set_Tooltip(Buttons[0], "UI_PTRADE", "CANCEL");
	GadgetClass::Set_Tooltip(Buttons[2], "UI_PTRADE", "CONFIRM");
	GadgetClass::Set_Tooltip(Buttons[3], "UI_PTRADE", "CREDITS");
	SpaceClientClass *sclient = Client->As_Space_Client();
	Unknown0AC = Create_Get(new UIInvRobjStripClass(sclient, InterfaceMesh->Peek_Object(), 6, "TRADE00A.C%02d", 15));
	Unknown0AC->Set_Parent(this);
	Unknown0AC->Unknown_54();
	Unknown0B0 = Create_Get(new UIInvRobjStripClass(sclient, InterfaceMesh->Peek_Object(), 6, "TRADE00A.X%02d", 16));
	Unknown0B0->Set_Parent(this);
	Unknown0B0->Unknown_54();
	CreditsEntry = Create_Get(new UIStringEntryClass(sclient, 0, 9));
	CreditsEntry->Unknown_54();
	CreditsEntry->Unknown_64A270("Enter Amount of Credits");
	GadgetClass *credits = new UIPTradeCreditsGadgetClass(Create_Peek(InterfaceMesh->Unknown_5E26D0()), CreditsEntry);
	Unknown64.Unknown_6870E0(credits, 6, View, 1, 0);
	FAIL_IF(PlayerPIP) return;
	FAIL_IF(OtherPIP) return;
	PlayerPIP = new AvatarPipClass;
	OtherPIP = new AvatarPipClass;
	Initialize();
}

// 0x5E26D0
RenderObjClass *UIMeshClass::Unknown_5E26D0()
{
	return(InterfaceMesh);
}


// 0x5E2F70
void PlayerTradeInterface::Unknown_5E2F70(bool on)
{
	AwaitingConfirmation = on;
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) {
		if (AwaitingConfirmation) font->Change_Text("Awaiting Trade Confirmation", 0);
		else font->Change_Text("", 0);
	}
}

// 0x5E26F0
void PlayerTradeInterface::Activate()
{
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass sort(this);
		State = UI_OPEN;
		SpaceClientClass *sclient = Client->As_Space_Client();
		PDAWasOpen = sclient->PDAWindow->Open_Window(false);
		PlayerPIP->Initialize(sclient, Create_NEW(InterfaceMesh->Get_Sub_Object_By_Name("AVATAR_YOU")), 0);
		OtherPIP->Initialize(sclient, Create_NEW(InterfaceMesh->Get_Sub_Object_By_Name("AVATAR_THEM")), 0);
		Unknown5BB320Class::Activate();
		Unknown_5E3340();
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("PLAYER_NAME_TRADE00", InterfaceMesh->Peek_Object()));
		int id = ((ClientClass *)Client)->AvatarID; RefCountPtr<AvatarClass> avatar = Create_NEW(sclient->Unknown_74C7B0(id));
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
		Unknown_5E2F70(false);
		Unknown0E0 = MoneyClass();
		CloseTimer = 0;	// (budget-device audit 2026-11-19: a dead font.Peek() here is no longer needed (the file is exact without it))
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
		Unknown_5E2F70(false);
		Unknown_5E3050(false);
		Unknown5BB320Class::Deactivate();
		PlayerPIP->Unknown_7E4350();
		OtherPIP->Unknown_7E4350();
	}
}

// 0x5E2BF0
void PlayerTradeInterface::Unknown_60()
{
	Unknown_5E3C90();
	Unknown_5E39F0();
	Unknown_5E37F0();
	PlayerPIP->Update_Avatar(0, ((ClientClass *)Client)->AvatarID, 0);
	OtherPIP->Update_Avatar(0, ((ClientClass *)Client)->TradePartnerID, 0);
	Unknown5BB320Class::Unknown_60();
	if (CloseTimer > 0.0f) {
		CloseTimer -= WW3D::Get_Frame_Time() * 0.001f;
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
			sclient->Send_Packet(&ActionPacketClass(avatar = sclient->AvatarID, 0x16, id = ((ClientClass *)Client)->TradePartnerID, 0));
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			sclient->Send_Packet(&ActionPacketClass(avatar = sclient->AvatarID, 0x15, id = ((ClientClass *)Client)->TradePartnerID, 0));
			return(true);
		case 4:
		{
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			CreditsEntry->Activate();
			char text[0x14];
			if (Unknown0E0 > MoneyClass()) {
				_snprintf(text, sizeof(text), "%d", Unknown0E0.Amount);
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
void PlayerTradeInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (CreditsEntry) CreditsEntry->Unknown_7C(view, false);
	if (Unknown0AC) Unknown0AC->Unknown_7C(view, arg);
	if (Unknown0B0) Unknown0B0->Unknown_7C(view, arg);
	Unknown5BB320Class::Unknown_7C(view, arg);
}

// 0x5E3050
void PlayerTradeInterface::Unknown_5E3050(bool on)
{
	TradeConfirmed = on;
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) {
		if (TradeConfirmed) font->Change_Text("Trade has been confirmed", 0);
		else font->Change_Text("", 0);
	}
}

// 0x5E3130
void PlayerTradeInterface::Unknown_5E3130()
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("REC_CONFIRM_TRADE00", InterfaceMesh->Peek_Mesh_Object()));
	if (font) font->Change_Text("Trading has successfully completed.", 0);
	CloseTimer = 2.0f;
	Enable_Buttons(false);
}

























































































// 0x5E3210
void PlayerTradeInterface::Unknown_5E3210(const char *name, bool visible, const char *text)
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!visible);
}

// The money field's lookups through two inline layers: with them the client's find 0x5466A0 stays out of line (as ui_avatar_cust.cpp's)
template<class C> inline C *Unknown_Find_Valid(DeltaContainer *root, const char *name) { AuxDataName n(name); C *t = Unknown_Find_Field<C>(root, n); if (t && t->Unknown70) return(t); return(NULL); }	// NAME 1: neutral (D10)
static inline DeltaTemplateClass<MoneyClass> *Find_Money_Field(DeltaContainer *aux, const char *field) { return(Unknown_Find_Valid<DeltaTemplateClass<MoneyClass> >(aux, field)); }	// NAME 3 agree qwen+sonnet; was Unknown_Find_Money: neutral (D10)

// 0x5E3340
void PlayerTradeInterface::Unknown_5E3340()
{
	MoneyClass money;
	DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	DeltaTemplateClass<MoneyClass> *t = Find_Money_Field(aux, "Money");
	if (t) money = t->Value;
	Unknown_5E3210("CREDITS_TRADE00", true, money.Amount_As_Text(false).c_str());
	Unknown_5E3210("CRED1_TRADE00", true, Unknown0E0.Amount_As_Text(false).c_str());
	if (((ClientClass *)Client)->Find_Object(((ClientClass *)Client)->TradePartnerID)) {
		money = MoneyClass();
		DeltaContainer *other = (DeltaContainer *)((ClientClass *)Client)->Find_Object(((ClientClass *)Client)->TradePartnerID)->AuxData;
		t = Find_Money_Field(other, "TradeMoney");
		if (t) money = t->Value;
		Unknown_5E3210("CRED2_TRADE00", true, money.Amount_As_Text(false).c_str());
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

// Whether the object's field changed (above 1: LookupClass's test, or the money field's own)
static inline bool Is_Field_Changed(ClientObjectClass *object, const char *field) { AuxDataName name(field); return(((DeltaContainer *)object->AuxData)->Get_Lookup()->Is_Changed(name)); }	// NAME 3 agree qwen+sonnet; was Unknown_Changed: neutral (D10)
static inline bool Is_Money_Changed(ClientObjectClass *object, const char *field) { DeltaContainer *aux = (DeltaContainer *)object->AuxData; AuxDataName name(field); DeltaTemplateClass<MoneyClass> *t = Unknown_Find_Field<DeltaTemplateClass<MoneyClass> >(aux, name); return(t && t->Unknown70 > 1); }	// NAME 3 agree qwen+sonnet; was Unknown_Changed_Money: neutral (D10)

// 0x5E37F0
void PlayerTradeInterface::Unknown_5E37F0()
{
	ClientClass *sclient = Client->As_Space_Client();
	ClientObjectClass *avatar = sclient->Get_Avatar();
	if (avatar && avatar->AuxData) {
		if (Is_Field_Changed(avatar, "Inventory.PlayerTrade") || Is_Field_Changed(avatar, "TradeMoney")) {
			int id = ((ClientClass *)Client)->TradePartnerID; sclient->Send_Packet(&ActionPacketClass(sclient->AvatarID, 0x17, id, 0));
			Unknown_5E3340();
		} else if (((ClientClass *)Client)->Find_Object(((ClientClass *)Client)->TradePartnerID) && Is_Money_Changed(((ClientClass *)Client)->Find_Object(((ClientClass *)Client)->TradePartnerID), "TradeMoney")) {
			Unknown_5E3340();
		}
	}
}


// 0x5E39F0
void PlayerTradeInterface::Unknown_5E39F0()
{
	if (CreditsEntry && CreditsEntry->Active) {
		int result = CreditsEntry->Unknown_64A220();
		if (result != 0) {
			if (result == 2) {
				int amount = atoi(CreditsEntry->Unknown_64A240());
				MoneyClass money;
				DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
				DeltaTemplateClass<MoneyClass> *t = Find_Money_Field(aux, "Money");
				if (t) money = t->Value;
				if (money + Unknown0E0 >= MoneyClass(amount)) {
					Unknown0E0.Amount = amount;
					SpaceClientClass *sclient = Client->As_Space_Client();
					__int64 offered = Unknown0E0.Amount; int id = ((ClientClass *)Client)->TradePartnerID; int avatar = sclient->AvatarID; sclient->Send_Packet(&ActionPacketClass(avatar, 0x18, id, (int)offered));
					Unknown_5E3340();
				} else {
					std::string text("Insufficient credits.");
					Client->As_Space_Client()->Unknown_74D990(0x11, (char *)text.c_str(), 0);
				}
			}
			CreditsEntry->Deactivate();
			Enable_Buttons(true);
		}
	}
}


// 0x5E3C90
void PlayerTradeInterface::Unknown_5E3C90()
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("RECIPIENT_NAME_TRADE00", InterfaceMesh->Peek_Object()));
	const char *text = font->Unknown_6D87D0();
	if (text && *text && *text != ' ') return;
	SpaceClientClass *sclient = Client->As_Space_Client();
	int id = ((ClientClass *)Client)->TradePartnerID; RefCountPtr<AvatarClass> avatar = Create_NEW(sclient->Unknown_74C7B0(id));
	if (!avatar) return;
	std::string name;
	avatar->Desc.Get_Full_Name(name);
	font->Change_Text(name.c_str(), 0);
}


// 0x5E3EF0
bool UIPTradeCreditsGadgetClass::Unknown_34(KernelEventClass *event, float x, float y, unsigned int mask)
{
	if (GadgetClass::Unknown_34(event, x, y, mask)) {
		return(Credits->Active ? false : true);
	}
	return(false);
}

// 0x5E3F40
UIPTradeCreditsGadgetClass::UIPTradeCreditsGadgetClass(const RefCountPtr<RenderObjClass> &model, RefCountPtr<UIStringEntryClass> credits) :
	UIBackGadget(model)
{
	Credits = credits;
}

// Reconstruction note: 0x5E2CE0 is exact when the avatar and partner IDs are assigned at the
// packet argument sites, preserving their reads after the sound call and the retail register choices.
