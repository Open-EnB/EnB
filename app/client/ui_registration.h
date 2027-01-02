// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_registration.h (PROVISIONAL: name assumed
**	from ui_registration.cpp per D137)
**
**	ui_registration: registration UI dialogs and checks.
**	0x5FAD50: reads the "Registered" bool from the registry key
**	0x5FADE0: reads the "Trial" bool from the registry key
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_REGISTRATION_H  // NAME 2 d24 [ui_registration.h]: header name assumed from ui_registration.cpp
#define UI_REGISTRATION_H

// 0x5FAD50: reads the "Registered" bool from the registry key (ui_registration.cpp)
bool Is_Registered();	// NAME 2 builder: the Registered registry value; was Unknown_5FAD50

// 0x5FADE0: reads the "Trial" bool from the registry key (ui_registration.cpp)
bool Is_Trial_Account();	// NAME 2 builder: the Trial registry value; was Unknown_5FADE0

// 0x5FAE70: registration predicate (ui_registration.cpp)
bool Is_Registration_Enabled();	// NAME 2 builder: always true; gates the login menu's registration entries; was Unknown_5FAE70

#include <string>


// ui_registration.cpp's classes (provisional place, D137: only that file sees them)
#include "unknown_7cef30.h"
class ComboboxInterface;	// ui_combobox.h (RegistrationComboStruct::Combo)
class FontSysEditGadget;
class UIMeshBttnClass;
class UIViewClass;
class LayerClass;
class CharacterViewClass;
class LoginTaskClass;
class HAnimComboClass;
class HAnimClass;
class TextureClass;
class RenderObjClass;
#include "unknown_7dfed0.h"
#include "subs_interface.h"

class RegistrationInterface;  // NAME 1 [RegistrationInterface]: provisional (D137)

// The combo boxes' map value (12 bytes: operator[] copies three dwords; the first is what 0x57B000 / 0x57B3C0 run on)
struct RegistrationComboStruct  // NAME 1 [RegistrationComboStruct]: neutral (D10)
{
	ComboboxInterface *Combo;	// +0x00  // NAME 1 [Combo]: what it points to (ui_combobox.cpp's 0x57B000 / 0x57B3C0)
	int Id;	// NAME 2 builder: the map key; was Unknown04
	int Name;	// NAME 2 builder: the box's name; was Unknown08
};

// The text fields' map value (0x14 bytes: operator[] copies five dwords; the first is the field, 0x5FB0C0)
struct RegistrationTextStruct  // NAME 1 [RegistrationTextStruct]: neutral (D10)
{
	FontSysEditGadget *Gadget;	// +0x00  // NAME 1 [Gadget]: what 0x5FB0C0 calls Get_Text / Set_Text on
	int Id;	// NAME 2 builder: the map key; was Unknown04
	int Style;	// NAME 2 builder: the gadget's style name; was Unknown08
	int Name;	// NAME 2 builder: the field's name; was Unknown0C
	int NextId;	// NAME 2 builder: the field Enter moves to; was Unknown10
};

// The 0x14-byte entries of the interface's vector +0x88 (0x5F8FD0 reads them from [CardPrefixes]; their operator= is 0x4450B0)
struct RegistrationCardPrefixStruct  // NAME 1 [RegistrationCardPrefixStruct]: the INI keys card%02dprefix / card%02did
{
	std::string Prefix;			// +0x00: card%02dprefix  // NAME 1 [Prefix]: the INI key
	int Id;						// +0x10: card%02did  // NAME 1 [Id]: the INI key

	bool Is_Prefix_Of(const char *text) const;	// 0x5F2950  // NAME 1 [Is_Prefix_Of, text]: what it does
};

