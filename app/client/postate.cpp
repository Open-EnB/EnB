// Earth & Beyond client (reconstruction): app\Client\postate.cpp. Notes at the end of the file.
#include "postate.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/aux_roots_types.h"
#include "..\packets\pkupdate.h"
#include "..\shared\g_assert.h"
#include "sclient.h"
#include "wwmath.h"
#include "rendobj.h"
#include "hermitespline.h"
#include <stdlib.h>
#include "shared/auxdata/delta_numbering.h"
bool Unknown_B9489C = true;		// (0x716400 tests it)  // NAME 1: neutral (D10)
bool Unknown_B9489D = true;		// NAME 1: neutral (D10)
bool Unknown_B9489E = true;		// (the type 4 and 8 updates test it)  // NAME 1: neutral (D10)
bool Unknown_B9489F = true;		// (the update period's lag: 0x716F70)  // NAME 1: neutral (D10)
bool Unknown_B948A0 = true;		// (0x7179A0: continue from Unknown24)  // NAME 1: neutral (D10)
bool Unknown_B948A1 = true;		// (0x7179A0: 0x712DB0 rather than 0x7125F0)  // NAME 1: neutral (D10)
unsigned int State_Blend_Duration;	// 0xBE71D4 (this object's .bss, right after its PermStringInit 0xBE71D0; CLIENT_SET_TIME 52 stores the round trip time in it)  // NAME 2 builder; was State_Blend_Time: order-fit (bssorder: the client puts _PermStringInit 0xBE71D0 before it, 2 variables; a weak tiebreak); (NAME 3), Unknown_BE71D4
extern const float Unknown_B026CC = 150.0f;	// 0xB026CC, before 0xB026D0 in the object's .rdata; nothing in the client reads it  // NAME 1 neutral: never read
const float Unknown_B026D0 = 150.0f;	// (0x716400 squares it)  // NAME 1: neutral (D10)




























PositionalAdapterClass::PositionalAdapterClass(PositionalStateClass *state) :	// NAME 2 builder
	PositionState(state)
{
	G_ASSERT(PositionState);
}

PositionalAdapterClass::~PositionalAdapterClass()
{

	G_ASSERT(PositionState);
	delete PositionState;

}

int PositionalAdapterClass::Get_Type()	// NAME 2 builder
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Type());
}

Matrix3D PositionalAdapterClass::Get_Current_Transform(unsigned int time)
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Current_Transform(time));
}

Vector3 PositionalAdapterClass::Get_Current_Position(unsigned int time)
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Current_Position(time));
}

Vector3 PositionalAdapterClass::Get_Current_Velocity(unsigned int time)
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Current_Velocity(time));
}

Vector3 PositionalAdapterClass::Get_Current_Rotation_Rate(unsigned int time)
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Current_Rotation_Rate(time));
}

ConstantPositionalStateClass::ConstantPositionalStateClass(ConstantPositionalUpdatePacketClass *packet) :
	Transform(packet->Orientation, packet->Position),
	Position(packet->Position)
{
}

void ConstantPositionalStateClass::Update(ConstantPositionalUpdatePacketClass *packet)
{
	Position = packet->Position;
	Transform = Matrix3D(packet->Orientation, packet->Position);
}

Matrix3D Unknown714E10Struct::Get_Transform(unsigned int time)
{
	Vector3 position = Unknown_714F40(time);
	Matrix3D transform = Build_Matrix3D(Orientation);
	transform.Set_Translation(position);
	return(transform);
}

Vector3 Unknown714E10Struct::Unknown_714F40(unsigned int time)
{
	float elapsed = (float)(time - Time);	// NAME 2 builder: the time since Time
	if (elapsed < 1.0f) {
		return(Position);
	}
	return(Position + Velocity * elapsed);
}

Vector3 Unknown714E10Struct::Get_Velocity(unsigned int time)
{
	return(Velocity);
}

void Unknown714E10Struct::Set_Transform(unsigned int time, const Matrix3D &transform)
{
	Position = transform.Get_Translation();
	Set_Orientation(time, Build_Quaternion(transform));
	Time = time;
}

