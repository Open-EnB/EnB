// Earth & Beyond client (reconstruction): app\Client\extrap.cpp. Notes at the end of the file.
#include "extrap.h"
#include "..\packets\pkupdate.h"
#include "..\shared\g_assert.h"
#include "client.h"
#include "co.h"
#include "sclient.h"
#include <math.h>

#include "..\dbgmgr\dbgmgr.h"




Vector3 StateNode::Get_Position(unsigned int time)
{
	Vector3 position;
	Get_State(time, &position, 0, 0, 0, 0, false);
	return(position);
}


Quaternion StateNode::Get_Orientation(unsigned int time)
{
	Quaternion orientation;
	Get_State(time, 0, &orientation, 0, 0, 0, false);
	return(orientation);
}


Vector3 StateNode::Get_Velocity(unsigned int time)
{
	Vector3 velocity;
	Get_State(time, 0, 0, &velocity, 0, 0, false);
	return(velocity);
}


float StateNode::Get_Speed(unsigned int time)
{
	float speed;
	Get_State(time, 0, 0, 0, &speed, 0, false);
	return(speed);
}


Vector3 StateNode::Get_Rotation_Rate(unsigned int time)
{
	Vector3 rotrate;
	Get_State(time, 0, 0, 0, 0, &rotrate, false);
	return(rotrate);
}























































































































































































void StateNode::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)
{
	G_ASSERT(0);
	Unknown_Debug_Print("Bad function call! StateNode::Set_Motion()");
}



void StateNode::End_Tilt(unsigned int time, float rate)
{
	G_ASSERT(0);
	Unknown_Debug_Printf("Bad function call! StateNode::End_Tilt()");
}


SimpleNodeClass::SimpleNodeClass(SimplePositionalUpdatePacketClass *packet) :
	Time(packet->TimeStamp),
	Position(packet->Position),
	Orientation(packet->Orientation),
	Velocity(packet->Velocity)
{
}


void SimpleNodeClass::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	if (position) {
		*position = Position + Velocity * (float)(int)(time - Time);
	}
	if (orientation) {
		*orientation = Orientation;
	}
	if (velocity) {
		*velocity = Velocity;
	}
	if (speed) {
		*speed = Velocity.Length();
	}
	if (rotrate) {
		rotrate->Set(0.0f, 0.0f, 0.0f);
	}
}


Unknown70F4F0Class::Unknown70F4F0Class() :
	Current(0),
	Unknown08(0),
	Unknown0C(0),
	Unknown10(0)
{
}


Unknown70F4F0Class::~Unknown70F4F0Class()
{
	if (Current) {
		delete Current;
		Current = 0;
	}
	if (Unknown08) {
		delete Unknown08;
		Unknown08 = 0;
	}
	if (Unknown0C) {
		delete Unknown0C;
		Unknown0C = 0;
	}
	if (Unknown10) {
		delete Unknown10;
		Unknown10 = 0;
	}
}


// 0x70F630
void Unknown70F4F0Class::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	Unknown710030Class *motion;
	if (predict) {
		if (Unknown0C != 0 && Unknown0C->Time <= time) motion = Unknown0C;
		else {
			if (Unknown0C) delete Unknown0C;
			Unknown0C = Current->Unknown_0C();
			motion = Unknown0C;
		}
	} else {
		motion = Current;
	}
	unsigned int remainder = (time - motion->Time) % 100;
	if (remainder == 0) {
		motion->Unknown_04(time);
		if (position) {
			*position = motion->Unknown_10()->Get_Translation();




















			G_ASSERT(position->Is_Valid());
		}
		if (orientation) {
			*orientation = Build_Quaternion(*motion->Unknown_10());


			G_ASSERT(orientation->Is_Valid());
		}
		if (velocity) {
			*velocity = motion->Unknown_14() * 0.01f;


			G_ASSERT(velocity->Is_Valid());
		}
		if (speed) {
			*speed = motion->Unknown_18() * 0.01f;


			G_ASSERT(WWMath::Is_Valid_Float(*speed));
		}
		if (rotrate) {
			*rotrate = motion->Unknown_1C() * 0.01f;

			G_ASSERT(rotrate->Is_Valid());
		}
		return;
	}
	unsigned int before = time - remainder; unsigned int after = before + 100;
	motion->Unknown_04(before);
	Unknown710030Class **next = predict ? &Unknown10 : &Unknown08;	// NAME 2 builder: the cached next step
	if (*next == 0 || (*next)->Time != after) {
		if (*next) {
			delete *next;
		}
		*next = motion->Unknown_0C();
		(*next)->Unknown_04(after);
	}
	float t = remainder * 0.01f;
	if (position) {
		Vector3 start_vector = motion->Unknown_10()->Get_Translation();
		Vector3 end_vector = (*next)->Unknown_10()->Get_Translation();
		Vector3::Lerp(start_vector, end_vector, t, position);








		G_ASSERT(position->Is_Valid());
	}
	if (orientation) {
		Quaternion start = Build_Quaternion(*motion->Unknown_10());
		Quaternion end = Build_Quaternion(*(*next)->Unknown_10());
		if (Equal_Within_Epsilon(start, end, 0.0001f)) *orientation = start;
		else Slerp(*orientation, start, end, t);

		G_ASSERT(orientation->Is_Valid());
	}
	if (velocity) {
		Vector3 start_vector = motion->Unknown_14();
		Vector3 end_vector = (*next)->Unknown_14();
		velocity->X = WWMath::Lerp(start_vector.X, end_vector.X, t) * 0.01f; velocity->Y = WWMath::Lerp(start_vector.Y, end_vector.Y, t) * 0.01f; velocity->Z = WWMath::Lerp(start_vector.Z, end_vector.Z, t) * 0.01f;



		G_ASSERT(velocity->Is_Valid());
	}
	if (speed) {
		float start = motion->Unknown_18();
		float end = (*next)->Unknown_18();
		*speed = (start + (end - start) * t) * 0.01f;



		G_ASSERT(WWMath::Is_Valid_Float(*speed));
	}
	if (rotrate) {
		Vector3 start_vector = motion->Unknown_1C();
		Vector3 end_vector = (*next)->Unknown_1C();
		rotrate->X = WWMath::Lerp(start_vector.X, end_vector.X, t) * 0.01f; rotrate->Y = WWMath::Lerp(start_vector.Y, end_vector.Y, t) * 0.01f; rotrate->Z = WWMath::Lerp(start_vector.Z, end_vector.Z, t) * 0.01f;


		G_ASSERT(rotrate->Is_Valid());
	}
}


