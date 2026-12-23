// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\postate.h (name assumed from postate.cpp)
**
**	postate.cpp's positional states: the object at ClientObjectClass +0x98 (co.h) that the positional
**	packets replace or update (cpacket.cpp) and that the object's slot +0x28 0x6F4610 asks for its
**	Matrix3D at the client's clock (docs/packet-flow.md section 2.5). Declared from the constructors
**	and the vtables (0xB026EC-0xB02A40). Names: D10, D24, D56.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __POSTATE_H  // NAME 2 d24 [postate.h]: header name assumed from the client's postate.cpp
#define __POSTATE_H

#include "vector3.h"
#include "matrix3d.h"
#include "quat.h"
#include "co.h"
#include "extrap.h"

class ClientClass;
class ConstantPositionalUpdatePacketClass;
class SimplePositionalUpdatePacketClass;
class PlanetPositionalUpdatePacketClass;
class ComponentPositionalUpdatePacketClass;
class AdvancedPositionalUpdatePacketClass;
class FormationPositionalUpdatePacketClass;
class SpaceClientClass;



// A state that forwards every slot to a second one (vtable 0xB026EC; no constructor call found in the client)
class PositionalAdapterClass : public PositionalStateClass	// NAME 5 thunk confirmed: combosearch 8 of 9 sure slots, 7e-20 expected false; was ForwardingPositionalStateClass, UnknownB026ECClass
{
public:
	PositionalAdapterClass(PositionalStateClass *state);	// 0x714870  // NAME 1 [state]: neutral
	virtual ~PositionalAdapterClass();				// 0x714940 (scalar deleting 0x714910)  // NAME 2 builder
	virtual int Get_Type();					// 0x7149D0
	virtual Matrix3D Get_Current_Transform(unsigned int time);	// 0x714A10  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);	// 0x714A60  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);	// 0x714AB0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);	// 0x714B00  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's

	PositionalStateClass *PositionState;				// +0x04  // NAME 5 assert: postate.cpp l.53
};

// Type 1, CONSTANT_POSITIONAL_UPDATE 64's state (vtable 0xB02728, 0x40 bytes): a fixed transform
class ConstantPositionalStateClass : public PositionalStateClass  // NAME 5 thunk confirmed
{
public:
	ConstantPositionalStateClass(ConstantPositionalUpdatePacketClass *packet);	// 0x714B50  // NAME 1 [packet]: what the handler passes
	void Update(ConstantPositionalUpdatePacketClass *packet);	// 0x714D50	// NAME 5 thunk probable [packet 1]; was Unknown_714D50

	virtual int Get_Type() { return(CONSTANT); }									// +0x04 0x714BE0  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time) { return(Transform); }			// +0x08 0x714C00  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time) { return(Position); }			// +0x0C 0x714C70  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x10 0x714CA0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x14 0x714CD0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's

	Matrix3D Transform;		// +0x04 (the packet's orientation and position)  // NAME 2: what it holds
	Vector3 Position;		// +0x34 (the packet's position)  // NAME 2: what it holds
};

// The base of the states that keep an extrap.cpp object (vtable 0xB027A0, 8 bytes): every slot asks it
class TreePositionalStateClass : public PositionalStateClass  // NAME 5 thunk confirmed; was UnknownB027A0Class
{
public:
	TreePositionalStateClass();  // NAME 2 builder: 0x715620 (inlined in the derived constructors)
	virtual ~TreePositionalStateClass();  // NAME 2 builder: 0x715670 (inlined in the derived destructors)

	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x7156F0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x715800  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x715850  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x7158A0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's
	virtual Vector3 Get_Current_Desired_Rotation(unsigned int time);		// +0x18 0x7158F0  // NAME 5 thunk probable [time 2 builder]; was Unknown_18: the base's note; unsigned as its family
	virtual Vector3 Predict_Position(unsigned int time);		// +0x1C 0x715930  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_1C: the base's
	virtual Matrix3D Predict_Transform(unsigned int time);		// +0x20 0x7159C0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_20: the base's

