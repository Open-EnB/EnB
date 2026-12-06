// Earth & Beyond client (reconstruction): app\client\ui_buff.h, the buff display (the client's ui_buff.cpp per its
// asserts, 'e:\build\beta\G\app\Client\ui_buff.cpp'; this header's name is provisional, NAME 1). Laid out from the
// constructor 0x5608D0 and the destructor 0x560A10.
#ifndef UI_BUFF_H  // NAME 1 [ui_buff.h]: provisional header name for ui_buff.cpp
#define UI_BUFF_H

#include "sclient.h"

class BuffGadgetClass;		// gd_buffgadg.h's gadget
struct BuffDataClass;		// gd_buffgadg.h's buff values

// The buff display (0xEC bytes, tables 0xAEFDD0 / 0xAEFDC4 / 0xAEFDB8; the main view's +0x1D4, 0x50C690 makes it, and
// 0x69B5E0): a 'TSI02A' mesh, the strings of 'fc_buff.ini' and a gadget per slot of the ship's BuffArray
class BuffInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	enum { MAX_BUFFS = 15 };	// NAME 3 agree qwen+sonnet: the ship's BuffArray's count (the loops' 15)

	BuffInterface(UIViewClass *view, LayerClass &layer);	// 0x5608D0 (0xEC bytes; slot 0x5609E0)  // NAME 1 [view, layer]: the base 0x5BB250's (0x50C690 passes the main view)  // NAME 5 thunk probable (sigpass 2026-12-05): LayerClass & (not const): on order with it
	virtual ~BuffInterface();								// 0x560A10
	virtual void Activate();							// 0x560B30 (the base's, once: Unknown_AC)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x560B60 (the base's, once)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x560B90 (0x561030, then the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses

	void Unknown_560BC0(const BuffDataClass &info, int slot);	// 0x560BC0 (the slot's gadget updated)  // NAME 1 [info]: neutral; NAME 2 builder [slot]: the asserts' 'BuffTable[slot]'
	void Add_Buff(const char *type, const BuffDataClass &info, int slot);	// 0x560D20 (the slot's gadget made: 'buff%02d')  // NAME 3 agree qwen+sonnet [type 1 neutral, info 1 neutral, slot 2 builder]; was Unknown_560D20: neutral / the asserts'
	private: void Remove_Buff(int slot); public:						// 0x560FA0 (the slot's gadget taken off; inlined into the others)  // NAME 2 builder [slot]: the asserts'  // NAME 5: thunk order probable, binary.md 5.11
	void Play_Buff_Sound(bool good);					// 0x561B40 (click1c.wav for a good buff, else cost.wav; inlined into the others)  // NAME 3 agree qwen+sonnet [good 1 neutral]; was Unknown_561B40: what it tells (BuffInfoClass::IsGoodBuff)
	void Update_Buffs();								// 0x561030 (the ship's BuffArray to the slots; 'frame' hidden without buffs)	// NAME 3 agree qwen+sonnet; was Unknown_561030

	int IsShown;										// +0xAC: 1 while slot +0x58 has run (slot +0x5C clears it)	// NAME 3 agree qwen+sonnet; was UnknownAC
	BuffGadgetClass *BuffTable[MAX_BUFFS];			// +0xB0  // NAME 2 builder: the asserts' 'BuffTable[slot]'
};

#endif // UI_BUFF_H
