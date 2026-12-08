// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\ui_starmap.h (name assumed from ui_starmap.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\ui_starmap.cpp'; the client holds no string of this header)
**
**	The PDA's star map window: the star map and galaxy map PIPs, resized through a mesh animation.
**	Constructor 0x7C63D0 (pdaint.cpp's 0x693612 news it), tables 0xB071E4 / 0xB071D8 / 0xB071CC, 0x104 bytes.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __UI_STARMAP_H  // NAME 2 d24 [ui_starmap.h]: header name assumed from the client's ui_starmap.cpp
#define __UI_STARMAP_H

#include "always.h"
#include "ref_ptr.h"
#include "intrface.h"
#include "map_pip.h"
#include "fontmanager.h"
#include "starmap_pip.h"

class NavigationListClass;
class GalaxyMapPIPClass;
class DynamicWindowInterface;
class UIMeshBttnClass;
class HAnimClass;
class SpaceClientClass;

class StarmapInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed
{
public:
	StarmapInterface(SpaceClientClass *client);					// 0x7C63D0  // NAME 3 agree qwen+sonnet [client]: neutral
	virtual ~StarmapInterface();							// 0x7C6700 (slot 0x7C66D0)
	virtual void One_Time();							// +0x54 0x7C6BF0 (loads the mesh, the fonts, the buttons)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x7C81F0	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x7C8440	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x7C8980 (per frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x7C8490  // NAME 2 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Install_Control_Keys(ControlKeysManager *manager);	// +0x70 0x7C7B40 (FAIL_IF '!manager')  // NAME 3 agree qwen+sonnet [manager 2 builder]; was Unknown_70: the FAIL_IF's
	virtual void Remove_Control_Keys(ControlKeysManager *manager);	// +0x74 0x7C7EA0 (FAIL_IF '!manager')	// NAME 5 thunk confirmed [manager 2]; was Set_Control_Keys: override of the slot the rows name (0x405862, 0x40816B, 0x40B0F5); override of the NAME 5 virtual

	float Get_Current_Frame() { return(CurrentFrame); }				// (the x87 load before the inlined 0x7C8E00)  // NAME 3 agree qwen+sonnet; was Get_Frame: what it does
	float Get_Min_Frame() { return(MinFrame); }			// (the same, 0x7C6BF0)  // NAME 3 agree qwen+sonnet: what it does
	void Show_How_To(const RefCountPtr<DynamicWindowInterface> &window, const Vector3 &position);	// (inlined twice in 0x7C8490)  // NAME 3 agree qwen+sonnet [window 2, position 2]; was Unknown_Show_How_To: what it does
	bool Unknown_7C8BA0(int mode);						// 0x7C8BA0 (0 the star map is current, 1 the galaxy map)  // NAME 1 [mode]: neutral
	void Unknown_7C8C20(int mode);						// 0x7C8C20 (switches the current PIP)  // NAME 1 [mode]: neutral
	bool Is_Pointer_Inside();								// 0x7C8D90	// NAME 3 agree qwen+sonnet; was Unknown_7C8D90
	StarmapPIPClass *Get_Starmap_PIP(bool on);			// 0x7C8DB0 (the main view's 0x512A00)  // NAME 5 thunk [on 3 agree]: what 0x512A00 passes / thunk order probable, binary.md 5.11
	void Unknown_7C8E00(float frame);					// 0x7C8E00  // NAME 3 agree qwen+sonnet [frame]: Frame
	bool Unknown_7C8E50(bool force);					// 0x7C8E50 (the labels)  // NAME 3 agree qwen+sonnet [force]: neutral
	bool Unknown_7C91A0();								// 0x7C91A0 (the "Dest: " label; 0x7C8980 every frame)
	void Unknown_7C94C0(bool on);						// 0x7C94C0 (the current PIP on or off)  // NAME 3 agree qwen+sonnet [on]: MapPIPClass::Unknown_0C's

	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0x84  // NAME 5 assert: ui_starmap.cpp l.211
	RefCountPtr<RenderObjClass> Viewport;				// +0x88  // NAME 5 assert: ui_starmap.cpp l.214
	RefCountPtr<HAnimClass> MeshAnim;					// +0x8C  // NAME 5 assert: ui_starmap.cpp l.217
	float CurrentFrame;										// +0x90 (0x7C8E00)  // NAME 3 agree qwen+sonnet; was Frame: what it holds
	float MaxFrame;										// +0x94 (the option 'Starmap_MaxFrame')  // NAME 3 agree qwen+sonnet: the option's
	float MinFrame;										// +0x98 (the option 'Starmap_MinFrame')  // NAME 3 agree qwen+sonnet: the option's
	bool Maximized;										// +0x9C (the option 'Starmap_Maximized')  // NAME 2: the option's
	StarmapPIPClass *StarmapPip;						// +0xA0  // NAME 3 agree qwen+sonnet: what it holds
	GalaxyMapPIPClass *GalaxyMapPip;					// +0xA4  // NAME 3 agree qwen+sonnet: what it holds
	MapPIPClass *CurrentPip;							// +0xA8 (one of the two)  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<FontSys> DestinationFont;				// +0xAC  // NAME 5 assert: ui_starmap.cpp l.232
	RefCountPtr<FontSys> SectorFont;					// +0xB0  // NAME 5 assert: ui_starmap.cpp l.233
	RefCountPtr<FontSys> SystemTitle;					// +0xB4  // NAME 5 assert: ui_starmap.cpp l.234
	RefCountPtr<FontSys> SystemName;					// +0xB8  // NAME 5 assert: ui_starmap.cpp l.235
	RefCountPtr<FontSys> SectorTitle;					// +0xBC  // NAME 5 assert: ui_starmap.cpp l.236
	RefCountPtr<FontSys> SectorName;					// +0xC0  // NAME 5 assert: ui_starmap.cpp l.237
	RefCountPtr<FontSys> StarbaseTitle;					// +0xC4  // NAME 5 assert: ui_starmap.cpp l.238
	RefCountPtr<FontSys> StarbaseName;					// +0xC8  // NAME 5 assert: ui_starmap.cpp l.239
	unsigned long DestinationID;							// +0xCC (the id the label shows)  // NAME 3 agree qwen+sonnet; was Destination: what it holds
	RefCountPtr<RenderObjClass> ResizeUp;				// +0xD0 ('RESIZE_UP')  // NAME 2: the sub-object's
	RefCountPtr<RenderObjClass> ResizeDown;				// +0xD4 ('RESIZE_DOWN')  // NAME 2: the sub-object's
	RefCountPtr<DynamicWindowInterface> StarmapHowToWindow;		// +0xD8 ('STARMAP_HOW_TO')  // NAME 3 agree qwen+sonnet; was HowToStarmap: what it holds
	RefCountPtr<DynamicWindowInterface> GalaxyMapHowToWindow;	// +0xDC ('STARMAP_HOW_TO')  // NAME 3 agree qwen+sonnet; was HowToGalaxyMap: what it holds
	UIMeshBttnClass *Buttons[7];						// +0xE0 (0xB9F8B8's)  // NAME 3 agree qwen+sonnet: what it holds
	int ZoomDirection;									// +0xFC (0x7C8980 zooms while it is not 0)  // NAME 2: what it holds
	int Unknown100;										// +0x100 (0x7C8E50: the galaxy map's +0x7C last seen)
};

#endif // __UI_STARMAP_H