Vector3 Unknown70F4F0Class::Unknown_18(unsigned int time)
{
	Unknown710030Class *motion = Unknown08;
	if (motion == 0) {
		motion = Current;
	}
	if (motion == 0) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(motion->Unknown_20());
}


Unknown710030Class::Unknown710030Class()
{
}


Unknown710030Class::Unknown710030Class(const Unknown710030Class &other)
{
	Time = other.Time;
}


void Unknown710030Class::Unknown_04(unsigned int time)
{
	while (Time < time) {
		Unknown_08();
	}
}






























































































































































































































































































AdvancedNodeClass::AdvancedNodeClass(AdvancedPositionalUpdatePacketClass *packet)
{
	Current = new AdvancedMotionClass(packet);
	G_ASSERT(Current);
}


AdvancedNodeClass::AdvancedNodeClass()
{
}


StateNode *AdvancedNodeClass::Unknown_710260()
{
	AdvancedNodeClass *node = new AdvancedNodeClass;
	node->Current = Current->Unknown_0C();
	return(node);
}

static inline void Set_Target_Speed(AdvancedMotionClass *motion, float speed) { motion->Unknown3C = speed; }	// NAME 2: what it stores
// Set_Motion and 0x710530: the target speed through an inlined setter (the client's fst Unknown3C before the flag's byte store);
// the negated acceleration in a local keeps the client's fchs and the two branches' merged fmul (-a * 10000 folds into one constant)
void AdvancedNodeClass::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)
{
	AdvancedMotionClass *motion = (AdvancedMotionClass *)Current;
	motion->Unknown_04(time - (time - motion->Time) % 100);
	if (speed && acceleration) {
		Set_Target_Speed(motion, *speed * 100.0f);
		float diff = motion->Unknown3C - motion->Speed;
		motion->Unknown40 = true;
		if (fabs(diff) < 0.0001f) {
			motion->Unknown44 = 0.0f;
			motion->Unknown40 = false;
		} else if (diff > 0.0f) {
			motion->Unknown44 = *acceleration * 10000.0f;
		} else if (diff < 0.0f) {
			float accel = -*acceleration; motion->Unknown44 = accel * 10000.0f;
		}
	}
	if (turn_rate) {
		motion->Unknown50 = *turn_rate * 100.0f;
		motion->Unknown54 = (motion->Unknown50 >= 0.0f) ? 1000.0f : -1000.0f;
		motion->Unknown48 = true;
	}
	if (tilt_rate) {
		motion->Unknown60 = *tilt_rate * 100.0f;
		motion->Unknown64 = (motion->Unknown60 >= 0.0f) ? 1.2217305f : -1.2217305f;
		motion->Unknown58 = true;
	}
}


void AdvancedNodeClass::End_Tilt(unsigned int time, float rate)
{
	AdvancedMotionClass *motion = (AdvancedMotionClass *)Current;
	motion->Unknown_04(time - (time - motion->Time) % 100);
	if (motion->CurrentTilt >= 0.0f) {
		motion->Unknown60 = -rate;
	} else {
		motion->Unknown60 = rate;
	}
	motion->Unknown60 *= 100.0f;
	motion->Unknown58 = true;
	motion->Unknown64 = 0.0f;
}


