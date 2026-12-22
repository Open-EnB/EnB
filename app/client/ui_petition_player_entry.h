// Earth & Beyond client (reconstruction): app\client\ui_petition_player_entry.h, the petition's page about other
// players (the entry window and a name box, 'hsi03a'). The client's asserts name the file
// (e:\build\beta\G\app\Client\ui_petition_player_entry.cpp); this header's name follows it (NAME 1, provisional).
#ifndef UI_PETITION_PLAYER_ENTRY_H  // NAME 1 [ui_petition_player_entry.h]: provisional header name for ui_petition_player_entry.cpp
#define UI_PETITION_PLAYER_ENTRY_H

#include <string>
#include "ui_petition_entry.h"

// The players page (0xBC bytes, tables 0xAF53A8 / 0xAF539C / 0xAF5390): the entry window with the name box; its submit
// sends a PetitionPacketClass with the names as the player list
class PetitionPlayerEntryInterface : public PetitionEntryInterface  // NAME 5 thunk confirmed; was UIPetitionPlayerEntryClass: 6 of 10 slots land, chance 1.4e-11 (FS 2026-12-04)
{
public: class NameInterface;
	PetitionPlayerEntryInterface(SpaceClientClass *client, int unknown0B8);	// 0x5D6080 (deleting 0x5D60D0)  // NAME 5 thunk confirmed [client 2, unknown0B8 2]
	virtual ~PetitionPlayerEntryInterface();				// 0x5D6100  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D61E0 (the entry window's, then the name box over it)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D6440 (with the name box)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D6480 (with the name box)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D64C0 (the dialog's answer: G_ASSERT 'choice == USER_SELECT_OK')  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// +0x64 0x5D6530 (the entry window's)  // NAME 5 thunk confirmed; was Unknown_64
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D6400 (the name box off the view first)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Unknown_88(const RefCountPtr<RenderObjClass> &robj, const char *bone_name);	// +0x88 0x5D6370 (the name box first)  // NAME 1 neutral [robj 1, bone_name 1]
	virtual void Unknown_8C(const RefCountPtr<RenderObjClass> &robj);	// +0x8C 0x5D63C0 (the name box first)  // NAME 1 neutral [robj 1]
	virtual bool Unknown_A0();							// +0xA0 0x5D6550 (FAIL_IF '!Get_Client()': the petition sent with the names)  // NAME 1 neutral
	virtual bool Show_Dialog(const char *type);			// +0xA4 0x5D6840 (the entry window's)  // NAME 2 builder [type 2]
	virtual bool Close_Dialog();						// +0xA8 0x5D6870 (the entry window's)  // NAME 2 builder
	virtual bool Has_Text(bool warn);					// +0xAC 0x5D6890 (the names first; else 'PETITION_PLAYER_ENTRY_NO_DATA' when warn)  // NAME 2 builder [warn 2]

	RefCountPtr<NameInterface> PlayerName;	// +0xB4 (the name box)  // NAME 1: what it holds
	int Unknown0B8;										// +0xB8 (the packet's second GameID)
};

// The players' name box (0xA4 bytes, tables 0xAF5494 / 0xAF5488 / 0xAF547C; model 'hsi03a', 'fa_hsi03a.ini'): a text
// box the target's name can be imported into (button 1 'exit_Import'), kept beside the page
class PetitionPlayerEntryInterface::NameInterface : public ChatPanelUIBase	// NAME 5 thunk confirmed; was UIPetitionPlayerNameClass: the name box
{
public:
	NameInterface(SpaceClientClass *client);			// 0x5D6AA0 (deleting 0x5D6AF0; inlined in 0x5D61E0)  // NAME 1 [client]: ChatPanelUIBase's
	virtual ~NameInterface();				// 0x5D6B20  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D6BC0 ('hsi03a': 'exit_Import', 'Entry_Field01', the name box)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Update_Render();							// +0x60 0x5D6DC0 (FAIL_IF '!NameEditor': the name box's text through 0x4BE9D0 while it has the focus)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5D6EE0 (FAIL_IF '!NameEditor', '!sclient': 1 the target's name imported, 2 the focus)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	bool Get_Names(std::string &names);					// 0x5D7150 (the names typed, when more than 2 printable characters; inlined at 0x5D6550 / 0x5D6890)  // NAME 3 agree qwen+sonnet [names, Get_Names 1 neutral]: what it does

	FontSysEditGadget *NameEditor;						// +0xA0 'Entry_Field01' (id 8, 'PLAYER_NAME_hsi03a')  // NAME 2 builder: the FAIL_IF '!NameEditor'
};

#endif // UI_PETITION_PLAYER_ENTRY_H
