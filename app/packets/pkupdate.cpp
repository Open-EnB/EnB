// Earth & Beyond client (reconstruction): app\packets\pkupdate.cpp. Notes at the end of the file.
#include "pkupdate.h"
#include <stdio.h>
#include <math.h>

extern const unsigned int DEFAULT_UPDATE_PERIOD = 500;	// 0xB0C0A8: the default UpdatePeriod  // NAME 3 agree qwen+sonnet: what it holds
const float FLAG_EPSILON = 0.000001f;	// 0xB0C0AC: the flags' threshold for angles and the imparted motion  // NAME 2: what it is


ConstantPositionalUpdatePacketClass::ConstantPositionalUpdatePacketClass(int priority, int game_id, const Vector3 &pos, const Quaternion &orient) :
	GameID(game_id), Position(pos), Orientation(orient), Priority(priority)
{
	Channel = Get_Object_Channel(GameID, -1);
}

ConstantPositionalUpdatePacketClass::ConstantPositionalUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Position, sizeof(Position));
	raw->Get_Data(&Orientation, sizeof(Orientation));
}

PacketClass *ConstantPositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Position, sizeof(Position));
	raw->Add_Data(&Orientation, sizeof(Orientation));
	return(raw);
}

int ConstantPositionalUpdatePacketClass::Get_Type()
{
	return(64);
}

int ConstantPositionalUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Position) + sizeof(Orientation));
}

int ConstantPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Position={%f %f %f}}", "Constant_Positional_Update", GameID, Position.X, Position.Y, Position.Z));
}

SimplePositionalUpdatePacketClass::SimplePositionalUpdatePacketClass() :
	GameID(0),
	TimeStamp(0),
	Position(0.0f, 0.0f, 0.0f),
	Orientation(0.0f, 0.0f, 0.0f, 0.0f),
	Velocity(0.0f, 0.0f, 0.0f)
{
}

SimplePositionalUpdatePacketClass::SimplePositionalUpdatePacketClass(int priority, int game_id, unsigned int time_stamp, const Vector3 &pos, const Quaternion &orient, const Vector3 &vel) :
	GameID(game_id),
	TimeStamp(time_stamp),
	Position(pos),
	Orientation(orient),
	Velocity(vel),
	Priority(priority)
{
















	G_ASSERT(pos.Is_Valid());
	G_ASSERT(orient.Is_Valid());
	G_ASSERT(vel.Is_Valid());
	Channel = Get_Object_Channel(GameID, -1);
}

SimplePositionalUpdatePacketClass::SimplePositionalUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&Position, sizeof(Position));
	raw->Get_Data(&Orientation, sizeof(Orientation));
	raw->Get_Data(&Velocity, sizeof(Velocity));


	G_ASSERT(Position.Is_Valid());
	G_ASSERT(Orientation.Is_Valid());
	G_ASSERT(Velocity.Is_Valid());
}

PacketClass *SimplePositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&Position, sizeof(Position));
	raw->Add_Data(&Orientation, sizeof(Orientation));
	raw->Add_Data(&Velocity, sizeof(Velocity));
	return(raw);
}

int SimplePositionalUpdatePacketClass::Get_Type()
{
	return(8);
}

int SimplePositionalUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(TimeStamp) + sizeof(Position) + sizeof(Orientation) + sizeof(Velocity));
}

int SimplePositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d TimeStamp=%u Position={%f %f %f} Velocity={%f %f %f}}", "Simple_Positional_Update", GameID, TimeStamp,
		Position.X, Position.Y, Position.Z, Velocity.X, Velocity.Y, Velocity.Z));
}
































