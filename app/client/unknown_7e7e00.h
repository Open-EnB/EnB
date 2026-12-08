// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL, D137: a neutral name; the object 0x7E7E70-0x7E81AF has no assert, its
**	strings are 'if_check_on.tga' / 'if_check_off.tga')
**
**	The check box: a button gadget (gd_uimesh.h's UIMeshBttnClass, mask 0x11) that shows one of two textures.
**	Table 0xB075E4 (41 slots: RenderObjGadgetClass's, +0x2C its own), constructors 0x7E7E70 (with a layer) / 0x7E7F20,
**	destructor 0x7E7FA0, 0x68 bytes; code in unknown_7e7e00.cpp. The windows that tick boxes (ui_friends.cpp,
**	ui_option_channel.cpp, ui_option_check.cpp) and ui_manu.cpp's tech level filters (since run 2026-11-14, S1)
**	take the class from here.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_7E7E00_H  // NAME 1 [unknown_7e7e00.h]: neutral (D137)
#define UNKNOWN_7E7E00_H

#include "gd_uimesh.h"

class CheckGadgetClass : public UIMeshBttnClass  // NAME 5 thunk probable; was CheckBoxGadgetClass: 4 of 6 slots land, chance 1.8e-05 (FS 2026-12-04)
{
public:
	CheckGadgetClass(RenderObjClass *robj, LayerClass &layer, unsigned int flags);	// 0x7E7E70 (UIMeshBttnClass 0x675240 with mask 0x11; ui_manu.cpp's 0x5B6410 passes 0, or 0x55)  // NAME 5 thunk probable agree qwen+sonnet [robj 1 neutral, layer 1 neutral, flags 1 neutral]: the base's: ctors take a non-const LayerClass &, 7 of 21 slots, chance 9.0e-21 (sigpass family)
	CheckGadgetClass(RenderObjClass *robj, unsigned int flags);	// 0x7E7F20 (UIMeshBttnClass 0x675310; ui_chat_panel_base.cpp's 0x56D6F0)  // NAME 1 [robj, flags]: the base's
	virtual ~CheckGadgetClass();						// +0x00 0x7E7FA0 (deleting 0x7E7EF0)  // NAME 5 thunk confirmed: public virtual destructor (??1CheckGadgetClass@@UAE)
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x7E7FC0  // NAME 1 [event, x, y, mask]: the base's
	void Set_Checked(bool checked);						// 0x7E8030 (Checked set, then 0x7E8050)  // NAME 3 agree qwen+sonnet [checked 3 agree]; was Unknown_7E8030: neutral
	void Update_Texture();								// 0x7E8050 (the model's texture: 'if_check_on.tga' or 'if_check_off.tga')	// NAME 3 agree qwen+sonnet; was Unknown_7E8050
	bool Is_Checked() const { return(Checked); }		// (inline: ui_groupopt.cpp's 0x59B380 reads the box through it)  // NAME 2 builder: what it tells
	bool Checked;										// +0x64  // NAME 2: what 0x7E8030 sets
};

#endif
