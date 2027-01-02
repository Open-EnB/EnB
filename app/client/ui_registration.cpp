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



static const int UsernameFieldFlags = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08CB8 | Unknown_B08CB4;  // NAME 2 builder: order-fit, provisional: the username entry; was Unknown_BE5DC8
static const int PasswordFlags = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08CB8;  // NAME 2 builder: order-fit, provisional: the password and retype entries; was Unknown_BE5DC4
static const int AddressEntryFlags = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 2 builder: order-fit, provisional: the two address line entries; was Unknown_BE5DE4
static const int PhoneEntryFlags = Unknown_B08CB0 | Unknown_B08C98;  // NAME 2 builder: order-fit, provisional: the phone entry; was Unknown_BE5DCC
static const int FullNameEditFlags = Unknown_B08CB0 | TextGadgetFlags | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 2 builder: order-fit, provisional: the first and last name entries; was Unknown_BE5DA8
static const int StateCodeFlags = Unknown_B08CB0 | TextGadgetFlags | Unknown_B08C90;  // NAME 2 builder: order-fit, provisional: the two-letter state entry; was Unknown_BE5DB4
static const int ProvinceFlags = Unknown_B08CB0 | TextGadgetFlags;  // NAME 2 builder: order-fit, provisional: the second address form state entry (ENTRY_STATE_RG_D4, 20 characters); was Unknown_BE5DA4
static const int ZipCodeEntryFlags = Unknown_B08CB0 | Unknown_B08C98 | Unknown_B08CB8 | Unknown_B08C90;  // NAME 2 builder: order-fit, provisional: the zip code entry; was Unknown_BE5DBC
static const int PostalCodeFieldFlags = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB8 | Unknown_B08C90;  // NAME 2 builder: order-fit, provisional: the second address form postal code entry; was Unknown_BE5DD4
static const int CityEditFlags = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08CB4 | Unknown_B08CB8;  // NAME 2 builder: order-fit, provisional: the city entry; was Unknown_BE5DD8
static const int SerialCodeFlags = Unknown_B08CAC | Unknown_B08CA0 | Unknown_B08C90;  // NAME 2 builder: order-fit, provisional: the registration code entries (RG_E1, RG_K1); was Unknown_BE5DB8
static const int EmailFlags = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08C94 | Unknown_B08CB8;  // NAME 2 builder: order-fit, provisional: the account and parental e-mail entries; was Unknown_BE5DAC
static const int CardNumberFlags = Unknown_B08CB0 | Unknown_B08C98;  // NAME 2 builder: order-fit, provisional: the card number entry; was Unknown_BE5DD0
static const int IssueNumberInputFlags = Unknown_B08CB0 | Unknown_B08CA0 | Unknown_B08C90;  // NAME 2 builder: order-fit, provisional: the card issuer number entry; was Unknown_BE5DC0
static const int ExpiryDateFlags = Unknown_B08CB0 | Unknown_B08C98;  // NAME 2 builder: order-fit, provisional: the card month and year entries; was Unknown_BE5DB0
static const int ForgotUsernameFlags = UsernameFieldFlags;  // NAME 2 builder: order-fit, provisional: the username entry of RG_A9; was Unknown_BE5DE0
static const int RecoveryEmailFlags = (EmailFlags & ~Unknown_B08CB0) | Unknown_B08CAC;  // NAME 2 builder: order-fit, provisional: the e-mail entry of RG_A8, after RADIO_FORGOT; was Unknown_BE5DDC
static const char *Unknown_B85ECC = "()-";  // NAME 1 [Unknown_B85ECC]: client .data 0xB85ECC
static const char *Unknown_B85ED0 = "@.-_";  // NAME 1 [Unknown_B85ED0]: client .data 0xB85ED0
static const char *Unknown_B85ED4 = "#.-";  // NAME 1 [Unknown_B85ED4]: client .data 0xB85ED4
static const char *Unknown_B85ED8 = "-";  // NAME 1 [Unknown_B85ED8]: client .data 0xB85ED8
static const char *Unknown_B85EDC = ",";  // NAME 1 [Unknown_B85EDC]: client .data 0xB85EDC

const char *ProductEB = "EB";  // NAME 2 builder [ProductEB]: client .data 0xB85EE0 (0x5FA0B0 compares +0x10 with it)
static const char *ProductBeta = "EB-BETA";  // NAME 2 builder [ProductBeta]: 0xB85EE4 (0x600000 compares the bundle ids with it)
static const char *ProductMonthly = "SUBS-EB-1MO", *Unknown_B85EEC = "62359", *RegistrationGameId = "2184";  // NAME 2 builder [ProductMonthly]: client .data 0xB85EE8 (unread); NAME 1 neutral [Unknown_B85EEC]: 0xB85EEC (unread); NAME 2 builder [RegistrationGameId]: 0xB85EF0 (0x600000: 0x7D7E10's third argument, atoi'd against the game features' ids)
const char *ProductTrial = "EB-TRIAL";  // NAME 2 builder [ProductTrial]: 0xB85EF4 (0x5FA0B0)
static const char *RegDataFile = "RG_REGDATA.INI";  // NAME 1 [RegDataFile]: client .data 0xB85EF8 (0x5F8FD0's INIClass)
static const char *RegistrationKey = "Software\\Westwood Studios\\Earth and Beyond\\Registration";  // NAME 1 [RegistrationKey]: client .data 0xB85EFC
static const char *RegistrationServerError = "Could not communicate with registration server.\nPlease try again later.";  // NAME 1 [RegistrationServerError]: client .data 0xB85F00

// The screen's pages by state (client .data 0xB85F08: the model, its font file)
struct RegistrationPageStruct  // NAME 1 [RegistrationPageStruct]: neutral (D10)
{
	const char *Name;			// NAME 1 [Name]: 'RG_A1'
	const char *Ini;			// NAME 1 [Ini]: 'rg_a1.ini'
};
static RegistrationPageStruct RegistrationPages[] = {  // NAME 1 [RegistrationPages]: client .data 0xB85F08
	{ "RG_A1", "rg_a1.ini" },
	{ "RG_A2", "rg_a2.ini" },
	{ "RG_A3", "rg_a3.ini" },
	{ "RG_A5", "rg_a5.ini" },
	{ "RG_A6", "rg_a6.ini" },
	{ "RG_A7", "rg_a7.ini" },
	{ "RG_A10", "rg_a10.ini" },
	{ "RG_A8", "rg_a8.ini" },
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
void __cdecl Show_Wait_Text(RegistrationInterface *self, const char *format, ...);	// NAME 2 builder [self 2, format 2]
#include "..\dbgmgr\dbgmgr.h"







// 0xB8139C: the account site's address, a literal in 0x5F2280 (it pushes the address; a static pointer is a load)

#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60), keyed by kernel.h's KernelEventClass











static const int CardDoubled[10] = { 0, 2, 4, 6, 8, 1, 3, 5, 7, 9 };  // NAME 1 [CardDoubled]: client .rdata 0xAF6F88 (0x603820: a digit doubled, Luhn)









































































































// @0x5EF0B0 (the mode switch as the client lays it out (cmp 3 / je to the end block); the flags +0xC4..+0xCA a member struct with its own constructor (the client loads +0xD0 / +0xD4 / +0xD8's values before the +0xBC store); a dead StateHistory read, D272, and the view read through intrface.h's inline Get_View(): NX7, it stands for the second dead read)
RegistrationInterface::RegistrationInterface(UIViewClass *view, LayerClass *layer, int mode) :
	InterfaceMemberClass(view, layer->Peek_Scene()),
	RegServerUrl(""),
	RegServerPage(""),
	RegServerVersion(""),
	CharacterView(NULL),
	LoginTask(NULL),
	Flags(),






	UnknownCC(0),
	Layer(layer),
	State(mode),
	PageLoaded(false),
	ExitBoxUp(false),
	AccountSiteBoxUp(false),
	GameTimeMode(false),
	RegisterAccountMode(false),
	AccountExpired(false),
	FocusedField(0),
	Subs(SubsInterfaceClass::Get_Instance()),
	StatusIndex(0),
	BrowserDelayFrames(0),
	IsNewAccount(true),
	UsesAolLogin(false),
	IsBetaAccount(false),
	IsSuspended(false),
	HasActiveCoupon(false),
	IsTrial(false),
	HasFullBundle(false),
	IsEntitled(false),
	AccountSubmitted(false),
	IsExistingAccount(false),
	BillingInfoReceived(false),
	AccountCreated(false),
	CodeApplySent(false),
	HasGameAccess(false),
	Username(""),
	Password(""),
	AolPassword(""),
	RegistrationCode(""),
	AccountChoice(2),
	ForgotChoice(8),
	PlanIndex(0),
	PaymentIndex(0),
	PaymentType(2)
	// +0x560 / +0x564 are BillingInfo.UnknownE8 / UnknownEC: its constructor zeroes them

{
	switch (mode) {
		case 3: State = 0x17;
		RegisterAccountMode = true;
		IsNewAccount = false;
		UsesAolLogin = false;
		break;
		case 0x14: State = 1;
		GameTimeMode = true;
		break;
		default: State = 0x17;
		GameTimeMode = false;
		Unknown11C = false;
		RegisterAccountMode = false;
	}
	CharacterView = Get_View()->Unknown_28();
	LoginTask = CharacterView->Get_Unknown14()->As_Login_Task();
	InterfaceSortScopeClass scope(this);
	CharacterView->Unknown_67AB20(3, "comp00a");
	CharacterView->Unknown_67AB20(4, "FE_NAR_AGG");
	CharacterView->Create_Narrator();
	KeyList.Add(KernelEventClass(0x1B), (void *)0x2D);
	KeyList.Add(KernelEventClass(0x0D), (void *)6);
	Load_Reg_Data();
	Subs->Initialize(&Sub14C, RegServerUrl, RegServerPage, RegServerVersion, this);
	RadioOffTexture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("RG_Radio_off.tga", (MipCountType)0, (WW3DFormat)0, true));
	RadioOnTexture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("RG_Radio_on.tga", (MipCountType)0, (WW3DFormat)0, true));
	AccountInfo.EaEmailFlag = true;
	AccountInfo.ThirdPartyShareFlag = true;
	time_t now = time(NULL);
	struct tm *today = gmtime(&now);
	G_ASSERT(today);
	Today = *today;
	AccountInfo.BirthDay = (char)Today.tm_mday;
	AccountInfo.BirthMonth = (char)(Today.tm_mon + 1);
	AccountInfo.BirthYear = (short)(Today.tm_year + 1900);
	CharacterView->Unknown_67AB20(0, "RG_FRAME");
	CharacterView->Unknown_67B4F0(0);
	StateHistory.push_back(State);
	Load_Page(State);
	TheDX8MeshRenderer.Invalidate();
}

// @0x5F0F10 (through the uncalled 0x5F1660: the client inlines it here as its layer)
RegistrationInterface::~RegistrationInterface()
{
	Shut_Down();
}











// @0x5F1660
void RegistrationInterface::Shut_Down()
{
	RadioOffTexture = NULL;
	RadioOnTexture = NULL;
	SubsInterfaceClass::Unknown_7CF190();
	Deactivate();
	InterfaceMemberClass::Deactivate();
	Unload_Page();
	CharacterView->Remove_Narrator();
	CharacterView->Unknown_67A9B0(0);
	CharacterView->Unknown_67A9B0(3);
	WW3DAssetManager::Get_Instance()->Free_Assets();
	LoginTask->Mouse->Unknown_515400();
}

// @0x5F1730 (the uncalled 0x5F1940 and 0x5FB030 inlined as the client's layers)
void RegistrationInterface::Update_Render()
{
	Update_State();
	for (std::map<int, RegistrationTextStruct>::iterator text = TextFields.begin(); text != TextFields.end(); ++text) {  // NAME 2 builder
		(*text).second.Gadget->Update();
	}
	std::map<int, RegistrationComboStruct>::iterator combo = Combos.begin();	// NAME 2 builder
	while (combo != Combos.end()) {
		(*combo).second.Combo->Update_Render();
		combo++;
	}
	Update_Wait_Animation();










	if (BrowserDelayFrames != 0 && --BrowserDelayFrames == 0) {
		Open_Web_Page();
	}








}

// @0x5F1940
void RegistrationInterface::Update_Wait_Animation()
{
	if (State == 0x16) {
		float frames = (float)WaitMotion->Get_Num_Frames();	// NAME 2 builder
		float frame = WaitAnimation->Get_Frame(0);	// NAME 2 builder
		float seconds = WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
		frame = seconds * 30.0f + frame;
		if (frame > frames) {
			frame = 0.0f;
		}
		WaitAnimation->Set_Frame(0, frame);
		DialogRenderObj->Update_Sub_Object_Transforms();
	}
}

