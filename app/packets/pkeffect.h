// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkeffect.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x882710-0x885FD0 (opcodes 9-15).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKEFFECT_H  // NAME 2 d24 [pkeffect.h]: pk + the stem of the *EffectPacketClass family, between pkdirlock and pkemote in retail's object order (D289); was pkpointeffect
#define PKEFFECT_H

#include "pkflag.h"
#include "shared\duration.h"
#include "vector3.h"
#include "..\common\lego_identifier.h"

// opcode 9 (0x0009, OBJECT_EFFECT): vtable 0xB0A3A0, constructor 0x882980, 0x30 bytes
class ObjectEffectPacketClass : public FlagPacketClass
{
public:
	ObjectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int game_id, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift);	// 0x882710
	ObjectEffectPacketClass(PacketClass *raw);	// 0x882980
	virtual PacketClass *Encode();	// +0x04 0x882B40  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x734DF0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x883060
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x883250  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x8828C0
	virtual int Get_Flag_Count();	// +0x28 0x883230 (7)

	int Get_Size(unsigned int flags);	// 0x882E90 (the payload's bytes for these flags)  // NAME 2: what it returns
	private: unsigned int Get_Flags(); public:	// 0x882F20 (the bit of each field that differs from its default; HSVShift's Z sets bit 5 again, so bit 6 is never sent)  // NAME 2: what it returns

	int EffectID;	// +0x0C (flag 0)  // NAME 2 gen: the client's Print text 'EffectID='
	unsigned int TimeStamp;	// +0x10 (flag 1)  // NAME 2 gen: the client's Print text 'TimeStamp='
	int GameID;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	short Duration;	// +0x18 (flag 2; -1 for a negative one)  // NAME 2 gen: the client's Print text 'Duration='
	short EffectDescID;	// +0x1A  // NAME 2 gen: the client's Print text 'EffectDescID='
	float Scale;	// +0x1C (flag 3; 1 by default)  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x20 (flags 4, 5, 6; Default_HSV_Shift by default)  // NAME 2 gen: the client's Print text 'HSVShift='
	int Channel;	// +0x2C (VirtualPacketClass::Get_Object_Channel of GameID; not read from the message)  // NAME 2: Get_Channel returns it
};

// opcode 10 (0x000A, POINT_EFFECT): vtable 0xB0A408, constructor 0x8834D0, 0x34 bytes
class PointEffectPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	PointEffectPacketClass(int effect_id, const DurationClass &time_stamp, const Vector3 &location, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift);	// 0x8832D0
	PointEffectPacketClass(PacketClass *raw);	// 0x8834D0
	virtual PacketClass *Encode();	// +0x04 0x8835C0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735000 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8836E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x883700  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int EffectID;	// +0x0C  // NAME 2 gen: the client's Print text 'EffectID='
	int TimeStamp;	// +0x10  // NAME 2 gen: the client's Print text 'TimeStamp='
	Vector3 Location;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Location='
	short Duration;	// +0x20  // NAME 2 gen: the client's Print text 'Duration='
	short EffectDescID;	// +0x22  // NAME 2 gen: the client's Print text 'EffectDescID='
	float Scale;	// +0x24  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x28  // NAME 2 gen: the client's Print text 'HSVShift='
};