AdvancedPositionalUpdatePacketClass::AdvancedPositionalUpdatePacketClass(int priority, int game_id, unsigned int time_stamp, const Vector3 &position, const Quaternion &orientation, float current_speed, float set_speed, float acceleration, float roty, float desiredy, float rotz, float desiredz, const Vector3 &imparted_velocity, float imparted_spin, float imparted_roll, float imparted_pitch, unsigned int movement_id, unsigned int update_period) :
	GameID(game_id),
	TimeStamp(time_stamp),
	Position(position),
	Orientation(orientation),
	CurrentSpeed(current_speed),
	SetSpeed(set_speed),
	Acceleration(acceleration),
	RotY(roty),
	DesiredY(desiredy),
	RotZ(rotz),
	DesiredZ(desiredz),
	ImpartedVelocity(imparted_velocity),
	ImpartedSpin(imparted_spin),
	ImpartedRoll(imparted_roll),
	ImpartedPitch(imparted_pitch),
	MovementID(movement_id),
	UpdatePeriod(update_period),
	Channel(-1),
	Priority(priority)
{
	G_ASSERT(imparted_velocity.Is_Valid());
	G_ASSERT(WWMath::Is_Valid_Float(imparted_spin));
	G_ASSERT(WWMath::Is_Valid_Float(imparted_roll));
	G_ASSERT(WWMath::Is_Valid_Float(imparted_pitch));
	G_ASSERT(WWMath::Is_Valid_Float(rotz));
	G_ASSERT(WWMath::Is_Valid_Float(roty));
	G_ASSERT(WWMath::Is_Valid_Float(acceleration));
	G_ASSERT(WWMath::Is_Valid_Float(current_speed));
	G_ASSERT(WWMath::Is_Valid_Float(set_speed));
	Channel = Get_Object_Channel(GameID, -1);
}

AdvancedPositionalUpdatePacketClass::AdvancedPositionalUpdatePacketClass() :
	GameID(0),
	TimeStamp(0),
	Position(0.0f, 0.0f, 0.0f),
	Orientation(0.0f, 0.0f, 0.0f, 0.0f),
	CurrentSpeed(0.0f),
	SetSpeed(0.0f),
	Acceleration(0.0f),
	RotY(0.0f),
	DesiredY(0.0f),
	RotZ(0.0f),
	DesiredZ(0.0f),
	ImpartedVelocity(0.0f, 0.0f, 0.0f),
	ImpartedSpin(0.0f),
	ImpartedRoll(0.0f),
	ImpartedPitch(0.0f),
	MovementID(0),
	UpdatePeriod(DEFAULT_UPDATE_PERIOD),
	Channel(0),
	Priority(0)
{
}















AdvancedPositionalUpdatePacketClass::AdvancedPositionalUpdatePacketClass(PacketClass *raw) :
	GameID(0),
	TimeStamp(0),
	Position(0.0f, 0.0f, 0.0f),
	Orientation(0.0f, 0.0f, 0.0f, 0.0f),
	CurrentSpeed(0.0f),
	SetSpeed(0.0f),
	Acceleration(0.0f),
	RotY(0.0f),
	DesiredY(0.0f),
	RotZ(0.0f),
	DesiredZ(0.0f),
	ImpartedVelocity(0.0f, 0.0f, 0.0f),
	ImpartedSpin(0.0f),
	ImpartedRoll(0.0f),
	ImpartedPitch(0.0f),
	MovementID(0),
	UpdatePeriod(DEFAULT_UPDATE_PERIOD),
	Channel(0),
	Priority(0)
{
	unsigned int flags = 0;
	Read_Flags(raw, &flags);
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&Position, sizeof(Position));
	raw->Get_Data(&Orientation, sizeof(Orientation));
	raw->Get_Data(&MovementID, sizeof(MovementID));
	Get_Flagged(raw, flags, 0, &CurrentSpeed, sizeof(CurrentSpeed));
	Get_Flagged(raw, flags, 1, &SetSpeed, sizeof(SetSpeed));
	Get_Flagged(raw, flags, 2, &Acceleration, sizeof(Acceleration));
	Get_Flagged(raw, flags, 3, &RotY, sizeof(RotY));
	Get_Flagged(raw, flags, 4, &DesiredY, sizeof(DesiredY));
	Get_Flagged(raw, flags, 5, &RotZ, sizeof(RotZ));
	Get_Flagged(raw, flags, 6, &DesiredZ, sizeof(DesiredZ));
	Get_Flagged(raw, flags, 7, &ImpartedVelocity, sizeof(ImpartedVelocity));
	Get_Flagged(raw, flags, 7, &ImpartedSpin, sizeof(ImpartedSpin));
	Get_Flagged(raw, flags, 7, &ImpartedRoll, sizeof(ImpartedRoll));
	Get_Flagged(raw, flags, 7, &ImpartedPitch, sizeof(ImpartedPitch));
	Get_Flagged(raw, flags, 8, &UpdatePeriod, sizeof(UpdatePeriod));
	if (!Is_Flag_Set(flags, 1)) {
		SetSpeed = CurrentSpeed;
	}
	if (!Is_Flag_Set(flags, 4)) {
		DesiredY = (RotY > 0.0f) ? WWMATH_PI : -WWMATH_PI;
	}
	if (!Is_Flag_Set(flags, 6)) {
		DesiredZ = (RotZ > 0.0f) ? 1000.0f : -1000.0f;
	}
	G_ASSERT(ImpartedVelocity.Is_Valid());
	G_ASSERT(WWMath::Is_Valid_Float(ImpartedSpin));
	G_ASSERT(WWMath::Is_Valid_Float(ImpartedRoll));
	G_ASSERT(WWMath::Is_Valid_Float(ImpartedPitch));
	G_ASSERT(WWMath::Is_Valid_Float(RotZ));
	G_ASSERT(WWMath::Is_Valid_Float(RotY));
	G_ASSERT(WWMath::Is_Valid_Float(Acceleration));
	G_ASSERT(WWMath::Is_Valid_Float(CurrentSpeed));
	G_ASSERT(WWMath::Is_Valid_Float(SetSpeed));
}

