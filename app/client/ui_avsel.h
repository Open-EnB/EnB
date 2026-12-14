// Earth & Beyond client (reconstruction): app\client\ui_avsel.h, the character select window (the client's
// ui_avsel.cpp per its asserts; this header's name is provisional, NAME 1). Notes at the end of ui_avsel.cpp.
#ifndef UI_AVSEL_H  // NAME 1 [ui_avsel.h]: provisional header name for ui_avsel.cpp
#define UI_AVSEL_H

#include "intrface.h"
#include "wwstring.h"
#include "..\..\wwlib\ref_ptr.h"

class GadgetClass;
class LayerClass;
class LoginTaskClass;
class RenderObjClass;
class FlashingGadgetEvent;
class CharacterViewClass;
class AvatarClass;
class FontSysEditGadget;

enum
{
	MAX_CHARACTER_SLOTS = 5,	// NAME 2 builder
	NUM_SELECTION_BUTTONS = 8,	// NAME 2 builder
	NUM_REFERRAL_BUTTONS = 2,	// NAME 2 builder
};
enum AvatarSelectionButtonId	// NAME 2 builder
{
	AVSEL_BTN_SLOT_1 = 1,	// NAME 2 builder
	AVSEL_BTN_SLOT_2 = 2,	// NAME 2 builder
	AVSEL_BTN_SLOT_3 = 3,	// NAME 2 builder
	AVSEL_BTN_SLOT_4 = 4,	// NAME 2 builder
	AVSEL_BTN_SLOT_5 = 5,	// NAME 2 builder
	AVSEL_BTN_DELETE = 6,	// NAME 2 builder
	AVSEL_BTN_CONFIRM = 7,	// NAME 2 builder
	AVSEL_BTN_CANCEL = 8,	// NAME 2 builder
	AVSEL_BTN_QUIT = 10,	// NAME 2 builder: the Escape key; asks "Are you sure you want to quit?"
	AVSEL_BTN_SLOT_KEY_1 = 11,	// NAME 2 builder
	AVSEL_BTN_SLOT_KEY_2 = 12,	// NAME 2 builder
	AVSEL_BTN_SLOT_KEY_3 = 13,	// NAME 2 builder
	AVSEL_BTN_SLOT_KEY_4 = 14,	// NAME 2 builder
	AVSEL_BTN_SLOT_KEY_5 = 15,	// NAME 2 builder
	AVSEL_BTN_REFERRAL = 17,	// NAME 2 builder
};
enum ReferralDialogButtonId	// NAME 2 builder
{
	REFERRAL_BTN_CANCEL = 1,	// NAME 2 builder
	REFERRAL_BTN_OK = 2,	// NAME 2 builder
	REFERRAL_BTN_EDIT = 4,	// NAME 2 builder
};
enum BuddyReferralResult	// NAME 2 builder
{
	REFERRAL_SUCCESS = 1,	// NAME 2 builder
	REFERRAL_ALREADY_REFERRED = 2,	// NAME 2 builder
	REFERRAL_NO_SUCH_ACCOUNT = 3,	// NAME 2 builder
	REFERRAL_SYSTEM_ERROR = 4,	// NAME 2 builder
	REFERRAL_EXPIRING = 5,	// NAME 2 builder
	REFERRAL_SELF = 6,	// NAME 2 builder
};

