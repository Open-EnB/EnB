// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\eff_seek.cpp (the client's __FILE__)
**
**	The effects whose render object seeks the target (client 0x6F0580-0x6F1F08): see eff_seek.h. Notes at the end.
*/
#include "eff_seek.h"
#include "client.h"
#include "rendobj.h"
#include "random.h"
#include "wwmath.h"
#include <math.h>
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "unknown_82ecb0.h"
#include <hash_map.h>	// its __stl_prime_list copy, the client's 0xB0030C before this object's vtables (which hash_map header: interim)

















// 0x6F0580
Unknown6F0580EffectClass::Unknown6F0580EffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj) :
	RenderObjEffectClass(client, id, start_time, (duration == INFINITE_DURATION || duration == 0) ? 1 : duration, cycle_time, robj)
{
	G_ASSERT(duration != INFINITE_DURATION);
	G_ASSERT(duration != 0.0f);
	Set_Flag(0x80, false);
	Set_Flag(0x100, true);
}

// 0x6F06E0
Vector3 Unknown6F0580EffectClass::Get_Closest_Position(const Vector3 &)
{
	return(RObj->Get_Position());
}



// 0x6F0710
void Unknown6F0580EffectClass::Set_Duration(unsigned duration)	// NAME 2 builder [duration 2]; was Unknown_0C
{
	FAIL_IF(duration == INFINITE_DURATION || duration == 0) {
		duration = 1;
	}
	RenderObjEffectClass::Set_Duration(duration);
}

// 0x6F0760
void Unknown6F0580EffectClass::On_Start()	// NAME 2 builder; was Unknown_18
{
	RenderObjEffectClass::On_Start();
	Matrix3D tm = Unknown_82ECB0(TargetPosition - SourcePosition, SourcePosition);
	RObj->Set_Transform(tm);
}

// 0x6F07F0
StraightSeekEffectClass::StraightSeekEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj) :
	Unknown6F0580EffectClass(client, id, start_time, duration, cycle_time, robj)
{
	InvDuration = 1.0f / Duration;
}

// 0x6F0980
void StraightSeekEffectClass::Set_Duration(unsigned duration)	// NAME 2 builder [duration 2]; was Unknown_0C
{
	Unknown6F0580EffectClass::Set_Duration(duration);
	InvDuration = 1.0f / Duration;
}

// 0x6F0A00
void StraightSeekEffectClass::On_Update()	// NAME 2 builder; was Unknown_1C
{
	Unknown6F0580EffectClass::On_Update();
	float t = (float)(Client->CurrentTime - StartTime) * InvDuration;
	Vector3 direction = TargetPosition - SourcePosition;
	Matrix3D tm = Unknown_82ECB0(direction, SourcePosition + direction * t);
	RObj->Set_Transform(tm);
}

// 0x6F0B10
SpiralSeekEffectClass::SpiralSeekEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj, float radius, float spin_rate) :
	Unknown6F0580EffectClass(client, id, start_time, duration, cycle_time, robj),
	InvDuration(1.0f / Duration),
	Radius(radius),
	SpinRate(spin_rate)
{
}

// 0x6F0CC0
void SpiralSeekEffectClass::Set_Duration(unsigned duration)	// NAME 2 builder [duration 2]; was Unknown_0C
{
	Unknown6F0580EffectClass::Set_Duration(duration);
	InvDuration = 1.0f / Duration;
}


// 0x6F0D40
void SpiralSeekEffectClass::On_Update()	// NAME 2 builder; was Unknown_1C
{
	Unknown6F0580EffectClass::On_Update();
	float t = (float)(Client->CurrentTime - StartTime) * InvDuration;
	float spin = (float)(Duration * SpinRate);	// NAME 2 builder [spin]: total angle over the effect's duration
	float s = (float)sin(spin * t);
	float c = (float)cos(spin * t);
	float radius = (t - t * t) * Radius * 4.0f;
	float radius_rate = (1.0f - (t + t)) * Radius * 4.0f;
	Vector3 point;
	Vector3 rate;
	point[1] = radius * s;
	point[2] = radius * c;
	rate[1] = radius_rate * s + radius * c * spin;
	rate[2] = radius_rate * c - radius * s * spin;
	Vector3 direction = TargetPosition - SourcePosition;
	float length = direction.Length();	// NAME 2 builder [length]: the source-to-target distance
	point[0] = length * t;
	float axial_rate = length;	// NAME 2 builder [axial_rate]; was l: derivative of point.X with respect to t
	rate[0] = axial_rate;
	Matrix3D tm = Unknown_82ECB0(direction, SourcePosition);
	Vector3 position;	// NAME 3 agree qwen+sonnet
	Matrix3D::Transform_Vector(tm, point, &position);
	Vector3 facing;
	Matrix3D::Rotate_Vector(tm, rate, &facing);
	RObj->Set_Transform(Unknown_82ECB0(facing, position));
}