// @0x5F1A10 (the cases in the jump table's layout order, each through the file's own members as the client inlines them; key 0x30 reads 0xBE5BC4 in the case)
bool RegistrationInterface::Process_Input(int key)
{
	if (Flags.MessageBoxUp || !Active) {
		return false;
	}
	switch (key) {
		case 0x2E:
			Push_State();
			Load_Page(0x15);
			return false;
		case 6:
			Go_Next();
			return true;
		case 7:
			Go_Back();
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
			Set_Focus(key, true);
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
			Select_Radio(key);
			return false;
		case 0x2F:
			if (!TextFields[FocusedField].Gadget->Active) {
				TextGadgetClass *gadget = TextFields[FocusedField].Gadget;	// NAME 2 builder
				if (gadget->EnterPressed) {
					gadget->EnterPressed = false;
					Focus_Next_Field();
				}
			}
			return true;
		case 0x2D:
			if (GameTimeMode || RegisterAccountMode) {
				Leave_Registration();
			} else if (State != 0x16 && State != 0x15 && !Flags.WaitForNarrator && !Flags.NextStepPending) {
				Flags.MessageBoxUp = false;
				ExitBoxUp = true;
				CharacterView->Get_Unknown34()->Unknown_588A70("YES_NO", 0, "You will not be able to play\nEarth & Beyond\nuntil you complete the\nregistration process.\n\nAre you sure you want to quit the registration process?", 0x140, 0, 0);
				return true;
			}
			return true;
		case 0x14:
		case 0x16:
			if (State == 10) {
				Fill_Day_Combo();
				return InterfaceMemberClass::Process_Input(key);
			}
			break;
		case 0x2A:
			PaymentIndex = Combos[0x2A].Combo->Get_Selected();
			PaymentType = PaymentTypes[PaymentIndex];
			Set_Wrap_Text("WRAP_EXPLAIN_TEXT_RG_D1", PaymentTypeTexts[PaymentType]);
			break;
		case 0x29:
			{
				PlanIndex = Combos[0x29].Combo->Get_Selected();
				SelectedPlan = Plans[PlanIndex];
				Set_Wrap_Text("WRAP_LABEL_DESC_RG_F1", Plans[PlanIndex].Unknown34.c_str());





			}
			break;
		case 0x30:
			{
				ComboboxInterface *open = TheOpenComboBox;  // NAME 2 builder [open 2]
				if (open == NULL) {
					Enable_Buttons(true);
					Enable_Combos(true, NULL);
				} else {
					Set_Focus(0, true);
					Enable_Buttons(false);
					Enable_Combos(false, open);
				}
			}
			break;
	}

	return InterfaceMemberClass::Process_Input(key);
}




















































// @0x5F2280 inlines the prefix search at 0x6039E0 but calls its comparison out of line at 0x5F2324.
// 0x5F1660 inlines twice. The first two combo loops inline 0x5F2A80.
void RegistrationInterface::Update_State()
{
	Format_Code_Field();
	const bool card_page = State == 0xC || State == 0xD;  // NAME 2 builder: states checking the card number
	if (card_page) {
		TextGadgetClass *gadget = TextFields[0x23].Gadget;	// NAME 2 builder
		bool changed = gadget->Dirty;
		gadget->Dirty = false;
		if (changed) {
			if (gadget->Active) {
				char *text = gadget->Get_String();  // NAME 2 builder
				int id = Find_Card_Prefix_Id(text);  // NAME 2 builder: ID of the matching card prefix
				if (id != 0) {
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = CardTypes.begin();	// NAME 2 builder
					for (; entry != CardTypes.end(); entry++) {
						if ((*entry).Unknown00 == id) {
							break;
						}
					}
					if (entry != CardTypes.end()) {
						int index = entry - CardTypes.begin();  // NAME 2 builder: selected list index
						Combos[0x22].Combo->Select(index);
					}
				}
				delete[] text;
			}
			gadget->Dirty = true;
		}
	}
	if (CharacterView->Get_Unknown198()->Is_Idle() && Flags.WaitForNarrator) {
		Flags.WaitForNarrator = false;
		Flags.MessageBoxUp = false;
		Enable_Buttons(true);
		Enable_Combos(true, NULL);
	}
	if (Flags.WaitForAvatarHidden && CharacterView->Get_Unknown198()->Is_Avatar_Hidden()) {
		Flags.WaitForAvatarHidden = false;
		if (Flags.NextStepPending) {
			Flags.NextStepPending = false;
			LoginTask->Go_Next_Step();
		}
	}
	if (ExitBoxUp) {
		int button = CharacterView->Get_Unknown34()->Unknown_5890B0("YES_NO");	// NAME 2 builder
		if (button != 0) {
			if (button == 1) {
				CharacterView->Get_Unknown34()->Deactivate();
				ExitBoxUp = false;
				Shut_Down();
				LoginTask->Quit();
			} else {
				CharacterView->Get_Unknown34()->Deactivate();
				ExitBoxUp = false;
			}
		}
		button = CharacterView->Get_Unknown34()->Unknown_5890B0("OK");
		if (button != 0) {
			CharacterView->Get_Unknown34()->Deactivate();
			ExitBoxUp = false;
			Shut_Down();
			LoginTask->Quit();
		}
	}
	if (AccountSiteBoxUp) {
		int button = CharacterView->Get_Unknown34()->Unknown_5890B0("YES_NO");	// NAME 2 builder
		if (button != 0) {
			if (button == 1) {
				CharacterView->Get_Unknown34()->Deactivate();
				Settings_Accessor()->Unknown_7CB2E0("https://jump-subs.ea.com/SubscribeEntry.jsp?prodID=REG-EB&iPath=3&CancelURL=http%3A%2F%2Fwww.earthandbeyond.ea.com%2F", 1);
				AccountSiteBoxUp = false;
				LoginTask->Quit();
			} else {
				CharacterView->Get_Unknown34()->Deactivate();
				AccountSiteBoxUp = false;
			}
		}
	}
	bool shown = CharacterView->Get_Unknown34()->Is_Active();	// NAME 2 builder
	if (CharacterView->Get_Unknown34()->Is_Active() && !Flags.MessageBoxUp) {
		Flags.MessageBoxUp = true;
		Enable_Buttons(false);
		Enable_Combos(false, NULL);
	} else if (!shown && Flags.MessageBoxUp) {
		Flags.MessageBoxUp = false;
		Enable_Buttons(true);
		for (std::map<int, RegistrationComboStruct>::iterator combo = Combos.begin(); combo != Combos.end(); ++combo) {	// NAME 2 builder
			ComboboxInterface *box = (*combo).second.Combo;  // NAME 2 builder: combo to enable
			if (box) {
				box->Enable(1);
			}
		}
	}
}









// @0x5F2950
bool RegistrationCardPrefixStruct::Is_Prefix_Of(const char *text) const
{
	size_t length = Prefix.size();  // NAME 2 builder: comparison length
	const char *prefix = Prefix.c_str();  // NAME 2 builder: prefix bytes
	int result = strncmp(text, prefix, length);  // NAME 2 builder: comparison result
	return result == 0 ? true : false;
}

// @0x5F2990
void RegistrationInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_5F2990
{
	std::map<int, RegistrationButtonStruct>::iterator button = Buttons.begin();	// NAME 2 builder
	while (button != Buttons.end()) {
		(*button).second.Gadget->Enable(on);
		if ((*button).second.Style) {
			RenderObjClass *model = !(*button).second.InFrame ? DialogRenderObj.Peek() : CharacterView->Peek_Model();	// NAME 2 builder
			FontSys *style = TheFontManager->Get_Style((*button).second.Style, model);
			if (style) {
				style->Set_Alpha(on ? 1.0f : 0.33f);
			}
		}
		button++;
	}
}

// @0x5F2A80
void RegistrationInterface::Enable_Combos(bool on, ComboboxInterface *except)  // NAME 2 builder [on 2, except 2]; was Unknown_5F2A80
{
	std::map<int, RegistrationComboStruct>::iterator combo = Combos.begin();	// NAME 2 builder
	while (combo != Combos.end()) {
		if ((*combo).second.Combo != except) {
			(*combo).second.Combo->Enable(on);
		}
		combo++;
	}
}





















































































































// @0x5F2B20
void RegistrationInterface::Add_Button(int id, const char *name, const char *style, unsigned short key, unsigned short group, bool in_frame)
{
	RenderObjClass *robj = !in_frame ? DialogRenderObj->Get_Sub_Object_By_Name(name) : CharacterView->Peek_Model()->Get_Sub_Object_By_Name(name);	// NAME 2 builder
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
		gadget->Set_Texture(RadioOffTexture.Peek());
	}
	Buttons.insert(std::map<int, RegistrationButtonStruct>::value_type(id, button));
	Unknown64.Unknown_6870E0(gadget, id, View, true, false);
	if (key != 0) {
		KeyList.Add(KernelEventClass(key), (void *)id);
	}
	robj->Release_Ref();
}

