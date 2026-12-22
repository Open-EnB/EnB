// Earth & Beyond client (reconstruction): app\packets\pkeffect.cpp. Notes at the end of the file.
#include "pkeffect.h"
#include <stdio.h>

const float Default_Scale = 1.0f;	// 0xB0A394: the effects' default Scale  // NAME 2 builder: what it holds; was DefaultScale (the family's style, camctrl_dock's Default_Speed)
static Vector3 Default_HSV_Shift(0.0f, 0.0f, 0.0f);	// 0xBF4150 (its initialiser 0x8826B0 opens the object)  // NAME 2 builder: order-fit (bssorder), what it holds; was DefaultHSVShift (key 887: the client puts it before Default_Target_Offset, 161). One style tried first (Default_ words, as camctrl_dock.cpp): key 431 < 669; about 20 styles looked at, 14 fit: a coin flip, no evidence beyond the order
static Vector3 Default_Target_Offset(0.0f, 0.0f, 0.0f);	// 0xBF4160 (its initialiser 0x8826E0)  // NAME 2 builder: order-fit (bssorder), what it holds; was DefaultTargetOffset (161)
const float Default_Speedup = 1.0f;	// 0xB0A398: the effects' default Speedup  // NAME 2 builder: what it holds; was DefaultSpeedup


ObjectEffectPacketClass::ObjectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int game_id, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift) :
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	GameID(game_id),
	Duration((short)duration.Get()),
	EffectDescID(effect_desc_id),
	Scale(scale),
	HSVShift(hsv_shift)
{
	if (Duration < 0) {
		Duration = -1;
	}
	Channel = Get_Object_Channel(GameID, -1);
}

ObjectEffectPacketClass::ObjectEffectPacketClass(PacketClass *raw) :
	EffectID(0),
	TimeStamp(0),
	GameID(0),
	Duration(0),
	EffectDescID(0),
	Scale(Default_Scale),
	HSVShift(Default_HSV_Shift)
{
	unsigned int flags = 0;
	Read_Flags(raw, &flags);
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	Get_Flagged(raw, flags, 0, &EffectID, sizeof(EffectID));
	Get_Flagged(raw, flags, 1, &TimeStamp, sizeof(TimeStamp));
	Get_Flagged(raw, flags, 2, &Duration, sizeof(Duration));
	Get_Flagged(raw, flags, 3, &Scale, sizeof(Scale));
	Get_Flagged(raw, flags, 4, &HSVShift.X, sizeof(HSVShift.X));
	Get_Flagged(raw, flags, 5, &HSVShift.Y, sizeof(HSVShift.Y));
	Get_Flagged(raw, flags, 6, &HSVShift.Z, sizeof(HSVShift.Z));
}

PacketClass *ObjectEffectPacketClass::Encode()
{
	unsigned int flags = Get_Flags();
	int size = Get_Size(flags);
	PacketClass *raw = new PacketClass(9, size);
	Write_Flags(raw, flags);
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	Add_Flagged(raw, flags, 0, &EffectID, sizeof(EffectID));
	Add_Flagged(raw, flags, 1, &TimeStamp, sizeof(TimeStamp));
	Add_Flagged(raw, flags, 2, &Duration, sizeof(Duration));
	Add_Flagged(raw, flags, 3, &Scale, sizeof(Scale));
	Add_Flagged(raw, flags, 4, &HSVShift.X, sizeof(HSVShift.X));
	Add_Flagged(raw, flags, 5, &HSVShift.Y, sizeof(HSVShift.Y));
	Add_Flagged(raw, flags, 6, &HSVShift.Z, sizeof(HSVShift.Z));
	return(raw);
}

int ObjectEffectPacketClass::Get_Size(unsigned int flags)
{
	int size = Get_Flag_Size() + sizeof(GameID) + sizeof(EffectDescID);
	size += Flagged_Size(flags, 0, sizeof(EffectID));
	size += Flagged_Size(flags, 1, sizeof(TimeStamp));
	size += Flagged_Size(flags, 2, sizeof(Duration));
	size += Flagged_Size(flags, 3, sizeof(Scale));
	size += Flagged_Size(flags, 4, sizeof(HSVShift.X));
	size += Flagged_Size(flags, 5, sizeof(HSVShift.Y));
	size += Flagged_Size(flags, 6, sizeof(HSVShift.Z));
	return(size);
}