static Random3Class Unknown_BE6CC8;	// 0xBE6CC8 (its initialiser 0x6F0FB0)  // NAME 1: neutral (D10)


















































// 0x6F0FD0
SplineRandomSeekEffectClass::SplineRandomSeekEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj, unsigned change_time, float max_error_dist) :
	Unknown6F0580EffectClass(client, id, start_time, duration, cycle_time, robj),
	ChangeTime(change_time),
	MaxErrorDist(max_error_dist)
{



	FAIL_IF(ChangeTime < 100) {
		ChangeTime = 100;
	}

	FAIL_IF(MaxErrorDist < 0.0f) {
		MaxErrorDist = 0.0f;
	}
	Unknown_6F1590();
}

// 0x6F1320
void SplineRandomSeekEffectClass::Set_Duration(unsigned duration)	// NAME 2 builder [duration 2]; was Unknown_0C
{
	Unknown6F0580EffectClass::Set_Duration(duration);
	((Curve3DClass &)Spline).Clear_Keys();
	Unknown_6F1590();
}

// 0x6F1390
void SplineRandomSeekEffectClass::On_Update()	// NAME 2 builder; was Unknown_1C
{
	Unknown6F0580EffectClass::On_Update();
	float time = (float)(Client->CurrentTime - StartTime);
	Vector3 point;
	((Curve3DClass &)Spline).Evaluate(time, &point);
	Vector3 rate;
	((HermiteSpline3DClass &)Spline).Evaluate_Derivative(time, &rate);
	Vector3 direction = TargetPosition - SourcePosition;
	float length = direction.Length();
	point.X *= length;
	rate.X *= length;
	Matrix3D tm = Unknown_82ECB0(direction, SourcePosition);
	Vector3 position;	// NAME 3 agree qwen+sonnet
	Matrix3D::Transform_Vector(tm, point, &position);
	Vector3 facing;
	Matrix3D::Rotate_Vector(tm, rate, &facing);
	RObj->Set_Transform(Unknown_82ECB0(facing, position));
}

// 0x6F1590
void SplineRandomSeekEffectClass::Unknown_6F1590()
{
	float duration = (float)Duration;
	float distance = MaxErrorDist;
	unsigned count;
	if (Duration >= ChangeTime * 2) {
		count = Duration / ChangeTime + 1;
	} else {
		count = 3;
		distance = duration / (float)(ChangeTime * 2) * distance;
	}
	if (Is_Flag_Set(16)) {
		count = 3;
	}
	float step = 1.0f / (float)(count - 1);
	float t = step;
	Vector3 point(0.0f, 0.0f, 0.0f);
	((Curve3DClass &)Spline).Add_Key(point, 0.0f);
	for (unsigned i = 1; i < count - 1; i++) {
		static const float AngleScale = WWMATH_PI * 2.0f / 4294967296.0f;	float angle = (float)(int)Unknown_BE6CC8 * AngleScale;	// 0xB0037C: a random int as an angle (the object's own copy)  // NAME 2 builder [AngleScale, angle]
		point.Set(t, (float)sin(angle) * distance, (float)cos(angle) * distance);
		((Curve3DClass &)Spline).Add_Key(point, t * duration);
		t += step;
	}
	point.Set(1.0f, 0.0f, 0.0f);
	((Curve3DClass &)Spline).Add_Key(point, duration);
}

static Random3Class Unknown_BE6CD0;	// 0xBE6CD0 (its initialiser 0x6F1740)  // NAME 1: neutral (D10)





























// 0x6F1760
LinearRandomSeekEffectClass::LinearRandomSeekEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, RenderObjClass *robj, unsigned change_time, unsigned time_to_change, float max_error_dist) :
	Unknown6F0580EffectClass(client, id, start_time, duration, cycle_time, robj),
	ChangeTime(change_time),
	TimeToChange(time_to_change),
	MaxErrorDist(max_error_dist)
{



	FAIL_IF(ChangeTime < 100) {
		ChangeTime = 100;
	}

	FAIL_IF(TimeToChange < 100) {
		TimeToChange = 100;
	}

	FAIL_IF(MaxErrorDist < 0.0f) {
		MaxErrorDist = 0.0f;
	}
	Unknown_6F1C40();
}

// 0x6F1A60
void LinearRandomSeekEffectClass::Set_Duration(unsigned duration)	// NAME 2 builder [duration 2]; was Unknown_0C
{
	Unknown6F0580EffectClass::Set_Duration(duration);
	((Curve3DClass &)Curve).Clear_Keys();
	Unknown_6F1C40();
}