// The character select window (ui_avsel.cpp's __FILE__; the client's RTTI: the type name of its FlashingGadgetEvent
// callback, 0xB7C068), 0x124 bytes, tables 0xAEFB20 / 0xAEFB14 / 0xAEFB08
class AvatarSelectionInterface : public InterfaceMemberClass	// NAME 2 builder: the client's RTTI (0xB7C068: SignalBaseClass::MemberCallback<GadgetClass,AvatarSelectionInterface,...>)
{
public:
	AvatarSelectionInterface(UIViewClass *view, LayerClass &layer);	// 0x55C650 (charview.cpp's 0x679160, step 2)  // NAME 5 thunk probable [view 1, layer 1]
	virtual ~AvatarSelectionInterface();				// 0x55CCC0 (0x55CC90 the deleting one)
	virtual void Update_Render();							// +0x60 0x55CEA0 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x55D060 (the events: the buttons 1-17, the referral dialog's)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
protected:
	virtual void Zoom_In();								// +0x88 0x55EBD0  // NAME 5 thunk confirmed; was Unknown_88
	virtual void Zoom_Out();							// +0x8C 0x55ECB0  // NAME 5 thunk confirmed; was Unknown_8C
public:
	void Update_Referral_Result();						// 0x55D9C0 (the referral's result, every frame)  // NAME 2 builder; was Unknown_55D9C0
	void Update_Highlight();								// 0x55E070 ('Avatar_Highlight', every frame)	// NAME 3 agree qwen+sonnet; was Unknown_55E070
	void Set_Slot_Text(int text, const char *string, bool selected);	// 0x55E2E0 (FAIL_IF '!textptr', line 769)  // NAME 2 builder [text 1 neutral, string 1 neutral, selected 2]; was Unknown_55E2E0
	void Update_Avatars(bool active);					// 0x55E370 (G_ASSERT 'chars', line 782: the five slots' avatars and names)  // NAME 2 builder [active 2]; was Unknown_55E370
	protected: void Update_Selection(); public:								// 0x55E8E0	// NAME 5 thunk probable; was Unknown_55E8E0
	protected: void Enable_Buttons(); public:								// 0x55ED20 (the buttons lit)	// NAME 5 thunk probable; was Unknown_55ED20
	protected: void Disable_Buttons(); public:								// 0x55EF90 (the buttons dimmed)	// NAME 5 thunk probable; was Unknown_55EF90
	protected: void Update_Character_Info(); public:	// 0x55F140 (the selected character's texts): protected (IAE) by the thunk order  // NAME 2 builder; was Unknown_55F140
	void Start_Exit_Animation();						// 0x55F680  // NAME 2 builder; was Unknown_55F680
	void On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x55F6D0 (the FlashingGadgetEvent callback: 'Login_Mouse_Over_Buttons')  // NAME 2 builder [event 2, sender 2]; was Unknown_55F6D0
	void Open_Referral_Dialog();						// 0x55F760 (G_ASSERT 'BuddyReferralUI', line 1160)  // NAME 2 builder; was Unknown_55F760
	void Close_Referral_Dialog();						// 0x55FBB0 (G_ASSERT 'BuddyReferralUI', line 1215)  // NAME 2 builder; was Unknown_55FBB0
	void Enable_Referral_Buttons(bool enabled);			// 0x55FDC0 (the referral dialog's buttons)  // NAME 2 builder [enabled 3 agree]; was Unknown_55FDC0
	void Show_Referral_Button(bool enabled);			// 0x55FE50 ('click_me', the referral button and text shown)  // NAME 2 builder [enabled 3 agree]; was Unknown_55FE50

	CharacterViewClass *CharacterView;				// +0x84 (the view's slot +0x28)	// NAME 3 agree qwen+sonnet; was Unknown084
	LoginTaskClass *LoginTask;							// +0x88 (the character view's task)	// NAME 3 agree qwen+sonnet; was Unknown088
	int PendingAction;									// +0x8C  // NAME 2 builder; was Unknown08C
	int SelectedSlot;										// +0x90 (the selected slot, -1 for none)	// NAME 3 agree qwen+sonnet; was Unknown090
	bool Unknown094;									// +0x94
	bool Unknown095;									// +0x95
	bool Unknown096;									// +0x96
	bool Unknown097;									// +0x97
	bool Unknown098;									// +0x98
	GadgetClass *Buttons[NUM_SELECTION_BUTTONS];		// +0x9C (Unknown_B7B8E0's buttons)  // NAME 2 builder; was Unknown09C
	AvatarClass *Avatars[MAX_CHARACTER_SLOTS];			// +0xBC (the five avatars)	// NAME 3 agree qwen+sonnet; was Unknown0BC
	GadgetClass *AvatarGadgets[MAX_CHARACTER_SLOTS];	// +0xD0	// NAME 3 agree qwen+sonnet; was Unknown0D0
	bool SlotUsed[MAX_CHARACTER_SLOTS];					// +0xE4	// NAME 3 agree qwen+sonnet; was Unknown0E4
	float DeleteCountdown;									// +0xEC (slot +0x60: a countdown, then +0xF4 is selected)	// NAME 3 agree qwen+sonnet; was Unknown0EC
	float CooldownTimer;								// +0xF0 (slot +0x60: a countdown, 30 after a selection)  // NAME 2 builder; was Unknown0F0
	int DeletingSlot;									// +0xF4  // NAME 2 builder; was Unknown0F4
	bool Unknown0F8;									// +0xF8
	bool Unknown0F9;									// +0xF9
	bool Unknown0FA;									// +0xFA
	bool Unknown0FB;									// +0xFB
	bool Unknown0FC;									// +0xFC
	bool Unknown0FD;									// +0xFD
	int HighlightedSlot;										// +0x100	// NAME 3 agree qwen+sonnet; was Unknown100
	LayerClass *Layer;									// +0x104 (the constructor's)  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<RenderObjClass> BuddyReferralUI;		// +0x108 (G_ASSERT 'BuddyReferralUI')  // NAME 5 assert: ui_avsel.cpp l.1160
	GadgetClass *ReferralButtons[NUM_REFERRAL_BUTTONS];	// +0x10C (Unknown_B7B960's buttons)	// NAME 3 agree qwen+sonnet; was Unknown10C
	FontSysEditGadget *ReferralEditBox;						// +0x114	// NAME 3 agree qwen+sonnet; was Unknown114
	GadgetClass *ReferralButton;							// +0x118 ('click_me')	// NAME 3 agree qwen+sonnet; was Unknown118
	StringClass ReferralName;								// +0x11C	// NAME 3 agree qwen+sonnet; was Unknown11C
	bool ReferralPending;									// +0x120	// NAME 3 agree qwen+sonnet; was Unknown120
};

#endif // UI_AVSEL_H