void Unknown714E10Struct::Set_Position(unsigned int time, const Vector3 &position)
{
	Position = position;
	Time = time;
}

void Unknown714E10Struct::Set_Orientation(unsigned int time, const Quaternion &orientation)
{
	Orientation = orientation;
}

void Unknown714E10Struct::Set_Velocity(unsigned int time, const Vector3 &velocity)
{
	Position = Unknown_714F40(time);
	Velocity = velocity;
	Time = time;
}

Vector3 Unknown714E10Struct::Unknown_7151D0(unsigned int time)
{
	float elapsed = (float)(time - Time);	// NAME 2 builder: the time since Time
	if (elapsed < 1.0f) {
		return(Position);
	}
	return(Position + Velocity * elapsed);
}

CRelativePositionalState::CRelativePositionalState(ClientClass *client, int game_id, const Vector3 &offset, const Quaternion &orientation) :  // NAME 2 builder
	Client(client),
	GameID(game_id),
	Offset(offset),
	Orientation(orientation),
	Position(0.0f, 0.0f, 0.0f)
{
}

PositionalStateClass *CRelativePositionalState::Unknown_715360()  // NAME 2 builder
{
	ClientObjectClass *object = Client->Find_Object(GameID);
	if (!object) {
		return(0);
	}
	return(object->PositionalState);
}

Vector3 CRelativePositionalState::Get_Current_Position(unsigned int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Position + Offset);
	}
	Position = state->Get_Current_Position(time);
	return(Position + Offset);
}

Matrix3D CRelativePositionalState::Get_Current_Transform(unsigned int time)
{
	Matrix3D transform = Build_Matrix3D(Orientation);
	transform.Set_Translation(Get_Current_Position(time));
	return(transform);
}

Vector3 CRelativePositionalState::Get_Current_Velocity(unsigned int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(state->Get_Current_Velocity(time));
}

Vector3 CRelativePositionalState::Predict_Position(unsigned int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Position + Offset);
	}
	return(Offset + state->Predict_Position(time));
}

TreePositionalStateClass::TreePositionalStateClass() :  // NAME 2 builder
	Extrap(0)
{
}

TreePositionalStateClass::~TreePositionalStateClass()  // NAME 2 builder
{
	if (Extrap) {
		delete Extrap;
		Extrap = 0;
	}
}

Matrix3D TreePositionalStateClass::Get_Current_Transform(unsigned int time)
{
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Extrap = Extrap->Compact(time);
	Vector3 position;
	Quaternion orientation;
	Extrap->Get_State(time, &position, &orientation, 0, 0, 0, false);
	return(Matrix3D(orientation, position));
}

Vector3 TreePositionalStateClass::Get_Current_Position(unsigned int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Position(time));
}

Vector3 TreePositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Velocity(time));
}

Vector3 TreePositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Rotation_Rate(time));
}

Vector3 TreePositionalStateClass::Get_Current_Desired_Rotation(unsigned int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(Extrap->Get_Desired_Rotation(time));
}

Vector3 TreePositionalStateClass::Predict_Position(unsigned int time)
{
	Vector3 position(0.0f, 0.0f, 0.0f);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap->Get_State(time, &position, 0, 0, 0, 0, true);
	return(position);
}

Matrix3D TreePositionalStateClass::Predict_Transform(unsigned int time)
{
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Vector3 position;
	Quaternion orientation;
	Extrap->Get_State(time, &position, &orientation, 0, 0, 0, true);
	return(Matrix3D(orientation, position));
}

ItemPositionalStateClass::ItemPositionalStateClass(SimplePositionalUpdatePacketClass *packet)  // NAME 2 builder
{
	Extrap = new LinearNode(packet);
}

void ItemPositionalStateClass::Update(SimplePositionalUpdatePacketClass *packet)  // NAME 5 thunk probable; was Unknown_715C20
{
	unsigned int start = packet->TimeStamp;
	unsigned int end = start + 2000;
	Extrap = new LerpNode(Extrap, new LinearNode(packet), start, end);
}

