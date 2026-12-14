// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\eff_robj.cpp (the client's __FILE__)
**
**	The effects that play a render object (client 0x6EEEA0-0x6F0200): see eff_robj.h. Notes at the end.
*/
#include "eff_robj.h"
#include "client.h"
#include "co.h"
#include "rendobj.h"
#include "scene.h"
#include "camera.h"
#include "mapper.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"



















// 0x6EEEA0
RObjEffectClass::RObjEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj) :
	UnaryEffectClass(client, id, start_time, duration, cycle_time)
{
	RObj = robj; FAIL_IF(!RObj) return;
	RObj->Add_Ref();
	RObj->Set_Transform(Matrix3D(1));
	Set_Flag(0x80, true);
	SourceTransform.Get_Translation();	// dead read (D130; not the client's): it spends VC6's inline budget, so 0x6EF4C0 calls this constructor as the client does	// device (D302): dead-read, holds 0x6EF4C0
}

// 0x6EF040
RObjEffectClass::~RObjEffectClass()
{
	REF_PTR_RELEASE(RObj);
}

// 0x6EF120
Vector3 RObjEffectClass::Get_Closest_Position(const Vector3 &)
{
	return(SourceTransform.Get_Translation());
}

// 0x6EF160
void RObjEffectClass::Set_Source_Object_ID(int game_id)
{
	if (Is_Flag_Set(9) && SourceObject) {
		RObj->Scale(1.0f / SourceObject->Get_Radius());
	}
	UnaryEffectClass::Set_Source_Object_ID(game_id);
	if (Is_Flag_Set(9) && SourceObject) {
		RObj->Scale(SourceObject->Get_Radius());
	}
}

// 0x6EF200
void RObjEffectClass::Unknown_18()
{
	UnaryEffectClass::Unknown_18();
	if (Is_Flag_Set(12)) {
		Reset_All_Texture_Mappers(RObj, false);
	}
	RObj->Add(Scene);
}










// 0x6EF250
void RObjEffectClass::Unknown_1C()
{
	UnaryEffectClass::Unknown_1C();
	FAIL_IF(!Camera) return;
	if (Is_Flag_Set(10) && SourceObject) {
		Vector3 dir = Camera->Get_Position();
		Vector3 pos = SourceTransform.Get_Translation();
		dir = dir - pos;
		dir.Normalize();
		pos += dir * SourceObject->Get_Radius();
		SourceTransform.Set_Translation(pos);
	}
	if (Is_Flag_Set(11)) {
		const Matrix3D &tm = Camera->Get_Transform();
		SourceTransform[0][0] = tm[0][2];
		SourceTransform[1][0] = tm[1][2];
		SourceTransform[2][0] = tm[2][2];
		SourceTransform[0][1] = tm[0][0];
		SourceTransform[1][1] = tm[1][0];
		SourceTransform[2][1] = tm[2][0];
		SourceTransform[0][2] = tm[0][1];
		SourceTransform[1][2] = tm[1][1];
		SourceTransform[2][2] = tm[2][1];
	}
	RObj->Set_Transform(SourceTransform);
}

// 0x6EF4A0
void RObjEffectClass::Unknown_20()
{
	RObj->Remove();
}

// 0x6EF4C0
Unknown6EF4C0EffectClass::Unknown6EF4C0EffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj, const Vector2 &offset, const Vector3 &radius_offset) :
	RObjEffectClass(client, id, start_time, duration, cycle_time, robj),
	ScreenOffset(offset),
	RadiusOffset(radius_offset)
{
	Set_Flag(0x200, false);
	Set_Flag(0x400, false);
	Set_Flag(0x800, false);
}

// 0x6EF660
void Unknown6EF4C0EffectClass::Unknown_18()
{
	RObjEffectClass::Unknown_18();
	if (SourceObject) {
		SourceTransform.Adjust_Translation(RadiusOffset * SourceObject->Get_Radius());
	}
	RObj->Add(Scene);
}













// 0x6EF740
void Unknown6EF4C0EffectClass::Unknown_1C()
{
	RObjEffectClass::Unknown_1C();
	FAIL_IF(!Camera) return;
	if (SourceObject && Is_Flag_Set(7)) {
		SourceTransform.Adjust_Translation(RadiusOffset * SourceObject->Get_Radius());
	}
	Vector3 screen;
	if (Camera->Project(screen, SourceTransform.Get_Translation()) == CameraClass::INSIDE_FRUSTUM) {
		Vector3 pos;
		pos.X = screen.X + ScreenOffset.X;
		pos.Y = screen.Y + ScreenOffset.Y;
		pos.Z = 0;
		RObj->Set_Transform(Matrix3D(1));
		RObj->Set_Position(pos);
		RObj->Set_Hidden(false);
	} else {
		RObj->Set_Hidden(true);
	}
}

