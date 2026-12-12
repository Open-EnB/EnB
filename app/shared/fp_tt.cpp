// Its code is today's except the stage-1 .text sizes (tools/re/stage1data.py code: FpTTClass::Unknown_08=431): filler that stage 2 replaces.
// Earth & Beyond client (reconstruction): app\shared\fp_tt.cpp. Notes at the end of the file.
#include "fp_tt.h"
#include "px_wrapper.h"
#include "dynamic_obj.h"
#include "wwmath.h"
#include <math.h>
#include <float.h>
#include "..\shared\g_assert.h"

#include "observer.h"

// 0x449360
FpTTClass::FpTTClass(float max_yaw, float max_pitch, float max_slope, bool unknown38) :
	AvoidState(0),
	Unknown2C(0),
	AvoidHeading(1.0f, 0.0f),
	Unknown38(unknown38),
	Unknown39(false),
	LastHeading(0.0f, 0.0f),
	LastSlope(0.0f)
{
	MaxYaw = (max_yaw > 0.0f) ? max_yaw : 0.0f;
	MaxYaw = (MaxYaw < WWMATH_PI) ? MaxYaw : WWMATH_PI;
	MaxYawCos = cos(MaxYaw);
	MaxYawSin = sin(MaxYaw);
	MaxYawInv = (MaxYaw > 0.0f) ? 1.0f / MaxYaw : -1.0f;
	MaxYawHalfCos = sqrt((MaxYawCos + 1.0f) * 0.5f);
	MaxPitch = (max_pitch > 0.0f) ? max_pitch : 0.0f;
	MaxPitch = (MaxPitch < WWMATH_PI) ? MaxPitch : WWMATH_PI;
	MaxPitchCos = cos(MaxPitch);
	MaxPitchSin = sin(MaxPitch);
	MaxSlope = tan(WWMath::Min(WWMath::Max(max_slope, 0.0f), WWMATH_PI - 0.0001f));
}

// 0x449520
FpTTClass::~FpTTClass()
{
}