PlanetPositionalStateClass::PlanetPositionalStateClass(PlanetPositionalUpdatePacketClass *packet, ClientClass *client) :
	Client(client)
{
	Extrap = new PlanetNode(packet, Client);
}

void PlanetPositionalStateClass::Update(PlanetPositionalUpdatePacketClass *packet)
{
	delete Extrap;
	Extrap = new PlanetNode(packet, Client);
}

ShipPositionalStateClass::ShipPositionalStateClass(unsigned int time, AdvancedPositionalUpdatePacketClass *packet) :
	UpdatePeriodLerp(time, 0, time + packet->UpdatePeriod * 2, packet->UpdatePeriod),
	IsPlayer(false)
{
	Extrap = new ShipNode(packet);
}

ShipPositionalStateClass::ShipPositionalStateClass(ClientClass *client, FormationPositionalUpdatePacketClass *packet) :
	UpdatePeriodLerp(0, 0, 0, 0),
	IsPlayer(false)
{
	Extrap = new FormationNode(client, packet);
}

void ShipPositionalStateClass::Update(unsigned int time, AdvancedPositionalUpdatePacketClass *packet)
{
	if (Unknown_B9489E) {
		Unknown_30(time, packet);
		unsigned int period = packet->UpdatePeriod;
		if (period != UpdatePeriodLerp.EndValue) {
			unsigned int value = UpdatePeriodLerp.Get(time);
			UpdatePeriodLerp = UnknownLerpStruct(time, value, time + abs((int)(period - value)) * 2, period);
		}
	}
}

void ShipPositionalStateClass::Unknown_716220(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet)
{
	if (Unknown_B9489E) {
		unsigned int time = client->CurrentTime;
		StateNode *next = new FormationNode(client, packet);
		unsigned int end = time + 5000;
		Extrap = new LerpNode(Extrap, next, time, end);
		unsigned int value = UpdatePeriodLerp.Get(time);
		UpdatePeriodLerp = UnknownLerpStruct(time, value, time + value, 0);
	}
}

bool ShipPositionalStateClass::Unknown_716390(AdvancedPositionalUpdatePacketClass *packet, StateNode *extrap, unsigned int time, unsigned int other_time)
{
	if (packet->ImpartedVelocity.Length2() > 0.000001f) {
		return(false);
	}
	return(Unknown_716400(extrap, time, other_time));
}

bool ShipPositionalStateClass::Unknown_716400(StateNode *extrap, unsigned int time, unsigned int other_time)
{
	if (!Unknown_B9489C) {
		return(false);
	}
	Vector3 position(0.0f, 0.0f, 0.0f);
	float speed = 0.0f;
	Extrap->Get_State(time, &position, 0, 0, &speed, 0, true);
	Vector3 other_position(0.0f, 0.0f, 0.0f);
	float other_speed = 0.0f;
	extrap->Get_State(other_time, &other_position, 0, 0, &other_speed, 0, true);
	float distance2 = (position - other_position).Length2();
	if (distance2 < Unknown_B026D0 * Unknown_B026D0) {
		return(false);
	}
	if (other_speed * speed < 0.0f) {
		return(false);
	}
	bool moving = speed > 0.000001f;
	bool other_moving = other_speed > 0.000001f;
	if (moving != other_moving) {
		return(false);
	}
	if (!IsPlayer && distance2 < 1000000.0f) {
		return(false);
	}
	return(true);
}

bool ShipPositionalStateClass::Unknown_7165D0(AdvancedPositionalUpdatePacketClass *packet, StateNode *extrap, unsigned int time, unsigned int other_time)
{
	if (time < packet->TimeStamp) {
		return(false);
	}
	return(Unknown_7166A0(extrap, time, other_time));
}

bool ShipPositionalStateClass::Unknown_7166A0(StateNode *extrap, unsigned int time, unsigned int other_time)
{
	float speed = 0.0f;
	Extrap->Get_State(time, 0, 0, 0, &speed, 0, true);
	float other_speed = 0.0f;
	extrap->Get_State(other_time, 0, 0, 0, &other_speed, 0, true);
	bool moving = speed > 0.000001f;
	bool other_moving = other_speed > 0.000001f;
	if (moving == other_moving) {
		return(true);
	}
	return(false);
}