bool AdvancedNodeClass::Unknown_7104A0()
{
	return(((AdvancedMotionClass *)Current)->Unknown_711490());
}


// 0x710530: the speed block as Set_Motion's; Unknown54 beyond 3 pi takes its magnitude with Unknown50's sign (the client's je to the unnegated store)
AdvancedMotionClass::AdvancedMotionClass(AdvancedPositionalUpdatePacketClass *packet)
{
	Time = packet->TimeStamp;
	Transform = Build_Matrix3D(packet->Orientation);
	Transform.Set_Translation(packet->Position);
	Speed = packet->CurrentSpeed * 100.0f;
	Set_Target_Speed(this, packet->SetSpeed * 100.0f);
	float diff = Unknown3C - Speed;
	Unknown40 = true;
	if (fabs(diff) < 0.0001f) {
		Unknown44 = 0.0f;
		Unknown40 = false;
	} else if (diff > 0.0f) {
		Unknown44 = packet->Acceleration * 10000.0f;
	} else if (diff < 0.0f) {
		float accel = -packet->Acceleration; Unknown44 = accel * 10000.0f;
	}
	Unknown6C = packet->ImpartedVelocity * 100.0f;
	bool imparted = WWMath::Fabs(Unknown6C.X) >= 0.000001f || WWMath::Fabs(Unknown6C.Y) >= 0.000001f || WWMath::Fabs(Unknown6C.Z) >= 0.000001f; if (imparted) {  // NAME 2: what it holds
		ImpartedDecay = (float)pow(0.5, 0.1);
		Unknown68 = true;
	} else {
		ImpartedDecay = 0.0f;
		Unknown68 = false;
	}
	Unknown80 = packet->ImpartedSpin * 100.0f;
	if (fabs(Unknown80) > 0.000001f) {
		Unknown7C = true;
		ImpartedSpinDecay = ImpartedDecay;
	} else {
		ImpartedSpinDecay = 0.0f;
		Unknown7C = false;
	}
	Unknown8C = packet->ImpartedRoll * 100.0f;
	if (fabs(Unknown8C) > 0.000001f) {
		Unknown88 = true;
		Unknown90 = ImpartedDecay * ImpartedDecay;
	} else {
		Unknown90 = 0.0f;
		Unknown88 = false;
	}
	Unknown98 = packet->ImpartedPitch * 100.0f;
	if (fabs(Unknown98) > 0.000001f) {
		Unknown94 = true;
		Unknown9C = ImpartedDecay * ImpartedDecay;
	} else {
		Unknown9C = 0.0f;
		Unknown94 = false;
	}
	CurrentTilt = (float)acos(Transform[2][2]);
	if (Transform[2][0] > 0.0f) {
		CurrentTilt *= -1.0f;
	}
	Unknown60 = packet->RotY * 100.0f;
	Unknown58 = (fabs(Unknown60) > 0.000001f);
	Unknown64 = packet->DesiredY;
	if (fabs(Unknown64) > WWMATH_PI) {
		Unknown64 = (Unknown60 >= 0.0f) ? WWMATH_PI : -WWMATH_PI;
	}
	Unknown50 = packet->RotZ * 100.0f;
	Unknown4C = Transform.Get_Z_Rotation();
	Unknown48 = (fabs(Unknown50) > 0.000001f);
	Unknown54 = packet->DesiredZ;
	if (fabs(Unknown54) > 3.0f * WWMATH_PI) {
		Unknown54 = (Unknown50 < 0.0f) ? -fabs(Unknown54) : fabs(Unknown54);
	}
}


