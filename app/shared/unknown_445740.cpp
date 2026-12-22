// Earth & Beyond client (reconstruction): app\shared\unknown_445740.cpp. Notes at the end of the file.
#include "unknown_445740.h"
#include "px_wrapper.h"
#include "dynamic_obj.h"
#include "kv_encoder_base.h"
#include "wwmath.h"
#include <vector>

// The steering settings, in Encode's keys (0xB704BC-0xB704D5, FollowUsesPursue in the bss at 0xBDC065)
static float SlowDist = 100.0f;
static float ObstacleTicks = 180.0f;
static float ObstacleComfort = 1.4f;
static float CollisionTicks = 120.0f;
static float CollisionComfort = 1.4f;
static float SeparationRadius = 100.0f;
static bool FollowPredictArrival = true;
static bool UseTerrainAvoid = true;
static bool FollowUsesPursue;

Vector3 SteeringClass::Seek(const SteeringVehicleStruct &vehicle, const Vector3 &target)	// 0x445740
{
	Vector3 desired = target - vehicle.Position;
	desired.Normalize();
	desired *= MaxSpeed;
	return desired - vehicle.Velocity;
}

Vector3 SteeringClass::Flee(const SteeringVehicleStruct &vehicle, const Vector3 &target)	// 0x445860  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	Vector3 desired = vehicle.Position - target;
	desired.Normalize();
	desired *= MaxSpeed;
	return desired - vehicle.Velocity;
}

Vector3 SteeringClass::Arrive(const SteeringVehicleStruct &vehicle, const Vector3 &target)	// 0x445980  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	Vector3 offset = target - vehicle.Position;
	float distance = offset.Length();
	float speed = (distance / SlowDist) * MaxSpeed;
	if (speed >= MaxSpeed) speed = MaxSpeed;
	return offset * (speed / distance) - vehicle.Velocity;
}

Vector3 SteeringClass::Arrive(const SteeringVehicleStruct &vehicle, const Vector3 &target, float distance)	// 0x445A50  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	Vector3 offset = target - vehicle.Position;
	distance = offset.Length() - distance;
	if (distance < 0.0f) distance = 0.0f;
	float speed = (distance / SlowDist) * MaxSpeed;
	if (speed >= MaxSpeed) speed = MaxSpeed;
	return offset * (speed / distance) - vehicle.Velocity;
}

Vector3 SteeringClass::Pursue(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target)	// 0x445B30  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	return Seek(vehicle, Predict(vehicle, target));
}

Vector3 SteeringClass::Evade(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target)	// 0x445C60  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	return Flee(vehicle, Predict(vehicle, target));
}

Vector3 SteeringClass::Evade(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target, float distance)	// 0x445D90  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	Vector3 predicted = Predict(vehicle, target);
	Vector3 away = vehicle.Position - predicted;
	away.Normalize();
	Vector3 side(-away.Y, away.X, 0.0f);
	away *= distance;
	side *= 50.0f;
	predicted += side + away;
	return Seek(vehicle, predicted);
}

Vector3 SteeringClass::Avoid_Obstacles(const SteeringVehicleStruct &vehicle, PxWrapper *proxim)	// 0x446000 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.  // NAME 2 builder [vehicle 2, proxim 2]: the header's
{
	std::vector<DynamicObjectClass *> &list = proxim->Unknown_4568E0();
	int count = list.size();
	if (!count) return Vector3(0.0f, 0.0f, 0.0f);
	float lookahead = vehicle.Velocity.Length() * ObstacleTicks;	// NAME 2 builder
	bool found = false;
	Vector3 avoid(lookahead + lookahead, 0.0f, 0.0f);	// NAME 2 builder: nearest obstacle's front edge and lateral offset
	for (int i = 0; i < count; i++) {
		DynamicObjectClass *obj = list[i];
		if (obj->Unknown_Dyn54().Length2() <= 0.0001f) {
			Vector3 local;
			Matrix3D::Inverse_Rotate_Vector(vehicle.Transform, obj->Get_Position() - vehicle.Position, &local);
			if (local.X >= 0.0f && local.X <= lookahead) {
				if (Vector2(local.Y, local.Z).Length() <= (proxim->Owner->Unknown04 + obj->Unknown04) * ObstacleComfort) {
					float radius = obj->Unknown04;
					found = true;
					if (local.X - radius < avoid.X) {
						avoid = local;
						avoid.X -= radius;
					}
				}
			}
		}
	}
	if (!found) return Vector3(0.0f, 0.0f, 0.0f);
	avoid.X = 0.0f;
	if (avoid.Length2() < 0.0001f) avoid.Set(0.0f, 1.0f, 0.0f);
	else avoid.Normalize();
	avoid *= -MaxSpeed;
	Vector3 result;
	Matrix3D::Rotate_Vector(vehicle.Transform, avoid, &result);
	return result;
}

