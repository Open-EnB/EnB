// Stage-1 stand-in (the 2004-02-05 link) of ui_registration.cpp for the two-stage exact build
// (docs/binary.md 5.15, D313): written by tools/re/stage1data.py standin from the 2004-03-17 source.
// Its .data sizes are the old object's (read from client.exe).
// Its code is today's except the stage-1 .text sizes (tools/re/stage1data.py code: RegistrationInterface::Process_Input=45, RegistrationInterface::Unknown_5F3770=737, RegistrationInterface::On_Error=278, RegistrationInterface::Unknown_5FBD30=221, RegistrationInterface::On_Complete=441, cut RegistrationInterface::On_Error|Unknown_5F8560();): filler that stage 2 replaces.
#line 1 "`1WZZZZZZZZZZZZZZZZZZZZ"
// Earth & Beyond client (reconstruction): app\Client\ui_registration.cpp. Notes at the end of the file.
#include "..\..\wwlib\registry.h"
#include "..\..\wwlib\ini.h"
#include <map>
#include <time.h>
#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"
#include "ui_registration.h"
#include "fontmanager.h"
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "charview.h"
#include "avatar.h"
#include "ui_combobox.h"
#include "textgadg.h"
#include <algorithm>
#include <stdlib.h>
#include "ww3d.h"
#include "..\shared\g_assert.h"
#include <stdio.h>
#include <stdarg.h>
#include "..\shared\auth_product.h"
#include <string.h>
#include "..\..\wwlib\ref_ptr.h"
#include "layer.h"
#include "tutorial_manager.h"
#include "assetmgr.h"
#include "hanim.h"
#include "texture.h"
#include "dx8renderer.h"
#include "gd_robj.h"
#include "unknown_66b770.h"
#include "gd_uimesh.h"
#include "fontdatabase.h"
#include "fontsys_cursor.h"
#include "local_interface_sort.h"

#include "unknown_7cef30.h"
// ~SubsBundleStruct: unknown_7cef30.h (before RegistrationUnknown568Struct: the order of its member destructors, TS3)
// What the text gadgets get by field (their dynamic initializers open the object, 0x5EED20-0x5EF0A0), and the characters they also allow (client .data 0xB85ECC)
#include "tasks\settings_store.h"





static const int Unknown_BE5DC8 = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08CB8 | Unknown_B08CB4;  // NAME 1 [Unknown_BE5DC8]: 0xBE5DC8
static const int Unknown_BE5DC4 = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08CB8;  // NAME 1 [Unknown_BE5DC4]: 0xBE5DC4
static const int Unknown_BE5DE4 = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 1 [Unknown_BE5DE4]: 0xBE5DE4
static const int Unknown_BE5DCC = Unknown_B08CB0 | Unknown_B08C98;  // NAME 1 [Unknown_BE5DCC]: 0xBE5DCC
static const int Unknown_BE5DA8 = Unknown_B08CB0 | TextGadgetFlags | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 1 [Unknown_BE5DA8]: 0xBE5DA8
static const int Unknown_BE5DB4 = Unknown_B08CB0 | TextGadgetFlags | Unknown_B08C90;  // NAME 1 [Unknown_BE5DB4]: 0xBE5DB4
static const int Unknown_BE5DA4 = Unknown_B08CB0 | TextGadgetFlags;  // NAME 1 [Unknown_BE5DA4]: 0xBE5DA4
static const int Unknown_BE5DBC = Unknown_B08CB0 | Unknown_B08C98 | Unknown_B08CB8 | Unknown_B08C90;  // NAME 1 [Unknown_BE5DBC]: 0xBE5DBC
static const int Unknown_BE5DD4 = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB8 | Unknown_B08C90;  // NAME 1 [Unknown_BE5DD4]: 0xBE5DD4
static const int Unknown_BE5DD8 = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 1 [Unknown_BE5DD8]: 0xBE5DD8
static const int Unknown_BE5DB8 = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08C90;  // NAME 1 [Unknown_BE5DB8]: 0xBE5DB8
static const int Unknown_BE5DAC = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08C94 | Unknown_B08CB8;  // NAME 1 [Unknown_BE5DAC]: 0xBE5DAC
static const int Unknown_BE5DD0 = Unknown_B08CB0 | Unknown_B08C98;  // NAME 1 [Unknown_BE5DD0]: 0xBE5DD0
static const int Unknown_BE5DC0 = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08C90;  // NAME 1 [Unknown_BE5DC0]: 0xBE5DC0
static const int Unknown_BE5DB0 = Unknown_B08CB0 | Unknown_B08C98;  // NAME 1 [Unknown_BE5DB0]: 0xBE5DB0
static const int Unknown_BE5DE0 = Unknown_BE5DC8;  // NAME 1 [Unknown_BE5DE0]: 0xBE5DE0
static const int Unknown_BE5DDC = (Unknown_BE5DAC & ~Unknown_B08CB0) | Unknown_B08CAC;  // NAME 1 [Unknown_BE5DDC]: 0xBE5DDC
static const char *Unknown_B85ECC = "`1UZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ";  // NAME 1 [Unknown_B85ECC]: client .data 0xB85ECC
static const char *Unknown_B85ED0 = "`1TZZZZZZ";  // NAME 1 [Unknown_B85ED0]: client .data 0xB85ED0
static const char *Unknown_B85ED4 = "#.-";  // NAME 1 [Unknown_B85ED4]: client .data 0xB85ED4
#define Unknown_B85ED8 Unknown_B85EDC  // NAME 1 [Unknown_B85ED8]: client .data 0xB85ED8
static const char *Unknown_B85EDC = ",";  // NAME 1 [Unknown_B85EDC]: client .data 0xB85EDC

static const char *ProductEB = "`1RZZZ", *ProductBeta = "`1Q";  // NAME 1 [ProductEB]: client .data 0xB85EE0 (0x5FA0B0 compares +0x10 with it); NAME 1 [ProductBeta]: 0xB85EE4 (0x600000 compares the bundle ids with it)
static const char *ProductMonthly = "`1PZZZ", *Unknown_B85EEC = "62359", *RegistrationGameId = "2184", *ProductTrial = "`1NZZZZZZZZZZ";  // NAME 1 [ProductMonthly]: client .data 0xB85EE8 (unread); NAME 1 [Unknown_B85EEC]: 0xB85EEC (unread); NAME 1 [RegistrationGameId]: 0xB85EF0 (0x600000: 0x7D7E10's third argument, atoi'd against the game features' ids); NAME 1 [ProductTrial]: 0xB85EF4 (0x5FA0B0)
static const char *RegDataFile = "`1MZZZZZZ";  // NAME 1 [RegDataFile]: client .data 0xB85EF8 (0x5F8FD0's INIClass)
static const char *RegistrationKey = "%02d";  // NAME 1 [RegistrationKey]: client .data 0xB85EFC
static const char *RegistrationServerError = "Connection";  // NAME 1 [RegistrationServerError]: client .data 0xB85F00

// The screen's pages by state (client .data 0xB85F08: the model, its font file)
struct RegistrationPageStruct  // NAME 1 [RegistrationPageStruct]: neutral (D10)
{
	const char *Name;			// NAME 1 [Name]: 'RG_A1'
	const char *Ini;			// NAME 1 [Ini]: 'rg_a1.ini'
};
static RegistrationPageStruct RegistrationPages[] = {  // NAME 1 [RegistrationPages]: client .data 0xB85F08
	{ "`1JZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", "`1IZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ" },
	{ "RG_A2", "rg_a2.ini" },
	{ "RG_A3", "rg_a3.ini" },
	{ "RG_A5", "rg_a5.ini" },
	{ "RG_A6", "rg_a6.ini" },
	{ "RG_A7", "rg_a7.ini" },
	{ "RG_A10", "`16ZZZZZZ" },
	{ "RG_A8", "`14ZZZZZZZZZZ" },
	{ "RG_A9", "rg_a9.ini" },
	{ "RG_B1", "rg_b1.ini" },
	{ "RG_C1", "rg_c1.ini" },
	{ "RG_D1", "rg_D1.ini" },
	{ "RG_D3", "rg_D3.ini" },
	{ "RG_D4", "rg_D4.ini" },
	{ "RG_F1", "rg_F1.ini" },
	{ "RG_C2", "rg_c2.ini" },
	{ "RG_C3", "rg_c3.ini" },
	{ "RG_E1", "rg_e1.ini" },
	{ "RG_G1", "rg_G1.ini" },
	{ "RG_I1", "rg_I1.ini" },
	{ "RG_K1", "rg_K1.ini" },
	{ "RG_X2", "rg_X2.ini" },
	{ "RG_X1", "rg_X1.ini" },
	{ "RG_X3", "rg_X3.ini" },
	{ 0, 0 },	// the client's 0xB85FC8 / 0xB85FCC: two null pointers (state 0x18 loads no page)
};

static const char *RegistrationMonths[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec", 0 };  // NAME 1 [RegistrationMonths]: client .data 0xB85FD0 (combo box 0x14)

static const char *StatusStrings[] = {  // NAME 1 [StatusStrings]: client .data 0xB86004
	"Please Wait...",
	"Validating Login Information...",
	"Retrieving Entitlement Status...",
	"Retrieving Billing Information...",
	"Retrieving Subscription Information...",
	"Retrieving Pricing Options...",
	"Retrieving Credit Card List...",
	"Retrieving GameTime Data...",
	"Creating EA Account...",
	"Transmitting Billing Information...",
	"Applying Registration Code...",
	"Applying GameTime Code...",
	"Validating AOL Login Information...",
	"Requesting Member Name...",
	"Requesting Member Password...",
	"Your Account has expired...",
	"Your Account has expired...",

};

static const char *PaymentTypeNames[] = {  // NAME 1 [PaymentTypeNames]: client .data 0xB86048 (0x5F9EB0's G_ASSERT 'typetext')
	0,
	0,
	"Credit Card",
	"GameTime",
	0,
	"Check",
	0
};

static const char *PaymentTypeTexts[] = {  // NAME 1 [PaymentTypeTexts]: client .data 0xB86064 (the descriptions, as 0xB86048's order)
	0,
	0,
	"EA accepts most major US and International Credit Cards, including: Visa, MasterCard, Discover and American Express.",
	"GameTime is a paid block of time that allows you to play Earth & Beyond for a fixed period of time.  You need a GameTime code to use this option.",
	0,
	"EA accepts personal checks for payment for your Earth & Beyond account.  To pay by check, you must contact a customer service representative.",
	0
};
extern const int Unknown_AF6ED8[32] = { 16, 16, 40, 2, 2, 4, 50, 4, 4, 14, 19, 19, 50, 50, 50, 50, 2, 20, 10, 3, 15, 15, 16, 2, 15, 20, 2, 4, 30, 18, 13, 44 };  // NAME 1 [Unknown_AF6ED8]: client .rdata 0xAF6ED8, read by no code (field sizes?); external linkage: VC6 emits no unreferenced file static
static const int DaysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };  // NAME 1 [DaysInMonth]: client .rdata 0xAF6F58 (0x5F9460)

#include "..\shared\ro_funcs.h"
void __cdecl Unknown_5FAE90(RegistrationInterface *self, const char *format, ...);
#include "..\dbgmgr\dbgmgr.h"







// 0xB8139C: the account site's address, a literal in 0x5F2280 (it pushes the address; a static pointer is a load)

#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60), keyed by kernel.h's KernelEventClass
namespace std { template<> __forceinline long *copy(long *_F, long *_L, long *_X) { for (; _F != _L; ++_X, ++_F) *_X = *_F; return (_X); } }  // NAME 2 builder [_F 2, _L 2, _X 2]: VC6 xutility's copy and its parameter names; stage 1 only: the old object had no std::copy<long *> (client 0x60A060: one caller, On_Error 0x5FBC4C; its thunk 0x41964B the update's last); On_Complete's inlined pop_back no longer instantiates it











static const int CardDoubled[10] = { 0, 2, 4, 6, 8, 1, 3, 5, 7, 9 };  // NAME 1 [CardDoubled]: client .rdata 0xAF6F88 (0x603820: a digit doubled, Luhn)

inline SubsInterfaceClass *Get_Unknown1AC()  // NAME 1 [Get_Unknown1AC]: 0xBDA960, inlined in 0x5EF0B0; external: its static's atexit destructor 0x5F0660 has a thunk
{
	static SubsInterfaceClass instance;
	return(&instance);
}



































































































// @0x5EF0B0 (the mode switch as the client lays it out (cmp 3 / je to the end block); the flags +0xC4..+0xCA a member struct with its own constructor (the client loads +0xD0 / +0xD4 / +0xD8's values before the +0xBC store); a dead UnknownD8 read, D272, and the view read through intrface.h's inline Get_View(): NX7, it stands for the second dead read)
RegistrationInterface::RegistrationInterface(UIViewClass *view, LayerClass *layer, int mode) :
	InterfaceMemberClass(view, layer->Peek_Scene()),
	Unknown98(""),
	Unknown9C(""),
	UnknownA0(""),
	UnknownBC(NULL),
	UnknownC0(NULL),
	Flags(),






	UnknownCC(0),
	Layer(layer),
	UnknownD4(mode),
	Unknown118(false),
	Unknown119(false),
	Unknown11A(false),
	Unknown11B(false),
	Unknown11D(false),
	Unknown11E(false),
	Unknown148(0),
	Unknown1AC(Get_Unknown1AC()),
	StatusIndex(0),
	Unknown1C4(0),
	Unknown1C8(true),
	Unknown1C9(false),
	Unknown1CA(false),
	Unknown1CB(false),
	Unknown1CC(false),
	Unknown1CD(false),
	Unknown1CE(false),
	Unknown1CF(false),
	Unknown1D0(false),
	Unknown1D1(false),
	Unknown1D2(false),
	Unknown1D3(false),
	Unknown1D4(false),
	Unknown1D5(false),
	Unknown1D8(""),
	Unknown1E8(""),
	Unknown208(""),
	Unknown228(""),
	Unknown268(2),
	Unknown26C(8),
	Unknown384(0),
	Unknown388(0),
	Unknown38C(2)
	// +0x560 / +0x564 are Unknown478.UnknownE8 / UnknownEC: its constructor zeroes them

{
	switch (mode) {
		case 3: UnknownD4 = 0x17;
		Unknown11D = true;
		Unknown1C8 = false;
		Unknown1C9 = false;
		break;
		case 0x14: UnknownD4 = 1;
		Unknown11B = true;
		break;
		default: UnknownD4 = 0x17;
		Unknown11B = false;
		Unknown11C = false;
		Unknown11D = false;
	}
	UnknownBC = Get_View()->Unknown_28();
	UnknownC0 = UnknownBC->Get_Unknown14()->As_Login_Task();
	InterfaceSortScopeClass scope(this);
	UnknownBC->Unknown_67AB20(3, "comp00a");
	UnknownBC->Unknown_67AB20(4, "FE_NAR_AGG");
	UnknownBC->Create_Narrator();
	KeyList.Add(KernelEventClass(0x1B), (void *)0x2D);
	KeyList.Add(KernelEventClass(0x0D), (void *)6);
	Unknown_5F8FD0();
	Unknown1AC->Initialize(&Sub14C, Unknown98, Unknown9C, UnknownA0, this);
	Unknown1B8 = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("`1YZZZZZZZZZZZZZZZZZZZZ", (MipCountType)0, (WW3DFormat)0, true));
	Unknown1B4 = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("`1XZZZZZZZZZZ", (MipCountType)0, (WW3DFormat)0, true));
	Unknown3C4.EaEmailFlag = true;
	Unknown3C4.ThirdPartyShareFlag = true;
	time_t now = time(NULL);
	struct tm *today = gmtime(&now);
	G_ASSERT(today);
	Unknown124 = *today;
	Unknown3C4.BirthDay = (char)Unknown124.tm_mday;
	Unknown3C4.BirthMonth = (char)(Unknown124.tm_mon + 1);
	Unknown3C4.BirthYear = (short)(Unknown124.tm_year + 1900);
	UnknownBC->Unknown_67AB20(0, "RG_FRAME");
	UnknownBC->Unknown_67B4F0(0);
	UnknownD8.push_back(UnknownD4);
	Unknown_5F3770(UnknownD4);
	TheDX8MeshRenderer.Invalidate();
}

// @0x5F0F10 (through the uncalled 0x5F1660: the client inlines it here as its layer)
RegistrationInterface::~RegistrationInterface()
{
	Unknown_5F1660();
}