// NOT EXACT: 0x710A20 order: the turn's spill to the stack (the client stores Unknown80 + Unknown50 once in a float slot and reloads it for Unknown4C)
void AdvancedMotionClass::Unknown_08()
{
	Transform.Translate_X(Speed);
	if (Unknown40) {
		Speed += Unknown44;
		if (Unknown44 > 0.0f) {
			Speed = WWMath::Min(Speed, Unknown3C);
		} else {
			Speed = WWMath::Max(Speed, Unknown3C);
		}
	}
	if (Unknown68) {
		Unknown6C *= ImpartedDecay;
		if (WWMath::Fabs(Unknown6C.X) >= 0.000001f || WWMath::Fabs(Unknown6C.Y) >= 0.000001f || WWMath::Fabs(Unknown6C.Z) >= 0.000001f) {
			Transform.Adjust_Translation(Unknown6C);
		} else {
			Unknown68 = false;
		}
	}
	if (Unknown48) {
		float diff = Unknown54 - Unknown4C;
		if (fabs(diff) < fabs(Unknown50)) {
			Unknown50 = diff;
		}
		if (fabs(Unknown50) < 0.000001f) {
			Unknown48 = false;
		}
	}
	if (Unknown7C) {
		Unknown80 *= ImpartedSpinDecay;
		if (fabs(Unknown80) < 0.000001f) {
			Unknown7C = false;
		}
	}
	if (Unknown48 || Unknown7C) {
		Transform.In_Place_Pre_Rotate_Z(Unknown80 + Unknown50);
		Unknown4C += Unknown80 + Unknown50;
	}
	if (Unknown88) {
		float correction = Transform[2][1] / 2048.0f; Unknown8C = Unknown90 * Unknown8C - correction;
		Transform.Rotate_X(Unknown8C);
		if (fabs(Unknown8C) < 0.000001f) {
			Unknown88 = false;
		}
	}
	if (Unknown94) {
		Unknown98 *= Unknown9C;
		Transform.Rotate_Y(Unknown98);
		if (fabs(Unknown98) < 0.000001f) {
			Unknown94 = false;
		}
	}
	if (Unknown58) {
		float diff = Unknown64 - CurrentTilt;
		if (diff * Unknown60 < 0.0f || fabs(diff) < 0.000001f) {
			Unknown60 = 0.0f;
		} else if (fabs(diff) < fabs(Unknown60)) {
			Unknown60 = diff;
		}
		if (fabs(CurrentTilt) > 1.2217305f) {
			if (CurrentTilt * Unknown60 > 0.0f) {
				Unknown60 = 0.0f;
			}
		} else {
			Unknown60 = WWMath::Clamp(Unknown60, -1.2217305f - CurrentTilt, 1.2217305f - CurrentTilt);
		}
		if (fabs(Unknown60) > 0.000001f) {
			Transform.Rotate_Y(Unknown60);
			CurrentTilt += Unknown60;
		} else {
			Unknown58 = false;
		}
	}
	Time += 100;
}


void AdvancedMotionClass::Unknown_711050()
{
	Time -= 100;
	if (Unknown58) {
		Transform.Rotate_Y(-Unknown60);
		CurrentTilt -= Unknown60;
	}
	if (Unknown8C != 0.0f) {
		Transform.Rotate_X(-Unknown8C);
		Unknown8C = (Transform[2][1] * (1.0f / 2048.0f) + Unknown8C) / Unknown90;
	}
	if (Unknown98 != 0.0f) {
		Transform.Rotate_Y(-Unknown98);
		Unknown98 = (Unknown98 - Transform[2][0] * (1.0f / 2048.0f)) / Unknown9C;
	}
	if (Unknown48 || Unknown7C) {
		float turn = Unknown80;
		turn += Unknown50;
		Transform.In_Place_Pre_Rotate_Z(-turn);
		Unknown4C -= turn;
		if (Unknown7C) {
			Unknown80 /= ImpartedSpinDecay;
		}
	}
	if (Unknown68) {
		Transform.Adjust_Translation(-Unknown6C);
		Unknown6C /= ImpartedDecay;
	}
	if (Unknown40) {
		Speed -= Unknown44;
	}
	Transform.Translate_X(-Speed);
}


bool AdvancedMotionClass::Unknown_711490()
{
	if (Unknown6C.Length2() <= 0.000001f && fabs(Unknown44) <= 0.000001f && fabs(Speed) >= 0.000001f && fabs(Unknown3C) >= 0.000001f) {
		return(true);
	}
	return(false);
}


// time >= Time, in this operand order: with Time <= time VC6 folds the else branch's first loop test (0x711520)
void AdvancedMotionClass::Unknown_04(unsigned int time)
{
	if (time >= Time) {
		while (Time < time) {
			Unknown_08();
		}
	} else if (Unknown_711490()) {
		while (Time > time) {
			Unknown_711050();
		}
	}
}


Unknown710030Class *AdvancedMotionClass::Unknown_0C()
{
	return(new AdvancedMotionClass(*this));
}


Matrix3D *AdvancedMotionClass::Unknown_10()
{
	if (!Transform.Is_Orthogonal()) {
		Transform.Re_Orthogonalize();
	}
	return(&Transform);
}


Vector3 AdvancedMotionClass::Unknown_14()
{
	Vector3 forward(Speed, 0.0f, 0.0f);
	return(Build_Quaternion(Transform).Rotate_Vector(forward) + Unknown6C);
}


float AdvancedMotionClass::Unknown_18()
{
	return(Speed);
}


Vector3 AdvancedMotionClass::Unknown_1C()
{
	return(Vector3(0.0f, Unknown60, Unknown50));
}


Vector3 AdvancedMotionClass::Unknown_20()
{
	return(Vector3(0.0f, Unknown64, Unknown54));
}
























































































































HermiteBlendNodeClass::HermiteBlendNodeClass(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time) :
	StartState(start),
	StartTime(start_time),
	EndState(end),
	EndTime(end_time)
{
	G_ASSERT(StartState && EndState);
	G_ASSERT(EndTime >= StartTime);
	Quaternion orientation;
	float start_speed;
	StartState->Get_State(start_time, &Unknown08, &orientation, &Unknown14, &start_speed, 0, true);
	float duration = (float)(EndTime - StartTime);
	Unknown14 *= duration;
	Unknown44 = Build_Matrix3D(orientation);
	Unknown44.Set_Translation(Unknown08);
	float end_speed;
	EndState->Get_State(end_time, &Unknown28, 0, &Unknown34, &end_speed, 0, true);





	G_ASSERT(end_speed * start_speed >= 0.0f);
	if (end_speed < 0.0f) {
		Unknown74 = true;
	} else {
		Unknown74 = false;
	}
	Unknown28 -= Unknown08;
	Unknown34 *= duration;
	Unknown75 = false;
}


