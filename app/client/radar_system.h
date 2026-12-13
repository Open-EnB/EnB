// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\radar_system.h (name assumed from radar_system.cpp, whose __FILE__ is the
**	client's 0xB9F270)
**
**	The radar (the main view's +0x80): each frame it walks the client's objects for the gutter and the starmap, and holds
**	the hovered and the targeted object. 0x50 bytes, no virtuals. sclient.h includes this header at its end (run
**	2026-11-29, I8: its stand-in of the same layout went).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __RADAR_SYSTEM_H  // NAME 2 d24 [radar_system.h]: header name assumed from the client's radar_system.cpp
#define __RADAR_SYSTEM_H

#include "ref_ptr.h"
#include "object_watch.h"	// ObjectWatchClass (RadarSystemWatchClass's base)

class SpaceClientClass;
class GutterRadarClass;
class NavigationListBuilder;
class NavigationListClass;
class StarmapPIPClass;
class RadarSystem;
class RadarSystemDataCacheClass;
class SceneClass;

// The radar's watch of a client object (vtable 0xB06858)
class RadarSystemWatchClass : public ObjectWatchClass	// NAME 1: neutral (D10)
{
public:
	RadarSystemWatchClass(RadarSystem *owner) : Owner(owner) {}	// (inline: 0x7BC770)  // NAME 2 builder [owner 2]: what it holds
	virtual void Unknown_Watch_0C();					// +0x0C 0x7BDDF0: the object goes
	void operator = (ClientObjectClass *object) { Unknown_08(object); }	// (the base's: the implicit copy assignment hides it)

	RadarSystem *Owner;							// +0x18  // NAME 2: what it holds
};

class RadarSystem  // NAME 5 thunk confirmed: the client's anchored thunks 0x409679 ??0 / 0x407775 ??1; was RadarSystemClass
{
public:
	RadarSystem(SpaceClientClass *client);					// 0x7BC770 (the main view's 0x50BA60)  // NAME 5 thunk confirmed: anchored 0x409679; NAME 2 [client]: what it stores
	~RadarSystem();								// 0x7BC930 (the main view's Shutdown 0x50C2F0)  // NAME 5 thunk confirmed: anchored 0x407775
	void Unknown_7BD920(int index);						// 0x7BD920 (cpacket.cpp: WARP_INDEX 156)  // NAME 3 agree qwen+sonnet [index]: the packet's Index
	void Set_Target(ClientObjectClass *target);		// 0x7BD6E0 (the main view's 0x513630 / 0x512400: the target)  // NAME 3 agree qwen+sonnet [target 2 builder]; was Unknown_7BD6E0: what 0x512400 passes
	void Clear_Paths(bool arg);						// 0x7BCA40 (the main view's slot +0x18): both paths cleared  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_7BCA40: never read
	bool Unknown_7BD980();								// 0x7BD980: the warp path is built
	const NavigationListClass &Get_Target_Path();		// 0x7BD960	// NAME 3 agree qwen+sonnet; was Unknown_7BD960
	void Unknown_7BCA70(GutterRadarClass *gutter, StarmapPIPClass *starmap, const RefCountPtr<SceneClass> &scene);	// 0x7BCA70 (the main view's 0x512A00, every frame)  // NAME 1 neutral [gutter 2, starmap 2, scene 2]: the radar's per-frame update, the name not shown

	ClientObjectClass *Get_Next_Gutter_Object();				// 0x7BD4C0: the next object after the target whose gutter data (0x79D840) is in the scene	// NAME 2 builder: what it does (Get_Gutter_Data, Is_In_Scene); was Get_Next_Starmap_Object
	ClientObjectClass *Get_Previous_Gutter_Object();				// 0x7BD5D0: the one before it	// NAME 2 builder: what it does (Get_Gutter_Data, Is_In_Scene); was Get_Previous_Starmap_Object
	void Set_Hover(ClientObjectClass *hover);		// 0x7BD860  // NAME 3 agree qwen+sonnet [hover 2 builder]; was Unknown_7BD860: what it sets
	bool Should_Show_In_Gutter(RadarSystemDataCacheClass &data_cache);	// 0x7BDBF0: shows in the gutter  // NAME 3 agree qwen+sonnet [data_cache 3 agree]; was Unknown_7BDBF0: as the gutter's Update
	bool Should_Show_On_Starmap(RadarSystemDataCacheClass &data_cache);	// 0x7BDC70: shows on the starmap  // NAME 3 agree qwen+sonnet [data_cache 3 agree]; was Unknown_7BDC70: as the gutter's Update
	void Unknown_7BDD50(RadarSystemDataCacheClass &data_cache, const RefCountPtr<SceneClass> &scene);	// 0x7BDD50  // NAME 3 agree qwen+sonnet [data_cache 3, scene 2]; was entry: as 0x7BCA70's

	SpaceClientClass *Client;									// +0x00 (the G_ASSERT's name)
	RadarSystemWatchClass Hover;						// +0x04  // NAME 2: 0x7BD860 sets it
	RadarSystemWatchClass Target;						// +0x20  // NAME 2: 0x7BD6E0 sets it
	NavigationListBuilder *WarpPath;						// +0x3C  // NAME 2: the starmap's FAIL_IF '!WarpPath'
	NavigationListBuilder *TargetPath;					// +0x40  // NAME 2: the starmap's FAIL_IF '!TargetPath'
	float ScanRange;									// +0x44 (the avatar's aux field)  // NAME 3 agree qwen+sonnet: what it holds
	int GutterCount;									// +0x48  // NAME 2: what it holds
	bool Unknown4C;										// +0x4C: the mouse is on the starmap
	bool ShowObjectNames;										// +0x4D: names of the objects under the mouse ('/art name', 0x74ABC0)	// NAME 3 agree qwen+sonnet; was Unknown4D
};

#endif //__RADAR_SYSTEM_H
