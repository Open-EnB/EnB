// Earth & Beyond client (reconstruction): app\Client\gd_slider.cpp. Notes at the end of the file.
#include <stdio.h>
#include "always.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ref_ptr.h"
#include "rendobj.h"
#include "aabox.h"
#include "assetmgr.h"
#include "hanim.h"
#include "gd_slider.h"

// (byte-exact since +0xD8 / +0xE0..+0xE8 / +0xFC / +0x100 became ints and +0x10C an AABoxClass)
// @0x66DFC0
GadgetSlider::GadgetSlider(bool arg, LayerClass *layer) :
	RenderObjGadgetClass(NULL, GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE | GadgetClass::WHEEL),
	SliderObject(NULL),
	MinArrow(NULL),
	MaxArrow(NULL),
	Thumb(NULL),
	WheelRegion(NULL),
	ThumbAnim(NULL),
	ArrowSize(0.0f),
	MinBoneIdx(-1),
	MaxBoneIdx(-1),
	IsHorizontal(false),
	MinBonePos(0.0f, 0.0f, 0.0f),
	MaxBonePos(0.0f, 0.0f, 0.0f),
	BarCenter(0.0f),
	UnknownA4(0.0f,
		0.0f),
	UnknownAC(0.0f,
		0.0f),
	UnknownB4(0.0f),
	UnknownB8(0.0f),
	TrackLength(0.0f),
	UnknownC0(0.0f),
	MaxValue(0.0f),
	UnknownC8(0.0f),
	ThumbLength(0.0f),
	ThumbTravel(0.0f),
	Value(0.0f),
	UnknownD8(0),
	ThumbPos(0.0f),
	HoverPart(0),
	PressedPart(0),
	UnknownE8(0),
	UnknownEC(0.0f),
	UnknownF0(0.0f),
	DragStartValue(0.0f),
	DragOffset(0.0f),
	UnknownFC(0),
	LastMoveTicks(0),
	PressedObject(NULL),
	Unknown108(false),
	Unknown109(false),
	WheelBox(
		Vector3(0.0f,
			0.0f, 0.0f),
		Vector3(0.0f,
			0.0f,
			0.0f)),
	Unknown124(arg)
{
	if (layer != NULL) {
		Set_Layer(layer);
	}
}

// @0x66E1D0
GadgetSlider::~GadgetSlider()
{
	Unknown_66E3A0();
}

// @0x66E3A0
void GadgetSlider::Unknown_66E3A0()
{
	Change_Render_Obj(NULL);
	SliderObject = NULL;
	MaxArrow = NULL;
	MinArrow = NULL;
	Thumb = NULL;
	WheelRegion = NULL;
}


#include "..\shared\ro_funcs.h"



extern int ArrowSizeInset;	// NAME 2 builder (0xB8D440)














































// @0x66E460
void GadgetSlider::Attach(const RefCountPtr<RenderObjClass> &object, bool is_horizontal, int bone_idx)
{
	Unknown_66E3A0();
	if (object.Peek() == NULL) {
		return;
	}

	char buf[128];
	sprintf(buf, "slider_%02d_min", bone_idx);
	MinBoneIdx = object->Get_Bone_Index(buf);
	G_ASSERT(MinBoneIdx);

	sprintf(buf, "slider_%02d_max", bone_idx);
	MaxBoneIdx = object->Get_Bone_Index(buf);
	G_ASSERT(MaxBoneIdx);
	IsHorizontal = is_horizontal;
	if (IsHorizontal) {
		ThumbAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("slider_hor.slider_hor-1"));
		Thumb = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_hor"));
		MinArrow = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_lt"));
		MaxArrow = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_rt"));
	} else {
		ThumbAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("slider_vert.slider_vert-1"));
		Thumb = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_vert"));
		MinArrow = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_up"));
		MaxArrow = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("slider_dn"));
	}
	sprintf(buf, "slider_%02d_regio", bone_idx);
	WheelRegion = Create_Get(object->Get_Sub_Object_By_Name(buf));
	if (WheelRegion == NULL) {
		WheelRegion = (object->Get_Container() != NULL) ? Create_Peek(object->Get_Container()) : object;
	}





	FAIL_IF(!ThumbAnim) return;
	FAIL_IF(!Thumb) return;
	FAIL_IF(!MaxArrow) return;
	FAIL_IF(!MinArrow) return;
	FAIL_IF(!WheelRegion) return;

	Unknown_496AE0(Thumb.Peek(), true);
	Unknown_496AE0(MaxArrow.Peek(), true);
	Unknown_496AE0(MinArrow.Peek(), true);

	Adjust_Sort_Level(Thumb.Peek(), -1, object.Peek());
	Adjust_Sort_Level(MaxArrow.Peek(), 0, Thumb.Peek());
	Adjust_Sort_Level(MinArrow.Peek(), 0, Thumb.Peek());

	const AABoxClass &box = MinArrow->Get_Bounding_Box();
	if (IsHorizontal) {
		ArrowSize = box.Extent.X * 2.0f - ArrowSizeInset;
	} else {
		ArrowSize = box.Extent.Y * 2.0f - ArrowSizeInset;
	}

	SliderObject = object;
	Change_Render_Obj(Thumb.Peek());
	Refresh(true);
}