StateNode *HermiteBlendNodeClass::Unknown_28(unsigned int time)
{
	if (time >= EndTime) {
		StateNode *end = EndState;
		EndState = 0;
		delete this;
		return(end);
	}
	StartState = StartState->Unknown_28(time);
	return(this);
}


HermiteBlendNodeClass::~HermiteBlendNodeClass()
{
	if (StartState) {
		delete StartState;
		StartState = 0;
	}
	if (EndState) {
		delete EndState;
		EndState = 0;
	}
}

























void HermiteBlendNodeClass::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	unsigned int when = Unknown75 ? StartTime : time;
	if (when <= StartTime) {
		G_ASSERT(StartState);
		StartState->Get_State(when, position, orientation, velocity, speed, rotrate, predict);
		return;
	}


	if (when >= EndTime) {
		G_ASSERT(EndState);
		EndState->Get_State(when, position, orientation, velocity, speed, rotrate, predict);
		return;
	}
	Vector3 point(0.0f, 0.0f, 0.0f);
	Vector3 tangent(0.0f, 0.0f, 0.0f);
	Unknown_712170(when, &point, &tangent);
	if (position) {
		*position = point;
	}
	if (velocity) {
		*velocity = tangent;
	}
	if (orientation) {
		Vector3 target;
		if (Unknown74) {
			target = point - tangent;
		} else {
			target = tangent + point;
		}
		if (tangent.Length2() > 0.0001f) {
			Unknown44.Obj_Look_At(point, target, 0.0f);
		}
		*orientation = Build_Quaternion(Unknown44);
	}
	if (speed) {
		*speed = tangent.Length();
		if (Unknown74) {
			*speed = -*speed;
		}
	}
	if (rotrate) {
		float t = (float)(when - StartTime) / (float)(EndTime - StartTime);
		Vector3 start_rotrate, end_rotrate;
		start_rotrate = StartState->Get_Rotation_Rate(when);
		end_rotrate = EndState->Get_Rotation_Rate(when);
		Vector3::Lerp(start_rotrate, end_rotrate, t, rotrate);
	}
}


Vector3 HermiteBlendNodeClass::Unknown_18(unsigned int time)
{
	StateNode *state = EndState;
	if (state == 0) {
		state = StartState;
	}
	if (state == 0) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(state->Unknown_18(time));
}


void HermiteBlendNodeClass::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)
{
	if (StartState) {
		StartState->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	}
	if (EndState) {
		EndState->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	}
	Restart_Blend(time);
}











// 0x712170
void HermiteBlendNodeClass::Unknown_712170(int time, Vector3 *position, Vector3 *velocity)
{
	G_ASSERT(time >= StartTime && time <= EndTime);
	float t = (float)(time - StartTime) / (float)(EndTime - StartTime);
	float t2 = t * t;
	float t3 = t2 * t;
	if (position) {
		float h = 3.0f * t2 - 2.0f * t3;
		float c = t3 - 2.0f * t2 + t;
		float d = t3 - t2;
		*position = Unknown28 * h + Unknown14 * c + Unknown34 * d + Unknown08;
	}
	if (velocity) {
		float dh = 6.0f * t - 6.0f * t2;
		float dc = 3.0f * t2 - 4.0f * t + 1.0f;
		float dd = 3.0f * t2 - 2.0f * t;
		Vector3 a = Unknown28 * dh;
		Vector3 b = Unknown14 * dc;
		Vector3 c = Unknown34 * dd;
		*velocity = (1.0f / (float)(EndTime - StartTime)) * (b + a + c);
	}
}



















void HermiteBlendNodeClass::Restart_Blend(int time)
{
	Vector3 position;
	Vector3 velocity;
	float start_speed;
	Get_State(time, &position, 0, &velocity, &start_speed, 0, true);
	Unknown08 = position;
	Unknown14 = velocity;
	StartTime = time;
	float duration = (float)(EndTime - time);
	Unknown14 *= duration;
	float end_speed;
	EndState->Get_State(EndTime, &Unknown28, 0, &Unknown34, &end_speed, 0, true);
	G_ASSERT(start_speed * end_speed >= 0.0f);
	Unknown28 -= Unknown08;
	Unknown34 *= duration;
	Unknown75 = true;
}





Unknown7125F0Class::Unknown7125F0Class(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time) :
	StartState(start),
	EndState(end),
	StartTime(start_time),
	EndTime(end_time)
{
	G_ASSERT(StartState && EndState);
	G_ASSERT(EndTime >= StartTime);
}


