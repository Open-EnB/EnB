// Earth & Beyond client (reconstruction): app\client\camctrl_stargate.cpp, the stargate camera (state 3; notes at the end)
#include "camctrl_stargate.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "postate.h"
#include "random.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\main\unknown_4441e0.h"
static float Unknown_B04FF8 = 4.0f;				// NAME 1: neutral (D10): 0x795C80's

// @0x795900
StargateCameraControllerClass::StargateCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL),
	Unknown10(0),
	Unknown18(0)
{
	Unknown0C = new WarpCameraModuleClass(Client);
}

// @0x7959D0
StargateCameraControllerClass::~StargateCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x795A50
void StargateCameraControllerClass::Start()
{
	Place_Camera(0);
	Unknown10 = Client->CurrentTime;
	Unknown14 = 0;
}

// @0x795A80

void StargateCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	float distance = CameraManagerClass::Unknown_79B6B0();



















	FAIL_IF(!Client->Get_Avatar()) {
		return;
	}
	switch (Unknown14) {
		case 0: {
			Unknown0C->Update_Camera(pos, rot);
			bool close = false;
			unsigned int id = Client->Unknown13BC;
			ClientObjectClass *gate = Client->Find_Object(id);
			if (gate && gate->Is_Stargate()) {
				float dist = Vector3::Distance(gate->Unknown_24(), Client->Get_Avatar()->Unknown_24());
				if (dist < (gate->Get_Radius() + distance) * 0.5f) {
					close = true;
				} }
			static float Unknown_B05038 = 7000.0f;
			if ((float)(Client->CurrentTime - Unknown10) > Unknown_B05038 || close) {
				Unknown14 = 1;
				Unknown0C->Stop();
				Place_Camera(1);
				Client->CameraManager->Unknown_79B2B0(0x18);
			}
			break;
		}
		case 1:
			Unknown0C->Update_Camera(pos, rot);
			*mode = 2;
			return;
	}
	*mode = 2;
}

// @0x795C60
void StargateCameraControllerClass::Stop()
{
	Unknown0C->Stop();
}

static inline void Unknown_Set_Unknown14(WarpCameraModuleClass *module, bool value) { module->Unknown14 = value; } static inline void Unknown_Set_Target_ID(WarpCameraModuleClass *module, int id) { module->TargetID = id; }	// (0x795C80 stores the module's flag and target id through inline setters, stand-ins for the module's own: stored plainly the tail's scratch registers rotate, edx / eax / edx against the client's eax / edx / eax at 0x795F99)  // NAME 1 neutral [Unknown_Set_Unknown14, Unknown_Set_Target_ID, module 2, value 2, module 2, id 2]: stand-ins for inline setters of WarpCameraModuleClass, no client address
// @0x795C80
void StargateCameraControllerClass::Place_Camera(bool phase)
{
	FAIL_IF(!Client->Get_Avatar()) {
		return;
	}

	float distance = CameraManagerClass::Unknown_79B6B0();
	unsigned int id = Client->Unknown13BC; ClientObjectClass *gate = Client->Find_Object(id);	// NAME 2 builder [id, gate]: the gate's object id (a local as 0x795A30's) and the gate
	if (gate && gate->Is_Stargate()) {
		Vector3 pos; Vector3 offset;
		if (phase) {
			Matrix3D tm = gate->Unknown_28(true);
			float angle = The_Camera_Random.Get_Float() * (WWMATH_PI / 4.0f);
			switch (Unknown18) {
				case 0: angle = WWMATH_PI - angle; break;
				case 2: angle = -angle; break;
				case 3: angle = angle + WWMATH_PI; break;
			}


			float s = WWMath::Sin(angle);
			float c = WWMath::Cos(angle);	// NAME 2 builder: the angle's cosine
			offset.Set(distance, c * distance, s * distance); offset.Scale(Vector3(5.0f, 3.0f, 3.0f)); pos = tm * offset;
		} else {
			Matrix3D avatar_tm = Client->Get_Avatar()->Unknown_28(false);
			avatar_tm.Set_Translation(Client->Get_Avatar()->Unknown_24());
			float angle = The_Camera_Random.Get_Float() * (WWMATH_PI / 4.0f);
			Unknown18 = The_Camera_Random() % 4;
			switch (Unknown18) {
				case 1: angle = WWMATH_PI - angle; break;
				case 2: angle = angle + WWMATH_PI; break;
				case 3: angle = -angle; break;
			}


			float s = WWMath::Sin(angle);
			float c = WWMath::Cos(angle);	// NAME 2 builder: the angle's cosine
			offset.Set(distance, c * distance, s * distance); offset.Scale(Vector3(3.0f, 1.5f, 1.5f)); Matrix3D lookat;	// NAME 2 builder [lookat]: the frame looking from the avatar at the gate
			lookat.Obj_Look_At(avatar_tm.Get_Translation(), gate->Unknown_24(), 0.0f);
			pos = lookat * offset;
		}
		{ WarpCameraModuleClass *module = Unknown0C; module->Position.X = pos.X; module->Position.Y = pos.Y; module->Position.Z = pos.Z; }
		Unknown_Set_Unknown14(Unknown0C, true);
		Unknown_Set_Target_ID(Unknown0C, Client->AvatarID);
		Unknown0C->Start();

		ClientObjectClass *ship = Client->Get_Avatar();
































		FAIL_IF(!ship) {
			return;
		}
		Vector3 gate_pos = gate->Unknown_24();
		Vector3 ship_pos = ship->Unknown_24();
		ship->PositionalState = new Unknown718160Class(ship_pos, gate_pos, Unknown_B04FF8, Client->CurrentTime, ship->PositionalState);
	}
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7958F0-0x79619F (its <string> initialiser 0x796180 last): after camctrl_rescue.cpp's, before the state-9 controller 0x7961B0. Its own
** __FILE__ 0xB9E47C (e:\build\beta\G\app\Client\camctrl_stargate.cpp, FAIL_IF l.65, 106, 183). The static 0xB04FF8 (4.0) comes
** before the vtable, 0xB05038 (7000) and 0xB0503C (pi / 4) after it. 0x795C80 places the module for the phase:
** the offset is (distance, c distance, s distance) scaled by a constant vector (Vector3::Scale, as 0x793740: the client
** stores s distance in offset.Z, [ebp-0x14], at 0x795D7E / 0x795EEC), the gate's id is an int local as 0x795A30's, and the
** module's flag and target id go through the file-static inline setters Unknown_Set_Unknown14 / Unknown_Set_Target_ID
** (stand-ins for inline setters of the module's, no client address; FX4, 2026-12-01).
*/
