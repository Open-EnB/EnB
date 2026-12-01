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
inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3(tm[0][0]*v.X + tm[0][1]*v.Y + tm[0][2]*v.Z, tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z, tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z); } // NAME 1: 794D5E..E8A inline rotation, matching dock helper
#include "..\main\unknown_4441e0.h"
static int Unknown_B9E3B0 = 0;					// NAME 1: neutral (D10): 0x794A90's section id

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
	EffectClass *effect = Unknown_6E9490(0x16A, Unknown14, 4000, Unknown10, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);



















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
		Client->CameraManager->Unknown_79B2B0(0x0E);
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
	if (state && state->Unknown_2C()) {
		ship->PositionalState = state->Unknown_28();
		delete state;
	}
	EffectClass *effect = Client->Get_Effect(Unknown14);
	if (effect) {
		effect->Unknown_6E6E30();
	}
}
static inline void Unknown_Set_Unknown14(WarpCameraModuleClass *module, bool value) { module->Unknown14 = value; } static inline void Unknown_Set_Target_ID(WarpCameraModuleClass *module, int id) { module->TargetID = id; }	// (0x794A90 stores the module's flag and target id through inline setters, stand-ins for the module's own: stored plainly the tail's scratch registers rotate, edx / eax / ecx / edx against the client's eax / edx / ecx / eax at 0x79508B)  // NAME 1 neutral [Unknown_Set_Unknown14, Unknown_Set_Target_ID, module 2, value 2, module 2, id 2]: stand-ins for inline setters of WarpCameraModuleClass, no client address
// @0x794A90
// NOT EXACT: order-only: one moved copy (rotated.Z reaches tangent1 two rows late, 0x794E8E); every call, literal, register and member offset is the client's; functional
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
	cam_pos.X += (The_Camera_Random.Get_Float() - 0.5f) * 500.0f; cam_pos.Y += (The_Camera_Random.Get_Float() - 0.5f) * 500.0f;
	cam_pos.Z += (The_Camera_Random.Get_Float() - 0.5f) * 500.0f;

	float h = hm->Get_Height(cam_pos);
	if (cam_pos.Z < h + 100.0f) {
		cam_pos.Z = h + 100.0f;
	}

	{ WarpCameraModuleClass *module = Unknown0C; module->Position.X = cam_pos.X; module->Position.Y = cam_pos.Y; module->Position.Z = cam_pos.Z; }
	Unknown_Set_Unknown14(Unknown0C, true);
	Unknown_Set_Target_ID(Unknown0C, Client->AvatarID);
	Unknown0C->Start();

	SplinePositionalStateClass *state = new SplinePositionalStateClass(Client->CurrentTime, Client->CurrentTime + 4000, configured_up, up_dir, ship->PositionalState);
	HermiteSpline3DClass *spline = state->Unknown_30();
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
** its module's flag and target id go through the file-static inline setters Unknown_Set_Unknown14 /
** Unknown_Set_Target_ID (stand-ins for inline setters of the module's, no client address; FX4, 2026-12-01).
*/