unsigned int ObjectEffectPacketClass::Get_Flags()
{
	unsigned int flags = 0;
	Set_Flag(&flags, 0, EffectID != 0);
	Set_Flag(&flags, 1, TimeStamp != 0);
	Set_Flag(&flags, 2, Duration != 0);
	Set_Flag(&flags, 3, Scale != Default_Scale);
	Set_Flag(&flags, 4, HSVShift.X != Default_HSV_Shift.X);
	Set_Flag(&flags, 5, HSVShift.Y != Default_HSV_Shift.Y);
	Set_Flag(&flags, 5, HSVShift.Z != Default_HSV_Shift.Z);
	return(flags);
}

int ObjectEffectPacketClass::Get_Data_Size()
{
	return(Get_Size(Get_Flags()));
}

int ObjectEffectPacketClass::Get_Flag_Count()
{
	return(7);
}

int ObjectEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u GameID=%d Duration=%hd EffectDescID=%hdw Scale=%f HSVShift=%f %f %f}", "Object_Effect", EffectID, TimeStamp, GameID, Duration, EffectDescID, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z));
}


PointEffectPacketClass::PointEffectPacketClass(int effect_id, const DurationClass &time_stamp, const Vector3 &location, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift) :
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	Location(location),
	Duration((short)duration.Get()),
	EffectDescID(effect_desc_id),
	Scale(scale),
	HSVShift(hsv_shift)
{
	if (Duration < 0) {
		Duration = -1;
	}
}

PointEffectPacketClass::PointEffectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&EffectID, sizeof(EffectID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&Location, sizeof(Location));
	raw->Get_Data(&Duration, sizeof(Duration));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Get_Data(&Scale, sizeof(Scale));
	raw->Get_Data(&HSVShift, sizeof(HSVShift));
}

PacketClass *PointEffectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(10, Get_Data_Size());
	raw->Add_Data(&EffectID, sizeof(EffectID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&Location, sizeof(Location));
	raw->Add_Data(&Duration, sizeof(Duration));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Add_Data(&Scale, sizeof(Scale));
	raw->Add_Data(&HSVShift, sizeof(HSVShift));
	return(raw);
}

int PointEffectPacketClass::Get_Data_Size()
{
	return(sizeof(EffectID) + sizeof(TimeStamp) + sizeof(Location) + sizeof(Duration) + sizeof(EffectDescID) + sizeof(Scale) + sizeof(HSVShift));
}

int PointEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u Location=%f %f %f Duration=%hd EffectDescID=%hd Scale=%f HSVShift=%f %f %f}", "Point_Effect", EffectID, TimeStamp, Location.X, Location.Y, Location.Z, Duration, EffectDescID, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z));
}


ObjectToObjectEffectPacketClass::ObjectToObjectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, const DurationClass &duration, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, bool outside_target_radius, float scale, const Vector3 &hsv_shift, float speedup) :  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, outside_target_radius 2, scale 2, hsv_shift 2, speedup 2]
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	SourceGameID(source_game_id),
	SourceLego(source_lego),
	TargetGameID(target_game_id),
	Duration((short)duration.Get()),
	EffectDescID(effect_desc_id),
	Unknown34(unknown34),
	Unknown36(unknown36),
	OutsideTargetRadius(outside_target_radius),
	TargetOffset(target_offset),
	Scale(scale),
	HSVShift(hsv_shift),
	Speedup(speedup)
{
	Channel = Get_Object_Channel(TargetGameID, -1);
}