// @0x5F2D30
void RegistrationInterface::Add_Text_Field(int id, const char *name, const char *style, int length, const char *text, int next, bool password, unsigned int flags, const char *chars)
{
	RegistrationTextStruct value;
	value.Id = id;
	value.Style = (int)style;
	value.Name = (int)name;
	value.NextId = next;
	FontSysEditGadget *gadget = new FontSysEditGadget(this, length, style, DialogRenderObj.Peek(), flags | Unknown_B08CBC | Unknown_B08CC0, chars);  // NAME 2 builder [gadget 2]
	value.Gadget = gadget;
	gadget->Cursor->Set_Color(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	gadget->Set_Layer(Layer);
	gadget->Set_String(text, 0);
	gadget->Unknown5C = password;
	gadget->TextChanged = true;
	TextFields.insert(std::map<int, RegistrationTextStruct>::value_type(id, value));
	Unknown64.Unknown_6870E0(gadget, 0x2F, View, true, false);
	Add_Button(id, name, NULL, 0, 0, false);
}

// @0x5F2F90
void RegistrationInterface::Add_Combo(int id, const char *name, int width, int max_rows)
{
	RegistrationComboStruct value;
	value.Id = id;
	value.Name = (int)name;
	value.Combo = new ComboboxInterface(this, Layer, DialogRenderObj.Peek(), name, id, 0x30, width, max_rows, 0);
	Combos.insert(std::pair<int, RegistrationComboStruct>(id, value));
}

// @0x5F3110
void RegistrationInterface::Remove_Gadgets()
{
	for (std::map<int, RegistrationButtonStruct>::iterator button = Buttons.begin(); button != Buttons.end(); button = Buttons.begin()) {	// NAME 2 builder
		Unknown64.Remove_Gadget((*button).second.Gadget);
		Buttons.erase(Buttons.begin());
	}
	for (std::map<int, RegistrationTextStruct>::iterator text = TextFields.begin(); text != TextFields.end(); text = TextFields.begin()) {	// NAME 2 builder
		(*text).second.Gadget->Activate(false);
		Unknown64.Remove_Gadget((*TextFields.begin()).second.Gadget);
		TextFields.erase(TextFields.begin());
	}
	for (std::map<int, RegistrationComboStruct>::iterator combo = Combos.begin(); combo != Combos.end(); combo = Combos.begin()) {	// NAME 2 builder
		ComboboxInterface *box = (*combo).second.Combo;  // NAME 2 builder [box 2]
		box->Change_View(NULL, false);
		if (box) {
			box->Release_Ref();
		}
		Combos.erase(Combos.begin());
	}
	FocusedField = 0;
}

// @0x5F3250 (0x5F3470 inlined: the client calls its begin 0x605970 and _Min 0x608450; 0x5F1A10 / 0x5F3770 inline this)
void RegistrationInterface::Select_Radio(int id)
{
	Clear_Radio_Group(Buttons[id].Group);
	Buttons[id].Gadget->Set_Texture(RadioOnTexture.Peek());
	Buttons[id].Selected = true;
}








// @0x5F33E0
int RegistrationInterface::Get_Selected_Radio(unsigned short group)
{
	std::map<int, RegistrationButtonStruct>::iterator button = Buttons.begin();	// NAME 2 builder
	while (button != Buttons.end()) {
		if ((*button).second.Group == group) {
			if (button->second.Selected) { return(button->second.Id); }
		}
		button++;
	}
	return(NULL);
}

// @0x5F3470
void RegistrationInterface::Clear_Radio_Group(unsigned short group)
{
	std::map<int, RegistrationButtonStruct>::iterator button = Buttons.begin();	// NAME 2 builder
	while (button != Buttons.end()) {
		if ((*button).second.Group == group) {
			(*button).second.Gadget->Set_Texture(RadioOffTexture.Peek());
			(*button).second.Selected = false;
		}
		button++;
	}
}

// @0x5F3510
void RegistrationInterface::Set_Button_Hidden(int id, bool on)
{
	UIMeshBttnClass *gadget = Buttons[id].Gadget;  // NAME 2 builder
	const char *style = Buttons[id].Style;	// NAME 2 builder
	gadget->Unknown_8C(on);
	if (style) {
		FontSys *font = TheFontManager->Get_Style(style, DialogRenderObj.Peek());
		if (font) {
			font->Set_Hidden(on != 0);
		}
	}
}

// @0x5F3600
void RegistrationInterface::Unload_Page()
{
	Remove_Gadgets();
	switch (State) {
		case 0x16:
			WaitMotion = NULL;
			delete WaitAnimation;
			WaitAnimation = NULL;
			break;
		case 0x15:
			Settings_Accessor()->Unknown_7CB240(4);
			LoginTask->Mouse->Unknown_515400();
			break;
	}
	if (PageLoaded) {
		TheFontManager->Remove(CharacterView->Peek_Model());
		Unknown_BE67BC->Unload("RG_FRAME.INI");
		TheFontManager->Remove(DialogRenderObj.Peek());
		Unknown_BE67BC->Unload(RegistrationPages[State].Ini);
		PageLoaded = false;
	}
	RenderObjClass *frame = CharacterView->Peek_Model();	// NAME 2 builder
	if (frame) {
		frame->Remove_Sub_Object(DialogRenderObj.Peek());
		DialogRenderObj = NULL;
	}
}














































































































































































































// The test std::find_if takes in 0x5F3770: the entry of the card type list with the chosen type's ID. It holds the type by
// reference (the client loads the ID after the empty-list test; a copied ID is loaded before it)
struct RegistrationCardTypeMatchStruct  // NAME 2 builder: order-fit, provisional (the inline sites and the load of the ID); was the loop written out
{
	RegistrationCardTypeMatchStruct(const RegistrationUnknown5A8Struct &type) : Type(type) {}  // NAME 2 builder [type 2]
	bool operator () (const RegistrationUnknown5A8Struct &entry) const { return(entry.Unknown00 == Type.Unknown00); }  // NAME 2 builder [entry 2]
	const RegistrationUnknown5A8Struct &Type;  // NAME 2 builder: the chosen card type
};

// @0x5F3770 (cases in jump table 0x5F7214's layout order; case 0xC country block in client order; the card type search is std::find_if, whose inline sites make the client's out-of-line calls without a device)
void RegistrationInterface::Load_Page(int state)
{
	Deactivate();
	InterfaceMemberClass::Deactivate();
	Unload_Page();
	if (state == 0x18) {
		State = 0x18;
		InterfaceMemberClass::Activate();
		Activate();
		TheDX8MeshRenderer.Invalidate();
		return;
	}
	RenderObjClass *frame = CharacterView->Peek_Model();	// NAME 2 builder
	DialogRenderObj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(RegistrationPages[state].Name));
	G_ASSERT(DialogRenderObj);
	frame->Add_Sub_Object(DialogRenderObj.Peek());
	Unknown_BE67BC->Load("RG_FRAME.INI");
	TheFontManager->Add(frame);
	Unknown_BE67BC->Load(RegistrationPages[state].Ini);
	TheFontManager->Add(DialogRenderObj.Peek());
	PageLoaded = true;
	Add_Button(0x2E, "Button_Privacy", "BUTTON_PRIVACY_RG_FRAME", 0, 0, true);
	if (state == 0x15 || state == 0x16) Enable_Privacy_Button(false); else Enable_Privacy_Button(true);
	Unknown_Debug_Printf("meshname: %s   fontini: %s \n", RegistrationPages[state].Name, RegistrationPages[state].Ini);
	State = state;
	CharacterView->Get_Unknown198()->Stop_Tutorial();
	switch (State) {
		case 0:
			Add_Button(1,"RADIO_YES",0,0,1,0); Add_Button(2,"RADIO_NO",0,0,1,0);
			Add_Button(5,"RADIO_FORGOT",0,0,1,0); Select_Radio(AccountChoice);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A1",0,0,0); Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A1",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG1")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG1", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG1");
			}
			break;
		case 6:
			Add_Button(8,"RADIO_NAME",0,0,1,0); Add_Button(9,"RADIO_PASSWORD",0,0,1,0);
			Select_Radio(ForgotChoice); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A10",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A10",0,0,0); Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A10",0,0,0);
			break;
		case 7:
			Add_Text_Field(0x13,"ENTRY_EMAIL","ENTRY_EMAIL_RG_A8",0x28,ForgotEmail.c_str(),0,0,RecoveryEmailFlags, Unknown_B85ED0); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A8",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A8",0,0,0); Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A8",0,0,0);
			if (ForgotEmail.empty()) {
				Set_Focus(0x13, true);
			}
			break;
		case 8:
			Add_Text_Field(10,"ENTRY_USERNAME","ENTRY_NAME_RG_A9",0x10,ForgotUsername.c_str(),0,0,ForgotUsernameFlags, 0); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A9",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A9",0,0,0); Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A9",0,0,0);
			if (ForgotUsername.empty()) {
				Set_Focus(10, true);
			}
			break;
		case 1:
			Add_Text_Field(10,"Entry_Username","Entry_Username_RG_A2",0x10,Username.c_str(),0xb,0, UsernameFieldFlags,0); Add_Text_Field(0xb,"Entry_Password","Entry_Password_RG_A2",0x10,Password.c_str(),10,1, PasswordFlags,Unknown_B85EDC);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A2",0,0,0); Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A2",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A2",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG2")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG2", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG2");
			}
			if (Username.empty()) {
				Set_Focus(10, true);
			}
			break;
		case 3:
			Add_Text_Field(10,"Entry_Username","Entry_Username_RG_A5",0x10,Username.c_str(),0xb,0, UsernameFieldFlags,0); Add_Text_Field(0xb,"Entry_Password","Entry_Password_RG_A5",0x10,Password.c_str(),0xc,1, PasswordFlags,0);
			Add_Text_Field(0xc,"Entry_Retype","Entry_Retype_RG_A5",0x10,RetypedPassword.c_str(),10,1, PasswordFlags,0); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A5",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A5",0,0,0); Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A5",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG3")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG3", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG3");
			}
			if (Username.empty()) {
				Set_Focus(10, true);
			}
			break;
		case 2:
			Add_Button(1,"RADIO_YES",0,0,1,0); Add_Button(2,"RADIO_NO",0,0,1,0);
			Select_Radio(UsesAolLogin ? 1 : 2); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A3",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A3",0,0,0); Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A3",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG4")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG4", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG4");
			}
			break;
		case 4:
			Add_Text_Field(10,"Entry_Username","ENTRY_USERNAME_RG_A6",0x10,Username.c_str(),0xb,0, UsernameFieldFlags,0); Add_Text_Field(0xb,"Entry_Password","ENTRY_PASSWORD_RG_A6",0x10,AolPassword.c_str(),10,1, PasswordFlags,0);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A6",0,0,0); Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A6",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A6",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG5")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG5", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG5");
			}
			if (Username.empty()) {
				Set_Focus(10, true);
			}
			break;
		case 5:
			Add_Text_Field(0xb,"Entry_Password","ENTRY_PASSWORD_RG_A7",0x10,Password.c_str(),0xc,1, PasswordFlags,0); Add_Text_Field(0xc,"Entry_Retype","ENTRY_RETYPE_RG_A7",0x10,RetypedPassword.c_str(),0xb,1, PasswordFlags,0);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_A7",0,0,0); Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_A7",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_A7",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG6")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG6", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG6");
			}
			if (Password.empty()) {
				Set_Focus(0xb, true);
			}
			break;
		case 9:
			Add_Button(0xd,"Radio_01",0,0,1,0); Add_Button(0xe,"Radio_02",0,0,1,0);
			Add_Button(0xf,"Radio_03",0,0,1,0); Add_Button(0x10,"Radio_04",0,0,1,0);
			Add_Button(0x11,"Radio_05",0,0,1,0); Add_Button(0x12,"Radio_06",0,0,1,0);
			Select_Radio(0x12); Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_B1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_B1",0,0,0); Set_Label_Text("LABEL_SUGGEST01_RG_B1", AccountInfo.Unknown00[0].c_str());
			Set_Label_Text("LABEL_SUGGEST02_RG_B1", AccountInfo.Unknown00[1].c_str()); Set_Label_Text("LABEL_SUGGEST03_RG_B1", AccountInfo.Unknown00[2].c_str());
			Set_Label_Text("LABEL_SUGGEST04_RG_B1", AccountInfo.Unknown00[3].c_str()); Set_Label_Text("LABEL_SUGGEST05_RG_B1", AccountInfo.Unknown00[4].c_str());
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG7")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG7", false); TutorialManagerClass::Get_Instance()->Set_Completed("REG7");
			}
			break;
		case 10:
			{
				Add_Text_Field(0x13, "ENTRY_E-MAIL", "ENTRY_EMAILADDRESS_RG_C1", 0x28, AccountInfo.Email.c_str(), 0, 0, EmailFlags, Unknown_B85ED0);
				Add_Combo(0x16, "COMBO_YEAR", 5, 5); Fill_Year_Combo(1900, Today.tm_year + 1900);
				if (AccountInfo.BirthYear > 0) { char buffer[6];	// NAME 2 builder
					_snprintf(buffer, 5, "%d", (int)AccountInfo.BirthYear); Combos[0x16].Combo->Select_By_Text(buffer);
				} else {
					Combos[0x16].Combo->Select(0);
				}
				Add_Combo(0x14, "COMBO_MONTH", 4, 5); Combos[0x14].Combo->Add_Items(RegistrationMonths);
				if (AccountInfo.BirthMonth > 0) { Combos[0x14].Combo->Select(AccountInfo.BirthMonth - 1); } else { Combos[0x14].Combo->Select(0); } Add_Combo(0x15, "COMBO_DAY", 2, 5);
				Fill_Day_Combo();
				if (AccountInfo.BirthDay > 0) { Combos[0x15].Combo->Select(AccountInfo.BirthDay - 1); } else { Combos[0x15].Combo->Select(0); }
				Add_Button(0x17, "RADIO_MALE", 0, 0, 1, false);
				Add_Button(0x18, "RADIO_FEMALE", 0, 0, 1, false);
				Select_Radio((AccountInfo.Gender != 0) + 0x17);
				Add_Combo(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (AccountInfo.Country.size() != 0) {
					Combos[0x19].Combo->Select_By_Text(AccountInfo.Country.c_str());
				} else {
					Combos[0x19].Combo->Select_By_Text(DefaultCountry);
				}
				Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_C1",0,0,0);
				Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_C1",0,0,0);
				Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_C1",0,0,0);
				if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG8")) {
					CharacterView->Get_Unknown198()->Start_Tutorial("REG8", false);
					TutorialManagerClass::Get_Instance()->Set_Completed("REG8");
				}
				if (AccountInfo.Email.empty()) {
					Set_Focus(0x13, true);
				}
			}
			break;
		case 0xF:
			Add_Button(1, "RADIO_YES1", 0, 0, 1, false);
			Add_Button(2, "RADIO_NO1", 0, 0, 1, false);
			Select_Radio(AccountInfo.EaEmailFlag ? 1 : 2);
			Add_Button(3, "RADIO_YES2", 0, 0, 2, false);
			Add_Button(4, "RADIO_NO2", 0, 0, 2, false);
			Select_Radio(AccountInfo.ThirdPartyShareFlag ? 3 : 4);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_C2",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_C2",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_C2",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG9")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG9", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG9");
			}
			break;
		case 16:
			Add_Text_Field(0x13,"ENTRY_PARENT","ENTRY_PARENT_RG_C3",0x28,AccountInfo.ParentalEmail.c_str(),0,0, EmailFlags,Unknown_B85ED0);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_C3",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_C3",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_C3",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG10")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG10", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG10");
			}
			if (AccountInfo.ParentalEmail.empty()) {
				Set_Focus(0x13, true);
			}
			break;
		case 0x11:
			Add_Text_Field(0x2B, "ENTRY_CODE", "ENTRY_CODE_RG_E1", 0x13, RegistrationCode.c_str(), 0x2B, 0, SerialCodeFlags, 0);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_E1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_E1",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_E1",0,0,0);
			Set_Button_Hidden(7, AccountSubmitted);
			if (RegistrationCode.size() == 0 || AccountSubmitted) {
				Set_Focus(0x2B, true);
			}
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG11")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG11", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG11");
			}
			break;
		case 0x14:
			Add_Text_Field(0x2B, "ENTRY_CODE", "ENTRY_CODE_RG_K1", 0x13, GameTimeCode.c_str(), 0x2B, 0, SerialCodeFlags, 0);
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_K1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_K1",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_K1",0,0,0);
			if (GameTimeCode.size() == 0 || AccountSubmitted) {
				Set_Focus(0x2B, true);
			}
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG12")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG12", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG12");
			}
			break;
		case 0xC:
			{

				Add_Text_Field(0x1a,"ENTRY_NAME","ENTRY_FIRSTNAME_RG_D3",0x32,BillingInfo.Unknown04.c_str(),0x1b,0, FullNameEditFlags,0);
				Add_Text_Field(0x1b,"ENTRY_LASTNAME","ENTRY_LASTNAME_RG_D3",0x32,BillingInfo.Unknown14.c_str(),0x1c,0, FullNameEditFlags,0);
				Add_Text_Field(0x1c,"ENTRY_ADDRESS1","ENTRY_ADDRESS1_RG_D3",0x32,BillingInfo.Unknown24.c_str(),0x1d,0, AddressEntryFlags,Unknown_B85ED4);
				Add_Text_Field(0x1d,"ENTRY_ADDRESS2","ENTRY_ADDRESS2_RG_D3",0x32,BillingInfo.Unknown34.c_str(),0x1e,0, AddressEntryFlags,Unknown_B85ED4);
				Add_Text_Field(0x1e,"ENTRY_CITY","ENTRY_CITY_RG_D3",0x32,BillingInfo.Unknown44.c_str(),0x1f,0, CityEditFlags,0);
				Add_Text_Field(0x1f,"ENTRY_STATE","ENTRY_STATE_RG_D3",2,BillingInfo.Unknown54.c_str(),0x20,0,StateCodeFlags, 0);
				Add_Text_Field(0x20,"ENTRY_ZIP","ENTRY_ZIP_RG_D3",10,BillingInfo.PostalCode.c_str(),0x21,0,ZipCodeEntryFlags, Unknown_B85ED8);
				Add_Text_Field(0x21,"ENTRY_PHONE","ENTRY_PHONE_RG_D3",0xf,BillingInfo.Phone.c_str(),0x23,0, PhoneEntryFlags,Unknown_B85ECC);
				Add_Text_Field(0x23,"ENTRY_CARDNUMBE","ENTRY_CARD_RG_D3",0x10,BillingInfo.UnknownA8.c_str(),0,0, CardNumberFlags,0);
				Add_Combo(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (!BillingInfo.Country.empty()) {
					Combos[0x19].Combo->Select_By_Text(BillingInfo.Country.c_str());
					Combos[0x19].Combo->Enable(0);
				} else if (AccountInfo.Country.size() != 0) {
					Combos[0x19].Combo->Select_By_Text(AccountInfo.Country.c_str());
					Combos[0x19].Combo->Enable(0);
				} else {
					Combos[0x19].Combo->Select_By_Text(DefaultCountry);
				}


				Add_Combo(0x22, "COMBO_CARDTYPE", 0x13, 4);
				Fill_Card_Type_Combo();
				Combos[0x22].Combo->Select(0);
				{
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = std::find_if(CardTypes.begin(), CardTypes.end(), RegistrationCardTypeMatchStruct(BillingInfo.Unknown94));  // NAME 2 builder [entry]: the chosen type in the card type list
					if (entry != CardTypes.end()) {
						Combos[0x22].Combo->Select(entry - CardTypes.begin());
					}
				}






				Add_Combo(0x14, "COMBO_MONTH", 4, 5);
				Combos[0x14].Combo->Add_Items(RegistrationMonths);
				if (BillingInfo.ExpireMonth > 0) { Combos[0x14].Combo->Select(BillingInfo.ExpireMonth - 1); } else { Combos[0x14].Combo->Select(0); }
				Add_Combo(0x16, "COMBO_YEAR", 5, 5);
				Fill_Year_Combo(Today.tm_year + 1900, Today.tm_year + 1910);
				if (BillingInfo.ExpireYear > 0) { char buffer[6];	// NAME 2 builder
					_snprintf(buffer, 5, "%d", BillingInfo.ExpireYear);
					Combos[0x16].Combo->Select_By_Text(buffer);
				} else {
					Combos[0x16].Combo->Select(0);
				}
				if (IsTrial) Set_Wrap_Text("WRAP_LABEL_TEXT_RG_D3", "The information below is for Identification/Age verification purposes only.  YOU WILL NOT BE BILLED!"); else Set_Wrap_Text("WRAP_LABEL_TEXT_RG_D3", "\nPlease enter your billing information below.");
				Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_D3",0,0,0);
				Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_D3",0,0,0);
				Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_D3",0,0,0);
				Set_Button_Hidden(7, AccountSubmitted);
				if (!IsTrial) {
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG13")) {
						CharacterView->Get_Unknown198()->Start_Tutorial("REG13", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("REG13");
					}
				}
				if (BillingInfo.Unknown04.empty()) {
					Set_Focus(0x1A, true);
				}
			}
			break;




































































































































		case 0xD:
			{

				Add_Text_Field(0x1a,"ENTRY_NAME","ENTRY_FIRSTNAME_RG_D4",0x32,BillingInfo.Unknown04.c_str(),0x1b,0, FullNameEditFlags,0);
				Add_Text_Field(0x1b,"ENTRY_LASTNAME","ENTRY_LASTNAME_RG_D4",0x32,BillingInfo.Unknown14.c_str(),0x1c,0, FullNameEditFlags,0);
				Add_Text_Field(0x1c,"ENTRY_ADDRESS1","ENTRY_ADDRESS1_RG_D4",0x32,BillingInfo.Unknown24.c_str(),0x1d,0, AddressEntryFlags,Unknown_B85ED4);
				Add_Text_Field(0x1d,"ENTRY_ADDRESS2","ENTRY_ADDRESS2_RG_D4",0x32,BillingInfo.Unknown34.c_str(),0x1e,0, AddressEntryFlags,Unknown_B85ED4);
				Add_Text_Field(0x1e,"ENTRY_CITY","ENTRY_CITY_RG_D4",0x32,BillingInfo.Unknown44.c_str(),0x1f,0, CityEditFlags,0);
				Add_Text_Field(0x1f,"ENTRY_STATE","ENTRY_STATE_RG_D4",0x14,BillingInfo.Unknown54.c_str(),0x20,0, ProvinceFlags,0);
				Add_Text_Field(0x20,"ENTRY_ZIP","ENTRY_ZIP_RG_D4",10,BillingInfo.PostalCode.c_str(),0x21,0,PostalCodeFieldFlags, Unknown_B85ED8);
				Add_Text_Field(0x21,"ENTRY_PHONE","ENTRY_PHONE_RG_D4",0xf,BillingInfo.Phone.c_str(),0x23,0, PhoneEntryFlags,Unknown_B85ECC);
				Add_Text_Field(0x23,"ENTRY_CARDNUMBE","ENTRY_CARD_RG_D4",0x14,BillingInfo.UnknownA8.c_str(),0x25,0, CardNumberFlags,0);
				Add_Text_Field(0x25,"ENTRY_MONTH","ENTRY_MONTH_RG_D4",2,BillingInfo.StartMonth.c_str(),0x26,0,ExpiryDateFlags, 0);
				Add_Text_Field(0x26,"ENTRY_YEAR","ENTRY_YEAR_RG_D4",4,BillingInfo.StartYear.c_str(),0x24,0,ExpiryDateFlags,0);
				Add_Text_Field(0x24,"ENTRY_ISSUER","ENTRY_ISSUER_RG_D4",2,BillingInfo.Issuer.c_str(),0,0,IssueNumberInputFlags, 0);
				Add_Combo(0x19, "COMBO_COUNTRY", 0x2C, 7);
				Fill_Country_Combo();
				if (!BillingInfo.Country.empty()) { Combos[0x19].Combo->Select_By_Text(BillingInfo.Country.c_str()); Combos[0x19].Combo->Enable(0); }
				else if (AccountInfo.Country.size() != 0) { Combos[0x19].Combo->Select_By_Text(AccountInfo.Country.c_str()); Combos[0x19].Combo->Enable(0); }
				else { G_ASSERT(0);
					Combos[0x19].Combo->Select_By_Text(DefaultCountry); Combos[0x19].Combo->Enable(0); }








				Add_Combo(0x22, "COMBO_CARDTYPE", 0x13, 4);
				Fill_Card_Type_Combo();
				Combos[0x22].Combo->Select(0);
				{
					std::vector<RegistrationUnknown5A8Struct>::iterator entry = std::find_if(CardTypes.begin(), CardTypes.end(), RegistrationCardTypeMatchStruct(BillingInfo.Unknown94));  // NAME 2 builder [entry]: the chosen type in the card type list
					if (entry != CardTypes.end()) {
						Combos[0x22].Combo->Select(entry - CardTypes.begin());
					}
				}






				Add_Combo(0x14, "COMBO_MONTH", 4, 5);
				Combos[0x14].Combo->Add_Items(RegistrationMonths);
				if (BillingInfo.ExpireMonth > 0) { Combos[0x14].Combo->Select(BillingInfo.ExpireMonth - 1); } else { Combos[0x14].Combo->Select(0); }
				Add_Combo(0x16, "COMBO_YEAR", 5, 5);
				Fill_Year_Combo(Today.tm_year + 1900, Today.tm_year + 1910);
				if (BillingInfo.ExpireYear > 0) { char buffer[6];	// NAME 2 builder
					_snprintf(buffer, 5, "%d", BillingInfo.ExpireYear);
					Combos[0x16].Combo->Select_By_Text(buffer);
				} else {
					Combos[0x16].Combo->Select(0);
				}
				if (IsTrial) Set_Wrap_Text("WRAP_LABEL_TEXT_RG_D4", "The information below is for Identification/Age verification purposes only.  YOU WILL NOT BE BILLED!"); else Set_Wrap_Text("WRAP_LABEL_TEXT_RG_D4", "\nPlease enter your billing information below.");
				Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_D4",0,0,0);
				Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_D4",0,0,0);
				Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_D4",0,0,0);
				Set_Button_Hidden(7, AccountSubmitted);
				if (!IsTrial) {
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG13")) {
						CharacterView->Get_Unknown198()->Start_Tutorial("REG13", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("REG13");
					}
				}
				if (BillingInfo.Unknown04.empty()) {
					Set_Focus(0x1A, true);
				}
			}
			break;
		case 0xB:
			Add_Combo(0x2A, "COMBO_OPTION", 0x14, min(5, (int)Plans.size()));
			Fill_Payment_Combo();
			Combos[0x2A].Combo->Select(PaymentIndex);
			PaymentType = PaymentTypes[PaymentIndex];
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_D1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_D1",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_D1",0,0,0);
			Set_Wrap_Text("WRAP_EXPLAIN_TEXT_RG_D1", PaymentTypeTexts[PaymentType]);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG14")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG14", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG14");
			}
			break;
		case 0xE:
			Add_Combo(0x29, "COMBO_OPTION", 0x2D, min(5, (int)Plans.size()));
			Fill_Pricing_Combo();
			Combos[0x29].Combo->Select(PlanIndex);
			SelectedPlan = Plans[PlanIndex];
			Set_Wrap_Text("WRAP_LABEL_DESC_RG_F1", SelectedPlan.Unknown34.c_str());
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_F1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_F1",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_F1",0,0,0);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG15")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG15", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG15");
			}
			break;
		case 0x12:
			Add_Button(0x2d,"LEFT_BUTTON","LEFT_BUTTON_RG_G1",0,0,0);
			Add_Button(6,"RIGHT_BUTTON","RIGHT_BUTTON_RG_G1",0,0,0);
			Add_Button(7,"MIDDLE_BUTTON","MIDDLE_BUTTON_RG_G1",0,0,0);
			if (!IsTrial) {
				if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG16")) {
					CharacterView->Get_Unknown198()->Start_Tutorial("REG16", false);
					TutorialManagerClass::Get_Instance()->Set_Completed("REG16");
				}
			} else {
				Set_Wrap_Text("WRAP_LABEL_RG_G1", "We are ready to activate your Trial Subscription.\n\nClick the NEXT button to proceed.");
			}
			break;
		case 0x13:
			Save_Registration();
			if (GameTimeMode) {
				Set_Wrap_Text("WRAP_LABEL_TEXT_RG_I1", "Your GameTime Code has been applied to your Account.\n\nClick \"Go Play!\" to log into Earth & Beyond!");
			}
			Add_Button(6, "MIDDLE_BUTTON", "MIDDLE_BUTTON_RG_I1", 0, 0, false);
			if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG17")) {
				CharacterView->Get_Unknown198()->Start_Tutorial("REG17", false);
				TutorialManagerClass::Get_Instance()->Set_Completed("REG17");
			}
			break;
		case 0x15:
			BrowserDelayFrames = 10;
			Add_Button(7, "MIDDLE_BUTTON", "MIDDLE_BUTTON_RG_X2", 0, 0, false);
			break;
		case 0x16:
			WaitAnimation = new HAnimComboClass(1);
			WaitMotion = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("RG_X1.RG_X1a"));
			WaitAnimation->Set_Motion(0, WaitMotion.Peek());
			WaitAnimation->Set_Weight(0, 1.0f);
			DialogRenderObj->Set_Animation(WaitAnimation);
			break;
		case 0x17:
			Add_Button(0x2D, "LEFT_BUTTON", "LEFT_BUTTON_RG_X3", 0, 0, false);
			Add_Button(6, "RIGHT_BUTTON", "RIGHT_BUTTON_RG_X3", 0, 0, false);
			break;
	}
	InterfaceMemberClass::Activate();
	Activate();
	TheDX8MeshRenderer.Invalidate();
}










































