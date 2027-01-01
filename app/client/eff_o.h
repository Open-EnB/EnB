// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\eff_o.h (name assumed from eff_o.cpp)
**
**	eff_o.cpp's effect object: ClientClass's second list (+0x444, keyed by ID). The base class
**	(vtable 0xB0002C, 0x80 bytes, constructor 0x6E6710, destructor 0x6E6930) holds the effect's
**	timing (client time +0x10BC against StartTime, Duration rounded up to CycleTime), its linked
**	effects (+0x5C started with it, +0x60 started when it ends), its sound and its camera. The
**	unary end (vtable 0xB00060, constructor 0x6E7540) and the binary end (vtable 0xB0009C,
**	constructor 0x6E7D70) derive from it; the effect packets reach them through slots +0x10 / +0x14.
**
**	client.h declares the class as far as the client's lists need it; with EFF_O_H defined first
**	(eff_o.cpp) it leaves the declaration to this header.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef EFF_O_H  // NAME 2 d24 [eff_o.h]: header name assumed from the client's eff_o.cpp
#define EFF_O_H

#include "hashlist.h"
#include "refcount.h"
#include "vector3.h"
#include "matrix3d.h"
#include "..\common\lego_identifier.h"

class ClientClass;
class ClientObjectClass;
class RenderObjClass;
class SceneClass;
class CameraClass;
class AudibleSoundClass;
class INIClass;
class UnaryEffectClass;
class BinaryEffectClass;

#include "unknown_73fa60.h"	// UnknownAF0DD0Class, the effects' base