ObjectToObjectEffectPacketClass::ObjectToObjectEffectPacketClass(PacketClass *raw) :
	EffectID(0),
	TimeStamp(0),
	SourceGameID(0),
	TargetGameID(0),
	Duration(0),
	EffectDescID(0),
	Unknown34(0),
	Unknown36(0),
	OutsideTargetRadius(false),
	TargetOffset(Default_Target_Offset),
	Scale(Default_Scale),
	HSVShift(Default_HSV_Shift),
	Speedup(Default_Speedup)
{
	unsigned int flags = 0;
	Read_Flags(raw, &flags);
	raw->Get_Data(&SourceGameID, sizeof(SourceGameID));
	raw->Get_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	char *name = raw->Get_String();
	if (name != NULL) {
		SourceLego = std::string(name);
		delete [] name;
	}
	Get_Flagged(raw, flags, 0, &EffectID, sizeof(EffectID));
	Get_Flagged(raw, flags, 1, &TimeStamp, sizeof(TimeStamp));
	Get_Flagged(raw, flags, 2, &Duration, sizeof(Duration));
	Get_Flagged(raw, flags, 6, &TargetOffset, sizeof(TargetOffset));
	Get_Flagged(raw, flags, 3, &Unknown34, sizeof(Unknown34));
	Get_Flagged(raw, flags, 4, &Unknown36, sizeof(Unknown36));
	Get_Flagged(raw, flags, 7, &Scale, sizeof(Scale));
	Get_Flagged(raw, flags, 8, &HSVShift.X, sizeof(HSVShift.X));
	Get_Flagged(raw, flags, 9, &HSVShift.Y, sizeof(HSVShift.Y));
	Get_Flagged(raw, flags, 10, &HSVShift.Z, sizeof(HSVShift.Z));
	Get_Flagged(raw, flags, 11, &Speedup, sizeof(Speedup));
	if (Is_Flag_Set(flags, 5)) {
		OutsideTargetRadius = true;
	}
}

PacketClass *ObjectToObjectEffectPacketClass::Encode()
{
	unsigned int flags = Get_Flags();
	int size = Get_Size(flags);
	PacketClass *raw = new PacketClass(11, size);
	Write_Flags(raw, flags);
	raw->Add_Data(&SourceGameID, sizeof(SourceGameID));
	raw->Add_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Add_String(SourceLego.Get_Name().c_str());
	Add_Flagged(raw, flags, 0, &EffectID, sizeof(EffectID));
	Add_Flagged(raw, flags, 1, &TimeStamp, sizeof(TimeStamp));
	Add_Flagged(raw, flags, 2, &Duration, sizeof(Duration));
	Add_Flagged(raw, flags, 6, &TargetOffset, sizeof(TargetOffset));
	Add_Flagged(raw, flags, 3, &Unknown34, sizeof(Unknown34));
	Add_Flagged(raw, flags, 4, &Unknown36, sizeof(Unknown36));
	Add_Flagged(raw, flags, 7, &Scale, sizeof(Scale));
	Add_Flagged(raw, flags, 8, &HSVShift.X, sizeof(HSVShift.X));
	Add_Flagged(raw, flags, 9, &HSVShift.Y, sizeof(HSVShift.Y));
	Add_Flagged(raw, flags, 10, &HSVShift.Z, sizeof(HSVShift.Z));
	Add_Flagged(raw, flags, 11, &Speedup, sizeof(Speedup));
	return(raw);
}

int ObjectToObjectEffectPacketClass::Get_Data_Size()
{
	return(Get_Size(Get_Flags()));
}

int ObjectToObjectEffectPacketClass::Get_Size(unsigned int flags)
{
	int size = Get_Flag_Size() + sizeof(SourceGameID) + sizeof(TargetGameID) + sizeof(EffectDescID);
	size += PacketClass::Get_Size(SourceLego.Get_Name().c_str());
	size += Flagged_Size(flags, 0, sizeof(EffectID));
	size += Flagged_Size(flags, 1, sizeof(TimeStamp));
	size += Flagged_Size(flags, 2, sizeof(Duration));
	size += Flagged_Size(flags, 6, sizeof(TargetOffset));
	size += Flagged_Size(flags, 3, sizeof(Unknown34));
	size += Flagged_Size(flags, 4, sizeof(Unknown36));
	size += Flagged_Size(flags, 7, sizeof(Scale));
	size += Flagged_Size(flags, 8, sizeof(HSVShift.X));
	size += Flagged_Size(flags, 9, sizeof(HSVShift.Y));
	size += Flagged_Size(flags, 10, sizeof(HSVShift.Z));
	size += Flagged_Size(flags, 11, sizeof(Speedup));
	return(size);
}

