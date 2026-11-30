// Earth & Beyond client (reconstruction): app\client\camctrl_entersector.cpp, the sector-entry camera (state 4; notes at the end)
#include "camctrl_entersector.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "random.h"
#include "matrix3d.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
extern Random4Class The_Camera_Random;				// NAME 3 agree qwen+sonnet; was Unknown_BDB1C0: 0xBDB1C0, the camera controllers' generator outside this file

static Vector3 Offset_Scale(50.0f, 1.25f, 1.25f);	// NAME 3 agree qwen+sonnet; was Unknown_BE8688: neutral (D10): the offset's scale (initialiser 0x7934F0)
static float Angle_Spread = 0.3f * WWMATH_PI;		// NAME 3 agree qwen+sonnet; was Unknown_B04CBC: neutral (D10): the angle's spread (54 degrees)

// @0x793520
EnterSectorCameraControllerClass::EnterSectorCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL),
	Unknown10(0)
{
	Unknown0C = new CameraModule79C8E0Class(Client);
}

// @0x7935F0
EnterSectorCameraControllerClass::~EnterSectorCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x793670
void EnterSectorCameraControllerClass::Start()
{
	Unknown_793740();
	Unknown10 = Client->Unknown10BC;
}

// @0x7936A0
void EnterSectorCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	Unknown0C->Update_Camera(pos, rot);
	if (Client->Unknown10BC - Unknown10 > 5000) {
		Client->CameraManager->Unknown_79B2B0(7);
		*mode = 2;
		return;
	}
	*mode = 2;
}

// @0x793720
void EnterSectorCameraControllerClass::Stop()
{
	Unknown0C->Stop();
}

// @0x793740
// NOT EXACT: one operand order (offset.Z *= scale.Z: ours loads scale.Z first); functional
void EnterSectorCameraControllerClass::Unknown_793740()
{









	FAIL_IF(!Client->Get_Avatar()) {
		return;
	}
	Matrix3D tm = Client->Get_Avatar()->Unknown_28(true);
	float angle = (The_Camera_Random.Get_Float() - 0.5f) * Angle_Spread;
	if (The_Camera_Random.Get_Float() > 0.5f) {
		angle += WWMATH_PI;
	}
	float distance = CameraManagerClass::Unknown_79B6B0();
	float s = WWMath::Sin(angle);
	float c = WWMath::Cos(angle);
	Vector3 offset(distance, c * distance, s * distance);
	offset.Scale(Offset_Scale);
	Unknown0C->Position = tm * offset;
	Unknown0C->Unknown14 = true;
	Unknown0C->TargetID = Client->AvatarID;
	Unknown0C->Start();
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7934E0-0x79390F: after camctrl_emote.cpp's <string> initialiser 0x7934C0, starting with this file's
** initialiser of Offset_Scale 0x7934F0 (a file-scope Vector3: its $E is emitted before the functions), ending with
** <string>'s initialiser 0x7938F0. Its own __FILE__ 0xB9E330 (e:\build\beta\G\app\Client\camctrl_entersector.cpp,
** FAIL_IF l.73). 0xB04CBC is the angle's spread (0.3 pi). 0x793740 builds the offset (distance, c d, s d) and
** scales it by Offset_Scale (Vector3::Scale; the separate-component forms are further off).
*/
