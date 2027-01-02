// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	gd_uisld.cpp's class (client 0x675370-0x675FEF). The client holds no string of this header; the name follows the
**	file's __FILE__ (D24). Notes at the end of gd_uisld.cpp.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_UISLD_H  // NAME 2 d24 [GD_UISLD_H]: header name from gd_uisld.cpp's __FILE__ (D24)
#define GD_UISLD_H

#include "gd_uimesh.h"
#include "vector2.h"
#include "vector3.h"
#include "matrix3d.h"

class RenderObjClass;
class LayerClass;

// The windows' scroll bar: a 'bar_*' model with a 'pull_*' bone the pointer drags along it (0xD0 bytes, table 0xAFBA80;
// ui_ptmis.cpp, ui_ptnew.cpp, ui_ptppl.cpp, ui_string_list.cpp, ui_treem.cpp and ui_commands.cpp make it)
class UIMeshSliderClass : public UIMeshGadgetClass	// NAME 5 thunk confirmed; was UISliderGadget: app\Client\gd_uisld.cpp's class (6 of 17 slots, combination search)
{
public:
	UIMeshSliderClass(RenderObjClass *screen, const char *pull, const char *bar, const LayerClass *layer, bool horizontal, float extra);	// 0x675370 (the gadget's model the screen's 'bar_*')  // NAME 3 agree qwen+sonnet [screen 1 neutral, pull 1 neutral, bar 1 neutral, layer 1 neutral, horizontal 1 neutral, extra 1 neutral]: what the pages pass and what 0x6755E0 does with them
	UIMeshSliderClass(RenderObjClass *screen, const char *pull, const char *bar, bool horizontal, float extra);	// 0x6754F0 (no layer)  // NAME 1 [screen, pull, bar, horizontal, extra]: as above
	protected: virtual ~UIMeshSliderClass(); public:							// +0x00 0x675810 (the pull's bone put back and released; deleting 0x6754C0)  // NAME 5 thunk probable: protected, as the base
	virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator);	// +0x24 0x675C10 (FAIL_IF '!retval': the pull while it is held, else the bar)  // NAME 2 builder [position 2, frame 2, indicator 2]: GadgetClass's; was Unknown_24
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x675A90 (pressed, dragged, released)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	virtual bool Is_Over(float x, float y);			// +0x30 0x675900 (the pointer on the pull, else the base's)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Enable(bool on);					// +0x40 0x6758E0 (the base's)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_8C(bool on);					// +0x8C 0x675CA0 (the pull hidden with the bar)
	virtual void Unknown_A4(int top);					// +0xA4 0x675D30 (the first row: clamped, the pull's bone moved; 'SR_rollover14b.wav' when it changes)  // NAME 3 agree qwen+sonnet [top]: what it sets
	virtual int Get_Value() { return(Unknown0B4); }	// +0xA8 0x675460 (the first row shown)	// NAME 3 agree qwen+sonnet; was Unknown_A8
	virtual int Unknown_AC() { return(Unknown0AC); }	// +0xAC 0x675480
	virtual int Unknown_B0() { return(Unknown0B0); }	// +0xB0 0x6754A0
	void Set_Range(int count, int a, int b);		// 0x675CF0 (+0xAC, +0xB0, then slot +0xA4)  // NAME 3 agree qwen+sonnet [count 1 neutral, a 1 neutral, b 1 neutral]; was Unknown_675CF0: neutral
	// Inferred inline setter. Five UI files compare the count at +0xAC before the same Set_Range call.
	// Writing out the guard twice exceeds the inline limit for ui_string_list.cpp's Update_Scroll_Bar.
	// No standalone copy or client name found.
	void Set_Bottom(int count)	// NAME 2 builder [count 2]: change the scroll limit when it differs (0x5DF475, 0x5E04D5, 0x5E1655, 0x649119, 0x656386)
	{
		if (count != Unknown0AC) {
			Set_Range(count, Unknown0B0, Unknown0B4);
		}
	}

	void Initialize(const char *pull, const char *bar, bool horizontal, float extra);	// 0x6755E0 (the constructors': the pull's bone captured, the track's length)  // NAME 3 agree qwen+sonnet [pull 1 neutral, bar 1 neutral, horizontal 1 neutral, extra 1 neutral]; was Unknown_6755E0: as the constructors'
	void Unknown_675F00(Vector2 point);					// 0x675F00 (the row under a screen point)  // NAME 3 agree qwen+sonnet [point]: neutral

	RenderObjClass *Pull;								// +0x60 (the screen's 'pull_*' sub-object, referenced)  // NAME 2: the sub-object's name
	int PullBoneIndex;										// +0x64 (the screen's bone of that name, captured)  // NAME 3 agree qwen+sonnet; was PullBone: as Pull
	Vector3 PullOffset;									// +0x68 (the pull's place at row 0, from the bar's centre)	// NAME 3 agree qwen+sonnet; was Unknown068
	Matrix3D PullTransform;								// +0x74 (the bone's transform before the capture; the destructor puts it back)  // NAME 2: as Pull
	RenderObjClass *Screen;								// +0xA4 (referenced)  // NAME 3 agree qwen+sonnet: what the pages pass
	bool IsHorizontal;									// +0xA8  // NAME 3 agree qwen+sonnet: which axis the pull moves on (GadgetSlider's IsHorizontal)
	bool IsPressed;									// +0xA9 (pressed: slot +0x2C)	// NAME 3 agree qwen+sonnet; was Unknown0A9
	int Unknown0AC;										// +0xAC (slot +0xAC; the row at the bar's start)
	int Unknown0B0;										// +0xB0 (slot +0xB0; the row at the bar's end)
	int Unknown0B4;										// +0xB4 (slot +0xA8: the row shown first)
	float TrackLength;										// +0xB8 (the pull's track along the bar)  // NAME 3 agree qwen+sonnet; was Length: what 0x6755E0 computes
	bool Unknown0BC;									// +0xBC (the pointer on the pull: slot +0x30)
	Vector2 Unknown0C0;									// +0xC0 (the pointer from the pull: slot +0x30)
	Vector2 Unknown0C8;									// +0xC8 (the pointer in screen units, 640 x 480 from the centre: slot +0x2C passes it whole)
};

#endif