unsigned int ObjectToObjectEffectPacketClass::Get_Flags()
{
	unsigned int flags = 0;
	Set_Flag(&flags, 0, EffectID != 0);
	Set_Flag(&flags, 1, TimeStamp != 0);
	Set_Flag(&flags, 2, Duration != 0);
	Set_Flag(&flags, 6, TargetOffset != Default_Target_Offset);
	Set_Flag(&flags, 3, Unknown34 != 0);
	Set_Flag(&flags, 4, Unknown36 != 0);
	Set_Flag(&flags, 7, Scale != Default_Scale);
	Set_Flag(&flags, 8, HSVShift.X != Default_HSV_Shift.X);
	Set_Flag(&flags, 9, HSVShift.Y != Default_HSV_Shift.Y);
	Set_Flag(&flags, 10, HSVShift.Z != Default_HSV_Shift.Z);
	Set_Flag(&flags, 11, Speedup != Default_Speedup);
	Set_Flag(&flags, 5, OutsideTargetRadius);
	return(flags);
}

int ObjectToObjectEffectPacketClass::Get_Flag_Count()
{
	return(12);
}

int ObjectToObjectEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u SourceGameID=%d TargetGameID=%d Duration=%hd EffectDescID=%hd OutsideTargetRadius=%d TargetOffset=%f %f %f Scale=%f HSVShift=%f %f %f Speedup=%f}", "Object_To_Object_Effect",
		EffectID, TimeStamp, SourceGameID, TargetGameID, Duration, EffectDescID, OutsideTargetRadius, TargetOffset.X, TargetOffset.Y, TargetOffset.Z, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z, Speedup));
}


ObjectToEffectEffectPacketClass::ObjectToEffectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, const DurationClass &duration, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, float scale, const Vector3 &hsv_shift, float speedup) :  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, scale 2, hsv_shift 2, speedup 2]
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	SourceGameID(source_game_id),
	SourceLego(source_lego),
	TargetGameID(target_game_id),
	Duration((short)duration.Get()),
	EffectDescID(effect_desc_id),
	Unknown34(unknown34),
	Unknown36(unknown36),
	TargetOffset(target_offset),
	Scale(scale),
	HSVShift(hsv_shift),
	Speedup(speedup)
{
	Channel = Get_Object_Channel(source_game_id, -1);
}

ObjectToEffectEffectPacketClass::ObjectToEffectEffectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&EffectID, sizeof(EffectID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&SourceGameID, sizeof(SourceGameID));
	char *name = raw->Get_String();
	if (name != NULL) {
		SourceLego = std::string(name);
		delete [] name;
	}
	raw->Get_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Get_Data(&Duration, sizeof(Duration));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Get_Data(&TargetOffset, sizeof(TargetOffset));
	raw->Get_Data(&Unknown34, sizeof(Unknown34));
	raw->Get_Data(&Unknown36, sizeof(Unknown36));
	raw->Get_Data(&Scale, sizeof(Scale));
	raw->Get_Data(&HSVShift, sizeof(HSVShift));
	raw->Get_Data(&Speedup, sizeof(Speedup));
}

PacketClass *ObjectToEffectEffectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(12, Get_Data_Size());
	raw->Add_Data(&EffectID, sizeof(EffectID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&SourceGameID, sizeof(SourceGameID));
	raw->Add_String(SourceLego.Get_Name().c_str());
	raw->Add_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Add_Data(&Duration, sizeof(Duration));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Add_Data(&TargetOffset, sizeof(TargetOffset));
	raw->Add_Data(&Unknown34, sizeof(Unknown34));
	raw->Add_Data(&Unknown36, sizeof(Unknown36));
	raw->Add_Data(&Scale, sizeof(Scale));
	raw->Add_Data(&HSVShift, sizeof(HSVShift));
	raw->Add_Data(&Speedup, sizeof(Speedup));
	return(raw);
}

int ObjectToEffectEffectPacketClass::Get_Data_Size()
{
	std::string name = SourceLego.Get_Name();
	return(PacketClass::Get_Size(name.c_str()) + sizeof(EffectID) + sizeof(TimeStamp) + sizeof(SourceGameID) + sizeof(TargetGameID) + sizeof(Duration) + sizeof(EffectDescID) + sizeof(TargetOffset) + sizeof(Unknown34) + sizeof(Unknown36) + sizeof(Scale) + sizeof(HSVShift) + sizeof(Speedup));
}

int ObjectToEffectEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u SourceGameID=%d TargetGameID=%d Duration=%hd EffectDescID=%hd TargetOffset=%f %f %f Scale=%f HSVShift=%f %f %f Speedup=%f}", "Object_To_Effect_Effect",
		EffectID, TimeStamp, SourceGameID, TargetGameID, Duration, EffectDescID, TargetOffset.X, TargetOffset.Y, TargetOffset.Z, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z, Speedup));
}