Vector3 SteeringClass::Avoid_Collisions(const SteeringVehicleStruct &vehicle, PxWrapper *proxim)	// 0x4463B0  // NAME 2 builder [vehicle 2, proxim 2]: the header's
{
	std::vector<DynamicObjectClass *> &list = proxim->Unknown_4568E0();
	int count = list.size();
	if (!count) return Vector3(0.0f, 0.0f, 0.0f);
	Vector3 nearest_point(0.0f, 0.0f, 0.0f);
	float nearest_time = 480.0f;
	DynamicObjectClass *nearest = NULL;
	for (int i = 0; i < count; i++) {
		DynamicObjectClass *obj = list[i];
		Vector3 velocity = obj->Unknown_Dyn54();
		if (velocity.Length2() >= 0.0001f) {
			Vector3 position = obj->Get_Position();
			Vector3 dp = vehicle.Position - position;
			Vector3 dv = vehicle.Velocity - velocity;
			float dv2 = dv.Length2();
			if (dv2 >= 0.0001f) {
				float time = -Vector3::Dot_Product(dv, dp) / dv2;
				if (time < 0.0f) time = 0.0f;
				else if (time > CollisionTicks) time = CollisionTicks;
				Vector3 future = vehicle.Velocity * time + vehicle.Position;
				Vector3 other_future = velocity * time + position;
				float miss = (future - other_future).Length();
				float comfort = (proxim->Owner->Unknown04 + obj->Unknown04) * CollisionComfort;
				if (miss <= comfort) {
					time -= comfort / dp.Length();
					if (time < nearest_time) {
						nearest_time = time;
						nearest_point = velocity * time + position;
						nearest = obj;
					}
				}
			}
		}
	}
	if (!nearest) return Vector3(0.0f, 0.0f, 0.0f);
	return Flee(vehicle, nearest_point);
}

Vector3 SteeringClass::Separation(const SteeringVehicleStruct &vehicle, PxWrapper *proxim) {	// 0x446810  // NAME 2 builder [vehicle 2, proxim 2]: the header's
	std::vector<DynamicObjectClass *> &list = proxim->Unknown_4568E0();
	int count = list.size();
	if (!count) return Vector3(0.0f, 0.0f, 0.0f);
	Vector3 sum(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < count; i++) {
		DynamicObjectClass *obj = list[i];
		Vector3 away = vehicle.Position - obj->Get_Position();
		float distance = away.Length();
		float radius = proxim->Owner->Unknown04;
		float gap = distance - radius - obj->Unknown04;
		if (gap <= SeparationRadius) {
			float strength = (1.0f - gap / 100.0f) * MaxSpeed;	// NAME 2 builder
			away *= (strength + strength) / distance;
			sum += away;
		}
	}
	return sum;
}

