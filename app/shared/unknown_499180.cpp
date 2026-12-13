// Earth & Beyond client (reconstruction): app\shared\unknown_499180.cpp (PROVISIONAL file name, D137). Notes at the end.
#include "vector3.h"
#include "vector2.h"
#include "intersec.h"
#include "intersec.inl"
#include "wwmath.h"
#include <math.h>

// @0x499180
bool Unknown_499180(Vector3 a, float slope, const Vector3 *b)	// NAME 1: neutral (D10)
{
	a.X = b->X - a.X;
	a.Y = b->Y - a.Y;
	a.Z = b->Z - a.Z;
	float dist = sqrtf(a.Y * a.Y + a.X * a.X);
	return ((a.Z / dist) < slope);
}

// @0x4991F0 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
bool Check_Edge_Slope(Vector3 *origin, const Vector3 *target, float *max_slope, float max_dist_sq, Vector3 *plane_normal, Vector3 *p1, Vector3 *p2)	// NAME 2 builder [origin 2, target 2, max_slope 2, max_dist_sq 2, plane_normal 2, p1 2, p2 2]; was Unknown_4991F0
{
	Vector3 &edge_start = *p1;  // NAME 2 builder
	Vector3 &edge_end = *p2;  // NAME 2 builder
	Vector3 dir = edge_end - edge_start;  // NAME 2 builder
	float len_sq = dir.Length2();
	dir.Normalize();
	IntersectionClass intersection(&edge_start, &dir, NULL);  // NAME 2 builder
	if (!intersection.Intersect_Plane_Quick(&intersection.Result, *plane_normal, *origin)) {
		return true;
	}
	IntersectionResultClass *result = &intersection.Result;  // NAME 2 builder
	float range = result->Range;
	if (range < 0.0f) {
		return true;
	}
	if (range * range > len_sq) {
		return true;
	}
	intersection.Calculate_Intersection(result);
	Vector3 delta;
	delta = result->Intersection - *origin;
	float d1_xy_sq = delta.Y * delta.Y + delta.X * delta.X;
	if (d1_xy_sq == 0.0f) {
		return true;
	}
	if (d1_xy_sq > max_dist_sq) {
		return true;
	}

	float d2_xy_sq = Vector2(result->Intersection.X - target->X, result->Intersection.Y - target->Y).Length2();  // NAME 2 builder
	if (d2_xy_sq == 0.0f) {
		return true;
	}
	if (d2_xy_sq > max_dist_sq) {
		return true;
	}

	float dist = sqrtf(d1_xy_sq);
	float slope = delta.Z / dist;
	if (slope < *max_slope) {
		return true;
	}
	*max_slope = slope;
	return false;
}

// @0x4995C0
bool Unknown_4995C0(Vector3 *a, const Vector3 *b, float *slope, float dist_sq, Vector3 *normal, Vector3 *v0, Vector3 *v1, Vector3 *v2, bool flag)	// NAME 1: neutral (D10)
{
	if (flag) {
		if (Unknown_499180(*a, *slope, v0) &&
			Unknown_499180(*a, *slope, v1) &&
			Unknown_499180(*a, *slope, v2)) {
			return true;
		}
	}
	if (!Check_Edge_Slope(a, b, slope, dist_sq, normal, v0, v1) && flag) {
		return false;
	}
	if (!Check_Edge_Slope(a, b, slope, dist_sq, normal, v1, v2) && flag) {
		return false;
	}
	if (!Check_Edge_Slope(a, b, slope, dist_sq, normal, v2, v0) && flag) {
		return false;
	}
	return true;
}

/*
**	Reconstruction notes. The client holds no __FILE__, assert or <string> guard for this object: it sits
**	between accel.cpp (ends at 0x499148) and boolpars.cpp (starts at 0x499750) in app\shared, and holds
**	Unknown_499180 (0x499180, thunk 0x4052E0), Check_Edge_Slope (0x4991F0, thunk 0x403EB8), COMDATs
**	IntersectionClass::Set (0x499560) and IntersectionResultClass::IntersectionResultClass (0x4995A0),
**	Unknown_4995C0 (0x4995C0, thunk 0x4084E5), and Vector3::Vector3(float, float, float) (0x499720).
**	Hence the interim file name (D137, PROVISIONAL) between accel and boolpars.
**
**	Check_Edge_Slope uses Vector2(...).Length2() to push IntersectionResultClass::IntersectionResultClass
**	(0x4995A0) out of line while keeping the exact 0x98 frame; its locals (edge_start / edge_end, delta
**	declared then assigned, range, result declared after Intersect_Plane_Quick, dist) match VC6's x87 order.
*/