void ShipPositionalStateClass::Unknown_30(unsigned int time, AdvancedPositionalUpdatePacketClass *packet)
{
	Vector3 position;
	float speed;
	Extrap->Get_State(packet->TimeStamp, &position, 0, 0, &speed, 0, true);
	unsigned int duration;
	if ((position - packet->Position).Length2() > 6250000.0f) {
		duration = 0;
	} else if (!Unknown_B9489F) {
		if (!packet->Is_Moving() && WWMath::Fabs(speed) <= 0.0f) {
			duration = 500;
		} else {
			duration = 5000;
		}
	} else {
		duration = Unknown_38(time);
	}
	Unknown_34(time, packet, duration);
}

void ShipPositionalStateClass::Unknown_34(unsigned int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration)
{
	if (duration == 0) {
		delete Extrap;
		Extrap = new ShipNode(packet);
		return;
	}
	StateNode *next = new ShipNode(packet);	// NAME 2 builder: the node from the packet
	unsigned int lag = Unknown_B9489F ? Unknown_38(time) : 0;
	unsigned int start = (time > packet->TimeStamp) ? time : packet->TimeStamp;	// NAME 2 builder: the blend's start time
	start -= lag;
	unsigned int end = start + duration;
	if (Unknown_716390(packet, next, start, end)) {
		Extrap = new HermiteNode(Extrap, next, start, end);
	} else if (Unknown_7165D0(packet, next, start, end)) {
		Extrap = new LerpNode(Extrap, next, start, end);
	} else {
		Extrap = new StaticLerpNode(Extrap, next, start, end);
	}
}

Vector3 ShipPositionalStateClass::Get_Current_Position(unsigned int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Position(time));
}

Vector3 ShipPositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Velocity(time));
}

Vector3 ShipPositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Compact(time);
	return(Extrap->Get_Rotation_Rate(time));
}

Matrix3D ShipPositionalStateClass::Get_Current_Transform(unsigned int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Extrap = Extrap->Compact(time);
	Vector3 position;
	Quaternion orientation;
	Extrap->Get_State(time, &position, &orientation, 0, 0, 0, false);
	return(Matrix3D(orientation, position));
}

Vector3 ShipPositionalStateClass::Predict_Position(unsigned int time)
{
	time -= Unknown_38(time);
	Vector3 position(0.0f, 0.0f, 0.0f);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap->Get_State(time, &position, 0, 0, 0, 0, true);
	return(position);
}

Matrix3D ShipPositionalStateClass::Predict_Transform(unsigned int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Vector3 position;
	Quaternion orientation;
	Extrap->Get_State(time, &position, &orientation, 0, 0, 0, true);
	return(Matrix3D(orientation, position));
}

unsigned int ShipPositionalStateClass::Unknown_38(unsigned int time)
{
	if (Unknown_B9489F) {
		return(UpdatePeriodLerp.Get(time));
	}
	return(0);
}

AvatarPositionalStateClass::AvatarPositionalStateClass(unsigned int time, AdvancedPositionalUpdatePacketClass *packet) :
	ShipPositionalStateClass(time, packet),
	MovementID(packet->MovementID),
	InputPending(false),
	Unknown24(Extrap)
{
	IsPlayer = true;
}

AvatarPositionalStateClass::AvatarPositionalStateClass(ClientClass *client, FormationPositionalUpdatePacketClass *packet) :
	ShipPositionalStateClass(client, packet),
	MovementID(0),
	InputPending(false),
	Unknown24(0)
{
	IsPlayer = true;
}

