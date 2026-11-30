// Earth & Beyond client (reconstruction): app\client\camctrl_rescue.cpp, the rescue camera (state 11; notes at the end)
#include "camctrl_rescue.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "random.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
extern Random4Class The_Camera_Random;				// NAME 3 agree qwen+sonnet; was Unknown_BDB1C0: 0xBDB1C0, the camera controllers' generator outside this file

static float Unknown_B04F3C = 1.75f;			// NAME 1: neutral (D10): the side offset, in 0x79B6B0's distances
static float Unknown_B04F40 = 0.5f;				// NAME 1: neutral (D10): the forward offset

// @0x7953B0
RescueCameraControllerClass::RescueCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL)
{
	Unknown0C = new CameraModule79C4A0Class(Client);
}

// @0x795480
RescueCameraControllerClass::~RescueCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x795500
void RescueCameraControllerClass::Start()
{
	Place_Camera();
}

// @0x795520
void RescueCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	Unknown0C->Update_Camera(pos, rot);
	*mode = 1;
}

// @0x795550
void RescueCameraControllerClass::Stop()
{
	Unknown0C->Stop();
}

// @0x795570

void RescueCameraControllerClass::Place_Camera()
{
	ClientObjectClass *ship = Client->Get_Avatar();



















	FAIL_IF(!ship) {
		return;
	}
	Matrix3D cam(true);
	Matrix3D tm = ship->Unknown_28(true);
	float distance = CameraManagerClass::Unknown_79B6B0();
	Vector3 y = tm.Get_Y_Vector();
	Vector3 x = tm.Get_X_Vector();
	Vector3 pos;
	tm.Get_Translation(&pos);
	Vector3 from;
	from = (x * Unknown_B04F40 + y * Unknown_B04F3C * (float)(The_Camera_Random(0, 1) ? -1 : 1)) * distance + pos;
	cam.Look_At(from, pos, 0.0f);
	Unknown0C->Unknown08 = cam;
	static float Unknown_B04F80 = -0.000005f;	// NAME 1: neutral (D10)
	static float Unknown_B04F84 = 0.000005f;	// NAME 1: neutral (D10)
	Unknown0C->Unknown38 = The_Camera_Random(0, 1) ? Unknown_B04F84 : Unknown_B04F80;
	Unknown0C->Unknown3C = The_Camera_Random(0, 2);
	Unknown0C->Start();
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7953A0-0x7958EF: after camctrl_pland.cpp's <string> initialiser 0x795380, ending with its own at 0x7958D0
** (before the state-3 controller 0x795900). Its own __FILE__ 0xB9E440 (e:\build\beta\G\app\Client\camctrl_rescue.cpp,
** FAIL_IF l.75). The statics 0xB04F3C / 0xB04F40 (1.75, 0.5) come before the vtable, 0xB04F80 / 0xB04F84 (-+5e-6)
** after it: function-local here. 0x795570 puts the camera at (X 0.5 +- Y 1.75) distances from the avatar, looking
** at it. Declaring from before assigning the expression preserves the client's
** temporary lifetimes and reproduces 0x795570 exactly.
*/
