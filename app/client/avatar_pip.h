// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\avatar_pip.h (name assumed from avatar_pip.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\avatar_pip.cpp'; the client holds no string of this header)
**
**	The avatar picture-in-picture: an avatar (a AvatarClass) or another render object drawn in its
**	own 3-D scene (a SimpleSceneClass, a camera, a point light and a 0xC4-byte render object that carries the
**	model) into the current view's PIP sort list, placed over a viewport render object ('vp': the mesh's
**	AVATAR_YOU / AVATAR_THEM). No virtual functions: 0x3C bytes, constructor 0x7E31B0, destructor 0x7E3410.
**	SpaceClientClass's +0xCC / +0xD0 (PlayerPIP / OtherPIP), ui_chat_panel.cpp's +0x110, ui_ptrade.cpp's.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AVATAR_PIP_H  // NAME 2 d24 [avatar_pip.h]: header name assumed from the client's avatar_pip.cpp
#define __AVATAR_PIP_H

#include "always.h"
#include "ref_ptr.h"
#include "vector2.h"
#include "vector3.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\shared\ro_proxy.h"

class SpaceClientClass;
class UIViewClass;
class CameraClass;
class SimpleSceneClass;
class LightClass;
class AvatarClass;

class AvatarPIPClass  // NAME 5 thunk confirmed; was AvatarPipClass
{
public:
	AvatarPIPClass();									// 0x7E31B0	// NAME 3 agree qwen+sonnet
	~AvatarPIPClass();  // NAME 2 builder: 0x7E3410

	void Clear();								// 0x7E35D0 (the model off, then everything released; 0x7E36B0 inlines it)  // NAME 5 thunk probable; was Unknown_7E35D0
	bool Init(SpaceClientClass *sclient, const RefCountPtr<RenderObjClass> &vp, bool arg);	// 0x7E36B0 (FAIL_IF '!vp', '!sclient', '!Client->CurrentView', '!PIPView': the scene, the camera)  // NAME 5 thunk probable [sclient 2 builder, vp 2 builder, arg 1 neutral]; was Initialize
	bool Update_Avatar(const char *name, unsigned id, AvatarClass *avatar);	// 0x7E3A20 (FAIL_IF '!Client', '!aux', '!npc_id' 'PIPAvatarID': the avatar of id, or the given one)  // NAME 3 agree qwen+sonnet [name 1 neutral, id 1 neutral, avatar 3 agree]; was Unknown_7E3A20: what it does with them
	void Remove_Avatar();								// 0x7E4350 (the model off: the light and the carrier out of the scene, the scene out of PIPView's sort list)  // NAME 5 thunk probable; was Unknown_7E4350
	void Set_Avatar(const RefCountPtr<AvatarClass> &avatar);	// 0x7E43E0 (the avatar as the model)  // NAME 3 agree qwen+sonnet [avatar 3 agree]; was Unknown_7E43E0: what it holds
	void Set_Model(const RefCountPtr<RenderObjClass> &model);	// 0x7E4520 (the model onto the carrier, the scene into PIPView's sort list at the vp's sort level + 1)  // NAME 3 agree qwen+sonnet [model 3 agree]; was Unknown_7E4520: what it holds
	void Update_Camera(bool force);					// 0x7E4740 (the camera's viewport and view plane from the vp's position and size, unless unchanged)  // NAME 3 agree qwen+sonnet [force 3 agree]; was Unknown_7E4740: what it does

	SpaceClientClass *Client;									// +0x00 (0x7E36B0's FAIL_IF '!Client->CurrentView')  // NAME 2 builder: the FAIL_IF's
	UIViewClass *PIPView;								// +0x04 (the current view's slot +0x20)  // NAME 5 assert: avatar_pip.cpp l.163
	RefCountPtr<CameraClass> Camera;					// +0x08  // NAME 3 agree qwen+sonnet: neutral (D10): what it holds
	RefCountPtr<SimpleSceneClass> Scene;				// +0x0C  // NAME 3 agree qwen+sonnet: neutral (D10): what it holds
	RefCountPtr<RenderObjClass> Viewport;				// +0x10 the vp (0x7E36B0)	// NAME 3 agree qwen+sonnet; was Unknown010
	Vector2 Unknown014;									// +0x14 the vp's size (its bounding box's extent * 2)
	Vector3 Unknown01C;									// +0x1C the vp's position
	RefCountPtr<LightClass> Light;					// +0x28 the point light (the constructor's)	// NAME 3 agree qwen+sonnet; was Unknown028
	RefCountPtr<AvatarClass> Avatar;	// +0x2C the avatar (0x7E43E0; ui_chat_panel.cpp tests its +0x204)	// NAME 3 agree qwen+sonnet; was Unknown02C
	RefCountPtr<RenderObjClass> Model;				// +0x30 the model (0x7E4520)	// NAME 3 agree qwen+sonnet; was Unknown030
	RefCountPtr<ProxyRenderObjClass> Carrier;			// +0x34 the model's carrier (the constructor's)	// NAME 3 agree qwen+sonnet; was Unknown034
	bool CloseUp;									// +0x38 (0x7E36B0's arg; 0x7E3A20 hands it to 0x786410)	// NAME 3 agree qwen+sonnet; was Unknown038
};

#endif // __AVATAR_PIP_H