ObjectToPointEffectPacketClass::ObjectToPointEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, const Vector3 &target_point, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift, float speedup) :  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_point 2, duration 2, effect_desc_id 2, scale 2, hsv_shift 2, speedup 2]
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	SourceGameID(source_game_id),
	SourceLego(source_lego),
	TargetPoint(target_point),
	Duration((short)duration.Get()),
	EffectDescID(effect_desc_id),
	Scale(scale),
	HSVShift(hsv_shift),
	Speedup(speedup)
{
	Channel = Get_Object_Channel(SourceGameID, -1);
}

ObjectToPointEffectPacketClass::ObjectToPointEffectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&EffectID, sizeof(EffectID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&SourceGameID, sizeof(SourceGameID));
	char *name = raw->Get_String();
	if (name != NULL) {
		SourceLego = std::string(name);
		delete [] name;
	}
	raw->Get_Data(&TargetPoint, sizeof(TargetPoint));
	raw->Get_Data(&Duration, sizeof(Duration));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Get_Data(&Scale, sizeof(Scale));
	raw->Get_Data(&HSVShift, sizeof(HSVShift));
	raw->Get_Data(&Speedup, sizeof(Speedup));
}

PacketClass *ObjectToPointEffectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(13, Get_Data_Size());
	raw->Add_Data(&EffectID, sizeof(EffectID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&SourceGameID, sizeof(SourceGameID));
	raw->Add_String(SourceLego.Get_Name().c_str());
	raw->Add_Data(&TargetPoint, sizeof(TargetPoint));
	raw->Add_Data(&Duration, sizeof(Duration));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Add_Data(&Scale, sizeof(Scale));
	raw->Add_Data(&HSVShift, sizeof(HSVShift));
	raw->Add_Data(&Speedup, sizeof(Speedup));
	return(raw);
}

int ObjectToPointEffectPacketClass::Get_Data_Size()
{
	std::string name = SourceLego.Get_Name();
	return(PacketClass::Get_Size(name.c_str()) + sizeof(EffectID) + sizeof(TimeStamp) + sizeof(SourceGameID) + sizeof(TargetPoint) + sizeof(Duration) + sizeof(EffectDescID) + sizeof(Scale) + sizeof(HSVShift) + sizeof(Speedup));
}

int ObjectToPointEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u SourceGameID=%d TargetPoint={...} Duration=%hd EffectDescID=%hd Scale=%f HSVShift=%f %f %f Speedup=%f}", "Object_To_Point_Effect",
		EffectID, TimeStamp, SourceGameID, Duration, EffectDescID, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z, Speedup));
}


ObjectToObjectDurationLinkedEffectPacketClass::ObjectToObjectDurationLinkedEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, short duration_linked_effect_desc_id, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, bool outside_target_radius, float scale, const Vector3 &hsv_shift, float speedup) :  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration_linked_effect_desc_id 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, outside_target_radius 2, scale 2, hsv_shift 2, speedup 2]
	EffectID(effect_id),
	TimeStamp(time_stamp.Get()),
	SourceGameID(source_game_id),
	SourceLego(source_lego),
	TargetGameID(target_game_id),
	DurationLinkedEffectDescID(duration_linked_effect_desc_id),
	EffectDescID(effect_desc_id),
	Unknown34(unknown34),
	Unknown36(unknown36),
	OutsideTargetRadius(outside_target_radius),
	TargetOffset(target_offset),
	Scale(scale),
	HSVShift(hsv_shift),
	Speedup(speedup)
{
	Channel = Get_Object_Channel(TargetGameID, -1);
}

ObjectToObjectDurationLinkedEffectPacketClass::ObjectToObjectDurationLinkedEffectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&EffectID, sizeof(EffectID));
	raw->Get_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Get_Data(&SourceGameID, sizeof(SourceGameID));
	char *name = raw->Get_String();
	if (name != NULL) {
		SourceLego = std::string(name);
		delete [] name;
	}
	raw->Get_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Get_Data(&DurationLinkedEffectDescID, sizeof(DurationLinkedEffectDescID));
	raw->Get_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Get_Data(&TargetOffset, sizeof(TargetOffset));
	raw->Get_Data(&Unknown34, sizeof(Unknown34));
	raw->Get_Data(&Unknown36, sizeof(Unknown36));
	raw->Get_Data(&OutsideTargetRadius, sizeof(OutsideTargetRadius));
	raw->Get_Data(&Scale, sizeof(Scale));
	raw->Get_Data(&HSVShift, sizeof(HSVShift));
	raw->Get_Data(&Speedup, sizeof(Speedup));
}

