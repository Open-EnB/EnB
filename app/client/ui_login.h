// Earth & Beyond client (reconstruction): app\client\ui_login.h, the login window of ui_login.cpp (RTTI
// LoginInterface). One definition of the class, ui_login.cpp's; charview.cpp held a constructor-only view
// (audit 2026-11-29, item #2).
#ifndef UI_LOGIN_H  // NAME 2 builder [ui_login.h]: named after ui_login.cpp, the file that defines its class
#define UI_LOGIN_H
#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"
class UIViewClass;
class LayerClass;
class RenderObjClass;
class GadgetClass;
class FlashingGadgetEvent;
class LoginTaskClass;
class FontSysEditGadget;
class CharacterViewClass;
typedef CharacterViewClass LoginViewClass;	// NAME 3 agree qwen+sonnet: neutral (D10)

class LoginInterface : public InterfaceMemberClass	// NAME 5: the client's RTTI (0xB817A8: SignalBaseClass::MemberCallback<GadgetClass,LoginInterface,...>)
{
public:
	LoginInterface(UIViewClass *view, LayerClass *layer);	// 0x5ACB80 (charview.cpp's 0x679160: the view and its +0x74)  // NAME 1 [view, layer, LoginInterface 5 rtti]: what 0x679160 passes
	virtual ~LoginInterface();							// 0x5AD380 (slot 0x5AD350)	// NAME 2 builder
	virtual void Update_Render();							// 0x5AD540 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5AD610 (the buttons)  // NAME 2 d24 [key 2 builder]: override of the NAME 5 virtual
	void Unknown_5ADA50();								// 0x5ADA50 (slot +0x60's first call)	// NAME 1 neutral
	void Unknown_5AEA60();								// 0x5AEA60 (once the task's +0x1D is set: the account expiry)	// NAME 1 neutral
	bool Unknown_5AE120();								// 0x5AE120: no character in any of the five slots	// NAME 1 neutral
	void Enable_Buttons();								// 0x5AE160: the buttons on	// NAME 5 thunk probable; was Unknown_5AE160
	void Disable_Buttons();								// 0x5AE240: the buttons off	// NAME 5 thunk probable; was Unknown_5AE240
	void Unknown_5AE320();								// 0x5AE320 (FAIL_IF '!textptr')	// NAME 1 neutral
	void Unknown_5AE390();								// 0x5AE390: the focus to the next text gadget	// NAME 1 neutral
	void Unknown_5AE450();								// 0x5AE450: the name and password handed to the task	// NAME 1 neutral
	void Unknown_5AE590();								// 0x5AE590: the account menu shown (G_ASSERT 'AccountMenu')	// NAME 1 neutral
	void Unknown_5AE7F0();								// 0x5AE7F0: the account menu hidden (G_ASSERT 'AccountMenu')	// NAME 1 neutral
	void Unknown_5AE8E0(bool on);						// 0x5AE8E0: the account menu's buttons  // NAME 3 agree qwen+sonnet [on, Unknown_5AE8E0 1 neutral]: neutral
	void Unknown_5AE9D0(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x5AE9D0 (FAIL_IFs '!event', '!gadget': the event's gadget)  // NAME 3 agree qwen+sonnet [event, sender 1 neutral, Unknown_5AE9D0 1 neutral]: the FAIL_IF's / the callback's type

	GadgetClass *AccountButtons[4];						// +0x84 (the account menu's 'BUTTON01' ..)  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<RenderObjClass> AccountMenu;			// +0x94 ('FE13A')  // NAME 2 builder: the G_ASSERT's
	LoginViewClass *Get_Character_View() { return(CharacterView); }	// NAME 3 agree qwen+sonnet: neutral (D10)
	LoginViewClass *CharacterView;						// +0x98 (the view's slot +0x28)  // NAME 3 agree qwen+sonnet: tsk_login.h's
	LoginTaskClass *Get_Task() { return(Task); }		// NAME 3 agree qwen+sonnet: neutral (D10)
	LoginTaskClass *Task;								// +0x9C (the character view's +0x14's slot +0x08)  // NAME 3 agree qwen+sonnet: neutral (D10)
	int AccountMenuStep;										// +0x0A0 (the account menu's step: 11, 12)	// NAME 3 agree qwen+sonnet; was Unknown0A0
	FontSysEditGadget *NameGadget;						// +0xA4 ('Name_fe01a')  // NAME 3 agree qwen+sonnet: its model's name
	FontSysEditGadget *PasswordGadget;					// +0xA8 ('Password_fe01a')  // NAME 3 agree qwen+sonnet: its model's name
	bool Unknown0AC;									// +0xAC	// NAME 1 neutral
	int Unknown0B0;										// +0xB0 (the rejections: 'RejectedOnce', 'RejectedTwice')	// NAME 1 neutral
	GadgetClass *Buttons[5];							// +0xB4 ('BUTTON_NAME' ..)  // NAME 3 agree qwen+sonnet: neutral (D10)
	struct LoginInputFlagsStruct {	// NAME 2 builder: +0xC8..0xCD block input together at 0x5AD610, like ClassSelectInterface::Flags at 0x575660
		LoginInputFlagsStruct() : Unknown0C8(false), Unknown0C9(false), Unknown0CA(false), Unknown0CB(false), Unknown0CC(false), Unknown0CD(false) {}	// NAME 2 builder: 0x5ACB80 schedules button setup on either side of these stores
		bool Unknown0C8;									// +0xC8	// NAME 1 neutral: tested at 0x5AD610, never set here
		bool Unknown0C9;									// +0xC9	// NAME 1 neutral: set on login or an active message box
		bool Unknown0CA;									// +0xCA	// NAME 1 neutral: waits for FE01A-1 to finish
		bool Unknown0CB;									// +0xCB	// NAME 1 neutral: waits for FE01A-2 and the narrator
		bool Unknown0CC;									// +0xCC	// NAME 1 neutral: tested at 0x5AD610, never set here
		bool Unknown0CD;									// +0xCD	// NAME 1 neutral: tested at 0x5AD610, never set here
	} InputFlags;										// NAME 2 builder: the six Process_Input guards
	bool NarratorSpeaking;									// +0xCE	// NAME 3 agree qwen+sonnet; was Unknown0CE
	int Focus;											// +0xD0 (0 the name, 1 the password, -1 none)  // NAME 3 agree qwen+sonnet: what it holds
	LayerClass *Layer;									// +0xD4  // NAME 3 agree qwen+sonnet: what it holds
	bool Unknown0D8;									// +0xD8	// NAME 1 neutral
	bool Unknown0D9;									// +0xD9	// NAME 1 neutral
	bool AccountExpiryShown;									// +0xDA	// NAME 3 agree qwen+sonnet; was Unknown0DA
};
#endif // UI_LOGIN_H