class EffectClass : public UnknownAF0DD0Class  // NAME 5 thunk confirmed
{
public:
	protected: EffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time); public:	// 0x6E6710  // NAME 5 thunk confirmed [client 1 neutral, id 5 thunk confirmed, start_time 1 neutral, duration 1 neutral, cycle_time 1 neutral]: protected, int id: thunk confirmed (bases of the effect ctors; pair key 4 hits / 0.05 expected, 6.4e-4 over 1,935 keys)
	private: virtual ~EffectClass(); public:		// +0x00 0x6E6930  // NAME 5 thunk confirmed: private virtual destructor (??1EffectClass@@EAE); the derived constructors and the deleting Delete_Effect are friends
	friend class UnaryEffectClass;
	friend class BinaryEffectClass;
	friend void Delete_Effect(EffectClass *effect);  // NAME 2 builder; was Unknown_6E6A90
	virtual void Unknown_04(int arg) {}  // NAME 1 neutral [arg 1 neutral]: +0x04 0x6E6850 (empty; unused)
	virtual Vector3 Get_Closest_Position(const Vector3 &position) { return(Vector3(0, 0, 0)); }	// +0x08 0x6E6870 (zero; what 0x6E6AD0 passes)  // NAME 5 thunk confirmed [position 2]; was Unknown_08
	virtual void Set_Duration(unsigned duration);		// +0x0C 0x6E6F10 (Apply_Duration, then the start link's with flag 0x20)  // NAME 2 builder [duration 1]; was Unknown_0C
	virtual UnaryEffectClass *As_Unary_Effect() { return(NULL); }	// +0x10 0x6E5420 (the unary end)	// NAME 5 thunk confirmed; was Unknown_10
	virtual BinaryEffectClass *As_Binary_Effect() { return(NULL); }	// +0x14 0x6E4860 (the binary end)	// NAME 5 thunk confirmed; was Unknown_14
	virtual void On_Start() {}							// +0x18 0x6E68A0 (empty; called when the effect starts)  // NAME 2 builder; was Unknown_18
	virtual void On_Update() {}							// +0x1C 0x6E68C0 (empty; called every frame while it runs)  // NAME 2 builder; was Unknown_1C
	virtual void On_End() {}  // NAME 2 builder; was Unknown_20
	virtual void Link_Effect(int arg) = 0;				// +0x24 (_purecall: the ends link a new effect to theirs; 0x6E6AD0 passes 1 for NextLink)  // NAME 2 builder [arg 1]; was Unknown_24

	void Set_Scene(SceneClass *scene);				// 0x6E74B0 (Add_Effect's first: the scene at +0x4C; a running effect is ended, slot +0x20, and started again, slot +0x18, around the change)  // NAME 5 thunk probable [scene 2 builder]; was Unknown_6E74B0: chance 0.0037 (SL, run 2026-12-04)
	void Set_Camera(CameraClass *camera);				// 0x6E6ED0 (Add_Effect's second: the camera at +0x50)  // NAME 5 thunk probable [camera 2 builder]; was Unknown_6E6ED0: chance 0.0024 (SL, run 2026-12-04)
	void End_Now();								// 0x6E6E30 (cpacket.cpp's REMOVE_EFFECT 15)  // NAME 2 builder; was Unknown_6E6E30
	bool Process_Effect();								// 0x6E6AD0 (SpaceClientClass::Process_AI removes the effect when it is false)  // NAME 2 builder; was Unknown_6E6AD0
	void Apply_Duration(unsigned duration);				// 0x6E6F90 (Duration from it, rounded up to CycleTime; a plain member: eff_o.obj emits it after 0x6E6F10, which inlines it)  // NAME 2 builder [duration 2]; was Unknown_6E6F90
	bool Is_Flag_Set(int bit) const { return(((Flags >> bit) & 1) != 0); }	// (0x6E7ED0 reads flags 9 / 10 through it: the extra expansions put its first inlined 0x6E6E30's callees out of line, as the client's)  // NAME 3 agree qwen+sonnet; was Get_Flag: what it does
	void Set_Flag(unsigned flag, bool on) { if (on) Flags |= flag; else Flags &= ~flag; }	// 0x6E8090 (out of line in 0x6E7ED0)  // NAME 3 agree qwen+sonnet: what it does
	void Create_Start_Link();								// 0x6E6FE0 (the start link from StartLinkID)  // NAME 2 builder; was Unknown_6E6FE0
	void Start_Next_Link();								// 0x6E7080 (the next link from NextLinkID; no caller: 0x6E6AD0 inlines it)  // NAME 2 builder; was Unknown_6E7080
	protected: void Play_SFX(); public:								// 0x6E70F0 (the SFX played)	// NAME 5 thunk probable; was Unknown_6E70F0
	void Set_SFX(const char *name, bool sfx_2d, float radius, int min_time, int max_time);	// 0x6E73F0 (the SFX: shiputils 0x812210 calls it)  // NAME 2 builder [name 2, sfx_2d 2, radius 2, min_time 2, max_time 2]; was Unknown_6E73F0
	void Update_Repeat_SFX();							// 0x6E7260 (the SFX replayed at random delays while the camera is within its radius; no caller: 0x6E6AD0 inlines it)  // NAME 2 builder; was Unknown_6E7260
	void Stop_SFX();								// 0x6E7330 (the sound at +0x38 stopped and released)  // NAME 2 builder; was Unknown_6E7330

	HashNodeClass<EffectClass *> Node;			// +0x04 ClientClass::EffectList's node  // NAME 2: what it is
	ClientClass *Client;								// +0x20 (its +0x10BC: the time)  // NAME 3 agree qwen+sonnet: what it holds
	unsigned StartTime;									// +0x24  // NAME 3 agree qwen+sonnet: what it holds
	unsigned Duration;									// +0x28 (-1: infinite)  // NAME 3 agree qwen+sonnet: effect.ini's 'Duration'
	unsigned CycleTime;									// +0x2C  // NAME 3 agree qwen+sonnet: effect.ini's 'CycleTime'
	unsigned ID;										// +0x30 the list's key  // NAME 2: what it is
	char *SFXName;									// +0x34 (nstrdup; the SFX name)  // NAME 2 builder; was Unknown34
	AudibleSoundClass *Sound;						// +0x38 (the sound playing)	// NAME 3 agree qwen+sonnet; was Unknown38
	float SFXRadiusSquared;									// +0x3C (TriggerSFXRadius, squared)  // NAME 2 builder; was Unknown3C
	int MinSFXDelay;										// +0x40 (TriggerSFXMinElapsedTime)  // NAME 2 builder; was Unknown40
	int MaxSFXDelay;										// +0x44 (TriggerSFXMaxElapsedTime)  // NAME 2 builder; was Unknown44
	unsigned NextSFXTime;									// +0x48 (the next trigger time)  // NAME 2 builder; was Unknown48
	SceneClass *Scene;									// +0x4C (Set_Scene's; the derived effects pass it to their render object's Add, RenderObjClass slot +0x34)  // NAME 3 agree qwen+sonnet: what RenderObjClass::Add takes
	CameraClass *Camera;								// +0x50  // NAME 5 assert: eff_o.cpp l.154
	int StartLinkID;									// +0x54 (-1: none)  // NAME 2 builder: effect.ini's 'StartLinkID'
	int NextLinkID;										// +0x58 (-1: none)  // NAME 2 builder: effect.ini's 'NextLinkID'
	EffectClass *StartLink;						// +0x5C  // NAME 2: the effect StartLinkID makes
	EffectClass *NextLink;						// +0x60  // NAME 2: the effect NextLinkID makes
	int StartLinkDelay;										// +0x64  // NAME 2 builder; was Unknown64
	float Scale;										// +0x68 (1; passed to the linked effects)  // NAME 3 agree qwen+sonnet: the effect packets' Scale
	Vector3 HSVShift;									// +0x6C (passed to the linked effects)  // NAME 3 agree qwen+sonnet: the effect packets' HSVShift
	float Speedup;										// +0x78 (1; passed to the linked effects)  // NAME 3 agree qwen+sonnet: the effect packets' Speedup
	union {
		unsigned Flags;									// +0x7C  // NAME 3 agree qwen+sonnet: what it holds
		struct {
			unsigned State : 2;							// 0 waiting, 1 running, 2 done  // NAME 3 agree qwen+sonnet: what it holds
			unsigned IsEndedEarly : 1;						// 0x04 (0x6E6E30)  // NAME 2 builder; was Unknown2
			unsigned RepeatSFX : 1;						// 0x08 (an SFX that triggers)  // NAME 2 builder; was Unknown3
			unsigned SFX2D : 1;						// 0x10  // NAME 2 builder; was Unknown4
			unsigned PassDurationToStartLink : 1;						// 0x20 (PassDurationToStartLink)  // NAME 2 builder; was Unknown5
			unsigned OffsetStartLinkDuration : 1;						// 0x40  // NAME 2 builder; was Unknown6
			unsigned TrackSource : 1;						// 0x80 (the unary end: TrackSource)  // NAME 2 builder; was Unknown7
			unsigned Unknown8 : 1;						// 0x100 (the unary end: GoAwayWhenSourceDoes; the binary end: TrackTarget)  // NAME 1 neutral: the unary end reads it as GoAwayWhenSourceDoes, the binary end as TrackTarget
			unsigned GoAwayWhenSourceDoes : 1;						// 0x200 (the binary end: GoAwayWhenSourceDoes)	// NAME 3 agree qwen+sonnet; was Unknown9
			unsigned GoAwayWhenTargetDoes : 1;						// 0x400 (the binary end: GoAwayWhenTargetDoes)  // NAME 2 builder; was Unknown10
			unsigned UnaryStartLinkToTarget : 1;						// 0x800 (the binary end: UnaryStartLinkToTarget)  // NAME 2 builder; was Unknown11
			unsigned UnaryNextLinkToTarget : 1;						// 0x1000 (the binary end: UnaryNextLinkToTarget)	// NAME 3 agree qwen+sonnet; was Unknown12
			unsigned OutsideTargetRadius : 1;						// 0x2000 (the binary end: the effect packets' OutsideTargetRadius)  // NAME 2 builder; was Unknown13
			unsigned Unknown14 : 1;						// 0x4000 (eff_robj.cpp's binary effect: a unary next link gets the render object's transform, slot +0x3C)  // NAME 1 neutral: each derived class reads its own meaning
			unsigned Unknown15 : 1;						// 0x8000 (eff_robj.cpp's binary effect: Reset_All_Texture_Mappers at the start)  // NAME 1 neutral: each derived class reads its own meaning
			unsigned ScaleToRadius : 1;						// 0x10000 (RObjLookAtEffect: the model scaled by its object's radius)	// NAME 3 agree qwen+sonnet; was Unknown16
			unsigned SourceBased : 1;						// 0x20000 (RObjLookAtEffect: at the source, looking at the target; clear: the other way)  // NAME 2 builder; was Unknown17
			unsigned TargetCenterToPoint : 1;						// 0x40000 (RObjLookAtEffect: from the target's surface, its slot +0x24)  // NAME 2 builder; was Unknown18
		} Flag;
	};
};

