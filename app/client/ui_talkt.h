// Earth & Beyond client (reconstruction): app\client\ui_talkt.cpp's talk tree (0x180 bytes; table 0xAF8B4C / 0xAF8B40 /
// 0xAF8B34; client 0x64B6E0-0x64EF40). sclient.h includes it after the class's base. SpaceClientClass's +0x1298 holds it or
// ui_talkt_space.cpp's (derived) +0x129C; the starbase view's +0x190 is one (0x69F8F0 hands &+0x190 straight to 0x74C9D0).
// Base: 0x64B6E0 calls 0x5BB320, and the slots +0x88 / +0x8C of its table are MeshInterfaceClass's 0x543750 / 0x543770.
#ifndef UI_TALKT_H
#define UI_TALKT_H

#include "vector2i.h"

class TalkTreePacketClass;
struct TalkTreeResponseStruct;
class UIMeshBttnClass;
class FontSys;
class SplitStringFontClass;
class AudibleSoundClass;
class TradeInterface;
class DynamicWindowClass;
class TalkTreeInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed
{
public:
	TalkTreeInterface(SpaceClientClass *client, int mode);	// 0x64B6E0 (the starbase view's 0x69F8F0 passes its client and 1; ui_talkt_space.cpp's 0x64F310 its client and 0)  // NAME 3 agree qwen+sonnet [client, mode 2 builder]: neutral / indexes the meshes 'TLI00A' / 'TLI02A'
	~TalkTreeInterface();							// 0x64B940 (table 0xAF8B4C; slot 0x64B910)
	virtual void One_Time();					// +0x54 0x64BCA0  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();					// +0x58 0x64C800  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();					// +0x5C 0x64C8D0	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();					// +0x60 0x64D770  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// +0x64 0x64DA40  // NAME 5 thunk confirmed; was Unknown_64
	virtual bool Process_Input(int event_id);		// +0x68 0x64D400  // NAME 2 builder [event_id]: the FAIL_IFs'  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x64CC40  // NAME 5 thunk confirmed [view 2, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Process_Packet(TalkTreePacketClass *packet);	// +0x90 0x64CC90 (TALK_TREE 84)	// NAME 5 thunk confirmed [packet 3 agree]: thunk order probable, binary.md 5.11

	const char *Unknown_64CF90();				// 0x64CF90: NPCText, NULL when empty (the starbase view's 0x69C8F0)
	const char *Unknown_64CFC0();				// 0x64CFC0: PlayerReplyText, NULL when empty
	void Unknown_64CFF0();						// 0x64CFF0: NPCText emptied
	bool Unknown_64D3E0();						// 0x64D3E0: Quit_Talk_Tree(+0x158)
	bool Unknown_64EEA0();						// 0x64EEA0: the trade window is the active one
	void Unknown_64EED0();						// 0x64EED0 (0x742530)
	void Unknown_64D230(int action);			// 0x64D230 (TALK_TREE_ACTION 86)  // NAME 3 agree qwen+sonnet [action]: the FAIL_IF's
	void Set_NPC_Name(const std::string &name);	// 0x64C7B0 (FAIL_IF '!NPCName'; ui_talkt_space.cpp's 0x64F630 passes the avatar's full name)  // NAME 5 thunk probable [name 1]: what 0x64F630 passes
	void Unknown_64D360(char *text);			// 0x64D360: a line's text up to its '/' markers  // NAME 3 agree qwen+sonnet [text]: what it edits
	void Unknown_64D100();						// 0x64D100: PlayerReplyText, the answers and the full answer's window cleared
	void Unknown_64DB20(bool restart);			// 0x64DB20: the next page of NPC lines  // NAME 3 agree qwen+sonnet [restart]: what it does
	bool Unknown_64DD50();						// 0x64DD50: fills NPCLines, true when a line was shown
	bool Unknown_64DF80(bool clear);			// 0x64DF80: fills the answers, true when there are any  // NAME 3 agree qwen+sonnet [clear]: what it does
	void Unknown_64E370(const RefCountPtr<InterfaceMemberClass> &ui, bool quit);	// 0x64E370 (G_ASSERT '!ActiveUI')  // NAME 3 agree qwen+sonnet [ui 1, quit 2]: what +0x160, +0x164 get
	void Unknown_64E430(bool quit);				// 0x64E430: the trade window  // NAME 3 agree qwen+sonnet [quit]: what +0x164 gets
	void Unknown_64E640();						// 0x64E640: the speech stopped, NpcSoundFileName emptied
	void Unknown_64E7A0();						// 0x64E7A0: the full answer's window follows the mouse-over answer
	void Unknown_64EDC0(bool more_text);		// 0x64EDC0: 'More' or 'Done' on BTTN_MORE  // NAME 3 agree qwen+sonnet [more_text]: what it does