// @0x5F84E0
void RegistrationInterface::Set_Wrap_Text(const char *name, const char *text)
{
	FontGroup *font = TheFontManager->Find(DialogRenderObj.Peek());  // NAME 2 builder
	if (font) {
		font->Unknown_6D0A70(name, text);
	}
}

// @0x5F8520
void RegistrationInterface::Set_Label_Text(const char *name, const char *text)
{
	FontSys *style = TheFontManager->Get_Style(name, DialogRenderObj.Peek());
	if (style) {
		style->Change_Text(text, 0);
	}
}

// @0x5F8560 (0x5F86F0, 0x5F89F0 inlined; 0x5F1A10's case 7 inlines this)
void RegistrationInterface::Go_Back()
{
	if ((State == 1 && GameTimeMode != false) || (State == 0 && RegisterAccountMode != false)
			|| State == 0x17)
		Leave_Registration();
	else {
		Load_Page(Pop_State());
	}
}

















// @0x5F86F0 (0x5F8560 and 0x5F1A10's key 0x2D inline it; its 0x5F2A80 inlined here, a call there)
void RegistrationInterface::Leave_Registration()
{
	Enable_Buttons(false);
	Enable_Combos(false, NULL);
	Flags.WaitForAvatarHidden = true;
	Flags.NextStepPending = true;
	CharacterView->Get_Unknown198()->Stop_Tutorial();
	CharacterView->Unknown_67A8D0(true);
	LoginTask->Go_Next_Step();
}







// @0x5F87D0
void RegistrationInterface::Push_State()
{
	StateHistory.push_back(State);
}

// @0x5F89F0
int RegistrationInterface::Pop_State()
{
	int state = Peek_Previous_State();	// NAME 2 builder
	if (!StateHistory.empty())	// unbraced !empty() matches the client's 0x5F89F0 inlining depth and budget in 0x5FBD30 and 0x600000
		StateHistory.pop_back();
	return(state);
}


// @0x5F8A90
int RegistrationInterface::Peek_Previous_State()
{
	return(StateHistory.size() ? StateHistory.back() : 0);
}




// @0x5F8AD0 (0x5F8CD0 inlined twice: six operator[]; 0x5F1A10's key 0x2F inlines this)
void RegistrationInterface::Focus_Next_Field()
{
	if (TextFields[FocusedField].NextId != 0) {
		TextFields[FocusedField].Gadget->Activate(false);
		Set_Focus(TextFields[FocusedField].NextId, true);
	} else {
		Set_Focus(FocusedField, false);
	}
}













// @0x5F8CD0 (0x5F1A10's focus keys and key 0x30 inline it with on = true)
void RegistrationInterface::Set_Focus(int id, bool on)
{
	if (FocusedField != id && FocusedField != 0) {
		TextFields[FocusedField].Gadget->Activate(false);
	}
	if (id != 0) {
		TextFields[id].Gadget->Activate(on);
	}
	FocusedField = on ? id : 0;
}



// @0x5F8DB0
void RegistrationInterface::Enable_Privacy_Button(bool enable)
{
	RenderObjClass *frame = CharacterView->Peek_Model();	// NAME 2 builder
	RenderObjClass *button = frame->Get_Sub_Object_By_Name("Button_Privacy");
	FontSys *style = TheFontManager->Get_Style("BUTTON_PRIVACY_RG_FRAME", frame);
	if (enable) {
		button->Set_Hidden(0);
		if (style) {
			style->IsMouseEnabled = true;
			style->Set_Animation_Hidden(0);
			style->Set_Hidden_If_Shown(0);
			style->Set_Hidden(0);
		}
	} else {
		button->Set_Hidden(1);
		if (style) {
			style->IsMouseEnabled = false;
			style->Set_Animation_Hidden(1);
			style->Set_Hidden_If_Shown(1);
			style->Set_Hidden(1);
		}
	}
	button->Release_Ref();
}

// @0x5F8EA0
bool RegistrationInterface::Is_Valid_Date(int month, int day, int year)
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
		if (day < 1) {
			valid = false;
		} else if (day > days) {
			valid = false;
		}
	}
	return(valid);
}
// @0x5F8F60
bool RegistrationInterface::Is_Valid_Email(const char *text)
{
	if (text && strlen(text) != 0) {
		if (strchr(text, '@') && strchr(text, '.')) {
			return(true);
		}
	}
	return(false);
}

