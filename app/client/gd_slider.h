// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\Client\gd_slider.h (name assumed from gd_slider.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\gd_slider.cpp'; the client holds no string of this header)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_SLIDER_H
#define GD_SLIDER_H

#include "always.h"
#include "gd_robj.h"
#include "vector2.h"
#include "vector3.h"
#include "aabox.h"

struct KernelEventClass;
class HAnimClass;

class GadgetSlider : public RenderObjGadgetClass	// NAME 5: the client's RTTI .?AVGadgetSlider@@
{
public:
	GadgetSlider(bool arg, LayerClass *layer = NULL);	// 0x66DFC0
	protected: virtual ~GadgetSlider();							// +0x00 0x66E1D0 (deleting 0x66E1A0)  // NAME 5 thunk confirmed
	public: virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator);	// +0x24 0x66F8E0  // NAME 2 builder [position 2, frame 2, indicator 2]: GadgetClass's; was Unknown_24
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x66F330	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	virtual bool Is_Over(float x, float y);			// +0x30 0x66EF00  // NAME 5 thunk confirmed [x 1, y 1]
	virtual void Enable(bool on);					// +0x40 0x66EDE0  // NAME 5 thunk confirmed [on 1]
	virtual void Add_Layer();							// +0x74 0x66F850  // NAME 5 thunk probable; was Unknown_74: 4 of 4 hierarchy slots land, chance 5.4e-5 (FS 2026-12-04)
	virtual void Remove_Layer();							// +0x78 0x66F8A0  // NAME 5 thunk probable; was Unknown_78: 3 of 3 hierarchy slots land, ~4e-9 as Add_Layer's pair (FS 2026-12-04)
	virtual void Unknown_8C(bool on);					// +0x8C 0x66EE20
	virtual void Set_Value(float val, bool arg2);		// +0xA4 0x66FC70  // NAME 5 thunk probable [val 1, arg2 1]

	void Unknown_66E3A0();								// 0x66E3A0
	void Attach(const RefCountPtr<RenderObjClass> &object, bool is_horizontal, int bone_idx);	// 0x66E460	// NAME 5 thunk probable; was Unknown_66E460
	void Set_Range(float total, float page, bool a);	// 0x66FA90 (ui_class.cpp's 0x576360: the skills' count, 8, 1)	// NAME 5 thunk probable [total 1, page 1, a 1]; was Unknown_66FA90
	bool Refresh(bool force = false);			// 0x66FD80 (the bars laid out from the two bones; FAIL_IF '!SliderObject')  // NAME 5 thunk probable [force 2] ; was Unknown_66FD80
	void Unknown_670230(const AABoxClass &box, bool force);	// 0x670230 (the wheel box set, then 0x66FD80)  // NAME 1 [box, force]: neutral
	bool Flash_Min_Arrow();								// 0x6702A0 (the flash on the up arrow)	// NAME 5 thunk probable; was Unknown_6702A0
	bool Flash_Max_Arrow();								// 0x6702D0 (the flash on the down arrow)	// NAME 5 thunk probable; was Unknown_6702D0
	private: void Position_Thumb(); public:								// 0x670300 (the thumb animated and placed; FAIL_IF '!Thumb')  // NAME 5 thunk probable; was Unknown_670300
	float Get_Thumb_Frame();								// 0x6705A0  // NAME 2 builder; was Unknown_6705A0: thumb animation frame, clamped at zero
	void Unknown_670440();								// 0x670440 (the value from the dragged thumb)

	RefCountPtr<RenderObjClass> SliderObject;			// +0x60  // NAME 5 assert: gd_slider.cpp l.733
	RefCountPtr<RenderObjClass> MinArrow;				// +0x64  // NAME 5 assert: gd_slider.cpp l.179
	RefCountPtr<RenderObjClass> MaxArrow;				// +0x68  // NAME 5 assert: gd_slider.cpp l.178
	RefCountPtr<RenderObjClass> Thumb;					// +0x6C  // NAME 5 assert: gd_slider.cpp l.177
	RefCountPtr<RenderObjClass> WheelRegion;			// +0x70  // NAME 5 assert: gd_slider.cpp l.180
	RefCountPtr<HAnimClass> ThumbAnim;					// +0x74  // NAME 5 assert: gd_slider.cpp l.176
	int MinBoneIdx;										// +0x78  // NAME 5 assert: gd_slider.cpp l.149
	int MaxBoneIdx;										// +0x7C  // NAME 5 assert: gd_slider.cpp l.153
	float ArrowSize;									// +0x80	// NAME 3 agree qwen+sonnet; was Unknown80
	bool IsHorizontal;									// +0x84
	Vector3 MinBonePos;									// +0x88
	Vector3 MaxBonePos;									// +0x94
	float BarCenter;									// +0xA0	// NAME 3 agree qwen+sonnet; was UnknownA0
	Vector2 UnknownA4;									// +0xA4 (the bar's low corner: 0x66FD80 stores it as one Vector2)
	Vector2 UnknownAC;									// +0xAC (the high corner)
	float UnknownB4;									// +0xB4
	float UnknownB8;									// +0xB8
	float TrackLength;									// +0xBC	// NAME 3 agree qwen+sonnet; was UnknownBC
	float UnknownC0;									// +0xC0
	float MaxValue;									// +0xC4	// NAME 3 agree qwen+sonnet; was UnknownC4
	float UnknownC8;									// +0xC8
	float ThumbLength;									// +0xCC	// NAME 3 agree qwen+sonnet; was UnknownCC
	float ThumbTravel;									// +0xD0	// NAME 3 agree qwen+sonnet; was UnknownD0
	float Value;										// +0xD4	// NAME 3 agree qwen+sonnet
	float Get_Value() const { return(Value); }			// inline: ui_starbase.cpp 0x646F70 / 0x6474C0 copy it through the FPU (fld / fstp), not a plain mov  // NAME 3 agree qwen+sonnet: neutral
	int UnknownD8;										// +0xD8 (floor of Value: 0x66FC70 compares it with ftol's int)
	float ThumbPos;									// +0xDC	// NAME 3 agree qwen+sonnet; was UnknownDC
	int HoverPart;										// +0xE0 (the part under the pointer, 1..6: 0x66EF00)	// NAME 3 agree qwen+sonnet; was UnknownE0
	int PressedPart;										// +0xE4 (the part pressed: 0x66F330)	// NAME 3 agree qwen+sonnet; was UnknownE4
	int UnknownE8;										// +0xE8 (the flashed part: 0x6702A0 / 0x6702D0)
	float UnknownEC;									// +0xEC
	float UnknownF0;									// +0xF0
	float DragStartValue;									// +0xF4	// NAME 3 agree qwen+sonnet; was UnknownF4
	float DragOffset;									// +0xF8	// NAME 3 agree qwen+sonnet; was UnknownF8
	unsigned int UnknownFC;								// +0xFC (the next repeat's ticks: 0x66F330)
	unsigned int LastMoveTicks;							// +0x100 (the ticks at the last move: 0x66EF00)	// NAME 3 agree qwen+sonnet; was Unknown100
	RefCountPtr<RenderObjClass> PressedObject;			// +0x104  // NAME 5 assert: gd_slider.cpp l.436
	bool Unknown108;									// +0x108
	bool Unknown109;									// +0x109
	AABoxClass WheelBox;								// +0x10C (the wheel box while +0x109: 0x670230, 0x66EF00)	// NAME 3 agree qwen+sonnet; was Unknown10C
	bool Unknown124;									// +0x124
};

#endif