#include <math.h>
#include "..\kernel\kernel.h"
#include "..\audio\soundlib.h"
#include "..\shared\unknown_signalbase.h"
#include "scene.h"
#include "vector2.h"

class GadgetSliderEvent  // NAME 5: the client's RTTI .?AVGadgetSliderEvent@@
{
public: GadgetSliderEvent();  // NAME 5 thunk probable
	GadgetSliderEvent(int value);  // NAME 5 thunk probable [value 3 agree qwen+sonnet]

	int Value;															// +0x00 (the slider's +0xD8)  // NAME 3 agree qwen+sonnet: neutral (D10)
};


#include "shared/auxdata/unknown_root_time.h"	// Get_Milliseconds alone: the client's gd_slider.obj has no _PermStringInit initialiser (auxdata.h's permstr.h); PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown
#include "gadget.h"

extern int FirstRepeatDelay;	// NAME 2 builder (0xB8D430)
extern int RepeatDelay;	// NAME 2 builder (0xB8D434)
extern int MinimumThumbLength;	// 0xB8D438  // NAME 2 builder; was Unknown_B8D438: minimum thumb length (16)
extern int ThumbLengthSlack;	// NAME 2 builder (0xB8D43C)
extern int DragHoldTime;	// NAME 2 builder (0xB8D444)
extern int DragMargin;	// NAME 2 builder (0xB8D448)








// @0x66EDE0
void GadgetSlider::Enable(bool on)
{
	GadgetClass::Enable(on);
	Unknown_8C(!on);
}

// @0x66EE20
void GadgetSlider::Unknown_8C(bool on)
{
	if (UnknownC0 == UnknownC8) {
		on = true;
	}
	if (TrackLength < (float)(MinimumThumbLength - ThumbLengthSlack)) {
		RenderObjGadgetClass::Unknown_8C(true);
	} else {
		RenderObjGadgetClass::Unknown_8C(on);
	}
	if (TrackLength <= 0.0f) {
		on = true;
	}
	if (MaxArrow != NULL) {
		MaxArrow->Set_Hidden(on);
	}
	if (MinArrow != NULL) {
		MinArrow->Set_Hidden(on);
	}
	Unknown108 = !on;
}

