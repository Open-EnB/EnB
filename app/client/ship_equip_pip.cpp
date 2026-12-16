// Earth & Beyond client (reconstruction): app\client\ship_equip_pip.cpp, the ship's PIP on the PDA's equipment window (the
// client's __FILE__ 'e:\build\beta\G\app\Client\ship_equip_pip.cpp', 0x541D60-0x543550). Notes at the end.
#include "ship_equip_pip.h"
#include "camera.h"
#include "light.h"
#include "scene.h"
#include "quat.h"
#include "ww3d.h"
#include "wwmath.h"
#include "camera_manager.h"
#include "..\shared\ro_proxy.h"
#include "..\shared\g_assert.h"





























































// 0x541DE0
ShipEquipPipClass::ShipEquipPipClass(SpaceClientClass *client) :
	PIPSceneClass(client),
	LastMouse(0, 0),
	Distance(0),
	Unknown48(0),
	EaseTime(0),
	EaseStart(true),
	EaseEnd(true)
{
	Proxy = Create_NEW(new ProxyRenderObjClass(false));
	Proxy->Add(Scene.Peek());
	Light = Create_NEW(new LightClass(LightClass::POINT));
	Light->Set_Intensity(4.0f);
	Light->Set_Force_Visible(1);
	Light->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
	Light->Set_Ambient(Vector3(0, 0, 0));
	Light->Set_Specular(Vector3(0, 0, 0));
	Light->Set_Diffuse(Vector3(0.8f, 0.8f, 0.8f));
	Light->Set_Transform(Matrix3D::Identity);
	Light->Add(Scene.Peek());
	SimpleSceneClass *scene = Scene.Peek();
	FAIL_IF(!scene) return;
	Vector3 ambient(0.2f, 0.2f, 0.2f);
	scene->Set_Ambient_Light(ambient);
}

// 0x542180 (deleting 0x542150)
ShipEquipPipClass::~ShipEquipPipClass()
{
	Light->Remove();
	Proxy->Remove();
}














































// (the target and the unit are one SphereClass built from a named centre: the client keeps the radius at [ebp-0x40] behind the centre and stores it in branch 1 without reading it; attempts.py show 0x542250)
// 0x542250
void ShipEquipPipClass::Unknown_542250(const RefCountPtr<RenderObjClass> &robj)
{
	if (Proxy->Proxied != robj.Peek()) {
		Proxy->Set_Proxied_Object(robj.Peek());
		Proxy->Set_Transform(Matrix3D::Identity);
		if (robj) {
			Vector3 center(0, 0, 0);
			SphereClass sphere(center, CameraManagerClass::Unknown_79B6B0());
			Unknown48 = sphere.Radius;
			Vector3 pos; pos.Y = sphere.Radius * 1.1; pos.X = sphere.Radius * 1.1; pos.Z = sphere.Radius * 1.1;
			Proxy->Set_Position(Vector3(0, 0, 0));
			Matrix3D tm(true);
			tm.Look_At(pos, sphere.Center, 0);
			Set_Camera_Transform(tm);
			pos -= sphere.Center; Distance = pos.Length();
		}
	} else if (robj) {
		Vector3 center(0, 0, 0);
		SphereClass sphere;
		sphere.Radius = CameraManagerClass::Unknown_79B6B0(); sphere.Center = center;
		if (sphere.Radius != Unknown48) {
			CameraClass *camera = Camera.Peek();
			FAIL_IF(!camera) return;
			EaseStart = camera->Get_Transform();
			Matrix3D &end = EaseEnd; end = EaseStart;
			end.Translate_Z(sphere.Radius - Unknown48);
			Vector3 pos(end.Get_X_Translation(), end.Get_Y_Translation(), end.Get_Z_Translation());
			end.Look_At(pos, sphere.Center, 0);
			EaseTime = 1.0f;
			Unknown48 = sphere.Radius;
		}
		if (EaseTime > 0.0f) {
			EaseTime -= WW3D::Get_Frame_Time() * 0.001f;
			EaseTime = WWMath::Clamp(EaseTime, 0.0f, 1.0f);
			Matrix3D tm = Lerp(EaseStart, EaseEnd, 1.0f - EaseTime);
			Set_Camera_Transform(tm);

			Distance = (tm.Get_Translation() - sphere.Center).Length();

			if (EaseTime == 0.0f) {
				Zoom_Camera(0);
			}
		}
	}
}





















