// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\extrap.h (name assumed from extrap.cpp)
**
**	extrap.cpp's state nodes: the extrapolators that postate.cpp's positional states keep (postate.h's
**	UnknownB027A0Class::Extrap) and ask for the position, orientation, velocity, speed and rotation rate
**	at a time. The base is the client's StateNode (its asserts 'Bad function call! StateNode::Set_Motion()'
**	and '... StateNode::End_Tilt()'); its vtable is 0xB02398. Declared from the constructors and the
**	vtables 0xB02364-0xB02628. Names: D10, D24, D56.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __EXTRAP_H  // NAME 2 d24 [extrap.h]: header name assumed from the client's extrap.cpp
#define __EXTRAP_H

#include "vector3.h"
#include "matrix3d.h"
#include "quat.h"

class ClientClass;
class SpaceClientClass;
class SimplePositionalUpdatePacketClass;
class PlanetPositionalUpdatePacketClass;
class ComponentPositionalUpdatePacketClass;
class AdvancedPositionalUpdatePacketClass;
class FormationPositionalUpdatePacketClass;

// The base of every extrapolator (vtable 0xB02398, 4 bytes)
class StateNode	// NAME 2 builder: the client's assert 'Bad function call! StateNode::Set_Motion()'
{
public:
	virtual ~StateNode() {}	// 0x70F320 (scalar deleting), 0x70F610
	virtual Vector3 Get_Position(unsigned int time);	// +0x04 0x70F040 (Get_State's position)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_04: the family's unsigned time: Get_Position, Get_Orientation, Get_Speed and Get_Rotation_Rate each hit their slot's near part only with `unsigned int` (one name tried each, 6 forms: 4 of 4, joint chance ~2e-11), Set_Motion is on the order with it, Get_Velocity's and End_Tilt's buckets fit either way (AP2, run 2026-12-04)
	virtual Quaternion Get_Orientation(unsigned int time);	// +0x08 0x70F090 (Get_State's orientation)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: Get_Position's note
	virtual Vector3 Get_Velocity(unsigned int time);	// +0x0C 0x70F100 (Get_State's velocity)  // NAME 5 thunk probable [time 2 builder]: binary.md 5.11; unsigned as its family (Get_Position's note)
	virtual float Get_Speed(unsigned int time);		// +0x10 0x70F150 (Get_State's speed)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: Get_Position's note
	virtual Vector3 Get_Rotation_Rate(unsigned int time);	// +0x14 0x70F180 (Get_State's rotation rate)  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: Get_Position's note (SL's row, run 2026-12-04)
	virtual Vector3 Unknown_18(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x18 0x70F2D0  // NAME 1 neutral [time 2 builder]: unsigned as its family (Get_Position's note)
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict) = 0;	// +0x1C (pure)  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: predict: true from PositionalStateClass's Predict_Position / Predict_Transform, false from its Get_Current_* readers; FormationNode's 0x714410 hits with the unsigned time (6 names tried, 6 forms: chance 0.011; the other overrides' classes carry no retail name); the client's asserts 'position->Is_Valid()' ... (0x70F630)
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate);	// +0x20 0x70F1D0 (the base asserts)  // NAME 2 builder: the client's assert text  // NAME 2 [time, speed, acceleration, turn_rate, tilt_rate]: the aux fields postate's 0x717430 reads for them  // NAME 5: thunk order probable, binary.md 5.11
	virtual void End_Tilt(unsigned int time, float rate);	// +0x24 0x70F210 (the base asserts)  // NAME 5 assert [time 2 builder, rate 2 builder]: the client's assert text; time, rate: what postate's 0x7179A0 passes; unsigned as its family (Get_Position's note)
	virtual StateNode *Unknown_28(unsigned int time) { return(this); }	// +0x28 0x70F300 (the node to use from now on: a blend returns its end node once it is over)  // NAME 1 neutral [time 2 builder]: unsigned as its family (Get_Position's note)
};

