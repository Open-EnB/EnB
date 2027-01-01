// Earth & Beyond client (reconstruction): app\client\camctrl_pland.cpp, the planet-landing camera (state 7; notes at the end)
#include "camctrl_pland.h"
#include "eff_o.h"
#include "camera_manager.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "postate.h"
#include "ini.h"
#include "random.h"
#include "matrix3d.h"
#include "wwmath.h"
#include "..\shared\land.h"
#include "..\shared\heightfield.h"
#include "..\shared\g_assert.h"
#include "hermitespline.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
struct LandClassAccessor : public LandClass {
	HeightMapClass *Get_Field() const { return Field; }
};
inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3((float)(tm[0][0]*v.X + tm[0][1]*v.Y + tm[0][2]*v.Z), (float)(tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z), (float)(tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z)); } // NAME 1 neutral [tm 2, v 2]: 794D5E..E8A inline rotation, matching dock helper
#include "..\main\unknown_4441e0.h"
static int Unknown_B9E3B0 = -1;					// NAME 1: neutral (D10): 0x794A90's section id

// @0x7946D0
PLandCameraControllerClass::PLandCameraControllerClass(SpaceClientClass *client) :
	CameraControllerClass(client),
	Unknown0C(NULL),
	Unknown10(0),
	Unknown14(0)
{
	Unknown0C = new WarpCameraModuleClass(Client);
}

// @0x7947C0
PLandCameraControllerClass::~PLandCameraControllerClass()
{
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = NULL;
	}
}

