// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\fp_ita.h (PROVISIONAL, D137: fp_ita.cpp's header, after its __FILE__
**	'e:\build\beta\G\app\shared\fp_ita.cpp' 0xB705B4; the client holds no string of this header)
**
**	fp_ita.cpp's flight path: a turn-rate limited steer of a transform pair's X axis toward a target point, the Y axis
**	kept level (0x0C bytes, table 0xAE78FC over the fp_*.cpp family's base table 0xAE7910).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef FP_ITA_H  // NAME 2 d24 [fp_ita.h]: the header of fp_ita.cpp
#define FP_ITA_H

#include "vector3.h"
#include "matrix3d.h"

class PxWrapper;
class DynamicObjectClass;

// The fp_*.cpp family's base (table 0xAE7910): the slots fp_ita.cpp / fp_tt.cpp fill
class FpBaseClass  // NAME 1 [FpBaseClass]: neutral (D10), the base of the fp_*.cpp classes
{
public:
	virtual ~FpBaseClass() {}																	// 0x4492D0 (deleting, fp_ita.obj's copy)
	virtual int Steer(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch) = 0;	// +0x04  // NAME 3 agree qwen+sonnet [all 1 neutral]; was Unknown_04: what fp_tt.cpp's does with them
	virtual int Unknown_08(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch, PxWrapper &proxim, float radius, DynamicObjectClass *self, Vector3 *aims) = 0;	// +0x08  // NAME 1 [all but proxim]: as Unknown_04, what fp_tt.cpp's does with them; [proxim]: the G_ASSERT 'proxim.Get_Avoidance()' 0xB705E4
	virtual void Get_Angles(float &yaw, float &pitch) = 0;										// +0x0C  // NAME 3 agree qwen+sonnet [yaw 1 neutral, pitch 1 neutral]; was Unknown_0C: the angles fp_tt.cpp's returns
};

class FpItaClass : public FpBaseClass  // NAME 3 agree qwen+sonnet: class-from-file (D24) for fp_ita.cpp
{
public:
	FpItaClass(float max_turn);																	// 0x448C30 (the angle clamped to 0..pi)  // NAME 3 agree qwen+sonnet [max_turn 3 agree]: what it does with it
	virtual ~FpItaClass();																		// 0x448CE0 (deleting 0x448CB0)
	virtual int Steer(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch);	// 0x448D00 (G_ASSERT 'y_axis.Z < 0.0001f' l.151): 2	// NAME 3 agree qwen+sonnet; was Unknown_04
	virtual int Unknown_08(const Vector3 &target, Matrix3D *transforms, float dist, float &yaw, float &pitch, PxWrapper &proxim, float radius, DynamicObjectClass *self, Vector3 *aims);	// 0x449330 (G_ASSERT '0' l.171): 1
	virtual void Get_Angles(float &yaw, float &pitch);											// 0x449300: both 0	// NAME 3 agree qwen+sonnet; was Unknown_0C

	float MaxTurnCos;						// +0x04  // NAME 3 agree qwen+sonnet: the cosine of the angle the X axis turns by
	float MaxTurnSin;						// +0x08  // NAME 3 agree qwen+sonnet: its sine
};

#endif