Unknown7125F0Class::~Unknown7125F0Class()
{
	if (StartState) {
		delete StartState;
		StartState = 0;
	}
	if (EndState) {
		delete EndState;
		EndState = 0;
	}
}









// 0x712780
void Unknown7125F0Class::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	if (time <= StartTime) {
		G_ASSERT(StartState);
		StartState->Get_State(time, position, orientation, velocity, speed, rotrate, predict);
		return;
	}


	if (time >= EndTime) {
		G_ASSERT(EndState);
		EndState->Get_State(time, position, orientation, velocity, speed, rotrate, predict);
		return;
	}




	float start_speed, end_speed;
	Vector3 start_position, start_velocity, start_rotrate;
	Vector3 end_position, end_velocity, end_rotrate;
	Quaternion start_orientation, end_orientation;
	G_ASSERT(StartState && EndState);
	StartState->Get_State(time, position ? &start_position : 0, orientation ? &start_orientation : 0, velocity ? &start_velocity : 0, speed ? &start_speed : 0, rotrate ? &start_rotrate : 0, predict);
	EndState->Get_State(time, position ? &end_position : 0, orientation ? &end_orientation : 0, velocity ? &end_velocity : 0, speed ? &end_speed : 0, rotrate ? &end_rotrate : 0, predict);
	float t = (float)(time - StartTime) / (float)(EndTime - StartTime);
	if (position) {
		Vector3::Lerp(start_position, end_position, t, position);
	}
	if (orientation) {
		if (Equal_Within_Epsilon(start_orientation, end_orientation, 0.0001f)) {
			*orientation = start_orientation;
		} else {
			Slerp(*orientation, start_orientation, end_orientation, t);
		}
	} if (velocity) {
		Vector3::Lerp(start_velocity, end_velocity, t, velocity);
	}
	if (speed) {
		float s0 = end_speed, s1 = end_speed;	// the client lerps EndState's speed to itself: (s - s) * t + s
		*speed = WWMath::Lerp(s0, s1, t);
	}
	if (rotrate) {
		Vector3::Lerp(start_rotrate, end_rotrate, t, rotrate);
	}
}


Vector3 Unknown7125F0Class::Unknown_18(unsigned int time)
{
	StateNode *state = EndState;
	if (state == 0) {
		state = StartState;
	}
	if (state == 0) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(state->Unknown_18(time));
}






void Unknown7125F0Class::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)
{
	G_ASSERT(StartState && EndState);
	StartState->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	EndState->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
}



void Unknown7125F0Class::End_Tilt(unsigned int time, float rate)
{
	G_ASSERT(StartState && EndState);
	StartState->End_Tilt(time, rate);
	EndState->End_Tilt(time, rate);
}


StateNode *Unknown7125F0Class::Unknown_28(unsigned int time)
{
	if (time >= EndTime) {
		StateNode *end = EndState;
		EndState = 0;
		delete this;
		return(end);
	}
	StartState = StartState->Unknown_28(time);
	return(this);
}


CachedBlendNodeClass::CachedBlendNodeClass(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time) :
	Unknown7125F0Class(start, end, start_time, end_time)
{
	Unknown_7132F0(start_time, end_time);
}






















void CachedBlendNodeClass::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	if (time <= StartTime) {
		G_ASSERT(StartState);
		StartState->Get_State(time, position, orientation, velocity, speed, rotrate, predict);
		return;
	}


	if (time >= EndTime) {
		G_ASSERT(EndState);
		EndState->Get_State(time, position, orientation, velocity, speed, rotrate, predict);
		return;
	}
	float t = (float)(time - StartTime) / (float)(EndTime - StartTime);
	if (position) {
		Vector3::Lerp(Start.Position, End.Position, t, position);
	}
	if (orientation) {
		if (Equal_Within_Epsilon(Start.Orientation, End.Orientation, 0.0001f)) {
			*orientation = Start.Orientation;
		} else {
			Slerp(*orientation, Start.Orientation, End.Orientation, t);
		}
	}
	if (velocity) {
		Vector3::Lerp(Start.Velocity, End.Velocity, t, velocity);
	}
	if (speed) {
		*speed = WWMath::Lerp(Start.Speed, End.Speed, t);
	}
	if (rotrate) {
		Vector3::Lerp(Start.RotationRate, End.RotationRate, t, rotrate);
	}
}


Vector3 CachedBlendNodeClass::Unknown_18(unsigned int time)
{
	StateNode *state = EndState;
	if (state == 0) {
		state = StartState;
	}
	if (state == 0) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(state->Unknown_18(time));
}


void CachedBlendNodeClass::Unknown_7132F0(unsigned int start_time, unsigned int end_time)
{
	Get_State(start_time, &Start.Position, &Start.Orientation, &Start.Velocity, &Start.Speed, &Start.RotationRate, true);
	Get_State(end_time, &End.Position, &End.Orientation, &End.Velocity, &End.Speed, &End.RotationRate, true);
	StartTime = start_time;
	EndTime = end_time;
}