PacketClass *AdvancedPositionalUpdatePacketClass::Encode()
{
	unsigned int flags = Get_Flags();
	int size = Get_Size(flags);
	PacketClass *raw = new PacketClass(62, size);
	Write_Flags(raw, flags);
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&Position, sizeof(Position));
	raw->Add_Data(&Orientation, sizeof(Orientation));
	raw->Add_Data(&MovementID, sizeof(MovementID));
	Add_Flagged(raw, flags, 0, &CurrentSpeed, sizeof(CurrentSpeed));
	Add_Flagged(raw, flags, 1, &SetSpeed, sizeof(SetSpeed));
	Add_Flagged(raw, flags, 2, &Acceleration, sizeof(Acceleration));
	Add_Flagged(raw, flags, 3, &RotY, sizeof(RotY));
	Add_Flagged(raw, flags, 4, &DesiredY, sizeof(DesiredY));
	Add_Flagged(raw, flags, 5, &RotZ, sizeof(RotZ));
	Add_Flagged(raw, flags, 6, &DesiredZ, sizeof(DesiredZ));
	Add_Flagged(raw, flags, 7, &ImpartedVelocity, sizeof(ImpartedVelocity));
	Add_Flagged(raw, flags, 7, &ImpartedSpin, sizeof(ImpartedSpin));
	Add_Flagged(raw, flags, 7, &ImpartedRoll, sizeof(ImpartedRoll));
	Add_Flagged(raw, flags, 7, &ImpartedPitch, sizeof(ImpartedPitch));
	Add_Flagged(raw, flags, 8, &UpdatePeriod, sizeof(UpdatePeriod));
	return(raw);
}

int AdvancedPositionalUpdatePacketClass::Get_Type()
{
	return(62);
}

int AdvancedPositionalUpdatePacketClass::Get_Size(unsigned int flags)
{
	int size = Get_Flag_Size() + sizeof(GameID) + sizeof(TimeStamp) + sizeof(Position) + sizeof(Orientation) + sizeof(MovementID);
	size += Flagged_Size(flags, 0, sizeof(CurrentSpeed));
	size += Flagged_Size(flags, 1, sizeof(SetSpeed));
	size += Flagged_Size(flags, 2, sizeof(Acceleration));
	size += Flagged_Size(flags, 3, sizeof(RotY));
	size += Flagged_Size(flags, 4, sizeof(DesiredY));
	size += Flagged_Size(flags, 5, sizeof(RotZ));
	size += Flagged_Size(flags, 6, sizeof(DesiredZ));
	size += Flagged_Size(flags, 7, sizeof(ImpartedVelocity));
	size += Flagged_Size(flags, 7, sizeof(ImpartedSpin));
	size += Flagged_Size(flags, 7, sizeof(ImpartedRoll));
	size += Flagged_Size(flags, 7, sizeof(ImpartedPitch));
	size += Flagged_Size(flags, 8, sizeof(UpdatePeriod));
	return(size);
}

