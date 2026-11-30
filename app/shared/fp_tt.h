// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\fp_tt.h (PROVISIONAL, D137: fp_tt.cpp's header, after its __FILE__
**	'e:\build\beta\G\app\shared\fp_tt.cpp' 0xB70600; the client holds no string of this header)
**
**	fp_tt.cpp's flight path: a turn-rate and pitch-rate limited steer of a transform pair toward a target point
**	(0x48 bytes, table 0xAE7934 over the fp_*.cpp family's base table 0xAE7910: a deleting destructor and three pure
**	slots; fp_ita.cpp holds the base's own copies, 0x448CE0 / 0x4492D0).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef FP_TT_H  // NAME 2 d24 [fp_tt.h]: the header of fp_tt.cpp
#define FP_TT_H

#include "vector2.h"
#include "fp_ita.h"	// FpBaseClass, Vector3, Matrix3D, PxWrapper, DynObj

class FpTTClass : public FpBaseClass  // NAME 2 d24 [FpTTClass]: class-from-file (D24) for fp_tt.cpp
{
public:
	FpTTClass(float max_yaw, float max_pitch, float max_slope, bool unknown38);	// 0x449360 (the angles clamped to 0..pi)  // NAME 1 [all]: what it does with them
	virtual ~FpTTClass();																		// 0x449520 (deleting 0x4494F0)
	virtual int Steer(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch);	// 0x449540: 0 when Unknown39, else 2	// NAME 3 agree qwen+sonnet; was Unknown_04
	virtual int Unknown_08(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch, PxWrapper &proxim, float radius, DynamicObjectClass *self, Vector3 *aims);	// 0x449EA0 (G_ASSERT 'proxim.Get_Avoidance()' l.323): the result of Unknown_04, or 2
	virtual void Get_Angles(float &yaw, float &pitch);											// 0x44AC40: atan2 of +0x3C / +0x40 and of +0x44	// NAME 3 agree qwen+sonnet; was Unknown_0C

	float MaxYaw;							// +0x04 (0..pi)  // NAME 1: the angle the yaw turns by
	float MaxYawCos;						// +0x08  // NAME 1: its cosine
	float MaxYawSin;						// +0x0C  // NAME 1: its sine
	float MaxYawInv;						// +0x10 (1 / MaxYaw, -1 at 0)  // NAME 1: its inverse
	float MaxPitch;							// +0x14 (0..pi)  // NAME 1: the angle the pitch turns by
	float MaxPitchCos;						// +0x18  // NAME 1: its cosine
	float MaxPitchSin;						// +0x1C  // NAME 1: its sine
	float MaxSlope;							// +0x20 (tan of the third angle)  // NAME 1: the clamp of the target's slope
	float MaxYawHalfCos;					// +0x24 (cos(MaxYaw / 2))  // NAME 1: what it is
	int AvoidState;							// +0x28 (0, 1, 2: 0x449540's switch)	// NAME 3 agree qwen+sonnet; was Unknown28
	DynamicObjectClass *Unknown2C;						// +0x2C (0x449EA0: the obstacle states 1 / 2 turn around)
	Vector2 AvoidHeading;						// +0x30 (the constructor: 1, 0)	// NAME 3 agree qwen+sonnet; was Unknown30
	bool Unknown38;							// +0x38 (the constructor's last argument)
	bool Unknown39;							// +0x39
	Vector2 LastHeading;						// +0x3C (the last heading)	// NAME 3 agree qwen+sonnet; was Unknown3C
	float LastSlope;						// +0x44 (the last slope)	// NAME 3 agree qwen+sonnet; was Unknown44
};

#endif
