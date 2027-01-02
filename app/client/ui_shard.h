// Earth & Beyond client (reconstruction): app\client\ui_shard.h, the galaxy (shard) select window of character
// creation (the client's ui_shard.cpp per its FAIL_IF; this header's name is provisional, NAME 1). Notes at the end
// of ui_shard.cpp.
#ifndef UI_SHARD_H  // NAME 1 [ui_shard.h]: provisional header name for ui_shard.cpp
#define UI_SHARD_H

#include "intrface.h"
#include "..\common\unknown_galaxy.h"
#include <vector>

class GadgetClass;
class LayerClass;
class LoginTaskClass;
class FontSysEditGadget;
class CharacterViewClass;

// The galaxy select window (ui_shard.cpp's __FILE__ 0xB89390, the FAIL_IF 'ShardSelection < 0 || ShardSelection >=
// (int)SortedGalaxies.size()'; layout fa_fe02a.ini on the model FE02A), 0xEC bytes, tables 0xAF76A0 / 0xAF7694 /
// 0xAF7688. The character view's mode 5 (LoginTaskClass step 5): after the ship, or for a character not yet
// registered; its Accept names the character and sends the creation (LoginTaskClass slot +0x48).
class ShardInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed
{
public:
	ShardInterface(UIViewClass *view, LayerClass &layer);	// 0x615A50 (charview.cpp's 0x679160, mode 5)  // NAME 5 thunk confirmed [view 2 builder, layer 2 builder]: as LoginInterface's; ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	virtual ~ShardInterface();			// 0x616090 (0x616060 the deleting one)
	virtual void Update_Render();						// +0x60 0x616220 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);				// +0x68 0x6164E0 (the events)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual

	void Unknown_616A10();							// 0x616A10 (the frame: the narrator, the task's answer)
	void Unknown_616DA0();							// 0x616DA0 (the six rows: galaxy names and populations)
	private: void Update_Arrows(); public:							// 0x617190 (the up / down arrows on or off)	// NAME 5 thunk probable; was Unknown_617190
	private: void Scroll_Up(); public:							// 0x617270 (one row up; inlined in slot +0x68)	// NAME 5 thunk probable; was Unknown_617270
	private: void Scroll_Down(); public:							// 0x6172A0 (one row up/down; inlined in slot +0x68)	// NAME 5 thunk probable; was Unknown_6172A0
	private: void Enable_Buttons(); public:							// 0x617310 (the buttons on; Accept dimmed without a name and a galaxy)	// NAME 5 thunk probable; was Unknown_617310
	private: void Disable_Buttons(); public:							// 0x617540 (the buttons off, their texts dimmed)	// NAME 5 thunk probable; was Unknown_617540
	void Unknown_617660(bool named);				// 0x617660 (the name button's texture: green once named)  // NAME 3 agree qwen+sonnet [named]: what it selects
	void Unknown_6176F0();							// 0x6176F0 (SortedGalaxies from the task's list, by +0x54)
	void Unknown_6179D0(int row);					// 0x6179D0 (a row picked; inlined in slot +0x68)  // NAME 3 agree qwen+sonnet [row]: neutral
	int Unknown_617A10();							// 0x617A10 (the picked galaxy's ID; the FAIL_IF)
	void Unknown_617AA0();							// 0x617AA0 (the tutorial skip toggled; inlined in slot +0x68)

	CharacterViewClass *CharacterView;				// +0x84 (the view's slot +0x28)  // NAME 3 agree qwen+sonnet: as ui_class.h's
	LoginTaskClass *LoginTask;						// +0x88 (the view's +0x14's slot +0x08)  // NAME 3 agree qwen+sonnet: as ui_class.h's
	int ShardOffset;								// +0x8C (the first row shown)	// NAME 5 assert: the 2002 build's FAIL_IF '(int)SortedGalaxies.size() <= ShardOffset' (0x5EA330, retail 0x616DA0); was FirstRow, Unknown8C
	int ShardSelection;								// +0x90 (-1: none)  // NAME 5 assert: ui_shard.cpp l.707
	int ExitMode;									// +0x94 (how it leaves: 9 next, 10 back)	// NAME 3 agree qwen+sonnet; was Unknown94
	FontSysEditGadget *NameGadget;					// +0x98 ('Name_fe02a')  // NAME 3 agree qwen+sonnet: as ui_login.cpp's
	bool NameSet;									// +0x9C (a name is set)	// NAME 3 agree qwen+sonnet; was Unknown9C
	bool SkipTutorial;									// +0x9D (skip the beginner tutorial: the creation's last argument)	// NAME 3 agree qwen+sonnet; was Unknown9D
	bool Unknown9E;									// +0x9E (tutorial.dat read)
	GadgetClass *Buttons[10];						// +0xA0 ('button_shard00' .. 'exit', ids 1-10)  // NAME 3 agree qwen+sonnet: as ui_class.h's
	GadgetClass *Arrows[2];							// +0xC8 ('button_up', 'button_down', ids 13, 14)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool UnknownD0;									// +0xD0
	bool QuitBoxUp;									// +0xD1 (the quit box is up)	// NAME 3 agree qwen+sonnet; was UnknownD1
	bool NarratorIntroRunning;									// +0xD2 (the narrator's first animation runs)	// NAME 3 agree qwen+sonnet; was UnknownD2
	bool NarratorOutroRunning;									// +0xD3 (the narrator's last animation runs)	// NAME 3 agree qwen+sonnet; was UnknownD3
	bool UnknownD4;									// +0xD4
	bool UnknownD5;									// +0xD5
	std::vector<GalaxyInfoClass> SortedGalaxies;	// +0xD8 (0x60 bytes each)  // NAME 2 builder: the FAIL_IF's
	bool UnknownE8;									// +0xE8 (the creation sent: waiting for the answer)
};

#endif // UI_SHARD_H