// A node moving at a constant velocity from a simple positional update (vtable 0xB02364, 0x30 bytes)
class SimpleNodeClass : public StateNode	// NAME 3 agree qwen+sonnet; was Unknown70F250Class: neutral (D10)
{
public:
	SimpleNodeClass(SimplePositionalUpdatePacketClass *packet);	// 0x70F250  // NAME 1 [packet]: what postate's state passes
	virtual Vector3 Unknown_18(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x18 0x70F4C0  // NAME 1 neutral [time 2 builder]: as the base's
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x70F3A0  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's

	int Time;					// +0x04 (the packet's TimeStamp; signed: Get_State's fild)  // NAME 2: what it holds
	Vector3 Position;			// +0x08  // NAME 2: the packet's Position
	Quaternion Orientation;		// +0x14  // NAME 2: the packet's Orientation
	Vector3 Velocity;			// +0x24  // NAME 2: the packet's Velocity
};

// The motion objects the advanced and component nodes step (vtable 0xB02400, 8 bytes)
class Unknown710030Class	// NAME 1: neutral (D10)
{
public:
	Unknown710030Class();	// 0x710030
	Unknown710030Class(const Unknown710030Class &other);	// 0x7100B0  // NAME 2 [other]: a copy
	virtual ~Unknown710030Class() {}	// 0x710080 (scalar deleting), 0x7109B0
	virtual void Unknown_04(unsigned int time);	// +0x04 0x7100E0 (steps until Time reaches time)  // NAME 2 [time]: what it compares with Time
	virtual void Unknown_08() = 0;	// +0x08 (one step)
	virtual Unknown710030Class *Unknown_0C() = 0;	// +0x0C (a copy: 0x710260)
	virtual Matrix3D *Unknown_10() = 0;	// +0x10 (the transform)
	virtual Vector3 Unknown_14() = 0;	// +0x14 (one step's move)
	virtual float Unknown_18() = 0;	// +0x18 (the speed)
	virtual Vector3 Unknown_1C() = 0;	// +0x1C
	virtual Vector3 Unknown_20() { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x20 0x710050

	unsigned int Time;	// +0x04  // NAME 2: what Unknown_04 compares
};

// The advanced node's motion object (vtable 0xB02480, 0xA0 bytes): an advanced positional update stepped every 100 ms
class AdvancedMotionClass : public Unknown710030Class	// NAME 3 agree qwen+sonnet; was Unknown710530Class: neutral (D10)
{
public:
	AdvancedMotionClass(AdvancedPositionalUpdatePacketClass *packet);	// 0x710530  // NAME 1 [packet]: what 0x710110 passes
	virtual void Unknown_04(unsigned int time);	// +0x04 0x711520  // NAME 2 [time]: as the base's
	virtual void Unknown_08();	// +0x08 0x710A20
	virtual Unknown710030Class *Unknown_0C();	// +0x0C 0x7115F0
	virtual Matrix3D *Unknown_10();	// +0x10 0x7117A0
	virtual Vector3 Unknown_14();	// +0x14 0x7117D0
	virtual float Unknown_18();	// +0x18 0x711930
	virtual Vector3 Unknown_1C();	// +0x1C 0x711950
	virtual Vector3 Unknown_20();	// +0x20 0x711980
	bool Unknown_711490();	// 0x711490 (inlined in 0x7104A0 and 0x711520)
	void Unknown_711050();	// 0x711050 (one step back: 0x711520 when Time is past the time asked)