// The flag bits above 0x100 are the derived classes' own: the unary effects of eff_robj.cpp read 0x200 (the model
// scaled by the source's radius), 0x400 (moved out to the source's surface towards the camera), 0x800 (facing
// the camera) and 0x1000 (Reset_All_Texture_Mappers at the start); the render-state effect 0x6F0200 reads 0x200.
// Read them with Get_Flag(bit), as the client's code does (shr, test 1).
// The unary end (vtable 0xB00060, 12 slots, 0xD8 bytes, constructor 0x6E7540; its destructor is the implicit one,
// first emitted in eff_attach.cpp at 0x6E4970): an effect on one object or point. The object is SourceObject,
// watched through SourceNode (slot +0x04 is the object's notice that it goes); Transform is where it plays.
class UnaryEffectClass : public EffectClass  // NAME 5 thunk confirmed
{
public:
	protected: UnaryEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time); public:	// 0x6E7540  // NAME 5 thunk confirmed [client 1 neutral, id 5 thunk confirmed, start_time 1 neutral, duration 1 neutral, cycle_time 1 neutral]: protected, int id: thunk confirmed (bases of the effect ctors; pair key 4 hits / 0.05 expected, 6.4e-4 over 1,935 keys)
	virtual void Unknown_04(int arg);					// +0x04 0x6E7690 (arg the node that goes: the source's, then flag 0x100 ends it)  // NAME 1 [arg]: the base's
	virtual UnaryEffectClass *As_Unary_Effect() { return(this); }	// +0x10 0x6E4880	// NAME 5 thunk confirmed; was Unknown_10
	virtual void On_Start();							// +0x18 0x6E7850  // NAME 2 builder; was Unknown_18
	virtual void On_Update();							// +0x1C 0x6E7870 (with flag 0x80)  // NAME 2 builder; was Unknown_1C
	virtual void Link_Effect(int next);					// +0x24 0x6E78A0 (StartLink or NextLink takes this effect's render object, camera, end and source; G_ASSERT l.553)  // NAME 2 builder [next 1]; was Unknown_24
	virtual void Set_Source_Object_ID(int game_id);		// +0x28 0x6E7770 (the client's "Set_Source_Object_ID couldn't find the object!", 0xB92FCC)  // NAME 1 [game_id]: OBJECT_EFFECT 9's GameID
	virtual void Set_Transform(const Matrix3D &transform) { SourceTransform = transform; }	// +0x2C 0x6E48A0  // NAME 5 thunk [transform 3 agree]: POINT_EFFECT 10's location / thunk order probable, binary.md 5.11

	void Set_Source_Lego(int game_id, const LegoBoneNameClass &lego);	// 0x6E7810 (no caller)  // NAME 2 builder [game_id 1, lego 1, Set_Source_Lego 1]; was Unknown_6E7810
	void Update_Source_Transform();								// 0x6E7AA0 (the transform from the source's model: FAIL_IF '!SourceObject')  // NAME 2 builder; was Unknown_6E7AA0

	ClientObjectClass *SourceObject;					// +0x80  // NAME 2 builder: 0x6E7AA0's FAIL_IF '!SourceObject'
	DataNode<UnknownAF0DD0Class *> SourceNode;	// +0x84 (vtable 0xAF0DDC; its value +0x90)  // NAME 2: SourceObject's watch node
	Matrix3D SourceTransform;									// +0x94  // NAME 3 agree qwen+sonnet; was Transform: what it holds
	LegoBoneNameClass SourceLego;						// +0xC4  // NAME 2: what it holds
};