// @0x5F1660
void RegistrationInterface::Unknown_5F1660()
{
	Unknown1B8 = NULL;
	Unknown1B4 = NULL;
	SubsInterfaceClass::Unknown_7CF190();
	Deactivate();
	InterfaceMemberClass::Deactivate();
	Unknown_5F3600();
	UnknownBC->Remove_Narrator();
	UnknownBC->Unknown_67A9B0(0);
	UnknownBC->Unknown_67A9B0(3);
	WW3DAssetManager::Get_Instance()->Free_Assets();
	UnknownC0->Mouse->Unknown_515400();
}

// @0x5F1730 (the uncalled 0x5F1940 and 0x5FB030 inlined as the client's layers)
void RegistrationInterface::Update_Render()
{
	Unknown_5F2280();
	for (std::map<int, RegistrationTextStruct>::iterator text = UnknownF8.begin(); text != UnknownF8.end(); ++text) {  // NAME 2 builder
		(*text).second.Gadget->Update();
	}
	std::map<int, RegistrationComboStruct>::iterator combo = Unknown108.begin();
	while (combo != Unknown108.end()) {
		(*combo).second.Combo->Update_Render();
		combo++;
	}
	Unknown_5F1940();










	if (Unknown1C4 != 0 && --Unknown1C4 == 0) {
		Unknown_5FB030();
	}








}

// @0x5F1940
void RegistrationInterface::Unknown_5F1940()
{
	if (UnknownD4 == 0x16) {
		float frames = (float)Unknown1C0->Get_Num_Frames();
		float frame = Unknown1BC->Get_Frame(0);
		float seconds = WW3D::Get_Frame_Time() * 0.001f;
		frame = seconds * 30.0f + frame;
		if (frame > frames) {
			frame = 0.0f;
		}
		Unknown1BC->Set_Frame(0, frame);
		DialogRenderObj->Update_Sub_Object_Transforms();
	}
}

// @0x5F1A10 (the cases in the jump table's layout order, each through the file's own members as the client inlines them; key 0x30 reads 0xBE5BC4 in the case)
bool RegistrationInterface::Process_Input(int key)
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop
	if (Flags.UnknownC5 || !Active) {
		return false;
	}
	switch (key) {
		case 0x2E:
			Unknown_5F87D0();
			Unknown_5F3770(0x15);
			return false;
		case 6:
			Unknown_5FBD30();
			return true;
		case 7:
			Unknown_5F8560();
			return true;
		case 10:
		case 0xB:
		case 0xC:
		case 0x13:
		case 0x1A:
		case 0x1B:
		case 0x1C:
		case 0x1D:
		case 0x1E:
		case 0x1F:
		case 0x20:
		case 0x21:
		case 0x23:
		case 0x24:
		case 0x25:
		case 0x26:
		case 0x2B:
			Unknown_5F8CD0(key, true);
			return true;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 8:
		case 9:
		case 0xD:
		case 0xE:
		case 0xF:
		case 0x10:
		case 0x11:
		case 0x12:
		case 0x17:
		case 0x18:
			Unknown_5F3250(key);
			return false;
		case 0x2F:
			if (!UnknownF8[Unknown148].Gadget->Active) {
				TextGadgetClass *gadget = UnknownF8[Unknown148].Gadget;
				if (gadget->EnterPressed) {
					gadget->EnterPressed = false;
					Unknown_5F8AD0();
				}
			}
			return true;
		case 0x2D:
			if (Unknown11B || Unknown11D) {
				Unknown_5F86F0();
			} else if (UnknownD4 != 0x16 && UnknownD4 != 0x15 && !Flags.UnknownC6 && !Flags.UnknownC7) {
				Flags.UnknownC5 = false;
				Unknown119 = true;
				UnknownBC->Get_Unknown34()->Unknown_588A70("YES_NO", 0, "`1cZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				return true;
			}
			return true;
		case 0x14:
		case 0x16:
			if (UnknownD4 == 10) {
				Unknown_5F9460();
				return InterfaceMemberClass::Process_Input(key);
			}
			break;
		case 0x2A:
			Unknown388 = Unknown108[0x2A].Combo->Get_Selected();
			Unknown38C = Unknown598[Unknown388];
			Unknown_5F84E0("`1bZZZZZZZZZZZZZ", PaymentTypeTexts[Unknown38C]);
			break;
		case 0x29:
			{
				Unknown384 = Unknown108[0x29].Combo->Get_Selected();
				Unknown270 = Unknown578[Unknown384];
				Unknown_5F84E0("`1aZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", Unknown578[Unknown384].Unknown34.c_str());





			}
			break;
		case 0x30:
			{
				ComboboxInterface *open = TheOpenComboBox;  // NAME 2 builder [open 2]
				if (open == NULL) {
					Enable_Buttons(true);
					Unknown_5F2A80(true, NULL);
				} else {
					Unknown_5F8CD0(0, true);
					Enable_Buttons(false);
					Unknown_5F2A80(false, open);
				}
			}
			break;
	}

	return InterfaceMemberClass::Process_Input(key);
}




















































// @0x5F2280 (0x5F2950 out of line, 0x5F1660 inlined twice; the first two combo loops are 0x5F2A80 inlined, the last one written out with ++)
void RegistrationInterface::Unknown_5F2280()
{
	Unknown_5FB0C0();
	if (UnknownD4 == 0xC || UnknownD4 == 0xD) {
		TextGadgetClass *gadget = UnknownF8[0x23].Gadget;
		bool changed = gadget->Dirty;
		gadget->Dirty = false;
		if (changed) {
			if (gadget->Active) {
				char *text = gadget->Get_String();  // NAME 2 builder
				std::vector<RegistrationCardPrefixStruct>::iterator end = Unknown88.end(); std::vector<RegistrationCardPrefixStruct>::iterator prefix = Unknown88.begin();
				for (; prefix != end; prefix++) {
					if ((*prefix).Is_Prefix_Of(text)) {
						break;
					}
				}
				if (prefix != Unknown88.end() && (*prefix).Id != 0) {
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = Unknown5A8.begin();
					for (; entry != Unknown5A8.end(); entry++) {
						if ((*entry).Unknown00 == (*prefix).Id) {
							break;
						}
					}
					if (entry != Unknown5A8.end()) {
						Unknown108[0x22].Combo->Select(entry - Unknown5A8.begin());
					}
				}
				delete[] text;
			}
			gadget->Dirty = true;
		}
	}
	if (UnknownBC->Get_Unknown198()->Is_Idle() && Flags.UnknownC6) {
		Flags.UnknownC6 = false;
		Flags.UnknownC5 = false;
		Enable_Buttons(true);
		Unknown_5F2A80(true, NULL);
	}
	if (Flags.UnknownCA && UnknownBC->Get_Unknown198()->Is_Avatar_Hidden()) {
		Flags.UnknownCA = false;
		if (Flags.UnknownC7) {
			Flags.UnknownC7 = false;
			UnknownC0->Go_Next_Step();
		}
	}
	if (Unknown119) {
		int button = UnknownBC->Get_Unknown34()->Unknown_5890B0("YES_NO");
		if (button != 0) {
			if (button == 1) {
				UnknownBC->Get_Unknown34()->Deactivate();
				Unknown119 = false;
				Unknown_5F1660();
				UnknownC0->Quit();
			} else {
				UnknownBC->Get_Unknown34()->Deactivate();
				Unknown119 = false;
			}
		}
		button = UnknownBC->Get_Unknown34()->Unknown_5890B0("OK");
		if (button != 0) {
			UnknownBC->Get_Unknown34()->Deactivate();
			Unknown119 = false;
			Unknown_5F1660();
			UnknownC0->Quit();
		}
	}
	if (Unknown11A) {
		int button = UnknownBC->Get_Unknown34()->Unknown_5890B0("YES_NO");
		if (button != 0) {
			if (button == 1) {
				UnknownBC->Get_Unknown34()->Deactivate();
				Unknown_7CA2D0()->Unknown_7CB2E0("https://jump-subs.ea.com/SubscribeEntry.jsp?prodID=REG-EB&iPath=3&CancelURL=http%3A%2F%2Fwww.earthandbeyond.ea.com%2F", 1);
				Unknown11A = false;
				UnknownC0->Quit();
			} else {
				UnknownBC->Get_Unknown34()->Deactivate();
				Unknown11A = false;
			}
		}
	}
	bool shown = UnknownBC->Get_Unknown34()->Is_Active();
	if (UnknownBC->Get_Unknown34()->Is_Active() && !Flags.UnknownC5) {
		Flags.UnknownC5 = true;
		Enable_Buttons(false);
		Unknown_5F2A80(false, NULL);
	} else if (!shown && Flags.UnknownC5) {
		Flags.UnknownC5 = false;
		Enable_Buttons(true);
		for (std::map<int, RegistrationComboStruct>::iterator combo = Unknown108.begin(); combo != Unknown108.end(); ++combo) {
			if ((*combo).second.Combo) {
				(*combo).second.Combo->Enable(1);
			}
		}
	}
}










#pragma auto_inline(off)  // device (D302): auto-inline, holds 0x5F2280 (the client calls 0x5F2950 out of line from it; with line 742)
// @0x5F2950
bool RegistrationCardPrefixStruct::Is_Prefix_Of(const char *text) const
{
	return strncmp(text, Prefix.c_str(), Prefix.size()) == 0 ? true : false;
}
#pragma auto_inline(on)  // device (D302): auto-inline, the end of line 736's
// @0x5F2990
void RegistrationInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_5F2990
{
	std::map<int, RegistrationButtonStruct>::iterator button = UnknownE8.begin();
	while (button != UnknownE8.end()) {
		(*button).second.Gadget->Enable(on);
		if ((*button).second.Style) {
			RenderObjClass *model = !(*button).second.InFrame ? DialogRenderObj.Peek() : UnknownBC->Peek_Model();
			FontSys *style = TheFontManager->Get_Style((*button).second.Style, model);
			if (style) {
				style->Set_Alpha(on ? 1.0f : 0.33f);
			}
		}
		button++;
	}
}

// @0x5F2A80
void RegistrationInterface::Unknown_5F2A80(bool on, ComboboxInterface *except)  // NAME 1 neutral
{
	std::map<int, RegistrationComboStruct>::iterator combo = Unknown108.begin();
	while (combo != Unknown108.end()) {
		if ((*combo).second.Combo != except) {
			(*combo).second.Combo->Enable(on);
		}
		combo++;
	}
}





















































































































// @0x5F2B20
void RegistrationInterface::Unknown_5F2B20(int id, const char *name, const char *style, unsigned short key, unsigned short group, bool in_frame)
{
	RenderObjClass *robj = !in_frame ? DialogRenderObj->Get_Sub_Object_By_Name(name) : UnknownBC->Peek_Model()->Get_Sub_Object_By_Name(name);
	G_ASSERT(robj);
	Unknown_496AE0(robj, false);
	UIMeshBttnClass *gadget = new UIMeshBttnClass(robj, *Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 3);	// NAME 2 builder
	RegistrationButtonStruct button;
	button.Gadget = gadget;
	button.Name = name;
	button.Style = style;
	button.Id = id;
	button.Key = key;
	button.Group = group;
	button.Selected = false;
	button.InFrame = in_frame;
	if (group != 0) {
		gadget->Set_Texture(Unknown1B8.Peek());
	}
	UnknownE8.insert(std::map<int, RegistrationButtonStruct>::value_type(id, button));
	Unknown64.Unknown_6870E0(gadget, id, View, true, false);
	if (key != 0) {
		KeyList.Add(KernelEventClass(key), (void *)id);
	}
	robj->Release_Ref();
}

