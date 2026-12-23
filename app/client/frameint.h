// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\frameint.h (PROVISIONAL, D137: frameint.cpp's header; its __FILE__ 0xB790A4)
*/
#ifndef FRAMEINT_H
#define FRAMEINT_H

#include "intrface.h"

class SimpleSceneClass;
class StringClass;

// frameint.cpp's interface (0x90 bytes, tables 0xAEED2C / 0xAEED20 / 0xAEED14): the frame rate (the main view's
// 0x50C690 makes it over its +0x24 scene and registers it). Every frame it smooths the rate, keeps its lowest and
// highest, shows the memory statistics or the free texture memory as the client's display mode asks, and reports
// 'Frame Rate = %4.0f' under 'Render'; its key (0x54, modifier 0x400) resets the lowest and highest.
class FrameTimerInt : public InterfaceMemberClass	// NAME 5 thunk probable: 7 of 9 thunk slots land under the name (docs/data/name-bounties.md); was FrameInterfaceClass
{
public:
	FrameTimerInt(UIViewClass *view, SimpleSceneClass *scene);	// 0x53E970  // NAME 5 thunk probable [view 1, scene 1]: the class name; the parameters are what 0x50C690 passes
	virtual ~FrameTimerInt();						// 0x53EA70 (deleting 0x53EA40)  // NAME 5 thunk probable: the class name
	virtual void One_Time();							// +0x54 0x53EAA0 (empty)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x53EAC0 (the base's)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x53EAE0 (the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x53EB00 (the frame: the rate, the statistics, Message_Stat)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	void Build_Memory_Statistics(StringClass &text);	// (inline in frameint.cpp, no client copy: slot +0x60's display mode 4)  // NAME 2 builder [text 2]: what it builds (the 'Total: %3.3fMb' memory page)
	virtual bool Process_Input(int key);					// +0x68 0x53F2A0 (key 0: the lowest and highest reset; G_ASSERT line 299 otherwise)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual

	float FrameRate;									// +0x84 (nine tenths the last, one tenth this frame's)  // NAME 2: 'Frame Rate = %4.0f'
	float MinFrameRate;									// +0x88 (starts at 99.4)  // NAME 3 agree qwen+sonnet: what it keeps
	float MaxFrameRate;									// +0x8C (starts at 0)  // NAME 3 agree qwen+sonnet: what it keeps
};

#endif