// The binary end (vtable 0xB0009C, 16 slots, 0xE0 bytes, constructor 0x6E7D70; its destructor is the implicit one,
// first emitted in eff_line.cpp at 0x6E5510): an effect from SourceObject (or SourcePosition) to TargetObject
// (TargetPosition, TargetOffset from the target's position). Slot +0x04 is an object's notice that it goes.
class BinaryEffectClass : public EffectClass  // NAME 5 thunk confirmed
{
public:
	protected: BinaryEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time); public:	// 0x6E7D70  // NAME 5 thunk confirmed [client 1 neutral, id 5 thunk confirmed, start_time 1 neutral, duration 1 neutral, cycle_time 1 neutral]: protected, int id: thunk confirmed (bases of the effect ctors; pair key 4 hits / 0.05 expected, 6.4e-4 over 1,935 keys)
	virtual void Unknown_04(int arg);					// +0x04 0x6E7ED0 (the source's or the target's node goes: flags 0x200 / 0x400 end it)  // NAME 1 [arg]: the base's
	virtual BinaryEffectClass *As_Binary_Effect() { return(this); }	// +0x14 0x6E5440	// NAME 5 thunk confirmed; was Unknown_14
	virtual void On_Start();							// +0x18 0x6E8800  // NAME 2 builder; was Unknown_18
	virtual void On_Update();							// +0x1C 0x6E8890  // NAME 2 builder; was Unknown_1C
	virtual void Link_Effect(int next);					// +0x24 0x6E8B60 (as the unary end's, both ends; a unary link through slot +0x3C; G_ASSERT l.815)  // NAME 2 builder [next 1]; was Unknown_24
	virtual void Set_Source_Object_ID(int game_id);		// +0x28 0x6E80D0 (the client's "Set_Source_Object_ID couldn't find the object!", 0xB92FCC)  // NAME 1 [game_id]: the packets' SourceGameID
	virtual void Set_Source_Lego(int game_id, const LegoBoneNameClass &lego);	// +0x2C 0x6E8170  // NAME 2 builder [game_id 1, lego 1]; was Unknown_6E7810
	virtual void Set_Source_Position(const Vector3 &position) { SourcePosition = position; }	// +0x30 0x6E5460  // NAME 2 builder [position 1]; was Unknown_30
	virtual void Set_Target_Object_ID(int game_id);		// +0x34 0x6E81B0 (the client's "Set_Target_Object_ID couldn't find the object!", 0xB93054)  // NAME 1 [game_id]: the packets' TargetGameID
	virtual void Set_Target_Position(const Vector3 &position) { TargetPosition = position; }	// +0x38 0x6E54A0  // NAME 2 builder [position 1]; was Unknown_38
	virtual void Link_Unary_Effect(UnaryEffectClass *unary, int next);	// +0x3C 0x6E8DD0 (slot +0x24's link to a unary effect)  // NAME 2 builder [unary 2, next 2]; was Unknown_3C

	void Compute_Target_Offset(short roll_degrees, short offset_scale, Vector3 target_offset);	// 0x6E82A0 (the effect packets' offset)  // NAME 2 builder [roll_degrees 2, offset_scale 2, target_offset 2]
	void Set_Target_Offset(const Vector3 &offset);			// 0x6E87C0 (no caller)  // NAME 2 builder [offset 1]; was Unknown_6E87C0
	void Update_Source_Position();								// 0x6E8F80 (SourcePosition from the source: FAIL_IF '!SourceObject')  // NAME 2 builder; was Unknown_6E8F80
	void Update_Target_Position();								// 0x6E9190 (FAIL_IF '!TargetObject')  // NAME 2 builder; was Unknown_6E9190

	ClientObjectClass *SourceObject;					// +0x80  // NAME 2 builder: 0x6E8F80's FAIL_IF '!SourceObject'
	ClientObjectClass *TargetObject;					// +0x84  // NAME 5 assert: eff_o.cpp l.873
	DataNode<UnknownAF0DD0Class *> SourceNode;	// +0x88 (vtable 0xAF0DDC)  // NAME 2: SourceObject's watch node
	DataNode<UnknownAF0DD0Class *> TargetNode;	// +0x98 (vtable 0xAF0DDC)  // NAME 2: TargetObject's watch node
	Vector3 SourcePosition;								// +0xA8  // NAME 3 agree qwen+sonnet: what it holds
	Vector3 TargetPosition;								// +0xB4  // NAME 3 agree qwen+sonnet: what it holds
	Vector3 TargetOffset;								// +0xC0  // NAME 3 agree qwen+sonnet: the effect packets' TargetOffset
	LegoBoneNameClass SourceLego;						// +0xCC  // NAME 2 builder: the effect packets' SourceLego
};

