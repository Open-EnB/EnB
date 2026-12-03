// Earth & Beyond client (reconstruction): app\Client\postate.cpp. Notes at the end of the file.
#include "postate.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_roots_types.h"
#include "..\packets\pkupdate.h"
#include "..\shared\g_assert.h"
#include "sclient.h"
#include "wwmath.h"
#include "rendobj.h"
#include "hermitespline.h"
#include <stdlib.h>
#include "..\shared\auxdata\delta_numbering.h"
bool Unknown_B9489C = true;		// (0x716400 tests it)  // NAME 1: neutral (D10)
bool Unknown_B9489D = true;		// NAME 1: neutral (D10)
bool Unknown_B9489E = true;		// (the type 4 and 8 updates test it)  // NAME 1: neutral (D10)
bool Unknown_B9489F = true;		// (the update period's lag: 0x716F70)  // NAME 1: neutral (D10)
bool Unknown_B948A0 = true;		// (0x7179A0: continue from Unknown24)  // NAME 1: neutral (D10)
bool Unknown_B948A1 = true;		// (0x7179A0: 0x712DB0 rather than 0x7125F0)  // NAME 1: neutral (D10)
unsigned int State_Blend_Time;	// (0x7179A0's blend time; .bss, set elsewhere?)  // NAME 3 agree qwen+sonnet; was Unknown_BE71D4: neutral (D10)
const float Unknown_B026D0 = 150.0f;	// (0x716400 squares it)  // NAME 1: neutral (D10)





























ForwardingPositionalStateClass::ForwardingPositionalStateClass(PositionalStateClass *state) :
	PositionState(state)
{
	G_ASSERT(PositionState);
}

ForwardingPositionalStateClass::~ForwardingPositionalStateClass()
{

	G_ASSERT(PositionState);
	delete PositionState;

}

int ForwardingPositionalStateClass::Get_Type()
{
	G_ASSERT(PositionState);
	return(PositionState->Get_Type());
}

Matrix3D ForwardingPositionalStateClass::Unknown_08(int unknown)
{
	G_ASSERT(PositionState);
	return(PositionState->Unknown_08(unknown));
}

Vector3 ForwardingPositionalStateClass::Unknown_0C(int unknown)
{
	G_ASSERT(PositionState);
	return(PositionState->Unknown_0C(unknown));
}

Vector3 ForwardingPositionalStateClass::Unknown_10(int unknown)
{
	G_ASSERT(PositionState);
	return(PositionState->Unknown_10(unknown));
}

Vector3 ForwardingPositionalStateClass::Unknown_14(int unknown)
{
	G_ASSERT(PositionState);
	return(PositionState->Unknown_14(unknown));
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

Matrix3D Unknown714E10Struct::Get_Transform(int time)
{
	Vector3 position = Unknown_714F40(time);
	Matrix3D transform = Build_Matrix3D(Orientation);
	transform.Set_Translation(position);
	return(transform);
}

Vector3 Unknown714E10Struct::Unknown_714F40(int time)
{
	float elapsed = (float)(unsigned int)(time - Time);
	if (elapsed < 1.0f) {
		return(Position);
	}
	return(Position + Velocity * elapsed);
}

Vector3 Unknown714E10Struct::Get_Velocity(int time)
{
	return(Velocity);
}

void Unknown714E10Struct::Set_Transform(int time, const Matrix3D &transform)
{
	Position = transform.Get_Translation();
	Orientation = Build_Quaternion(transform);
	Time = time;
}

void Unknown714E10Struct::Set_Position(int time, const Vector3 &position)
{
	Position = position;
	Time = time;
}

void Unknown714E10Struct::Set_Orientation(int time, const Quaternion &orientation)
{
	Orientation = orientation;
}

void Unknown714E10Struct::Set_Velocity(int time, const Vector3 &velocity)
{
	Position = Unknown_714F40(time);
	Velocity = velocity;
	Time = time;
}

Vector3 Unknown714E10Struct::Unknown_7151D0(int time)
{
	float elapsed = (float)(unsigned int)(time - Time);
	if (elapsed < 1.0f) {
		return(Position);
	}
	return(Position + Velocity * elapsed);
}

RelativePositionalStateClass::RelativePositionalStateClass(ClientClass *client, int game_id, const Vector3 &offset, const Quaternion &orientation) :
	Client(client),
	GameID(game_id),
	Offset(offset),
	Orientation(orientation),
	Position(0.0f, 0.0f, 0.0f)
{
}

PositionalStateClass *RelativePositionalStateClass::Unknown_715360()
{
	ClientObjectClass *object = Client->Find_Object(GameID);
	if (!object) {
		return(0);
	}
	return(object->PositionalState);
}

Vector3 RelativePositionalStateClass::Unknown_0C(int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Position + Offset);
	}
	Position = state->Unknown_0C(time);
	return(Position + Offset);
}