// 0x6F1AD0
void LinearRandomSeekEffectClass::On_Update()	// NAME 2 builder; was Unknown_1C
{
	Unknown6F0580EffectClass::On_Update();
	float time = (float)(Client->CurrentTime - StartTime);
	Vector3 point;
	((Curve3DClass &)Curve).Evaluate(time, &point);
	Vector3 direction = TargetPosition - SourcePosition;
	float length = direction.Length();
	point.X *= length;
	Matrix3D tm = Unknown_82ECB0(direction, SourcePosition);
	Vector3 position;	// NAME 3 agree qwen+sonnet
	Matrix3D::Transform_Vector(tm, point, &position);
	tm.Set_Translation(position);
	RObj->Set_Transform(tm);
}

// 0x6F1C40
void LinearRandomSeekEffectClass::Unknown_6F1C40()
{
	float duration = (float)Duration;
	float distance = MaxErrorDist;
	unsigned count;
	if (Duration >= ChangeTime * 2) {
		count = Duration / ChangeTime + 1;
	} else {
		count = 3;
		distance = duration / (float)(ChangeTime * 2) * distance;
	}
	if (Is_Flag_Set(16)) {
		count = 3;
	}
	float change = (float)TimeToChange;
	float steps = (float)count - 1.0f;
	float hold = (duration - (float)count * change) / steps;
	if (hold >= 0.05f) {
		float scale = 1.0f / duration;
		float change_step = scale * change;
		float hold_step = scale * hold;
		float t = change_step;
		((Curve3DClass &)Curve).Add_Key(Vector3(0.0f, 0.0f, 0.0f), 0.0f);
		for (unsigned i = 1; i < count - 1; i++) {
			static const float AngleScale = WWMATH_PI * 2.0f / 4294967296.0f;	float angle = (float)(int)Unknown_BE6CD0 * AngleScale;	// 0xB00380: a random int as an angle (the object's own copy)  // NAME 2 builder [AngleScale, angle]
			float y = (float)sin(angle);
			float z = (float)cos(angle);
			((Curve3DClass &)Curve).Add_Key(Vector3(t, y * distance, z * distance), t * duration);
			t += hold_step;
			((Curve3DClass &)Curve).Add_Key(Vector3(t, y * distance, z * distance), t * duration);
			t += change_step;
		}
		((Curve3DClass &)Curve).Add_Key(Vector3(1.0f, 0.0f, 0.0f), duration);
	} else {
		float step = 1.0f / steps;
		float t = step;
		((Curve3DClass &)Curve).Add_Key(Vector3(0.0f, 0.0f, 0.0f), 0.0f);
		for (unsigned i = 1; i < count - 1; i++) {
			static const float AngleScale = WWMATH_PI * 2.0f / 4294967296.0f;	float angle = (float)(int)Unknown_BE6CD0 * AngleScale;	// 0xB00384: a random int as an angle (the object's own copy)  // NAME 2 builder [AngleScale, angle]
			((Curve3DClass &)Curve).Add_Key(Vector3(t, (float)sin(angle) * distance, (float)cos(angle) * distance), t * duration);
			t += step;
		}
		((Curve3DClass &)Curve).Add_Key(Vector3(1.0f, 0.0f, 0.0f), duration);
	}
}

/*
**	Reconstruction notes (L4, 2026-11-10)
**
**	The window: eff_rs's object ends with its guarded <string> static 0x6F0550, so this file's first function
**	is the base's constructor 0x6F0580 (G_ASSERT lines 39 / 40). The last function with its own code is
**	0x6F1C40 (to 0x6F1F08); the curve templates' and classes' inline members follow at 0x6F1FD0-0x6F2530
**	(the virtuals of DynamicVectorClass / VectorClass of HermiteSpline3DClass::TangentsClass, twelve
**	functions, all exact), then the object's guarded <string> static 0x6F2570; the warp
**	effect's constructor 0x6F25A0 starts the next object.
**	The two Random3Class statics sit where their initialisers are, 0x6F0FB0 before the spline effect's
**	constructor and 0x6F1740 before the linear one's. The angle's factor 2 pi / 2^32 is a folded constant
**	expression: the client has it three times (0xB0037C / 0xB00380 / 0xB00384), once per use.
**	The base's constructor and its slot +0x0C are inlined into the four derived classes' (the asserts' lines
**	39 / 40 / 56 repeat there). The destructors are all implicit. The curves are called through their vtables
**	(the casts to the base reference): the client's calls are virtual.
**	The key vectors are temporaries built in the call (0x6F1590 names its one vector and Sets it; 0x6F1C40's
**	are all temporaries, y * distance and z * distance written out for both keys: the client keeps the two
**	products in their own slots and stores them into the first key straight from the FPU stack).
*/