void CachedBlendNodeClass::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)
{
	Unknown7125F0Class::Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	Unknown_7132F0(time, EndTime);
}


void CachedBlendNodeClass::End_Tilt(unsigned int time, float rate)
{
	Unknown7125F0Class::End_Tilt(time, rate);
	Unknown_7132F0(time, EndTime);
}


PlanetOrbitNodeClass::PlanetOrbitNodeClass(PlanetPositionalUpdatePacketClass *packet, ClientClass *client) :
	Time(packet->TimeStamp),
	Client(client),
	Unknown0C(packet->Position),
	OrbitID(packet->OrbitID),
	OrbitDistance(packet->OrbitDist),
	OrbitAngle(packet->OrbitAngle),
	OrbitRate(packet->OrbitRate),
	RotateAngle(packet->RotateAngle),
	RotateRate(packet->RotateRate),
	TiltAngle(packet->TiltAngle)
{
}


// NOT EXACT: 0x713670 register (residue 6, rows 274/274; center / point declared before transform; Translate(Vector3(OrbitDist, 0, 0)) spends the budget so Rotate_Z(-angle) goes out of line (0x577940) as the client; left: x87 operand order in Rotate_Z)
void PlanetOrbitNodeClass::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	float dt = (float)(time - Time);
	Vector3 center(0.0f, 0.0f, 0.0f);
	Vector3 point(0.0f, 0.0f, 0.0f);
	Matrix3D transform = Matrix3D::Identity;
	if (position || velocity) {
		ClientObjectClass *object;
		if (OrbitID == 0 || (object = Client->Find_Object(OrbitID)) == 0) {
			point = Unknown0C;
		} else {
			center = object->PositionalState->Predict_Position(time);
			float angle = dt * OrbitRate + OrbitAngle;
			transform.Translate(center);
			transform.Rotate_Z(angle);
			transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f));
			transform.Rotate_Z(-angle);
			point = transform.Get_Translation();
		}
		if (!predict) {
			Unknown0C = point;
		}
		if (position) {
			*position = point;
		}
	}
	if (orientation) {
		transform.Rotate_X(TiltAngle);
		transform.Rotate_Z(dt * RotateRate + RotateAngle);
		*orientation = Build_Quaternion(transform);
	}
	if (velocity) {
		float x = center.X - point.X;
		float y = center.Y - point.Y; Vector3 v;
		if (OrbitRate > 0.0f) {
			v.Set(-y, x, 0.0f);
		} else {
			v.Set(y, -x, 0.0f);
		}
		*velocity = v * OrbitRate;
	}
	if (speed) {
		*speed = OrbitRate * OrbitDistance;
	}
	if (rotrate) {
		rotrate->Set(0.0f, 0.0f, 0.0f);
	}
}


bool PlanetOrbitNodeClass::Get_Orbit_Center(int time, int unknown, Vector3 *result)
{
	if (OrbitID == 0) {
		return(false);
	}
	ClientObjectClass *object = Client->Find_Object(OrbitID);
	if (object == 0) {
		return(false);
	}
	*result = object->PositionalState->Predict_Position(time);
	return(true);
}
































































Unknown713B00Class::Unknown713B00Class(StateNode *state, int offset) :
	State(state),
	Offset(offset)
{
	G_ASSERT(State);
}


Unknown713B00Class::~Unknown713B00Class()
{
	delete State;
}


void Unknown713B00Class::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	State->Get_State(time - Offset, position, orientation, velocity, speed, rotrate, predict);
}


ComponentNode::ComponentNode(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)
{
	Current = new ComponentMotionClass(packet, client);
}


// NOT EXACT: 0x713D70 scheduling: the epilogue's load of the saved EH link comes after `pop edi` in the client, before the last stores here
ComponentMotionClass::ComponentMotionClass(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)
{
	Time = packet->TimeStamp;
	Transform = Build_Matrix3D(packet->Orientation);
	Transform.Set_Translation(packet->Position);
	TractorSpeed = packet->TractorSpeed * 0.1f;
	Velocity = packet->Velocity * 0.1f;
	ImpartedDecay = packet->ImpartedDecay * 0.1f;
	TractorID = packet->TractorID;
	Client = client;
}


Vector3 ComponentMotionClass::Unknown_1C()
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}


ComponentMotionClass::ComponentMotionClass(const ComponentMotionClass &other) :
	Unknown710030Class(other)
{
	Transform = other.Transform;
	Velocity = other.Velocity;
	ImpartedDecay = other.ImpartedDecay;
	TractorSpeed = other.TractorSpeed;
	TractorID = other.TractorID;
	Client = other.Client;
}


Unknown710030Class *ComponentMotionClass::Unknown_0C()
{
	return(new ComponentMotionClass(*this));
}


