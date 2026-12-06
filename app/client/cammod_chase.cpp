// Earth & Beyond client (reconstruction): app\client\cammod_chase.cpp (notes at the end)
#include "cammod_chase.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// 0x79BB80
ChaseCameraModuleClass::ChaseCameraModuleClass(SpaceClientClass *client) :
	CameraModuleClass(client),
	Heading(0.0f),
	Distance(1.0f),
	Tilt(0.0f),
	Unknown14(true),
	ElevationOffset(0.0f),
	ObjectID(-1),
	Unknown34(false)
{
	Unknown24.Set(0.0f, 0.0f, 0.001f);
}




// 0x79BCE0
void ChaseCameraModuleClass::Start()
{
	Unknown34 = true;
	ClientObjectClass *obj = Client->Find_Object(ObjectID);
	FAIL_IF(!obj) {return;}
	if (HideObject) {
		obj->Unknown_6F3BF0(true);
	}
	CameraModuleClass::Start();
}



// 0x79BD50
void ChaseCameraModuleClass::Update_Camera(Vector3 *des_pos, Quaternion *des_quat)
{
	ClientObjectClass *obj = Client->Find_Object(ObjectID);
	FAIL_IF(!obj) {return;}
	Unknown_79BFC0(obj, des_quat, des_pos);
}

// 0x79BDC0
void ChaseCameraModuleClass::Stop()
{
	Unknown34 = false;
	if (HideObject) {
		ClientObjectClass *obj = Client->Find_Object(ObjectID);
		if (obj) {
			obj->Unknown_6F3BF0(false);
		}
	}
	CameraModuleClass::Stop();
}

// 0x79BE00
void ChaseCameraModuleClass::Set_Heading(float heading)
{
	if (Heading != heading) {
		Heading = heading;
	}
}

// 0x79BE30
void ChaseCameraModuleClass::Set_Distance(float distance)
{
	if (Distance != distance) {
		Distance = distance;
	}
}

// 0x79BE60
void ChaseCameraModuleClass::Set_Tilt(float tilt)
{
	if (Tilt != tilt) {
		Tilt = tilt;
	}
}

// 0x79BE90
void ChaseCameraModuleClass::Unknown_79BE90(bool arg)
{
	if (Unknown14 != arg) {
		Unknown14 = arg;
	}
}

// 0x79BEC0
void ChaseCameraModuleClass::Set_Elevation_Offset(float offset)
{
	if (ElevationOffset != offset) {
		ElevationOffset = offset;
	}
}

// 0x79BEF0
void ChaseCameraModuleClass::Unknown_79BEF0(bool hidden)
{
	if (HideObject != hidden) {
		HideObject = hidden;
		if (Unknown34) {
			ClientObjectClass *obj = Client->Find_Object(ObjectID);
			if (obj) {
				obj->Unknown_6F3BF0(HideObject);
			}
		}
	}
}

// 0x79BF40
void ChaseCameraModuleClass::Set_Target_ID(int id)
{
	if (ObjectID != id) {
		if (HideObject && Unknown34) {
			ClientObjectClass *obj = Client->Find_Object(ObjectID);
			if (obj) {
				obj->Unknown_6F3BF0(false);
			}
		}
		ObjectID = id;
		if (HideObject && Unknown34) {
			ClientObjectClass *obj = Client->Find_Object(id);
			if (obj) {
				obj->Unknown_6F3BF0(true);
			}
		}
	}
}





#include "camera_manager.h"
#include "ww3d.h"
#include "wwmath.h"
#include "quat.h"
#include "vector2.h"


// 0x79BFC0
void ChaseCameraModuleClass::Unknown_79BFC0(ClientObjectClass *obj, Quaternion *des_quat, Vector3 *des_pos)
{
	FAIL_IF(!des_quat) {return;}
	FAIL_IF(!des_pos) {return;}
	FAIL_IF(!obj) {return;}
	Matrix3D tm = obj->Unknown_28(false);
	float target = obj->Unknown_6F3ED0() * 0.25f;
	Unknown24.Set_Desired(target);
	float value = Unknown24.Get_Value((float)WW3D::Get_Frame_Time());
	tm.Rotate_X(Unknown24.Get_Current());
	if (!Unknown14) {
		Vector3 dir(tm[0][0], tm[1][0], 0.0f);
		dir.Normalize();
		Vector3 y(-dir.Y, dir.X, 0.0f); Vector3 pos = tm.Get_Translation();	// NAME 2 builder [y 2, pos 2]: the flattened frame's Y axis (Matrix3D::Set's y) and the translation kept
		tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);
	}
	tm.Rotate_Y(-1.5707963705062866f);
	tm.Rotate_Z(-1.5707963705062866f);
	tm.Rotate_Y(Heading);
	tm.Rotate_X(-Tilt);
	tm.Translate_Z(CameraManagerClass::Unknown_79B6B0() * Distance);
	tm.Rotate_X(ElevationOffset);
	*des_pos = tm.Get_Translation();
	*des_quat = Build_Quaternion(tm);
	des_quat->Normalize();
}

/*
** Reconstruction notes (CM1, 2026-11-07)
**
** The object: cammod_chase.cpp's __FILE__ 0xB9E658 (FAIL_IFs on lines 30 / 43 / 148-150). It starts at the constructor
** 0x79BB80, after cammod.cpp's <string> initialiser 0x79BB50, and ends with its own at 0x79C470. The base's
** destructor 0x79BC40 and deleting destructor 0x79BC60 (table 0xB054F8) are emitted here, before ours 0x79BC90 /
** 0x79BCC0. 0x79BFC0 (the chase placement, lines 148-150; WE3): the object's transform turned about X by the
** steered angle (Matrix3D::Rotate_X(float) and Rotate_Y(float) inlined in the client: sin before cos, one load of the
** angle), flattened onto XY when +0x14 is clear (a Vector3 with Z 0: its Normalize takes Length2 twice, Z stays on the FPU
** stack and goes into the matrix's [2][0]; with it the client's inlining follows: Rotate_Z out of line, Translate_Z inline; P2), then Rotate_Y(-pi/2), Rotate_Z(-pi/2), heading, tilt, the distance
** along Z and the elevation; CM1's draft read the first turn as Rotate_Z.
** B15 (2026-11-26): the accel's value is a named float local, unused (the client discards Get_Value's result with
** fstp st(0)); its one extra definition orders the first Rotate_X's row 0 sum as the client's (s*tmp2 + c*tmp1, a
** commutative add: same value). A dead int sweep found the threshold: exactly one more definition, 2..8 give the old order.
** N16 (2026-12-05, exact): the flattened Y axis is a Vector3 y(-dir.Y, dir.X, 0) defined before the translation copy
** (lever: x87 order follows the order of definition): the client negates dir.Y first and holds it on the x87 while
** the translation goes through memory. Only y.X is read (y.Y as y would keep a frame home: +0xC); y after pos: 9.
*/