void AvatarPositionalStateClass::Unknown_717290(AdvancedPositionalUpdatePacketClass *packet, unsigned int time)
{
	if (Unknown_B9489E) {
		bool moving = packet->Is_Moving();
		Vector3 position;
		float speed;
		Extrap->Get_State(packet->TimeStamp, &position, 0, 0, &speed, 0, true);
		float distance2 = (position - packet->Position).Length2();
		if (distance2 > 6250000.0f) {
			MovementID = packet->MovementID;
			Set_Input_Pending(false);
			Unknown_34(time, packet, 0);
			return;
		}
		bool settled = speed < 0.0001f && !moving && distance2 < 10.0f;
		if (InputPending) {
			if (packet->MovementID < MovementID) {
				return;
			}
			if (packet->MovementID == MovementID && settled) {
				return;
			}
		}
		MovementID = packet->MovementID;
		Set_Input_Pending(false);
		Unknown_34(time, packet, moving ? 2000 : 500);
	}
}

void AvatarPositionalStateClass::Unknown_717400(FormationPositionalUpdatePacketClass *packet, SpaceClientClass *client)
{
	Unknown_716220(client, packet);
	Unknown24 = 0;
}
















































































































































































































































































































































// 0x717430 (the found fields read through DeltaTemplate's inline Get_Value(); the acceleration counted by `if (speed && acceleration)` after the speed block: the client tests speed twice (lea edx / lea ebx / test edx at 0x7176CC) and rereads acceleration at the join 0x717746; the flag at +0x20 stored direct: with its inline setter the function is one inline unit too heavy under Find(AuxDataClass *), whose root converts for Get_Lookup(), and inlines one safe_cast where the client has two)
void AvatarPositionalStateClass::Unknown_717430(Vector2 *zband, AuxDataClass *aux_data, unsigned int time, float *turn, float *tilt, int *move_direction, bool fixed_speed)
{
	int count = 0;
	float turn_rate_value = 0.0f;
	float *turn_rate = 0;
	float tilt_rate_value = 0.0f;
	float *tilt_rate = 0;
	float speed_value = 0.0f;
	float *speed = 0;
	float acceleration_value = 0.0f;
	float *acceleration = 0;
	if (turn) {

		const DeltaTemplate<float> *t = Find_Valid<DeltaTemplate<float> >(aux_data, "MaxTurnRate");  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t) {
			turn_rate_value = -(t->Get_Value() * *turn); turn_rate_value /= 1000.0f;
			turn_rate = &turn_rate_value;
			count = 1;
		}
	}
	if (tilt) {

		const DeltaTemplate<float> *t = Find_Valid<DeltaTemplate<float> >(aux_data, "MaxTiltRate");  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t) {
			tilt_rate_value = -(t->Get_Value() * *tilt); tilt_rate_value /= 1000.0f;
			tilt_rate = &tilt_rate_value;
			count++;
		}
	}
	if (move_direction) {
		
		if (*move_direction == 1) {
			if (fixed_speed) {
				speed_value = 10.0f; speed = &speed_value;
			} else {

				const DeltaTemplate<float> *t = Find_Valid<DeltaTemplate<float> >(aux_data, "MaxSpeed");  // NAME 1 neutral: the field the aux lookup found (named by its type)
				if (t) {
					speed_value = t->Get_Value() / 1000.0f; speed = &speed_value;
				} else {
					
				}
			}
		} else if (*move_direction == -1) {
			if (fixed_speed) {
				speed_value = -10.0f; speed = &speed_value;
			} else {

				const DeltaTemplate<float> *t = Find_Valid<DeltaTemplate<float> >(aux_data, "MinSpeed");  // NAME 1 neutral: the field the aux lookup found (named by its type)
				if (t) {
					speed_value = t->Get_Value() / 1000.0f; speed = &speed_value;
				} else {
					
				}
			}
		} else {
			G_ASSERT(*move_direction == 0);
			speed_value = 0.0f; speed = &speed_value;
		}
		if (speed) {
			

			const DeltaTemplate<float> *t = Find_Valid<DeltaTemplate<float> >(aux_data, "Acceleration");  // NAME 1 neutral: the field the aux lookup found (named by its type)
			if (t) {
				acceleration_value = t->Get_Value() / 1000000.0f;
				acceleration = &acceleration_value;
			}
		}
		if (speed && acceleration) {
			count++;
		}
	}
	if (count == 0) {
		return;
	}
	if (Unknown_B948A0 && Unknown24) {
		StateNode *next = ((ShipNode *)Unknown24)->Unknown_710260();	// NAME 2 builder: the node continued from
		next->Set_Motion(time + (State_Blend_Duration >> 1), speed, acceleration, turn_rate, tilt_rate);
		if (Unknown_B948A1) {
			Extrap = new StaticLerpNode(Extrap, next, time, time + State_Blend_Duration);
		} else {
			Extrap = new LerpNode(Extrap, next, time, time + State_Blend_Duration);
		}
		Unknown24 = next;
	} else {
		Extrap->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	}
	InputPending = true;
	MovementID += count;
}

