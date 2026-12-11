// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\gutter_radar.h (name assumed from gutter_radar.cpp, whose __FILE__
**	is 'e:\build\beta\G\app\client\gutter_radar.cpp'; the client holds no string of this header)
**
**	The icons round the edge of the screen for objects off it, and the two target reticles: the main view's +0x84,
**	0x24 bytes, no virtuals.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GUTTER_RADAR_H  // NAME 2 d24 [gutter_radar.h]: header name assumed from the client's gutter_radar.cpp
#define __GUTTER_RADAR_H

#include "ref_ptr.h"
#include "vector3.h"

class SpaceClientClass;
class InterfaceSceneClass;
class ClientObjectClass;
class TargetReticleClass;

class MouseTargeting;
class RadarSystemDataCacheClass;

class GutterRadarClass	// NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for gutter_radar.cpp
{
public:
	GutterRadarClass(SpaceClientClass *client, const RefCountPtr<InterfaceSceneClass> &scene);	// 0x7B6BD0 (slot 0x417931 NEAR with RefCountPtr<InterfaceSceneClass>)  // NAME 3 agree qwen+sonnet [client 2 builder, scene 2 builder]: what it stores
	~GutterRadarClass();															// 0x7B6D80

	void Set_Targets(ClientObjectClass *first, ClientObjectClass *second, MouseTargeting *mouse_target);	// 0x7B6E40 (radar_system.cpp's 0x7BCA70)  // NAME 2: what it does
	void Update(RadarSystemDataCacheClass *entry);									// 0x7B7040 (radar_system.cpp's 0x7BCA70)  // NAME 2: what it does
	void Clear_Mouse_Target();														// 0x7B71B0 (radar_system.cpp's 0x7BCA70)  // NAME 2: what it does

private:
	bool Project(const Vector3 &pos, float radius);									// 0x7B71D0: the object's place on the screen, or on its edge; true when it is on the screen  // NAME 2: what it does
	float Get_Icon_Scale(const Vector3 &pos, float radius);							// 0x7B75E0: from the Gutter_Icon_* options  // NAME 2: its options

	SpaceClientClass *Client;								// +0x00 (the FAIL_IF's name)
	RefCountPtr<InterfaceSceneClass> Scene;			// +0x04 (the constructor's parameter type)  // NAME 3 agree qwen+sonnet: what it holds
	TargetReticleClass *Reticle08;					// +0x08: size 0x44, hud01a at sort level 0x1C, no text  // NAME 1: neutral (D10)
	TargetReticleClass *SecondaryReticle;					// +0x0C: sort level 0x1A, with text  // NAME 3 agree qwen+sonnet; was Reticle0C: neutral (D10)
	Vector3 Position;								// +0x10: X, Y 0..1 of the screen, the icon's centre; Z the view-space depth  // NAME 2: what it holds
	float Size;										// +0x1C: in the same units  // NAME 2: what it holds
	MouseTargeting *MouseTarget;					// +0x20 (the G_ASSERT's name)
};

#endif //__GUTTER_RADAR_H