// @0x794840
void PLandCameraControllerClass::Start()
{
	Unknown_794A90();
	Unknown10 = Client->CurrentTime;
	Unknown14 = Client->Next_Local_ID();
	EffectClass *effect = Create_Effect(0x16A, Unknown14, 4000, Unknown10, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);	// NAME 2 builder



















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

// @0x794970
void PLandCameraControllerClass::Unknown_08(Vector3 *pos, Quaternion *rot, int *mode, int *target)
{
	Unknown0C->Update_Camera(pos, rot);
	if (Client->CurrentTime - Unknown10 > 4000) {
		Client->CameraManager->Set_Bit(0x0E);
		*mode = 2;
		return;
	}
	*mode = 2;
}

// @0x7949F0
void PLandCameraControllerClass::Stop()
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
		effect->End_Now();
	}
}
// (0x794A90 stores the module's flag and target id through WarpCameraModuleClass's inline setters: stored plainly the tail's scratch registers rotate, edx / eax / ecx / edx against the client's eax / edx / ecx / eax at 0x79508B)
// @0x794A90
// 0x794A90 (exact: the rotation's rows carry (float) casts as EA's Matrix3D code writes them; each cast is one more instruction before VC6's scheduler, which hoists the X copy into tangent1 to the client's place, 0x794E8E)
void PLandCameraControllerClass::Unknown_794A90()
{
	ClientObjectClass *ship = Client->Get_Avatar();
	FAIL_IF(!ship) return;

	LandClass *land = Client->MainView->Land;
	FAIL_IF(!land) return;

	HeightMapClass *hm = ((LandClassAccessor *)land)->Get_Field();
	FAIL_IF(!hm) return;

	INIClass ini;
	ini.Load("landingpattern.ini");
	char section[16];
	sprintf(section, "%d", Unknown_B9E3B0);
	if (!ini.Find_Section(section)) {
		sprintf(section, "Default");
	}
	Vector3 start_pos(0.0f, 0.0f, 0.0f); Vector3 tangent0(0.0f, 0.0f, 0.0f);
	Vector3 configured_up(0.0f, 0.0f, 0.0f); // NAME 3 agree qwen+sonnet: 794CB9..D00 stores; 7950EE/FC copy into constructor start_up
	Vector3 end_pos(0.0f, 0.0f, 0.0f); // NAME 3 agree qwen+sonnet: 794D5A..94 saved endpoint translation
	Vector3 tangent1(0.0f, 0.0f, 0.0f);
	Vector3 up_dir(0.0f, 0.0f, 1.0f);
	start_pos.X = ini.Get_Float(section, "SX", -1000.0f); start_pos.Y = ini.Get_Float(section, "SY", -1000.0f);
	start_pos.Z = ini.Get_Float(section, "SZ", 5000.0f); configured_up.X = ini.Get_Float(section, "UX", 0.0f);
	configured_up.Y = ini.Get_Float(section, "UY", 0.0f); configured_up.Z = ini.Get_Float(section, "UZ", 1.0f);
	float speed_fwd = ini.Get_Float(section, "SpeedForward", 100.0f); float speed_down = ini.Get_Float(section, "SpeedDown", 100.0f);
	Matrix3D ship_tm = ship->Unknown_28(false);
	end_pos = ship_tm.Get_Translation();
	ship_tm.Set_Translation(Vector3(0.0f, 0.0f, 0.0f));
	start_pos = end_pos + Unknown_Rotate(ship_tm, start_pos);
	tangent1.X = speed_fwd;
	Vector3 rotated = Unknown_Rotate(ship_tm, tangent1); tangent1 = rotated; // NAME 3 agree qwen+sonnet: 794E3A..E92 rotation-return object copied to raw tangent
	Vector3 normalized = rotated; normalized.Normalize(); // NAME 3 agree qwen+sonnet: 794E96..EF7 result before down product
	tangent0 = normalized * speed_fwd + Vector3(0.0f, 0.0f, -1.0f) * speed_down;
	up_dir = ship_tm * up_dir;
	Vector3 cam_pos = end_pos;
	static const float ScatterRange = 500.0f;	cam_pos.X += (The_Camera_Random.Get_Float() - 0.5f) * ScatterRange; cam_pos.Y += (The_Camera_Random.Get_Float() - 0.5f) * ScatterRange;	// 0xB04E8C (the object's own, read at 0x795007 / 0x795025 / 0x79503E): the camera's random scatter  // NAME 2 builder
	cam_pos.Z += (The_Camera_Random.Get_Float() - 0.5f) * ScatterRange;

	float h = hm->Get_Height(cam_pos);
	if (cam_pos.Z < h + 100.0f) {
		cam_pos.Z = h + 100.0f;
	}

	{ WarpCameraModuleClass *module = Unknown0C; module->Position.X = cam_pos.X; module->Position.Y = cam_pos.Y; module->Position.Z = cam_pos.Z; }
	Unknown0C->Set_World_Up(true);
	Unknown0C->Set_Target_ID(Client->AvatarID);
	Unknown0C->Start();

	ClientSideHermitePositionalStateClass *state = new ClientSideHermitePositionalStateClass(Client->CurrentTime, Client->CurrentTime + 4000, configured_up, up_dir, ship->PositionalState);	// NAME 2 builder: the landing's state
	HermiteSpline3DClass *spline = state->Get_Spline();	// NAME 2 builder: its spline
	spline->Add_Key(start_pos, 0.0f); spline->Set_Tangents(0, tangent0, tangent0);
	spline->Add_Key(end_pos, 1.0f);
	spline->Set_Tangents(1, tangent1, tangent1);
	ship->PositionalState = state;
}

/*
** Reconstruction notes (CC1, 2026-11-07)
**
** The object 0x7946C0-0x79539F: after the state-1 controller's <string> initialiser 0x7946A0, ending with its own at 0x795380. Its own __FILE__
** 0xB9E3B8 (e:\build\beta\G\app\Client\camctrl_pland.cpp, FAIL_IFs l.71 / 100 / 119 / 122 / 125, G_ASSERT l.77): the
** same shape as camctrl_land.cpp with 0x79C8E0's module and request 14. 0x794A90 places the module, moves the ship along a spline;
** its module's flag and target id go through the module's inline setters Set_World_Up /
** Set_Target_ID (file-static stand-ins until AUd, FX4, 2026-12-01).
*/