// The buttons' map value (0x18 bytes: 0x5F2B20 fills it, 0x5F3470 / 0x5F1A10 pick by the group +0x12)
struct RegistrationButtonStruct  // NAME 1 [RegistrationButtonStruct]: neutral (D10)
{
	UIMeshBttnClass *Gadget;  // NAME 2 builder: +0x00
	int Id;						// +0x04: the button's id (0x5F2B20 stores its first argument; 0x5FBD30 compares the selected radio's with the ids)  // NAME 1 [Id]: what 0x5F2B20 stores
	const char *Name;			// +0x08: the sub-object's name  // NAME 1 [Name]: 0x5F2B20's
	const char *Style;			// +0x0C: the font style dimmed with it (0x5F2990)  // NAME 1 [Style]: 0x6D25D0's argument
	unsigned short Key;			// +0x10: its control key  // NAME 1 [Key]: 0x721E60's
	unsigned short Group;		// +0x12: the radio group  // NAME 1 [Group]: 0x5F3470
	bool Selected;				// +0x14: radio on  // NAME 1 [Selected]: what the on texture goes with
	bool InFrame;				// +0x15: in the frame model, not the page's  // NAME 1 [InFrame]: 0x5F2990's model choice
};

class RegistrationInterface : public InterfaceMemberClass, public RegistrationCallbackClass  // the constructor 0x5EF0B0: InterfaceMemberClass, then the table 0xAF7184 at +0x84  // NAME 2 builder
{
public:
	RegistrationInterface(UIViewClass *view, LayerClass *layer, int mode);	// 0x5EF0B0 (charview.cpp's modes 9-12 pass 3, 20, 3, 0)  // NAME 1 [mode]: neutral
	virtual ~RegistrationInterface();	// 0x5F0F10 (deleting 0x5F06C0)
	virtual void Update_Render();			// 0x5F1730  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);	// 0x5F1A10  // NAME 2 d24: override of the NAME 5 virtual
	virtual void On_Complete();	// 0x600000 (RegistrationCallbackClass's slot +0x04: the server's reply, by StatusIndex)	// NAME 3 agree qwen+sonnet; was Unknown_5F00C0
	virtual void Unknown_5F00E0();	// 0x5FB950 (RegistrationCallbackClass's slot +0x08)	// NAME 1 neutral: registration_callback.h's slot, not this unit's; here the wait page's status line refresh
	virtual void On_Error();	// 0x5FB9F0 (RegistrationCallbackClass's slot +0x0C)	// NAME 3 agree qwen+sonnet; was Unknown_5F0100

