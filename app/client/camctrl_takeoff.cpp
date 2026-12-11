// Earth & Beyond client (reconstruction): app\client\camctrl_takeoff.cpp, the take-off camera (state 9; notes at the end)
#include "camctrl_takeoff.h"
#include "eff_o.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "postate.h"
#include "random.h"
#include "obbox.h"
#include "castres.h"
#include "scene.h"
#include "aabox.h"
#include "matrix3d.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "enbscene.h"
#include "..\main\unknown_4441e0.h"	// The_Camera_Random (0xBDB1C0)

// (0x796920 stores the module's flag and target id through WarpCameraModuleClass's inline setters: stored plainly the tail's scratch registers rotate against the client's at 0x79707A)

static const float Unknown_B050B0 = 5000.0f;	// 0xB050B0 (0x796920's sweep length and no-hit rise: its four reads are the client's only ones of this address, and the rise loads it before Unknown30.Z at 0x796F25, a memory operand, not a literal)  // NAME 1 neutral: after its address
static const float YawMin = 45.0f, YawRange = 315.0f, RiseMin = 100.0f, RiseRange = 500.0f, ClimbOffsetScale = 1.5f, ApproachDistanceRange = 7.0f, ApproachDistanceMin = 10.0f, ApproachOffsetScale = 1.5f, ApproachAngleRange = 30.0f;	// 0xB050BC-0xB050DC: 0x796920's (degrees, the rise, the climb camera's offset scale), then Unknown_08's; the pitch's 30 / 30 (0xB050B4 / 0xB050B8) as statics cost 0x796920 its exact scheduling: literals  // NAME 2 builder [YawMin, YawRange, RiseMin, RiseRange, ClimbOffsetScale, ApproachDistanceRange, ApproachDistanceMin, ApproachOffsetScale, ApproachAngleRange]

// @0x7961B0
TakeoffCameraControllerClass::TakeoffCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL),
	Unknown10(0),
	Unknown14(0)
{
	Unknown0C = new WarpCameraModuleClass(Client);
}

// @0x796280
TakeoffCameraControllerClass::~TakeoffCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x796300
void TakeoffCameraControllerClass::Start()
{
	Unknown_796920();
	Unknown5C = false;
	Unknown10 = Client->CurrentTime;
	Unknown14 = Client->Next_Local_ID();
	EffectClass *effect = Unknown_6E9490(0x170, Unknown14, 5000, Unknown10, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);





















































	FAIL_IF(!effect) return;

	UnaryEffectClass *source = effect->As_Unary_Effect();
	if (source) {
		source->Set_Source_Object_ID(Client->AvatarID);
	} else {
		G_ASSERT(0);
	}
	MainViewClass *view = Client->MainView;
	Client->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
}

// @0x796440
// (one *mode = 2 at the end: the client's three byte-identical tails are the compiler's copies of it; written out in each phase they took eax / ecx / edx and edi was pushed in the prologue. Each phase has its own tm, so the two Unknown_30 calls do not merge: 17 calls)
void TakeoffCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	ClientObjectClass *ship = Client->Get_Avatar();
	float distance = CameraManagerClass::Unknown_79B6B0();
	FAIL_IF(!ship) {
		return;
	}
	Unknown0C->Update_Camera(pos, rot);
	unsigned int elapsed = Client->CurrentTime - Unknown10;
	if (elapsed < 2000) {
		float t = (float)elapsed / 2000.0f;	// NAME 1 neutral: a time fraction, its use not named
		Quaternion q;
		Slerp(q, StartRotation, EndRotation, t * t);
		Matrix3D tm = Build_Matrix3D(q);
		Vector3 p = Lerp(Unknown24, Unknown30, t);
		tm.Set_Translation(p);
		if (ship->PositionalState->Get_Type() == PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			((ClientSideProceduralPositionalStateClass *)ship->PositionalState)->Set_Current_Transform(Client->CurrentTime, tm);


		}
	} else if (elapsed < 5000) { Matrix3D tm;
		if (!Unknown5C) {
			Unknown5C = true;
			
			tm.Obj_Look_At(Unknown30, Unknown18, 0.0f);
			float angle = (The_Camera_Random.Get_Float() - 0.5f) * ApproachAngleRange; angle = angle * WWMATH_PI / 180.0f;	// NAME 2 builder
			switch (The_Camera_Random(0, 1)) { case 1:
				angle = WWMATH_PI - angle;
			}
			float dist = (The_Camera_Random.Get_Float() * ApproachDistanceRange + ApproachDistanceMin) * distance;	// NAME 2 builder
			float s = WWMath::Sin(angle);
			float c = WWMath::Cos(angle); c *= ApproachOffsetScale; c *= distance; s *= ApproachOffsetScale; s *= distance;	// NAME 2 builder
			Vector3 offset(dist, c, s); Unknown0C->Position = tm * offset;
			Unknown0C->Start();
		}
		float t = (float)(elapsed - 2000) * 0.00033333333f;
		tm = Build_Matrix3D(EndRotation);
		Vector3 p; Lerp(Unknown30, Unknown18, t, &p);
		tm.Set_Translation(p);
		if (ship->PositionalState->Get_Type() == PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			((ClientSideProceduralPositionalStateClass *)ship->PositionalState)->Set_Current_Transform(Client->CurrentTime, tm);


		}
	} else {
		Client->CameraManager->Unknown_79B2B0(0x12);
	}
	*mode = 2;
}