// @0x66EF00
bool GadgetSlider::Is_Over(float x, float y)
{
	if (Thumb == NULL) {
		return(false);
	}
	unsigned int last = LastMoveTicks;
	HoverPart = 0;
	UnknownEC = x * 640.0f - 320.0f;
	UnknownF0 = (-480.0f * y) + 240.0f;
	unsigned int now = Get_Milliseconds();
	LastMoveTicks = now;
	if (LastProcessedEvent.Key != 0x101 && LastProcessedEvent.Key != 0x102) {
		if (!Unknown108) {
			return(false);
		}
		if (UnknownEC < UnknownA4.X) {
			return(false);
		}
		if (UnknownEC > UnknownAC.X) {
			return(false);
		}
		if (UnknownF0 < UnknownA4.Y) {
			return(false);
		}
		if (UnknownF0 > UnknownAC.Y) {
			return(false);
		}
		LastMoveTicks = last;
		if (IsHorizontal) {
			if (UnknownEC < UnknownB4) {
				HoverPart = 1;
			} else if (UnknownEC < ThumbPos) {
				HoverPart = 2;
			} else if (UnknownEC < ThumbLength + ThumbPos && !Thumb->Is_Hidden()) {
				HoverPart = 3;
			} else if (UnknownEC < UnknownB8) {
				HoverPart = 4;
			} else {
				HoverPart = 5;
			}
		} else {
			if (UnknownF0 > UnknownB4) {
				HoverPart = 1;
			} else if (UnknownF0 > ThumbPos) {
				HoverPart = 2;
			} else if (UnknownF0 > ThumbPos - ThumbLength && !Thumb->Is_Hidden()) {
				HoverPart = 3;
			} else if (UnknownF0 > UnknownB8) {
				HoverPart = 4;
			} else {
				HoverPart = 5;
			}
		}
		if (LeftStuckOn == this) {
			return(true);
		}
		if (LeftStuckOn == NULL) {
			return(true);
		}
		if (!LeftStuckOn->As_SlotDataGadget()) {
			return(true);
		}
		if (DragHoldTime + LastMoveTicks >= now) {
			return(true);
		}
		switch (HoverPart) {
			case 1:
			case 5:
				return(true);
		}
		Unknown_670440();
		return(true);
	}

	if (WheelRegion == NULL && !Unknown109) {
		return(false);
	}
	const AABoxClass *pbox;
	if (Unknown109) pbox = &WheelBox; else pbox = &WheelRegion->Get_Bounding_Box();
	const AABoxClass &box = *pbox;
	if (UnknownEC < box.Center.X - box.Extent.X) {
		return(false);
	}
	if ((box.Extent.X + box.Center.X) < UnknownEC) {
		return(false);
	}
	if (UnknownF0 < box.Center.Y - box.Extent.Y) {
		return(false);
	}
	if (UnknownF0 > box.Center.Y + box.Extent.Y) {
		return(false);
	}
	HoverPart = 6;
	return(true);
}





















































// @0x66F330
// The body inside `if (Is_Enabled())` with one return(false) after it: the failed test jumps into
// the assert path's epilogue, as in the client (an early return(false) keeps its own epilogue).
bool GadgetSlider::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
{
	if (Is_Enabled()) {
		unsigned int now = Get_Milliseconds();
		int delay = RepeatDelay;	// NAME 2 builder
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			GadgetClass::Action(event, x, y, mask);
			Sticky_Acquire();
			delay = FirstRepeatDelay;
			PressedPart = HoverPart;
			UnknownFC = now;
			DragStartValue = Value;
			if (IsHorizontal) {
				DragOffset = UnknownEC - Thumb->Get_Position().X;
			} else {
				DragOffset = UnknownF0 - Thumb->Get_Position().Y;
			}
			switch (PressedPart) {
				default:
					FAIL_IF(PressedObject) {
						PressedObject = NULL;
					}
					break;
				case 5:
					PressedObject = MaxArrow;
					break;
				case 1:
					PressedObject = MinArrow;
					break;
			}
			if (PressedObject != NULL) {
				Vector3 color = Unknown_9C();
				Unknown_496110(PressedObject.Peek(), color.X, color.Y, color.Z);
			}
		} else if (LeftStuckOn == this ? true : RightStuckOn == this) {
			if (mask & (LEFTRELEASE | RIGHTRELEASE)) {
				GadgetClass::Action(event, x, y, mask);
				Sticky_Release();
				if (PressedObject != NULL) {
					Vector3 color = Unknown_A0();
					Unknown_496110(PressedObject.Peek(), color.X, color.Y, color.Z);
					PressedObject = NULL;
				}
				return(true);
			}
			if (mask & (LEFTHELD | RIGHTHELD)) {
				Is_Over(x, y);
				GadgetClass::Action(event, x, y, mask);
			}
		} else if (mask & WHEEL) {
			switch (event->Key) {
				case 0x101:
					Set_Value(Value - 1.0f, false);
					break;
				case 0x102:
					Set_Value(Value + 1.0f, false);
					break;
				default:




					G_ASSERT(false);
					return(false);
			}
			GadgetClass::Action(event, x, y, mask);
			return(true);
		}

		if (PressedPart == 3) {
			Unknown_670440();
			return(true);
		}
		if (PressedPart == HoverPart && UnknownFC <= now) {
			UnknownFC += delay;
			switch (HoverPart) {
				case 1:
					Set_Value(Value - 1.0f, false);
					break;
				case 2:
					Set_Value(Value - UnknownC8, false);
					break;
				case 4:
					Set_Value(Value + UnknownC8, false);
					break;
				case 5:
					Set_Value(Value + 1.0f, false);
					break;
			}
		}
		return(true);
	}
	return(false);
}
// @0x66F850
void GadgetSlider::Add_Layer()
{
	if (MinArrow != NULL) {
		MinArrow->Add(Layer.Peek_Scene());
	}
	if (MaxArrow != NULL) {
		MaxArrow->Add(Layer.Peek_Scene());
	}
	RenderObjGadgetClass::Add_Layer();
}
// @0x66F8A0
void GadgetSlider::Remove_Layer()
{
	RenderObjGadgetClass::Remove_Layer();
	if (MinArrow != NULL) {
		MinArrow->Remove();
	}
	if (MaxArrow != NULL) {
		MaxArrow->Remove();
	}
}

