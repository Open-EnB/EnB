// Earth & Beyond client (reconstruction): app\client\camctrl_rescue.h, the rescue camera (the client's camctrl_rescue.cpp
// per its __FILE__ 0xB9E440; this header's name is provisional, NAME 3 by D24) (CC1, 2026-11-07).
#ifndef CAMCTRL_RESCUE_H  // NAME 2 d24 [camctrl_rescue.h]: header name from camctrl_rescue.cpp (D24)
#define CAMCTRL_RESCUE_H

#include "camctrl.h"
#include "camctrl_land.h"

// The camera manager's twelfth controller (state 11; vtable 0xB04F5C, 0x10 bytes): a camera behind and beside the
// avatar, on 0x79C4A0's module
class RescueCameraControllerClass : public CameraControllerClass	// NAME 3 agree qwen+sonnet; was CameraController11Class: neutral (D10)
{
public:
	RescueCameraControllerClass(SpaceClientClass *client);			// 0x7953B0
	virtual ~RescueCameraControllerClass();					// 0x795480, deleting 0x795450
	virtual void Start();							// +0x04 0x795500  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target);	// +0x08 0x795520
	virtual void Stop();							// +0x0C 0x795550  // NAME 2 d24: override of the NAME 5 virtual
	void Place_Camera();								// 0x795570 (places the module)	// NAME 3 agree qwen+sonnet; was Unknown_795570

	CameraModule79C4A0Class *Unknown0C;					// +0x0C (0x79C4A0's module)
};

#endif // CAMCTRL_RESCUE_H