Matrix3D RelativePositionalStateClass::Unknown_08(int time)
{
	Matrix3D transform = Build_Matrix3D(Orientation);
	transform.Set_Translation(Unknown_0C(time));
	return(transform);
}

Vector3 RelativePositionalStateClass::Unknown_10(int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(state->Unknown_10(time));
}

Vector3 RelativePositionalStateClass::Unknown_1C(int time)
{
	PositionalStateClass *state = Unknown_715360();
	if (!state) {
		return(Position + Offset);
	}
	return(Offset + state->Unknown_1C(time));
}

UnknownB027A0Class::UnknownB027A0Class() :
	Extrap(0)
{
}

UnknownB027A0Class::~UnknownB027A0Class()
{
	if (Extrap) {
		delete Extrap;
		Extrap = 0;
	}
}

Matrix3D UnknownB027A0Class::Unknown_08(int time)
{
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Extrap = Extrap->Unknown_28(time);
	Vector3 position;
	Quaternion orientation;
	Extrap->Unknown_1C(time, &position, &orientation, 0, 0, 0, false);
	return(Matrix3D(orientation, position));
}

Vector3 UnknownB027A0Class::Unknown_0C(int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Unknown_04(time));
}

Vector3 UnknownB027A0Class::Unknown_10(int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Get_Velocity(time));
}

Vector3 UnknownB027A0Class::Unknown_14(int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Unknown_14(time));
}

Vector3 UnknownB027A0Class::Unknown_18(int time)
{
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	return(Extrap->Unknown_18(time));
}

Vector3 UnknownB027A0Class::Unknown_1C(int time)
{
	Vector3 position(0.0f, 0.0f, 0.0f);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap->Unknown_1C(time, &position, 0, 0, 0, 0, true);
	return(position);
}

Matrix3D UnknownB027A0Class::Unknown_20(int time)
{
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Vector3 position;
	Quaternion orientation;
	Extrap->Unknown_1C(time, &position, &orientation, 0, 0, 0, true);
	return(Matrix3D(orientation, position));
}

SimplePositionalStateClass::SimplePositionalStateClass(SimplePositionalUpdatePacketClass *packet)
{
	Extrap = new SimpleNodeClass(packet);
}

void SimplePositionalStateClass::Unknown_715C20(SimplePositionalUpdatePacketClass *packet)
{
	unsigned int start = packet->TimeStamp;
	unsigned int end = start + 2000;
	Extrap = new Unknown7125F0Class(Extrap, new SimpleNodeClass(packet), start, end);
}

PlanetPositionalStateClass::PlanetPositionalStateClass(PlanetPositionalUpdatePacketClass *packet, ClientClass *client) :
	Client(client)
{
	Extrap = new PlanetOrbitNodeClass(packet, Client);
}

void PlanetPositionalStateClass::Update(PlanetPositionalUpdatePacketClass *packet)
{
	delete Extrap;
	Extrap = new PlanetOrbitNodeClass(packet, Client);
}

ShipPositionalStateClass::ShipPositionalStateClass(int time, AdvancedPositionalUpdatePacketClass *packet) :
	UpdatePeriodLerp(time, 0, time + packet->UpdatePeriod * 2, packet->UpdatePeriod),
	IsPlayer(false)
{
	Extrap = new AdvancedNodeClass(packet);
}

ShipPositionalStateClass::ShipPositionalStateClass(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet) :
	UpdatePeriodLerp(0, 0, 0, 0),
	IsPlayer(false)
{
	Extrap = new FormationNode(client, packet);
}