// @0x796850
void TakeoffCameraControllerClass::Stop()
{
	Unknown0C->Stop();
	ClientObjectClass *ship = Client->Get_Avatar();
	FAIL_IF(!ship) {
		return;
	}
	PositionalStateClass *state = ship->PositionalState;
	if (state && state->Is_Client_Side()) {
		ship->PositionalState = state->Get_Old_State();
		delete state;
	}
	EffectClass *effect = Client->Get_Effect(Unknown14);
	if (effect) {
		effect->Unknown_6E6E30();
	}
}

// @0x7968F0
bool TakeoffCameraControllerClass::Unknown_14()
{
	return(Client->CurrentTime - Unknown10 > 2000);
}
// @0x796920
//
void TakeoffCameraControllerClass::Unknown_796920()
{
	ClientObjectClass *ship = Client->Get_Avatar();
	FAIL_IF(!ship) {
		return;
	}
	RenderObjClass *ship_ro = ship->RenderObject;
	FAIL_IF(!ship_ro) {
		return;
	}

	Unknown24 = ship->Unknown_24();
	Unknown30.Set(Unknown24.X, Unknown24.Y, (The_Camera_Random.Get_Float() * RiseRange + RiseMin) + Unknown24.Z);
	StartRotation = Build_Quaternion(ship->Unknown_28(true));

	int i = 0; retry: do {	// NAME 2 builder: the count of casts tried
		if (i >= 10) {
			const Vector3 &top = Unknown30; Unknown18.Set(top.X, top.Y, Unknown_B050B0 + top.Z);	// NAME 2 builder [top]: the climb's top, read through its address as the client's edi
			break;
		}
		++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch = pitch * WWMATH_PI / 180.0f;	// NAME 2 builder: the random pitch, degrees to radians
		float yaw = (The_Camera_Random.Get_Float() * YawRange + YawMin) * WWMATH_PI / 180.0f;	// NAME 2 builder
		yaw += ship->Unknown_28(true).Get_Z_Rotation();
		float c_p = WWMath::Cos(pitch);
		float s_p = WWMath::Sin(pitch);
		Matrix3D rotation(true); rotation.Rotate_Z(yaw);
		Vector3 dir = rotation * Vector3(c_p, 0.0f, s_p);
		Vector3 offset = dir * Unknown_B050B0;	// NAME 2 builder: the sweep from the climb to the cast end
		Unknown18 = Unknown30 + offset;

		AABoxClass model_box; ship_ro->Get_Obj_Space_Bounding_Box(model_box); // NAME 2: 0x796b98
		OBBoxClass local_box(Vector3(0.0f, 0.0f, 0.0f), model_box.Extent); // NAME 2: identity basis and model box, 0x796bd8
		OBBoxClass start_box, end_box; // NAME 3 agree qwen+sonnet [end_box, start_box 2 builder]: 0x796da1 and 0x796e42
		rotation.Make_Identity(); rotation = ship->Unknown_28(true); // NAME 2: 0x796cc2
		rotation.Set_Translation(Unknown30);
		OBBoxClass::Transform(rotation, local_box, &start_box);
		rotation.Set_Translation(Unknown18);
		OBBoxClass::Transform(rotation, local_box, &end_box);
		CastResultStruct result;
		((ENBSceneClass *)Client->MainView->Unknown_64())->Cast_Box(start_box, end_box, dir * 1000000.0f, &result, ship_ro, false);
		if (result.Fraction < 1.0f) {
			goto retry;
		}
	} while (false);

	Matrix3D lookat;
	lookat.Obj_Look_At(Unknown30, Unknown18, 0.0f);
	EndRotation = Build_Quaternion(lookat);

	float distance = CameraManagerClass::Unknown_79B6B0();
	float angle = The_Camera_Random.Get_Float() * 360.0f; angle = angle * WWMATH_PI / 180.0f;	// NAME 2 builder


	lookat.Obj_Look_At((Unknown24 + Unknown30) * 0.5f, Unknown30, 0.0f);
	float s = WWMath::Sin(angle);
	float c = WWMath::Cos(angle); s = s * distance * ClimbOffsetScale; c = c * distance * ClimbOffsetScale;	// NAME 2 builder
	Vector3 cam_off(0.0f, c, s); // NAME 2 builder
	Vector3 camera_position = lookat * cam_off; { WarpCameraModuleClass *module = Unknown0C; module->Position.X = camera_position.X; module->Position.Y = camera_position.Y; module->Position.Z = camera_position.Z; } // NAME 2 builder [camera_position 2, module 2]
	Unknown0C->Set_World_Up(true);
	Unknown0C->Set_Target_ID(Client->AvatarID);
	Unknown0C->Start();

	ship->PositionalState = new ClientSideProceduralPositionalStateClass(Client->CurrentTime, ship->Unknown_28(true), ship->PositionalState);
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7961A0-0x79730F: after camctrl_stargate.cpp's <string> initialiser 0x796180, ending with its own at
** 0x797300. Its own __FILE__ 0xB9E4BC (e:\build\beta\G\app\Client\camctrl_takeoff.cpp, FAIL_IFs l.106 / 190, G_ASSERT
** l.112; 0x796440 l.124, 0x796920 l.214, 218): the start and the stop have land's shape (effect 0x170 for five seconds).
** 0x796920 (FX4, 2026-12-01): the cast is retried by a goto on the blocked result (the client's back edge is the
** tested branch, jne 0x796F1D to the reload of i at 0x796A2D); the 5000 of the sweep and of the no-hit rise is the
** file's static const float Unknown_B050B0 (the client's only four reads of 0xB050B0, loaded before Unknown30.Z at
** 0x796F25 as a memory operand); the module's flag and target id go through the module's inline setters
** Set_World_Up / Set_Target_ID (file-static stand-ins until AUd).
*/
