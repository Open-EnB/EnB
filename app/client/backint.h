// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\backint.h (PROVISIONAL, D137: backint.cpp's header; its __FILE__ 0xB78C80)
*/
#ifndef BACKINT_H
#define BACKINT_H

#include "intrface.h"

class RenderObjClass;
class SimpleSceneClass;

// backint.cpp's interface (0x8C bytes, tables 0xAEE924 / 0xAEE918 / 0xAEE90C): the backdrop (the main view's +0x1DC
// over its +0x110 scene, the scripted movie view's skybox over its background scene). It keeps a model in its scene,
// the override's when it has one, else the backdrop's, and moves it onto the view's camera every frame.
class BackgroundInt : public InterfaceMemberClass  // NAME 5 thunk confirmed; was BackInterfaceClass: 6 of 7 slots land, chance 3.4e-09 (FS 2026-12-04)
{
public:
	BackgroundInt(UIViewClass *view, SimpleSceneClass *scene);	// 0x53AA30  // NAME 5 thunk confirmed [view 2, scene 2]
	virtual ~BackgroundInt();										// 0x53AAB0 (deleting 0x53AA80)  // NAME 5 thunk confirmed
	virtual void One_Time();											// 0x53AB80: the backdrop's NULL object  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();											// 0x53AC00: the shown model into the scene, after the base's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();											// 0x53AC40: the shown model out, then the base's	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();											// 0x53AE30: the shown model to the camera's position  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Unknown_88(RenderObjClass *robj);						// 0x53AC80: the backdrop model (G_ASSERT 'robj')  // NAME 3 agree qwen+sonnet [robj]: the assert's
	virtual void Unknown_8C(RenderObjClass *robj);						// 0x53AD40: the override model (NULL: back to the backdrop)  // NAME 3 agree qwen+sonnet [robj]: as +0x88's
	RenderObjClass *Backdrop;											// +0x84  // NAME 3 agree qwen+sonnet: what 0x513540 hands it
	RenderObjClass *Override;											// +0x88  // NAME 3 agree qwen+sonnet: it takes the backdrop's place while set
};

#endif
