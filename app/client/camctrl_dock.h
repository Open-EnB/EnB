// Earth & Beyond client (reconstruction): app\client\camctrl_dock.h, the docking camera (the client's camctrl_dock.cpp per
// its __FILE__ 0xB9E248; this header's name is provisional, NAME 3 by D24) (CC1, 2026-11-07).
#ifndef CAMCTRL_DOCK_H  // NAME 2 d24 [camctrl_dock.h]: header name from camctrl_dock.cpp (D24)
#define CAMCTRL_DOCK_H

#include "camctrl.h"
#include "camctrl_warp.h"

// The camera manager's seventh controller (state 6; vtable 0xB04B1C, 0x1C bytes): docking (flag 0) and undocking
// (flag 1) at the target SpaceClientClass +0x13AC, laid out from dock.ini's section for the target's render object
class DockCameraControllerClass : public CameraControllerClass  // NAME 5 thunk confirmed
{
public:
	DockCameraControllerClass(SpaceClientClass *client);			// 0x792320
	virtual ~DockCameraControllerClass();					// 0x7924E0, deleting 0x7924B0
	virtual void Start();							// +0x04 0x792560  // NAME 5 thunk probable: chance 0.0022 (SL, run 2026-12-04); override of the NAME 5 virtual
	virtual void Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target);	// +0x08 0x792590
	virtual void Stop();							// +0x0C 0x7926B0  // NAME 5 thunk confirmed
	virtual bool Unknown_14() { return(true); }			// +0x14 0x792490
protected:
	void Prepare_Path();								// 0x792750 (reads dock.ini, places the module and moves the ship)  // NAME 2 builder: order-fit, thunk NEAR, provisional: was Unknown_792750 (bsskey: its static ini and guard $S86 must sort ini first, 0..176 gave the client; of 2,837 names tried 3 hit the thunk slot as a protected member, all 3 also order ini first)
public:

	WarpCameraModuleClass *Unknown0C;					// +0x0C (0x79C8E0's module)
	unsigned Unknown10;									// +0x10 (the client clock +0x10BC at the start)
	bool Unknown14;										// +0x14 (dock.ini named a bone)
	float Duration;									// +0x18 (dock.ini's Duration, in ms)	// NAME 3 agree qwen+sonnet; was Unknown18
};

#endif // CAMCTRL_DOCK_H