// @0x5F8FD0
void RegistrationInterface::Load_Reg_Data()
{
	INIClass ini(RegDataFile);
	ini.Get_String(RegServerUrl, "Connection", "regserverurl", "");
	ini.Get_String(RegServerPage, "Connection", "regserverpage", "");
	ini.Get_String(RegServerVersion, "Connection", "regserverver", "");
	ini.Get_String(DefaultCountry, "Settings", "defaultcountry", "");
	ini.Get_String(DefaultCountry, "Countries", DefaultCountry, "");
	ini.Get_String(CsrPhone, "Settings", "csrphone", "");
	int count = ini.Entry_Count("Countries");
	int i;
	for (i = 0; i < count; i++) {
		StringClass country;
		char key[15];
		_snprintf(key, 15, "country%03d", i);
		ini.Get_String(country, "Countries", key, "");
		Countries.push_back(country);
	}
	int numprefixes = ini.Get_Int("CardPrefixes", "numprefixes", 0);
	CardPrefixes.clear();
	for (i = 0; i < numprefixes; i++) {
		StringClass prefix;
		char key[15];
		_snprintf(key, 15, "card%02dprefix", i);
		ini.Get_String(prefix, "CardPrefixes", key, "");
		RegistrationCardPrefixStruct entry;
		entry.Prefix = prefix;
		_snprintf(key, 15, "card%02did", i);
		entry.Id = ini.Get_Int("CardPrefixes", key, 0);
		CardPrefixes.push_back(entry);
	}
}

// Inferred from five registration reads. An out-of-range index returns zero. A valid empty item still goes through atoi.
static inline int Selected_Number(ComboboxInterface *box) { return((box->Selected < box->Items.size()) ? atoi(box->Items[box->Selected].c_str()) : 0); }	// NAME 2 builder [box 2]; was Selected_Year
// @0x5F9460
void RegistrationInterface::Fill_Day_Combo()
{
	int month = Combos[0x14].Combo->Get_Selected();	// NAME 2 builder: the month combo's selected index (0-based, DaysInMonth's)
	int day = Combos[0x15].Combo->Get_Selected();	// NAME 2 builder: the day combo's selected index
	int days = DaysInMonth[month];
	int year = Selected_Number(Combos[0x16].Combo);	// NAME 2 builder: the selected year
	if (month == 1 && Is_Valid_Date(2, 29, year)) {
		days = 29;
	}
	ComboboxInterface *days_box = Combos[0x15].Combo;  // NAME 2 builder [days_box 2]
	days_box->Clear_Items();
	char text[5];
	for (int i = 1; i <= days; i++) {
		_snprintf(text, sizeof(text), "%02d", i);
		days_box->Add_Item(text);
	}
	Combos[0x15].Combo->Select(day);
}

// @0x5F9700
void RegistrationInterface::Fill_Country_Combo()
{
	for (std::vector<StringClass>::iterator it = Countries.begin(); it != Countries.end(); it++) {	// NAME 2 builder
		Combos[0x19].Combo->Add_Item(*it);
	}
}

// @0x5F98C0
void RegistrationInterface::Fill_Year_Combo(int from, int to)
{
	for (int i = from; i <= to; i++) {
		char text[6];
		_snprintf(text, sizeof(text), "%d", i);
		Combos[0x16].Combo->Add_Item(text);
	}
}

// @0x5F9A90
void RegistrationInterface::Fill_Card_Type_Combo()
{
	for (std::vector<RegistrationUnknown5A8Struct>::iterator it = CardTypes.begin(); it != CardTypes.end(); it++) {	// NAME 2 builder
		Combos[0x22].Combo->Add_Item((*it).Unknown04.c_str());
	}
}

// @0x5F9C90
void RegistrationInterface::Fill_Pricing_Combo()
{
	for (std::vector<RegistrationUnknown578Struct>::iterator it = Plans.begin(); it != Plans.end(); it++) {	// NAME 2 builder
		if (std::find((*it).PaymentTypes.begin(), (*it).PaymentTypes.end(), PaymentType) != (*it).PaymentTypes.end()) {
			Combos[0x29].Combo->Add_Item((*it).Unknown24.c_str());
		}
	}
}








































































































































































































// @0x5F9EB0
void RegistrationInterface::Fill_Payment_Combo()
{
	for (std::vector<PaymentTypeEnum>::iterator it = PaymentTypes.begin(); it != PaymentTypes.end(); it++) {  // NAME 1 neutral
		const char *typetext = PaymentTypeNames[*it];
		G_ASSERT(typetext);
		Combos[0x2A].Combo->Add_Item(typetext);
	}
}


// @0x5FA0B0
void RegistrationInterface::Filter_Pricing_Plans()
{
	Plans = Subs->Unknown_7D3570();
	PaymentTypes.clear();
	std::sort(Plans.begin(), Plans.end());
	std::vector<RegistrationUnknown578Struct>::iterator it = Plans.begin();	// NAME 2 builder
	IsTrial = false;
	while (it != Plans.end()) {
		bool found = false;
		if ((*it).Unknown10 == ProductTrial && (!IsEntitled || RegisterAccountMode)) {
			IsTrial = true;
			SelectedPlan = *it;
			PaymentType = 1;
			return;
		}
		if ((*it).Unknown10 == ProductEB) {
			for (std::vector<PaymentTypeEnum>::iterator type = (*it).PaymentTypes.begin(); type != (*it).PaymentTypes.end(); type++) {  // NAME 2 builder
				if (PaymentTypeNames[*type]) {
					if (std::find(PaymentTypes.begin(), PaymentTypes.end(), *type) == PaymentTypes.end()) {
						if (*type == 3) {
							GameTimePlan = *it;
						}
						PaymentTypes.push_back(*type);
					}
					found = true;
				}
			}
		}
		if (!found) {
			it = Plans.erase(it);
		} else {
			it++;
		}
	}
	if (PaymentTypes.size() != 0) {
		PaymentTypes.push_back(PAYMENT_CHECK);
	}
}

// @0x5FA5F0
void RegistrationInterface::Select_Code_Plan()
{
	CodePlans = Subs->Unknown_7D3570();
	std::sort(CodePlans.begin(), CodePlans.end());
	CodePlan = CodePlans[0];
}

// @0x5FA900 (0x5FAFF0 inlined at its three wait texts, the bytes of its body)
bool RegistrationInterface::Submit_Registration()
{
	AccountSubmitted = true;
	if (GameTimeMode) {
		StatusIndex = 0xB;
		Show_Wait_Text(this, 0);
		if (Subs->Apply_Pricing_Selection(Username.c_str(), Password.c_str(), CodePlan.Unknown00.c_str(), CodePlan.PaymentTypes[0],
				Strip_Dashes(GameTimeCode).c_str(), 0, 0, true, Unknown_BE8AD4)) {
			Show_Wait_Page("Registering GameTime...");


			CharacterView->Get_Unknown198()->Stop_Tutorial();
			return true;
		}
	} else {
		StatusIndex = 8;
		if (!IsExistingAccount && !AccountCreated) {
			if (Subs->Unknown_7D4E30(Username.c_str(), Password.c_str(), &AccountInfo,
					UsesAolLogin ? AolPassword.c_str() : 0, true, 0, Unknown_BE8AD4)) {
				Show_Wait_Page("Creating EA Account...");


				CharacterView->Get_Unknown198()->Start_Tutorial("REG21", false);
				return true;
			}
		} else {
			if (AccountInfo.Country.length() == 0) {
				AccountInfo.Country = "US";
			}
			if (Subs->Unknown_7D5600(Username.c_str(), Password.c_str(), &AccountInfo, false, Unknown_BE8AD4)) {
				Show_Wait_Page("Updating EA Account...");


				CharacterView->Get_Unknown198()->Start_Tutorial("REG21", false);
				return true;
			}
		}
	}
	return false;
}

// @0x5FAC90
void RegistrationInterface::Save_Registration()
{
	{
		RegistryClass reg(RegistrationKey, true);
		reg.Set_Bool("Registered", true);
		reg.Set_Bool("Trial", IsTrial);
	}
	RegFlushKey(HKEY_LOCAL_MACHINE);
}

// @0x5FAD50
bool Is_Registered()	// NAME 2 builder
{
	RegistryClass reg(RegistrationKey, true);
	return reg.Get_Bool("Registered", false);
}

// @0x5FADE0
bool Is_Trial_Account()	// NAME 2 builder
{
	RegistryClass reg(RegistrationKey, true);
	return reg.Get_Bool("Trial", false);
}

// @0x5FAE70
bool Is_Registration_Enabled()	// NAME 2 builder
{
	return true;
}

// @0x5FAE90
void __cdecl Show_Wait_Text(RegistrationInterface *self, const char *format, ...)	// NAME 2 builder [self 2, format 2]
{
	char buffer[1024];
	if (format) {
		va_list args;
		va_start(args, format);
		vsprintf(buffer, format, args);
		va_end(args);
		FontManager *fm = TheFontManager;  // NAME 2 builder
		RenderObjClass *font_id = self->DialogRenderObj.Peek();
		FontGroup *font = fm->Find(font_id);  // NAME 2 builder
		if (font) {
			font->Unknown_6D0A70("WRAP_TEXT_MAIN_RG_X1", buffer);
		}
	} else {
		FontManager *fm = TheFontManager;  // NAME 2 builder
		const char *text = StatusStrings[self->StatusIndex];
		FontGroup *font = fm->Find(self->DialogRenderObj.Peek());  // NAME 2 builder
		if (font) {
			font->Unknown_6D0A70("WRAP_TEXT_MAIN_RG_X1", text);
		}
	}
}

// @0x5FAF60
void RegistrationInterface::Set_Progress_Text(int status)
{
	char buffer[1024];
	const char *str = Sub14C.Get_Status_Text(status);	// NAME 2 builder
	_snprintf(buffer, 1024, "%s...", str);
	RenderObjClass *font_id = DialogRenderObj.Peek();
	FontGroup *font = TheFontManager->Find(font_id);  // NAME 2 builder
	if (font) {
		font->Unknown_6D0A70("WRAP_STATUS_TEXT_RG_X1", buffer);
	}
}

// @0x5FAFF0
void RegistrationInterface::Show_Wait_Page(const char *text)
{
	Enable_Privacy_Button(0);
	Load_Page(0x16);
	Show_Wait_Text(this, text);
}

// @0x5FB030
void RegistrationInterface::Open_Web_Page()
{
	int width;
	int height;
	int bits;
	bool windowed;
	WW3D::Get_Device_Resolution(width, height, bits, windowed);
	RenderObjClass *label = DialogRenderObj->Get_Sub_Object_By_Name("LABEL_TEXT");
	Settings_Accessor()->Open_Browser(4, label, NULL);
	LoginTask->Mouse->Unknown_5153B0();
	label->Release_Ref();
}

