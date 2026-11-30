// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\. px_wrapper.cpp is the client's (its asserts, client
**	0x4560B0-0x457740); this header's name is provisional: no string names it.
**
**	PxWrapper, the client's name ('PxWrapper::Update(LooseBox)' in 0x456B60): a dynamic object's entry in the
**	proximity system (DynamicObjectClass's ProximityObject, dynamic_obj.cpp), 0x2C bytes. It owns the object's PxObject (its
**	position and radius) and three boxes in px.cpp's PxList: the tight box (Self 3, the radius over sqrt(3)), the
**	loose box (the radius; it reports collisions to _Collision_Callback) and the callback box (in the list only
**	while Unknown0D is set), plus the callbacks added through Unknown_456F60 / Unknown_457190 / Add_Callback.
**
**	PxObject (px_collision.h) and the callback factories below are other files' classes and functions.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef PX_WRAPPER_H  // NAME 1 [px_wrapper.h]: provisional header name (px_wrapper.cpp's)
#define PX_WRAPPER_H

#include "vector3.h"
#include "px.h"
#include "px_box_list.h"
#include "px_callback.h"
#include "px_callback_poll.h"
#include "px_collision.h"
#include <vector>

class DynamicObjectClass;
class PxList;

PxCallback *Unknown_452140(int type, PxObject *object, PxCallbackFunction callback, float radius);			// 0x452140 (unknown_px_callbacks.cpp: the callback for a PxCallbackType, a sphere's)  // NAME 1 [type, callback, radius]: what the constructors take
PxCallback *Unknown_452460(int type, PxObject *object, PxCallbackFunction callback, const Vector3 &extent);	// 0x452460 (as above, a box's)  // NAME 1 [type, callback, extent]: as above

class PxWrapper
{
public:
	PxWrapper(DynamicObjectClass *owner);											// 0x4560B0  // NAME 3 agree qwen+sonnet [owner]: it stores it at +0x00
	PxWrapper(DynamicObjectClass *owner, const PxWrapper &src);					// 0x456190 (DynamicObjectClass's copy)  // NAME 3 agree qwen+sonnet [owner, src 1 neutral]: as above
	~PxWrapper();														// 0x456500 (FAIL_IF 'List' l.108)

	bool Is_In_List() const { return(List != NULL); }					// dynamic_obj.cpp's FAIL_IF 'ProximityObject->Is_In_List()'
	void Create_Boxes();												// 0x456350 (both constructors)  // NAME 2: what it does
	void Add_To_List(PxList *list);										// 0x456660 (FAIL_IFs '!list' l.128, 'List' l.131)  // NAME 2: what it does
	void Remove();												// 0x456730 (FAIL_IF '!List' l.154: leaves the list)  // NAME 5: thunk order probable, binary.md 5.11
	void Unknown_4567D0(bool value);									// 0x4567D0 (sets +0x0E)  // NAME 3 agree qwen+sonnet [value]: what it stores
	void Unknown_456840(bool value);									// 0x456840 (sets +0x0C)  // NAME 3 agree qwen+sonnet [value]: what it stores
	void Set_Avoidance(bool value); bool Get_Avoidance() const { return(Unknown0D); }	// 0x456890 (sets +0x0D); Get_Avoidance reads it (the client's name: fp_tt.cpp's G_ASSERT 'proxim.Get_Avoidance()' 0xB705E4)	// NAME 3 agree qwen+sonnet [value, Set_Avoidance 5 thunk probable]: was Unknown_456890
	std::vector<DynamicObjectClass *> &Unknown_4568E0();								// 0x4568E0 (the callback box's Owners)
	void Update_Avoidance(const Vector3 &low, const Vector3 &high);		// 0x456900 (FAIL_IF '!low.Is_Valid()' l.247, '!high.Is_Valid()' l.248)	// NAME 5 thunk probable; was Unknown_456900
	void Update(const Vector3 &pos, float radius);						// 0x456B60 'PxWrapper::Update' (FAIL_IF '!pos.Is_Valid()' l.272, '!WWMath::Is_Valid_Float(radius)')
	PxCallback *Unknown_456F60(int type, PxCallbackFunction callback, float radius);			// 0x456F60 (adds 0x452140's callback)  // NAME 1 [type, callback, radius]: the factory's
	PxCallback *Unknown_457190(int type, PxCallbackFunction callback, const Vector3 &extent);	// 0x457190 (adds 0x452460's callback)  // NAME 1 [type, callback, extent]: the factory's
	void Add_Callback(PxCallback *callback);							// 0x4573C0  // NAME 2: what it does
	bool Unknown_4575E0(void *callback);								// 0x4575E0 (removes it from Callbacks)  // NAME 1 [callback]: what it searches for

	DynamicObjectClass *Owner;														// +0x00  // NAME 3 agree qwen+sonnet: the constructor's argument
	PxObject *Object;													// +0x04  // NAME 3 agree qwen+sonnet: the boxes' owner
	PxList *List;														// +0x08 (the client's name, the FAIL_IFs 'List' / '!List')
	bool Unknown0C;														// +0x0C false (0x456840: bit 8 of the loose box's Self and Mask)
	bool Unknown0D;														// +0x0D false (0x456890: the callback box is in the list)
	bool Unknown0E;														// +0x0E (the constructor sets it: bit 0x10 of the loose and tight boxes)
	PxBox *TightBox;													// +0x10  // NAME 3 agree qwen+sonnet: 'PxWrapper::Update(TightBox)'
	PxPollCallback *LooseBox;											// +0x14  // NAME 3 agree qwen+sonnet: 'PxWrapper::Update(LooseBox)'
	PxBoxOwnerList *CallbackBox;												// +0x18  // NAME 3 agree qwen+sonnet: in the list with Unknown0D
	std::vector<PxCallback *> Callbacks;								// +0x1C  // NAME 3 agree qwen+sonnet: 'PxWrapper::Update(Callbacks)'
};

#endif
