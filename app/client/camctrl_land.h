// Earth & Beyond client (reconstruction): app\client\camctrl_land.h, the landing camera (the client's camctrl_land.cpp per
// its __FILE__ 0xB9E374; this header's name is provisional, NAME 3 by D24) (CC1, 2026-11-07).
#ifndef CAMCTRL_LAND_H  // NAME 2 d24 [camctrl_land.h]: header name from camctrl_land.cpp (D24)
#define CAMCTRL_LAND_H

#include "camctrl.h"
#include "cammod.h"
#include "matrix3d.h"

// The camera module the landing camera drives (constructor 0x79C4A0, table 0xB05594, 0x44 bytes: unknown_79c4a0.cpp,
// the object after cammod_chase.cpp's; declared here, PROVISIONAL, D137), laid out from camctrl_land.cpp's 0x793CE0 stores
class CameraModule79C4A0Class : public CameraModuleClass	// NAME 1: neutral (D10)
{
public:
	CameraModule79C4A0Class(SpaceClientClass *client);			// 0x79C4A0
	virtual ~CameraModule79C4A0Class() {}				// 0x79C540, deleting 0x79C510
	virtual void Start();							// +0x04 0x79C560 (the start time, then the base's)	// NAME 5 thunk confirmed; was Unknown_04: override of the slot the rows name (0x40C180, 0x40E31D)
	virtual void Update_Camera(Vector3 *des_pos, Quaternion *des_quat);	// +0x08 0x79C590 (+0x08 turned about axis +0x3C by the time since the start times +0x38)	// NAME 5 thunk probable; was Unknown_08: override of the slot the rows name (0x409264)

	Matrix3D Unknown08;									// +0x08 (0x793CE0: the camera's transform)
	float Unknown38;									// +0x38 (0x793CE0: +-0.00002 at random)
	void Set_Unknown38(float value) { Unknown38 = value; }	// (inline: 0x793CE0 stores the rate through it, the client's eax again at the Axis store 0x794060)  // NAME 1 neutral [value 2]: after the member (D10)
	int Axis;										// +0x3C (0x793CE0: 2)	// NAME 3 agree qwen+sonnet; was Unknown3C
	void Set_Axis(int axis) { Axis = axis; }			// (inline: 0x793CE0 stores the axis through it, the client's ecx / eax at Start 0x79406A)  // NAME 2 builder [axis 2]: what it sets, after the member
	int StartTime;										// +0x40 (0x79C560: the client clock CurrentTime at the start)	// NAME 3 agree qwen+sonnet; was Unknown40
};

// The camera manager's sixth controller (state 5; vtable 0xB04D4C, 0x18 bytes): the landing at the target SpaceClientClass
// +0x13B8, with effect 0x16A on the avatar; after four seconds request 9
class LandCameraControllerClass : public CameraControllerClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	LandCameraControllerClass(SpaceClientClass *client);			// 0x793920
	virtual ~LandCameraControllerClass();					// 0x793A10, deleting 0x7939E0
	virtual void Start();							// +0x04 0x793A90  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target);	// +0x08 0x793BC0
	virtual void Stop();							// +0x0C 0x793C40  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Unknown_14() { return(true); }			// +0x14 0x7939C0
	void Unknown_793CE0();								// 0x793CE0 (places the module, moves the ship along a spline)

	CameraModule79C4A0Class *Unknown0C;					// +0x0C (0x79C4A0's module)
	unsigned Unknown10;									// +0x10 (the client clock +0x10BC at the start)
	unsigned Unknown14;									// +0x14 (the effect's id: the client's +0x113C counted down)
};

#endif // CAMCTRL_LAND_H
