// Earth & Beyond client (reconstruction): app\client\camctrl_tractor.cpp, the tractor camera (state 8; notes at the end)
#include "camctrl_tractor.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "random.h"
#include "matrix3d.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\main\unknown_4441e0.h"

static const float AngleSpread = 45.0f;			// NAME 3 agree qwen+sonnet; was Unknown_B05198: neutral (D10): the angle's spread (degrees)
static const float Unknown_B0519C = -3.0f;			// NAME 1: neutral (D10): the offset along the line, in 0x79B6B0's distances
static const float Unknown_B051A0 = 3.0f;			// NAME 1: neutral (D10): the offset across it

// @0x797320
TractorCameraControllerClass::TractorCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL),
	Unknown10(0),
	Unknown14(0),
	TargetID(0),
	Phase(0)
{
	Unknown0C = new WarpCameraModuleClass(Client);
}

// @0x797410
TractorCameraControllerClass::~TractorCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x797490
void TractorCameraControllerClass::Start()
{
	Phase = 1;
	Place_Module();
	Unknown10 = Client->CurrentTime;
	TargetID = Client->TractorTargetID;
}

// @0x7974D0
void TractorCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	Update_Phase();
	if (Phase == 1 && TargetID != Client->TractorTargetID) {
		Restart();
	}
	Unknown0C->Update_Camera(pos, rot);
	if (Phase == 3) {
		Client->CameraManager->Set_Bit(0x10);
		Client->TractorTargetID = 0;
		*mode = 1;
		return;
	}
	*mode = 1;
}

// @0x797570
void TractorCameraControllerClass::Update_Phase()
{
	if (Phase == 3) {
		return;
	}
	if (Phase == 2) {
		if (Client->CurrentTime > Unknown14) {
			Phase = 3;
		}
		return;
	}
	if (Client->CurrentTime - Unknown10 > 15000) {
		Phase = 3;
		return;
	}
	ClientObjectClass *target = Client->Find_Object(Client->Get_Tractor_Target_ID());	// NAME 2 builder: the tractored target object
	ClientObjectClass *ship = Client->Get_Avatar();	// NAME 2 builder: the player's ship
	if (!target) {
		if (!ship) {
			Phase = 3;
			return;
		}
		Phase = 2;
		Unknown14 = Client->CurrentTime + 1000;
		Unknown0C->TargetID = ship->GameID;
	} else {
		Vector3 target_pos = target->Get_World_Position();	// NAME 2 builder: target world position
		Vector3 delta = target_pos - ship->Get_World_Position();	// NAME 2 builder: offset from ship to target
		float radius = target->Get_Radius();	// NAME 2 builder: target bounding radius
		float distance = CameraManagerClass::Unknown_79B6B0();	// NAME 2 builder: camera reach distance
		if (delta.Length2() < radius * radius + distance * distance) {
			if (!ship) {
				Phase = 3;
				return;
			}
			Phase = 2;
			Unknown14 = Client->CurrentTime + 1000;
			Unknown0C->TargetID = ship->GameID;
		}
	}
}

// @0x797720
void TractorCameraControllerClass::Stop()
{
	Unknown0C->Stop();
}

// @0x797740
void TractorCameraControllerClass::Restart()
{
	Stop();
	Start();
}

// @0x797770
// The target's id in a local first: the no-target branch then loads Client into eax as the client does (W6d)
void TractorCameraControllerClass::Place_Module()
{
	int id = Client->TractorTargetID; ClientObjectClass *target = Client->Find_Object(id);
	if (!target) {
		Client->CameraManager->Set_Bit(0x10);
		return;
	}
	ClientObjectClass *ship = Client->Get_Avatar();













































	FAIL_IF(!ship) {
		return;
	}
	float angle = The_Camera_Random.Get_Float() * (AngleSpread * WWMATH_PI / 180.0f);	// NAME 2 builder
	switch (The_Camera_Random(0, 1)) {
		case 1:
			angle = WWMATH_PI - angle;
			break;
	}
	float distance = CameraManagerClass::Unknown_79B6B0();
	float s = WWMath::Sin(angle);
	float c = WWMath::Cos(angle);
	Vector3 offset(Unknown_B0519C * distance, c * Unknown_B051A0 * distance, s * Unknown_B051A0 * distance);
	Vector3 target_pos = target->Get_World_Position();	// NAME 2 builder
	Matrix3D tm;
	tm.Obj_Look_At(ship->Get_World_Position(), target_pos, 0.0f);
	Unknown0C->Position = tm * offset;
	Unknown0C->WorldUp = true;
	Unknown0C->TargetID = Client->TractorTargetID;
	Unknown0C->Start();
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x797310-0x79798F: after camctrl_takeoff.cpp's <string> initialiser 0x797300, ending with its own at
** 0x797970 (before the state-2 controller's object 0x7979A0). Its __FILE__ 0xB9E504
** (e:\build\beta\G\app\Client\camctrl_tractor.cpp) is used only by 0x797770 (FAIL_IF l.176: places the module on the line from the avatar to the object).
** 0x797740 (stop and start again) is an ordinary member that /Ob2 inlines into the update: its own copy stays.
*/