// @0x66F8E0
RenderObjClass *GadgetSlider::Get_Flash_Model(Vector3 *position, float *frame, bool indicator)
{
	RefCountPtr<RenderObjClass> object;
	int part = HoverPart;
	if (UnknownE8 == part) {
		UnknownE8 = 0;
	}
	for (int i = 0; i < 2; i++) {
		switch (part) {
			case 5:
				if (!MaxArrow->Is_Hidden()) {
					object = MaxArrow;
				}
				break;
			case 3:
				if (!Thumb->Is_Hidden()) {
					object = Thumb;
					*frame = Get_Thumb_Frame();
				}
				break;
			case 1:
				if (!MinArrow->Is_Hidden()) {
					object = MinArrow;
				}
				break;
		}
		if (object != NULL) {
			*position = object->Get_Position();
			goto done;
		}
		part = UnknownE8;
	}
	*position = Vector3(0.0f, 0.0f, 0.0f);
done:
	return(object.Peek());
}

// (always.h's MAX reloads +0xBC where WWMath::Max's by-value copy spilled it)
// @0x66FA90
void GadgetSlider::Set_Range(float total, float page, bool a)
{
	if (a || total != UnknownC0 || page != UnknownC8) {
		if (total < 0.0001f) {
			UnknownC0 = 0.0f;
			UnknownC8 = 0.0f;
			float least = MinimumThumbLength;  // NAME 2 builder: minimum thumb length
			ThumbLength = MAX(TrackLength, least);
		} else if (page < 0.0001f) {
			UnknownC8 = 0.0f;
			UnknownC0 = total;
			ThumbLength = MinimumThumbLength;
		} else {
			UnknownC0 = total;
			UnknownC8 = page;
			if (Unknown124) {
				MaxValue = total + 1.0f;
			} else if (total >= page) {
				MaxValue = total - page;
			} else {
				MaxValue = 0.0f;
				UnknownC0 = page;
			}
			float thumb = page / UnknownC0 * TrackLength;
			float least = MinimumThumbLength;  // NAME 2 builder: minimum thumb length
			if (thumb <= least) {
				thumb = least;
			}
			ThumbLength = thumb;
		}
		ThumbTravel = WWMath::Max(0.0f, TrackLength - ThumbLength);
		Unknown_8C(false);
		Set_Value(Value, true);
	}
}


void GadgetSlider::Set_Value(float val, bool arg2)
{
	if (val < 0.0f) {
		val = 0.0f;
	} else if (val > MaxValue) {
		val = MaxValue;
	}
	if (arg2 || Value != val) {
		int index = (int)floor(val);
		if (UnknownD8 != index) {
			UnknownD8 = index;
			SoundLibrary::Play_2D_Sound("slider_bar_1.wav", 2);
			Get_Gadget_Signals().emit(this, GadgetSliderEvent(UnknownD8));
		}
		Value = val;
		Position_Thumb();
	}
}





































































