// 0x7179A0 (the found fields read through Get_Value(); the one inline call after the lookups that puts the AutoLevel find's Cast 0x584FF0 out of line, as the client's, is the flag's setter at the function's last store: exactly one, measured; a second one, or none, loses it)
void AvatarPositionalStateClass::Unknown_7179A0(Vector2 *zband, AuxDataClass *aux_data, unsigned int time, bool level, bool auto_level)
{
	float zero = 0.0f;
	float tilt_rate = 0.0f;
	if (auto_level) {

		const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(aux_data, "AutoLevel");  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t && t->Get_Value()) {

			const DeltaTemplate<float> *r = Find_Valid<DeltaTemplate<float> >(aux_data, "MaxTiltRate");  // NAME 1 neutral: the rate field the aux lookup found
			if (r) {
				tilt_rate = r->Get_Value() / 1000.0f;
			}
		}
	}
	if (Unknown_B948A0 && Unknown24) {
		StateNode *next = ((ShipNode *)Unknown24)->Unknown_710260();	// NAME 2 builder: the node continued from
		if (level) {
			next->Set_Motion(time + (State_Blend_Duration >> 1), 0, 0, &zero, 0);
		}
		if (auto_level) {
			next->End_Tilt(time + (State_Blend_Duration >> 1), tilt_rate);
		}
		if (Unknown_B948A1) {
			Extrap = new StaticLerpNode(Extrap, next, time, time + State_Blend_Duration);
		} else {
			Extrap = new LerpNode(Extrap, next, time, time + State_Blend_Duration);
		}
		Unknown24 = next;
	} else {
		if (level) {
			Extrap->Set_Motion(time, 0, 0, &zero, 0);
		}
		if (auto_level) {
			Extrap->End_Tilt(time, tilt_rate);
		}
	}
	if (level) {
		MovementID++;
	}
	if (auto_level) {
		MovementID++;
	}
	Set_Input_Pending(true);
}

void AvatarPositionalStateClass::Unknown_34(unsigned int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration)
{
	if (duration == 0) {
		delete Extrap;
		Unknown24 = new ShipNode(packet);
		Extrap = Unknown24;
		return;
	}
	unsigned int start = (time > packet->TimeStamp) ? time : packet->TimeStamp;	// NAME 2 builder: the blend's start time
	unsigned int end = start + duration;
	StateNode *next = new ShipNode(packet);	// NAME 2 builder: the node from the packet
	Unknown24 = next;
	if (Unknown_7165D0(packet, next, start, end)) {
		Extrap = new LerpNode(Extrap, next, start, end);
	} else {
		Extrap = new StaticLerpNode(Extrap, next, start, end);
	}
}

unsigned int AvatarPositionalStateClass::Unknown_38(unsigned int time)
{
	return(0);
}


ComponentPositionalStateClass::ComponentPositionalStateClass(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)
{
	Extrap = new ComponentNode(packet, client);
	TractorID = packet->TractorID;
	TractorEffectID = packet->TractorEffectID;
}

void ComponentPositionalStateClass::Unknown_718080(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)
{
	unsigned int start = packet->TimeStamp;
	unsigned int end = start + 250;
	Extrap = new LerpNode(Extrap, new ComponentNode(packet, client), start, end);
	TractorID = packet->TractorID;
	TractorEffectID = packet->TractorEffectID;
}

ClientSideLinearPositionalStateClass::ClientSideLinearPositionalStateClass(Vector3 start, Vector3 end, float speed, unsigned int time, PositionalStateClass *state) :
	Start(start),
	End(end),
	Speed(speed),
	StartTime(time),
	State(state)
{
	Direction = End - Start;
	Direction.Normalize();
}