	Matrix3D Transform;		// +0x08 (Build_Matrix3D of the packet's Orientation, at its Position)  // NAME 2: what it holds
	float Speed;			// +0x38 (the packet's CurrentSpeed * 100)  // NAME 2: what Unknown_18 returns
	float Unknown3C;		// +0x3C (the packet's SetSpeed * 100)
	bool Unknown40;			// +0x40 (Unknown3C differs from Speed)
	float Unknown44;		// +0x44 (the acceleration towards Unknown3C)
	bool Unknown48;			// +0x48
	float Unknown4C;		// +0x4C
	float Unknown50;		// +0x50 (the turn rate * 100)
	float Unknown54;		// +0x54 (-1000 or 1000 by Unknown50's sign)
	bool Unknown58;			// +0x58
	float CurrentTilt;		// +0x5C	// NAME 3 agree qwen+sonnet; was Unknown5C
	float Unknown60;		// +0x60 (the tilt rate * 100)
	float Unknown64;		// +0x64 (-70 or 70 degrees by Unknown60's sign)
	bool Unknown68;			// +0x68
	Vector3 Unknown6C;		// +0x6C (the packet's ImpartedVelocity * 100)
	float ImpartedDecay;		// +0x78	// NAME 3 agree qwen+sonnet; was Unknown78
	bool Unknown7C;			// +0x7C
	float Unknown80;		// +0x80
	float ImpartedSpinDecay;		// +0x84	// NAME 3 agree qwen+sonnet; was Unknown84
	bool Unknown88;			// +0x88
	float Unknown8C;		// +0x8C
	float Unknown90;		// +0x90
	bool Unknown94;			// +0x94
	float Unknown98;		// +0x98
	float Unknown9C;		// +0x9C
};

// The component node's motion object (vtable 0xB025FC, 0x54 bytes)
class ComponentMotionClass : public Unknown710030Class	// NAME 3 agree qwen+sonnet; was Unknown713D70Class: neutral (D10)
{
public:
	ComponentMotionClass(ComponentPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x713D70  // NAME 1 [packet, client]: what 0x713C80 passes
	ComponentMotionClass(const ComponentMotionClass &other);	// 0x713F30 (inlined in Unknown_0C)  // NAME 2 [other]: a copy
	virtual void Unknown_08();	// +0x08 0x7141D0
	virtual Unknown710030Class *Unknown_0C();	// +0x0C 0x714010
	virtual Matrix3D *Unknown_10();	// +0x10 0x714250
	virtual Vector3 Unknown_14();	// +0x14 0x7142C0
	virtual float Unknown_18();	// +0x18 0x714270
	virtual Vector3 Unknown_1C();	// +0x1C 0x713ED0
	bool Get_Tractor_Pull(Vector3 *result);	// 0x7140E0 (the tractor's pull)  // NAME 3 agree qwen+sonnet [result 1 neutral]; was Unknown_7140E0: neutral

	Matrix3D Transform;		// +0x08 (Build_Matrix3D of the packet's Orientation, at its Position)  // NAME 2: what it holds
	Vector3 Velocity;		// +0x38 (the packet's Velocity / 10)  // NAME 2: what it holds
	float ImpartedDecay;	// +0x44 (the packet's ImpartedDecay / 10)  // NAME 3 agree qwen+sonnet: what it holds
	float TractorSpeed;		// +0x48 (the packet's TractorSpeed / 10)  // NAME 3 agree qwen+sonnet: what it holds
	int TractorID;			// +0x4C  // NAME 3 agree qwen+sonnet: the packet's TractorID
	ClientClass *Client;	// +0x50  // NAME 2: what the node passes
};

// The base of the nodes that step motion objects (vtable 0xB023CC, 0x14 bytes)
class Unknown70F4F0Class : public StateNode	// NAME 1: neutral (D10)
{
public:
	Unknown70F4F0Class();	// 0x70F4F0
	virtual ~Unknown70F4F0Class();	// 0x70F550 (0x70F520 scalar deleting)
	virtual Vector3 Unknown_18(unsigned int time);	// +0x18 0x70FFE0  // NAME 1 neutral [time 2 builder]: as the base's
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x70F630  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's

	Unknown710030Class *Current;	// +0x04  // NAME 2 builder: the client's assert 'Current' (0x710110)
	Unknown710030Class *Unknown08;	// +0x08 (asked before Current by Unknown_18)
	Unknown710030Class *Unknown0C;	// +0x0C
	Unknown710030Class *Unknown10;	// +0x10
};

// The advanced node (vtable 0xB0242C, 0x14 bytes): one motion object from an advanced positional update
class AdvancedNodeClass : public Unknown70F4F0Class	// NAME 3 agree qwen+sonnet; was Unknown710110Class: neutral (D10)
{
public:
	AdvancedNodeClass();	// 0x710230 (inlined in 0x710260)
	AdvancedNodeClass(AdvancedPositionalUpdatePacketClass *packet);	// 0x710110  // NAME 1 [packet]: what postate's state passes
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate);	// +0x20 0x7102B0  // NAME 2: as the base's
	virtual void End_Tilt(unsigned int time, float rate);	// +0x24 0x710410  // NAME 5 assert [time 2 builder, rate 2 builder]: as the base's
	bool Unknown_7104A0();	// 0x7104A0 (Current's 0x711490)
	StateNode *Unknown_710260();	// 0x710260 (a new node on a copy of Current; postate's 0x7179A0 continues from it)
};

// The component node (vtable 0xB025C8, 0x14 bytes)
class ComponentNode : public Unknown70F4F0Class  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ComponentNode(ComponentPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x713C80  // NAME 1 [packet, client]: what postate's state passes
};

// A blend from one node to another between two times (vtable 0xB024C0, 0x78 bytes)
class HermiteBlendNodeClass : public StateNode	// NAME 3 agree qwen+sonnet; was Unknown7119B0Class: neutral (D10)
{
public:
	HermiteBlendNodeClass(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time);	// 0x7119B0 (type 8's change of course)  // NAME 2 builder [start, end, start_time, end_time]: the client's asserts 'StartState && EndState', 'EndTime >= StartTime'
	virtual ~HermiteBlendNodeClass();	// 0x711C80 (0x711C50 scalar deleting)
	virtual Vector3 Unknown_18(unsigned int time);	// +0x18 0x7120A0  // NAME 1 neutral [time 2 builder]: as the base's
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x711D60  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate);	// +0x20 0x7120F0  // NAME 2: as the base's
	virtual StateNode *Unknown_28(unsigned int time);	// +0x28 0x711D10  // NAME 1 neutral [time 2 builder]: as the base's
	void Unknown_712170(int time, Vector3 *position, Vector3 *velocity);	// 0x712170 (the Hermite curve's point and tangent; 'time >= StartTime && time <= EndTime')  // NAME 2 builder [time]: the client's assert  // NAME 2 [position, velocity]: what Unknown_1C does with them
	void Restart_Blend(int time);	// 0x712480 (a new start at time: Set_Motion's)  // NAME 3 agree qwen+sonnet [time 2 builder]; was Unknown_712480: what Set_Motion passes