// 0x449540
// DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
int FpTTClass::Steer(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch)
{
	Unknown2C = NULL;
	float xy_len = 1.0f;
	Vector3 x_axis = transforms[Frame_Toggle ^ 1].Get_X_Vector();
	Vector2 heading;
	heading.X = x_axis.X;
	heading.Y = x_axis.Y;
	double abs_z = fabs(x_axis.Z);
	if (abs_z > 0.000001f) {
		float len2 = x_axis.X * x_axis.X + x_axis.Y * x_axis.Y;
		float inv = WWMath::Inv_Sqrt(len2);
		heading.Set(inv * x_axis.X, inv * x_axis.Y);
		xy_len = inv * len2;
	}
	Vector3 pos = transforms[Frame_Toggle ^ 1].Get_Translation();
	Vector2 dir;
	float slope;
	Vector3 delta = target - pos;	// NAME 2 builder: displacement from current position to target
	float len2 = delta.X * delta.X + delta.Y * delta.Y;	// NAME 2 builder: squared horizontal distance to target
	if (len2 < 0.000000000001f) {
		dir.X = 1.0f;
		dir.Y = 0.0f;
		slope = (delta.Z >= 0.0f) ? MaxSlope : -MaxSlope;
	} else {
		float inv = WWMath::Inv_Sqrt(len2);	// NAME 2 builder: reciprocal horizontal distance to target
		dir.X = inv * delta.X;
		dir.Y = inv * delta.Y;
		slope = inv * delta.Z;
		slope = WWMath::Clamp(slope, -MaxSlope, MaxSlope);
	}

	bool aligned = false;
	bool positive;
	switch (AvoidState) {
		case 0: {
			float yaw_cos = MaxYawCos;	// NAME 2 builder: the turn limit's cosine, read once for case 0's turn
			float yaw_sin = MaxYawSin;	// NAME 2 builder: the turn limit's sine, read once for case 0's turn
			aligned = heading.Rotate_Towards_Vector(dir, yaw_sin, yaw_cos, positive);
			if (aligned) {
				Unknown39 = false;
				yaw = 0.0f;
			} else if (positive) {
				yaw = MaxYaw;
			} else {
				yaw = -MaxYaw;
			}
			LastHeading = dir;
			break;
		}
		case 1:
			if (Vector2::Dot_Product(heading, AvoidHeading) >= MaxYawCos && Vector2::Perp_Dot_Product(AvoidHeading, heading) <= 0.0f) {
				AvoidState = 0;
				Unknown2C = NULL;
				heading.Rotate(-MaxYawSin, MaxYawCos);
				if (Vector2::Perp_Dot_Product(dir, heading) > 0.0f) {
					yaw = MaxYaw;
				} else {
					yaw = -MaxYaw;
				}
				LastHeading = dir;
			} else {
				heading.Rotate(-MaxYawSin, MaxYawCos);
				yaw = -MaxYaw;
				LastHeading = AvoidHeading;
			}
			break;
		case 2:
			if (Vector2::Dot_Product(heading, AvoidHeading) >= MaxYawCos && Vector2::Perp_Dot_Product(AvoidHeading, heading) >= 0.0f) {
				AvoidState = 0;
				Unknown2C = NULL;
				heading.Rotate(MaxYawSin, MaxYawCos);
				if (Vector2::Perp_Dot_Product(dir, heading) > 0.0f) {
					yaw = MaxYaw;
				} else {
					yaw = -MaxYaw;
				}
				LastHeading = dir;
			} else {
				heading.Rotate(MaxYawSin, MaxYawCos);
				yaw = MaxYaw;
				LastHeading = AvoidHeading;
			}
			break;
	}

	Vector2 climb;	// NAME 2 builder: current (xy_len, z) pitch-plane unit vector
	if (MaxSlope <= 0.0f || (fabs(slope) < 0.0001f && abs_z < 0.0001f)) {
		climb.Set(1.0f, 0.0f);
		pitch = 0.0f;
		LastSlope = 0.0f;
	} else {
		Vector2 target_climb = Vector2(1.0f, slope) * WWMath::Inv_Sqrt(slope * slope + 1.0f);	// NAME 2 builder: desired unit vector in pitch plane
		climb.X = xy_len;
		climb.Y = x_axis.Z;
		bool pos_pitch;	// NAME 2 builder: true when rotating upward toward target_climb
		if (climb.Rotate_Towards_Vector(target_climb, MaxPitchSin, MaxPitchCos, pos_pitch)) {
			pitch = 0.0f;
		} else if (pos_pitch) {
			pitch = MaxPitch;
		} else {
			pitch = -MaxPitch;
		}
		LastSlope = slope;
	}

	x_axis.X = climb.X * heading.X; x_axis.Y = climb.X * heading.Y; x_axis.Z = climb.Y;
	pos += x_axis * dist;
	Vector3 y; y.X = -heading.Y; y.Y = heading.X; y.Z = 0.0f;	// NAME 2 builder: level left axis orthogonal to heading
	Vector3 z;	// NAME 2 builder: up axis (cross product of x_axis and y)
	Vector3::Cross_Product(x_axis, y, &z);
	transforms[Frame_Toggle].Set(x_axis, y, z, pos);

	if (Unknown38 && !aligned) {
		Vector2 d;	// NAME 2 builder: remaining horizontal vector to target after moving
		d.X = target.X - pos.X;
		d.Y = target.Y - pos.Y;
		float inv = WWMath::Inv_Sqrt(d.Length2());	// NAME 2 builder: reciprocal remaining horizontal distance
		d.X *= inv;
		d.Y *= inv;
		Unknown39 = Vector2::Dot_Product(d, dir) < MaxYawHalfCos;
	}
	return(Unknown39 ? 0 : 2);
}

























































































































