// (W3DView's trackball rotation, GraphicView.cpp: to_object = inverse * sphere centre, Translate(to_object), the rotation, Translate(-to_object); any four named scalars order the lighting sums: attempts.py show 0x542A10)
// 0x542A10
void ShipEquipPipClass::Rotate_Ship(const Vector2 &point, bool on)
{
	float time = EaseTime;
	if (time <= 0.0f) {
		Vector2 mouse;
		Unknown_543200(&mouse, point);
		Vector2 last = LastMouse;
		LastMouse = mouse;
		bool down = on;
		if (!down) {
			CameraClass *camera = Camera.Peek();
			FAIL_IF(!camera) return;
			Matrix3D tm = camera->Get_Transform();
			float scale = 0.8f;
			Quaternion rot = Trackball(last.X, last.Y, mouse.X, mouse.Y, scale);
			Matrix3D inv;
			tm.Get_Orthogonal_Inverse(inv);
			float radius = CameraManagerClass::Unknown_79B6B0();
			Vector3 center(0, 0, 0);
			SphereClass sphere;
			sphere.Radius = radius;
			sphere.Center = center;
			Vector3 to_object = inv * sphere.Center;
			tm.Translate(to_object);
			Matrix3D::Multiply(tm, Build_Matrix3D(rot), &tm);
			tm.Translate(-to_object);
			Set_Camera_Transform(tm);
		}
	}
}

























// 0x542EE0 (out of line in all three callers, 0x542250's included)
void ShipEquipPipClass::Zoom_Camera(float zoom)
{
	CameraClass *camera = Camera.Peek();
	FAIL_IF(!camera) return;
	Matrix3D transform = camera->Get_Transform();	// NAME 2 builder: local copy of the camera transform
	Matrix3D &tm = transform;	// NAME 2 builder: transform translated along its Z axis
	float unit = CameraManagerClass::Unknown_79B6B0();	// NAME 2 builder: zoom scale and reference distance
	float &current_distance = Distance;	// NAME 2 builder: camera distance before the zoom
	float max_distance = unit * 2.0f;	// NAME 2 builder: upper zoom limit
	float min_distance = unit * 0.5f;	// NAME 2 builder: lower zoom limit
	float distance = unit * zoom + current_distance;	// NAME 2 builder: requested camera distance
	if (distance < min_distance) {
		distance = min_distance;
	} else if (distance > max_distance) {
		distance = max_distance;
	}
	tm.Translate_Z(distance - current_distance);
	current_distance = distance;
	Set_Camera_Transform(tm);
}
















// 0x543200
void ShipEquipPipClass::Unknown_543200(Vector2 *dest_mouse, Vector2 point)
{
	FAIL_IF(!dest_mouse) return;
	dest_mouse->X = point.X * 2 - 1.0f;
	dest_mouse->Y = (1.0f - point.Y) * 2 - 1.0f;
}














// 0x543270 (no callers: the functions above inline it)
void ShipEquipPipClass::Set_Camera_Transform(const Matrix3D &tm)
{
	CameraClass *camera = Camera.Peek();
	FAIL_IF(!camera) return;
	camera->Set_Transform(tm);
	Matrix3D light_tm = tm;
	light_tm.Pre_Rotate_X(DEG_TO_RADF(30));
	light_tm.Pre_Rotate_Y(DEG_TO_RADF(30));
	Light->Set_Transform(light_tm);
}


/*
**	Reconstruction notes (O18, 2026-11-13)
**
**	The object: the previous object ends with its guarded <string> static 0x541D30; this one holds the deleting
**	destructors of two MemberCallback copies (0x541D60, 0x541D90) and the this-adjusting thunks 0x541DC0 / 0x541DD0
**	(InterfaceMemberClass's deleting destructor), then the class from the constructor 0x541DE0 to Set_Camera_Transform 0x543270,
**	RefCountPtr<ProxyRenderObjClass>'s Create_NEW 0x543520 and its Clear 0x543550 (also in the unwinds of 0xAD34A0); the next
**	object opens with permstr.h's PermStringInit static 0x543580. No <string> static: this file includes none.
**	Zoom_Camera is out of line in its three callers (0x542250 here, gd_ship_equip_pip.cpp's two). The upper distance
**	limit is stored before the lower one. Set_Camera_Transform has no callers: 0x542250 (twice), 0x542A10 and
**	0x542EE0 inline it. Unknown_543200 takes the point by value (the client copies it onto the stack).
**	0x542250 is exact (FB6, 2026-11-26): its target and unit are one SphereClass (the radius at [ebp-0x40] behind the
**	centre, stored in branch 1 and never read: the store of an address-taken aggregate's member) built from a named
**	centre, the first position stored Y, X, Z. 0x542A10 is exact (FB6): W3DView's to_object = inverse * centre.
**	0x542EE0 is exact: an owned matrix accessed through a mutable reference restores the lighting operand
**	order; a reference to Distance preserves the client's Camera load after the translation and distance store.
*/