unsigned int AdvancedPositionalUpdatePacketClass::Get_Flags() const
{
	unsigned int flags = 0;
	Set_Flag(&flags, 0, Has_Current_Speed());
	Set_Flag(&flags, 1, Has_Set_Speed());
	Set_Flag(&flags, 2, Has_Acceleration());
	Set_Flag(&flags, 3, Has_Rot_Y());
	Set_Flag(&flags, 4, Has_Desired_Y());
	Set_Flag(&flags, 5, Has_Rot_Z());
	Set_Flag(&flags, 6, Has_Desired_Z());
	Set_Flag(&flags, 7, Has_Imparted_Motion());
	Set_Flag(&flags, 8, Has_Update_Period());
	return(flags);
}

bool AdvancedPositionalUpdatePacketClass::Has_Current_Speed() const
{
	return(CurrentSpeed != 0.0f);
}

bool AdvancedPositionalUpdatePacketClass::Has_Set_Speed() const
{
	return(fabs(SetSpeed - CurrentSpeed) >= WWMATH_EPSILON);
}

bool AdvancedPositionalUpdatePacketClass::Has_Acceleration() const
{
	return(Acceleration != 0.0f && fabs(SetSpeed - CurrentSpeed) >= WWMATH_EPSILON);
}

bool AdvancedPositionalUpdatePacketClass::Has_Rot_Y() const
{
	return(fabs(RotY) >= FLAG_EPSILON);
}

bool AdvancedPositionalUpdatePacketClass::Has_Desired_Y() const
{
	if (fabs(RotY) < FLAG_EPSILON) {
		return(false);
	}
	if (RotY > 0.0f && DesiredY == WWMATH_PI) {
		return(false);
	}
	if (RotY < 0.0f && DesiredY == -WWMATH_PI) {
		return(false);
	}
	return(true);
}

bool AdvancedPositionalUpdatePacketClass::Has_Rot_Z() const
{
	return(fabs(RotZ) >= FLAG_EPSILON);
}

bool AdvancedPositionalUpdatePacketClass::Has_Desired_Z() const
{
	if (fabs(RotZ) < FLAG_EPSILON) {
		return(false);
	}
	if (RotZ > 0.0f && DesiredZ == 1000.0f) {
		return(false);
	}
	if (RotZ < 0.0f && DesiredZ == -1000.0f) {
		return(false);
	}
	return(true);
}

bool AdvancedPositionalUpdatePacketClass::Has_Imparted_Motion() const
{
	return(WWMath::Fabs(ImpartedVelocity.X) >= FLAG_EPSILON || WWMath::Fabs(ImpartedVelocity.Y) >= FLAG_EPSILON || WWMath::Fabs(ImpartedVelocity.Z) >= FLAG_EPSILON
		|| fabs(ImpartedSpin) >= FLAG_EPSILON || fabs(ImpartedRoll) >= FLAG_EPSILON || fabs(ImpartedPitch) >= FLAG_EPSILON);
}

bool AdvancedPositionalUpdatePacketClass::Has_Update_Period() const
{
	return(UpdatePeriod != DEFAULT_UPDATE_PERIOD);
}

int AdvancedPositionalUpdatePacketClass::Get_Data_Size()
{
	return(Get_Size(Get_Flags()));
}

int AdvancedPositionalUpdatePacketClass::Get_Flag_Count()
{
	return(9);
}

int AdvancedPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d TimeStamp=%u Position={%f %f %f} Orientation={%f %f %f %f} CurrentSpeed=%f SetSpeed=%f Acceleration=%f RotY=%f DesiredY=%f RotZ=%f DesiredZ=%f ImpartedVelocity={%f %f %f) ImpartedSpin=%f ImpartedRoll=%f ImpartedPitch=%f MovementID=%u UpdatePeriod=%u}", "Advanced_Positional_Update",
		GameID, TimeStamp, Position.X, Position.Y, Position.Z, Orientation.X, Orientation.Y, Orientation.Z, Orientation.W,
		CurrentSpeed, SetSpeed, Acceleration, RotY, DesiredY, RotZ, DesiredZ,
		ImpartedVelocity.X, ImpartedVelocity.Y, ImpartedVelocity.Z, ImpartedSpin, ImpartedRoll, ImpartedPitch, MovementID, UpdatePeriod));
}