Vector3 SteeringClass::Cohesion(const SteeringVehicleStruct &vehicle, PxWrapper *proxim) {	// 0x4469A0  // NAME 2 builder [vehicle 2, proxim 2]: the header's
	std::vector<DynamicObjectClass *> &list = proxim->Unknown_4568E0();
	int count = list.size();
	if (!count) return Vector3(0.0f, 0.0f, 0.0f);
	int n = 0;
	Vector3 sum(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < count; i++) {
		DynamicObjectClass *obj = list[i];
		Vector3 local;
		Matrix3D::Inverse_Transform_Vector(vehicle.Transform, obj->Get_Position(), &local);
		float dist = local.Length();
		if (dist <= 300.0f) {
			sum += local;
			n++;
		}
	}
	if (!n) return Vector3(0.0f, 0.0f, 0.0f);
	sum /= (float)n;
	Vector3 center;
	Matrix3D::Transform_Vector(vehicle.Transform, sum, &center);
	return Seek(vehicle, center);
}

Vector3 SteeringClass::Alignment(const SteeringVehicleStruct &vehicle, PxWrapper *proxim)	// 0x446CB0  // NAME 2 builder [vehicle 2, proxim 2]: the header's
{
	std::vector<DynamicObjectClass *> &list = proxim->Unknown_4568E0();
	int count = list.size();
	if (!count) return Vector3(0.0f, 0.0f, 0.0f);
	int n = 0;
	Vector3 sum(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < count; i++) {
		DynamicObjectClass *obj = list[i];
		Vector3 offset = obj->Get_Position() - vehicle.Position;
		float dist = offset.Length();	// named: the client's length sums run z, x, y only with the length in a local  // NAME 2 builder: what it holds
		if (dist <= 300.0f) {
			n++;
			sum += obj->Unknown_Dyn54();
		}
	}
	if (!n) return Vector3(0.0f, 0.0f, 0.0f);
	sum /= (float)n;
	return sum - vehicle.Velocity;
}

Vector3 SteeringClass::Predict(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target)	// 0x446E60  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	if (target.Velocity.Length2() < 0.0001f) {
		return target.Position;
	}
	float speed = Closing_Speed(vehicle, target);
	if (speed < 0.0001f) {
		return target.Position;
	}
	float dist = (target.Position - vehicle.Position).Length();
	float time = dist / speed;
	Vector3 predicted = target.Position + target.Velocity * time;
	return predicted;
}

float SteeringClass::Closing_Speed(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target)	// 0x447070  // NAME 2 builder [vehicle 2, target 2]: the header's
{
	Vector3 dir = target.Position - vehicle.Position;
	dir.Normalize();
	return Vector3::Dot_Product(dir, vehicle.Velocity) - Vector3::Dot_Product(dir, target.Velocity);
}