// 0x449EA0
// NOT EXACT: register-only (residue 2 of 785 rows, reg-masked 0, raw 2, frame 0x94, 785/785 insns, FRAME-ROWS 0/367, 14/15 regions byte-exact): only r13's two SIB bytes [esi+ecx] vs client [ecx+esi] at 0x44A8E7 and 0x44A915 remain. DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
int FpTTClass::Unknown_08(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch, PxWrapper &proxim, float radius, DynamicObjectClass *self, Vector3 *aims)
{ __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop
	G_ASSERT(proxim.Get_Avoidance());
	Vector3 pos = transforms[Frame_Toggle ^ 1].Get_Translation();
	Vector3 delta = target - pos;
	std::vector<DynamicObjectClass *> &list = proxim.Unknown_4568E0();
	int count = list.size();
	DynamicObjectClass *nearest = NULL;	// NAME 2 builder: the obstacle chosen (the nearest inside its reach, else the nearest ahead)
	DynamicObjectClass *other = NULL;	// NAME 2 builder: the obstacle again, in the client's second slot (0x54; only Unknown_44AFD0 is called on it)
	bool inside = false;
	Vector3 away;
	if (count != 0) {
		float inv_len = WWMath::Inv_Sqrt(delta.Length2());
		float best_ahead = FLT_MAX;
		float best_inside = FLT_MAX;
		for (int i = 0; i < count; i++) {
			DynamicObjectClass *obj = list[i];
			float reach = obj->Unknown04;	// NAME 2 builder: combined obstacle and self avoidance radius
			reach += radius;
			float reach2 = reach * reach;
			const Vector3 &obj_pos = obj->Get_Position();	// NAME 2 builder: obstacle position temporary before subtracting pos
			Vector3 d = obj_pos - pos;	// NAME 2 builder: displacement from current position to obstacle
			float d2 = d.Length2();
			float near_reach = radius + radius + reach;
			if (d2 < near_reach * near_reach) {
				inside = true;
				float gap = sqrt(d2) - reach;
				if (gap < best_inside) {
					best_inside = gap;
					nearest = obj;
					other = obj;
					away = d;
				}
			} else if (!inside) {
				float ahead = Vector3::Dot_Product(d, delta) * inv_len;
				if (ahead >= 0.0f && d2 - ahead * ahead <= reach2 && ahead - reach < best_ahead) {
					best_ahead = ahead - reach;
					nearest = obj;
					other = obj;
					away = d;
				}
			}
		}
	}

	float xy_len = 1.0f;
	Vector3 x_axis = transforms[Frame_Toggle ^ 1].Get_X_Vector();
	Vector2 heading;
	heading.X = x_axis.X;
	heading.Y = x_axis.Y;
	double abs_z = fabs(x_axis.Z);
	if (abs_z > 0.000001f) {
		float len2 = x_axis.X * x_axis.X + x_axis.Y * x_axis.Y;
		float inv = WWMath::Inv_Sqrt(len2);
		heading.X = inv * x_axis.X;
		heading.Y = inv * x_axis.Y;
		xy_len = inv * len2;
	}
	float slope = 0.0f;
	int result = 2;
	if (nearest != NULL) {
		if (Unknown2C != nearest) {
			AvoidState = 0;
			Unknown2C = NULL;
		}
		Vector2 dir;
		if (!inside) {
			dir.X = -away.Y;
			float len2 = dir.X * dir.X + away.X * away.X;	// NAME 2 builder: squared length of the sideways direction
			if (len2 < 0.000000000001f) {
				dir = heading;
			} else {
				float inv = WWMath::Inv_Sqrt(len2);
				dir.X = inv * dir.X;
				dir.Y = inv * away.X;
			}
			if (Vector2::Dot_Product(dir, heading) < 0.0f) {
				dir = -dir;
			}
			Vector3 fwd = nearest->Unknown_Dyn4C();
			if (fwd.X * x_axis.X + fwd.Y * x_axis.Y + fwd.Z * x_axis.Z >= 0.70710677f && dist != 0.0f) {
				float speed = nearest->Unknown_Dyn58();
				if (speed / dist < 2.0f && speed / dist > 0.5f && (!other->Unknown_44AFD0() || (int)self < (int)nearest)) {
					if (Vector2::Perp_Dot_Product(dir, heading) > 0.0f) {
						AvoidState = 2; Unknown2C = nearest; AvoidHeading = heading;
					} else {
						AvoidState = 1; Unknown2C = nearest; AvoidHeading.Set(heading);
					}
				}
			}
		} else {
			dir.X = -away.X;
			dir.Y = -away.Y;
			float len2 = dir.X * dir.X + dir.Y * dir.Y;	// NAME 2 builder: squared length of the away direction
			if (len2 < 0.000000000001f) {
				dir.X = 1.0f;
				dir.Y = 0.0f;
				slope = (away.Z < 0.0f) ? MaxSlope : -MaxSlope;
			} else {
				float inv = WWMath::Inv_Sqrt(len2);
				dir.X = inv * dir.X;
				dir.Y = inv * dir.Y;
				slope = -(inv * away.Z); slope = WWMath::Clamp(slope, -MaxSlope, MaxSlope);
			}
		}

		bool positive;
		if (heading.Rotate_Towards_Vector(dir, MaxYawSin, MaxYawCos, positive)) {
			yaw = 0.0f;
		} else if (positive) {
			yaw = MaxYaw;
		} else {
			yaw = -MaxYaw;
		}
		LastHeading = dir;

		Vector2 climb;	// NAME 2 builder: current (xy_len, z) pitch-plane unit vector
		bool pos_pitch;
		if (MaxSlope > 0.0f && (fabs(slope) >= 0.0001f || abs_z >= 0.0001f)) {
			Vector2 target_climb = Vector2(1.0f, slope) * WWMath::Inv_Sqrt(slope * slope + 1.0f);	// NAME 2 builder: desired unit vector in pitch plane
			climb.X = xy_len;
			climb.Y = x_axis.Z;
			if (climb.Rotate_Towards_Vector(target_climb, MaxPitchSin, MaxPitchCos, pos_pitch)) {
				pitch = 0.0f;
			} else if (pos_pitch) {
				pitch = MaxPitch;
			} else {
				pitch = -MaxPitch;
			} LastSlope = slope;
		} else {
			climb.Set(1.0f, 0.0f); pitch = 0.0f; LastSlope = 0.0f;
		}
		x_axis.X = climb.X * heading.X; x_axis.Y = climb.X * heading.Y; x_axis.Z = climb.Y;
		pos += x_axis * dist;
		Vector3 y; y.X = -heading.Y; y.Y = heading.X; y.Z = 0.0f;
		Vector3 z;	// NAME 2 builder: up axis (cross product of x_axis and y), as Steer
		Vector3::Cross_Product(x_axis, y, &z);







		transforms[Frame_Toggle].Set(x_axis, y, z, pos);
	} else {
		result = Steer(target, transforms, dist, yaw, pitch);
	}












	Vector3 now = transforms[Frame_Toggle].Get_Translation();
	aims[Frame_Toggle] = target - now;
	aims[Frame_Toggle].Normalize();
	float margin = radius * 3.0f;
	Vector3 box_max(now.X + margin, now.Y + margin, now.Z + margin);
	Vector3 box_min(now.X - margin, now.Y - margin, now.Z - margin);
	
	float reach = dist * MaxYawInv * 1.15f;
	const float *tp = &target.X;	// NAME 2 builder: target coordinates for axis loop
	float *bmax = &box_max.X;	// NAME 2 builder: box_max coordinates for axis loop
	float *bmin = &box_min.X;	// NAME 2 builder: box_min coordinates for axis loop
	for (int axis = 0; axis < 3; axis++) {
		float over = tp[axis] - bmax[axis];	// NAME 2 builder: how far target lies past the box on this axis
		if (over > 0.0f) {
			if (over > reach) {
				over = reach;
			}
			bmax[axis] += over;
		} else {
			over = bmin[axis] - tp[axis];
			if (over > 0.0f) {
				if (over > reach) {
					over = reach;
				}
				bmin[axis] -= over;
			}
		}
	}
	proxim.Update_Avoidance(box_min, box_max);
	return(result);
}