	std::vector<RegistrationCardPrefixStruct> CardPrefixes;	// +0x88: RG_REGDATA.INI's [CardPrefixes] (0x5F8FD0)	// NAME 2 builder: the [CardPrefixes] entries; was Unknown88
	StringClass RegServerUrl;		// +0x98: [Connection] regserverurl (0x5F8FD0)	// NAME 2 builder: the INI key regserverurl; was Unknown98
	StringClass RegServerPage;		// +0x9C: [Connection] regserverpage	// NAME 2 builder: the INI key regserverpage; was Unknown9C
	StringClass RegServerVersion;		// +0xA0: [Connection] regserverver	// NAME 2 builder: the INI key regserverver; was UnknownA0
	StringClass DefaultCountry;		// +0xA4: [Settings] defaultcountry, then that entry of [Countries]	// NAME 2 builder: the INI key defaultcountry; was UnknownA4
	StringClass CsrPhone;		// +0xA8: [Settings] csrphone	// NAME 2 builder: the INI key csrphone; was UnknownA8
	std::vector<StringClass> Countries;	// +0xAC: the countries (0x5F8FD0 reads them from RG_REGDATA.INI; 0x5F9700 fills the combo box 0x19)	// NAME 2 builder: the [Countries] list; was UnknownAC
	CharacterViewClass *CharacterView;	// +0xBC: the constructor's +0x48 slot +0x28 (0x5FB9F0 calls CharacterViewClass::Walk_Narrator on it); the message box +0x34	// NAME 2 builder: its type; was UnknownBC
	LoginTaskClass *LoginTask;	// +0xC0: the constructor's view +0xBC's task +0x14, slot +0x08 (LoginTaskClass's returns this)	// NAME 2 builder: its type; was UnknownC0
	struct RegistrationFlagsStruct {	// +0xC4: the seven flags, a member with its own inline constructor: 0x5EF0B0 loads +0xD0 / +0xD4 / +0xD8's values before
		// +0xBC's store and stores these after +0xC0 (the inlined constructor's stores follow the plain ones, as sbaseview.h's UnknownC0Struct)  // NAME 1 [RegistrationFlagsStruct, Flags]: neutral (D10)
		RegistrationFlagsStruct() : UnknownC4(false), MessageBoxUp(false), WaitForNarrator(false), NextStepPending(false), UnknownC8(false), UnknownC9(false), WaitForAvatarHidden(false) {}	// NAME 2 builder
		// the fields keep the interface's offsets as their names
		bool UnknownC4;				// +0xC4	// NAME 1 neutral: only initialised
		bool MessageBoxUp;				// +0xC5: a message box is up: the keys and gadgets are off (0x5F2280)	// NAME 2 builder: set while a message box disables the page; was UnknownC5
		bool WaitForNarrator;				// +0xC6	// NAME 2 builder: gadgets come back when the narrator is idle; never set true here; was UnknownC6
		bool NextStepPending;				// +0xC7 (0x5FB9F0 sets it)	// NAME 2 builder: the login task goes on once the avatar is hidden; was UnknownC7
		bool UnknownC8;				// +0xC8	// NAME 1 neutral: only initialised
		bool UnknownC9;				// +0xC9	// NAME 1 neutral: only initialised
		bool WaitForAvatarHidden;				// +0xCA (0x5FB9F0 sets it)	// NAME 2 builder: polled with Is_Avatar_Hidden; was UnknownCA
	} Flags;
	int UnknownCC;				// +0xCC	// NAME 1 neutral: only initialised
	LayerClass *Layer;			// +0xD0: the constructor's layer
	long State;				// +0xD4: the screen's state (0x5FAFF0's 0x5F3770(0x16); 0x5FB950 tests 0x16)	// NAME 2 builder: the page shown; was UnknownD4
	std::vector<long> StateHistory;	// +0xD8: the states to go back to (0x5FB9F0 pops one into 0x5F3770); not vector<int>: the client has its own copies (size 0x604250, _Ucopy 0x609040, insert 0x6056F0) apart from vector<int>'s (size 0x604100)	// NAME 2 builder: the states to go back to; was UnknownD8
	std::map<int, RegistrationButtonStruct> Buttons;	// +0xE8: the buttons by id (0x5F2B20)	// NAME 2 builder: the buttons by id; was UnknownE8
	std::map<int, RegistrationTextStruct> TextFields;	// +0xF8: the text fields by id (0x5FB0C0: 0x2B, the card number)	// NAME 2 builder: the text fields by id; was UnknownF8
	std::map<int, RegistrationComboStruct> Combos;	// +0x108: the combo boxes by id (0x5F9700 0x19, 0x5F98C0 0x16, 0x5F9EB0 0x2A; 0x5FB9F0 calls 0x57B3C0 on all)	// NAME 2 builder: the combo boxes by id; was Unknown108
	bool PageLoaded;			// +0x118: the page's fonts are loaded (0x5F3600)	// NAME 2 builder: the page's fonts are loaded; was Unknown118
	bool ExitBoxUp;			// +0x119: the 'YES_NO' box of key 0x2D is up (0x5F2280)	// NAME 2 builder: an answer ends the screen; was Unknown119
	bool AccountSiteBoxUp;			// +0x11A: the account site's box is up (0x5F2280)	// NAME 2 builder: the EA account page question is up; was Unknown11A
	bool GameTimeMode;			// +0x11B (0x5FB9F0: with state 1)	// NAME 2 builder: opened with mode 0x14 (GameTime); was Unknown11B
	bool Unknown11C;			// +0x11C	// NAME 1 neutral: only cleared
	bool RegisterAccountMode;			// +0x11D (0x5FB9F0: with state 0; the constructor sets it with state 0x17)	// NAME 2 builder: opened with mode 3; provisional; was Unknown11D
	bool AccountExpired;			// +0x11E	// NAME 2 builder: set with status 0xF, "Your Account has expired..."; was Unknown11E
	RefCountPtr<RenderObjClass> DialogRenderObj;  // NAME 1 [DialogRenderObj]: +0x120 (the page's model, the font manager's key; destructor 0x4740B0)
	struct tm Today;		// +0x124: today (the constructor's gmtime)	// NAME 2 builder: gmtime at construction; was Unknown124
	int FocusedField;				// +0x148: the text field with the focus (0x5F8CD0)	// NAME 2 builder: the text field id with the focus; was Unknown148
	Sub14CImplClass Sub14C;   // NAME 1 [Sub14C]: +0x14C
	SubsInterfaceClass *Subs;	// +0x1AC (0x5FB9F0's 0x7D1AC0)	// NAME 2 builder: the SubsInterfaceClass; was Unknown1AC
	int StatusIndex;      // NAME 1 [StatusIndex]: +0x1B0
	RefCountPtr<TextureClass> RadioOnTexture;	// +0x1B4: 'RG_Radio_on.tga'	// NAME 2 builder: RG_Radio_on.tga; was Unknown1B4
	RefCountPtr<TextureClass> RadioOffTexture;	// +0x1B8: 'RG_Radio_off.tga'	// NAME 2 builder: RG_Radio_off.tga; was Unknown1B8
	HAnimComboClass *WaitAnimation;	// +0x1BC: state 0x16's animation (0x5F1730; 0x5F3600 deletes it)	// NAME 2 builder: state 0x16's animation; was Unknown1BC
	RefCountPtr<HAnimClass> WaitMotion;	// +0x1C0: its motion (destructor 0x57B6E0)	// NAME 2 builder: its motion; was Unknown1C0
	int BrowserDelayFrames;				// +0x1C4: frames to the web page (0x5F1730)	// NAME 2 builder: frames until the web page opens; was Unknown1C4
	bool IsNewAccount;			// +0x1C8	// NAME 2 builder: the user has no EA account to send; was Unknown1C8
	bool UsesAolLogin;			// +0x1C9 (0x5FA900: +0x208 handed to 0x7D4E30 when set, else 0)	// NAME 2 builder: the AOL login page was chosen; was Unknown1C9
	bool IsBetaAccount;	// NAME 2 builder: an EB-BETA bundle; never read; was Unknown1CA
	bool IsSuspended;	// NAME 2 builder: shows the suspended box; was Unknown1CB
	bool HasActiveCoupon;	// NAME 2 builder: a coupon with status 1; never read; was Unknown1CC
	bool IsTrial;			// +0x1CD: written as 'Trial' (0x5FAC90); 0x5FA0B0 sets it when it picks an 'EB-TRIAL' entry	// NAME 2 builder: written as Trial; was Unknown1CD
	bool HasFullBundle;	// NAME 2 builder: an EB bundle was found; was Unknown1CE
	bool IsEntitled;			// +0x1CF (0x5FA0B0: the 'EB-TRIAL' entry is taken when clear, or with +0x11D)	// NAME 2 builder: the login with the game id succeeded; was Unknown1CF
	bool AccountSubmitted;			// +0x1D0 (0x5FA900 sets it)	// NAME 2 builder: set by the submit request; hides Back; was Unknown1D0
	bool IsExistingAccount;			// +0x1D1 (0x5FA900: set or +0x1D3 set, 0x7D5600 instead of 0x7D4E30)	// NAME 2 builder: the login succeeded: update, not create; was Unknown1D1
	bool BillingInfoReceived;	// NAME 2 builder: set by the billing reply; never read; was Unknown1D2
	bool AccountCreated;			// +0x1D3	// NAME 2 builder: set by the create reply; was Unknown1D3
	bool CodeApplySent;	// NAME 2 builder: set when a code is sent; never read; was Unknown1D4
	bool HasGameAccess;	// NAME 2 builder: the bundle has the game feature, or a code was applied; was Unknown1D5
	std::string Username;		// +0x1D8 (0x5FA900: the network calls' first string)	// NAME 2 builder: the username entry; was Unknown1D8
	std::string Password;		// +0x1E8 (0x5FA900: their second string)	// NAME 2 builder: the password entry; was Unknown1E8
	std::string RetypedPassword;		// +0x1F8	// NAME 2 builder: the retype entry; was Unknown1F8
	std::string AolPassword;		// +0x208 (0x5FA900: 0x7D4E30's fourth argument)	// NAME 2 builder: the AOL page's password; was Unknown208
	std::string Unknown218;		// +0x218	// NAME 1 neutral: only default constructed
	std::string RegistrationCode;		// +0x228	// NAME 2 builder: ENTRY_CODE of RG_E1; was Unknown228
	std::string GameTimeCode;		// +0x238 (0x5FA900: through 0x5FB330 to 0x7D9790)	// NAME 2 builder: ENTRY_CODE of RG_K1; was Unknown238
	std::string ForgotUsername;		// +0x248	// NAME 2 builder: the entry of RG_A9; was Unknown248
	std::string ForgotEmail;		// +0x258	// NAME 2 builder: the entry of RG_A8; was Unknown258
	int AccountChoice;				// +0x268: 2	// NAME 2 builder: radio of the first page; was Unknown268
	int ForgotChoice;				// +0x26C: 8	// NAME 2 builder: radio of RG_A10; was Unknown26C
	RegistrationUnknown578Struct SelectedPlan;	// +0x270: +0x578's 'EB-TRIAL' entry (0x5FA0B0)	// NAME 2 builder: the chosen pricing plan; was Unknown270
	RegistrationUnknown578Struct GameTimePlan;	// +0x2CC: the 'EB' entry offering payment type 3 (0x5FA0B0)	// NAME 2 builder: the EB plan offering payment type 3; was Unknown2CC
	RegistrationUnknown578Struct CodePlan;	// +0x328: +0x588's first after the sort (0x5FA5F0); 0x5FA900 hands +0x00 and +0x4C's [0] (the out-of-line operator[] 0x604130) to 0x7D9790	// NAME 2 builder: the first of CodePlans; was Unknown328
	int PlanIndex;				// +0x384: combo box 0x29's selection (0x5F1A10)	// NAME 2 builder: combo 0x29's selection; was Unknown384
	int PaymentIndex;				// +0x388: combo box 0x2A's selection (0x5F1A10)	// NAME 2 builder: combo 0x2A's selection; was Unknown388
	int PaymentType;				// +0x38C: the id 0x5F9C90 looks for	// NAME 2 builder: a PaymentTypeEnum id; was Unknown38C
	RegistrationErrorStruct ReplyError;	// +0x390 (0x5FB9F0 fills it from the reply)	// NAME 2 builder: the reply's status and message; was Unknown390
	RegistrationUnknown3C4Struct AccountInfo;	// +0x3C4 (0x5FA900 hands its address to 0x7D4E30 / 0x7D5600)	// NAME 2 builder: the account details; was Unknown3C4
	RegistrationUnknown478Struct BillingInfo;	// +0x478: the billing record (0xF0 bytes, to +0x568)	// NAME 2 builder: the billing record; was Unknown478
	std::vector<RegistrationUnknown568Struct> Subscriptions;	// +0x568	// NAME 2 builder: the subscription-info list; was Unknown568
	std::vector<RegistrationUnknown578Struct> Plans;	// +0x578 (0x5F9C90)	// NAME 2 builder: the pricing plans; was Unknown578
	std::vector<RegistrationUnknown578Struct> CodePlans;	// +0x588: what 0x7D3570 returns, sorted by +0x48 (0x5FA5F0)	// NAME 2 builder: the sorted plans for a code; was Unknown588
	std::vector<PaymentTypeEnum> PaymentTypes;	// NAME 2 builder: the payment types offered; was Unknown598
	std::vector<RegistrationUnknown5A8Struct> CardTypes;	// +0x5A8 (0x5F9A90)	// NAME 2 builder: the credit-card types; was Unknown5A8