// A unary end that tracks its source from the start (vtable 0xB000F0, 0xD8 bytes, constructor 0x6E9230; a
// factory helper 0x6EB850 makes one too): slot +0x08 gives its transform's translation
class SoundEffectClass : public UnaryEffectClass  // NAME 5 thunk confirmed; was TrackingUnaryEffectClass
{
public:
	SoundEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time);	// 0x6E9230 (flag 0x80 set)  // NAME 1 [client .. cycle_time, SoundEffectClass 2, id 1, start_time 2, duration 2, cycle_time 2]: the base's
	virtual Vector3 Get_Closest_Position(const Vector3 &position) { return(SourceTransform.Get_Translation()); }	// +0x08 0x6E9360 (inline: eff_o.obj emits it between the constructor and the deleting destructor)  // NAME 5 thunk confirmed [position 2]; was Unknown_08
};

void Delete_Effect(EffectClass *effect);  // NAME 2 builder [effect 2]; was Unknown_6E6A90
INIClass *Get_Effect_INI();						// 0x6EA550: effect.ini, loaded on first use (sclient.cpp 0x74CA90; the factory inlines it)  // NAME 2 builder: order-fit, provisional; was Unknown_6EA550: effect.ini, loaded once; 13 names tried, 7 put its guard before the INI as the client's .bss does; its thunk slot 0x40605F refutes it as the original
EffectClass *Create_Particle_Jet_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EC950: the factory's helper for eff_particlejet.cpp's effect (FAIL_IF '!robj' l.1695; not an emitter: the report, l.1708)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EC950
EffectClass *Create_Look_At_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EA5E0: the factory's helper for eff_robj.cpp's effect on a BaseAssetID model (FAIL_IF '!robj' l.1235)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EA5E0
EffectClass *Create_RObj_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EA830: the factory's helper for eff_robj.cpp's second model effect (FAIL_IF '!robj' l.1265)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EA830
EffectClass *Create_Warp_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EAA40: the factory's helper for 0x6F25A0's model effect (FAIL_IF '!robj' l.1293)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EAA40
EffectClass *Create_Line_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv, float speedup);	// 0x6EAC50: the factory's helper for eff_line.cpp's line effect (FAIL_IF '!robj' l.1321; not a line: the report, l.1350)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2, speedup 2]; was Unknown_6EAC50
EffectClass *Create_Straight_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EAFA0: the factory's helper for eff_seek.cpp's effect on a BaseAssetID model (FAIL_IF '!robj' l.1362)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EAFA0
EffectClass *Create_Spiral_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EB150: the factory's helper for eff_seek.cpp's spiral effect (FAIL_IF '!robj' l.1386)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EB150
EffectClass *Create_Spline_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EB330: the factory's helper for eff_seek.cpp's changing effect (FAIL_IF '!robj' l.1417)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EB330
EffectClass *Create_Linear_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EB590: the factory's helper for eff_seek.cpp's timed changing effect (FAIL_IF '!robj' l.1451)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EB590
EffectClass *Create_Sound_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EB850: the factory's helper for a tracking unary end (effect.ini, the section, scale and hsv unused)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EB850
EffectClass *Create_Attach_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EC570: the factory's helper for eff_attach.cpp's effect on bones (FAIL_IF '!robj' l.1640)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EC570
EffectClass *Create_Render_State_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EC7D0: the factory's helper for a render-state effect (0x6F0200's class; scale and hsv unused)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EC7D0
EffectClass *Create_Pass_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6EB9B0: the factory's helper for eff_pass.cpp's pass effect (a MaterialPassClass from the Swatch mesh, or missingtexture.tga; the projections)  // NAME 2 builder [ini 2, section 2, id 2, start_time 2, duration 2, cycle_time 2, client 2, scale 2, hsv 2]; was Unknown_6EB9B0
// 0x6E9490: the effect factory (cdecl): effect.ini's EFFECT-<desc_id> section made into an effect of its EffectClass, with
// its links, SFX and tracking flags (17 callers: the effect packets, the links 0x6E6FE0 / 0x6E7080, co.cpp's warp state)
EffectClass *Create_Effect(int desc_id, unsigned id, unsigned duration, unsigned start_time, ClientClass *client, float scale, const Vector3 &hsv_shift, float speedup, int linked_desc_id, bool check_infinite);  // NAME 2 builder [desc_id 2, id 2, duration 2, start_time 2, client 2, scale 2, hsv_shift 2, speedup 2, linked_desc_id 2, check_infinite 2]; was Unknown_6E9490

#endif // EFF_O_H
