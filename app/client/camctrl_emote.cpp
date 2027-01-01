// Earth & Beyond client (reconstruction): app\client\camctrl_emote.cpp, the emote camera (state 10; notes at the end)
#include "camctrl_emote.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// @0x7930E0
EmoteCameraControllerClass::EmoteCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client)
{
	Unknown0C = new WarpCameraModuleClass(Client);
}

// @0x7931B0
EmoteCameraControllerClass::~EmoteCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x793230
void EmoteCameraControllerClass::Start()
{
	Update_Camera_Position();
}

// @0x793250
void EmoteCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	Unknown0C->Update_Camera(pos, rot);
	*mode = 1;
}

// @0x793280
void EmoteCameraControllerClass::Stop()
{
	Unknown0C->Stop();
}

// @0x7932A0
void EmoteCameraControllerClass::Update_Camera_Position()
{
	ClientObjectClass *ship = Client->Get_Avatar();














	FAIL_IF(!ship) {
		return;
	}
	float distance = CameraManagerClass::Unknown_79B6B0() * 4.0f;
	Vector3 pos = Client->CameraManager->Position;
	Vector3 ship_pos = ship->Get_World_Position();	// NAME 2 builder
	Vector3 dir = ship_pos - pos;
	if (dir.Length2() < distance * distance) {
		dir.Normalize();
		pos = ship_pos - dir * distance;
	}
	Unknown0C->Position = pos;
	Unknown0C->WorldUp = true;
	Unknown0C->TargetID = Client->AvatarID;
	Unknown0C->Start();
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7930D0-0x7934DF: after camctrl_dock.cpp's <string> initialiser 0x7930B0, ending with its own at
** 0x7934C0. Its own __FILE__ 0xB9E2D8 (e:\build\beta\G\app\Client\camctrl_emote.cpp, FAIL_IF l.62). The client's
** function table runs 0x7932A0 to 0x79350F (623 bytes, over the two initialisers): appfile.py shows it as PREFIX,
** ours being the whole of the client's 0x7932A0-0x793445.
*/