	int Mode;									// +0xAC  // NAME 3 agree qwen+sonnet: neutral (D10): indexes the mesh and style suffixes
	std::vector<TalkTreeResponseStruct> Responses;	// +0xB0  // NAME 3 agree qwen+sonnet: the FAIL_IF's 'Responses.size()'
	UIMeshBttnClass *Buttons[10];				// +0xC0 (by gadget id: 1-5 the answers, BTTN_MORE 7)  // NAME 3 agree qwen+sonnet: the FAIL_IF's 'Buttons[BTTN_MORE]'
	char *IniFileName;								// +0xE8 ('fa_%s.ini')  // NAME 3 agree qwen+sonnet; was FontFile: what it holds
	int NPCLineWidth;							// +0xEC  // NAME 3 agree qwen+sonnet: what it holds
	int AnswerLineWidth;						// +0xF0  // NAME 3 agree qwen+sonnet; was PlayerLineWidth: what it holds
	int NextLine;								// +0xF4  // NAME 2: what it holds
	RefCountPtr<FontSys> NPCLines[6];			// +0xF8  // NAME 2 builder: the G_ASSERT's 'NPCLines[lp]'
	RefCountPtr<FontSys> NPCName;				// +0x110  // NAME 5 assert: ui_talkt.cpp l.267
	RefCountPtr<FontSys> ReplyFont;					// +0x114 ('Reply_%s')  // NAME 3 agree qwen+sonnet; was Reply: the style's name
	SplitStringFontClass *NPCTextSplit;				// +0x118  // NAME 3 agree qwen+sonnet; was NPCSplit: what it holds
	std::string NpcSoundFileName;						// +0x11C (TALK_TREE's NPCSoundFileName)  // NAME 3 agree qwen+sonnet; was SpeechFile: what it holds
	RefCountPtr<AudibleSoundClass> NPCSpeechHandle;	// +0x12C  // NAME 5 assert: ui_talkt.cpp l.708
	std::string NPCText;						// +0x130  // NAME 2: what it holds
	std::string PlayerReplyText;						// +0x140  // NAME 3 agree qwen+sonnet; was PlayerText: what it holds
	bool Unknown150;							// +0x150: Unknown154 to send (SELECT_TALK_TREE 85)
	int SelectedResponse;								// +0x154: the Selection to send	// NAME 3 agree qwen+sonnet; was Unknown154
	int QuitAction;								// +0x158: Quit_Talk_Tree when below 0	// NAME 3 agree qwen+sonnet; was Unknown158
	RefCountPtr<TradeInterface> TradeWindow;			// +0x15C  // NAME 3 agree qwen+sonnet; was TradeUI: what it holds (0x650560)
	RefCountPtr<InterfaceMemberClass> ActiveUI;		// +0x160  // NAME 5 assert: ui_talkt.cpp l.325
	bool Unknown164;							// +0x164
	RefCountPtr<DynamicWindowClass> Unknown168;	// +0x168 ('TALK_TREE_WINDOW')
	bool Unknown16C[5];							// +0x16C: the answer was cut, by answer
	int Unknown174;								// +0x174: the answer shown in +0x168, -1 for none
	Vector2i Unknown178;							// +0x178, +0x17C  // NAME 1 neutral: paired zero stores at 0x64B843 / 0x64B849, no later use found
	// Inferred from the store order. Vector2i keeps both ints, as in dynamic_window_background.h.
};

#endif
