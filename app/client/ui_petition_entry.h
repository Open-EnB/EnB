// Earth & Beyond client (reconstruction): app\client\ui_petition_entry.h, the petition's entry window (its model
// 'hsi02a', 'fa_hsi02a.ini'; the tooltips' section 'UI_PETITION_ENTRY'). The client's asserts name the file
// (e:\build\beta\G\app\Client\ui_petition_entry.cpp); this header's name follows it (NAME 1, provisional).
#ifndef UI_PETITION_ENTRY_H  // NAME 1 [ui_petition_entry.h]: provisional header name for ui_petition_entry.cpp
#define UI_PETITION_ENTRY_H

#include <string>
#include "ui_chat_panel_base.h"

class GadgetSlider;
class FontSysEditGadget;
class TextEditorGadget;
class DialogBoxInterface;

// The dialog's answers (DialogBoxInterface::Unknown_5890B0; 0 none yet): the asserts 'choice == USER_SELECT_NO' (0x5D4CDA
// compares 2) and 'choice == USER_SELECT_OK' (0x5D64C0 compares 1). inv_transaction.cpp's drop dialog gives NO 1.
enum { USER_SELECT_YES = 1, USER_SELECT_OK = 1, USER_SELECT_NO = 2 };	// NAME 2 builder [USER_SELECT_NO, USER_SELECT_OK]: the asserts'; NAME 1 [USER_SELECT_YES]: neutral

// The entry window (0xB4 bytes, tables 0xAF50D4 / 0xAF50C8 / 0xAF50BC): a subject line and a details editor with
// its slider, exit / back / submit. Leaving with text typed asks first (the dialog 'PETITION_ENTRY_CANCEL'); submit
// without enough text says so ('PETITION_ENTRY_NO_DATA'). The petition's pages derive from it (ui_petition_stuck.cpp
// 0x5D7370, ui_petition_player_entry.cpp 0x5D6080) and send it with slot +0xA0.
class PetitionEntryInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIPetitionEntryClass: 8 of 13 slots land, chance 5.6e-18 (FS 2026-12-04)
{
public:
	PetitionEntryInterface(SpaceClientClass *client);				// 0x5D46E0 (deleting 0x5D4770)  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~PetitionEntryInterface();					// 0x5D47A0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D4890 ('hsi02a': the buttons, the slider, the details editor, the subject line)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D4C20 (Pending cleared; the base's)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D4C40 (InterfaceMemberClass's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D4C60 (FAIL_IF '!SubjectEditor'; the editors' frame, the dialog's answer)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// +0x64 0x5D4DC0 (empty)  // NAME 5 thunk confirmed; was Unknown_64
	virtual bool Process_Input(int key);					// +0x68 0x5D4DE0 (1 exit, 2 back, 3 submit, 4 / 6 the subject's focus, 7 the slider)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_94();							// +0x94 0x5D4F60 (exit: asks first when text was typed)  // NAME 1 neutral
	virtual bool Unknown_A0() { return(true); }			// +0xA0 0x5D4750 (submit: the pages send the petition; ui_petition_stuck.cpp's 0x5D7420)
	virtual bool Show_Dialog(const char *type);			// +0xA4 0x5D53E0 (Confirm made over the view with the dialog type; the editors off)  // NAME 1 [Show_Dialog, type]: what it does; DialogBoxInterface's
	virtual bool Close_Dialog();						// +0xA8 0x5D55E0 (FAIL_IF '!Confirm': Confirm released, the details editor on)  // NAME 3 agree qwen+sonnet: what it does
	virtual bool Has_Text(bool warn);					// +0xAC 0x5D4FD0 (subject and details typed, more than 3 printable characters each; else 'PETITION_ENTRY_NO_DATA' when warn)  // NAME 1 [Has_Text, warn]: what it does

	void Get_Message(std::string &subject, std::string &details) const;	// 0x5D5200 (ui_petition_player_entry.cpp 0x5D6550, ui_petition_stuck.cpp 0x5D7420)  // NAME 1 [Get_Message, subject, details]: what it does  // NAME 5 thunk probable (sigpass 2026-12-05): const A>B: it only reads its editors
	static bool Has_Printable(const char *text, unsigned int count);	// 0x5D5670 (more than count characters above ' '; ui_petition_player_entry.cpp calls it, 0x5D4FD0 inlines it)  // NAME 3 agree qwen+sonnet [text, Has_Printable 1 neutral, count 1 neutral]: what it does
	// (Get_Client: InterfaceMemberClass's inline; the pages' FAIL_IFs '!Get_Client()', 0x5D6550 / 0x5D7420, as CharacterInfoInterface's)

	GadgetSlider *Slider;								// +0xA0 (the details' slider, id 7)  // NAME 3 agree qwen+sonnet: what it is
	FontSysEditGadget *SubjectEditor;						// +0xA4 'Entry_Field00' (id 8, 'SUBJECT_EDIT_hsi02a')  // NAME 5 assert: ui_petition_entry.cpp l.156
	TextEditorGadget *DetailsEditor;				// +0xA8 'message' (id 6, the tooltip 'DETAILS')  // NAME 3 agree qwen+sonnet: its tooltip
	RefCountPtr<DialogBoxInterface> Confirm;			// +0xAC (the dialog Show_Dialog opens)  // NAME 5 assert: ui_petition_entry.cpp l.332
	int Pending;										// +0xB0 (what Closed becomes when the cancel dialog says yes)  // NAME 2: what it holds
};

#endif // UI_PETITION_ENTRY_H