// 0x5FB1EA checks the last character. 0x5FB22E takes its address from the new end for erase at 0x5FB245.
// @0x5FB0C0
void RegistrationInterface::Format_Code_Field()
{
	if (State != 0x11 && State != 0x14) {
		return;
	}
	TextGadgetClass *gadget = TextFields[0x2B].Gadget;	// NAME 2 builder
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
		if (number.length() != 0 && number.rbegin()[0] == '-') {
			std::string::reverse_iterator last(number.end()); number.erase(&last[0]);  // NAME 2 builder: 0x5FB22E takes end - 1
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
bool RegistrationInterface::Contains_Comma(const char *test)
{
	FAIL_IF(!test || *test == '\0') return false;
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
void __cdecl Show_Message_Box(RegistrationInterface *self, const char *format, ...)	// NAME 2 builder [self 2, format 2]
{
	char buffer[1024];
	if (format) {
		va_list args;
		va_start(args, format);
		vsprintf(buffer, format, args);
		va_end(args);
		self->CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
	} else {
		_snprintf(buffer, 1024, "%s\n(%d)", self->ReplyError.Unknown14.c_str(), self->ReplyError.Unknown10);
		self->CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
	}
}

// @0x5FB890
void RegistrationInterface::Show_Server_Error()
{
	char buffer[1024];
	if (ReplyError.Unknown10 != -1) {
		_snprintf(buffer, 1024, "%s\n(%d)", RegistrationServerError, ReplyError.Unknown10);
	} else {
		_snprintf(buffer, 1024, "%s", RegistrationServerError);
	}
	CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, buffer, 0x140, 0, 0);
}

// @0x5FB950
void RegistrationInterface::Unknown_5F00E0()
{
	if (State == 0x16) {
		Set_Progress_Text(Sub14C.Slot11());
	}
}


// 0x5F8560 inlined as the client (its nested map begin 0x606960, operator++(int) 0x604DF0, copy 0x60A060 and _Destroy 0x605950 out of line)
// @0x5FB9F0
void RegistrationInterface::On_Error()
{
	ReplyError = Subs->Unknown_7D1AC0();
	if (ReplyError.Unknown10 == -1) {
		Show_Server_Error();
	} else {
		CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, ReplyError.Unknown14.c_str(), 0x140, 0, 0);
	}
	Go_Back();
}












































// @0x5FBD30
void RegistrationInterface::Go_Next()
{


	char *password;
	char *retype;
	switch (State) {
		case 0x17:
			Load_Page(0);
			break;
		case 0:
		{
			int selected = Get_Selected_Radio(1);	// NAME 2 builder






			AccountChoice = selected;
			IsExistingAccount = false;
			IsEntitled = false;
			IsTrial = false;
			IsSuspended = false;
			HasActiveCoupon = false;
			IsBetaAccount = false;
			HasFullBundle = false;
			switch (AccountChoice) {
				case 1:
					IsNewAccount = false;
					Load_Page(1);
					break;
				case 2:
					IsNewAccount = true;
					Load_Page(2);
					break;
				case 5:
					IsNewAccount = true;
					Load_Page(6);
					break;
			}
			break;
		}
		case 6:
		{
			int selected = Get_Selected_Radio(1);	// NAME 2 builder






			ForgotChoice = selected;
			switch (ForgotChoice) {
				case 8: Push_State(); Load_Page(7); break;
				case 9: Push_State(); Load_Page(8); break;
			}



			break;
		}
		case 7:
		{
			char *email = TextFields[0x13].Gadget->Get_String();  // NAME 2 builder
			ForgotEmail = email;
			delete email;
			if (!Is_Valid_Email(ForgotEmail.c_str())) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid E-Mail address.", 0x140, 0, 0);
				break;
			}
			StatusIndex = 0xD;
			Show_Wait_Page("Requesting Member Names...");


			Show_Wait_Text(this, NULL);
			if (Subs->Send_Screenname(ForgotEmail.c_str(), Unknown_BE8AD4)) {
				return;
			}
			Show_Server_Error();





			Go_Back();





			return;
		}
		case 8:
		{
			char *username = TextFields[10].Gadget->Get_String();  // NAME 2 builder
			ForgotUsername = username;
			delete username;
			ForgotUsername = Strip_Spaces(ForgotUsername);
			if (ForgotUsername.size() < 4) {
				Show_Message_Box(this, "Please enter a valid Username.\nUsernames must be at least %d characters long.", 4);
				return;
			}
			StatusIndex = 0xE;
			Show_Wait_Page("Requesting Member Password...");


			Show_Wait_Text(this, NULL);
			if (Subs->Send_Password(ForgotUsername.c_str(), Unknown_BE8AD4)) {
				return;
			}
			Show_Server_Error();





			Go_Back();




			return;
		}
		case 1:
		{
			char *username = TextFields[10].Gadget->Get_String();  // NAME 2 builder
			char *password = TextFields[0xB].Gadget->Get_String();  // NAME 2 builder
			Username = username;
			Password = password;
			delete username;
			delete password;
			Username = Strip_Spaces(Username);
			if (Username.size() < 4 || Password.size() < 4) {
				Show_Message_Box(this, "Please enter a valid Username and Password.\nUsernames must be at least %d characters long.\nPasswords must be at least %d characters long.", 4, 4);
				break;
			}
			if (Contains_Comma(Password.c_str())) {
				AccountSiteBoxUp = true;
				CharacterView->Get_Unknown34()->Unknown_588A70("YES_NO", 0, "EA.COM Accounts may no longer have commas within them.  If your password contains a comma, clicking 'Yes' will take you to the EA.COM Account page where you can change your password.  If you entered a comma by mistake, Clicking 'No' will let you reenter your password.\n\nDoes your password contain a comma?", 0x140, 0, 0);
				return;
			}
			Push_State();
			IsEntitled = false;
			IsTrial = false;
			IsSuspended = false;
			HasGameAccess = false;
			HasActiveCoupon = false;
			StatusIndex = 1;
			Show_Wait_Page("Validating login information...");


			Show_Wait_Text(this, NULL);
			if (Subs->Unknown_7D47F0(Username.c_str(), Password.c_str(), NULL, Unknown_BE8AD4)) {
				return;
			}
			Show_Server_Error();




			Go_Back();








			return;
		}
		case 3:
		{
			char *username = TextFields[10].Gadget->Get_String();  // NAME 2 builder
			char *password = TextFields[0xB].Gadget->Get_String();  // NAME 2 builder
			char *retype = TextFields[0xC].Gadget->Get_String();  // NAME 2 builder
			Username = username;
			Password = password;
			RetypedPassword = retype;
			delete username;
			delete password;
			delete retype;
			Username = Strip_Spaces(Username);
			if (Username.size() < 4 || Password.size() < 4) {
				Show_Message_Box(this, "Please enter a valid Username and Password.\nUsernames must be at least %d characters long.\nPasswords must be at least %d characters long.", 4, 4);
				break;
			}
			if (Password != RetypedPassword) {
				Show_Message_Box(this, "The Passwords you entered do not match.");
				return;
			}
			Push_State();
			if (AccountSubmitted) {
				if (Submit_Registration()) {
					return;
				}
				Show_Server_Error();





				Go_Back();






				return;
			}
			Load_Page(10);
			return;
		}
		case 4:
		{
			char *username = TextFields[10].Gadget->Get_String();  // NAME 2 builder
			char *password = TextFields[0xB].Gadget->Get_String();  // NAME 2 builder
			Username = username;
			AolPassword = password;
			delete username;
			delete password;
			Username = Strip_Spaces(Username);
			if (Username.size() < 4 || AolPassword.size() < 4) {
				Show_Message_Box(this, "Please enter a valid Username and Password.\nUsernames must be at least %d characters long.\nPasswords must be at least %d characters long.", 4, 4);
				break;
			}
			StatusIndex = 0xC;
			if (Subs->Auth_AOL_Screen_Name(Username.c_str(), AolPassword.c_str(), Unknown_BE8AD4)) {
				Push_State();
				Show_Wait_Page("Validating AOL Login Information...");


				return;
			}
			Show_Server_Error();




			Go_Back();








			return;
		}
		case 5:
			password = TextFields[0xB].Gadget->Get_String();
			retype = TextFields[0xC].Gadget->Get_String();
			Password = password;
			RetypedPassword = retype;
			delete password;
			delete retype;
			if (Username.size() < 4 || Password.size() < 4) {
				Show_Message_Box(this, "Please enter a valid Username and Password.\nUsernames must be at least %d characters long.\nPasswords must be at least %d characters long.", 4, 4);
				break;
			}
			if (Password != RetypedPassword) {
				Show_Message_Box(this, "The Passwords you entered do not match.");
				return;
			}
			IsExistingAccount = false;

			Load_Page(10);
			return;


		case 2:
		{
			Push_State();
			int selected = Get_Selected_Radio(1);  // NAME 2 builder: selected button in group 1
			if (selected == 1) {
				UsesAolLogin = true;
				Load_Page(4);
				return;
			}



			UsesAolLogin = false;
			Load_Page(3);
			break;
		}
		case 9:
		{
			UsesAolLogin = false;
			int selected = Get_Selected_Radio(1);	// NAME 2 builder
			if (selected == 0x12) {
				Push_State();
				Load_Page(3);
				return;
			}






			Username = AccountInfo.Unknown00[selected - 0xD];
			Username = Strip_Spaces(Username);
			if (Submit_Registration()) {
				return;
			}
			Show_Server_Error();





			Go_Back();








			break;
		}
		case 10:
		{
			char *email = TextFields[0x13].Gadget->Get_String();  // NAME 2 builder
			int month = Combos[0x14].Combo->Get_Selected() + 1;	// NAME 2 builder
			int day = Selected_Number(Combos[0x15].Combo);	// NAME 2 builder: the day combo's number

			int year = Selected_Number(Combos[0x16].Combo);	// NAME 2 builder: the year combo's number

			int selected = Get_Selected_Radio(1);	// NAME 2 builder






			int flag = (selected == 0x18);  // NAME 2 builder: choice from group 1
			int this_year = (Today.tm_year - year) + 1900;  // NAME 2 builder: calendar year minus birth year
			std::string country(Combos[0x19].Combo->Get_Selected_Text());	// NAME 2 builder
			if (this_year == 0 || !Is_Valid_Date(month, day, year)) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid birth date.", 0x140, 0, 0);
			} else if (country.size() == 0) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please select a country.", 0x140, 0, 0);
			} else if (!Is_Valid_Email(email)) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid E-Mail address.", 0x140, 0, 0);
			} else {
				AccountInfo.BirthDay = day;
				AccountInfo.BirthMonth = month;
				AccountInfo.BirthYear = year;
				AccountInfo.Country = country.substr(0, 2);
				AccountInfo.Email = email;
				AccountInfo.Gender = flag;
				Push_State();
				if (!AccountSubmitted) {
					if (Is_At_Least_Age(month, day, year, 0x12)) {
						Load_Page(0xF);
					} else if (Is_At_Least_Age(month, day, year, 0xD)) {
						Load_Page(0x10);
					} else {
						ExitBoxUp = true;
						CharacterView->Get_Unknown198()->Stop_Tutorial();
						if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG18")) {
							CharacterView->Get_Unknown198()->Start_Tutorial("REG18", false);
							TutorialManagerClass::Get_Instance()->Set_Completed("REG18");
						}
						CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "This registration is not intended for your age group.", 0x140, 0, 0);
					}
				} else if (!Submit_Registration()) {
					Show_Server_Error();





					Go_Back();








				}
			}
			delete email;
			break;
		}
		case 0xF:
		{
			int selected = Get_Selected_Radio(1);	// NAME 2 builder







			AccountInfo.EaEmailFlag = selected == 1;
			selected = Get_Selected_Radio(2);






			AccountInfo.ThirdPartyShareFlag = selected == 3;
			Push_State();
			Load_Page(0x11);
			break;
		}
		case 0xC:
		{
			char *first_name = TextFields[0x1A].Gadget->Get_String();  // NAME 2 builder
			char *last_name = TextFields[0x1B].Gadget->Get_String();  // NAME 2 builder
			char *address = TextFields[0x1C].Gadget->Get_String();  // NAME 2 builder
			char *address2 = TextFields[0x1D].Gadget->Get_String();  // NAME 2 builder
			char *city = TextFields[0x1E].Gadget->Get_String();  // NAME 2 builder
			char *state = TextFields[0x1F].Gadget->Get_String();  // NAME 2 builder
			char *zip = TextFields[0x20].Gadget->Get_String();  // NAME 2 builder
			char *phone = TextFields[0x21].Gadget->Get_String();  // NAME 2 builder
			char *number = TextFields[0x23].Gadget->Get_String();  // NAME 2 builder
			int month = Combos[0x14].Combo->Get_Selected() + 1;	// NAME 2 builder
			int year = Selected_Number(Combos[0x16].Combo);	// NAME 2 builder: the year combo's number

			std::string country(Combos[0x19].Combo->Get_Selected_Text());	// NAME 2 builder
			int type = CardTypes[Combos[0x22].Combo->Get_Selected()].Unknown00;	// NAME 2 builder
			if (strlen(first_name) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid First Name.", 0x140, 0, 0);
			else if (strlen(last_name) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Last Name.", 0x140, 0, 0);
			else if (strlen(address) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Address.", 0x140, 0, 0);
			else if (strlen(city) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid City name.", 0x140, 0, 0);
			else if (strlen(state) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid State.", 0x140, 0, 0);
			else if (strlen(zip) < 3 && country.substr(0, 2) == "US")
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Zip Code.", 0x140, 0, 0);
			else if (strlen(phone) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Phone Number.", 0x140, 0, 0);
			else if (!Is_Valid_Card_Number(number))
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Credit Card Number.", 0x140, 0, 0);
			else if (year < Today.tm_year + 1900 || (month <= Today.tm_mon && year == Today.tm_year + 1900))
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Expiry Date.", 0x140, 0, 0);
			else {
				BillingInfo.Unknown04 = first_name;
				BillingInfo.Unknown14 = last_name;
				BillingInfo.Unknown24 = address;
				BillingInfo.Unknown34 = address2;
				BillingInfo.Unknown44 = city;
				BillingInfo.Unknown54 = state;
				BillingInfo.PostalCode = zip;
				BillingInfo.Phone = phone;
				BillingInfo.UnknownA8 = number;
				BillingInfo.ExpireMonth = month;
				BillingInfo.ExpireYear = year;
				BillingInfo.Country = country.substr(0, 2);
				BillingInfo.Unknown94.Unknown00 = type;
				Push_State();
				if (!AccountSubmitted) {
					Load_Page(0x12);
				} else if (!Submit_Registration()) {
					Show_Server_Error();





					Go_Back();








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
			char *first_name = TextFields[0x1A].Gadget->Get_String();  // NAME 2 builder
			char *last_name = TextFields[0x1B].Gadget->Get_String();  // NAME 2 builder
			char *address = TextFields[0x1C].Gadget->Get_String();  // NAME 2 builder
			char *address2 = TextFields[0x1D].Gadget->Get_String();  // NAME 2 builder
			char *city = TextFields[0x1E].Gadget->Get_String();  // NAME 2 builder
			char *province = TextFields[0x1F].Gadget->Get_String();  // NAME 2 builder
			char *zip = TextFields[0x20].Gadget->Get_String();  // NAME 2 builder
			char *phone = TextFields[0x21].Gadget->Get_String();  // NAME 2 builder
			char *number = TextFields[0x23].Gadget->Get_String();  // NAME 2 builder
			char *issuer = TextFields[0x24].Gadget->Get_String();  // NAME 2 builder
			int start_month = 0;
			int start_year = 0;
			if (TextFields[0x25].Gadget->Get_String() != "") {
				start_month = atoi(TextFields[0x25].Gadget->Get_String());
			}
			if (TextFields[0x26].Gadget->Get_String() != "") {
				start_year = atoi(TextFields[0x26].Gadget->Get_String());
			}
			int month = Combos[0x14].Combo->Get_Selected() + 1;	// NAME 2 builder
			int year = Selected_Number(Combos[0x16].Combo);	// NAME 2 builder: the year combo's number

			std::string country(Combos[0x19].Combo->Get_Selected_Text());	// NAME 2 builder
			int type = CardTypes[Combos[0x22].Combo->Get_Selected()].Unknown00;	// NAME 2 builder
			if (strlen(first_name) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid First Name.", 0x140, 0, 0);
			else if (strlen(last_name) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Last Name.", 0x140, 0, 0);
			else if (strlen(address) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Address.", 0x140, 0, 0);
			else if (strlen(city) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid City name.", 0x140, 0, 0);
			else if (strlen(province) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid State or Province.", 0x140, 0, 0);
			else if (strlen(phone) == 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Phone Number.", 0x140, 0, 0);
			else if (!Is_Valid_Card_Number(number))
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Credit Card Number.", 0x140, 0, 0);
			else if ((start_month < 1 || start_month > 12) && start_month != 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Credit Card Start Month or do not enter anything at all if your credit card does not contain a start date.", 0x140, 0, 0);
			else if ((start_year > 2020 || start_year < 1900) && start_year != 0)
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Credit Card Start Year or do not enter anything at all if your credit card does not contain a start date.", 0x140, 0, 0);
			else if (year < Today.tm_year + 1900 || (month <= Today.tm_mon && year == Today.tm_year + 1900))
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Expiry Date.", 0x140, 0, 0);
			else {
				BillingInfo.Unknown04 = first_name;
				BillingInfo.Unknown14 = last_name;
				BillingInfo.Unknown24 = address;
				BillingInfo.Unknown34 = address2;
				BillingInfo.Unknown44 = city;
				BillingInfo.Unknown54 = province;
				BillingInfo.PostalCode = zip;
				BillingInfo.Phone = phone;
				BillingInfo.UnknownA8 = number;
				BillingInfo.ExpireMonth = month;
				BillingInfo.ExpireYear = year;
				BillingInfo.Country = country.substr(0, 2);
				BillingInfo.Unknown94.Unknown00 = type;
				BillingInfo.Issuer = issuer;
				BillingInfo.StartMonth = TextFields[0x25].Gadget->Get_String();
				BillingInfo.StartYear = TextFields[0x26].Gadget->Get_String();
				Push_State();
				if (!AccountSubmitted) {
					Load_Page(0x12);
				} else if (!Submit_Registration()) {
					Show_Server_Error();
					Go_Back();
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
			char *code = TextFields[0x2B].Gadget->Get_String();  // NAME 2 builder
			RegistrationCode = code;
			delete code;
			if (RegistrationCode.size() != 0xE && RegistrationCode.size() != 0x13) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid Registration Code.", 0x140, 0, 0);
				return;
			}
			if (!AccountSubmitted) {
				StatusIndex = 5;
				if (AccountInfo.Country.empty()) {
					AccountInfo.Country = "US";
				}
				if (Subs->Get_Pricing_Selections_By_Code(Strip_Dashes(RegistrationCode.c_str()).c_str(), AccountInfo.Country.c_str(), Unknown_BE8AD4)) {
					Push_State();
					Show_Wait_Page("Retrieving Pricing Options...");
					return;
				}
				Show_Server_Error(); Go_Back(); return;
			}
			Push_State();
			if (Submit_Registration()) { return; } Show_Server_Error(); Go_Back(); return;
		}
		case 0x14:
		{
			char *code = TextFields[0x2B].Gadget->Get_String();  // NAME 2 builder
			GameTimeCode = code;
			delete code;
			if (GameTimeCode.size() != 0x13) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid GameTime Code.", 0x140, 0, 0);
				return;
			}
			if (!AccountSubmitted) {
				StatusIndex = 7;
				if (AccountInfo.Country.empty()) {
					AccountInfo.Country = "US";
				}
				if (Subs->Get_Pricing_Selections_By_Code(Strip_Dashes(GameTimeCode.c_str()).c_str(), AccountInfo.Country.c_str(), Unknown_BE8AD4)) {
					Push_State();
					Show_Wait_Page("Validating GameTime Code...");
					return;
				}
				Show_Server_Error(); Go_Back(); return;
			}
			Push_State();
			if (!IsExistingAccount) {
				if (Submit_Registration()) { return; } Show_Server_Error(); Go_Back(); return;
			}
			Load_Page(0x12);
			return;
		}
		case 0x12:

			if (Submit_Registration()) {
				return;
			}

			Show_Server_Error();
			Go_Back();
			return;
		case 0xB:
		{
			PaymentIndex = Combos[0x2A].Combo->Get_Selected();
			PaymentType = PaymentTypes[PaymentIndex];
			switch (PaymentType) {
				case 2:
					Push_State();
					Load_Page(0xE);
					break;
				case 3:
					SelectedPlan = GameTimePlan;
					Push_State();
					Load_Page(0x14);
					break;
				case 5:
					CharacterView->Get_Unknown198()->Stop_Tutorial();
					if (!TutorialManagerClass::Get_Instance()->Is_Completed("REG19")) {
						CharacterView->Get_Unknown198()->Start_Tutorial("REG19", false);
						TutorialManagerClass::Get_Instance()->Set_Completed("REG19");
					}
					char message[1024]; _snprintf(message, 1024, "To use your checking account for\npayment please call %s\nand speak to a Customer Service Representative.", CsrPhone);	// NAME 2 builder
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, message, 0x140, 0, 0);
					break;
				default:
					G_ASSERT(0);
					break;
			}
			break;
		}
		case 0xE:
			PlanIndex = Combos[0x29].Combo->Get_Selected();
			SelectedPlan = Plans[PlanIndex];
			Push_State();
			Show_Billing_Page();
			break;
		case 0x10:
		{
			char *email = TextFields[0x13].Gadget->Get_String();  // NAME 2 builder
			if (!Is_Valid_Email(email)) {
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Please enter a valid E-Mail address.", 0x140, 0, 0);
				delete email;
			} else {
				AccountInfo.ParentalEmail = email;
				Push_State();
				if (PaymentType == 3 || IsTrial) {
					Load_Page(0x12);
					delete email;
				} else {
					Show_Billing_Page();
					delete email;
				}
			}
			break;
		}
		case 0x13:
			Enable_Buttons(false);
			Enable_Combos(false, NULL);
			Flags.WaitForAvatarHidden = true;
			Flags.NextStepPending = true;
			CharacterView->Get_Unknown198()->Stop_Tutorial();
			CharacterView->Unknown_67A8D0(true);
			break;
	}
}






// @0x600000
void RegistrationInterface::On_Complete()
{
	RegistrationInterface *registration;	// NAME 2 builder: the complete object in ebp on pricing failure (0x6022A4)

	ReplyError = Subs->Unknown_7D1AC0();
	if (ReplyError.Unknown10 == 99) {
		Show_Server_Error();
		Go_Back();
		return;
	}
	switch (StatusIndex) {
		case 0xD:
			switch (ReplyError.Unknown10) {
				case 0:
					Load_Page(0x18);
					ExitBoxUp = true;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Your Member Names and Passwords have been sent.  Earth & Beyond will now exit to allow you to check your E-Mail.", 0x140, 0, 0);
					break;
				case 0x6B:
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, you have tried too many times.  Please try again later.", 0x140, 0, 0);
					Go_Back();
					break;
				case 0x6C:
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, no Member Names were found for the E-Mail address.  Please double-check the E-Mail address you entered.", 0x140, 0, 0);
					Go_Back();
					break;
				default:
					Show_Server_Error();
					Go_Back();
					break;
			}
			break;
		case 0xE:
			switch (ReplyError.Unknown10) {
				case 0:
					Load_Page(0x18);
					ExitBoxUp = true;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Your Passwords have been sent.\nEarth & Beyond will now exit to allow you to check your E-Mail.", 0x140, 0, 0);
					break;
				case 0x67:
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, that Member Name was not found.  Please double-check the Member Name you entered.", 0x140, 0, 0);
					Go_Back();
					break;
				case 0x6A:
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, you have tried too many times.  Please try again later.", 0x140, 0, 0);
					Go_Back();
					break;
				case 0x6D:
					Show_Server_Error();
					Go_Back();
					break;
				default:
					Show_Server_Error();
					Go_Back();
					break;
			}
			break;
		case 1:
			if (ReplyError.Unknown10 == 0) {
				AccountInfo = Subs->Unknown_7D21C0();
				IsExistingAccount = true;
				if (!GameTimeMode) {
					StatusIndex = 2;
					Show_Wait_Text(this, NULL);
					if (!Subs->Login(Username.c_str(), Password.c_str(), RegistrationGameId, Unknown_BE8AD4)) {
						Show_Server_Error();
						Go_Back();
					}
				} else {
					Load_Page(0x14);
				}

				return;
			}
			IsExistingAccount = false;
			CharacterView->Get_Unknown198()->Start_Tutorial("REG20", false);
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, that Username/Password\ncombination is not valid.", 0x140, 0, 0);
			Go_Back();
			return;
		case 2:
			if (ReplyError.Unknown10 == 0) {
				IsEntitled = true;
				HasGameAccess = true;
				IsSuspended = false;
				HasActiveCoupon = true;
			}
			StatusIndex = 4;
			Show_Wait_Text(this, NULL);
			{
				bool sent = Subs->Unknown_7DA760(Username.c_str(), Password.c_str(), NULL, NULL, Unknown_BE8AD4);  // NAME 2 builder: whether the request started
				if (sent) {
					return;
				}
				Show_Server_Error();
				Go_Back();
				return;
			}
		case 3:
			if (ReplyError.Unknown10 == 0) {
				BillingInfo = Subs->Unknown_7D28B0();
				BillingInfo.UnknownA8 = "";
				BillingInfo.Unknown94.Unknown00 = 0;
				BillingInfo.ExpireYear = 0;
				BillingInfoReceived = true;
			}
			if (!HasFullBundle) {
				if (IsTrial && !RegisterAccountMode && IsEntitled) {
					Load_Page(0x13);
				} else {
					Load_Page(0x11);
				}
			} else if (IsEntitled) {
				Load_Page(0x13);
			} else {
				Show_Billing_Page();
			}
			return;
		case 4:
			if (ReplyError.Unknown10 == 0) {
				HasGameAccess = false;
				IsSuspended = false;
				HasActiveCoupon = false;
				HasFullBundle = false;
				IsTrial = false;
				Subscriptions = Subs->Unknown_7D3CC0();
				for (std::vector<RegistrationUnknown568Struct>::iterator info = Subscriptions.begin(); info != Subscriptions.end(); info++) {	// NAME 2 builder
					if ((*info).Bundle.BundleId == ProductTrial && !RegisterAccountMode && !HasFullBundle) {
						IsTrial = true;
					}
					if ((*info).Bundle.BundleId == ProductEB) {
						HasFullBundle = true;
						IsTrial = false;
						if ((*info).EntitlementStatus == 1) {
							if ((*info).EntitlementStatusReason == 0x14 || (*info).EntitlementStatusReason == 1) {
								goto request_7D8D60;   // the request is written after the loop (case 4's end): its back-out then sees the loops' inline mass and inlines 0x5F89F0 as the client's 0x6011C1 (in the loop it is the last back-out to inline it); VC6 lays the block out here either way
							}
							IsSuspended = true;
							break;
						}
						if ((*info).Bundle.BundleStatus != 0) {
							IsSuspended = false;
							break;
						}
						for (std::vector<SubsGameFeatureStruct>::iterator feature = (*info).GameFeatures.begin(); feature != (*info).GameFeatures.end(); feature++) {
							if ((*feature).GameFeatureId == atoi(RegistrationGameId)) {
								HasGameAccess = true;
							}
						}
						for (std::vector<SubsCouponStruct>::iterator coupon = (*info).Coupons.begin(); coupon != (*info).Coupons.end(); coupon++) {
							if ((*coupon).Status == 1) {
								HasActiveCoupon = true;
								break;
							}
						}
					}
					if ((*info).Bundle.BundleId == ProductBeta) {
						IsBetaAccount = true;
					}
				}
				if (IsSuspended) {
					Show_Message_Box(this, "Your account has been suspended.\nPlease call a Customer Service Representative at %s.", (const char *)CsrPhone);
					Go_Back();
					return;
				}
			}
			StatusIndex = 3;
			Show_Wait_Text(this, NULL);
			{
				bool sent = Subs->Unknown_7D5CE0(Username.c_str(), Password.c_str(), Unknown_BE8AD4);  // NAME 2 builder: whether the request started
				if (sent) {
					return;
				}
				Show_Server_Error();
				Go_Back();
				return;
			}
request_7D8D60:
			StatusIndex = 0xF;
			AccountExpired = true;
			Show_Wait_Text(this, NULL);
			{
				bool sent = Subs->Get_Pricing_Selections_By_Bundle(Username.c_str(), Password.c_str(), ProductEB, Unknown_BE8AD4);  // NAME 2 builder: whether the request started
				if (sent) {
					return;
				}
				Show_Server_Error();
				Go_Back();
				return;
			}
		case 5:
			if (ReplyError.Unknown10 == 0) {
				Filter_Pricing_Plans();
				if (PaymentTypes.size() == 0) {
					if (!IsTrial) {
						CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "The code you entered was not valid.  Please try again.", 0x140, 0, 0);
						Go_Back();
						return;
					}
				} else if (!IsTrial) {
					StatusIndex = 6;
					Show_Wait_Text(this, NULL);
					{
						bool sent = Subs->Unknown_7DB850(IsNewAccount ? NULL : Username.c_str(), IsNewAccount ? NULL : Password.c_str(), AccountInfo.Country.c_str(), Unknown_BE8AD4);  // NAME 2 builder: whether the request started
						if (sent) {
							return;
						}
						Show_Server_Error();
						Go_Back();
						return;
					}
				}
				if (!IsExistingAccount) {
					if (!Submit_Registration()) {
						Show_Server_Error();
						Go_Back();
					}
				} else {
					Load_Page(0x12);
				}
				return;
			}
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "The code you entered was not valid.  Please try again.", 0x140, 0, 0);
			Go_Back();
			return;
		case 6:
			if (ReplyError.Unknown10 == 0) {
				CardTypes = Subs->Unknown_7D4530();
				if (!IsTrial) {
					Load_Page(0xB);
				} else if (!IsExistingAccount) {
					Load_Page(0xA);
				} else {
					Show_Billing_Page();
				}
				return;
			}
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "The code you entered was not valid.  Please try again.", 0x140, 0, 0);
			Go_Back();
			return;
		case 7:
			if (ReplyError.Unknown10 == 0) {
				Select_Code_Plan();
				if (CodePlan.Unknown10 == ProductEB && (CodePlan.Unknown20 == 3 || CodePlan.Unknown20 == 4)) {
					if (AccountExpired) {
						GameTimeMode = true;
					}
					if (IsExistingAccount || GameTimeMode) {
						Load_Page(0x12);
						return;
					}
					{
						bool sent = Submit_Registration();  // NAME 2 builder: whether the request started
						if (sent) {
							return;
						}
						Show_Server_Error();
						Go_Back();
						return;
					}
				}
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "The code you entered was not valid.  Please try again.", 0x140, 0, 0);
				Go_Back();
				return;
			}
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "The code you entered was not valid.  Please try again.", 0x140, 0, 0);
			Go_Back();
			return;
		case 0xC:
			if (ReplyError.Unknown10 == 0) {
				Load_Page(5);
				return;
			}
			CharacterView->Get_Unknown198()->Stop_Tutorial();
			CharacterView->Get_Unknown198()->Start_Tutorial("REG20", false);
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Sorry, that username/password combination is incorrect.\nPlease try again.", 0x140, 0, 0);
			Go_Back();
			return;
		case 8:
			switch (ReplyError.Unknown10) {
			case 0:
				AccountCreated = true;
				if (PaymentType == 3) {
					StatusIndex = 0xA;
					Show_Wait_Text(this, NULL);
					if (!Subs->Apply_Pricing_Selection(Username.c_str(), Password.c_str(), SelectedPlan.Unknown00.c_str(), PaymentType,
						Strip_Dashes(RegistrationCode).c_str(), CodePlan.Unknown00.c_str(), Strip_Dashes(GameTimeCode).c_str(), true, Unknown_BE8AD4)) {
						registration = this;
						registration->Show_Server_Error();
						if (registration->AccountInfo.Country == "US")
							registration->Load_Page(0xC);
						else
							registration->Load_Page(0xD);
					}

					return;
				}
				if (AccountInfo.Country.size() == 0) {
					AccountInfo.Country = BillingInfo.Country;
				}
				if (!IsTrial) {
					StatusIndex = 9;
					Show_Wait_Text(this, NULL);
					{
						bool sent = Subs->Update_Billing_Info(Username.c_str(), Password.c_str(), &BillingInfo, false, Unknown_BE8AD4);  // NAME 2 builder: whether the request started
						if (sent) {
							return;
						}
						Show_Server_Error();
						Go_Back();
						return;
					}
				}
				CodeApplySent = true;
				StatusIndex = 0xA;
				Show_Wait_Text(this, NULL);
				if (!Subs->Apply_Pricing_Selection(Username.c_str(), Password.c_str(), SelectedPlan.Unknown00.c_str(), PaymentType,
					Strip_Dashes(RegistrationCode).c_str(), NULL, NULL, true, Unknown_BE8AD4)) {
					Show_Server_Error();
					Go_Back();
				}

				return;
			case 0x65: {
				AccountCreated = false;
				RegistrationUnknown3C4Struct info = Subs->Unknown_7D21C0();	// NAME 2 builder
				AccountInfo.Unknown00[0] = info.Unknown00[0];
				AccountInfo.Unknown00[1] = info.Unknown00[1];
				AccountInfo.Unknown00[2] = info.Unknown00[2];
				AccountInfo.Unknown00[3] = info.Unknown00[3];
				AccountInfo.Unknown00[4] = info.Unknown00[4];
				Load_Page(9);
				return;
			}
			default:
				CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, ReplyError.Unknown14.c_str(), 0x140, 0, 0);
				Go_Back();
				return;
			}
		case 9:
			switch (ReplyError.Unknown10) {
				case 0:
					if (HasGameAccess) {
						Load_Page(0x13);
						return;
					}
					CodeApplySent = true;
					StatusIndex = 0xA;
					Show_Wait_Text(this, NULL);
					if (!Subs->Apply_Pricing_Selection(Username.c_str(), Password.c_str(), SelectedPlan.Unknown00.c_str(), PaymentType,
						Strip_Dashes(RegistrationCode).c_str(), NULL, NULL, true, Unknown_BE8AD4)) {
						registration = this;
						registration->Show_Server_Error();
						if (registration->AccountInfo.Country == "US")
							registration->Load_Page(0xC);
						else
							registration->Load_Page(0xD);
					}

					return;
				case 10:
					CodeApplySent = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Billing Information was invalid.\nPlease check your information and try again.", 0x140, 0, 0);
					Show_Billing_Page();
					return;
				case 0x73:
					CodeApplySent = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Credit Card number was invalid.\nPlease check the number and try again.", 0x140, 0, 0);
					Show_Billing_Page();
					return;
				case 0x133:
					CodeApplySent = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "Could not authorize Credit Card.\nPlease check the number or try another card.", 0x140, 0, 0);
					Show_Billing_Page();
					return;
				default:
					CodeApplySent = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, ReplyError.Unknown14.c_str(), 0x140, 0, 0);
					Show_Billing_Page();
					return;
			}
		case 10:
			switch (ReplyError.Unknown10) {
				case 0:
					HasGameAccess = true;
					Load_Page(0x13);
					break;
				case 0xCA:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "That Registration code is invalid.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Load_Page(0x11);
					break;
				case 0x135:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "That Registration code is already in use.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Load_Page(0x11);
					break;
				default:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, ReplyError.Unknown14.c_str(), 0x140, 0, 0);
					if (AccountExpired) {
						Load_Page(0xB);
					} else {
						Load_Page(0x11);
					}
					break;
			}
			return;
		case 0xB:
			switch (ReplyError.Unknown10) {
				case 0:
					HasGameAccess = true;
					Load_Page(0x13);
					break;
				case 0xCA:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "That GameTime code is invalid.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Load_Page(0x14);
					break;
				case 0x135:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "That GameTime code is already in use.\nPlease double-check the code and try again.", 0x140, 0, 0);
					Load_Page(0x14);
					break;
				case 0x13E:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "A GameTime card can only be applied to a fully registered account.  Please upgrade your demo account to the full version.", 0x140, 0, 0);
					Go_Back();
					break;
				default:
					HasGameAccess = false;
					CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, ReplyError.Unknown14.c_str(), 0x140, 0, 0);
					Load_Page(0x14);
					break;
			}
			return;
		case 0xF:
			if (ReplyError.Unknown10 == 0) {
				Filter_Pricing_Plans();
				Show_Wait_Text(this, NULL);
				StatusIndex = 0x10;
				{
					bool sent = Subs->Unknown_7DB850(Username.c_str(), Password.c_str(), AccountInfo.Country.c_str(), Unknown_BE8AD4);  // NAME 2 builder: whether the request started
					if (sent) {
						return;
					}
					Show_Server_Error();
					Go_Back();
					return;
				}
			}
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "An Internal Error has occured.  Please try again.", 0x140, 0, 0);
			Go_Back();
			return;
		case 0x10:
			if (ReplyError.Unknown10 == 0) {
				CardTypes = Subs->Unknown_7D4530();
				Load_Page(0xB);
				return;
			}
			CharacterView->Get_Unknown34()->Unknown_588A70("OK", 0, "An Internal Error has occured.  Please try again.", 0x140, 0, 0);
			Go_Back();
			break;
	}
}

















































































































































































