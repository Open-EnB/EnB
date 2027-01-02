// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\eff_attach.h (name assumed from eff_attach.cpp)
**
**	The attach effect: effect.ini's EffectClass 'AttachEffect' (0xB92EB8), which the factory's helper 0x6EC570
**	makes. When it starts it puts a copy of its model on each bone of its source's model whose name begins with
**	BoneNamePrefix (every bone without one), sub-objects' bones included; when it ends it takes them off.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef EFF_ATTACH_H  // NAME 2 d24 [eff_attach.h]: header name assumed from the client's eff_attach.cpp
#define EFF_ATTACH_H

#include "eff_o.h"
#include "ref_ptr.h"
#include <vector>

// vtable 0xAFFE88 (12 slots), 0xF4 bytes, constructor 0x6E4750, destructor 0x6E4A30 (scalar deleting 0x6E4940).
// Its own flag bits: 0x200 a copy hidden while the bone's first sub-object is (effect.ini's HideAsOtherObjects),
// 0x400 its model's texture mappers reset at the start (ResetMappers).
class AttachEffectClass : public UnaryEffectClass	// NAME 3 agree qwen+sonnet: effect.ini's EffectClass 'AttachEffect' (0xB92EB8), which the helper 0x6EC570 makes
{
public:
	AttachEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time, const RefCountPtr<RenderObjClass> &robj, const char *bone_prefix);	// 0x6E4750  // NAME 3 agree qwen+sonnet [client 3 agree, id 5 thunk confirmed, start_time 3 agree, duration 3 agree, cycle_time 3 agree, robj 1 neutral, bone_prefix 1 neutral]: the base's; robj, bone_prefix: the members; id: int, thunk confirmed (5 of 16 effect ctor slots, family chance 5.4e-12)
	virtual ~AttachEffectClass();						// +0x00 0x6E4A30 (scalar deleting 0x6E4940)
	virtual Vector3 Get_Closest_Position(const Vector3 &position);	// +0x08 0x6E4BA0 (Transform's translation)  // NAME 5 thunk confirmed [position 2]; was Unknown_08
	virtual void On_Start();							// +0x18 0x6E4BE0 (the copies onto the source's model)	// NAME 2 builder; was Unknown_18
	virtual void On_End();							// +0x20 0x6E4CC0 (the copies off again)	// NAME 2 builder; was Unknown_20

	void Attach_To_Bones(const RefCountPtr<RenderObjClass> &robj);	// 0x6E4D00 (FAIL_IF '!robj' l.64, '!sub_obj' l.77; recursive over the sub-objects)  // NAME 3 agree qwen+sonnet [robj 1 neutral]; was Unknown_6E4D00: the FAIL_IF's

	std::vector<RefCountPtr<RenderObjClass> > Copies;	// +0xD8 (its allocator byte, then +0xDC..+0xE4)  // NAME 2: what it holds
	RefCountPtr<RenderObjClass> RObj;					// +0xE8  // NAME 2: as eff_robj.h's
	char *BoneNamePrefix;									// +0xEC (nstrdup; NULL: every bone)  // NAME 3 agree qwen+sonnet; was BonePrefix: effect.ini's 'BoneNamePrefix'
	int BoneNamePrefixLength;								// +0xF0 (strlen)  // NAME 3 agree qwen+sonnet; was BonePrefixLength: what it holds
};

#endif // EFF_ATTACH_H