void ShipPositionalStateClass::Unknown_716140(int time, AdvancedPositionalUpdatePacketClass *packet)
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
		Extrap = new Unknown7125F0Class(Extrap, next, time, end);
		unsigned int value = UpdatePeriodLerp.Get(time);
		UpdatePeriodLerp = UnknownLerpStruct(time, value, time + value, 0);
	}
}

bool ShipPositionalStateClass::Unknown_716390(AdvancedPositionalUpdatePacketClass *packet, StateNode *extrap, int time, int other_time)
{
	if (packet->ImpartedVelocity.Length2() > 0.000001f) {
		return(false);
	}
	return(Unknown_716400(extrap, time, other_time));
}

bool ShipPositionalStateClass::Unknown_716400(StateNode *extrap, int time, int other_time)
{
	if (!Unknown_B9489C) {
		return(false);
	}
	Vector3 position(0.0f, 0.0f, 0.0f);
	float speed = 0.0f;
	Extrap->Unknown_1C(time, &position, 0, 0, &speed, 0, true);
	Vector3 other_position(0.0f, 0.0f, 0.0f);
	float other_speed = 0.0f;
	extrap->Unknown_1C(other_time, &other_position, 0, 0, &other_speed, 0, true);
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

bool ShipPositionalStateClass::Unknown_7166A0(StateNode *extrap, int time, int other_time)
{
	float speed = 0.0f;
	Extrap->Unknown_1C(time, 0, 0, 0, &speed, 0, true);
	float other_speed = 0.0f;
	extrap->Unknown_1C(other_time, 0, 0, 0, &other_speed, 0, true);
	bool moving = speed > 0.000001f;
	bool other_moving = other_speed > 0.000001f;
	if (moving == other_moving) {
		return(true);
	}
	return(false);
}

void ShipPositionalStateClass::Unknown_30(int time, AdvancedPositionalUpdatePacketClass *packet)
{
	Vector3 position;
	float speed;
	Extrap->Unknown_1C(packet->TimeStamp, &position, 0, 0, &speed, 0, true);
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

void ShipPositionalStateClass::Unknown_34(int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration)
{
	if (duration == 0) {
		delete Extrap;
		Extrap = new AdvancedNodeClass(packet);
		return;
	}
	StateNode *next = new AdvancedNodeClass(packet);
	unsigned int lag = Unknown_B9489F ? Unknown_38(time) : 0;
	unsigned int start = ((unsigned int)time > packet->TimeStamp) ? time : packet->TimeStamp;
	start -= lag;
	unsigned int end = start + duration;
	if (Unknown_716390(packet, next, start, end)) {
		Extrap = new HermiteBlendNodeClass(Extrap, next, start, end);
	} else if (Unknown_7165D0(packet, next, start, end)) {
		Extrap = new Unknown7125F0Class(Extrap, next, start, end);
	} else {
		Extrap = new CachedBlendNodeClass(Extrap, next, start, end);
	}
}

Vector3 ShipPositionalStateClass::Unknown_0C(int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Unknown_04(time));
}

Vector3 ShipPositionalStateClass::Unknown_10(int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Get_Velocity(time));
}

Vector3 ShipPositionalStateClass::Unknown_14(int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap = Extrap->Unknown_28(time);
	return(Extrap->Unknown_14(time));
}

Matrix3D ShipPositionalStateClass::Unknown_08(int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Extrap = Extrap->Unknown_28(time);
	Vector3 position;
	Quaternion orientation;
	Extrap->Unknown_1C(time, &position, &orientation, 0, 0, 0, false);
	return(Matrix3D(orientation, position));
}

Vector3 ShipPositionalStateClass::Unknown_1C(int time)
{
	time -= Unknown_38(time);
	Vector3 position(0.0f, 0.0f, 0.0f);
	if (!Extrap) {
		return(Vector3(0.0f, 0.0f, 0.0f));
	}
	Extrap->Unknown_1C(time, &position, 0, 0, 0, 0, true);
	return(position);
}

Matrix3D ShipPositionalStateClass::Unknown_20(int time)
{
	time -= Unknown_38(time);
	if (!Extrap) {
		return(Matrix3D::Identity);
	}
	Vector3 position;
	Quaternion orientation;
	Extrap->Unknown_1C(time, &position, &orientation, 0, 0, 0, true);
	return(Matrix3D(orientation, position));
}

