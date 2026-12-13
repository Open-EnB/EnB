// Earth & Beyond client (reconstruction): app\client\camctrl_warp.h. PROVISIONAL file name (D137): the camera
// controller of state 2 (the object 0x7979A0-0x798ACF has no __FILE__ or assert) (CM1, 2026-11-07).
#ifndef CAMCTRL_WARP_H  // NAME 2 d24 [camctrl_warp.h]: camctrl_ + WarpCameraControllerClass's stem, after camctrl_tractor and before camera_manager in retail's object order (D289; call C12); was unknown_7979a0
#define CAMCTRL_WARP_H

#include "camctrl.h"
#include "vector3.h"
#include "cammod.h"

// The camera module this controller drives (constructor 0x79C8E0, 0x1C bytes, vtable 0xB05630: unknown_79c8e0.cpp,
// the object after unknown_79c4a0.cpp's)
class WarpCameraModuleClass : public CameraModuleClass	// NAME 3 agree qwen+sonnet; was CameraModule79C8E0Class: neutral (D10)
{
public:
	WarpCameraModuleClass(SpaceClientClass *client);			// 0x79C8E0
	virtual ~WarpCameraModuleClass() {}				// 0x79C950, deleting 0x79C920
	virtual void Update_Camera(Vector3 *des_pos, Quaternion *des_quat);	// +0x08 0x79C970 (looks from Position at the object Unknown18's bounding-sphere centre)	// NAME 5 thunk probable; was Unknown_08: override of the slot the rows name (0x409264)
	Vector3 Position;									// +0x08 (the controller's placements set it; the constructor 0)  // NAME 3 agree qwen+sonnet: what 0x798570 stores
	void Set_World_Up(bool on) { WorldUp = on; }		// (inline: the docking, planet-landing, stargate and take-off placements store +0x14 through it, D16)  // NAME 2 builder [on 2]: what it stores
	void Set_Target_ID(int id) { TargetID = id; }		// (inline: the same placements store +0x18 through it, D16)  // NAME 2 builder [id 2]: what it stores
	bool WorldUp;										// +0x14 (the constructor true): 0x79C970 takes world Z as up when set, else the side of the target's X axis facing up  // NAME 2 builder: what 0x79C970 does with it; was Unknown14
	int TargetID;										// +0x18 (the placements: the avatar's id)	// NAME 3 agree qwen+sonnet; was Unknown18
};

// The camera manager's third controller (state 2; vtable 0xB05268, 0x1C bytes)
class WarpCameraControllerClass : public CameraControllerClass	// NAME 3 agree qwen+sonnet; was CameraController02Class: neutral (D10)
{
public:
	WarpCameraControllerClass(SpaceClientClass *client);			// 0x7979A0
	virtual ~WarpCameraControllerClass();					// 0x797A90, deleting 0x797A60
	virtual void Start();							// +0x04 0x797B10  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target);	// +0x08 0x797B50 (the warp's phases 0-4 by the client clock and the warp path)
	virtual void Stop();							// +0x0C 0x798130 (stops the phase's module)  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_7981B0();								// 0x7981B0 (phase 0's module placement, from the start)
	void Unknown_798570();								// 0x798570 (phase 3's module placement)
	void Unknown_7987F0();								// 0x7987F0 (phase 4's module placement)

	CameraModuleClass *Unknown0C;						// +0x0C (0x79C8E0's module)
	int Unknown10;										// +0x10 (the phase, 0-4; 2 uses the manager's chase module)
	int Unknown14;										// +0x14 (-1; the start sets the client clock + 2000)
	int Unknown18;										// +0x18
};

#endif // CAMCTRL_WARP_H