	void Shut_Down();	// NAME 2 builder: releases the gadgets, page, narrator and textures (destructor, quit); was Unknown_5F1660
	void Update_Wait_Animation();	// NAME 2 builder: advances state 0x16's animation; was Unknown_5F1940
	void Update_State();	// NAME 2 builder: per frame: card number, narrator, message box answers, enabled gadgets; was Unknown_5F2280
	private: void Enable_Buttons(bool on); public:	// NAME 1 [on]: the gadgets' slot +0x40	// NAME 5 thunk confirmed [on]; was Unknown_5F2990: Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Enable_Combos(bool on, ComboboxInterface *except);	// NAME 2 builder [on 2, except 2]: enables every combo box but one; was Unknown_5F2A80
	void Add_Button(int id, const char *name, const char *style, unsigned short key, unsigned short group, bool in_frame);	// NAME 2 builder [id 2, name 2, style 2, key 2, group 2, in_frame 2]: a button of the page or frame model; was Unknown_5F2B20
	void Add_Text_Field(int id, const char *name, const char *style, int length, const char *text, int next, bool password, unsigned int flags, const char *chars);	// NAME 2 builder [id 2, name 2, style 2, length 2, text 2, next 2, password 2, flags 2, chars 2]: an edit gadget and its button; was Unknown_5F2D30
	void Add_Combo(int id, const char *name, int width, int max_rows);	// NAME 2 builder [id 2, name 2, width 2, max_rows 2]: a combo box (ComboboxInterface's arguments); was Unknown_5F2F90
	void Remove_Gadgets();	// NAME 2 builder: removes the page's buttons, text fields and combo boxes; was Unknown_5F3110
	void Select_Radio(int id);	// NAME 2 builder [id 2]: selects a radio button and clears its group; was Unknown_5F3250
	int Get_Selected_Radio(unsigned short group);	// NAME 2 builder [group 2]: the selected button id of a group; was Unknown_5F33E0
	void Clear_Radio_Group(unsigned short group);	// NAME 2 builder [group 2]: turns a group's buttons off; was Unknown_5F3470
	void Set_Button_Hidden(int id, bool on);	// NAME 2 builder [id 2, on 2]: hides or shows a button and its label; was Unknown_5F3510
	void Unload_Page();	// NAME 2 builder: removes the page's gadgets, fonts and model; was Unknown_5F3600
	void Load_Page(int state);	// NAME 2 builder [state 2]: loads the model, fonts and gadgets of a state; was Unknown_5F3770
	void Set_Wrap_Text(const char *name, const char *text);	// NAME 2 builder [name 2, text 2]: sets a font group's wrapped text; was Unknown_5F84E0
	void Set_Label_Text(const char *name, const char *text);	// NAME 2 builder [name 2, text 2]: sets a label's text; was Unknown_5F8520
	void Go_Back();	// NAME 2 builder: the Back button: previous state, or leaves; was Unknown_5F8560
	void Leave_Registration();	// NAME 2 builder: disables the page and asks the login task to go on; was Unknown_5F86F0
	void Push_State();	// NAME 2 builder: saves the current state for Back; was Unknown_5F87D0
	int Pop_State();	// NAME 2 builder: returns and drops the saved state; was Unknown_5F89F0
	int Peek_Previous_State();	// NAME 2 builder: the saved state, 0 if none; was Unknown_5F8A90
	void Focus_Next_Field();	// NAME 2 builder: Enter: the focused field's next field; was Unknown_5F8AD0
	void Set_Focus(int id, bool on);	// NAME 2 builder [id 2, on 2]: moves the text focus; was Unknown_5F8CD0
	void Load_Reg_Data();	// NAME 2 builder: reads RG_REGDATA.INI; was Unknown_5F8FD0
	private: void Enable_Privacy_Button(bool enable); public:  // 0x5F8DB0 (ecx = this in 0x5FA900; 'Button_Privacy')	// NAME 5 thunk probable [enable 2]; was Unknown_5F8DB0
	bool Is_Valid_Date(int month, int day, int year);  // 0x5F8EA0 (a date check: false before 1900)	// NAME 2 builder [month 2, day 2, year 2]: a calendar date from 1900 on; was Unknown_5F8EA0
	bool Is_Valid_Email(const char *text);	// NAME 2 builder [text 2]: has an @ and a dot; was Unknown_5F8F60
	void Fill_Day_Combo();	// NAME 2 builder: refills the day box for the month and year; was Unknown_5F9460
	private: void Fill_Country_Combo(); public:	// NAME 5 thunk probable; was Unknown_5F9700
	private: void Fill_Year_Combo(int from, int to); public:	// NAME 5 thunk probable [from 1, to 1]; was Unknown_5F98C0
	void Fill_Card_Type_Combo();	// NAME 2 builder: fills combo 0x22 with the card types; was Unknown_5F9A90
	private: void Fill_Pricing_Combo(); public:	// NAME 5 thunk probable; was Unknown_5F9C90
	private: void Fill_Payment_Combo(); public:	// NAME 5 thunk probable; was Unknown_5F9EB0
	void Filter_Pricing_Plans();	// NAME 2 builder: keeps the usable pricing plans and their payment types; was Unknown_5FA0B0
	void Select_Code_Plan();	// NAME 2 builder: takes the first plan of the sorted list; was Unknown_5FA5F0
	bool Submit_Registration();	// NAME 2 builder: sends the create, update or GameTime request; was Unknown_5FA900
	void Save_Registration();	// NAME 2 builder: writes the Registered and Trial registry values; was Unknown_5FAC90
	void Set_Progress_Text(int status);	// NAME 2 builder [status 2]: the status line while waiting; was Unknown_5FAF60
	void Show_Wait_Page(const char *text);	// NAME 2 builder [text 2]: loads state 0x16 with a message; was Unknown_5FAFF0
	void Open_Web_Page();	// NAME 2 builder: opens the browser over LABEL_TEXT; was Unknown_5FB030
	void Format_Code_Field();	// NAME 2 builder: regroups the code field with dashes; was Unknown_5FB0C0
	private: std::string Strip_Dashes(std::string str); public:  // 0x5FB330 (0x5FA900 calls it with ecx = this; private: ?Strip_Dashes@RegistrationInterface@@AAE...)  // NAME 5 thunk probable [str 1] ; was Unknown_5FB330
	private: std::string Strip_Spaces(std::string str); public:	// NAME 5 thunk probable [str 1] ; was Unknown_5FB540
	bool Contains_Comma(const char *test);	// NAME 2 builder [test 5 assert]: true if the string has a comma; parameter from the FAIL_IF string; was Unknown_5FB750
	void Show_Server_Error();	// NAME 2 builder: an OK box with the server error; was Unknown_5FB890
	void Go_Next();	// NAME 2 builder: the Next button: checks the page, sends or advances; was Unknown_5FBD30
	bool Is_Valid_Card_Number(const char *number);	// NAME 2 builder [number 2]: length and Luhn check; was Unknown_603820
	int Find_Card_Prefix_Id(const char *number);	// NAME 2 builder [number 2]: the id of the matching card prefix; was Unknown_6039E0
	bool Is_At_Least_Age(int month, int day, int year, int age);	// NAME 2 builder [month 2, day 2, year 2, age 2]: birth date against today; was Unknown_603A60
	void Show_Billing_Page();	// NAME 2 builder: state 0xC (US) or 0xD; was Unknown_603B20
};


#endif // UI_REGISTRATION_H