PacketClass *ObjectToObjectDurationLinkedEffectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(14, Get_Data_Size());
	raw->Add_Data(&EffectID, sizeof(EffectID));
	raw->Add_Data(&TimeStamp, sizeof(TimeStamp));
	raw->Add_Data(&SourceGameID, sizeof(SourceGameID));
	raw->Add_String(SourceLego.Get_Name().c_str());
	raw->Add_Data(&TargetGameID, sizeof(TargetGameID));
	raw->Add_Data(&DurationLinkedEffectDescID, sizeof(DurationLinkedEffectDescID));
	raw->Add_Data(&EffectDescID, sizeof(EffectDescID));
	raw->Add_Data(&TargetOffset, sizeof(TargetOffset));
	raw->Add_Data(&Unknown34, sizeof(Unknown34));
	raw->Add_Data(&Unknown36, sizeof(Unknown36));
	raw->Add_Data(&OutsideTargetRadius, sizeof(OutsideTargetRadius));
	raw->Add_Data(&Scale, sizeof(Scale));
	raw->Add_Data(&HSVShift, sizeof(HSVShift));
	raw->Add_Data(&Speedup, sizeof(Speedup));
	return(raw);
}

int ObjectToObjectDurationLinkedEffectPacketClass::Get_Data_Size()
{
	std::string name = SourceLego.Get_Name();
	return(PacketClass::Get_Size(name.c_str()) + sizeof(EffectID) + sizeof(TimeStamp) + sizeof(SourceGameID) + sizeof(TargetGameID) + sizeof(DurationLinkedEffectDescID) + sizeof(EffectDescID) + sizeof(TargetOffset) + sizeof(Unknown34) + sizeof(Unknown36) + sizeof(OutsideTargetRadius) + sizeof(Scale) + sizeof(HSVShift) + sizeof(Speedup));
}

int ObjectToObjectDurationLinkedEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d TimeStamp=%u SourceGameID=%d TargetGameID=%d DurationLinkedEffectDescID=%hd EffectDescID=%hd OutsideTargetRadius=%d TargetOffset=%f %f %f Scale=%f HSVShift=%f %f %f Speedup=%f}", "Object_To_Object_Duration_Linked_Effect",
		EffectID, TimeStamp, SourceGameID, TargetGameID, DurationLinkedEffectDescID, EffectDescID, OutsideTargetRadius, TargetOffset.X, TargetOffset.Y, TargetOffset.Z, Scale, HSVShift.X, HSVShift.Y, HSVShift.Z, Speedup));
}

RemoveEffectPacketClass::RemoveEffectPacketClass(int effect_id, int game_id) : EffectID(effect_id)
{
	Channel = Get_Object_Channel(game_id, -1);
}

RemoveEffectPacketClass::RemoveEffectPacketClass(PacketClass *raw)
{
	raw->Get_Data(&EffectID, sizeof(EffectID));
}

PacketClass *RemoveEffectPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(15, Get_Data_Size());
	raw->Add_Data(&EffectID, sizeof(EffectID));
	return(raw);
}

int RemoveEffectPacketClass::Get_Data_Size()
{
	return(sizeof(EffectID));
}

int RemoveEffectPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {EffectID=%d}", "Remove_Effect", EffectID));
}


/*
**	Reconstruction notes (pkeffect.cpp)
**
**	* Client 0x882710-0x885FD0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* Opcode 9 (OBJECT_EFFECT) and PointEffect's value constructor written by hand (builder P3, 2026-10-26):
**	  9 derives from FlagPacketClass (pkflag.cpp); Get_Flags 0x882F20 sets bit 5 for HSVShift's Y and
**	  again for its Z, so bit 6 is counted and read but never sent (the client's). The defaults Scale
**	  and HSVShift are the client's data (0xB0A394, the static 0xBF4150): compared from memory, not as
**	  constants. The value constructors take the times as 64-bit spans (duration.h's Get, its
**	  FAIL_IF on line 190).
**
*/