// 0x6EF910
RenderObjEffectClass::RenderObjEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj) :
	BinaryEffectClass(client, id, start_time, duration, cycle_time),
	RObj(robj)
{
	RObj->Add_Ref();
	RObj->Set_Transform(Matrix3D(1));
}


















// 0x6EFA70
RenderObjEffectClass::~RenderObjEffectClass()
{
	G_ASSERT(RObj->Get_Scene() == NULL);
	REF_PTR_RELEASE(RObj);
}

// 0x6EFBB0
void RenderObjEffectClass::Unknown_18()
{
	BinaryEffectClass::Unknown_18();
	if (Is_Flag_Set(15)) {
		Reset_All_Texture_Mappers(RObj, false);
	}
	RObj->Add(Scene);
}

// 0x6EFC00
void RenderObjEffectClass::Unknown_20()
{
	RObj->Remove();
}

// 0x6EFC20
void RenderObjEffectClass::Unknown_3C(UnaryEffectClass *unary, int next)
{
	if (next == 1 && Is_Flag_Set(14)) {
		unary->Set_Transform(RObj->Get_Transform());
	} else {
		BinaryEffectClass::Unknown_3C(unary, next);
	}
}

// 0x6EFC70
RObjLookAtEffectClass::RObjLookAtEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj) :
	RenderObjEffectClass(client, id, start_time, duration, cycle_time, robj)
{
	Set_Flag(0x80, true);
	Set_Flag(0x100, true);
}

// 0x6EFF20
Vector3 RObjLookAtEffectClass::Get_Closest_Position(const Vector3 &)
{
	if (Is_Flag_Set(17)) {
		return(SourcePosition);
	}
	return(TargetPosition);
}

// 0x6EFF90
void RObjLookAtEffectClass::Set_Source_Object_ID(int game_id)
{
	if (Is_Flag_Set(16) && Is_Flag_Set(17) && SourceObject) {
		RObj->Scale(1.0f / SourceObject->Get_Radius());
	}
	BinaryEffectClass::Set_Source_Object_ID(game_id);
	if (Is_Flag_Set(16) && Is_Flag_Set(17) && SourceObject) {
		RObj->Scale(SourceObject->Get_Radius());
	}
}

// 0x6F0060
void RObjLookAtEffectClass::Set_Target_Object_ID(int game_id)
{
	if (Is_Flag_Set(16) && !Is_Flag_Set(17) && TargetObject) {
		RObj->Scale(1.0f / TargetObject->Get_Radius());
	}
	BinaryEffectClass::Set_Target_Object_ID(game_id);
	if (Is_Flag_Set(16) && !Is_Flag_Set(17) && TargetObject) {
		RObj->Scale(TargetObject->Get_Radius());
	}
}

// 0x6F0130
void RObjLookAtEffectClass::Unknown_1C()
{
	BinaryEffectClass::Unknown_1C();
	Matrix3D tm;
	if (Is_Flag_Set(17)) {
		tm.Obj_Look_At(SourcePosition, TargetPosition, 0);
	} else if (Is_Flag_Set(18) && TargetObject) {
		tm.Obj_Look_At(TargetObject->Unknown_24(), TargetPosition, 0);
	} else {
		tm.Obj_Look_At(TargetPosition, SourcePosition, 0);
	}
	RObj->Set_Transform(tm);
}

/*
**	Reconstruction notes (L2, 2026-11-10)
**
**	The window: the guarded <string> static 0x6EEE70 ends eff_pass.cpp's object (the three functions before
**	it, 0x6EEDF0 / 0x6EEE20 / 0x6EEE40, a reference pointer's out-of-line members, are called only from
**	eff_pass.cpp's constructor 0x6ED6C0 and its unwind code), so this file's first function is the
**	constructor 0x6EEEA0, whose FAIL_IF carries line 40. Its own guarded <string> static is 0x6F01D0, right
**	after RObjLookAtEffectClass's slot +0x1C (0x6F0130, 127 bytes: the matcher's 192 include the static).
**	The render-state effect 0x6F0200-0x6F0550 is the next object (its static 0x6F0550), a file between
**	eff_robj.cpp and eff_seek.cpp with no assert: not this file's.
**	RObj is a plain pointer: the constructors add the reference without a null test (the unary one after
**	its FAIL_IF, which tests the member it has just stored: the store is in the body, on the FAIL_IF's line)
**	and the destructors release it in their bodies (REF_PTR_RELEASE). The implicit destructors 0x6EF580
**	and 0x6EFDE0 repeat the bases' bodies (line 208 twice). The screen effect's constructor calls
**	RObjEffectClass's where RObjLookAtEffectClass's inlines its base's: the unary constructor is one
**	budget unit short of the client's source (the dead read), which is not found.
*/
