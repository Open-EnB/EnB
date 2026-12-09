// Earth & Beyond client (reconstruction): app\client\gd_warp.h. PROVISIONAL file name (D137): the warp button's
// class, as gd_uisld.cpp's object, which the client has right before it. Notes at the end of gd_warp.cpp.
#ifndef GD_WARP_H  // NAME 1 [gd_warp.h]: PROVISIONAL (D137), after its class
#define GD_WARP_H

#include "unknown_671300.h"
#include "..\..\wwlib\ref_ptr.h"

class WarpGadgetClass : public Unknown_671300Class  // NAME 5 thunk confirmed; was WarpButtonClass
{
public:
	WarpGadgetClass(RenderObjClass *robj, RenderObjClass *bar, const LayerClass &layer);	// 0x676000 (the base's 0x671300 with the bar, 0, 0, 3)  // NAME 1 [robj, layer, WarpGadgetClass 2]: the base's; NAME 2 [bar]: ui_cpit.cpp's 'WARP_BAR'
	// +0x00 0x676100 (deleting 0x6760D0): the implicit destructor (Bar released; no table store)
	virtual void On_Frame_Update();							// +0xAC 0x6762B0 (every frame: the flash fades, the bar scrolls by the state)	// NAME 3 agree qwen+sonnet; was Unknown_AC

	void Set_State(int state, unsigned int end_time);	// 0x676190 (ui_cpit.cpp: 5 incapacitated, 0 idle, 4 / 1 until a time, 2 flashed)  // NAME 2: what it does; NAME 1 [state, end_time]: what ui_cpit.cpp passes

	RefCountPtr<RenderObjClass> Bar;					// +0x80 (the constructor's second model; slot +0xAC's 0x496110 highlight on it)  // NAME 2: ui_cpit.cpp's 'WARP_BAR'
	int State;											// +0x84 (Set_State's: 0 idle, 1 / 4 timed, 2 / 3 flashed, 5 off)  // NAME 3 agree qwen+sonnet: what Set_State stores
	float Duration;										// +0x88 (the seconds to end_time)  // NAME 3 agree qwen+sonnet: what Set_State stores
	unsigned int EndTime;								// +0x8C (Set_State's sync time)  // NAME 3 agree qwen+sonnet: what Set_State stores
	float Flash;										// +0x90 (1 on a flash, down to 0 by the frame time)  // NAME 1: what slot +0xAC does with it
};

#endif // GD_WARP_H