	StateNode *StartState;		// +0x04  // NAME 2 builder: the client's assert 'StartState && EndState'
	Vector3 Unknown08;			// +0x08 (StartState's position at StartTime)
	Vector3 Unknown14;			// +0x14 (StartState's velocity at StartTime, times the blend's length)
	unsigned int StartTime;		// +0x20  // NAME 2 builder: the client's assert 'EndTime >= StartTime'
	StateNode *EndState;		// +0x24  // NAME 2 builder: as StartState
	Vector3 Unknown28;			// +0x28 (EndState's position at EndTime, less Unknown08)
	Vector3 Unknown34;			// +0x34 (EndState's velocity at EndTime, times the blend's length)
	unsigned int EndTime;		// +0x40  // NAME 2 builder: as StartTime
	Matrix3D Unknown44;			// +0x44 (Build_Matrix3D of StartState's orientation)
	bool Unknown74;				// +0x74 (EndState's speed is negative: the orientation looks back)
	bool Unknown75;				// +0x75 (restarted by Restart_Blend: Get_State holds at StartTime)  // NAME 1 neutral
};

// A blend from one node to another between two times (vtable 0xB024F8, 0x14 bytes)
class Unknown7125F0Class : public StateNode	// NAME 1: neutral (D10)
{
public:
	Unknown7125F0Class(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time);	// 0x7125F0 (type 3's update: the old and the new, from the packet's time for 2 s)  // NAME 2 builder [start, end, start_time, end_time]: the client's asserts 'StartState && EndState', 'EndTime >= StartTime'
	virtual ~Unknown7125F0Class();	// 0x7126F0 (0x7126C0 scalar deleting)
	virtual Vector3 Unknown_18(unsigned int time);	// +0x18 0x712C10  // NAME 1 neutral [time 2 builder]: as the base's
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x712780  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate);	// +0x20 0x712C60  // NAME 2: as the base's
	virtual void End_Tilt(unsigned int time, float rate);	// +0x24 0x712CF0  // NAME 5 assert [time 2 builder, rate 2 builder]: as the base's
	virtual StateNode *Unknown_28(unsigned int time);	// +0x28 0x712D60  // NAME 1 neutral [time 2 builder]: as the base's

	StateNode *StartState;		// +0x04  // NAME 2 builder: the client's assert 'StartState && EndState'
	StateNode *EndState;		// +0x08  // NAME 2 builder: as StartState
	unsigned int StartTime;		// +0x0C  // NAME 2 builder: the client's assert 'EndTime >= StartTime'
	unsigned int EndTime;		// +0x10  // NAME 2 builder: as StartTime
};

// One node's state at a time (0x38 bytes: CachedBlendNodeClass keeps two)
struct Unknown712DB0Struct	// NAME 1: neutral (D10)
{
	Vector3 Position;		// +0x00  // NAME 2: Get_State's position
	Vector3 Velocity;		// +0x0C  // NAME 2: Get_State's velocity
	Quaternion Orientation;	// +0x18  // NAME 2: Get_State's orientation
	float Speed;			// +0x28  // NAME 2: Get_State's speed
	Vector3 RotationRate;		// +0x2C  // NAME 3 agree qwen+sonnet; was RotRate: Get_State's rotrate
};