int ClientSideLinearPositionalStateClass::Get_Type()
{
	return(CLIENT_SIDE_LINEAR);
}

Matrix3D ClientSideLinearPositionalStateClass::Get_Current_Transform(unsigned int time)
{
	Matrix3D transform;
	transform.Obj_Look_At(Get_Current_Position(time), End, 0.0f);
	return(transform);
}

Vector3 ClientSideLinearPositionalStateClass::Get_Current_Position(unsigned int time)
{
	return(Start + (float)(time - StartTime) * Get_Current_Velocity(time));
}

Vector3 ClientSideLinearPositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	return(Speed * Direction);
}

Vector3 ClientSideLinearPositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

ClientSideHermitePositionalStateClass::ClientSideHermitePositionalStateClass(unsigned int start_time, unsigned int end_time, Vector3 start_up, Vector3 end_up, PositionalStateClass *state) :
	StartTime(start_time),
	EndTime(end_time),
	StartUp(start_up),
	EndUp(end_up),
	State(state)
{
	Spline = new HermiteSpline3DClass;
	unsigned int duration = EndTime - StartTime;
	if (!duration) {
		duration = 1;
	}
	Rate = 1.0f / (float)duration;
}

ClientSideHermitePositionalStateClass::~ClientSideHermitePositionalStateClass()
{
	delete Spline;
}

int ClientSideHermitePositionalStateClass::Get_Type()
{
	return(CLIENT_SIDE_HERMITE);
}

// 0x718830 (the dead up.Y / up.Z re-assignments after Slerp and z built per component make VC6 load x.X before up in y's cross product and oolen before z.X / z.Y in z's Normalize, the client's operand orders; y by the out-parameter Cross_Product keeps the client's slots; attempts.py show 0x718830)
Matrix3D ClientSideHermitePositionalStateClass::Get_Current_Transform(unsigned int time)
{
	Vector3 position = Get_Current_Position(time);	// NAME 2 builder: the position now
	Vector3 x = Get_Current_Velocity(time);	// NAME 1 neutral
	x.Normalize();
	float t = (float)(time - StartTime) * Rate;	// NAME 1 neutral
	if (t > 1.0f) {
		t = 1.0f;
	}
	Quaternion up(StartUp.X, StartUp.Y, StartUp.Z, 1.0f);
	Quaternion end_up(EndUp.X, EndUp.Y, EndUp.Z, 1.0f);
	Slerp(up, up, end_up, t); up.Y = up.Y; up.Z = up.Z;
	Vector3 y; Vector3::Cross_Product((const Vector3 &)up, x, &y);
	y.Normalize();
	Vector3 z; z.X = Vector3::Cross_Product_X(x, y); z.Y = Vector3::Cross_Product_Y(x, y); z.Z = Vector3::Cross_Product_Z(x, y);
	z.Normalize();
	Matrix3D transform;
	transform.Set(x, y, z, position);
	return(transform);
}

Vector3 ClientSideHermitePositionalStateClass::Get_Current_Position(unsigned int time)
{
	Vector3 position;
	Spline->Evaluate((float)(time - StartTime) * Rate, &position);
	return(position);
}

Vector3 ClientSideHermitePositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	Vector3 velocity;
	Spline->Evaluate_Derivative((float)(time - StartTime) * Rate, &velocity);
	return(velocity);
}

Vector3 ClientSideHermitePositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

ClientSideProceduralPositionalStateClass::ClientSideProceduralPositionalStateClass(unsigned int time, const Matrix3D &transform, PositionalStateClass *state) :
	State(state),
	Time(time),
	LastTime(time),
	Transform(transform),
	LastTransform(transform)
{
}

int ClientSideProceduralPositionalStateClass::Get_Type()
{
	return(CLIENT_SIDE_PROCEDURAL);
}

Matrix3D ClientSideProceduralPositionalStateClass::Get_Current_Transform(unsigned int time)
{
	return(Transform);
}