// 0x44AC40
void FpTTClass::Get_Angles(float &yaw, float &pitch)
{
	yaw = atan2(LastHeading.Y, LastHeading.X);
	pitch = atan(LastSlope);
}

/*
**	Reconstruction notes (fp_tt.cpp, client 0x449360-0x44AC60; __FILE__ 0xB70600, FAIL_IF 'proxim.Get_Avoidance()'
**	0xB705E4 on the client's line 323 in 0x449EA0).
**
**	- The object follows fp_ita.cpp (its __FILE__ 0xB705B4 precedes this one; its last function 0x449330 ends at
**	  0x44934F, then an int3 run) and precedes dynamic_obj.cpp (0x44AC70).
**	- FpTTClass's table 0xAE7934: the deleting destructor 0x4494F0, 0x449540, 0x449EA0, 0x44AC40; the base table
**	  0xAE7910 is a deleting destructor (0x4492D0, fp_ita.obj's copy) and three pure slots.
**	- The constructor clamps through WWMath::Max / Min (the tan argument's double load is Min over Max's result);
**	  0x44AC40's pitch is atan (fld1; fpatan), not atan2.
**	- 0x449540 steers the heading with Vector2::Rotate_Towards_Vector (state 0) or a forced turn toward +0x30 (states 1
**	  and 2), the climb the same way against the clamped slope, and writes this frame's transform (Frame_Toggle) from
**	  the other one.
**	- 0x449EA0 (2778 bytes: the obstacle pass over the proximity list 0x4568E0, then 0x449540's steer, or its own around
**	  or away from the nearest obstacle, then the proximity box toward the target) is written not exact.
**	- 0x449CC0 (~RegistrationUnknown568Struct: ui_registration.cpp's COMDAT, credited there) and 0x44A980
**	  (vector<SubsCouponStruct>::operator=) lie inside this object's span: COMDAT copies of a header this file
**	  reached (or the linker's identical-code folding); no source form here produces them yet.
*/
