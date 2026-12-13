// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Interim header (D137): the client holds no string of the header that declares this gadget. Its code, 0x671300-0x671790,
**	is its own object, unknown_671300.cpp (its table 0xAFB278 precedes gd_text_editor.cpp's .rdata); ui_avatr.cpp,
**	ui_cpit.cpp, gd_buffgadg.h and others use the class.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_671300_H  // NAME 1 [unknown_671300.h]: neutral (D137)
#define UNKNOWN_671300_H

#include "gd_uimesh.h"
#include "..\shared\uvcontrl.h"

// The gadget of constructor 0x671300 (0x80 bytes, table 0xAFB278): a button gadget that notes the buttons pressed on it and
// scrolls its texture
class Unknown_671300Class : public UIMeshBttnClass	// NAME 1: neutral (D10)
{
public:
	Unknown_671300Class(RenderObjClass *robj, RenderObjClass *bar_model, LayerClass &layer, int scroll_x, int scroll_y, int flags);	// 0x671300 (UIMeshBttnClass 0x675240 with 0x77)  // NAME 3 agree qwen+sonnet [bar_model, flags, scroll_x, scroll_y, robj 1 neutral, layer 1 neutral, Unknown_671300Class 3]; was unknown2, unknown3: neutral, the base's / was unknown1, unknown4
	Unknown_671300Class(RenderObjClass *robj, RenderObjClass *bar_model, int scroll_x, int scroll_y, int flags);	// 0x671410 (UIMeshBttnClass 0x675310 with 0x77)  // NAME 3 agree qwen+sonnet [bar_model, flags, scroll_x, scroll_y, robj 1 neutral, Unknown_671300Class 3]; was unknown2, unknown3: neutral, the base's / was unknown1, unknown4
	virtual ~Unknown_671300Class();						// +0x00 0x6714F0 (deleting 0x6713E0)
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x671570	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
	virtual void Set_Alpha(float speed);				// +0xA4 0x671650  // NAME 3 agree qwen+sonnet [speed 3 agree]; was Unknown_A4: what 0x6716B0 does with it
	virtual void Unknown_A8();							// +0xA8 0x671670
	virtual void On_Frame_Update();							// +0xAC 0x6716B0 (the buff gadget's 0x665F20: every frame)	// NAME 3 agree qwen+sonnet; was Unknown_AC
	bool Is_Left_Held() { return(Unknown64); }			// inline: +0x64, left mouse button held  // NAME 2 builder
	void Clear_Button_Flags();								// 0x671630 (the buttons' flags off)	// NAME 3 agree qwen+sonnet; was Unknown_671630
	void Unknown_671740(bool on, float speed);			// 0x671740 (ui_cpit.cpp's 0x583510: 1, 1.0f; 0, 0)  // NAME 3 agree qwen+sonnet [speed, on 1 neutral]: neutral

	bool Unknown64;										// +0x64 (the left button held)
	bool Unknown65;										// +0x65 (the right button held)
	bool MiddleButtonHeld;										// +0x66	// NAME 3 agree qwen+sonnet; was Unknown66
	UVControllerClass *UVController;						// +0x68 (0x4A1240's)	// NAME 3 agree qwen+sonnet; was Unknown68
	float ScrollTime;									// +0x6C (its offset: the seconds run)	// NAME 3 agree qwen+sonnet; was Unknown6C
	float Unknown70;									// +0x70 (the seconds' scale)
	bool IsScrolling;										// +0x74 (it runs)	// NAME 3 agree qwen+sonnet; was Unknown74
	int Unknown78;										// +0x78
	int ScrollV;										// +0x7C	// NAME 3 agree qwen+sonnet; was Unknown7C
};

#endif