Vector3 ClientSideProceduralPositionalStateClass::Get_Current_Position(unsigned int time)
{
	return(Transform.Get_Translation());
}

Vector3 ClientSideProceduralPositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	Vector3 position = Transform.Get_Translation();
	Vector3 last_position = LastTransform.Get_Translation();
	Vector3 velocity(0.0f, 0.0f, 0.0f);
	unsigned int elapsed = Time - LastTime;
	if (elapsed) {
		float scale = 1.0f / (float)elapsed;
		velocity = (position - last_position) * scale;
	}
	return(velocity);
}

Vector3 ClientSideProceduralPositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	Vector3 spin;
	spin.X = Transform.Get_X_Rotation() - LastTransform.Get_X_Rotation();
	spin.Y = Transform.Get_Y_Rotation() - LastTransform.Get_Y_Rotation();
	spin.Z = Transform.Get_Z_Rotation() - LastTransform.Get_Z_Rotation();
	unsigned int elapsed = Time - LastTime;
	if (elapsed) {
		float scale = 1.0f / (float)elapsed;
		spin *= scale;
	}
	return(spin);
}

void ClientSideProceduralPositionalStateClass::Set_Current_Transform(unsigned int time, const Matrix3D &transform)
{
	LastTime = Time;
	LastTransform = Transform;
	Time = time;
	Transform = transform;
}

// (blank lines: type 15 below sits on the client's lines 1422-1457, D25; the functions not rebuilt yet are
// listed in the notes at the end)























































































































































BonePositionalStateClass::BonePositionalStateClass(RenderObjClass *render_object, PositionalStateClass *state, const char *bone_name) :
	RenderObject(render_object),
	BoneIndex(-1)
{
	delete state;
	if (bone_name) {
		G_ASSERT(RenderObject);

		BoneIndex = RenderObject->Get_Bone_Index(bone_name);

		G_ASSERT(BoneIndex > 0);
	}
}

int BonePositionalStateClass::Get_Type()
{
	return(BONE);
}




Matrix3D BonePositionalStateClass::Get_Current_Transform(unsigned int time)
{

	G_ASSERT(RenderObject);
	if (BoneIndex > 0) {
		if (RenderObject->Get_Container()) {
			RenderObject->Get_Container()->Update_Sub_Object_Transforms();
		}
		return(RenderObject->Get_Bone_Transform(BoneIndex));
	}
	return(RenderObject->Get_Transform());
}




Vector3 BonePositionalStateClass::Get_Current_Position(unsigned int time)
{

	G_ASSERT(RenderObject);
	if (BoneIndex > 0) {
		return(RenderObject->Get_Bone_Transform(BoneIndex).Get_Translation());
	}
	return(RenderObject->Get_Transform().Get_Translation());
}

Vector3 BonePositionalStateClass::Get_Current_Velocity(unsigned int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

Vector3 BonePositionalStateClass::Get_Current_Rotation_Rate(unsigned int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

/*
**	Reconstruction notes
**
**	The client's window (tools/re/appfile.py show app\client\postate.cpp): 0x714820 (the file's static
**	PermString) to 0x719700; its asserts sit on the client's lines (D25): the forwarding state's
**	'PositionState' on 53-90, type 4's '*move_direction == 0' on 977, type 15's on 1422-1457.
**	Built: the forwarding state (vtable 0xB026EC), type 1 (0xB02728), the record Unknown714E10Struct
**	(0x714E10-0x7151D0, no callers), type 9 (0xB02764), the extrapolator base (0xB027A0) with types 3
**	(0xB027DC), 5 (0xB02818), 8 (0xB02854), 4 (0xB028A4; its input steps 0x717430 and 0x7179A0 exact, no device left)
**	and 11 (0xB028F0), type 12 (0xB0292C), type 13 (0xB029C0, a HermiteSpline3DClass path; its transform
**	0x718830 exact), type 14 (0xB02A00), type 15 (0xB02A40). Not rebuilt: the statics 0x714820 and
**	after 0x719620, 0x7196C0. extrap.cpp's classes are declared in postate.h only.
*/