static inline float Negate_Float(float x) { return(-x); }	// device (D302): inline-helper, holds 0x7140E0	// NAME 2 [x 1]: 0x7140E0's fchs right after the speed's fld (an inline layer; -x schedules it after the leas)
bool ComponentMotionClass::Get_Tractor_Pull(Vector3 *result)
{
	if (TractorID) {
		ClientObjectClass *object = Client->Find_Object(TractorID);
		if (object) {
			PositionalStateClass *state = object->PositionalState;
			if (state) {
				Matrix3D look;
				PositionalStateClass *const &s = state; look.Look_At(Transform.Get_Translation(), s->Predict_Position(Time), 0.0f);	// the slot reference: the client's translation stores below the roll push and the Time / vtable loads  // NAME 1 neutral
				*result = look.Rotate_Vector(Vector3(0.0f, 0.0f, Negate_Float(TractorSpeed)));
				return(true);
			}
		}
	}
	return(false);
}


void ComponentMotionClass::Unknown_08()
{
	Transform.Adjust_Translation(Unknown_14());
	Velocity *= ImpartedDecay;
	Time += 100;
}


Matrix3D *ComponentMotionClass::Unknown_10()
{
	return(&Transform);
}


float ComponentMotionClass::Unknown_18()
{
	return(Unknown_14().Length());
}


Vector3 ComponentMotionClass::Unknown_14()
{
	Vector3 tractor;
	if (Get_Tractor_Pull(&tractor)) {
		return(tractor + Velocity);
	}
	return(Velocity);
}


FormationNode::FormationNode(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet) :
	Client(client),
	LeaderID(packet->LeaderID),
	Offset(packet->Offset),
	Unknown18(true)
{
}


// 0x714410
void FormationNode::Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict)
{
	ClientObjectClass *leader = Client->Find_Object(LeaderID);
	if (leader == 0) {
		if (position) {
			*position = Unknown18.Get_Translation();
		}
		if (orientation) {
			*orientation = Build_Quaternion(Unknown18);
		}
		if (velocity) {
			velocity->Set(0.0f, 0.0f, 0.0f);
		}
		if (speed) {
			*speed = 0.0f;
		}
		if (rotrate) {
			rotrate->Set(0.0f, 0.0f, 0.0f);
		}
		return;
	}
	PositionalStateClass *state = leader->PositionalState;
	if (position || orientation) {
		Matrix3D transform = predict ? state->Predict_Transform(time) : state->Get_Current_Transform(time);	// NAME 2 builder: the leader's transform
		if (position) {
			Vector3 tmp;
			const Vector3 *in = &Offset;
			if (position == in) {
				tmp = *in;
				in = &tmp;
			}
			float x = transform[0][0] * in->X;
			x += transform[0][2] * in->Z;
			x += transform[0][1] * in->Y;
			position->X = x;
			position->Y = (transform[1][2] * in->Z + transform[1][1] * in->Y) + transform[1][0] * in->X;
			position->Z = (transform[2][2] * in->Z + transform[2][1] * in->Y) + transform[2][0] * in->X;
			*position += transform.Get_Translation();
		}
		if (orientation) {
			*orientation = Build_Quaternion(transform);
		}
	}
	if (velocity || speed) {
		Vector3 move = state->Get_Current_Velocity(Client->CurrentTime);	// NAME 2 builder: the leader's velocity
		if (velocity) {
			*velocity = move;
		}
		if (speed) {
			*speed = move.Length2();
		}
	}
	if (rotrate) {
		*rotrate = state->Get_Current_Rotation_Rate(Client->CurrentTime);
	}
}

/*
**	Reconstruction notes (EX1, 2026-10-28)
**
**	client.exe 0x70F040-0x714810: the state nodes postate.cpp's positional states keep. The object ends with
**	<string>'s guarded static (0x7147F0, std::ctype<unsigned short>::id); postate.cpp starts at 0x714820.
**	The asserts sit on the client's lines (D25): 238 / 246 (the base's Set_Motion / End_Tilt), 349-372 and
**	399-433 (0x70F630), 757 (0x710110), 1198-1214 (0x7119B0), 1279 / 1286 (0x711D60), 1364 (0x712170),
**	1416 (0x712480), 1432-1433 (0x7125F0, inlined in 0x712DB0), 1461-1480 (0x712780), 1525 / 1534
**	(0x712C60 / 0x712CF0, inlined in 0x713370 / 0x713450), 1583 / 1590 (0x712FA0), 1799 (0x713B00).
**	Every function of the window is written; the not-exact ones say why above them (docs/data/not-exact.md).
**	Forms that mattered: WW's Equal_Within_Epsilon before Slerp, In_Place_Pre_Rotate_Z for the turn,
**	`float turn = Unknown80; turn += Unknown50;`, WWMath::Min / Max for the speed, assignment (not
**	initialisation) of returned Vectors where the client copies them, end_time (the parameter) in 0x7119B0.
*/