bool AdvancedPositionalUpdatePacketClass::Is_Moving()
{
	return(fabs(CurrentSpeed) > 0.00001f || fabs(SetSpeed) > 0.00001f || ImpartedVelocity.Length2() > 0.00001f);
}

AdvancedPositionalUpdatePacketClass *AdvancedPositionalUpdatePacketClass::Clone()
{
	return(new AdvancedPositionalUpdatePacketClass(*this));
}

PlanetPositionalUpdatePacketClass::PlanetPositionalUpdatePacketClass(int game_id, unsigned int time_stamp, const Vector3 &position, int orbit_id, float orbit_dist, float orbit_angle, float orbit_rate, float rotate_angle, float rotate_rate, float tilt_angle) :
	GameID(game_id),
	TimeStamp(time_stamp),
	Position(position),
	OrbitID(orbit_id),
	OrbitDist(orbit_dist),
	OrbitAngle(orbit_angle),
	OrbitRate(orbit_rate),
	RotateAngle(rotate_angle),
	RotateRate(rotate_rate),
	TiltAngle(tilt_angle)
{
}

PlanetPositionalUpdatePacketClass::PlanetPositionalUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&Position, sizeof(Position));
	raw->Get_Data(&OrbitID, sizeof(OrbitID));
	raw->Get_Data(&OrbitDist, sizeof(OrbitDist));
	raw->Get_Data(&OrbitAngle, sizeof(OrbitAngle));
	raw->Get_Data(&OrbitRate, sizeof(OrbitRate));
	raw->Get_Data(&RotateAngle, sizeof(RotateAngle));
	raw->Get_Data(&RotateRate, sizeof(RotateRate));
	raw->Get_Data(&TiltAngle, sizeof(TiltAngle));
}

PacketClass *PlanetPositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&Position, sizeof(Position));
	raw->Add_Data(&OrbitID, sizeof(OrbitID));
	raw->Add_Data(&OrbitDist, sizeof(OrbitDist));
	raw->Add_Data(&OrbitAngle, sizeof(OrbitAngle));
	raw->Add_Data(&OrbitRate, sizeof(OrbitRate));
	raw->Add_Data(&RotateAngle, sizeof(RotateAngle));
	raw->Add_Data(&RotateRate, sizeof(RotateRate));
	raw->Add_Data(&TiltAngle, sizeof(TiltAngle));
	return(raw);
}

int PlanetPositionalUpdatePacketClass::Get_Type()
{
	return(63);
}

int PlanetPositionalUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(TimeStamp) + sizeof(Position) + sizeof(OrbitID) + sizeof(OrbitDist) + sizeof(OrbitAngle) + sizeof(OrbitRate) + sizeof(RotateAngle) + sizeof(RotateRate) + sizeof(TiltAngle));
}

int PlanetPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d TimeStamp=%u OrbitID=%d OrbitDist=%f OrbitAngle=%f OrbitRate=%f RotateAngle=%f RotateRate=%f TiltAngle=%f}", "Planet_Positional_Update", GameID, TimeStamp, OrbitID, OrbitDist, OrbitAngle, OrbitRate, RotateAngle, RotateRate, TiltAngle));
}

#include <string.h>

ComponentPositionalUpdatePacketClass::ComponentPositionalUpdatePacketClass(int priority, int game_id, unsigned int time_stamp, const Vector3 &pos, const Quaternion &orient, const Vector3 &vel, float imparted_decay, float tractor_speed, int tractor_id, int tractor_effect_id) :
	SimplePositionalUpdatePacketClass(priority, game_id, time_stamp, pos, orient, vel),
	ImpartedDecay(imparted_decay),
	TractorSpeed(tractor_speed),
	TractorID(tractor_id),
	TractorEffectID(tractor_effect_id)
{
	Channel = Get_Object_Channel(GameID, 4);
}

ComponentPositionalUpdatePacketClass::ComponentPositionalUpdatePacketClass(PacketClass *raw) :
	SimplePositionalUpdatePacketClass(raw)
{
	raw->Get_Data(&ImpartedDecay, sizeof(ImpartedDecay));
	raw->Get_Data(&TractorSpeed, sizeof(TractorSpeed));
	raw->Get_Data(&TractorID, sizeof(TractorID));
	raw->Get_Data(&TractorEffectID, sizeof(TractorEffectID));
}

