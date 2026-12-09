// Earth & Beyond client (reconstruction): app\client\ui_chat_window_split.h, the split chat window (the client's
// ui_chat_window_split.cpp, 0x571EE0-0x5734CF, by the object after ui_chat_window.cpp's; this header's name is
// provisional, NAME 1). The chat panel's ChatInt holds one (0x56C180: the kinds 0..2). Laid out from the constructor
// 0x571F00 (0x120 bytes) and the table 0xAF052C (CW2, 2026-11-08); its file is not rebuilt yet.
#ifndef UI_CHAT_WINDOW_SPLIT_H  // NAME 1 [ui_chat_window_split.h]: provisional header name for ui_chat_window_split.cpp
#define UI_CHAT_WINDOW_SPLIT_H

#include "ui_chat_window.h"

class HAnimComboClass;			// hanim.h's
class HAnimComboDataClass;		// hanim.h's
class ResizeGadget;		// gd_resize.h's

// One of the window's two resize handles (0x14 bytes, at +0xF0 and +0x104; destructor 0x573430, inline in 0x572040)
struct ChatWinSplitResizeStruct	// NAME 1: neutral (D10)
{
	ChatWinSplitResizeStruct() : AnimData(NULL), Gadget(NULL), Unknown08(-1), Unknown0C(0), Unknown10(0) {}
	inline ~ChatWinSplitResizeStruct();					// 0x573430 (ui_chat_window_split.cpp)
	HAnimComboDataClass *AnimData;						// +0x00 (the handle's animation data)	// NAME 3 agree qwen+sonnet; was Unknown00
	ResizeGadget *Gadget;						// +0x04 (the handle's resize gadget)	// NAME 3 agree qwen+sonnet; was Unknown04
	unsigned int Unknown08;								// +0x08 (-1: the saved value; 0x5732A0 sets the animation's frame to it)
	int Unknown0C;										// +0x0C
	unsigned int Unknown10;								// +0x10 (0x5732A0's upper bound for +0x08)
};

// The split chat window (0x120 bytes; constructor 0x571F00, table 0xAF052C: slots +0x00 0x572010, +0x54 0x5723B0,
// +0x58 0x572DE0, +0x5C 0x572E00, +0x60 0x572E20, +0x68 0x572EE0, +0xA8 0x573220)
class ChatWindowSplitInterface : public ChatWindowInterface  // NAME 5 thunk confirmed
{
public:
	ChatWindowSplitInterface(SpaceClientClass *client, ChatHistoryManager *history, ChatGadgetClass *edit, int kind);	// 0x571F00 (0x56C180: the panel's +0x13C, +0x140 and the kind 0..2)  // NAME 1 neutral [client 1, history 1, edit 1, kind 1]: what 0x56C180 passes
	virtual ~ChatWindowSplitInterface();					// 0x572040 (deleting 0x572010)
	virtual void One_Time();							// +0x54 0x5723B0 (the set-up: 'ChatWinSplit_*')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x572DE0	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x572E00	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x572E20  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x572EE0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_A8();							// +0xA8 0x573220 (the base's, then the resize gadgets shown or hidden with the frame)

	void Unknown_5732A0(unsigned int size, unsigned int split);	// 0x5732A0 (FAIL_IF '!AnimCombo' l.331: the two values clamped, the animations' frames set)  // NAME 1 [size, split]: the options they are saved as

	int Kind;										// +0xE8 (the kind: 0 'ChatWinSplit_None', 1 'ChatWinSplit_Vert', 2 'ChatWinSplit_Horz')	// NAME 3 agree qwen+sonnet; was UnknownE8
	HAnimComboClass *AnimCombo;							// +0xEC (the frame's animation combo: the two resize animations)  // NAME 5 assert: ui_chat_window_split.cpp l.331; was UnknownEC
	ChatWinSplitResizeStruct SizeHandle;					// +0xF0 (the size: saved as the option '<prefix>Size')	// NAME 3 agree qwen+sonnet; was UnknownF0
	ChatWinSplitResizeStruct SplitHandle;				// +0x104 (the split: saved as the option '<prefix>Split')	// NAME 3 agree qwen+sonnet; was Unknown104
	bool IsHorizontal;									// +0x118 (the kind is 2)	// NAME 3 agree qwen+sonnet; was Unknown118
	const char *OptionPrefix;								// +0x11C (the options' name prefix: 'ChatWinSplit_None' / '_Vert' / '_Horz' by the kind)	// NAME 3 agree qwen+sonnet; was Unknown11C
};

#endif