// @0x5F2D30
void RegistrationInterface::Unknown_5F2D30(int id, const char *name, const char *style, int length, const char *text, int next, bool password, unsigned int flags, const char *chars)
{
	RegistrationTextStruct value;
	value.Unknown04 = id;
	value.Unknown08 = (int)style;
	value.Unknown0C = (int)name;
	value.Unknown10 = next;
	FontSysEditGadget *gadget = new FontSysEditGadget(this, length, style, DialogRenderObj.Peek(), flags | Unknown_B08CBC | Unknown_B08CC0, chars);  // NAME 2 builder [gadget 2]
	value.Gadget = gadget;
	gadget->Cursor->Set_Color(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	gadget->Unknown_28(Layer);
	gadget->Set_String(text, 0);
	gadget->Unknown5C = password;
	gadget->TextChanged = true;
	UnknownF8.insert(std::map<int, RegistrationTextStruct>::value_type(id, value));
	Unknown64.Unknown_6870E0(gadget, 0x2F, View, true, false);
	Unknown_5F2B20(id, name, NULL, 0, 0, false);
}

// @0x5F2F90
void RegistrationInterface::Unknown_5F2F90(int id, const char *name, int a, int b)
{
	RegistrationComboStruct value;
	value.Unknown04 = id;
	value.Unknown08 = (int)name;
	value.Combo = new ComboboxInterface(this, Layer, DialogRenderObj.Peek(), name, id, 0x30, a, b, 0);
	Unknown108.insert(std::pair<int, RegistrationComboStruct>(id, value));
}

// @0x5F3110
void RegistrationInterface::Unknown_5F3110()
{
	for (std::map<int, RegistrationButtonStruct>::iterator button = UnknownE8.begin(); button != UnknownE8.end(); button = UnknownE8.begin()) {
		Unknown64.Remove_Gadget((*button).second.Gadget);
		UnknownE8.erase(UnknownE8.begin());
	}
	for (std::map<int, RegistrationTextStruct>::iterator text = UnknownF8.begin(); text != UnknownF8.end(); text = UnknownF8.begin()) {
		(*text).second.Gadget->Activate(false);
		Unknown64.Remove_Gadget((*UnknownF8.begin()).second.Gadget);
		UnknownF8.erase(UnknownF8.begin());
	}
	for (std::map<int, RegistrationComboStruct>::iterator combo = Unknown108.begin(); combo != Unknown108.end(); combo = Unknown108.begin()) {
		ComboboxInterface *box = (*combo).second.Combo;  // NAME 2 builder [box 2]
		box->Change_View(NULL, false);
		if (box) {
			box->Release_Ref();
		}
		Unknown108.erase(Unknown108.begin());
	}
	Unknown148 = 0;
}

// @0x5F3250 (0x5F3470 inlined: the client calls its begin 0x605970 and _Min 0x608450; 0x5F1A10 / 0x5F3770 inline this)
void RegistrationInterface::Unknown_5F3250(int id)
{
	Unknown_5F3470(UnknownE8[id].Group);
	UnknownE8[id].Gadget->Set_Texture(Unknown1B4.Peek());
	UnknownE8[id].Selected = true;
}








// @0x5F33E0
int RegistrationInterface::Unknown_5F33E0(unsigned short group)
{
	std::map<int, RegistrationButtonStruct>::iterator button = UnknownE8.begin();
	while (button != UnknownE8.end()) {
		if (button->second.Group == group) {
			if (button->second.Selected) { return(button->second.Id); }
		}
		button++;
	}
	return(NULL);
}

// @0x5F3470
void RegistrationInterface::Unknown_5F3470(unsigned short group)
{
	std::map<int, RegistrationButtonStruct>::iterator button = UnknownE8.begin();
	while (button != UnknownE8.end()) {
		if ((*button).second.Group == group) {
			(*button).second.Gadget->Set_Texture(Unknown1B8.Peek());
			(*button).second.Selected = false;
		}
		button++;
	}
}

// @0x5F3510
void RegistrationInterface::Unknown_5F3510(int id, bool on)
{
	UIMeshBttnClass *gadget = UnknownE8[id].Gadget;  // NAME 2 builder
	const char *style = UnknownE8[id].Style;
	gadget->Unknown_8C(on);
	if (style) {
		FontSys *font = TheFontManager->Get_Style(style, DialogRenderObj.Peek());
		if (font) {
			font->Set_Hidden(on != 0);
		}
	}
}

// @0x5F3600
void RegistrationInterface::Unknown_5F3600()
{
	Unknown_5F3110();
	switch (UnknownD4) {
		case 0x16:
			Unknown1C0 = NULL;
			delete Unknown1BC;
			Unknown1BC = NULL;
			break;
		case 0x15:
			Unknown_7CA2D0()->Unknown_7CB240(4);
			UnknownC0->Mouse->Unknown_515400();
			break;
	}
	if (Unknown118) {
		TheFontManager->Remove(UnknownBC->Peek_Model());
		Unknown_BE67BC->Unload("RG_FRAME.INI");
		TheFontManager->Remove(DialogRenderObj.Peek());
		Unknown_BE67BC->Unload(RegistrationPages[UnknownD4].Ini);
		Unknown118 = false;
	}
	RenderObjClass *frame = UnknownBC->Peek_Model();
	if (frame) {
		frame->Remove_Sub_Object(DialogRenderObj.Peek());
		DialogRenderObj = NULL;
	}
}























































































































































































































// @0x5F3770 (cases in jump table 0x5F7214's layout order; case 0xC country block in client order, card-type loop exits on end(), D272 UnknownD8.begin() x4 before case 0xD tutorial + x4 post-return)
void RegistrationInterface::Unknown_5F3770(int state)
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop
	Deactivate();
	InterfaceMemberClass::Deactivate();
	Unknown_5F3600();
	if (state == 0x18) {
		UnknownD4 = 0x18;
		InterfaceMemberClass::Activate();
		Activate();
		TheDX8MeshRenderer.Invalidate();
		return;
	}
	RenderObjClass *frame = UnknownBC->Peek_Model();
	DialogRenderObj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(RegistrationPages[state].Name));
	((DialogRenderObj) ? (void)0 : G_Assert_Report("`4WZZZZZZZZZZ", __FILE__, __LINE__));
	frame->Add_Sub_Object(DialogRenderObj.Peek());
	Unknown_BE67BC->Load("RG_FRAME.INI");
	TheFontManager->Add(frame);
	Unknown_BE67BC->Load(RegistrationPages[state].Ini);
	TheFontManager->Add(DialogRenderObj.Peek());
	Unknown118 = true;
	Unknown_5F2B20(0x2E, "Button_Privacy", "`4VZZZZZZZZZZ", 0, 0, true);
	if (state == 0x15 || state == 0x16) Unknown_5F8DB0(false); else Unknown_5F8DB0(true);
	Unknown_Debug_Printf("`4TZZZZZZZZZZZZZZZZ", RegistrationPages[state].Name, RegistrationPages[state].Ini);
	UnknownD4 = state;
	UnknownBC->Get_Unknown198()->Stop_Tutorial();
	switch (UnknownD4) {
		case 0:
			Unknown_5F2B20(1,"RADIO_YES",0,0,1,0); Unknown_5F2B20(2,"`4RZZZZZZZZZZZZZZZZZZZZ",0,0,1,0);
			Unknown_5F2B20(5,"`4QZZZZZZZZZZZZZ",0,0,1,0); Unknown_5F3250(Unknown268);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","`4PZZZZZZZZZZZZZZZZZZZZZZZZZZ",0,0,0); Unknown_5F2B20(6,"RIGHT_BUTTON","`4NZZZZZZ",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`4LZZZZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`4LZZZZZZZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`4LZZZZZZZZZZZZZZZZ");
			}
			break;
		case 6:
			Unknown_5F2B20(8,"RADIO_NAME",0,0,1,0); Unknown_5F2B20(9,"`4JZZZZZZZZZZZZZZZZ",0,0,1,0);
			Unknown_5F3250(Unknown26C); Unknown_5F2B20(0x2d,"`4OZZZZZZ","`4IZZZZZZ",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`4HZZZZZZZZZZ",0,0,0); Unknown_5F2B20(7,"MIDDLE_BUTTON","`4GZZZZZZZZZZ",0,0,0);
			break;
		case 7:
			Unknown_5F2D30(0x13,"`4DZZZZZZZZZZZZZZZZ","ENTRY_EMAIL_RG_A8",0x28,Unknown258.c_str(),0,0,Unknown_BE5DDC, Unknown_B85ED0); Unknown_5F2B20(0x2d,"`4OZZZZZZ","`4CZZZZZZZZZZZZZZZZZZZZ",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`4BZZZZZZZZZZ",0,0,0); Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A8",0,0,0);
			if (Unknown258.empty()) {
				Unknown_5F8CD0(0x13, true);
			}
			break;
		case 8:
			Unknown_5F2D30(10,"`48ZZZZZZZZZZZZZZZZ","`49ZZZZZZZZZZ",0x10,Unknown248.c_str(),0,0,Unknown_BE5DE0, 0); Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_A9",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A9",0,0,0); Unknown_5F2B20(7,"MIDDLE_BUTTON","`45ZZZZZZZZZZZZZ",0,0,0);
			if (Unknown248.empty()) {
				Unknown_5F8CD0(10, true);
			}
			break;
		case 1:
			Unknown_5F2D30(10,"`43ZZZZZZZZZZZZZZZZ","`44ZZZZZZZZZZZZZ",0x10,Unknown1D8.c_str(),0xb,0, Unknown_BE5DC8,0); Unknown_5F2D30(0xb,"`41ZZZZZZZZZZZZZZZZ","`42ZZZZZZZZZZZZZZZZ",0x10,Unknown1E8.c_str(),10,1, Unknown_BE5DC4,Unknown_B85EDC);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","`40ZZZZZZZZZZZZZZZZZZZZ",0,0,0); Unknown_5F2B20(6,"RIGHT_BUTTON","`3zZZZZZZZZZZZZZ",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","`3yZZZZZZZZZZZZZZZZZZZZ",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`3xZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`3xZZZZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`3xZZZZZZZZZZZZZ");
			}
			if (Unknown1D8.empty()) {
				Unknown_5F8CD0(10, true);
			}
			break;
		case 3:
			Unknown_5F2D30(10,"`43ZZZZZZZZZZZZZZZZ","`3wZZZZZZZZZZZZZZZZ",0x10,Unknown1D8.c_str(),0xb,0, Unknown_BE5DC8,0); Unknown_5F2D30(0xb,"`41ZZZZZZZZZZZZZZZZ","`3vZZZZZZZZZZZZZZZZ",0x10,Unknown1E8.c_str(),0xc,1, Unknown_BE5DC4,0);
			Unknown_5F2D30(0xc,"`3tZZZZZZ","Entry_Retype_RG_A5",0x10,Unknown1F8.c_str(),10,1, Unknown_BE5DC4,0); Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_A5",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`3rZZZZZZZZZZZZZZZZZZZZ",0,0,0); Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A5",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`3pZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`3pZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`3pZZZZZZZZZZ");
			}
			if (Unknown1D8.empty()) {
				Unknown_5F8CD0(10, true);
			}
			break;
		case 2:
			Unknown_5F2B20(1,"RADIO_YES",0,0,1,0); Unknown_5F2B20(2,"`4RZZZZZZZZZZZZZZZZZZZZ",0,0,1,0);
			Unknown_5F3250(Unknown1C9 ? 1 : 2); Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_A3",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A3",0,0,0); Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A3",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG4")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("REG4", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG4");
			}
			break;
		case 4:
			Unknown_5F2D30(10,"`43ZZZZZZZZZZZZZZZZ","`3kZZZZZZZZZZZZZZZZ",0x10,Unknown1D8.c_str(),0xb,0, Unknown_BE5DC8,0); Unknown_5F2D30(0xb,"`41ZZZZZZZZZZZZZZZZ","`3jZZZZZZZZZZZZZZZZ",0x10,Unknown208.c_str(),10,1, Unknown_BE5DC4,0);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_A6",0,0,0); Unknown_5F2B20(6,"RIGHT_BUTTON","`3hZZZZZZ",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A6",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`3fZZZZZZZZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`3fZZZZZZZZZZZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`3fZZZZZZZZZZZZZZZZZZZZ");
			}
			if (Unknown1D8.empty()) {
				Unknown_5F8CD0(10, true);
			}
			break;
		case 5:
			Unknown_5F2D30(0xb,"`41ZZZZZZZZZZZZZZZZ","`3eZZZZZZZZZZZZZZZZ",0x10,Unknown1E8.c_str(),0xc,1, Unknown_BE5DC4,0); Unknown_5F2D30(0xc,"`3tZZZZZZ","ENTRY_RETYPE_RG_A7",0x10,Unknown1F8.c_str(),0xb,1, Unknown_BE5DC4,0);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_A7",0,0,0); Unknown_5F2B20(6,"RIGHT_BUTTON","`3bZZZZZZ",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A7",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`3ZZZZZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`3ZZZZZZZZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`3ZZZZZZZZZZZZZZZZZ");
			}
			if (Unknown1E8.empty()) {
				Unknown_5F8CD0(0xb, true);
			}
			break;
		case 9:
			Unknown_5F2B20(0xd,"`3YZZZZZZZZZZZZZZZZ",0,0,1,0); Unknown_5F2B20(0xe,"`3XZZZZZZZZZZZZZZZZ",0,0,1,0);
			Unknown_5F2B20(0xf,"`3WZZZZZZZZZZZZZZZZ",0,0,1,0); Unknown_5F2B20(0x10,"`3VZZZ",0,0,1,0);
			Unknown_5F2B20(0x11,"Radio_05",0,0,1,0); Unknown_5F2B20(0x12,"Radio_06",0,0,1,0);
			Unknown_5F3250(0x12); Unknown_5F2B20(0x2d,"`4OZZZZZZ","`3SZZZ",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`3RZZZZZZ",0,0,0); Unknown_5F8520("`3QZZZZZZ", Unknown3C4.Unknown00[0].c_str());
			Unknown_5F8520("`3PZZZZZZ", Unknown3C4.Unknown00[1].c_str()); Unknown_5F8520("LABEL_SUGGEST03_RG_B1", Unknown3C4.Unknown00[2].c_str());
			Unknown_5F8520("`3NZZZZZZZZZZZZZZZZ", Unknown3C4.Unknown00[3].c_str()); Unknown_5F8520("LABEL_SUGGEST05_RG_B1", Unknown3C4.Unknown00[4].c_str());
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`3LZZZZZZZZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`3LZZZZZZZZZZZZZZZZZZZZ", false); TutorialManagerClass::Get_Instance()->Set_Completed("`3LZZZZZZZZZZZZZZZZZZZZ");
			}
			break;
		case 10:
			{
				Unknown_5F2D30(0x13, "`3JZZZZZZZZZZZZZZZZZZZZ", "`3KZZZZZZZZZZZZZZZZZZZZ", 0x28, Unknown3C4.Email.c_str(), 0, 0, Unknown_BE5DAC, Unknown_B85ED0);
				Unknown_5F2F90(0x16, "`3IZZZZZZZZZZZZZZZZZZZZ", 5, 5); Fill_Year_Combo(1900, Unknown124.tm_year + 1900);
				if (Unknown3C4.BirthYear > 0) { char buffer[6];
					_snprintf(buffer, 5, "%d", (int)Unknown3C4.BirthYear); Unknown108[0x16].Combo->Select_By_Text(buffer);
				} else {
					Unknown108[0x16].Combo->Select(0);
				}
				Unknown_5F2F90(0x14, "`3HZZZ", 4, 5); Unknown108[0x14].Combo->Add_Items(RegistrationMonths);
				if (Unknown3C4.BirthMonth > 0) { Unknown108[0x14].Combo->Select(Unknown3C4.BirthMonth - 1); } else { Unknown108[0x14].Combo->Select(0); } Unknown_5F2F90(0x15, "`3GZZZZZZZZZZZZZZZZZZZZZZZ", 2, 5);
				Unknown_5F9460();
				if (Unknown3C4.BirthDay > 0) { Unknown108[0x15].Combo->Select(Unknown3C4.BirthDay - 1); } else { Unknown108[0x15].Combo->Select(0); }
				Unknown_5F2B20(0x17, "RADIO_MALE", 0, 0, 1, false);
				Unknown_5F2B20(0x18, "RADIO_FEMALE", 0, 0, 1, false);
				Unknown_5F3250((Unknown3C4.Gender != 0) + 0x17);
				Unknown_5F2F90(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (Unknown3C4.Country.size() != 0) {
					Unknown108[0x19].Combo->Select_By_Text(Unknown3C4.Country.c_str());
				} else {
					Unknown108[0x19].Combo->Select_By_Text(UnknownA4);
				}
				Unknown_5F2B20(0x2d,"`4OZZZZZZ","`3CZZZZZZZZZZ",0,0,0);
				Unknown_5F2B20(6,"RIGHT_BUTTON","`3BZZZZZZZZZZ",0,0,0);
				Unknown_5F2B20(7,"MIDDLE_BUTTON","`3AZZZZZZZZZZ",0,0,0);
				if (!TutorialManagerClass::Get_Instance()->Is_Completed("`39ZZZZZZ")) {
					UnknownBC->Get_Unknown198()->Start_Tutorial("`39ZZZZZZ", false);
					TutorialManagerClass::Get_Instance()->Set_Completed("`39ZZZZZZ");
				}
				if (Unknown3C4.Email.empty()) {
					Unknown_5F8CD0(0x13, true);
				}
			}
			break;
		case 0xF:
			Unknown_5F2B20(1, "`38ZZZZZZZZZZZZZZZZ", 0, 0, 1, false);
			Unknown_5F2B20(2, "`37ZZZZZZZZZZZZZZZZ", 0, 0, 1, false);
			Unknown_5F3250(Unknown3C4.EaEmailFlag ? 1 : 2);
			Unknown_5F2B20(3, "`36ZZZZZZZZZZZZZZZZ", 0, 0, 2, false);
			Unknown_5F2B20(4, "`35ZZZ", 0, 0, 2, false);
			Unknown_5F3250(Unknown3C4.ThirdPartyShareFlag ? 3 : 4);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","`34ZZZZZZZZZZ",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`33ZZZZZZZZZZ",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","`32ZZZZZZZZZZ",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG9")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("REG9", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG9");
			}
			break;
		case 16:
			Unknown_5F2D30(0x13,"`2zZZZZZZZZZZZZZZZZ","ENTRY_PARENT_RG_C3",0x28,Unknown3C4.ParentalEmail.c_str(),0,0, Unknown_BE5DAC,Unknown_B85ED0);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_C3",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`2xZZZ",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_C3",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`2vZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`2vZZZZZZZZZZ", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("`2vZZZZZZZZZZ");
			}
			if (Unknown3C4.ParentalEmail.empty()) {
				Unknown_5F8CD0(0x13, true);
			}
			break;
		case 0x11:
			Unknown_5F2D30(0x2B, "`2tZZZZZZZZZZZZZZZZ", "`2uZZZZZZZZZZZZZZZZ", 0x13, Unknown228.c_str(), 0x2B, 0, Unknown_BE5DB8, 0);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_E1",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","`2r",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_E1",0,0,0);
			Unknown_5F3510(7, Unknown1D0);
			if (Unknown228.size() == 0 || Unknown1D0) {
				Unknown_5F8CD0(0x2B, true);
			}
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`2pZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`2pZZZZZZZZZZ", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("`2pZZZZZZZZZZ");
			}
			break;
		case 0x14:
			Unknown_5F2D30(0x2B, "`2tZZZZZZZZZZZZZZZZ", "`2oZZZZZZZZZZZZZZZZ", 0x13, Unknown238.c_str(), 0x2B, 0, Unknown_BE5DB8, 0);
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_K1",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_K1",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","`2lZZZZZZZZZZ",0,0,0);
			if (Unknown238.size() == 0 || Unknown1D0) {
				Unknown_5F8CD0(0x2B, true);
			}
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`2kZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`2kZZZZZZ", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("`2kZZZZZZ");
			}
			break;
		case 0xC:
			{

				Unknown_5F2D30(0x1a,"`2iZZZZZZZZZZZZZZZZ","`2jZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown04.c_str(),0x1b,0, Unknown_BE5DA8,0);
				Unknown_5F2D30(0x1b,"`2gZZZ","`2hZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown14.c_str(),0x1c,0, Unknown_BE5DA8,0);
				Unknown_5F2D30(0x1c,"`2eZZZZZZZZZZ","ENTRY_ADDRESS1_RG_D3",0x32,Unknown478.Unknown24.c_str(),0x1d,0, Unknown_BE5DE4,Unknown_B85ED4);
				Unknown_5F2D30(0x1d,"ENTRY_ADDRESS2","ENTRY_ADDRESS2_RG_D3",0x32,Unknown478.Unknown34.c_str(),0x1e,0, Unknown_BE5DE4,Unknown_B85ED4);
				Unknown_5F2D30(0x1e,"`2aZZZZZZZZZZZZZ","`2bZZZZZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown44.c_str(),0x1f,0, Unknown_BE5DD8,0);
				Unknown_5F2D30(0x1f,"`2YZZZZZZZZZZZZZ","`2ZZZZZZZZZZZZZZZZZZZZZ",2,Unknown478.Unknown54.c_str(),0x20,0,Unknown_BE5DB4, 0);
				Unknown_5F2D30(0x20,"`2WZZZZZZZZZZ","ENTRY_ZIP_RG_D3",10,Unknown478.PostalCode.c_str(),0x21,0,Unknown_BE5DBC, Unknown_B85ED8);
				Unknown_5F2D30(0x21,"ENTRY_PHONE","ENTRY_PHONE_RG_D3",0xf,Unknown478.Phone.c_str(),0x23,0, Unknown_BE5DCC,Unknown_B85ECC);
				Unknown_5F2D30(0x23,"`2SZZZZZZ","ENTRY_CARD_RG_D3",0x10,Unknown478.UnknownA8.c_str(),0,0, Unknown_BE5DD0,0);
				Unknown_5F2F90(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (!Unknown478.Country.empty()) {
					Unknown108[0x19].Combo->Select_By_Text(Unknown478.Country.c_str());
					Unknown108[0x19].Combo->Enable(0);
				} else if (Unknown3C4.Country.size() != 0) {
					Unknown108[0x19].Combo->Select_By_Text(Unknown3C4.Country.c_str());
					Unknown108[0x19].Combo->Enable(0);
				} else {
					Unknown108[0x19].Combo->Select_By_Text(UnknownA4);
				}


				Unknown_5F2F90(0x22, "`2RZZZZZZZZZZZZZZZZ", 0x13, 4);
				Unknown_5F9A90();
				Unknown108[0x22].Combo->Select(0);
				{
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = Unknown5A8.begin();
					std::vector<RegistrationUnknown5A8Struct>::iterator last = Unknown5A8.end();
					for (; entry != last; entry++) {
						if ((*entry).Unknown00 == Unknown478.Unknown94.Unknown00) {
							break;
						}
					}
					if (entry != Unknown5A8.end()) {
						Unknown108[0x22].Combo->Select(entry - Unknown5A8.begin());
					}
				}
				Unknown_5F2F90(0x14, "`3HZZZ", 4, 5);
				Unknown108[0x14].Combo->Add_Items(RegistrationMonths);
				if (Unknown478.ExpireMonth > 0) { Unknown108[0x14].Combo->Select(Unknown478.ExpireMonth - 1); } else { Unknown108[0x14].Combo->Select(0); }
				Unknown_5F2F90(0x16, "`3IZZZZZZZZZZZZZZZZZZZZ", 5, 5);
				Fill_Year_Combo(Unknown124.tm_year + 1900, Unknown124.tm_year + 1910);
				if (Unknown478.ExpireYear > 0) { char buffer[6];
					_snprintf(buffer, 5, "%d", Unknown478.ExpireYear);
					Unknown108[0x16].Combo->Select_By_Text(buffer);
				} else {
					Unknown108[0x16].Combo->Select(0);
				}
				if (Unknown1CD) Unknown_5F84E0("`2OZZZZZZZZZZZZZ", "`2QZZZZZZZZZZ"); else Unknown_5F84E0("`2OZZZZZZZZZZZZZ", "`2PZZZZZZZZZZ");
				Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_D3",0,0,0);
				Unknown_5F2B20(6,"RIGHT_BUTTON","`2MZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ",0,0,0);
				Unknown_5F2B20(7,"MIDDLE_BUTTON","`2LZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ",0,0,0);
				Unknown_5F3510(7, Unknown1D0);
				if (!Unknown1CD) {
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("`2KZZZZZZZZZZZZZZZZZZZZ")) {
						UnknownBC->Get_Unknown198()->Start_Tutorial("`2KZZZZZZZZZZZZZZZZZZZZ", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("`2KZZZZZZZZZZZZZZZZZZZZ");
					}
				}
				if (Unknown478.Unknown04.empty()) {
					Unknown_5F8CD0(0x1A, true);
				}
			}
			break;




































































































































		case 0xD:
			{

				Unknown_5F2D30(0x1a,"`2iZZZZZZZZZZZZZZZZ","`2JZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown04.c_str(),0x1b,0, Unknown_BE5DA8,0);
				Unknown_5F2D30(0x1b,"`2gZZZ","`2IZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown14.c_str(),0x1c,0, Unknown_BE5DA8,0);
				Unknown_5F2D30(0x1c,"`2eZZZZZZZZZZ","`2HZZZZZZZZZZZZZZZZ",0x32,Unknown478.Unknown24.c_str(),0x1d,0, Unknown_BE5DE4,Unknown_B85ED4);
				Unknown_5F2D30(0x1d,"ENTRY_ADDRESS2","`2GZZZZZZZZZZ",0x32,Unknown478.Unknown34.c_str(),0x1e,0, Unknown_BE5DE4,Unknown_B85ED4);
				Unknown_5F2D30(0x1e,"`2aZZZZZZZZZZZZZ","ENTRY_CITY_RG_D4",0x32,Unknown478.Unknown44.c_str(),0x1f,0, Unknown_BE5DD8,0);
				Unknown_5F2D30(0x1f,"`2YZZZZZZZZZZZZZ","`2EZZZZZZZZZZZZZZZZZZZZ",0x14,Unknown478.Unknown54.c_str(),0x20,0, Unknown_BE5DA4,0);
				Unknown_5F2D30(0x20,"`2WZZZZZZZZZZ","`2DZZZZZZZZZZZZZZZZZZZZ",10,Unknown478.PostalCode.c_str(),0x21,0,Unknown_BE5DD4, Unknown_B85ED8);
				Unknown_5F2D30(0x21,"ENTRY_PHONE","`2CZZZZZZZZZZZZZZZZZZZZ",0xf,Unknown478.Phone.c_str(),0x23,0, Unknown_BE5DCC,Unknown_B85ECC);
				Unknown_5F2D30(0x23,"`2SZZZZZZ","ENTRY_CARD_RG_D4",0x14,Unknown478.UnknownA8.c_str(),0x25,0, Unknown_BE5DD0,0);
				Unknown_5F2D30(0x25,"`29ZZZZZZZZZZZZZ","ENTRY_MONTH_RG_D4",2,Unknown478.StartMonth.c_str(),0x26,0,Unknown_BE5DB0, 0);
				Unknown_5F2D30(0x26,"`27ZZZZZZZZZZZZZ","`28ZZZZZZZZZZZZZZZZ",4,Unknown478.StartYear.c_str(),0x24,0,Unknown_BE5DB0,0);
				Unknown_5F2D30(0x24,"ENTRY_ISSUER","ENTRY_ISSUER_RG_D4",2,Unknown478.Issuer.c_str(),0,0,Unknown_BE5DC0, 0);
				Unknown_5F2F90(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (!Unknown478.Country.empty()) { Unknown108[0x19].Combo->Select_By_Text(Unknown478.Country.c_str()); Unknown108[0x19].Combo->Enable(0); }
				else if (Unknown3C4.Country.size() != 0) { Unknown108[0x19].Combo->Select_By_Text(Unknown3C4.Country.c_str()); Unknown108[0x19].Combo->Enable(0); }
				else { G_ASSERT(0);
					Unknown108[0x19].Combo->Select_By_Text(UnknownA4); Unknown108[0x19].Combo->Enable(0); }








				Unknown_5F2F90(0x22, "`2RZZZZZZZZZZZZZZZZ", 0x13, 4);
				Unknown_5F9A90();
				Unknown108[0x22].Combo->Select(0);
				{
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = Unknown5A8.begin();
					std::vector<RegistrationUnknown5A8Struct>::iterator last = Unknown5A8.end();
					for (; entry != last; entry++) {
						if ((*entry).Unknown00 == Unknown478.Unknown94.Unknown00) {
							break;
						}
					}
					if (entry != Unknown5A8.end()) {
						Unknown108[0x22].Combo->Select(entry - Unknown5A8.begin());
					}
				}
				Unknown_5F2F90(0x14, "`3HZZZ", 4, 5);
				Unknown108[0x14].Combo->Add_Items(RegistrationMonths);
				if (Unknown478.ExpireMonth > 0) { Unknown108[0x14].Combo->Select(Unknown478.ExpireMonth - 1); } else { Unknown108[0x14].Combo->Select(0); }
				Unknown_5F2F90(0x16, "`3IZZZZZZZZZZZZZZZZZZZZ", 5, 5);
				Fill_Year_Combo(Unknown124.tm_year + 1900, Unknown124.tm_year + 1910);
				if (Unknown478.ExpireYear > 0) { char buffer[6];
					_snprintf(buffer, 5, "%d", Unknown478.ExpireYear);
					Unknown108[0x16].Combo->Select_By_Text(buffer);
				} else {
					Unknown108[0x16].Combo->Select(0);
				}
				if (Unknown1CD) Unknown_5F84E0("`24ZZZZZZZZZZZZZ", "`2QZZZZZZZZZZ"); else Unknown_5F84E0("`24ZZZZZZZZZZZZZ", "`2PZZZZZZZZZZ");
				Unknown_5F2B20(0x2d,"`4OZZZZZZ","`23ZZZZZZZZZZ",0,0,0);
				Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_D4",0,0,0);
				Unknown_5F2B20(7,"MIDDLE_BUTTON","`21ZZZZZZZZZZ",0,0,0);
				Unknown_5F3510(7, Unknown1D0); UnknownD8.begin(); UnknownD8.begin(); UnknownD8.begin(); UnknownD8.begin();  // device (D302): dead-read x4, holds 0x5F3770 0x604E70 0x604F50 with line 1815 (N36 2026-12-06: measured "free" at trybatch's keys, where 0x5F3770 is not exact, but its residue 14 -> 526 without them) (D272: exact 0x6092D0 cuts and 0x5F6D01..0x5F6D41 out of line)
				if (!Unknown1CD) {
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("`2KZZZZZZZZZZZZZZZZZZZZ")) {
						UnknownBC->Get_Unknown198()->Start_Tutorial("`2KZZZZZZZZZZZZZZZZZZZZ", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("`2KZZZZZZZZZZZZZZZZZZZZ");
					}
				}
				if (Unknown478.Unknown04.empty()) {
					Unknown_5F8CD0(0x1A, true);
				}
			}
			break;
		case 0xB:
			Unknown_5F2F90(0x2A, "`20ZZZZZZZZZZZZZZZZZZZZ", 0x14, min(5, (int)Unknown578.size()));
			Unknown_5F9EB0();
			Unknown108[0x2A].Combo->Select(Unknown388);
			Unknown38C = Unknown598[Unknown388];
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_D1",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_D1",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_D1",0,0,0);
			Unknown_5F84E0("`1bZZZZZZZZZZZZZ", PaymentTypeTexts[Unknown38C]);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`1wZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`1wZZZZZZZZZZ", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("`1wZZZZZZZZZZ");
			}
			break;
		case 0xE:
			Unknown_5F2F90(0x29, "`20ZZZZZZZZZZZZZZZZZZZZ", 0x2D, min(5, (int)Unknown578.size()));
			Unknown_5F9C90();
			Unknown108[0x29].Combo->Select(Unknown384);
			Unknown270 = Unknown578[Unknown384];
			Unknown_5F84E0("`1aZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", Unknown270.Unknown34.c_str());
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_F1",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_F1",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_F1",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG15")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("REG15", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG15");
			}
			break;
		case 0x12:
			Unknown_5F2B20(0x2d,"`4OZZZZZZ","LEFT_BUTTON_RG_G1",0,0,0);
			Unknown_5F2B20(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_G1",0,0,0);
			Unknown_5F2B20(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_G1",0,0,0);
			if (!Unknown1CD) {
				if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG16")) {
					UnknownBC->Get_Unknown198()->Start_Tutorial("REG16", false);
					TutorialManagerClass::Get_Instance()->Set_Completed("REG16");
				}
			} else {
				Unknown_5F84E0("WRAP_LABEL_RG_G1", "`1nZZZZZZZZZZZZZZZZZZZZ");
			}
			break;
		case 0x13:
			Unknown_5FAC90();
			if (Unknown11B) {
				Unknown_5F84E0("`1kZZZZZZZZZZZZZ", "`1lZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
			}
			Unknown_5F2B20(6, "MIDDLE_BUTTON", "MIDDLE_BUTTON_RG_I1", 0, 0, false);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("`1iZZZZZZZZZZZZZ")) {
				UnknownBC->Get_Unknown198()->Start_Tutorial("`1iZZZZZZZZZZZZZ", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("`1iZZZZZZZZZZZZZ");
			}
			break;
		case 0x15:
			Unknown1C4 = 10;
			Unknown_5F2B20(7, "MIDDLE_BUTTON", "`1hZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0, 0, false);
			break;
		case 0x16:
			Unknown1BC = new HAnimComboClass(1);
			Unknown1C0 = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("`1gZZZZZZZZZZZZZZZZZZZZ"));
			Unknown1BC->Set_Motion(0, Unknown1C0.Peek());
			Unknown1BC->Set_Weight(0, 1.0f);
			DialogRenderObj->Set_Animation(Unknown1BC);
			break;
		case 0x17:
			Unknown_5F2B20(0x2D, "`4OZZZZZZ", "LEFT_BUTTON_RG_X3", 0, 0, false);
			Unknown_5F2B20(6, "RIGHT_BUTTON", "`1eZZZZZZZZZZ", 0, 0, false);
			break;
	}
	InterfaceMemberClass::Activate();
	Activate();
	TheDX8MeshRenderer.Invalidate(); return; UnknownD8.begin(); UnknownD8.begin(); UnknownD8.begin();  // device (D302): dead-read x3 (2: residue 338) after the return, holds 0x5F3770 0x604E70 0x604F50 with line 1733 (D272: nested budget for case 0xC 0x6092D0 cuts)
}










































// @0x5F84E0
void RegistrationInterface::Unknown_5F84E0(const char *name, const char *text)
{
	FontGroup *font = TheFontManager->Find(DialogRenderObj.Peek());  // NAME 2 builder
	if (font) {
		font->Unknown_6D0A70(name, text);
	}
}

// @0x5F8520
void RegistrationInterface::Unknown_5F8520(const char *name, const char *text)
{
	FontSys *style = TheFontManager->Get_Style(name, DialogRenderObj.Peek());
	if (style) {
		style->Change_Text(text, 0);
	}
}

// @0x5F8560 (0x5F86F0, 0x5F89F0 inlined; 0x5F1A10's case 7 inlines this)
void RegistrationInterface::Unknown_5F8560()
{
	if ((UnknownD4 == 1 && Unknown11B) || (UnknownD4 == 0 && Unknown11D) || UnknownD4 == 0x17)
		Unknown_5F86F0();
	else {
		int prev = Unknown_5F89F0();  // NAME 2 builder
		Unknown_5F3770(prev);
	}
}

















// @0x5F86F0 (0x5F8560 and 0x5F1A10's key 0x2D inline it; its 0x5F2A80 inlined here, a call there)
void RegistrationInterface::Unknown_5F86F0()
{
	Enable_Buttons(false);
	Unknown_5F2A80(false, NULL);
	Flags.UnknownCA = true;
	Flags.UnknownC7 = true;
	UnknownBC->Get_Unknown198()->Stop_Tutorial();
	UnknownBC->Unknown_67A8D0(true);
	UnknownC0->Go_Next_Step();
}







// @0x5F87D0
void RegistrationInterface::Unknown_5F87D0()
{
	UnknownD8.push_back(UnknownD4);
}

// @0x5F89F0
int RegistrationInterface::Unknown_5F89F0()
{
	int state = Unknown_5F8A90();
	if (!UnknownD8.empty())	// unbraced !empty() matches the client's 0x5F89F0 inlining depth and budget in 0x5FBD30 and 0x600000
		UnknownD8.pop_back();
	return(state);
}


// @0x5F8A90
int RegistrationInterface::Unknown_5F8A90()
{
	if (UnknownD8.size() != 0) {
		return(UnknownD8.back());
	}
	return(0);
}

// @0x5F8AD0 (0x5F8CD0 inlined twice: six operator[]; 0x5F1A10's key 0x2F inlines this)
void RegistrationInterface::Unknown_5F8AD0()
{
	if (UnknownF8[Unknown148].Unknown10 != 0) {
		UnknownF8[Unknown148].Gadget->Activate(false);
		Unknown_5F8CD0(UnknownF8[Unknown148].Unknown10, true);
	} else {
		Unknown_5F8CD0(Unknown148, false);
	}
}













// @0x5F8CD0 (0x5F1A10's focus keys and key 0x30 inline it with on = true)
void RegistrationInterface::Unknown_5F8CD0(int id, bool on)
{
	if (Unknown148 != id && Unknown148 != 0) {
		UnknownF8[Unknown148].Gadget->Activate(false);
	}
	if (id != 0) {
		UnknownF8[id].Gadget->Activate(on);
	}
	Unknown148 = on ? id : 0;
}



// @0x5F8DB0
void RegistrationInterface::Unknown_5F8DB0(bool arg)
{
	RenderObjClass *frame = UnknownBC->Peek_Model();
	RenderObjClass *button = frame->Get_Sub_Object_By_Name("Button_Privacy");
	FontSys *style = TheFontManager->Get_Style("`4VZZZZZZZZZZ", frame);
	if (arg) {
		button->Set_Hidden(0);
		if (style) {
			style->Unknown4E4 = true;
			style->Set_Animation_Hidden(0);
			style->Unknown_6D5EF0(0);
			style->Set_Hidden(0);
		}
	} else {
		button->Set_Hidden(1);
		if (style) {
			style->Unknown4E4 = false;
			style->Set_Animation_Hidden(1);
			style->Unknown_6D5EF0(1);
			style->Set_Hidden(1);
		}
	}
	button->Release_Ref();
}
#pragma auto_inline(off)  // device (D302): auto-inline, holds 0x5F9460 (the client calls 0x5F8EA0 out of line from it and 0x5FBD30; with line 2034)
// @0x5F8EA0
bool RegistrationInterface::Unknown_5F8EA0(int month, int day, int year)
{
	if (year < 1900) {
		return(false);
	}
	if (month <= 0) {
		return(false);
	}
	int days = DaysInMonth[month - 1];
	bool valid = true;
	if (year % 4 == 0 && (year % 400 == 0 || year % 100 != 0) && month == 2) {
		days = 29;
	} else if (month < 1 || month > 12) {
		valid = false;
	}
	if (valid) {
		if (day < 1 || day > days) {
			valid = false;
		}
	}
	return(valid);
}

#pragma auto_inline(on)  // device (D302): auto-inline, the end of line 2009's
// @0x5F8F60
bool RegistrationInterface::Unknown_5F8F60(const char *text)
{
	if (text && strlen(text) != 0) {
		if (strchr(text, '@') && strchr(text, '.')) {
			return(true);
		}
	}
	return(false);
}

// @0x5F8FD0
void RegistrationInterface::Unknown_5F8FD0()
{
	INIClass ini(RegDataFile);
	ini.Get_String(Unknown98, "`4hZZZ", "`4iZZZZZZZZZZZZZZZZZZZZ", "");
	ini.Get_String(Unknown9C, "`4hZZZ", "`4gZZZ", "");
	ini.Get_String(UnknownA0, "`4hZZZ", "`4fZZZ", "");
	ini.Get_String(UnknownA4, "Settings", "defaultcountry", "");
	ini.Get_String(UnknownA4, "`4dZZZZZZZZZZ", UnknownA4, "");
	ini.Get_String(UnknownA8, "Settings", "`4cZZZZZZZZZZ", "");
	int count = ini.Entry_Count("`4dZZZZZZZZZZ");
	int i;
	for (i = 0; i < count; i++) {
		StringClass country;
		char key[15];
		_snprintf(key, 15, "country%03d", i);
		ini.Get_String(country, "`4dZZZZZZZZZZ", key, "");
		UnknownAC.push_back(country);
	}
	int numprefixes = ini.Get_Int("`4ZZZZZZZ", "`4aZZZZZZZZZZZZZ", 0);
	Unknown88.clear();
	for (i = 0; i < numprefixes; i++) {
		StringClass prefix;
		char key[15];
		_snprintf(key, 15, "`4YZZZZZZ", i);
		ini.Get_String(prefix, "`4ZZZZZZZ", key, "");
		RegistrationCardPrefixStruct entry;
		entry.Prefix = prefix;
		_snprintf(key, 15, "card%02did", i);
		entry.Id = ini.Get_Int("`4ZZZZZZZ", key, 0);
		Unknown88.push_back(entry);
	}
}

static inline int Selected_Number(ComboboxInterface *box) { return((box->Selected < box->Items.size()) ? atoi(box->Items[box->Selected].c_str()) : 0); }	// device (D302): inline-layer, holds 0x5F9460 (no client address; used by 0x5FBD30 too; written out at the site, even through the client's Get_Selected(), 0x5F9460 loses: residue 63-121)  // NAME 2 builder [box 2]: what it returns: the selected item read as a number (the day and year combos); was Selected_Year
// @0x5F9460
void RegistrationInterface::Unknown_5F9460()
{
	int month = Unknown108[0x14].Combo->Get_Selected();	// NAME 2 builder: the month combo's selected index (0-based, DaysInMonth's)
	int day = Unknown108[0x15].Combo->Get_Selected();	// NAME 2 builder: the day combo's selected index
	int days = DaysInMonth[month];
	ComboboxInterface *years = Unknown108[0x16].Combo;  // NAME 2 builder [years 2]
	int year = Selected_Number(years);	// (NX6: with the month / day read through Get_Selected(), the extra item-count read that left the first two operator[]'s pair ctor out of line went)  // NAME 2 builder: the selected year (Selected_Number)
	if (month == 1 && Unknown_5F8EA0(2, 29, year)) {
		days = 29;
	}
	ComboboxInterface *days_box = Unknown108[0x15].Combo;  // NAME 2 builder [days_box 2]
	days_box->Clear_Items();
	char text[5];
	for (int i = 1; i <= days; i++) {
		_snprintf(text, sizeof(text), "`4j", i);
		days_box->Add_Item(text);
	}
	Unknown108[0x15].Combo->Select(day);
}

// @0x5F9700
void RegistrationInterface::Fill_Country_Combo()
{
	for (std::vector<StringClass>::iterator it = UnknownAC.begin(); it != UnknownAC.end(); it++) {
		Unknown108[0x19].Combo->Add_Item(*it);
	}
}

// @0x5F98C0
void RegistrationInterface::Fill_Year_Combo(int from, int to)
{
	for (int i = from; i <= to; i++) {
		char text[6];
		_snprintf(text, sizeof(text), "%d", i);
		Unknown108[0x16].Combo->Add_Item(text);
	}
}

// @0x5F9A90
void RegistrationInterface::Unknown_5F9A90()
{
	for (std::vector<RegistrationUnknown5A8Struct>::iterator it = Unknown5A8.begin(); it != Unknown5A8.end(); it++) {
		Unknown108[0x22].Combo->Add_Item((*it).Unknown04.c_str());
	}
}

// @0x5F9C90
void RegistrationInterface::Unknown_5F9C90()
{
	for (std::vector<RegistrationUnknown578Struct>::iterator it = Unknown578.begin(); it != Unknown578.end(); it++) {
		if (std::find((*it).PaymentTypes.begin(), (*it).PaymentTypes.end(), Unknown38C) != (*it).PaymentTypes.end()) {
			Unknown108[0x29].Combo->Add_Item((*it).Unknown24.c_str());
		}
	}
}








































































































































































































// @0x5F9EB0
void RegistrationInterface::Unknown_5F9EB0()
{
	for (std::vector<PaymentTypeEnum>::iterator it = Unknown598.begin(); it != Unknown598.end(); it++) {  // NAME 1 neutral
		const char *typetext = PaymentTypeNames[*it];
		((typetext) ? (void)0 : G_Assert_Report("`4kZZZZZZZZZZZZZZZZZZZZ", __FILE__, __LINE__));
		Unknown108[0x2A].Combo->Add_Item(typetext);
	}
}

// NOT EXACT: register (340 instructions each, no layout difference: the inlined vector operator= calls x.size() before size() in the client; eax/ecx/edx in the +0x2CC copy and the 'EB' compare)
// @0x5FA0B0
void RegistrationInterface::Unknown_5FA0B0()
{
	Unknown578 = Unknown1AC->Unknown_7D3570();
	Unknown598.clear();
	std::sort(Unknown578.begin(), Unknown578.end());
	std::vector<RegistrationUnknown578Struct>::iterator it = Unknown578.begin();
	Unknown1CD = false;
	while (it != Unknown578.end()) {
		bool found = false;
		if ((*it).Unknown10 == ProductTrial && (!Unknown1CF || Unknown11D)) {
			Unknown1CD = true;
			Unknown270 = *it;
			Unknown38C = 1;
			return;
		}
		if ((*it).Unknown10 == ProductEB) {
			for (std::vector<PaymentTypeEnum>::iterator type = (*it).PaymentTypes.begin(); type != (*it).PaymentTypes.end(); type++) {  // NAME 2 builder
				if (PaymentTypeNames[*type]) {
					if (std::find(Unknown598.begin(), Unknown598.end(), *type) == Unknown598.end()) {
						if (*type == 3) {
							Unknown2CC = *it;
						}
						Unknown598.push_back(*type);
					}
					found = true;
				}
			}
		}
		if (!found) {
			it = Unknown578.erase(it);
		} else {
			it++;
		}
	}
	if (Unknown598.size() != 0) {
		Unknown598.push_back(PAYMENT_CHECK);
	}
}

// @0x5FA5F0
void RegistrationInterface::Unknown_5FA5F0()
{
	Unknown588 = Unknown1AC->Unknown_7D3570();
	std::sort(Unknown588.begin(), Unknown588.end());
	Unknown328 = Unknown588[0];
}

// @0x5FA900 (0x5FAFF0 inlined at its three wait texts, the bytes of its body)
bool RegistrationInterface::Unknown_5FA900()
{
	Unknown1D0 = true;
	if (Unknown11B) {
		StatusIndex = 0xB;
		Unknown_5FAE90(this, 0);
		if (Unknown1AC->Apply_Pricing_Selection(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown328.Unknown00.c_str(), Unknown328.PaymentTypes[0],
				Strip_Dashes(Unknown238).c_str(), 0, 0, true, Unknown_BE8AD4)) {
			Unknown_5FAFF0("Registering GameTime...");


			UnknownBC->Get_Unknown198()->Stop_Tutorial();
			return true;
		}
	} else {
		StatusIndex = 8;
		if (!Unknown1D1 && !Unknown1D3) {
			if (Unknown1AC->Unknown_7D4E30(Unknown1D8.c_str(), Unknown1E8.c_str(), &Unknown3C4,
					Unknown1C9 ? Unknown208.c_str() : 0, true, 0, Unknown_BE8AD4)) {
				Unknown_5FAFF0("Creating EA Account...");


				UnknownBC->Get_Unknown198()->Start_Tutorial("REG21", false);
				return true;
			}
		} else {
			if (Unknown3C4.Country.length() == 0) {
				Unknown3C4.Country = "`4nZZZZZZZZZZZZZZZZZZZZ";
			}
			if (Unknown1AC->Unknown_7D5600(Unknown1D8.c_str(), Unknown1E8.c_str(), &Unknown3C4, false, Unknown_BE8AD4)) {
				Unknown_5FAFF0("`4mZZZZZZZZZZ");


				UnknownBC->Get_Unknown198()->Start_Tutorial("REG21", false);
				return true;
			}
		}
	}
	return false;
}

// @0x5FAC90
void RegistrationInterface::Unknown_5FAC90()
{
	{
		RegistryClass reg(RegistrationKey, true);
		reg.Set_Bool("`4qZZZZZZZZZZZZZ", true);
		reg.Set_Bool("Trial", Unknown1CD);
	}
	RegFlushKey(HKEY_LOCAL_MACHINE);
}

// @0x5FAD50
bool Unknown_5FAD50()
{
	RegistryClass reg(RegistrationKey, true);
	return reg.Get_Bool("`4qZZZZZZZZZZZZZ", false);
}

// @0x5FADE0
bool Unknown_5FADE0()
{
	RegistryClass reg(RegistrationKey, true);
	return reg.Get_Bool("Trial", false);
}

// @0x5FAE70
bool Unknown_5FAE70()
{
	return true;
}

// @0x5FAE90
void __cdecl Unknown_5FAE90(RegistrationInterface *self, const char *format, ...)
{
	char buffer[1024];
	if (format) {
		va_list args;
		va_start(args, format);
		vsprintf(buffer, format, args);
		va_end(args);
		FontManagerClass *fm = TheFontManager;
		RenderObjClass *font_id = self->DialogRenderObj.Peek();
		FontGroup *font = fm->Find(font_id);  // NAME 2 builder
		if (font) {
			font->Unknown_6D0A70("`4rZZZZZZZZZZZZZ", buffer);
		}
	} else {
		FontManagerClass *fm = TheFontManager;
		const char *text = StatusStrings[self->StatusIndex];
		FontGroup *font = fm->Find(self->DialogRenderObj.Peek());  // NAME 2 builder
		if (font) {
			font->Unknown_6D0A70("`4rZZZZZZZZZZZZZ", text);
		}
	}
}

// @0x5FAF60
void RegistrationInterface::Unknown_5FAF60(int arg)
{
	char buffer[1024];
	const char *str = Sub14C.Get_Status_Text(arg);
	_snprintf(buffer, 1024, "%s...", str);
	RenderObjClass *font_id = DialogRenderObj.Peek();
	FontGroup *font = TheFontManager->Find(font_id);  // NAME 2 builder
	if (font) {
		font->Unknown_6D0A70("`4sZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", buffer);
	}
}

// @0x5FAFF0
void RegistrationInterface::Unknown_5FAFF0(const char *text)
{
	Unknown_5F8DB0(0);
	Unknown_5F3770(0x16);
	Unknown_5FAE90(this, text);
}

// @0x5FB030
void RegistrationInterface::Unknown_5FB030()
{
	int width;
	int height;
	int bits;
	bool windowed;
	WW3D::Get_Device_Resolution(width, height, bits, windowed);
	RenderObjClass *label = DialogRenderObj->Get_Sub_Object_By_Name("`1ZZZZZZZZZZZZZZZZZZZZZ");
	Unknown_7CA2D0()->Open_Browser(4, label, NULL);
	UnknownC0->Mouse->Unknown_5153B0();
	label->Release_Ref();
}

// (the dead number.size() reads after the end() test and the erase spend the inline budget: append, _Freeze and erase(pos, 1) called out of line as the client's; D272)
// @0x5FB0C0
void RegistrationInterface::Unknown_5FB0C0()
{
	if (UnknownD4 != 0x11 && UnknownD4 != 0x14) {
		return;
	}
	TextGadgetClass *gadget = UnknownF8[0x2B].Gadget;
	bool changed = gadget->Dirty;
	gadget->Dirty = false;
	if (!changed) {
		return;
	}
	if (gadget->Active) {
		char *text = gadget->Get_String();  // NAME 2 builder
		std::string number;
		int count = 1;
		for (unsigned int i = 0; i < min(strlen(text), 19u); i++) {
			if (text[i] != '-') {
				number += text[i];
				if ((count & 3) == 0) {
					number += '-';
				}
				count++;
			}
		}
		delete text;
		if (number.length() != 0 && *(number.end() - 1) == '-') { number.size(); number.size();  // device (D302): dead-read x3 (two here, one on the next line), holds 0x5FB0C0
			number.erase(number.end() - 1); number.size();  // device (D302): dead-read, line 2556's third
		}
		gadget->Set_String(number.c_str(), false);
	}
	gadget->Dirty = true;
}

// @0x5FB330
std::string RegistrationInterface::Strip_Dashes(std::string str)  // NAME 5 thunk probable [str 1]
{
	std::string copy = str;
	for (std::string::iterator it = copy.begin(); it != copy.end(); ) {
		if (*it == '-') {
			it = copy.erase(it);
		} else {
			++it;
		}
	}
	return copy;
}

// @0x5FB540
std::string RegistrationInterface::Strip_Spaces(std::string str)
{
	std::string copy = str;
	for (std::string::iterator it = copy.begin(); it != copy.end(); ) {
		if (*it == ' ') {
			it = copy.erase(it);
		} else {
			++it;
		}
	}
	return copy;
}


















































































































































































































































































// @0x5FB750
bool RegistrationInterface::Unknown_5FB750(const char *test)
{
	if ((!test || *test == '\0') && (Fail_If_Report("`4uZZZZZZZZZZZZZZZZZZZZZZZZZZ", __FILE__, __LINE__), 1)) return false;
	for (;;) {
		if (*test == ',') {
			return true;
		}
		if (*test++ == '\0') {
			break;
		}
	}
	return false;
}

// @0x5FB7A0
void __cdecl Unknown_5FB7A0(RegistrationInterface *self, const char *format, ...)
{
	char buffer[1024];
	if (format) {
		va_list args;
		va_start(args, format);
		vsprintf(buffer, format, args);
		va_end(args);
		self->UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
	} else {
		_snprintf(buffer, 1024, "%s\n(%d)", self->Unknown390.Unknown14.c_str(), self->Unknown390.Unknown10);
		self->UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
	}
}

// @0x5FB890
void RegistrationInterface::Unknown_5FB890()
{
	char buffer[1024];
	if (Unknown390.Unknown10 != -1) {
		_snprintf(buffer, 1024, "%s\n(%d)", RegistrationServerError, Unknown390.Unknown10);
	} else {
		_snprintf(buffer, 1024, "%s", RegistrationServerError);
	}
	UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
}

// @0x5FB950
void RegistrationInterface::Unknown_5F00E0()
{
	if (UnknownD4 == 0x16) {
		Unknown_5FAF60(Sub14C.Slot11());
	}
}


// 0x5F8560 inlined as the client (its nested map begin 0x606960, operator++(int) 0x604DF0, copy 0x60A060 and _Destroy 0x605950 out of line)
// @0x5FB9F0
void RegistrationInterface::On_Error()
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop
	Unknown390 = Unknown1AC->Unknown_7D1AC0();
	if (Unknown390.Unknown10 == -1) {
		Unknown_5FB890();
	} else {
		UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, Unknown390.Unknown14.c_str(), 0x140, 0, 0);
	}

}









































// NOT EXACT: inline-budget (behaviour the client's, FB3 2026-12-12; 0x5F33E0 button->second + nested if, 0x5F8560 unbraced if + prev local, 0x5F89F0 unbraced !empty() cut 0x5FBD30 res 318 -> 45, raw 594 -> 45, score 0.99, d=0+0 and remove the surplus char_traits<char>::copy thunk;
// all 79 back-out, map::insert, payment operator= (0x5FEA70), and late Get_Unknown34 calls match client's inlining; 0x600000 res 353 -> 289;
// cg-reg 2026-12-12: case 10's flag before age (was this_year) as the client's schedule (r182 gone, res 45 -> 39); 3 regions left: r104 @0x5FC927 (case 3 back-out cross-jump: the client keeps case 3's erase + 5F3770, ours jumps into case 4's: callgraph's two rows), r343/r344 @0x5FE85E/@0x5FE9AD (case 0xD arms 5-8 call Get_Unknown34 instead of inlining))
// @0x5FBD30
void RegistrationInterface::Unknown_5FBD30()
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop


	char *password;
	char *retype;
	switch (UnknownD4) {
		case 0x17:
			Unknown_5F3770(0);
			break;
		case 0:
		{
			int selected = Unknown_5F33E0(1);






			Unknown268 = selected;
			Unknown1D1 = false;
			Unknown1CF = false;
			Unknown1CD = false;
			Unknown1CB = false;
			Unknown1CC = false;
			Unknown1CA = false;
			Unknown1CE = false;
			switch (Unknown268) {
				case 1:
					Unknown1C8 = false;
					Unknown_5F3770(1);
					break;
				case 2:
					Unknown1C8 = true;
					Unknown_5F3770(2);
					break;
				case 5:
					Unknown1C8 = true;
					Unknown_5F3770(6);
					break;
			}
			break;
		}
		case 6:
		{
			int selected = Unknown_5F33E0(1);






			Unknown26C = selected;
			switch (Unknown26C) {
				case 8: Unknown_5F87D0(); Unknown_5F3770(7); break;
				case 9: Unknown_5F87D0(); Unknown_5F3770(8); break;
			}



			break;
		}
		case 7:
		{
			char *email = UnknownF8[0x13].Gadget->Get_String();  // NAME 2 builder
			Unknown258 = email;
			delete email;
			if (!Unknown_5F8F60(Unknown258.c_str())) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5NZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				break;
			}
			StatusIndex = 0xD;
			Unknown_5FAFF0("`5MZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");


			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Send_Screenname(Unknown258.c_str(), Unknown_BE8AD4)) {
				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();





			return;
		}
		case 8:
		{
			char *username = UnknownF8[10].Gadget->Get_String();  // NAME 2 builder
			Unknown248 = username;
			delete username;
			Unknown248 = Strip_Spaces(Unknown248);
			if (Unknown248.size() < 4) {
				Unknown_5FB7A0(this, "`5LZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 4);
				return;
			}
			StatusIndex = 0xE;
			Unknown_5FAFF0("Requesting Member Password...");


			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Send_Password(Unknown248.c_str(), Unknown_BE8AD4)) {
				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();




			return;
		}
		case 1:
		{
			char *username = UnknownF8[10].Gadget->Get_String();  // NAME 2 builder
			char *password = UnknownF8[0xB].Gadget->Get_String();  // NAME 2 builder
			Unknown1D8 = username;
			Unknown1E8 = password;
			delete username;
			delete password;
			Unknown1D8 = Strip_Spaces(Unknown1D8);
			if (Unknown1D8.size() < 4 || Unknown1E8.size() < 4) {
				goto bad_login;
			}
			if (Unknown_5FB750(Unknown1E8.c_str())) {
				Unknown11A = true;
				UnknownBC->Get_Unknown34()->Unknown_588A70("YES_NO", 0, "`5JZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				return;
			}
			Unknown_5F87D0();
			Unknown1CF = false;
			Unknown1CD = false;
			Unknown1CB = false;
			Unknown1D5 = false;
			Unknown1CC = false;
			StatusIndex = 1;
			Unknown_5FAFF0("`5KZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");


			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Unknown_7D47F0(Unknown1D8.c_str(), Unknown1E8.c_str(), NULL, Unknown_BE8AD4)) {
				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();








			return;
		}
		case 3:
		{
			char *username = UnknownF8[10].Gadget->Get_String();  // NAME 2 builder
			char *password = UnknownF8[0xB].Gadget->Get_String();  // NAME 2 builder
			char *retype = UnknownF8[0xC].Gadget->Get_String();  // NAME 2 builder
			Unknown1D8 = username;
			Unknown1E8 = password;
			Unknown1F8 = retype;
			delete username;
			delete password;
			delete retype;
			Unknown1D8 = Strip_Spaces(Unknown1D8);
			if (Unknown1D8.size() < 4 || Unknown1E8.size() < 4) {
				goto bad_login;
			}
			if (Unknown1E8 != Unknown1F8) {
				Unknown_5FB7A0(this, "`5IZZZZZZZZZZZZZZZZZZZZZZZZZZ");
				return;
			}
			Unknown_5F87D0();
			if (!Unknown1D0) {
				goto next_page;
			}
			if (Unknown_5FA900()) {
				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();








			return;
		}
		case 4:
		{
			char *username = UnknownF8[10].Gadget->Get_String();  // NAME 2 builder
			char *password = UnknownF8[0xB].Gadget->Get_String();  // NAME 2 builder
			Unknown1D8 = username;
			Unknown208 = password;
			delete username;
			delete password;
			Unknown1D8 = Strip_Spaces(Unknown1D8);
			if (Unknown1D8.size() < 4 || Unknown208.size() < 4) {
				goto bad_login;
			}
			StatusIndex = 0xC;
			if (Unknown1AC->Auth_AOL_Screen_Name(Unknown1D8.c_str(), Unknown208.c_str(), Unknown_BE8AD4)) {
				Unknown_5F87D0();
				Unknown_5FAFF0("Validating AOL Login Information...");


				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();








			return;
		}
		case 5:
			password = UnknownF8[0xB].Gadget->Get_String();
			retype = UnknownF8[0xC].Gadget->Get_String();
			Unknown1E8 = password;
			Unknown1F8 = retype;
			delete password;
			delete retype;
			if (Unknown1D8.size() < 4 || Unknown1E8.size() < 4) {
				goto bad_login;
			}
			if (Unknown1E8 != Unknown1F8) {
				Unknown_5FB7A0(this, "`5IZZZZZZZZZZZZZZZZZZZZZZZZZZ");
				return;
			}
			Unknown1D1 = false;
next_page:
			Unknown_5F3770(10);
			return;
bad_login:
			Unknown_5FB7A0(this, "`5HZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 4, 4);
			break;
		case 2:
		{
			Unknown_5F87D0();
			if (Unknown_5F33E0(1) == 1) {
				Unknown1C9 = true;
				Unknown_5F3770(4);
				return;
			}




			Unknown1C9 = false;
			Unknown_5F3770(3);
			break;
		}
		case 9:
		{
			Unknown1C9 = false;
			int selected = Unknown_5F33E0(1);
			if (selected == 0x12) {
				Unknown_5F87D0();
				Unknown_5F3770(3);
				return;
			}






			Unknown1D8 = Unknown3C4.Unknown00[selected - 0xD];
			Unknown1D8 = Strip_Spaces(Unknown1D8);
			if (Unknown_5FA900()) {
				return;
			}
			Unknown_5FB890();





			Unknown_5F8560();








			break;
		}
		case 10:
		{
			char *email = UnknownF8[0x13].Gadget->Get_String();  // NAME 2 builder
			int month = Unknown108[0x14].Combo->Get_Selected() + 1;
			int day = Selected_Number(Unknown108[0x15].Combo);	// NAME 2 builder: the day combo's number

			int year = Selected_Number(Unknown108[0x16].Combo);	// NAME 2 builder: the year combo's number

			int selected = Unknown_5F33E0(1);






			int flag = (selected == 0x18);
			int age = (Unknown124.tm_year - year) + 1900;  // NAME 2 builder: the years from the birth year to the clock's; was this_year
			std::string country(Unknown108[0x19].Combo->Get_Selected_Text());
			if (age == 0 || !Unknown_5F8EA0(month, day, year)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5DZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (country.size() == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please select a country.", 0x140, 0, 0);
			} else if (!Unknown_5F8F60(email)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5NZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else {
				Unknown3C4.BirthDay = day;
				Unknown3C4.BirthMonth = month;
				Unknown3C4.BirthYear = year;
				Unknown3C4.Country = country.substr(0, 2);
				Unknown3C4.Email = email;
				Unknown3C4.Gender = flag;
				Unknown_5F87D0();
				if (!Unknown1D0) {
					if (Unknown_603A60(month, day, year, 0x12)) {
						Unknown_5F3770(0xF);
					} else if (Unknown_603A60(month, day, year, 0xD)) {
						Unknown_5F3770(0x10);
					} else {
						Unknown119 = true;
						UnknownBC->Get_Unknown198()->Stop_Tutorial();
						if (!TutorialManagerClass::Get_Instance()->Is_Completed("`5FZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ")) {
							UnknownBC->Get_Unknown198()->Start_Tutorial("`5FZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", false);
							TutorialManagerClass::Get_Instance()->Set_Completed("`5FZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
						}
						UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5EZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					}
				} else if (!Unknown_5FA900()) {
					Unknown_5FB890();





					Unknown_5F8560();








				}
			}
			delete email;
			break;
		}
		case 0xF:
		{
			int selected = Unknown_5F33E0(1);







			Unknown3C4.EaEmailFlag = selected == 1;
			selected = Unknown_5F33E0(2);






			Unknown3C4.ThirdPartyShareFlag = selected == 3;
			Unknown_5F87D0();
			Unknown_5F3770(0x11);
			break;
		}
		case 0xC:
		{
			char *first_name = UnknownF8[0x1A].Gadget->Get_String();  // NAME 2 builder
			char *last_name = UnknownF8[0x1B].Gadget->Get_String();  // NAME 2 builder
			char *address = UnknownF8[0x1C].Gadget->Get_String();  // NAME 2 builder
			char *address2 = UnknownF8[0x1D].Gadget->Get_String();  // NAME 2 builder
			char *city = UnknownF8[0x1E].Gadget->Get_String();  // NAME 2 builder
			char *state = UnknownF8[0x1F].Gadget->Get_String();  // NAME 2 builder
			char *zip = UnknownF8[0x20].Gadget->Get_String();  // NAME 2 builder
			char *phone = UnknownF8[0x21].Gadget->Get_String();  // NAME 2 builder
			char *number = UnknownF8[0x23].Gadget->Get_String();  // NAME 2 builder
			int month = Unknown108[0x14].Combo->Get_Selected() + 1;
			int year = Selected_Number(Unknown108[0x16].Combo);	// NAME 2 builder: the year combo's number

			std::string country(Unknown108[0x19].Combo->Get_Selected_Text());
			int type = Unknown5A8[Unknown108[0x22].Combo->Get_Selected()].Unknown00;
			if (strlen(first_name) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5CZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(last_name) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5BZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(address) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5AZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(city) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid City name.", 0x140, 0, 0);
			} else if (strlen(state) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`58ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(zip) < 3 && country.substr(0, 2) == "`4nZZZZZZZZZZZZZZZZZZZZ") {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Zip Code.", 0x140, 0, 0);
			} else if (strlen(phone) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`56ZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (!Unknown_603820(number)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`55ZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (year < Unknown124.tm_year + 1900 || (month <= Unknown124.tm_mon && year == Unknown124.tm_year + 1900)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Expiry Date.", 0x140, 0, 0);
			} else {
				Unknown478.Unknown04 = first_name;
				Unknown478.Unknown14 = last_name;
				Unknown478.Unknown24 = address;
				Unknown478.Unknown34 = address2;
				Unknown478.Unknown44 = city;
				Unknown478.Unknown54 = state;
				Unknown478.PostalCode = zip;
				Unknown478.Phone = phone;
				Unknown478.UnknownA8 = number;
				Unknown478.ExpireMonth = month;
				Unknown478.ExpireYear = year;
				Unknown478.Country = country.substr(0, 2);
				Unknown478.Unknown94.Unknown00 = type;
				Unknown_5F87D0();
				if (!Unknown1D0) {
					Unknown_5F3770(0x12);
				} else if (!Unknown_5FA900()) {
					Unknown_5FB890();





					Unknown_5F8560();








				}
			}
			delete first_name;
			delete last_name;
			delete address;
			delete address2;
			delete city;
			delete state;
			delete zip;
			delete phone;
			delete number;
			break;
		}
		case 0xD:
		{
			char *first_name = UnknownF8[0x1A].Gadget->Get_String();  // NAME 2 builder
			char *last_name = UnknownF8[0x1B].Gadget->Get_String();  // NAME 2 builder
			char *address = UnknownF8[0x1C].Gadget->Get_String();  // NAME 2 builder
			char *address2 = UnknownF8[0x1D].Gadget->Get_String();  // NAME 2 builder
			char *city = UnknownF8[0x1E].Gadget->Get_String();  // NAME 2 builder
			char *province = UnknownF8[0x1F].Gadget->Get_String();  // NAME 2 builder
			char *zip = UnknownF8[0x20].Gadget->Get_String();  // NAME 2 builder
			char *phone = UnknownF8[0x21].Gadget->Get_String();  // NAME 2 builder
			char *number = UnknownF8[0x23].Gadget->Get_String();  // NAME 2 builder
			char *issuer = UnknownF8[0x24].Gadget->Get_String();  // NAME 2 builder
			int start_month = 0;
			int start_year = 0;
			if (UnknownF8[0x25].Gadget->Get_String() != "") {
				start_month = atoi(UnknownF8[0x25].Gadget->Get_String());
			}
			if (UnknownF8[0x26].Gadget->Get_String() != "") {
				start_year = atoi(UnknownF8[0x26].Gadget->Get_String());
			}
			int month = Unknown108[0x14].Combo->Get_Selected() + 1;
			int year = Selected_Number(Unknown108[0x16].Combo);	// NAME 2 builder: the year combo's number

			std::string country(Unknown108[0x19].Combo->Get_Selected_Text());
			int type = Unknown5A8[Unknown108[0x22].Combo->Get_Selected()].Unknown00;
			if (strlen(first_name) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5CZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(last_name) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5BZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(address) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5AZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(city) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid City name.", 0x140, 0, 0);
			} else if (strlen(province) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`53ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (strlen(phone) == 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`56ZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (!Unknown_603820(number)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`55ZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if ((start_month < 1 || start_month > 12) && start_month != 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`52ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if ((start_year > 2020 || start_year < 1900) && start_year != 0) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`51ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			} else if (year < Unknown124.tm_year + 1900 || (month <= Unknown124.tm_mon && year == Unknown124.tm_year + 1900)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Expiry Date.", 0x140, 0, 0);
			} else {
				Unknown478.Unknown04 = first_name;
				Unknown478.Unknown14 = last_name;
				Unknown478.Unknown24 = address;
				Unknown478.Unknown34 = address2;
				Unknown478.Unknown44 = city;
				Unknown478.Unknown54 = province;
				Unknown478.PostalCode = zip;
				Unknown478.Phone = phone;
				Unknown478.UnknownA8 = number;
				Unknown478.ExpireMonth = month;
				Unknown478.ExpireYear = year;
				Unknown478.Country = country.substr(0, 2);
				Unknown478.Unknown94.Unknown00 = type;
				Unknown478.Issuer = issuer;
				Unknown478.StartMonth = UnknownF8[0x25].Gadget->Get_String();
				Unknown478.StartYear = UnknownF8[0x26].Gadget->Get_String();
				Unknown_5F87D0();
				if (!Unknown1D0) {
					Unknown_5F3770(0x12);
				} else if (!Unknown_5FA900()) {
					Unknown_5FB890();
					Unknown_5F8560();
				}
			}
			delete first_name;
			delete last_name;
			delete address;
			delete address2;
			delete city;
			delete province;
			delete zip;
			delete phone;
			delete number;
			delete issuer;
			break;
		}
		case 0x11:
		{
			char *code = UnknownF8[0x2B].Gadget->Get_String();  // NAME 2 builder
			Unknown228 = code;
			delete code;
			if (Unknown228.size() != 0xE && Unknown228.size() != 0x13) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Registration Code.", 0x140, 0, 0);
				return;
			}
			if (!Unknown1D0) {
				StatusIndex = 5;
				if (Unknown3C4.Country.empty()) {
					Unknown3C4.Country = "`4nZZZZZZZZZZZZZZZZZZZZ";
				}
				if (Unknown1AC->Get_Pricing_Selections_By_Code(Strip_Dashes(Unknown228.c_str()).c_str(), Unknown3C4.Country.c_str(), Unknown_BE8AD4)) {
					Unknown_5F87D0();
					Unknown_5FAFF0("Retrieving Pricing Options...");
					return;
				}
				Unknown_5FB890(); Unknown_5F8560(); return;
			}
			Unknown_5F87D0();
			if (Unknown_5FA900()) { return; } Unknown_5FB890(); Unknown_5F8560(); return;
		}
		case 0x14:
		{
			char *code = UnknownF8[0x2B].Gadget->Get_String();  // NAME 2 builder
			Unknown238 = code;
			delete code;
			if (Unknown238.size() != 0x13) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`4zZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				return;
			}
			if (!Unknown1D0) {
				StatusIndex = 7;
				if (Unknown3C4.Country.empty()) {
					Unknown3C4.Country = "`4nZZZZZZZZZZZZZZZZZZZZ";
				}
				if (Unknown1AC->Get_Pricing_Selections_By_Code(Strip_Dashes(Unknown238.c_str()).c_str(), Unknown3C4.Country.c_str(), Unknown_BE8AD4)) {
					Unknown_5F87D0();
					Unknown_5FAFF0("`4yZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
					return;
				}
				Unknown_5FB890(); Unknown_5F8560(); return;
			}
			Unknown_5F87D0();
			if (!Unknown1D1) {
				if (Unknown_5FA900()) { return; } Unknown_5FB890(); Unknown_5F8560(); return;
			}
			Unknown_5F3770(0x12);
			return;
		}
		case 0x12:

			if (Unknown_5FA900()) {
				return;
			}

			Unknown_5FB890();
			Unknown_5F8560();
			return;
		case 0xB:
		{
			Unknown388 = Unknown108[0x2A].Combo->Get_Selected();
			Unknown38C = Unknown598[Unknown388];
			switch (Unknown38C) {
				case 2:
					Unknown_5F87D0();
					Unknown_5F3770(0xE);
					break;
				case 3:
					Unknown270 = Unknown2CC;
					Unknown_5F87D0();
					Unknown_5F3770(0x14);
					break;
				case 5:
					UnknownBC->Get_Unknown198()->Stop_Tutorial();
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("`4xZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ")) {
						UnknownBC->Get_Unknown198()->Start_Tutorial("`4xZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("`4xZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
					}
					char message[1024]; _snprintf(message, 1024, "`4wZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", UnknownA8);
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, message, 0x140, 0, 0);
					break;
				default:
					G_ASSERT(0);
					break;
			}
			break;
		}
		case 0xE:
			Unknown384 = Unknown108[0x29].Combo->Get_Selected();
			Unknown270 = Unknown578[Unknown384];
			Unknown_5F87D0();
			Unknown_603B20();
			break;
		case 0x10:
		{
			char *email = UnknownF8[0x13].Gadget->Get_String();  // NAME 2 builder
			if (!Unknown_5F8F60(email)) {
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5NZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				delete email;
			} else {
				Unknown3C4.ParentalEmail = email;
				Unknown_5F87D0();
				if (Unknown38C == 3 || Unknown1CD) {
					Unknown_5F3770(0x12);
					delete email;
				} else {
					Unknown_603B20();
					delete email;
				}
			}
			break;
		}
		case 0x13:
			Enable_Buttons(false);
			Unknown_5F2A80(false, NULL);
			Flags.UnknownCA = true;
			Flags.UnknownC7 = true;
			UnknownBC->Get_Unknown198()->Stop_Tutorial();
			UnknownBC->Unknown_67A8D0(true);
			break;
	}
}



// NOT EXACT: inline-budget (behaviour the client's, FN 2026-12-04; explain.py's relocation row is ~basic_string through its thunk 0x4134FD; the server boxes through 0x5FB890 and the back-outs through 0x5F8560 as the client inlines them, one per
// branch; its cases in jump table 0x602AE4's layout order, case 3's !+0x1CE branch first, case 1's !Unknown11B and cases 8/9 !Apply_Pricing_Selection forms, the US picks through 0x603B20;
// case 4's 7D8D60 request after the case's last return (goto); frame 0xB18; C5, D302: the eleven dead reads (top, case 0x10) removed, 167 with them; the last case (0x10) ends in break: one more back-out copy kept apart as the client's 0x600305 (F6); case 0xD's first two reply boxes through the member Unknown34 (cg-reg: res 289 -> 241, back-out sites 28/28, callgraph rows 12 -> 8); left: the back-outs' inline / call choices (0x5F89F0 / 0x5F86F0) and cross-jumps; masked residue 241)
// @0x600000
void RegistrationInterface::On_Complete()
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop

	Unknown390 = Unknown1AC->Unknown_7D1AC0();
	if (Unknown390.Unknown10 == 99) {
		Unknown_5FB890();
		Unknown_5F8560();
		return;
	}
	switch (StatusIndex) {
		case 0xD:
			switch (Unknown390.Unknown10) {
				case 0:
					Unknown_5F3770(0x18);
					Unknown119 = true;
					UnknownBC->Unknown34->Unknown_588A70("OK", 0, "`5eZZZ", 0x140, 0, 0);
					return;
				case 0x6B:
					UnknownBC->Unknown34->Unknown_588A70("OK", 0, "`5fZZZ", 0x140, 0, 0);
					Unknown_5F8560();
					return;
				case 0x6C:
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5g", 0x140, 0, 0);
					Unknown_5F8560();
					return;
				default:
					Unknown_5FB890();
					Unknown_5F8560();
					return;
			}
		case 0xE:
			switch (Unknown390.Unknown10) {
				case 0:
					Unknown_5F3770(0x18);
					Unknown119 = true;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5dZZZ", 0x140, 0, 0);
					return;
				case 0x67:
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, that Member Name was not found.  Please double-check the Member Name you entered.", 0x140, 0, 0);
					Unknown_5F8560();
					return;
				case 0x6A:
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5fZZZ", 0x140, 0, 0);
					Unknown_5F8560();
					return;
				case 0x6D:
					Unknown_5FB890();
					Unknown_5F8560();
					return;
				default:
					Unknown_5FB890();
					Unknown_5F8560();
					return;
			}
		case 1:
			if (Unknown390.Unknown10 == 0) {
				Unknown3C4 = Unknown1AC->Unknown_7D21C0();
				Unknown1D1 = true;
				if (!Unknown11B) {
					StatusIndex = 2;
					Unknown_5FAE90(this, NULL);
					if (!Unknown1AC->Login(Unknown1D8.c_str(), Unknown1E8.c_str(), RegistrationGameId, Unknown_BE8AD4)) {
						Unknown_5FB890();
						Unknown_5F8560();
					}
				} else {
					Unknown_5F3770(0x14);
				}

				return;
			}
			Unknown1D1 = false;
			UnknownBC->Get_Unknown198()->Start_Tutorial("`5bZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", false);
			UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5aZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 2:
			if (Unknown390.Unknown10 == 0) {
				Unknown1CF = true;
				Unknown1D5 = true;
				Unknown1CB = false;
				Unknown1CC = true;
			}
			StatusIndex = 4;
			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Unknown_7DA760(Unknown1D8.c_str(), Unknown1E8.c_str(), NULL, NULL, Unknown_BE8AD4)) {
				return;
			}
			Unknown_5FB890();
			Unknown_5F8560();
			return;
		case 3:
			if (Unknown390.Unknown10 == 0) {
				Unknown478 = Unknown1AC->Unknown_7D28B0();
				Unknown478.UnknownA8 = "";
				Unknown478.Unknown94.Unknown00 = 0;
				Unknown478.ExpireYear = 0;
				Unknown1D2 = true;
			}
			if (!Unknown1CE) {
				if (Unknown1CD && !Unknown11D && Unknown1CF) {
					Unknown_5F3770(0x13);
				} else {
					Unknown_5F3770(0x11);
				}
			} else if (Unknown1CF) {
				Unknown_5F3770(0x13);
			} else {
				Unknown_603B20();
			}
			return;
		case 4:
			if (Unknown390.Unknown10 == 0) {
				Unknown1D5 = false;
				Unknown1CB = false;
				Unknown1CC = false;
				Unknown1CE = false;
				Unknown1CD = false;
				Unknown568 = Unknown1AC->Unknown_7D3CC0();
				for (std::vector<RegistrationUnknown568Struct>::iterator info = Unknown568.begin(); info != Unknown568.end(); info++) {
					if ((*info).Bundle.BundleId == ProductTrial && !Unknown11D && !Unknown1CE) {
						Unknown1CD = true;
					}
					if ((*info).Bundle.BundleId == ProductEB) {
						Unknown1CE = true;
						Unknown1CD = false;
						if ((*info).EntitlementStatus == 1) {
							if ((*info).EntitlementStatusReason == 0x14 || (*info).EntitlementStatusReason == 1) {
								goto request_7D8D60;   // the request is written after the loop (case 4's end): its back-out then sees the loops' inline mass and inlines 0x5F89F0 as the client's 0x6011C1 (in the loop it is the last back-out to inline it); VC6 lays the block out here either way
							}
							Unknown1CB = true;
							break;
						}
						if ((*info).Bundle.BundleStatus != 0) {
							Unknown1CB = false;
							break;
						}
						for (std::vector<SubsGameFeatureStruct>::iterator feature = (*info).GameFeatures.begin(); feature != (*info).GameFeatures.end(); feature++) {
							if ((*feature).GameFeatureId == atoi(RegistrationGameId)) {
								Unknown1D5 = true;
							}
						}
						for (std::vector<SubsCouponStruct>::iterator coupon = (*info).Coupons.begin(); coupon != (*info).Coupons.end(); coupon++) {
							if ((*coupon).Status == 1) {
								Unknown1CC = true;
								break;
							}
						}
					}
					if ((*info).Bundle.BundleId == ProductBeta) {
						Unknown1CA = true;
					}
				}
				if (Unknown1CB) {
					Unknown_5FB7A0(this, "`5ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", (const char *)UnknownA8);
					Unknown_5F8560();
					return;
				}
			}
			StatusIndex = 3;
			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Unknown_7D5CE0(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown_BE8AD4)) {
				return;
			}
			Unknown_5FB890();
			Unknown_5F8560();
			return;
request_7D8D60:
			StatusIndex = 0xF;
			Unknown11E = true;
			Unknown_5FAE90(this, NULL);
			if (Unknown1AC->Get_Pricing_Selections_By_Bundle(Unknown1D8.c_str(), Unknown1E8.c_str(), ProductEB, Unknown_BE8AD4)) { return; }
			Unknown_5FB890();
			Unknown_5F8560();
			return;
		case 5:
			if (Unknown390.Unknown10 == 0) {
				Unknown_5FA0B0();
				if (Unknown598.size() == 0) {
					if (!Unknown1CD) {
						UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5YZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
						Unknown_5F8560();
						return;
					}
				} else if (!Unknown1CD) {
					StatusIndex = 6;
					Unknown_5FAE90(this, NULL);
					if (Unknown1AC->Unknown_7DB850(Unknown1C8 ? NULL : Unknown1D8.c_str(), Unknown1C8 ? NULL : Unknown1E8.c_str(), Unknown3C4.Country.c_str(), Unknown_BE8AD4)) {
						return;
					}
					Unknown_5FB890();
					Unknown_5F8560();
					return;
				}
				if (Unknown1D1) {
					Unknown_5F3770(0x12);
					return;
				}
				if (Unknown_5FA900()) {
					return;
				}
				Unknown_5FB890();
				Unknown_5F8560();   // the client calls 0x5F89F0 at this back-out (0x60158F); ours does too with the top reads (no reads here: 0-3 swept)
				return;
			}
			UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5YZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 6:
			if (Unknown390.Unknown10 == 0) {
				Unknown5A8 = Unknown1AC->Unknown_7D4530();
				if (!Unknown1CD) {
					Unknown_5F3770(0xB);
				} else if (!Unknown1D1) {
					Unknown_5F3770(0xA);
				} else {
					Unknown_603B20();
				}
				return;
			}
			UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5YZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 7:
			if (Unknown390.Unknown10 == 0) {
				Unknown_5FA5F0();
				if (Unknown328.Unknown10 == ProductEB && (Unknown328.Unknown20 == 3 || Unknown328.Unknown20 == 4)) {
					if (Unknown11E) {
						Unknown11B = true;
					}
					if (Unknown1D1 || Unknown11B) {
						Unknown_5F3770(0x12);
						return;
					}
					if (Unknown_5FA900()) {
						return;
					}
					Unknown_5FB890();
					Unknown_5F8560();
					return;
				}
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5YZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
				Unknown_5F8560();
				return;
			}
			UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5YZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 0xC:
			if (Unknown390.Unknown10 == 0) {
				Unknown_5F3770(5);
				return;
			}
			UnknownBC->Get_Unknown198()->Stop_Tutorial();
			UnknownBC->Get_Unknown198()->Start_Tutorial("`5bZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", false);
			UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5XZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 8:
			switch (Unknown390.Unknown10) {
			case 0:
				Unknown1D3 = true;
				if (Unknown38C == 3) {
					StatusIndex = 0xA;
					Unknown_5FAE90(this, NULL);
					if (!Unknown1AC->Apply_Pricing_Selection(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown270.Unknown00.c_str(), Unknown38C,
						Strip_Dashes(Unknown228).c_str(), Unknown328.Unknown00.c_str(), Strip_Dashes(Unknown238).c_str(), true, Unknown_BE8AD4)) {
						Unknown_5FB890();
						Unknown_603B20();
					}

					return;
				}
				if (Unknown3C4.Country.size() == 0) {
					Unknown3C4.Country = Unknown478.Country;
				}
				if (!Unknown1CD) {
					StatusIndex = 9;
					Unknown_5FAE90(this, NULL);
					if (Unknown1AC->Update_Billing_Info(Unknown1D8.c_str(), Unknown1E8.c_str(), &Unknown478, false, Unknown_BE8AD4)) {
						return;
					}
					Unknown_5FB890();
					Unknown_5F8560();
					return;
				}
				Unknown1D4 = true;
				StatusIndex = 0xA;
				Unknown_5FAE90(this, NULL);
				if (!Unknown1AC->Apply_Pricing_Selection(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown270.Unknown00.c_str(), Unknown38C,
					Strip_Dashes(Unknown228).c_str(), NULL, NULL, true, Unknown_BE8AD4)) {
					Unknown_5FB890();
					Unknown_5F8560();
				}

				return;
			case 0x65: {
				Unknown1D3 = false;
				RegistrationUnknown3C4Struct info = Unknown1AC->Unknown_7D21C0();
				Unknown3C4.Unknown00[0] = info.Unknown00[0];
				Unknown3C4.Unknown00[1] = info.Unknown00[1];
				Unknown3C4.Unknown00[2] = info.Unknown00[2];
				Unknown3C4.Unknown00[3] = info.Unknown00[3];
				Unknown3C4.Unknown00[4] = info.Unknown00[4];
				Unknown_5F3770(9);
				return;
			}
			default:
				UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, Unknown390.Unknown14.c_str(), 0x140, 0, 0);
				Unknown_5F8560();
				return;
			}
		case 9:
			switch (Unknown390.Unknown10) {
				case 0:
					if (Unknown1D5) {
						Unknown_5F3770(0x13);
						return;
					}
					Unknown1D4 = true;
					StatusIndex = 0xA;
					Unknown_5FAE90(this, NULL);
					if (!Unknown1AC->Apply_Pricing_Selection(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown270.Unknown00.c_str(), Unknown38C,
						Strip_Dashes(Unknown228).c_str(), NULL, NULL, true, Unknown_BE8AD4)) {
						Unknown_5FB890();
						Unknown_603B20();
					}

					return;
				case 10:
					Unknown1D4 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5WZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					break;
				case 0x73:
					Unknown1D4 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "Credit Card number was invalid.\nPlease check the number and try again.", 0x140, 0, 0);
					break;
				case 0x133:
					Unknown1D4 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5UZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					break;
				default:
					Unknown1D4 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, Unknown390.Unknown14.c_str(), 0x140, 0, 0);
					break;
			}
			Unknown_603B20();
			return;
		case 10:
			switch (Unknown390.Unknown10) {
				case 0:
					Unknown1D5 = true;
					Unknown_5F3770(0x13);
					break;
				case 0xCA:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "That Registration code is invalid.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Unknown_5F3770(0x11);
					break;
				case 0x135:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "That Registration code is already in use.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Unknown_5F3770(0x11);
					break;
				default:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, Unknown390.Unknown14.c_str(), 0x140, 0, 0);
					if (Unknown11E) {
						Unknown_5F3770(0xB);
					} else {
						Unknown_5F3770(0x11);
					}
					break;
			}
			return;
		case 0xB:
			switch (Unknown390.Unknown10) {
				case 0:
					Unknown1D5 = true;
					Unknown_5F3770(0x13);
					break;
				case 0xCA:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5RZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					Unknown_5F3770(0x14);
					break;
				case 0x135:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5QZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					Unknown_5F3770(0x14);
					break;
				case 0x13E:
					Unknown1D5 = false;
					UnknownBC->Get_Unknown34()->Unknown_588A70("OK", 0, "`5PZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
					Unknown_5F8560();
					break;
				default:
					Unknown1D5 = false;
					UnknownBC->Unknown34->Unknown_588A70("OK", 0, Unknown390.Unknown14.c_str(), 0x140, 0, 0);
					Unknown_5F3770(0x14);
					break;
			}
			return;
		case 0xF:
			if (Unknown390.Unknown10 == 0) {
				Unknown_5FA0B0();
				Unknown_5FAE90(this, NULL);
				StatusIndex = 0x10;
				if (Unknown1AC->Unknown_7DB850(Unknown1D8.c_str(), Unknown1E8.c_str(), Unknown3C4.Country.c_str(), Unknown_BE8AD4)) {
					return;
				}
				Unknown_5FB890();
				Unknown_5F8560();
				return;
			}
			UnknownBC->Unknown34->Unknown_588A70("OK", 0, "`5OZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			return;
		case 0x10:
			if (Unknown390.Unknown10 == 0) {
				Unknown5A8 = Unknown1AC->Unknown_7D4530();
				Unknown_5F3770(0xB);
				return;
			}
			UnknownBC->Unknown34->Unknown_588A70("OK", 0, "`5OZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ", 0x140, 0, 0);
			Unknown_5F8560();
			break;
	}
}




















































































































































































































// @0x603820
bool RegistrationInterface::Unknown_603820(const char *number)
{
	std::string text(number);
	if (text.size() > 0x10 || text.size() < 0xF) {
		return(false);
	}
	std::string::reverse_iterator it = text.rbegin();
	int sum = 0;
	for (int i = 0; i < (int)text.size(); ++i, ++it) {
		int digit = *it - '0';
		if (i % 2 == 0) {
			sum += digit;
		} else {
			sum += CardDoubled[digit];
		}
	}
	return(sum % 10 == 0);
}

// @0x6039E0
int RegistrationInterface::Unknown_6039E0(const char *number)
{
	std::vector<RegistrationCardPrefixStruct>::iterator last = Unknown88.end();
	std::vector<RegistrationCardPrefixStruct>::iterator prefix = Unknown88.begin();
	while (prefix != last && strncmp(number, (*prefix).Prefix.c_str(), (*prefix).Prefix.length()) != 0) {
		prefix++;
	}
	if (prefix != Unknown88.end()) {
		return((*prefix).Id);
	}
	return(0);
}

// @0x603A60 (one age set in two branches and one bool compare: 0x5FBD30's inlined copies join at cmp eax, 0x12 / 0xD)
bool RegistrationInterface::Unknown_603A60(int month, int day, int year, int age)
{
	time_t now = time(NULL);
	struct tm today = *gmtime(&now);
	int years;
	if (today.tm_mon < month - 1 || (today.tm_mon == month - 1 && today.tm_mday < day)) { years = (today.tm_year - year) + 1899; } else { years = (today.tm_year - year) + 1900; }
	return (years >= age) ? true : false;

}

// @0x603B20
void RegistrationInterface::Unknown_603B20()
{
	if (Unknown3C4.Country == "`4nZZZZZZZZZZZZZZZZZZZZ") {
		Unknown_5F3770(0xC);
	} else {
		Unknown_5F3770(0xD);
	}
}

/*
**	Reconstruction notes (builder ureg2, 2026-11-02)
**
**	ui_registration.cpp (the client's object: asserts lines 369-3637; client 0x5EF0B0-0x5FBD30+).
**	- 0x5FAD50 / 0x5FADE0 (UREG): demo/registration predicates reading "Registered" and "Trial".
**	- 0x5FAE70: trivial registration predicate returning true (byte-exact, short, 3 bytes).
**	- 0x5FAE90: wrap text formatter helper (byte-exact, 154 bytes).
**	- 0x5FAF60: status text formatter (byte-exact, builder reg 2026-11-04: the font key read into a local
**	  before FontManagerClass::Find, as 0x5FAE90 does; inlined into 0x5FB950).
**	- 0x5FAFF0: registration window status helper (byte-exact, 37 bytes).
**	- 0x5FB330: hyphen stripper string helper (byte-exact, 401 bytes).
**	- 0x5FB540: space stripper string helper (byte-exact, 401 bytes).
**
**	Builder reg, 2026-11-04:
**	- RegistrationInterface is an InterfaceMemberClass with a second base at +0x84 (the constructor 0x5EF0B0 stores
**	  0xAF7184 there, then the final table 0xAF6FF4, whose slot 0 is the adjustor 0x4297A0 'sub ecx, 0x84' to the
**	  deleting destructor 0x5F06C0): RegistrationCallbackClass, three empty slots overridden with 0x600000 /
**	  0x5FB950 / 0x5FB9F0, which run with this at +0x84.
**	- 0x5FB750: the ',' test (FAIL_IF line 2868, also inlined into 0x5FBD30), byte-exact; __stdcall like 0x5FB330
**	  (no caller; a member that ignores this compiles the same).
**	- 0x5FB7A0 / 0x5FB890: the 'OK' message boxes through the view at +0xBC (UIViewClass::Get_Unknown34), the
**	  reply's error number +0x3A0 and text +0x3A4 ('%s\n(%d)'), byte-exact.
**	- 0x5FB030 (no caller): the 'LABEL_TEXT' sub-object handed to the settings store's 0x7CA5C0, then the login
**	  task's (+0xC0) software mouse 0x5153B0; the device resolution is read and unused, byte-exact.
**	- 0x5FB950: the status line refresh in state 0x16 (0x5FAF60 inlined with Sub14C's slot 0x2C), byte-exact.
**	- 0x5FAC90 (0x5F3770's caller): 'Registered' 1 and 'Trial' +0x1CD written, then RegFlushKey(HKLM), byte-exact.
**	- 0x5FB9F0 (slot +0x0C): the reply's error shown, then on (state 1 and +0x11B) / (state 0 and +0x11D) / state
**	  0x17 the combo boxes reset (0x57B3C0) and the login task's Go_Next_Step, else the previous state popped.
**	  Functional: the client calls the map's begin 0x606960, the iterator's operator++(int) 0x604DF0 and
**	  pop_back's copy / _Destroy out of line (as the map inserts 0x5F9700 / 0x5F98C0 / 0x5F9EB0 call begin and
**	  pair's constructor 0x6074E0), and destroys the reply under one EH state with only its first string's
**	  _Tidy inlined; ours inlines all of them. An empty ~RegistrationErrorStruct and a named local were tried.
**	- The map at +0x108: 12-byte values whose first dword is a ComboboxInterface * (0x5FBD30 reads its Selected
**	  through the out-of-line getter 0x5FFFE0, 'mov eax, [ecx + 0xE0]'). 0x5FFFC0 is UIViewClass::Get_Unknown34
**	  emitted out of line for 0x5FBD30; 0x600000 is slot +0x04 of 0xAF6FF4 (the reply handler): all three belong
**	  to this object (triage's run 0x5FFFC0-0x603660).
**	- 0x5F0A80: a template instance the map / vector members bring in (verify matches it in this object).
**	- The combo boxes' fillers, byte-exact: 0x5F9700 (the countries +0xAC into box 0x19), 0x5F98C0 (the numbers
**	  from..to, '%d', into box 0x16), 0x5F9A90 (+0x5A8's texts into box 0x22), 0x5F9C90 (+0x578's entries whose
**	  id list holds +0x38C into box 0x29), 0x5F9EB0 (the payment types +0x598 into box 0x2A; G_ASSERT 'typetext'
**	  line 2342). Unknown108[id] is the map's operator[]: its insert inlined with begin, --, _Insert and pair's
**	  constructor out of line, as the client has them. The status table ends at 0xB86048, where the payment type
**	  names and descriptions follow (two 7-entry tables).
**	- 0x5F9460 (byte-exact): the day box refilled for the month (DaysInMonth 0xAF6F58; 29 when 0x5F8EA0 accepts
**	  29 February of the year box's year; the year through an inline layer plus one dead size(): the budget). 0x5FB0C0 (functional): the card number field (map +0xF8, id 0x2B)
**	  regrouped in fours with '-', at most 19 characters, in states 0x11 / 0x14.
**
**	Builder reg2, 2026-11-04:
**	- 0x5FB330 / 0x5FB540 / 0x5FB750 and 0x5F8DB0 are RegistrationInterface members (0x5FA900 sets ecx = this).
**	- 0x5FA900 (byte-exact): the account request: with +0x11B the GameTime one (0x7D9790, +0x238 through 0x5FB330;
**	  the client's own out-of-line c_str 0x553A60 and vector operator[] 0x604130 come out of ours too), else
**	  create (0x7D4E30) or, with +0x1D1 / +0x1D3, update (0x7D5600; +0x3C4's +0x80 defaults to 'US').
**	- 0x5FA5F0 (byte-exact): +0x588 = 0x7D3570's vector, sorted (operator< 0x60BCF0 compares +0x48, by value),
**	  its first copied to +0x328. That makes +0x328 (and +0x270 / +0x2CC, 0x5FA0B0) 0x5C-byte entries:
**	  RegistrationUnknown578Struct is four strings, three ints and the id vector.
**	- 0x5F8FD0 (byte-exact): RG_REGDATA.INI ([Connection], [Settings], [Countries] into +0xAC, [CardPrefixes]
**	  into +0x88). The key buffer is char[15] (with [16] the INIClass and the buffer swap stack slots).
**	- 0x5FA0B0 (functional): +0x578 = 0x7D3570's entries, +0x598 cleared, sorted; an 'EB-TRIAL' entry (taken
**	  while +0x1CF is clear or +0x11D set) goes to +0x270 with +0x1CD and +0x38C = 1; 'EB' entries add their
**	  payment types with a name (0xB86048) to +0x598 (type 3's entry to +0x2CC); the others are erased; a non-empty
**	  +0x598 gets 5 appended. The string compares are operator== (the client calls compare(const char *) 0x4CBA10
**	  out of line); the residue is register choice in the inlined operator= into +0x2CC.
**	- 0x600000 (not written): the reply handler, a switch on StatusIndex (+0x1B0, this at +0x84) with shared tails;
**	  its case 1 copies 0x7D21C0's account record into +0x3C4 (five strings in a loop, so +0x3C4 starts with a
**	  std::string[5]; ints +0x50..+0x58, strings +0x5C / +0x6C, bytes +0x7C / +0x7D, short +0x7E, +0x80, bytes
**	  +0x90 / +0x91, two more strings).
**
**	Builder RG1, 2026-11-06:
**	- The object opens at 0x5EED20: 17 dynamic initializers of the text fields' flags (Unknown_BE5DC8 .. Unknown_BE5DDC,
**	  written in their order at the top of the file; 0xB08C90-0xB08CB8 are textgadg.h's flags), then the constructor
**	  0x5EF0B0, and runs at least to the out-of-line vector helpers 0x60B760-0x60C350.
**	- The classes moved to ui_registration.h under __UI_REGISTRATION_MEMBERS (provisional, D137): they filled the lines
**	  above the constructor's G_ASSERT at line 369. Only this file defines the macro, so main_client.cpp sees what it did.
**	- DialogRenderObj is the client's DialogRenderObj (G_ASSERT line 1281), a RefCountPtr<RenderObjClass> (destructor 0x4740B0).
**	- The +0x14C member is Sub14CImplClass (0x60 bytes, tables 0xAF70DC / 0xAF70C8; slots 0x7DFED0-0x7E15B0 in their own
**	  object) over Sub14CClass (table 0xAF7130: pure but for 0x5F0170 / 0x5F0280 / 0x5F02A0) and RegistrationCallbackClass.
**	- +0x1AC is a function-static SubsInterfaceClass at 0xBDA960 (destructor 0x5F0680, atexit 0x5F0660).
**	- The screen: 0x5F3770(state) loads RegistrationPages[state] (0xB85F08; state 0x18 only leaves), switch on the state;
**	  G_ASSERT(0) line 1693 is in case 0xD, an empty country. Exact helpers: 0x5F3110, 0x5F2990, 0x5F2A80, 0x5F33E0,
**	  0x5F3470, 0x5F3510, 0x5F3600, 0x5F84E0, 0x5F8520, 0x5F86F0, 0x5F87D0, 0x5F89F0, 0x5F8A90, 0x5F8DB0, 0x5F8F60, 0x603B20.
**	- A map walk that inlines _Min is `it = begin(); while (it != end()) { ...; it++; }` (workflow.md 3.1): 0x5F2990, 0x5F2A80,
**	  0x5F33E0, 0x5F3470, 0x5F86F0. A function with the `for` form keeps the call.
**	- Slot 0x90 of the model in 0x5F1730 is Update_Sub_Object_Transforms, not Set_Animation (0x94, case 0x16 of 0x5F3770).
**	- 0x600000 (the reply handler, 14 KB) is still not written. Its switch is on StatusIndex with one inlined error box
**	  per reply; the 0xF4-byte entries (+0x568, destructor 0x449CC0, vectors of 0x30 and 0x4C bytes inside) come from 0x7D3CC0.
**
**	Builder O8, 2026-11-15:
**	- 0x5FBD30 (Next, key 6 of 0x5F1A10; functional): a switch on the state, its cases in the client's order (the jump
**	  table 0x5FF228: 0x17, 0, 6, 7, 8, 1, 3, 4, 5, 2, 9, 10, 0xF, 0xC, 0xD, 0x11, 0x14, 0x12, 0xB, 0xE, 0x10, 0x13); the
**	  shared 'Username and Password' box and the step to state 10 sit in case 5 (0x5FCD54 / 0x5FCD62), the request tail
**	  0x5FA900 / 0x5FB890 / 0x5F8560 in case 0x12. G_ASSERT(0) line 3637 is case 0xB's unknown payment type (0xE35);
**	  FAIL_IF line 2868 is 0x5FB750 inlined into case 1. The forms read their fields as 0x5F3770 creates them; a failed
**	  request shows 0x5FB890's box inlined, then 0x5F86F0 or the previous state (as 0x5F1A10's key 7).
**	- RegistrationButtonStruct +0x04 is the button's id, not its sub-object: in 0x5F2B20 the slot [esp + 0x5C] read after
**	  'push ebx' is the id argument, and 0x5FBD30 compares the selected radio's +0x04 with the ids 1 / 2 / 5 / 8 / 9 /
**	  0x12 / 0x18 and indexes +0x3C4's names with it (id - 0xD). 0x5F33E0 returns that id.
**
**	Builder O9, 2026-11-15:
**	- 0x600000 (functional) is RegistrationInterface's override of RegistrationCallbackClass's slot +0x04 (table
**	  0xAF6FF4; this at +0x84, ecx - 0x84 for the members): it reads the reply into +0x390 (0x7D1AC0), then error 99
**	  shows the server box, else a switch on StatusIndex 1..0x10 (jump table 0x602AE4; case 0xE's errors through the
**	  byte table 0x602B38). Each request's failure shows 0x5FB890's box inlined, then 0x5F86F0 (states 1 / 0 with
**	  +0x11B / +0x11D, or 0x17) or the previous state (0x5F89F0 inlined, or called); cases 0xB / 0xF / 0x10 go to the
**	  next login step with 0x5F2A80 (0, 0) instead. 0xB85EE4 'EB-BETA' and 0xB85EF0 '2184' (atoi'd against the
**	  game features' ids, and 0x7D7E10's third argument) are defined with the product ids near the top.
**	- All 19 callers of 0x5F86F0 call it out of line; ours inlines it into 0x600000 (auto-inline). #pragma
**	  auto_inline(off) around its definition (on the blank lines 1903 / 1921, no line moves) raised 0x600000's
**	  similarity 0.15 -> 0.18 but lowered 0x5FBD30's 0.38 -> 0.35 and 0x5F1A10's 0.13 -> 0.11: not kept.
**	ui_registration.cpp sees intrface.h's real members (every file does since AP4B dropped the __INTRFACE_MEMBERS guard):
**	the +0x4C key list is a ControlKeyListClass, and the declarations' keys put 0x5F3770 in its tie-break window
**	(D1, key % 64; NX1 2026-11-30: exact with them, residue 14 without).
*/
// 0x5F0660: the atexit destructor of the function-static SubsInterfaceClass 0xBDA960 (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