// result default-constructed, then assigned (Vector3's user operator=): the client keeps the copy's Y on the FPU for Length2
Vector3 SteeringClass::Follow(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target, PxWrapper *proxim)	// 0x447180  // NAME 2 builder [vehicle 2, target 2, proxim 2]: the header's
{
	Vector3 result;
	result = Avoid_Obstacles(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	result = Avoid_Collisions(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	if (FollowUsesPursue) result = Pursue(vehicle, target);
	else if (FollowPredictArrival) result = Arrive(vehicle, Predict(vehicle, target));
	else result = Arrive(vehicle, target.Position);
	return result;
}

Vector3 SteeringClass::Seek(const SteeringVehicleStruct &vehicle, const Vector3 &target, PxWrapper *proxim)	// 0x447480 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.  // NAME 2 builder [proxim 2]: the header's
{
	Vector3 result;
	result = Avoid_Obstacles(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	result = Avoid_Collisions(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	result = Seek(vehicle, target);
	return result;
}

Vector3 SteeringClass::Evade(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target, PxWrapper *proxim)	// 0x447690  // NAME 2 builder [vehicle 2, target 2, proxim 2]: the header's
{
	Vector3 result;
	result = Avoid_Obstacles(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	result = Avoid_Collisions(vehicle, proxim);
	if (result.Length2() > 0.0001f) return result;
	result = Evade(vehicle, target, 500.0f);
	return result;
}

Vector3 SteeringClass::Pursue(const SteeringVehicleStruct &vehicle, const SteeringTargetStruct &target, PxWrapper *proxim)	// 0x4479F0 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.  // NAME 2 builder [vehicle 2, target 2, proxim 2]: the header's
{
	Vector3 result(0.0f, 0.0f, 0.0f);	// NAME 2 builder: steering accumulator
	result += Pursue(vehicle, target);
	return result;
}

Vector3 SteeringClass::Arrive(const SteeringVehicleStruct &vehicle, const Vector3 &target, PxWrapper *proxim, float distance)	// 0x447B30 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.  // NAME 2 builder [vehicle 2, target 2, proxim 2]: the header's
{
	Vector3 result(0.0f, 0.0f, 0.0f);	// NAME 2 builder: steering accumulator
	Vector3 arrive = Arrive(vehicle, target, distance);	// NAME 2 builder: arrive steering force
	result += arrive;
	return result;
}

void SteeringClass::Encode(KVEncoderBaseClass *encoder)	// 0x447CC0
{
	encoder->Add_Pointer(0x3FF, "ObstacleTicks", &ObstacleTicks);
	encoder->Add_Pointer(0x3FF, "ObstacleComfort", &ObstacleComfort);
	encoder->Add_Pointer(0x3FF, "SeparationRadius", &SeparationRadius);
	encoder->Add_Pointer(0x3FF, "CollisionTicks", &CollisionTicks);
	encoder->Add_Pointer(0x3FF, "CollisionComfort", &CollisionComfort);
	encoder->Add_Pointer(0x3FF, "UseTerrainAvoid", &UseTerrainAvoid);
	encoder->Add_Pointer(0x3FF, "SlowDist", &SlowDist);
	encoder->Add_Pointer(0x3FF, "FollowUsesPursue", &FollowUsesPursue);
	encoder->Add_Pointer(0x3FF, "FollowPredictArrival", &FollowPredictArrival);
}

// 0x447DD0
SteeringTurnClass::SteeringTurnClass(float yaw, float pitch, float level) :
	MaxYaw(yaw),
	MaxPitch(pitch),
	MaxLevel(level),
	CosYaw(cos(yaw)),
	CosPitch(cos(pitch)),
	CosLevel(cos(level))
{
}

SteeringTurnOutputStruct SteeringTurnClass::Turn(const Vector3 &desired, const SteeringVehicleStruct &vehicle)	// 0x447E20  // NAME 2 builder [vehicle 2]: the header's
{
	Vector3 local;
	Matrix3D::Inverse_Rotate_Vector(vehicle.Transform, vehicle.Velocity + desired, &local);
	local.Normalize();
	float yaw = 0.0f;
	if (local.X < -0.0001f || fabs(local.Y) > 0.0001f) {
		Vector2 flat(local.X, local.Y);
		flat.Normalize();
		yaw = flat.X;
		if (yaw < CosYaw) yaw = MaxYaw;
		else {
			yaw = WWMath::Clamp(yaw, -1.0f, 1.0f);
			yaw = WWMath::Acos(yaw);
		}
		if (flat.Y < 0.0f) yaw = -yaw;
	}
	float pitch = 0.0f;
	if (fabs(desired.Z) > 0.0001f) {
		Vector2 flat(local.X, local.Z);
		flat.Normalize();
		pitch = flat.X;
		if (pitch < CosPitch) pitch = MaxPitch;
		else {
			pitch = WWMath::Clamp(pitch, -1.0f, 1.0f);
			pitch = WWMath::Acos(pitch);
		}
		if (desired.Z > 0.0f) pitch = -pitch;
		if (vehicle.Transform[2][2] < CosLevel && pitch * vehicle.Transform[2][0] < 0.0f) pitch = 0.0f;
	}
	SteeringTurnOutputStruct result;
	result.Pitch = pitch;
	result.Yaw = yaw;
	result.Forward = Vector3::Dot_Product(vehicle.Transform.Get_X_Vector(), desired);
	return result;
}

// 0x448260 / 0x448390: KVEncoderBaseClass::Add_Pointer<float> / <bool>, kv_encoder_base.h's member template
// instanced here (Encode is their first caller in link order)

/*
**	Reconstruction notes (2026-11-13, builder O17)
**
**	* The object: client 0x445740-0x448BD0 (no __FILE__, assert or RTTI names it; PLACEMENT: provisional (D137): a name sorting between main and fp_ita). It
**	  follows main.cpp's object (whose notes put its end at 0x445725) and ends with <string>'s guarded
**	  std::ctype<unsigned short>::id initialiser 0x448BB0 ($E37 here); fp_ita.cpp's object follows (0x448C30's
**	  constructor; its FAIL_IF 'y_axis.Z < 0.0001f' sits in 0x448D00). Objects link in name order, so the
**	  file's name sorts between main\main.cpp and shared\fp_ita.cpp; the flight-path files (fp_ita.cpp,
**	  fp_tt.cpp: 'proxim.Get_Avoidance()') are this code's users, so the client's name is probably an fp_*.cpp
**	  before fp_ita.
**	* Every SteeringClass member and Encode has an incremental-link thunk and no caller in the client: the
**	  steering code is linked but not called (the flight-path code that would call it is not in this object).
**	  The members are thiscall (this's first float, the speed, is all they read) with the Vector3 returned
**	  through a hidden pointer; Predict, Avoid_Obstacles and Avoid_Collisions are always called, never inlined
**	  (client.py callers: 7, 3 and 3 calls), and VC6 keeps them out of line as they are; the rest inline the earlier
**	  behaviours (Pursue = Seek(Predict), 0x445D90 inlined with 500 into 0x447690).
**	* One statement under an if stands on its line without braces, and nothing but blank lines stands between the functions
**	  (hdrs, 2026-12-22): order-fit, the bytes are the same either way. The file creates its own .pch, and braces and lines
**	  from 128 on cost IL: with them WWMath::Inv_Sqrt (wwmath.h) was parsed 524 bytes too early to come between
**	  0x447B30 and Encode as it does in the client (0x447C40; tools/vc6/emitorder.py). Predict's two braced returns are
**	  proven: without the braces it is cheap enough to inline, and the client calls it.
**	* Encode 0x447CC0 names the settings: their initial values are the client's data (SlowDist 100,
**	  ObstacleTicks 180, ObstacleComfort 1.4, CollisionTicks 120, CollisionComfort 1.4, SeparationRadius 100,
**	  FollowPredictArrival and UseTerrainAvoid true, FollowUsesPursue false); UseTerrainAvoid is read nowhere.
**	* The encoder's typed adds 0x448260 (float; kv_encoder.cpp's Add_Vector3_Elements calls it) and 0x448390
**	  (bool; shipcust_desc.cpp's IsMatte and Encode call it) are compiled here, as avatar_desc.cpp's int and char
**	  adds are there: all of them are instances of kv_encoder_base.h's one member template Add_Pointer, COMDATs
**	  in the tail of their first caller's object (N34, 2026-12-05: before, a plain float overload and a bool
**	  Add_Typed defined here out of the class, the same body each; one plain bool overload in the header had
**	  flipped ui_group.cpp's symbol-table sensitive 0x597080 and the send pad, verify 2026-11-13). This object's template instances follow, KVTemplatePairClass<float> / <bool> 0x4484C0-
**	  0x448800, 0x4488B0-0x4489C0, 0x448B10 / 0x448B60, and KVAccessorImplClass<float> / <bool> 0x448640-
**	  0x448870, 0x448960 / 0x448A40, 0x448A70-0x448AE0.
**	* SteeringTurnClass (0x447DD0, 0x447E20): the constructor stores the three angles and cos() of each (the
**	  double result straight into the member); Turn's yaw and pitch come from acos of the clamped cosine.
**	* The PermStringInit static's initialiser 0x448BE0 and its atexit destructor 0x448C10 lie after the guard in
**	  .text but first in the CRT table ([0x448BE0, 0x448BB0] between zero slots): credited by that stretch
**	  (objmatch USE_N4_XCU_ZERO_STRETCH, N4 run 2026-12-02).
*/