unsigned int ShipPositionalStateClass::Unknown_38(int time)
{
	if (Unknown_B9489F) {
		return(UpdatePeriodLerp.Get(time));
	}
	return(0);
}

PlayerPositionalStateClass::PlayerPositionalStateClass(int time, AdvancedPositionalUpdatePacketClass *packet) :
	ShipPositionalStateClass(time, packet),
	MovementID(packet->MovementID),
	Unknown20(false),
	Unknown24(Extrap)
{
	IsPlayer = true;
}

PlayerPositionalStateClass::PlayerPositionalStateClass(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet) :
	ShipPositionalStateClass(client, packet),
	MovementID(0),
	Unknown20(false),
	Unknown24(0)
{
	IsPlayer = true;
}

void PlayerPositionalStateClass::Unknown_717290(AdvancedPositionalUpdatePacketClass *packet, int time)
{
	if (Unknown_B9489E) {
		bool moving = packet->Is_Moving();
		Vector3 position;
		float speed;
		Extrap->Unknown_1C(packet->TimeStamp, &position, 0, 0, &speed, 0, true);
		float distance2 = (position - packet->Position).Length2();
		if (distance2 > 6250000.0f) {
			MovementID = packet->MovementID;
			Unknown20 = false;
			Unknown_34(time, packet, 0);
			return;
		}
		bool settled = speed < 0.0001f && !moving && distance2 < 10.0f;
		if (Unknown20) {
			if (packet->MovementID < MovementID) {
				return;
			}
			if (packet->MovementID == MovementID && settled) {
				return;
			}
		}
		MovementID = packet->MovementID;
		Unknown20 = false;
		Unknown_34(time, packet, moving ? 2000 : 500);
	}
}

void PlayerPositionalStateClass::Unknown_717400(FormationPositionalUpdatePacketClass *packet, SpaceClientClass *client)
{
	Unknown_716220(client, packet);
	Unknown24 = 0;
}
















































































































































































































































































































































// 0x717430 (the six dead aux_data->Children.size() after the MaxSpeed find spend the inline budget: the Cast 0x546970 called out of line at the first three lookups, as the client's, 0x7179A0's device; D272)
void PlayerPositionalStateClass::Unknown_717430(Vector2 *zband, DeltaContainer *aux_data, int time, float *turn, float *tilt, int *move_direction, bool fixed_speed)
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
		AuxDataName name("MaxTurnRate");
		DeltaTemplate<float> *t = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, name);  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t) {
			turn_rate_value = -(t->Value * *turn); turn_rate_value *= 0.001f;
			turn_rate = &turn_rate_value;
			count = 1;
		}
	}
	if (tilt) {
		AuxDataName name("MaxTiltRate");
		DeltaTemplate<float> *t = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, name);  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t) {
			tilt_rate_value = -(t->Value * *tilt); tilt_rate_value *= 0.001f;
			tilt_rate = &tilt_rate_value;
			count++;
		}
	}
	if (move_direction) {
		
		if (*move_direction == 1) {
			if (fixed_speed) {
				speed_value = 10.0f; speed = &speed_value;
			} else {
				AuxDataName name("MaxSpeed");
				DeltaTemplate<float> *t = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, name); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size();  // NAME 1 neutral: the field the aux lookup found (named by its type)
				if (t) {
					speed_value = t->Value * 0.001f; speed = &speed_value;
				} else {
					
				}
			}
		} else if (*move_direction == -1) {
			if (fixed_speed) {
				speed_value = -10.0f; speed = &speed_value;
			} else {
				AuxDataName name("MinSpeed");
				DeltaTemplate<float> *t = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, name);  // NAME 1 neutral: the field the aux lookup found (named by its type)
				if (t) {
					speed_value = t->Value * 0.001f; speed = &speed_value;
				} else {
					
				}
			}
		} else {
			G_ASSERT(*move_direction == 0);
			speed_value = 0.0f; speed = &speed_value;
		}
		if (speed) {
			
			AuxDataName name("Acceleration");
			DeltaTemplate<float> *t = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, name);  // NAME 1 neutral: the field the aux lookup found (named by its type)
			if (t) {
				acceleration_value = t->Value * 0.000001f;
				acceleration = &acceleration_value;
			}
			if (acceleration) {
				count++;
			}
		}
	}
	if (count == 0) {
		return;
	}
	if (Unknown_B948A0 && Unknown24) {
		StateNode *next = ((AdvancedNodeClass *)Unknown24)->Unknown_710260();
		next->Set_Motion(time + (State_Blend_Time >> 1), speed, acceleration, turn_rate, tilt_rate);
		if (Unknown_B948A1) {
			Extrap = new CachedBlendNodeClass(Extrap, next, time, time + State_Blend_Time);
		} else {
			Extrap = new Unknown7125F0Class(Extrap, next, time, time + State_Blend_Time);
		}
		Unknown24 = next;
	} else {
		Extrap->Set_Motion(time, speed, acceleration, turn_rate, tilt_rate);
	}
	Unknown20 = true;
	MovementID += count; return; Unknown_Find_Set_Field<DeltaTemplate<float> >(NULL, *(AuxDataName *)&acceleration);	// a dead find (unreachable: no code) takes acceleration's address, so VC6 keeps it in memory untracked: the join after the Acceleration find rereads it and tests (not threaded), and the six rate locals take the client's slots (ui_manu 0x5B6060's device; D272)
}