// @0x603820
bool RegistrationInterface::Is_Valid_Card_Number(const char *number)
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
int RegistrationInterface::Find_Card_Prefix_Id(const char *number)
{
	std::vector<RegistrationCardPrefixStruct>::iterator last = CardPrefixes.end();	// NAME 2 builder
	std::vector<RegistrationCardPrefixStruct>::iterator prefix = CardPrefixes.begin();	// NAME 2 builder
	while (prefix != last && !prefix->Is_Prefix_Of(number)) {
		prefix++;
	}
	if (prefix != CardPrefixes.end()) {
		return((*prefix).Id);
	}
	return(0);
}

// @0x603A60 (one age set in two branches and one bool compare: 0x5FBD30's inlined copies join at cmp eax, 0x12 / 0xD)
bool RegistrationInterface::Is_At_Least_Age(int month, int day, int year, int age)
{
	time_t now = time(NULL);
	struct tm today = *gmtime(&now);
	int years;
	if (today.tm_mon < month - 1 || (today.tm_mon == month - 1 && today.tm_mday < day)) { years = (today.tm_year - year) + 1899; } else { years = (today.tm_year - year) + 1900; }
	return (years >= age) ? true : false;

}

// @0x603B20
void RegistrationInterface::Show_Billing_Page()
{
	if (AccountInfo.Country == "US") {
		Load_Page(0xC);
	} else {
		Load_Page(0xD);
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
**	  before FontManager::Find, as 0x5FAE90 does; inlined into 0x5FB950).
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
**	  line 2342). Combos[id] is the map's operator[]: its insert inlined with begin, --, _Insert and pair's
**	  constructor out of line, as the client has them. The status table ends at 0xB86048, where the payment type
**	  names and descriptions follow (two 7-entry tables).
**	- 0x5F9460 (byte-exact): the day box refilled for the month (DaysInMonth 0xAF6F58; 29 when 0x5F8EA0 accepts
**	  29 February for the selected year). 0x5FB0C0 (byte-exact): the card number field (map +0xF8, id 0x2B)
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
**	- 0x5FA0B0 (byte-exact): +0x578 = 0x7D3570's entries, +0x598 cleared, sorted; an 'EB-TRIAL' entry (taken
**	  while +0x1CF is clear or +0x11D set) goes to +0x270 with +0x1CD and +0x38C = 1; 'EB' entries add their
**	  payment types with a name (0xB86048) to +0x598 (type 3's entry to +0x2CC); the others are erased; a non-empty
**	  +0x598 gets 5 appended. The string compares are operator== (the client calls compare(const char *) 0x4CBA10
**	  out of line). External linkage for ProductTrial and ProductEB gives both pointer loads in eax and
**	  the client's registers in the inlined operator= into +0x2CC.
**	- 0x600000: the reply handler, a switch on StatusIndex (+0x1B0, this at +0x84) with shared tails;
**	  its case 1 copies 0x7D21C0's account record into +0x3C4 (five strings in a loop, so +0x3C4 starts with a
**	  std::string[5]; ints +0x50..+0x58, strings +0x5C / +0x6C, bytes +0x7C / +0x7D, short +0x7E, +0x80, bytes
**	  +0x90 / +0x91, two more strings).
**
**	Builder RG1, 2026-11-06:
**	- The object opens at 0x5EED20: 17 dynamic initializers of the text fields' flags (UsernameFieldFlags .. RecoveryEmailFlags,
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
**	- The switch in 0x600000 (the reply handler, 14 KB) is on StatusIndex with one inlined error box
**	  per reply; the 0xF4-byte entries (+0x568, destructor 0x449CC0, vectors of 0x30 and 0x4C bytes inside) come from 0x7D3CC0.
**
**	Builder O8, 2026-11-15:
**	- 0x5FBD30 (Next, key 6 of 0x5F1A10, byte-exact): a switch on the state, its cases in the client's order (the jump
**	  table 0x5FF228: 0x17, 0, 6, 7, 8, 1, 3, 4, 5, 2, 9, 10, 0xF, 0xC, 0xD, 0x11, 0x14, 0x12, 0xB, 0xE, 0x10, 0x13); the
**	  step to state 10 and the shared 'Username and Password' box sit in case 5 (0x5FCD54 / 0x5FCD62). Each
**	  short-login error breaks out of the switch. VC6 keeps both pops at 0x5FC92F and 0x5FCBEE and branches
**	  to 0x5FCBFC on an empty stack in cases 1, 3, 4 and 9. The request tail in case 0x12 uses
**	  0x5FA900 / 0x5FB890 / 0x5F8560. G_ASSERT(0) line 3637 is case 0xB's unknown payment type (0xE35);
**	  FAIL_IF line 2868 is 0x5FB750 inlined into case 1. The forms read their fields as 0x5F3770 creates them; a failed
**	  request shows 0x5FB890's box inlined, then 0x5F86F0 or the previous state (as 0x5F1A10's key 7).
**	- RegistrationButtonStruct +0x04 is the button's id, not its sub-object: in 0x5F2B20 the slot [esp + 0x5C] read after
**	  'push ebx' is the id argument, and 0x5FBD30 compares the selected radio's +0x04 with the ids 1 / 2 / 5 / 8 / 9 /
**	  0x12 / 0x18 and indexes +0x3C4's names with it (id - 0xD). 0x5F33E0 returns that id.
**
**	Builder O9, 2026-11-15:
**	- 0x600000 (byte-exact) is RegistrationInterface's override of RegistrationCallbackClass's slot +0x04 (table
**	  0xAF6FF4; this at +0x84, ecx - 0x84 for the members): it reads the reply into +0x390 (0x7D1AC0), then error 99
**	  shows the server box, else a switch on StatusIndex 1..0x10 (jump table 0x602AE4; case 0xE's errors through the
**	  byte table 0x602B38). Each request's failure shows 0x5FB890's box inlined, then 0x5F86F0 (states 1 / 0 with
**	  +0x11B / +0x11D, or 0x17) or the previous state (0x5F89F0 inlined, or called); cases 0xB / 0xF / 0x10 go to the
**	  next login step with 0x5F2A80 (0, 0) instead. 0xB85EE4 'EB-BETA' and 0xB85EF0 '2184' (atoi'd against the
**	  game features' ids, and 0x7D7E10's third argument) are defined with the product ids near the top.
**	- After pricing application fails in cases 8 and 9 the client uses the complete object in ebp.
**	  At 0x6022A4 the country is at ebp + 0x444. The individual billing errors in case 9 each lead
**	  to 0x603B20. The last three Get_Unknown34 calls inline, as at the earlier message boxes.
**	ui_registration.cpp sees intrface.h's real members (every file does since AP4B dropped the __INTRFACE_MEMBERS guard):
**	the +0x4C key list is a ControlKeyListClass, and the declarations' keys put 0x5F3770 in its tie-break window
**	(D1, key % 64; NX1 2026-11-30: exact with them, residue 14 without).
*/
// 0x5F0660: the atexit destructor of the function-static SubsInterfaceClass 0xBDA960 (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