// @0x66FD80
bool GadgetSlider::Refresh(bool force)  // NAME 5 thunk probable [force 2]
{
	FAIL_IF(!SliderObject) return(false);

	const Matrix3D &min_tm = SliderObject->Get_Bone_Transform(MinBoneIdx);
	const Matrix3D &max_tm = SliderObject->Get_Bone_Transform(MaxBoneIdx);
	Vector3 min_pos = min_tm.Get_Translation();
	Vector3 max_pos = max_tm.Get_Translation();
	if (!force && min_pos == MinBonePos && max_pos == MaxBonePos) {
		return(false);
	}
	MinBonePos = min_pos;
	MaxBonePos = max_pos;
	if (IsHorizontal) {
		BarCenter = min_pos.Y;
		UnknownA4.Set(WWMath::Min(min_pos.X, max_pos.X), min_pos.Y - ArrowSize * 0.5f);
		UnknownAC.Set(WWMath::Max(min_pos.X, max_pos.X), ArrowSize * 0.5f + BarCenter);
		UnknownB4 = UnknownA4.X + ArrowSize;
		UnknownB8 = UnknownAC.X - ArrowSize;
		TrackLength = UnknownB8 - UnknownB4;
		if (TrackLength < 1.0f) {
			float mid = UnknownB4 - TrackLength * 0.5f;
			TrackLength = 0.0f;
			UnknownB4 = mid;
			UnknownB8 = mid;
		}
		MinArrow->Set_Position(Vector3(UnknownB4 - ArrowSize, BarCenter, 0.0f));
		MaxArrow->Set_Position(Vector3(UnknownB8 + ArrowSize, BarCenter, 0.0f));
	} else {
		BarCenter = min_pos.X;
		UnknownA4.Set(min_pos.X - ArrowSize * 0.5f, WWMath::Min(min_pos.Y, max_pos.Y));
		UnknownAC.Set(ArrowSize * 0.5f + BarCenter, WWMath::Max(min_pos.Y, max_pos.Y));
		UnknownB4 = UnknownAC.Y - ArrowSize;
		UnknownB8 = UnknownA4.Y + ArrowSize;
		TrackLength = UnknownB4 - UnknownB8;
		if (TrackLength < 1.0f) {
			float mid = TrackLength * 0.5f + UnknownB4;
			TrackLength = 0.0f;
			UnknownB4 = mid;
			UnknownB8 = mid;
		}
		MinArrow->Set_Position(Vector3(BarCenter, UnknownB4 + ArrowSize, 0.0f));
		MaxArrow->Set_Position(Vector3(BarCenter, UnknownB8 - ArrowSize, 0.0f));
	}
	Unknown_8C(false);
	Set_Range(UnknownC0, UnknownC8, true);
	return(true);
}

// @0x670230
void GadgetSlider::Unknown_670230(const AABoxClass &box, bool force)
{
	Unknown109 = true;
	WheelBox = box;
	Refresh(force);
}

// @0x6702A0
bool GadgetSlider::Flash_Min_Arrow()
{
	UnknownE8 = 1;
	Start_Flashing(false, NULL);
	return(true);
}

// @0x6702D0
bool GadgetSlider::Flash_Max_Arrow()
{
	UnknownE8 = 5;
	Start_Flashing(false, NULL);
	return(true);
}
















































// @0x670300
void GadgetSlider::Position_Thumb()
{
	FAIL_IF(!Thumb) return;

	Thumb->Set_Animation(ThumbAnim.Peek(), Get_Thumb_Frame(), RenderObjClass::ANIM_MODE_MANUAL);
	float offset;
	if (MaxValue > 0.0f) {
		offset = Value / MaxValue * ThumbTravel;
	} else {
		offset = 0.0f;
	}
	if (IsHorizontal) {
		ThumbPos = offset + UnknownB4;
		Thumb->Set_Position(Vector3(ThumbPos, BarCenter, 0.0f));
	} else {
		ThumbPos = UnknownB4 - offset;
		Thumb->Set_Position(Vector3(BarCenter, ThumbPos, 0.0f));
	}
}

// @0x670440
void GadgetSlider::Unknown_670440()
{
	if (ThumbTravel > 0.0001f) {
		if (HoverPart == 0 && (UnknownEC < UnknownA4.X - DragMargin || DragMargin + UnknownAC.X < UnknownEC
			|| UnknownF0 < UnknownA4.Y - DragMargin || DragMargin + UnknownAC.Y < UnknownF0)) {
			Set_Value(DragStartValue, false);
			return;
		}
		float pos;
		if (IsHorizontal) {
			pos = (UnknownEC - DragOffset) - UnknownB4;
		} else {
			pos = UnknownB4 - (UnknownF0 - DragOffset);
		}
		if (pos < 0.0001f) {
			Set_Value(0.0f, false);
			return;
		}
		Set_Value(pos / ThumbTravel * MaxValue, false);
		return;
	}
	Set_Value(0.0f, false);
}

// 0x6705A0: the thumb animation's frame (its length past the least), emitted out of line after 0x670440
float GadgetSlider::Get_Thumb_Frame()
{
	float frame = ThumbLength - MinimumThumbLength;  // NAME 2 builder
	return((frame > 0.0f) ? frame : 0.0f);
}