// 0x7179A0 (the five dead aux_data->Children.size() after the AutoLevel find spend the inline budget: its Cast 0x584FF0 called out of line, as the client's; D272)
void PlayerPositionalStateClass::Unknown_7179A0(Vector2 *zband, DeltaContainer *aux_data, int time, bool level, bool auto_level)
{
	float zero = 0.0f;
	float tilt_rate = 0.0f;
	if (auto_level) {
		AuxDataName name("AutoLevel");
		DeltaTemplate<bool> *t = Unknown_Find_Set_Field<DeltaTemplate<bool> >(aux_data, name); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size(); aux_data->Children.size();  // NAME 1 neutral: the field the aux lookup found (named by its type)
		if (t && t->Value) {
			AuxDataName rate_name("MaxTiltRate");
			DeltaTemplate<float> *r = Unknown_Find_Set_Field<DeltaTemplate<float> >(aux_data, rate_name);  // NAME 1 neutral: the rate field the aux lookup found
			if (r) {
				tilt_rate = r->Value * 0.001f;
			}
		}
	}
	if (Unknown_B948A0 && Unknown24) {
		StateNode *next = ((AdvancedNodeClass *)Unknown24)->Unknown_710260();
		if (level) {
			next->Set_Motion(time + (State_Blend_Time >> 1), 0, 0, &zero, 0);
		}
		if (auto_level) {
			next->End_Tilt(time + (State_Blend_Time >> 1), tilt_rate);
		}
		if (Unknown_B948A1) {
			Extrap = new CachedBlendNodeClass(Extrap, next, time, time + State_Blend_Time);
		} else {
			Extrap = new Unknown7125F0Class(Extrap, next, time, time + State_Blend_Time);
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
	Unknown20 = true;
}

void PlayerPositionalStateClass::Unknown_34(int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration)
{
	if (duration == 0) {
		delete Extrap;
		Unknown24 = new AdvancedNodeClass(packet);
		Extrap = Unknown24;
		return;
	}
	unsigned int start = ((unsigned int)time > packet->TimeStamp) ? time : packet->TimeStamp;
	unsigned int end = start + duration;
	StateNode *next = new AdvancedNodeClass(packet);
	Unknown24 = next;
	if (Unknown_7165D0(packet, next, start, end)) {
		Extrap = new Unknown7125F0Class(Extrap, next, start, end);
	} else {
		Extrap = new CachedBlendNodeClass(Extrap, next, start, end);
	}
}

unsigned int PlayerPositionalStateClass::Unknown_38(int time)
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
	Extrap = new Unknown7125F0Class(Extrap, new ComponentNode(packet, client), start, end);
	TractorID = packet->TractorID;
	TractorEffectID = packet->TractorEffectID;
}

Unknown718160Class::Unknown718160Class(Vector3 start, Vector3 end, float speed, int time, PositionalStateClass *state) :
	Start(start),
	End(end),
	Speed(speed),
	StartTime(time),
	State(state)
{
	Direction = End - Start;
	Direction.Normalize();
}

int Unknown718160Class::Get_Type()
{
	return(12);
}

Matrix3D Unknown718160Class::Unknown_08(int time)
{
	Matrix3D transform;
	transform.Obj_Look_At(Unknown_0C(time), End, 0.0f);
	return(transform);
}

Vector3 Unknown718160Class::Unknown_0C(int time)
{
	return(Start + (float)(unsigned int)(time - StartTime) * Unknown_10(time));
}

Vector3 Unknown718160Class::Unknown_10(int time)
{
	return(Speed * Direction);
}

Vector3 Unknown718160Class::Unknown_14(int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

SplinePositionalStateClass::SplinePositionalStateClass(int start_time, int end_time, Vector3 start_up, Vector3 end_up, PositionalStateClass *state) :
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

SplinePositionalStateClass::~SplinePositionalStateClass()
{
	delete Spline;
}

int SplinePositionalStateClass::Get_Type()
{
	return(13);
}

// 0x718830 (the dead up.Y / up.Z re-assignments after Slerp and z built per component make VC6 load x.X before up in y's cross product and oolen before z.X / z.Y in z's Normalize, the client's operand orders; y by the out-parameter Cross_Product keeps the client's slots; attempts.py show 0x718830)
Matrix3D SplinePositionalStateClass::Unknown_08(int time)
{
	Vector3 position = Unknown_0C(time);
	Vector3 x = Unknown_10(time);
	x.Normalize();
	float t = (float)(unsigned int)(time - StartTime) * Rate;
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

Vector3 SplinePositionalStateClass::Unknown_0C(int time)
{
	Vector3 position;
	Spline->Evaluate((float)(unsigned int)(time - StartTime) * Rate, &position);
	return(position);
}

Vector3 SplinePositionalStateClass::Unknown_10(int time)
{
	Vector3 velocity;
	Spline->Evaluate_Derivative((float)(unsigned int)(time - StartTime) * Rate, &velocity);
	return(velocity);
}

Vector3 SplinePositionalStateClass::Unknown_14(int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

Unknown718D70Class::Unknown718D70Class(int time, const Matrix3D &transform, PositionalStateClass *state) :
	State(state),
	Time(time),
	LastTime(time),
	Transform(transform),
	LastTransform(transform)
{
}

int Unknown718D70Class::Get_Type()
{
	return(CLIENT_SIDE_PROCEDURAL);
}

Matrix3D Unknown718D70Class::Unknown_08(int time)
{
	return(Transform);
}

Vector3 Unknown718D70Class::Unknown_0C(int time)
{
	return(Transform.Get_Translation());
}

Vector3 Unknown718D70Class::Unknown_10(int time)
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

Vector3 Unknown718D70Class::Unknown_14(int time)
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

void Unknown718D70Class::Unknown_30(int time, const Matrix3D &transform)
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
	return(15);
}




Matrix3D BonePositionalStateClass::Unknown_08(int time)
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




Vector3 BonePositionalStateClass::Unknown_0C(int time)
{

	G_ASSERT(RenderObject);
	if (BoneIndex > 0) {
		return(RenderObject->Get_Bone_Transform(BoneIndex).Get_Translation());
	}
	return(RenderObject->Get_Transform().Get_Translation());
}

Vector3 BonePositionalStateClass::Unknown_10(int time)
{
	return(Vector3(0.0f, 0.0f, 0.0f));
}

Vector3 BonePositionalStateClass::Unknown_14(int time)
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
**	(0xB027DC), 5 (0xB02818), 8 (0xB02854), 4 (0xB028A4; its input steps 0x717430 and 0x7179A0 exact by D272 devices)
**	and 11 (0xB028F0), type 12 (0xB0292C), type 13 (0xB029C0, a HermiteSpline3DClass path; its transform
**	0x718830 exact), type 14 (0xB02A00), type 15 (0xB02A40). Not rebuilt: the statics 0x714820 and
**	after 0x719620, 0x7196C0. extrap.cpp's classes are declared in postate.h only.
*/