PacketClass *ComponentPositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = SimplePositionalUpdatePacketClass::Encode();
	raw->Add_Data(&ImpartedDecay, sizeof(ImpartedDecay));
	raw->Add_Data(&TractorSpeed, sizeof(TractorSpeed));
	raw->Add_Data(&TractorID, sizeof(TractorID));
	raw->Add_Data(&TractorEffectID, sizeof(TractorEffectID));
	return(raw);
}

int ComponentPositionalUpdatePacketClass::Get_Type()
{
	return(70);
}

int ComponentPositionalUpdatePacketClass::Get_Data_Size()
{
	return(SimplePositionalUpdatePacketClass::Get_Data_Size() + sizeof(ImpartedDecay) + sizeof(TractorSpeed) + sizeof(TractorID) + sizeof(TractorEffectID));
}

int ComponentPositionalUpdatePacketClass::Print_Extra(char *buffer, int)
{
	return(sprintf(buffer, " ImpartedDecay=%f TractorSpeed=%f TractorID=%d TractorEffectID=%d", ImpartedDecay, TractorSpeed, TractorID, TractorEffectID));
}

int ComponentPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	strcpy(buffer, "Component_Positional_Update");
	int len = strlen("Component_Positional_Update");
	len += sprintf(buffer + len, " GameID=%d TimeStamp=%u Position=%f %f %f", GameID, TimeStamp, Position.X, Position.Y, Position.Z);
	return(Print_Extra(buffer + len, len) + len);
}

FormationPositionalUpdatePacketClass::FormationPositionalUpdatePacketClass(int game_id, int leader_id, const Vector3 &offset) :
	GameID(game_id),
	LeaderID(leader_id),
	Offset(offset)
{
	Channel = Get_Object_Channel(GameID, -1);
}

FormationPositionalUpdatePacketClass::FormationPositionalUpdatePacketClass(PacketClass *raw) :
	GameID(0),
	LeaderID(0),
	Offset(0.0f, 0.0f, 0.0f)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&LeaderID, sizeof(LeaderID));
	raw->Get_Data(&Offset, sizeof(Offset));
}

PacketClass *FormationPositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(65, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&LeaderID, sizeof(LeaderID));
	raw->Add_Data(&Offset, sizeof(Offset));
	return(raw);
}

int FormationPositionalUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(LeaderID) + sizeof(Offset));
}

int FormationPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d LeaderID=%d Offset={%f %f %f}}", "FormationPositionalUpdate", GameID, LeaderID, Offset.X, Offset.Y, Offset.Z));
}


/*
**	Reconstruction notes (pkupdate.cpp)
**
**	* Client 0x8ABA80-0x8AE7E0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* Opcode 62 (ADVANCED_POSITIONAL_UPDATE) written by hand over FlagPacketClass (pkflag.cpp; builder P3,
**	  2026-10-26): its message has a flag mask (Get_Flags 0x8AD300: one bit per field that differs from
**	  its default, from the Has_ tests 0x8AD690-0x8AD980, which it inlines), the fields always sent, then
**	  the flagged ones; the raw constructor fills the absent ones from the others (SetSpeed from
**	  CurrentSpeed, DesiredY / DesiredZ +-pi / +-1000 by RotY's / RotZ's sign). Its asserts sit on the
**	  client's lines 179-187 and 277-285 (D25); the blank stretches above them hold opcode 8's place.
**	  Build sizes the message before the new (`int size = Get_Size(flags);`: Get_Size in the new's
**	  arguments is evaluated after the allocation) and Get_Size adds one field per statement.
**	* Opcode 8 (SIMPLE_POSITIONAL_UPDATE) written by hand (builder P6, 2026-10-27) in the lines kept for it:
**	  its asserts on the client's lines 80-82 (the value constructor) and 95-97 (the raw one).
**	* Opcode 70 (COMPONENT_POSITIONAL_UPDATE) over 8, written by hand (builder P6, 2026-10-27).
**	* Opcode 65 (FORMATION_POSITIONAL_UPDATE) written by hand (builder P6, 2026-10-27): the object complete.
*/