// 0x6705E0 / 0x670600: the event's constructors, the object's last two functions (the default one has no caller)
GadgetSliderEvent::GadgetSliderEvent() : Value(0) {}  // @0x6705E0; NAME 5 thunk probable
GadgetSliderEvent::GadgetSliderEvent(int value) : Value(value) {}  // @0x670600; NAME 5 thunk probable [value 3 agree qwen+sonnet]

/*
**	Reconstruction notes (SLD, 2026-11-03). Client 0x66DFC0-0x66EBE4 (table 0xAFAF78, 42 slots;
**	__FILE__ 'e:\build\beta\G\app\Client\gd_slider.cpp', G_ASSERT 'MinBoneIdx' line 149, 'MaxBoneIdx' line 153,
**	FAIL_IF '!ThumbAnim' line 176, '!Thumb' line 177, '!MaxArrow' line 178, '!MinArrow' line 179, '!WheelRegion' line 180).
**	0x66E1A0 (scalar deleting destructor): byte-exact.
**	0x66E1D0 (~GadgetSlider): byte-exact.
**	0x66E3A0 (Unknown_66E3A0): byte-exact.
**	0x66E460 (Attach): byte-exact (NEX 2026-11-03: is_horizontal is a bool, ThumbAnim a RefCountPtr<HAnimClass>
**	through Get_HAnim (Create_Get 0x57B6B0), the render objects through Create_NEW (0x47D2E0), the wheel region a ?:
**	with a conditional temporary, FAIL_IF returns, and the arrow width subtracts the not-folded int 0xB8D440).
**	0x66DFC0 (constructor): byte-exact (CS14 2026-11-05: the members 0x66EF00 / 0x66F330 / 0x66FC70 read as ints typed
**	int, the wheel box +0x10C an AABoxClass).
**
**	CS14 (2026-11-05): 0x66EDE0-0x670440, the slots and members the POC linked as gen_stubs stand-ins (the class
**	screen's skill slider and every combo box's list: not drawn, no hover, no click). FAIL_IF 'PressedObject' line 436,
**	G_ASSERT 'false' line 479, FAIL_IF '!SliderObject' line 733, FAIL_IF '!Thumb' line 854. Byte-exact: 0x66EDE0 (+0x40),
**	0x66F850 (+0x74), 0x66F8A0 (+0x78), 0x66F8E0 (+0x24: a switch with the cases in the client's order 5, 3, 1),
**	0x66FC70 (+0xA4: GadgetSliderEvent carries the floor of the value), 0x670230, 0x6702A0, 0x6702D0, 0x670300 (the
**	inline 0x6705A0 as a ?:), 0x670440. 0x6705A0 is exact with an ordinary out-of-line definition;
**	0x6705E0 (`*this = 0`, no callers) and 0x670600 are GadgetSliderEvent's constructors, defined last. The constants 0xB8D430-0xB8D448 are ints in .data that the
**	code reads (fild), not folded: defined here, after their uses. gadget.cpp's last input event 0xBE5EB0 is no longer
**	static (0x66EF00 reads its key: 0x101 / 0x102 are the wheel's).
**	0x66EE20 (+0x8C): byte-exact with the base call in an if / else (the client cross-jumps the two calls).
**	+0xA4 and +0xAC are Vector2s (0x66FD80 sets each with Vector2::Set, no temporary: exact, Batch API run b1108).
**	0x66FD80 is exact.
*/

int FirstRepeatDelay = 500;	// NAME 2 builder: 500: before the first repeat, ms; was Unknown_B8D430
int RepeatDelay = 100;	// NAME 2 builder: 100: between repeats, ms; was Unknown_B8D434
int MinimumThumbLength = 16;  // NAME 2 builder; was Unknown_B8D438: minimum thumb length
int ThumbLengthSlack = 2;	// NAME 2 builder: 2: taken off MinimumThumbLength; was Unknown_B8D43C
int ArrowSizeInset = 2;	// NAME 2 builder: 2: taken off the arrows' size; was Unknown_B8D440
int DragHoldTime = 1000;	// NAME 2 builder: 1000: the hold before a drag follows another gadget, ms; was Unknown_B8D444
int DragMargin = 32;	// NAME 2 builder: 32: round the bar; was Unknown_B8D448