// Unknown7125F0Class with both nodes' states kept at the two times (vtable 0xB0252C, 0x84 bytes)
class CachedBlendNodeClass : public Unknown7125F0Class	// NAME 3 agree qwen+sonnet; was Unknown712DB0Class: neutral (D10)
{
public:
	CachedBlendNodeClass(StateNode *start, StateNode *end, unsigned int start_time, unsigned int end_time);	// 0x712DB0  // NAME 2 [start, end, start_time, end_time]: as the base's
	virtual Vector3 Unknown_18(unsigned int time);	// +0x18 0x7132A0  // NAME 1 neutral [time 2 builder]: as the base's
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x712FA0  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate);	// +0x20 0x713370  // NAME 2: as the base's
	virtual void End_Tilt(unsigned int time, float rate);	// +0x24 0x713450  // NAME 5 assert [time 2 builder, rate 2 builder]: as the base's
	void Unknown_7132F0(unsigned int start_time, unsigned int end_time);	// 0x7132F0 (takes both states again)  // NAME 2 [start_time, end_time]: the members it sets

	Unknown712DB0Struct Start;	// +0x14 (StartState at StartTime)  // NAME 2: what it holds
	Unknown712DB0Struct End;	// +0x4C (EndState at EndTime)  // NAME 2: what it holds
};

// A planet's orbit (vtable 0xB02560, 0x34 bytes)
class PlanetOrbitNodeClass : public StateNode	// NAME 3 agree qwen+sonnet; was Unknown713520Class: neutral (D10)
{
public:
	PlanetOrbitNodeClass(PlanetPositionalUpdatePacketClass *packet, ClientClass *client);	// 0x713520  // NAME 1 [packet, client]: what postate's state passes
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x713670  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's
	bool Get_Orbit_Center(int time, int unknown, Vector3 *result);	// 0x7135F0 (the orbit object's position; no callers in the client)  // NAME 3 agree qwen+sonnet [time 1 neutral, unknown 1 neutral, result 1 neutral]; was Unknown_7135F0: neutral

	int Time;				// +0x04 (the packet's TimeStamp)  // NAME 2: what it holds
	ClientClass *Client;	// +0x08  // NAME 2: what the state passes
	Vector3 Unknown0C;		// +0x0C (the packet's Unknown14)
	int OrbitID;			// +0x18  // NAME 3 agree qwen+sonnet: the packet's OrbitID
	float OrbitDistance;		// +0x1C  // NAME 3 agree qwen+sonnet; was OrbitDist: the packet's OrbitDist
	float OrbitAngle;		// +0x20  // NAME 3 agree qwen+sonnet: the packet's OrbitAngle
	float OrbitRate;		// +0x24  // NAME 3 agree qwen+sonnet: the packet's OrbitRate
	float RotateAngle;		// +0x28  // NAME 3 agree qwen+sonnet: the packet's RotateAngle
	float RotateRate;		// +0x2C  // NAME 3 agree qwen+sonnet: the packet's RotateRate
	float TiltAngle;		// +0x30  // NAME 3 agree qwen+sonnet: the packet's TiltAngle
};

// A node seen through another at a time offset (vtable 0xB02594, 0x0C bytes)
class Unknown713B00Class : public StateNode	// NAME 1: neutral (D10)
{
public:
	Unknown713B00Class(StateNode *state, int offset);	// 0x713B00 (no callers in the client)  // NAME 1 [state, offset]: neutral
	virtual ~Unknown713B00Class();	// 0x713BC0 (0x713B90 scalar deleting)
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x713C30  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's

	StateNode *State;	// +0x04  // NAME 3 agree qwen+sonnet: neutral
	int Offset;			// +0x08 (subtracted from the time)  // NAME 2: what it does
};

// A formation member: the leader's state plus an offset (vtable 0xB02628, 0x48 bytes)
class FormationNode : public StateNode  // NAME 5: thunk order A, binary.md 5.11
{
public:
	FormationNode(SpaceClientClass *client, FormationPositionalUpdatePacketClass *packet);	// 0x714340  // NAME 1 [client, packet]: what postate's state passes
	virtual void Get_State(unsigned int time, Vector3 *position, Quaternion *orientation, Vector3 *velocity, float *speed, Vector3 *rotrate, bool predict);	// +0x1C 0x714410  // NAME 5 thunk probable [time 2 builder, position 5 assert, orientation 5 assert, velocity 5 assert, speed 5 assert, rotrate 5 assert, predict 2 builder]; was Unknown_1C: as the base's
	virtual void Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate) {}	// +0x20 0x7147B0  // NAME 2: as the base's  // NAME 5: thunk order probable, binary.md 5.11
	virtual void End_Tilt(unsigned int time, float rate) {}	// +0x24 0x7147D0  // NAME 5 assert [time 2 builder, rate 2 builder]: as the base's

	SpaceClientClass *Client;		// +0x04  // NAME 2: what the state passes
	int LeaderID;			// +0x08  // NAME 3 agree qwen+sonnet: the packet's LeaderID
	Vector3 Offset;			// +0x0C  // NAME 2: the packet's Offset
	Matrix3D Unknown18;		// +0x18 (identity)
};

#endif