// opcode 11 (0x000B, OBJECT_TO_OBJECT_EFFECT): vtable 0xB0A438, constructor 0x883A60, 0x60 bytes
class ObjectToObjectEffectPacketClass : public FlagPacketClass
{
public:
	ObjectToObjectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, const DurationClass &duration, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, bool outside_target_radius, float scale, const Vector3 &hsv_shift, float speedup);  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, outside_target_radius 2, scale 2, hsv_shift 2, speedup 2]: 0x883790
	ObjectToObjectEffectPacketClass(PacketClass *raw);	// 0x883A60
	virtual PacketClass *Encode();	// +0x04 0x883DD0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735280 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x884020
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x884410  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x8839A0
	virtual int Get_Flag_Count();	// +0x28 0x8843F0 (12)

	int Get_Size(unsigned int flags);	// 0x884050 (the payload's bytes for these flags)  // NAME 2: what it returns
	unsigned int Get_Flags();	// 0x8841D0 (the bit of each field that differs from its default)  // NAME 2: what it returns

	int EffectID;	// +0x0C (flag 0)  // NAME 2 gen: the client's Print text 'EffectID='
	unsigned int TimeStamp;	// +0x10 (flag 1)  // NAME 2 gen: the client's Print text 'TimeStamp='
	int SourceGameID;	// +0x14  // NAME 2 gen: the client's Print text 'SourceGameID='
	LegoBoneNameClass SourceLego;	// +0x18 (sent as its name)  // NAME 2: what it holds
	int TargetGameID;	// +0x2C  // NAME 2 gen: the client's Print text 'TargetGameID='
	short Duration;	// +0x30 (flag 2)  // NAME 2 gen: the client's Print text 'Duration='
	short EffectDescID;	// +0x32  // NAME 2 gen: the client's Print text 'EffectDescID='
	short Unknown34;	// +0x34 (flag 3; not printed)
	short Unknown36;	// +0x36 (flag 4; not printed)
	bool OutsideTargetRadius;	// +0x38 (flag 5, no data)  // NAME 2 gen: the client's Print text 'OutsideTargetRadius='
	Vector3 TargetOffset;	// +0x3C (flag 6; Default_Target_Offset by default)  // NAME 2 gen: the client's Print text 'TargetOffset='
	float Scale;	// +0x48 (flag 7; 1 by default)  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x4C (flags 8, 9, 10; Default_HSV_Shift by default)  // NAME 2 gen: the client's Print text 'HSVShift='
	float Speedup;	// +0x58 (flag 11; 1 by default)  // NAME 2 gen: the client's Print text 'Speedup='
	int Channel;	// +0x5C (VirtualPacketClass::Get_Object_Channel of TargetGameID; not read from the message)  // NAME 2: Get_Channel returns it
};

// opcode 12 (0x000C, ?): vtable 0xB0A46C, constructor 0x884790, 0x5C bytes
class ObjectToEffectEffectPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ObjectToEffectEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, const DurationClass &duration, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, float scale, const Vector3 &hsv_shift, float speedup);  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, scale 2, hsv_shift 2, speedup 2]: 0x8844D0
	ObjectToEffectEffectPacketClass(PacketClass *raw);	// 0x884790
	virtual PacketClass *Encode();	// +0x04 0x8849E0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735520 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x884BC0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x884C80  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x8846D0

	int EffectID;	// +0x0C  // NAME 2 gen: the client's Print text 'EffectID='
	unsigned int TimeStamp;	// +0x10  // NAME 2 gen: the client's Print text 'TimeStamp='
	int SourceGameID;	// +0x14  // NAME 2 gen: the client's Print text 'SourceGameID='
	LegoBoneNameClass SourceLego;	// +0x18 (sent as its name)  // NAME 2: what it holds
	int TargetGameID;	// +0x2C  // NAME 2 gen: the client's Print text 'TargetGameID='
	short Duration;	// +0x30  // NAME 2 gen: the client's Print text 'Duration='
	short EffectDescID;	// +0x32  // NAME 2 gen: the client's Print text 'EffectDescID='
	short Unknown34;	// +0x34 (not printed)
	short Unknown36;	// +0x36 (not printed)
	Vector3 TargetOffset;	// +0x38  // NAME 2 gen: the client's Print text 'TargetOffset='
	float Scale;	// +0x44  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x48  // NAME 2 gen: the client's Print text 'HSVShift='
	float Speedup;	// +0x54  // NAME 2 gen: the client's Print text 'Speedup='
	int Channel;	// +0x58 (VirtualPacketClass::Get_Object_Channel of SourceGameID; not read from the message)  // NAME 2: Get_Channel returns it
};

