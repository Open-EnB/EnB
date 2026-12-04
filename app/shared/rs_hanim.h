#if defined(_MSC_VER)
#pragma once
#endif

#ifndef RS_HANIM_H
#define RS_HANIM_H

#include "rs_track.h"
#include "hanim.h"

class HTreeClass;

// rs_hanim.cpp's animation state (vtable 0xAE7E78, 0x60 bytes; rs.ini TYPE 'anim'): activated, it finds the
// animation for the owner's model (HAnimName on the model's hierarchy, or the hierarchy's own name plus
// HAnimSuffix), plays it in its combo channel, and at its end moves on to the state NextID names.
// Unknown_44 / Unknown_48 fade the channel's weight out / in over a time.
class RenderStateHAnimClass : public RenderStateClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	RenderStateHAnimClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, char *hAnimName, char *suffix, int next_id, HAnimComboDataClass *combo);	// 0x4596A0  // NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1, hAnimName 5 assert, suffix 1, next_id 1, combo 1]: the constructor lands on the order with the const list and char * strings (the assert's text / rs_list.cpp's keys)
	RenderStateHAnimClass(const RenderStateListClass *list, const RenderStateHAnimClass &source);	// 0x4597E0  // NAME 5: thunk order probable, binary.md 5.11
	virtual ~RenderStateHAnimClass();									// 0x459940 (deleting 0x4597B0)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x4598B0	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x459D50 (finds the animation for the owner's model)	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);					// +0x18 0x459FA0	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual void Unknown_30(RenderStateTrackerClass *owner, float seconds);	// +0x30 0x459B10 (steps the frame)	// NAME 1 neutral [owner 2, seconds 2]
	virtual void Unknown_34(float seconds);							// +0x34 0x459D20
	virtual void Unknown_38(RenderStateTrackerClass *owner);					// +0x38 0x459FE0 (hands the combo channel to the owner)	// NAME 1 neutral [owner 2]
	virtual void Unknown_3C();										// +0x3C 0x45A010
	virtual void Unknown_44(float seconds);							// +0x44 0x459A30 (fades the weight out)
	virtual void Unknown_48(float seconds);							// +0x48 0x459AA0 (fades the weight in)
	const char *Get_HAnim_Name() const { return(HAnimName); }		// (the copy constructor reads both through getters)  // NAME 3 agree qwen+sonnet: after HAnimName
	const char *Get_HAnim_Suffix() const { return(HAnimSuffix); }	// NAME 3 agree qwen+sonnet: after HAnimSuffix
	protected: RenderStateClass *Get_Next_Render_State(); public:						// 0x4599E0 (inlined into its callers)  // NAME 5: thunk order confirmed, binary.md 5.11

	HAnimComboDataClass Combo;										// +0x2C  // NAME 3 agree qwen+sonnet: neutral
	int NextID;														// +0x44 (the next state's id)  // NAME 3 agree qwen+sonnet: after NextRenderState
	RenderStateClass *NextRenderState;								// +0x48  // NAME 2: the assert's text
	char *HAnimName;												// +0x4C (nstrdup'd)  // NAME 3 agree qwen+sonnet: the assert's text
	char *HAnimSuffix;												// +0x50 (nstrdup'd)  // NAME 2: the assert's text
	const HTreeClass *HTree;										// +0x54 (the hierarchy the animation was found for)  // NAME 3 agree qwen+sonnet: neutral
	float Unknown58;												// +0x58 (the channel's weight while fading, -1 when not)  // NAME 1: neutral (D10)
	float FadeRate;												// +0x5C (the weight's change per millisecond)  // NAME 3 agree qwen+sonnet; was Unknown5C: neutral (D10)
};

#endif