	StateNode *Extrap;						// +0x04  // NAME 2: an extrap.cpp object
};

// Type 3, SIMPLE_POSITIONAL_UPDATE 8's state (vtable 0xB027DC, 8 bytes)
class ItemPositionalStateClass : public TreePositionalStateClass  // NAME 5 thunk confirmed; was SimplePositionalStateClass
{
public:
	ItemPositionalStateClass(SimplePositionalUpdatePacketClass *packet);	// 0x715AB0  // NAME 1 [packet, ItemPositionalStateClass 2]: what the handler passes
	void Update(SimplePositionalUpdatePacketClass *packet);	// 0x715C20  // NAME 5 thunk probable [packet]; was Unknown_715C20

	virtual int Get_Type() { return(SIMPLE); }		// +0x04 0x715B50  // NAME 5 assert: the base's
};

// Type 5, PLANET_POSITIONAL_UPDATE 63's state (vtable 0xB02818, 0x0C bytes)
class PlanetPositionalStateClass : public TreePositionalStateClass  // NAME 5 thunk confirmed
{
public:
	PlanetPositionalStateClass(PlanetPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x715CF0  // NAME 1 [packet, client]: what the handler passes
	void Update(PlanetPositionalUpdatePacketClass *packet);	// 0x715E60	// NAME 5 thunk probable [packet 1]; was Unknown_715E60

	virtual int Get_Type() { return(PLANET); }		// +0x04 0x715D90  // NAME 5 assert: the base's

	ClientClass *Client;						// +0x08  // NAME 2: what the handler passes
};

// Type 11, COMPONENT_POSITIONAL_UPDATE 70's state (vtable 0xB028F0, 0x10 bytes)
class ComponentPositionalStateClass : public TreePositionalStateClass	// NAME 3 agree qwen+sonnet; was Unknown717EF0Class: neutral (D10)
{
public:
	ComponentPositionalStateClass(ComponentPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x717EF0  // NAME 1 [packet, client]: what the handler passes
	void Unknown_718080(ComponentPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x718080  // NAME 1 [packet, client]: what the handler passes

	virtual int Get_Type() { return(COMPONENT); }	// +0x04 0x717FB0  // NAME 5 assert: the base's

	int TractorID;								// +0x08 (the packet's)  // NAME 3 agree qwen+sonnet: the packet's TractorID
	int TractorEffectID;						// +0x0C (the packet's)  // NAME 3 agree qwen+sonnet: the packet's TractorEffectID
};

// A value moving linearly from StartValue at StartTime to EndValue at EndTime (types 4 and 8 keep the
// packets' update period in one, 0x716F70)
struct UnknownLerpStruct	// NAME 1: neutral (D10)
{
	UnknownLerpStruct(unsigned int start_time, unsigned int start_value, unsigned int end_time, unsigned int end_value) :
		StartTime(start_time), StartValue(start_value), EndTime(end_time), EndValue(end_value) {}  // NAME 2 [start_time, start_value, end_time, end_value]: the members

	unsigned int Get(unsigned int time)	// (inline in 0x716140, 0x716220, 0x716F70)  // NAME 2 [Get, time]: what it does
	{
		if (time <= StartTime) {
			return(StartValue);
		}
		if (time >= EndTime) {
			return(EndValue);
		}
		return(StartValue + (int)((float)(time - StartTime) / (float)(EndTime - StartTime) * (int)(EndValue - StartValue)));
	}

	void Change(unsigned int time, unsigned int value);	// (inline in 0x716140: from the value at that time, 2 ms a unit)  // NAME 1 neutral [Change 2 builder, time 2 builder, value 2 builder]: what it does

	unsigned int StartTime;		// +0x00  // NAME 2: what it holds
	unsigned int StartValue;	// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	unsigned int EndTime;		// +0x08  // NAME 2: what it holds
	unsigned int EndValue;		// +0x0C  // NAME 3 agree qwen+sonnet: what it holds
};
inline void UnknownLerpStruct::Change(unsigned int time, unsigned int value)
{
	unsigned int current = Get(time);
	StartTime = time;
	StartValue = current;
	EndTime = time + abs((int)(value - current)) * 2;
	EndValue = value;
}

// Type 8, ADVANCED_POSITIONAL_UPDATE 62's state for the other objects (vtable 0xB02854, 0x1C bytes);
// FORMATION_POSITIONAL_UPDATE 65 makes it too
class ShipPositionalStateClass : public TreePositionalStateClass  // NAME 5 thunk confirmed
{
public:
	ShipPositionalStateClass(unsigned int time, AdvancedPositionalUpdatePacketClass *packet);	// 0x715EF0  // NAME 5 thunk confirmed [time 2 builder, packet 1 neutral]: the unsigned time: the constructor is on the thunk order only so (bucket 4134 between 4132 and 4138; int gives 8121); what the handler passes
	ShipPositionalStateClass(ClientClass *client, FormationPositionalUpdatePacketClass *packet);	// 0x716080  // NAME 5 thunk probable [client, packet]: what the handler passes: ctors take ClientClass *, 3 of 70 slots, chance 9.6e-7 (S2)
	void Update(unsigned int time, AdvancedPositionalUpdatePacketClass *packet);	// 0x716140  // NAME 5 thunk probable [time 2 builder, packet 1 neutral]; was Unknown_716140: hits with the unsigned time (2 forms tried, chance 0.0007; AP2, run 2026-12-04); what the handler passes
	void Unknown_716220(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet);	// 0x716220  // NAME 1 [client, packet]: what the handler passes
	bool Unknown_716390(AdvancedPositionalUpdatePacketClass *packet, StateNode *extrap, unsigned int time, unsigned int other_time);	// 0x716390  // NAME 1 neutral [packet 1 neutral, extrap 1 neutral, time 2 builder, other_time 2 builder]: neutral
	bool Unknown_716400(StateNode *extrap, unsigned int time, unsigned int other_time);	// 0x716400  // NAME 1 neutral [extrap 1 neutral, time 2 builder, other_time 2 builder]: neutral
	bool Unknown_7165D0(AdvancedPositionalUpdatePacketClass *packet, StateNode *extrap, unsigned int time, unsigned int other_time);	// 0x7165D0  // NAME 1 neutral [packet 1 neutral, extrap 1 neutral, time 2 builder, other_time 2 builder]: neutral
	bool Unknown_7166A0(StateNode *extrap, unsigned int time, unsigned int other_time);	// 0x7166A0  // NAME 1 neutral [extrap 1 neutral, time 2 builder, other_time 2 builder]: neutral

	virtual int Get_Type() { return(SHIP); }		// +0x04 0x715FB0  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x716CA0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x716B50  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x716BC0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x716C30  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's
	virtual Vector3 Predict_Position(unsigned int time);		// +0x1C 0x716DC0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_1C: the base's
	virtual Matrix3D Predict_Transform(unsigned int time);		// +0x20 0x716E60  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_20: the base's
	virtual void Unknown_30(unsigned int time, AdvancedPositionalUpdatePacketClass *packet);	// +0x30 0x716760  // NAME 1 neutral [time 2 builder, packet 1 neutral]: what 0x716140 passes
	virtual void Unknown_34(unsigned int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration);	// +0x34 0x7168A0  // NAME 1 neutral [time 2 builder, packet 1 neutral, duration 1 neutral]: neutral (0, 500 or 5000)
	virtual unsigned int Unknown_38(unsigned int time);	// +0x38 0x716F70 (the update period at that time)  // NAME 1 neutral [time 2 builder]: as Unknown_08's

	UnknownLerpStruct UpdatePeriodLerp;					// +0x08 (0 to the packets' UpdatePeriod)  // NAME 3 agree qwen+sonnet; was Period: what it holds
	bool IsPlayer;								// +0x18 (true in type 4)	// NAME 3 agree qwen+sonnet; was Unknown18
};

// Type 4, ADVANCED_POSITIONAL_UPDATE 62's state for the player's own object (vtable 0xB028A4, 0x28 bytes)
class AvatarPositionalStateClass : public ShipPositionalStateClass	// NAME 5 thunk A; was PlayerPositionalStateClass: its constructors, destructors and attested virtuals land in their thunk slots under this name, 3 of 6 slots (classtest.py, AP2, run 2026-12-04)
{
public:
	AvatarPositionalStateClass(unsigned int time, AdvancedPositionalUpdatePacketClass *packet);	// 0x717010  // NAME 2 builder [time 2 builder, packet 1 neutral]: what the handler passes
	AvatarPositionalStateClass(ClientClass *client, FormationPositionalUpdatePacketClass *packet);	// 0x7171C0  // NAME 5 thunk probable [client, packet]: what the handler passes: ctors take ClientClass *, 3 of 70 slots, chance 9.6e-7 (S2)
	void Unknown_717290(AdvancedPositionalUpdatePacketClass *packet, unsigned int time);	// 0x717290  // NAME 1 neutral [packet 1 neutral, time 2 builder]: what the handler passes
	void Unknown_717400(FormationPositionalUpdatePacketClass *packet, SpaceClientClass *client);	// 0x717400  // NAME 1 neutral [packet 1, client 1]: what the handler passes
	void Unknown_717430(Vector2 *zband, AuxDataClass *aux_data, unsigned int time, float *turn, float *tilt, int *move_direction, bool fixed_speed);	// 0x717430 (sclient.cpp's input; '*move_direction == 0' on line 977)  // NAME 1 neutral [zband 2, aux_data 1, time 1, turn 1, tilt 1, move_direction 5 assert, fixed_speed 1]: sclient.cpp passes &ZBand (unread); '*move_direction == 0' is the client's assert
	void Unknown_7179A0(Vector2 *zband, AuxDataClass *aux_data, unsigned int time, bool level, bool auto_level);	// 0x7179A0 (sclient.cpp's input: 0x745B20 ...)  // NAME 1 neutral [zband 2, aux_data 1, time 1, level 1, auto_level 1]: sclient.cpp passes &ZBand (unread)

	virtual int Get_Type() { return(AVATAR); }		// +0x04 0x7170F0  // NAME 5 assert: the base's
	virtual void Unknown_34(unsigned int time, AdvancedPositionalUpdatePacketClass *packet, unsigned int duration);	// +0x34 0x717CC0  // NAME 1 neutral [time 2 builder, packet 1 neutral, duration 1 neutral]: as the base's
	virtual unsigned int Unknown_38(unsigned int time);	// +0x38 0x717ED0 (0)  // NAME 1 neutral [time 2 builder]: as the base's

	unsigned int MovementID;					// +0x1C (the packet's)  // NAME 3 agree qwen+sonnet: the packet's MovementID
	void Set_Input_Pending(bool pending) { InputPending = pending; } bool InputPending;	// +0x20 (set by the two input steps 0x717430 / 0x7179A0, which raise MovementID; cleared when 0x717290 takes a server update; while set, an update with a lower MovementID is dropped)  // NAME 2 builder [Set_Input_Pending, pending, InputPending]; was Unknown20: the setter is inline (no thunk slot), provisional: 0x7179A0 needs exactly one inline call after its lookups, and this is the member all four stores of the file write
	StateNode *Unknown24;						// +0x24 (the last packet's extrapolator)
};

// Type 12, a straight move from Start to End at Speed from StartTime (vtable 0xB0292C, 0x34 bytes); it holds
// a second state (+0x24). co.cpp's 0x6F4C20 treats types 12-14 alike
class ClientSideLinearPositionalStateClass : public PositionalStateClass	// NAME 5 thunk A; was Unknown718160Class: its constructors, destructors and attested virtuals land in their thunk slots under this name, 9 of 11 slots (classtest.py, AP2, run 2026-12-04)
{
public:
	ClientSideLinearPositionalStateClass(Vector3 start, Vector3 end, float speed, unsigned int time, PositionalStateClass *state);	// 0x718160  // NAME 1 neutral [start 2 builder, end 2 builder, speed 2 builder, time 2 builder, state 2 builder]: the members they set

	virtual PositionalStateClass *Get_Old_State() { return(State); }			// +0x28 0x7182A0  // NAME 5 thunk confirmed; was Unknown_28: the base's note
	virtual void Set_Old_State(PositionalStateClass *state) { State = state; }	// +0x24 0x7182C0  // NAME 5 thunk probable [state 2 builder]; was Unknown_24: the base's
	virtual bool Is_Client_Side() { return(true); }						// +0x2C 0x7182E0  // NAME 5 thunk probable; was Unknown_2C: the base's
	virtual int Get_Type();					// +0x04 0x718350 (12)  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x718370 (looking at End)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x718410 (the position at that time)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x7184A0 (the velocity)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x7184E0 (zero)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's

	Vector3 Start;					// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	Vector3 End;					// +0x10  // NAME 2: what it holds
	float Speed;					// +0x1C  // NAME 3 agree qwen+sonnet: what it holds
	int StartTime;					// +0x20  // NAME 2: what it holds
	PositionalStateClass *State;			// +0x24  // NAME 2: what it holds
	Vector3 Direction;				// +0x28 (End - Start, normalised)  // NAME 3 agree qwen+sonnet: what it holds
};

// Type 14, a transform set from outside (vtable 0xB02A00, 0x70 bytes): the last two transforms and their
// times give the velocity and the spin; it holds a second state (+0x04)
class ClientSideProceduralPositionalStateClass : public PositionalStateClass	// NAME 5 thunk A; was Unknown718D70Class: its constructors, destructors and attested virtuals land in their thunk slots under this name, 9 of 11 slots (classtest.py, AP2, run 2026-12-04)
{
public:
	ClientSideProceduralPositionalStateClass(unsigned int time, const Matrix3D &transform, PositionalStateClass *state);	// 0x718D70  // NAME 1 neutral [time 2 builder, transform 2 builder, state 2 builder]: the members they set

	virtual PositionalStateClass *Get_Old_State() { return(State); }			// +0x28 0x718E60  // NAME 5 thunk confirmed; was Unknown_28: the base's note
	virtual void Set_Old_State(PositionalStateClass *state) { State = state; }	// +0x24 0x718E80  // NAME 5 thunk probable [state 2 builder]; was Unknown_24: the base's
	virtual bool Is_Client_Side() { return(true); }						// +0x2C 0x718EA0  // NAME 5 thunk probable; was Unknown_2C: the base's
	virtual int Get_Type();					// +0x04 0x718F10 (14)  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x718F30 (Transform)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x718FA0 (Transform's translation)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x718FD0 (the velocity)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x7190E0 (the spin)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's
	virtual void Set_Current_Transform(unsigned int time, const Matrix3D &transform);	// +0x30 0x7191C0 (the new transform)  // NAME 5 thunk probable [time 2 builder, transform 2 builder]; was Unknown_30: hits its slot 0x7191C0 (24 names x 2 forms, chance 0.018; AP2, run 2026-12-04); the members it sets

	PositionalStateClass *State;			// +0x04  // NAME 2: what it holds
	int Time;						// +0x08  // NAME 2: what it holds
	int LastTime;					// +0x0C  // NAME 3 agree qwen+sonnet: what it holds
	Matrix3D Transform;				// +0x10  // NAME 2: what it holds
	Matrix3D LastTransform;			// +0x40  // NAME 3 agree qwen+sonnet: what it holds
};

// Type 15, a render object's bone (or the object itself) as the transform (vtable 0xB02A40, 0x0C bytes);
// the constructor deletes the state it replaces
class RenderObjClass;
class BonePositionalStateClass : public PositionalStateClass	// NAME 3 agree qwen+sonnet; was Unknown7192A0Class: neutral (D10)
{
public:
	BonePositionalStateClass(RenderObjClass *render_object, PositionalStateClass *state, const char *bone_name);	// 0x7192A0  // NAME 2 [render_object, state, bone_name]: what it does with them

	virtual bool Is_Client_Side() { return(true); }	// +0x2C 0x719380  // NAME 5 thunk probable; was Unknown_2C: the base's
	virtual int Get_Type();					// +0x04 0x7193F0 (15)
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x719410 (the bone's transform, or the object's)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x719550 (its translation)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x7195E0 (zero)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x719610 (zero)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's

	RenderObjClass *RenderObject;	// +0x04  // NAME 5 assert: postate.cpp l.1422
	int BoneIndex;					// +0x08 (-1 without a bone)  // NAME 5 assert: postate.cpp l.1426
};

// Type 9, a position and orientation relative to another object's state (vtable 0xB02764, 0x34 bytes;
// its slot +0x14 stays pure, so only a derived class could be made: no constructor call found)
class CRelativePositionalState : public PositionalStateClass  // NAME 5 thunk confirmed: 7 of 10 slots, chance 2.3e-24; was RelativePositionalStateClass
{
public:
	CRelativePositionalState(ClientClass *client, int game_id, const Vector3 &offset, const Quaternion &orientation);	// 0x715270  // NAME 2 [client, game_id, offset, orientation, ]: the members they set
	PositionalStateClass *Unknown_715360();			// 0x715360 (the other object's state, or 0)

	virtual int Get_Type() { return(RELATIVE_STATE); }		// +0x04 0x7152F0  // NAME 5 assert: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x715390 (the other's position plus Offset)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x715450  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x715510 (the other's velocity)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Predict_Position(unsigned int time);		// +0x1C 0x715580  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_1C: the base's

	ClientClass *Client;			// +0x04  // NAME 2: what it holds
	int GameID;						// +0x08 (the other object's)  // NAME 3 agree qwen+sonnet: what Find_Object takes
	Vector3 Offset;					// +0x0C  // NAME 3 agree qwen+sonnet: what it holds
	Quaternion Orientation;			// +0x18  // NAME 2: what it holds
	Vector3 Position;				// +0x28 (the other's last position)  // NAME 2: what it holds
};

// Type 13, a move along a Hermite spline from StartTime to EndTime, its up vector turning from StartUp
// to EndUp (vtable 0xB029C0, 0x30 bytes); it holds a second state (+0x28)
class HermiteSpline3DClass;
class ClientSideHermitePositionalStateClass : public PositionalStateClass	// NAME 5 thunk A; was SplinePositionalStateClass: its constructors, destructors and attested virtuals land in their thunk slots under this name, 7 of 11 slots, the constructor with unsigned times (classtest.py, AP2, run 2026-12-04)
{
public:
	ClientSideHermitePositionalStateClass(unsigned int start_time, unsigned int end_time, Vector3 start_up, Vector3 end_up, PositionalStateClass *state);	// 0x718510  // NAME 5 thunk confirmed [start_time 2 builder, end_time 2 builder, start_up 2 builder, end_up 2 builder, state 2 builder]: the members they set; the unsigned times: the constructor hits its slot only so
	virtual ~ClientSideHermitePositionalStateClass();				// 0x7187A0 (deletes the spline)  // NAME 5 thunk A: the class's name

	virtual PositionalStateClass *Get_Old_State() { return(State); }			// +0x28 0x718650  // NAME 5 thunk confirmed; was Unknown_28: the base's note
	virtual void Set_Old_State(PositionalStateClass *state) { State = state; }	// +0x24 0x718670  // NAME 5 thunk probable [state 2 builder]; was Unknown_24: the base's
	virtual bool Is_Client_Side() { return(true); }						// +0x2C 0x718690  // NAME 5 thunk probable; was Unknown_2C: the base's
	virtual HermiteSpline3DClass *Get_Spline() { return(Spline); }	// +0x30 0x7186B0 (the caller adds the keys)  // NAME 5 thunk probable; was Unknown_30: hits its slot 0x7186B0 (7 names x 2 forms, chance 0.004; AP2, run 2026-12-04)
	virtual int Get_Type();					// +0x04 0x718810 (13)  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time);		// +0x08 0x718830 (along the velocity, the up vector slerped)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time);		// +0x0C 0x718C40 (the spline at that time)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time);		// +0x10 0x718CC0 (its derivative)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time);		// +0x14 0x718D40 (zero)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's

	HermiteSpline3DClass *Spline;	// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	int StartTime;					// +0x08  // NAME 2: what it holds
	int EndTime;					// +0x0C  // NAME 2: what it holds
	Vector3 StartUp;				// +0x10  // NAME 3 agree qwen+sonnet: what 0x718830 does with it
	Vector3 EndUp;					// +0x1C  // NAME 3 agree qwen+sonnet: what 0x718830 does with it
	PositionalStateClass *State;			// +0x28  // NAME 2: what it holds
	float Rate;						// +0x2C (1 / (EndTime - StartTime))  // NAME 2: what it holds
};

// A position moving at a constant velocity from Time, with an orientation (0x30 bytes; no constructor
// and no caller found in the client: 0x714E10-0x7151D0 are its members, out of line in postate.cpp)
struct Unknown714E10Struct	// NAME 1: neutral (D10)
{
	Matrix3D Get_Transform(unsigned int time);			// 0x714E10 (the orientation at the position at that time)  // NAME 3 agree qwen+sonnet [time 2 builder]; was Unknown_714E10: as the states'
	Vector3 Unknown_714F40(unsigned int time);			// 0x714F40 (the position at that time)  // NAME 1 neutral [time 2 builder]: as the states'
	Vector3 Get_Velocity(unsigned int time);			// 0x714FE0 (Velocity)  // NAME 3 agree qwen+sonnet [time 2 builder]; was Unknown_714FE0: as the states'
	void Set_Transform(unsigned int time, const Matrix3D &transform);	// 0x715010  // NAME 3 agree qwen+sonnet [transform 2 builder, time 2 builder]; was Unknown_715010: the members it sets
	void Set_Position(unsigned int time, const Vector3 &position);	// 0x715090  // NAME 3 agree qwen+sonnet [time 2 builder, position 2 builder]; was Unknown_715090: the members it sets
	void Set_Orientation(unsigned int time, const Quaternion &orientation);	// 0x7150C0  // NAME 3 agree qwen+sonnet [time 2 builder, orientation 2 builder]; was Unknown_7150C0: the members it sets
	void Set_Velocity(unsigned int time, const Vector3 &velocity);	// 0x7150F0 (from the position at that time)  // NAME 3 agree qwen+sonnet [time 2 builder, velocity 2 builder]; was Unknown_7150F0: the members it sets
	Vector3 Unknown_7151D0(unsigned int time);			// 0x7151D0 (the same code as 0x714F40)  // NAME 1 neutral [time 2 builder]: as the states'

	int Unknown00;					// +0x00
	Quaternion Orientation;			// +0x04  // NAME 2: what it holds
	Vector3 Position;				// +0x14  // NAME 2: what it holds
	Vector3 Velocity;				// +0x20  // NAME 3 agree qwen+sonnet: what it holds
	int Time;						// +0x2C  // NAME 2: what it holds
};

extern unsigned int State_Blend_Duration;	// 0xBE71D4 (postate.cpp: 0x7179A0's blend time; CLIENT_SET_TIME 52 stores the round trip time in it)  // NAME 3 agree qwen+sonnet; was Unknown_BE71D4: neutral (D10)

#endif