// opcode 13 (0x000D, ?): vtable 0xB0A49C, constructor 0x884FC0, 0x54 bytes
class ObjectToPointEffectPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ObjectToPointEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, const Vector3 &target_point, const DurationClass &duration, short effect_desc_id, float scale, const Vector3 &hsv_shift, float speedup);  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_point 2, duration 2, effect_desc_id 2, scale 2, hsv_shift 2, speedup 2]: 0x884D20
	ObjectToPointEffectPacketClass(PacketClass *raw);	// 0x884FC0
	virtual PacketClass *Encode();	// +0x04 0x8851E0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735B00 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8853A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x885460  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x884F00

	int EffectID;	// +0x0C  // NAME 2 gen: the client's Print text 'EffectID='
	unsigned int TimeStamp;	// +0x10  // NAME 2 gen: the client's Print text 'TimeStamp='
	int SourceGameID;	// +0x14  // NAME 2 gen: the client's Print text 'SourceGameID='
	LegoBoneNameClass SourceLego;	// +0x18 (sent as its name)  // NAME 2: what it holds
	Vector3 TargetPoint;	// +0x2C (printed as '{...}')  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TargetPoint='
	short Duration;	// +0x38  // NAME 2 gen: the client's Print text 'Duration='
	short EffectDescID;	// +0x3A  // NAME 2 gen: the client's Print text 'EffectDescID='
	float Scale;	// +0x3C  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x40  // NAME 2 gen: the client's Print text 'HSVShift='
	float Speedup;	// +0x4C  // NAME 2 gen: the client's Print text 'Speedup='
	int Channel;	// +0x50 (VirtualPacketClass::Get_Object_Channel of SourceGameID; not read from the message)  // NAME 2: Get_Channel returns it
};

// opcode 14 (0x000E, OBJECT_TO_OBJECT_LINKED_EFFECT): vtable 0xB0A4CC, constructor 0x885750, 0x60 bytes
class ObjectToObjectDurationLinkedEffectPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ObjectToObjectDurationLinkedEffectPacketClass(int effect_id, const DurationClass &time_stamp, int source_game_id, const LegoBoneNameClass &source_lego, int target_game_id, short duration_linked_effect_desc_id, short effect_desc_id, const Vector3 &target_offset, short unknown34, short unknown36, bool outside_target_radius, float scale, const Vector3 &hsv_shift, float speedup);  // NAME 2 builder [effect_id 2, time_stamp 2, source_game_id 2, source_lego 2, target_game_id 2, duration_linked_effect_desc_id 2, effect_desc_id 2, target_offset 2, unknown34 1, unknown36 1, outside_target_radius 2, scale 2, hsv_shift 2, speedup 2]: 0x8854E0
	ObjectToObjectDurationLinkedEffectPacketClass(PacketClass *raw);	// 0x885750
	virtual PacketClass *Encode();	// +0x04 0x8859B0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735880 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x885BB0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x885C70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x885690

	int EffectID;	// +0x0C  // NAME 2 gen: the client's Print text 'EffectID='
	unsigned int TimeStamp;	// +0x10  // NAME 2 gen: the client's Print text 'TimeStamp='
	int SourceGameID;	// +0x14  // NAME 2 gen: the client's Print text 'SourceGameID='
	LegoBoneNameClass SourceLego;	// +0x18 (sent as its name)  // NAME 2: what it holds
	int TargetGameID;	// +0x2C  // NAME 2 gen: the client's Print text 'TargetGameID='
	short DurationLinkedEffectDescID;	// +0x30  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'DurationLinkedEffectDescID='
	short EffectDescID;	// +0x32  // NAME 2 gen: the client's Print text 'EffectDescID='
	short Unknown34;	// +0x34 (not printed)
	short Unknown36;	// +0x36 (not printed)
	bool OutsideTargetRadius;	// +0x38  // NAME 2 gen: the client's Print text 'OutsideTargetRadius='
	Vector3 TargetOffset;	// +0x3C  // NAME 2 gen: the client's Print text 'TargetOffset='
	float Scale;	// +0x48  // NAME 2 gen: the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x4C  // NAME 2 gen: the client's Print text 'HSVShift='
	float Speedup;	// +0x58  // NAME 2 gen: the client's Print text 'Speedup='
	int Channel;	// +0x5C (VirtualPacketClass::Get_Object_Channel of TargetGameID; not read from the message)  // NAME 2: Get_Channel returns it
};

// opcode 15 (0x000F, REMOVE_EFFECT): vtable 0xB0A4FC, constructor 0x885E30, 0x14 bytes
class RemoveEffectPacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	RemoveEffectPacketClass(int effect_id, int game_id);	// 0x885D30  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	RemoveEffectPacketClass(PacketClass *raw);	// 0x885E30
	virtual PacketClass *Encode();	// +0x04 0x885EC0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735D50 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x885F80
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x885FA0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x885DC0

	int EffectID;	// +0x0C  // NAME 2 gen: the client's Print text 'EffectID='
	int Channel;	// +0x10	// NAME 3 agree qwen+sonnet; was Unknown10
};

#endif
