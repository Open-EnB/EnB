// Earth & Beyond client (reconstruction): app\client\camctrl_emote.h, the emote camera (the client's camctrl_emote.cpp per
// its __FILE__ 0xB9E2D8; this header's name is provisional, NAME 3 by D24) (CC1, 2026-11-07).
#ifndef CAMCTRL_EMOTE_H  // NAME 2 d24 [camctrl_emote.h]: header name from camctrl_emote.cpp (D24)
#define CAMCTRL_EMOTE_H

#include "camctrl.h"
#include "unknown_7979a0.h"

// The camera manager's eleventh controller (state 10; vtable 0xB04BEC, 0x10 bytes): holds the camera where it is,
// at least four times 0x79B6B0's distance from the avatar
class EmoteCameraControllerClass : public CameraControllerClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	EmoteCameraControllerClass(SpaceClientClass *client);			// 0x7930E0
	virtual ~EmoteCameraControllerClass();					// 0x7931B0, deleting 0x793180
	virtual void Start();							// +0x04 0x793230  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target);	// +0x08 0x793250
	protected: virtual void Stop();							// +0x0C 0x793280  // NAME 5: thunk order confirmed, binary.md 5.11
	public: void Update_Camera_Position();								// 0x7932A0 (places the module)	// NAME 5 thunk probable; was Unknown_7932A0

	CameraModule79C8E0Class *Unknown0C;					// +0x0C (0x79C8E0's module)
};

#endif // CAMCTRL_EMOTE_H
