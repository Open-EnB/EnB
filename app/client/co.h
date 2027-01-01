// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\co.h (name assumed from co.cpp)
**
**	co.cpp's client object, ClientObjectClass (the RTTI's .?AVClientObjectClass@@): co.cpp is rebuilt
**	only in part (its small members), so the class is declared as far as co.cpp, client.cpp, cpacket.cpp
**	and co_data.cpp use it (moved here from client.h). What the client shows of it: the constructor 0x6F2820 (vtable
**	0xB0070C; its first argument, the client, at +0x7C: CREATE 0x733700 passes its SpaceClientClass), the
**	destructor 0x6F2FE0 (it deletes the object's data through co_data.cpp's Remove_All 0x79D390 and
**	resets a MultiFixedPoolDecalSystemClass vtable at +0x4C), ClientClass's object list node at
**	+0x60 and the game id at +0x90. the CREATE factory 0x6F6000 (co.cpp) is its
**	member. Its bases: client.cpp's ClientLegoClass (declared here, moved from client.h, so
**	that co.h stands alone) and ww3d2's MultiFixedPoolDecalSystemClass at +0x4C. Names: D10, D24, D56.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __CO_H  // NAME 2 d24 [co.h]: header name assumed from the client's co.cpp
#define __CO_H

#include "hashlist.h"
#include "refcount.h"
#include <string>
#include <vector>
#include "vector3.h"
#include "matrix3d.h"
#include "../packets/pkcolorization.h"
#include "..\packets\pk_player_object_relationship.h"
#include "..\common\lego_identifier.h"
#include "..\shared\accel.h"
#include "ref_ptr.h"
#include "sphere.h"
class ClientLegoRootClass;	// client_lego_root.h, which co.cpp includes after the aux data: co's object emits ~RefCountPtr<ClientLegoRootClass> 0x700A70 and ~vector<LegoBoneNameClass> 0x700AA0 as ClientObjectClass's members, ~RefCountPtr<ClientLegoInterface> 0x700BC0 after DeltaTemplate<int>'s
#include "..\shared\g_assert.h"

class RenderObjClass;
class AudibleSoundClass; class AuxDataName;

// co.cpp's +0xB4 object is the client's lego root (client_lego_root.h; 0x731FA0 makes it)
// The +0xB4 object's source (cdecl; co.cpp's constructor assigns its result)
class ClientObjectClass; class ClientSurfaceObjectClass;	// co_subtypes.h's (slot +0x44 returns it)
class AuxDataClass; class PositionalStateClass;
RefCountPtr<ClientLegoRootClass> Create_Client_Lego_Root(ClientObjectClass *object);	// 0x731FA0  // NAME 2 builder [object 2]: what it returns; was Unknown_731FA0



















#include "..\common\guild_defs.h"	// GuildRankType, Get_Guild_Rank's return
#include "unknown_73fa60.h"	// ReportList, co.cpp's +0x8C object (the destructor deletes it through its slot +0x00); UnknownAF0DD0Class




class SubPartsPacket;
class ClientClass;

// The base of co.cpp's object (0x4C bytes, vtable 0xB02C90; co.cpp's constructor 0x6F2820 calls its constructor
// with the object itself): the client's code for it sits before ClientClass's in client.cpp's region
// (0x725050-0x7260FF): the slots +0x04 .. +0x10 0x7251C0 (exact), 0x725120, 0x725610, 0x7257F0.
class ClientLegoClass  // NAME 5 thunk confirmed; was UnknownB02C90Class
{
public:
	ClientLegoClass(ClientObjectClass *owner);					// 0x725050  // NAME 1 neutral [owner 2]: co.cpp passes the object itself
	virtual ~ClientLegoClass();  // NAME 2 builder: 0x7250F0 (scalar deleting 0x7250C0)
	virtual void Read_Mount_Points(int base_asset);			// +0x04 0x7251C0 the mount points of cbasset.ini's BASE-n section (CREATE 4 passes the packet's BaseAsset)  // NAME 2 builder [base_asset 2]: order-fit, provisional; it reads cbasset.ini's Mount lines; was Unknown_04
	virtual void Detach_All_Children();							// +0x08 0x725120 detaches every child: Unknown_10 and the client's Remove_Object, then deletes it  // NAME 2 builder: it detaches and deletes every child; was Unknown_08
	virtual bool Attach_Child(ClientLegoClass *child, int slot, int child_slot);	// +0x0C 0x725610 attaches child's element child_slot to this one's slot  // NAME 5 thunk probable [child, slot, child_slot]; was Unknown_0C
	virtual bool Detach_Child(ClientLegoClass *child, int slot, int child_slot);	// +0x10 0x7257F0 detaches child (a slot of -1: the one that holds it)  // NAME 5 thunk probable [child, slot, child_slot]; was Unknown_10
	virtual void On_Attach(ClientLegoClass *parent, int slot, int child_slot) {}	// +0x14 0x6F2C50 (empty; 0x725610 calls the child's)  // NAME 5 thunk probable [parent 1, slot 1, child_slot 1]; was Unknown_14
	float Get_Attached_Radius(const Vector3 &center, float radius);	// 0x725C60 the radius around center that holds the attached objects of type 29, recursively  // NAME 2 builder [center 2, radius 2]: the radius that holds the attached objects; was Unknown_725C60
	Matrix3D Get_World_Transform();							// 0x725AD0 the owner's slot +0x28 transform (thrust) times RootTransform (eff_o.cpp's 0x6E7AA0 / 0x6E82A0 call it on their objects)	// NAME 3 agree qwen+sonnet; was Unknown_725AD0
	int Get_Bone(int slot);						// 0x725A90 the bone of element slot of Buffer (-1 when there is none; co_subtypes.cpp's type 28 captures it)  // NAME 3 agree qwen+sonnet [slot 1 neutral]; was Unknown_725A90: what type 28 passes
	void Update_Attached_Radius();								// 0x725BF0 the owner's radius (slot +0x34) from 0x725C60 unless it is of type 29, as 0x7257F0 does inline (no callers)  // NAME 2 builder: it sets the radius from Get_Attached_Radius; was Unknown_725BF0
	virtual void On_Detach(ClientLegoClass *parent, int slot, int child_slot) {}	// +0x18 0x6F2C70 (empty; 0x7257F0 calls the child's)  // NAME 5 thunk probable [parent 1, slot 1, child_slot 1]; was Unknown_18

	ClientObjectClass *Owner;							// +0x04 the constructor's argument (co.cpp's 0x6F2820 passes the object; 0x7251C0 / 0x725610 read its RenderObject, Type, Set_Radius)  // NAME 2 builder: the object the constructor is given (co.cpp's 0x6F2820 passes itself); was Unknown04
	ClientObjectClass *Root;							// +0x08 the constructor's argument (0x725610 gives a child its parent's, 0x7257F0 the child's own +0x04; 0x725AD0 calls its slot +0x28)  // NAME 2 builder: the root of the attached tree (0x725610 gives a child its parent's, 0x7257F0 a detached child its own Owner, 0x725AD0 takes its transform); was Unknown08
	// +0x0C .. +0x18: a buffer with its own inline destructor (clears the count, deletes the data): written as
	// fields in the base's destructor, the client's vtable store moves first and 0x7250C0 calls 0x7250F0
	struct BufferStruct {								// NAME 1: neutral (D10)
		struct ElementStruct {							// 0x44 bytes  // NAME 1: neutral (D10)
			int Bone;									// +0x00 (0x725610 hangs the child's model on this bone)  // NAME 2: what it holds
			Matrix3D Transform;							// +0x04 (0x725610: the child's +0x1C is it times this one's)  // NAME 2: what it holds
			bool Unknown34;							// +0x34 (0x7251C0: a Mount line's third field, true by default)  // NAME 1 neutral: a Mount line's third field, written by Read_Mount_Points, no reader found
			int Unknown38;							// +0x38 (0x7251C0: a Mount line's fourth field)  // NAME 1 neutral: a Mount line's fourth field, written by Read_Mount_Points, no reader found
			ClientLegoClass *Parent;  // NAME 2 builder: the lego this element is attached to (Attach_Child sets it, Detach_Child clears it); was Unknown3C
			ClientLegoClass *Child;					// +0x40  // NAME 2: 0x725120 detaches and deletes it
			ElementStruct() : Bone(0), Transform(true), Unknown38(0), Parent(0), Child(0) { Unknown34 = true; }	// NAME 2 builder: the constructor
		};
		BufferStruct() : Count(0), Capacity(0), Data(0), Radius(0) {}	// NAME 2 builder: the constructor
		void Add(const ElementStruct &element) { Insert(element, Count); }	// NAME 2: what it does
		bool Insert(const ElementStruct &element, int index);	// 0x725E70 (grows by twice the count, at least 10)  // NAME 2 [element, index]: what it does
		~BufferStruct() { Count = 0; delete Data; }
		ElementStruct *Get(int index) { if (index < 0 || index >= Count) return(NULL); return(&Data[index]); }  // NAME 1: neutral
		int Count;										// +0x0C (+0x00) cleared by the destructor  // NAME 1: neutral
		int Capacity;									// +0x10 (+0x04)  // NAME 2 builder: the allocated element count (0x725E70 grows Data past it); was Unknown04
		ElementStruct *Data;							// +0x14 (+0x08) deleted by the destructor  // NAME 1: neutral
		float Radius;									// +0x18 (+0x0C) (0x725C60's starting radius)  // NAME 2: what it holds
	} Buffer;											// +0x0C
	Matrix3D RootTransform;									// +0x1C identity  // NAME 2 builder: the transform from the root to this lego (the parent's element transform times the parent's, identity when detached); was Unknown1C
};

#include "decalsys.h"	// after UnknownB02C90Class: co's object emits its inline slots first (0x6F2C50, 0x6F2C70, then Generate_Decal_Id 0x6F2C90)


// An object's type (CREATE's, ClientObjectClass +0x94): every value the client's code tests it for. The names are the radar icons' (gutter_data.cpp) and the aux data roots' (the factory 0x6F6000).
// PLACEMENT: provisional (D137): the server sends the type, so the client's enum was in a shared header; its name would place it.
enum ObjectTypeEnum	// NAME 2 builder: what it lists
{
	OBJECT_TYPE_NPC = 0,	// NAME 2 builder: 'g_npc.tga'
	OBJECT_TYPE_PC = 1,	// NAME 2 builder: 'g_pc.tga'
	OBJECT_TYPE_CAPITAL = 2,	// NAME 2 builder: 'g_cap.tga'
	OBJECT_TYPE_PLANET = 3,	// NAME 2 builder: 'g_planet.tga'
	OBJECT_TYPE_ITEM = 4,	// NAME 2 builder: 'g_item.tga'
	OBJECT_TYPE_UNKNOWN_5 = 5,	// NAME 1 neutral: the value 0x6F5AB0 tests
	OBJECT_TYPE_UNKNOWN_6 = 6,	// NAME 1 neutral: the value 0x6F5AD0 tests
	OBJECT_TYPE_UNKNOWN_7 = 7,	// NAME 1 neutral: the value 0x6F5AF0 tests
	OBJECT_TYPE_LIGHT = 8,	// NAME 2 builder: LightAuxDataClass in 0x6F6000
	OBJECT_TYPE_MISSILE = 9,	// NAME 2 builder: 'g_misile.tga'
	OBJECT_TYPE_NEBULA = 10,	// NAME 2 builder: 'g_nebula.tga'
	OBJECT_TYPE_GATE = 11,	// NAME 2 builder: 'g_gate.tga'
	OBJECT_TYPE_STARBASE = 12,	// NAME 2 builder: 'g_sbase.tga'
	OBJECT_TYPE_UNKNOWN_13 = 13,	// NAME 1 neutral: the value 0x6F5BB0 tests
	OBJECT_TYPE_UNKNOWN_14 = 14,	// NAME 1 neutral: the value 0x6F5BD0 tests
	OBJECT_TYPE_PLANET_UNIT = 15,	// NAME 2 builder: its test Is_Planet_Unit (0x6F5BF0)
	OBJECT_TYPE_UNKNOWN_16 = 16,	// NAME 1 neutral: the value 0x6F5C20 tests
	OBJECT_TYPE_UNKNOWN_17 = 17,	// NAME 1 neutral: the value 0x6F5C50 tests
	OBJECT_TYPE_PLANET_ORE = 18,	// NAME 2 builder: its test Is_Planet_Ore (0x6F5C80)
	OBJECT_TYPE_PLANET_MOBILE_UNIT = 19,	// NAME 2 builder: its test Is_Planet_Mobile_Unit (0x6F5CA0)
	OBJECT_TYPE_PLANET_VEHICLE = 20,	// NAME 2 builder: its test Is_Planet_Vehicle (0x6F5CD0)
	OBJECT_TYPE_UNKNOWN_21 = 21,	// NAME 1 neutral: the value 0x6F5D00 tests
	OBJECT_TYPE_UNKNOWN_22 = 22,	// NAME 1 neutral: the value 0x6F5D30 tests
	OBJECT_TYPE_PLANET_ROVER = 23,	// NAME 2 builder: its test Is_Planet_Rover (0x6F5D50)
	OBJECT_TYPE_PLANET_STRUCTURE = 24,	// NAME 2 builder: its test Is_Planet_Structure (0x6F5D70); 'g_build.tga'
	OBJECT_TYPE_HULK = 25,	// NAME 2 builder: HulkAuxDataClass in 0x6F6000, 'g_dead.tga'
	OBJECT_TYPE_MINE = 27,	// NAME 2 builder: 'g_mine.tga'
	OBJECT_TYPE_TURRET = 28,	// NAME 2 builder: attached, it turns its parent's bone toward SET_TARGET's target (Is_Turret); the Red Dragon raid's parts? (user's recollection: a base destroyed part by part, its turrets firing back; basset.ini BASE-1989..1994 'For use with cap ship in RD uber encounter')
	OBJECT_TYPE_UNKNOWN_29 = 29,	// NAME 1 neutral: an attached part, the other value 0x6F5D90 tests; the Red Dragon raid's parts? (user's recollection: a base destroyed part by part, its turrets firing back; basset.ini BASE-1989..1994 'For use with cap ship in RD uber encounter')
	OBJECT_TYPE_UNKNOWN_33 = 33,	// NAME 1 neutral: the value 0x70B3D0 tests
	OBJECT_TYPE_RESOURCE = 34,	// NAME 2 builder: 'g_resrce.tga'
	OBJECT_TYPE_DRONE = 35,	// NAME 2 builder: 'g_drone.tga'
	OBJECT_TYPE_DECO = 37,	// NAME 2 builder: 'g_deco.tga'
	OBJECT_TYPE_HARVESTABLE = 38,	// NAME 2 builder: HarvestableAuxDataClass in 0x6F6000, 'g_resrce.tga'
	OBJECT_TYPE_MANUFACTURING_LAB = 39,	// NAME 2 builder: ManufacturingLabAuxData in 0x6F6000
	OBJECT_TYPE_UNKNOWN_41 = 41	// NAME 1 neutral: the value 0x6F6000 tests; an invisible area such as a gravity well? (user's recollection; Net-7's data uses 41 for it; the client never places its model)
};

// The object's own vtable 0xB0070C (slots +0x04-+0x18 the base's: ClientClass's destructor calls +0x08 before
// the delete, CREATE 4 calls +0x04 with the BaseAsset, CREATE_ATTACHMENT 74 calls +0x0C), the decal system's
// 0xB006F4 at +0x4C (its slot +0x00 the thunk 0x709E90, +0x10 the inline Generate_Decal_Id 0x6F2C90)
class ClientObjectClass : public ClientLegoClass, public MultiFixedPoolDecalSystemClass		// NAME 2 builder: the RTTI's .?AVClientObjectClass@@ for co.cpp's class, not tied to this layout by a vtable
{
public:
	ClientObjectClass(ClientClass *client, int type, int id);	// 0x6F2820 (CREATE 4 passes its SpaceClientClass, the packet's Type and GameID)  // NAME 5 thunk probable [client 2, type 2, id 2]: what CREATE passes
	virtual ~ClientObjectClass();						// +0x00 0x6F2FE0 (scalar deleting 0x6F2F30; ClientClass's destructor deletes through it)
	virtual void Clear_Changed();							// +0x1C 0x6F5120 (the aux data's slot +0x20)  // NAME 2 builder: it clears the aux data's changed flags; was Unknown_1C
	virtual void Update();							// +0x20 0x6F3C60 (FAIL_IF '!RenderObject' l.1779 inline: 0x6FD2C0)  // NAME 2 builder: the per-frame update of the object; was Unknown_20
	virtual Vector3 Get_World_Position();						// +0x24 0x6F4C20: +0x98's slot +0x0C clamped to the client's bounds (G_ASSERT 'pos.Is_Valid()', l.762)  // NAME 2 builder: the state's position now, clamped to the sector's bounds; was Unknown_24
	virtual Matrix3D Unknown_28(bool thrust);			// +0x28 0x6F4610 the state's transform at the client clock (0x6FEC40 transforms the sphere by it; the per-frame update passes true: the engine-thrust tilt 0x6F3FA0 and the thrust models)  // NAME 2 [thrust]: what true adds
	virtual Vector3 Unknown_2C();						// +0x2C 0x6F5050
	virtual float Get_Radius() { return(Radius); }		// +0x30 0x6F2CC0	// NAME 5 thunk confirmed: thunk order probable, binary.md 5.11
	virtual void Set_Radius(float value);				// +0x34 0x6F3BA0	// NAME 5 thunk confirmed [value 1]; was Unknown_34
	virtual void Update_Radius();							// +0x38 0x6F39F0: the radius from cbasset.ini's BASE-n section (FAIL_IF l.331 / 336)  // NAME 5 thunk probable
	virtual void Unknown_3C() {}						// +0x3C 0x6F2CE0 (empty)  // NAME 1 neutral: slot +0x3C, empty here and in the type-24 subclass, no call that shows its use
	virtual int As_Proximity_Object() { return(0); }				// +0x40 0x6F2D00  // NAME 2 builder: 0 here; the type-24 subclass returns itself; was Unknown_40
	virtual ClientSurfaceObjectClass *Unknown_44() { return(0); }	// +0x44 0x6F2D20  // NAME 1 neutral: 0 here; the type-24 object 0x70E330 returns itself

	unsigned Get_Game_ID() { return(GameID); }			// (the assert's name)
	ClientClass *Get_Client() { return(Client); }		// (inline: 0x6FCB70 reads the client first, eax, at the six model sites)  // NAME 2 builder: what it returns, as PDAInterface's and the views' Get_Client()
	void Get_Name(std::string &name);					// 0x6FF4B0  // NAME 2: Find_Object compares it with a name
	void Get_Guild_Label(std::string &text);				// 0x6FFFF0 (co.cpp; '[guild]', or '[guild rank]' when the client's own guild is the same)  // NAME 2 builder [text 2]: the '[guild]' label text; was Unknown_6FFFF0
	void Update_Harvestable_State();								// 0x6FF1D0 (co.cpp; the rs_track model's render state from the aux data's PercentFull)  // NAME 2 builder: the render state from the aux data's PercentFull; was Unknown_6FF1D0
	void Get_Combat_Level(std::string &text);				// 0x6FF330 (co.cpp; ' (%d)' with the aux data's CombatLevel)  // NAME 5 thunk probable [text 2]: what it receives
	bool Is_Guilded();								// 0x6FFE90 (co.cpp): the ship's aux GuildRank is not -1  // NAME 5 thunk probable (ClientClass 0x728300 hits too); was Unknown_6FFE90
	const char *Get_Guild_Name();						// 0x6FFF00 (co.cpp): the ship's aux GuildName  // NAME 5 thunk probable; was Unknown_6FFF00
	GuildRankType Get_Guild_Rank();						// 0x6FFF50 (co.cpp): the ship's aux GuildRank, -1 without  // NAME 5 thunk probable; was Unknown_6FFF50
	bool Is_Guild_Info_Changed();								// 0x700400 (co.cpp)  // NAME 2 builder: whether a guild field of the aux data changed; was Unknown_700400
	bool Get_Changed_Display_Name(std::string &text);				// 0x6FFC80 (co.cpp; 0x6FF7A0 when Owner, Name, Rank or Title changed)  // NAME 2 builder [text 2]: the display name when Owner, Name, Rank or Title changed; was Unknown_6FFC80
	void Get_Display_Name(std::string &text);				// 0x6FF7A0 (co.cpp, not rebuilt)  // NAME 3 agree qwen+sonnet [text 1 neutral]; was Unknown_6FF7A0: neutral
	RenderObjClass *Get_Render_Object();					// 0x6F3BC0 (co.cpp; cpacket.cpp's DECAL 16 releases the model it returns)  // NAME 5 thunk probable
	bool Is_Turret();								// 0x6F5DC0 (co.cpp; cpacket.cpp's SET_TARGET 25 tests it)  // NAME 5 thunk probable; was Unknown_6F5DC0: what type 28 does (OT's survey)
	void Set_Decal_Name(std::string name) { DecalName = name; }	// 0x736140 (out of line in cpacket.cpp's object, after NAME_DECAL 178, its only caller)  // NAME 2: what it does
	std::string Get_Decal_Name() { return(DecalName); }	// 0x5D1F60 (out of line in ui_pda_equip.cpp's object, after 0x5D1CA0, its only caller)  // NAME 2: Set_Decal_Name's pair
	void Set_Sub_Parts(SubPartsPacket *packet);		// 0x6FEF70 (cpacket.cpp's SUBPARTS 180): the sub parts' legos on the +0xB4 object  // NAME 2 builder [packet 2]: it replaces the sub parts' legos with the packet's; was Unknown_6FEF70
	void Attach_Thruster_Models(RenderObjClass *model);			// 0x6F3810 the +0x158 models on the model's bones, then its sub-objects'  // NAME 2 builder [model 2]: it hangs ThrusterModels on the ~FL .. ~BR bones; was Unknown_6F3810
	float Get_Target_Tilt();								// 0x6F3ED0 an angle from +0x98's slot +0x14, clamped to 36 degrees  // NAME 2 builder: the tilt angle from the turn rate, at most 36 degrees; was Unknown_6F3ED0
	bool Clamp_Height(Vector3 &pos);					// 0x6F4E70 the height into the client's bounds (+0x10D4 / +0x10D8) unless the state is 12-14 (unreferenced)  // NAME 2 builder [pos 2]: Z into the client's height band; was Unknown_6F4E70
	bool Clamp_To_Bounds(Vector3 &pos);					// 0x6F4F30 X and Y into the client's bounds unless the state is 12-14 (unreferenced)  // NAME 2 builder [pos 2]: X and Y into the client's bounds; was Unknown_6F4F30
	float Get_Remaining_Turn();								// 0x6F4290 the turn toward the heading of the state's matrix (0x6F3ED0 calls it)  // NAME 2 builder: the turn left toward the desired heading; was Unknown_6F4290
	void Apply_Tilt(Matrix3D &tm);					// 0x6F3FA0 slot +0x28's roll: the turn +0x144 steered toward 0x6F3ED0's angle (types 0 and 1 that aren't IsOrganic)  // NAME 2 builder [tm 2]: it steers Tilt toward Get_Target_Tilt and rolls the transform; was Unknown_6F3FA0
	void Update_Warp_State();								// 0x6FBEF0 the warp state: PrivateWarpState's messages, GlobalWarpState's sounds, effects and camera modes (the per-frame update calls it for types 0 and 1)  // NAME 2 builder: the PrivateWarpState and GlobalWarpState fields' effects; was Unknown_6FBEF0
	void Set_Hidden(bool hidden);					// 0x6F3BF0 (the model's Set_Hidden)  // NAME 2 builder [hidden 2]; was Unknown_6F3BF0
	float Get_Max_Tilt_Rate();								// 0x6F45E0  // NAME 2 builder: the rate Apply_Tilt asks the accelerator for; was Unknown_6F45E0
	float Get_Tilt_Acceleration();								// 0x6F4590  // NAME 2 builder: the rate times the acceleration factor; was Unknown_6F4590
	bool Is_Mechanical_Ship();								// 0x6F58B0 an organic type (0, 1, 25) that isn't IsOrganic  // NAME 2 builder: a ship or hulk type that isn't organic; was Unknown_6F58B0
	bool Is_Organic();								// 0x6F5E40 the aux data's IsOrganic  // NAME 5 thunk probable
	bool Is_In_PVP() const;	// NAME 5 thunk probable; was Unknown_6F5ED0
	bool Is_PVP_Changed();								// 0x6F5F60 the aux data's IsInPVP field with +0x70 above 1  // NAME 2 builder: whether the aux data's IsInPVP changed; was Unknown_6F5F60
	bool Turn_Off_Engine_Glow();								// 0x7008B0 0x810750 on the model of an organic object that isn't IsOrganic								// 0x6F5ED0 the aux data's IsInPVP  // NAME 2 builder: it turns the model's engine glow off; was Unknown_7008B0
	bool Is_Ship_Or_Hulk();								// 0x6F5850 the type tests on Type, 0x6F5850-0x6F5E20  // NAME 2 builder: types 0, 1 and 25; was Unknown_6F5850
	bool Unknown_6F5880();								// 0x6F5880 0x6F5850's twin (0x6FCB70 calls it)  // NAME 1 neutral: the same type test as Is_Ship_Or_Hulk, called out of line by 0x6FCB70
	bool Is_Targetable();	// NAME 5 thunk probable; was Unknown_6F5980
	bool Is_Ship() const;	// NAME 5 thunk probable; was Unknown_6F5A10
	bool Is_PC();  // NAME 2 builder: type 1, OBJECT_TYPE_PC; was Unknown_6F5A40
	bool Is_Planet();	// NAME 5 thunk probable; was Unknown_6F5A60: the name was picked from the type's icon or aux root, chance 0.0003
	bool Is_Component();								// 0x6F5A80 type 4 or 35  // NAME 2 builder: cpacket.cpp's G_ASSERT text 'obj->Is_Component()' (0xB956F4)
	bool Unknown_6F5AB0();  // NAME 1 neutral: a test for type 5, which has no name; no caller
	bool Unknown_6F5AD0();  // NAME 1 neutral: a test for type 6, which has no name; no caller
	bool Unknown_6F5AF0();  // NAME 1 neutral: a test for type 7, which has no name; no caller
	bool Is_Light();	// NAME 5 thunk probable; was Unknown_6F5B10: the name was picked from the type's icon or aux root, chance 0.0004
	bool Is_Missile();	// NAME 5 thunk probable; was Unknown_6F5B30: the name was picked from the type's icon or aux root, chance 0.0002
	bool Is_Nebula();	// NAME 5 thunk probable; was Unknown_6F5B50: the name was picked from the type's icon or aux root, chance 0.0003
	bool Is_Stargate();	// NAME 3 agree qwen+sonnet; was Unknown_6F5B70
	bool Is_Starbase();	// NAME 5 thunk probable; was Unknown_6F5B90: the name was picked from the type's icon or aux root, chance 0.0002
	bool Unknown_6F5BB0();  // NAME 1 neutral: a test for type 13, which has no name; no caller
	bool Unknown_6F5BD0();  // NAME 1 neutral: a test for type 14, which has no name; no caller
	bool Is_Planet_Unit();	// NAME 5 thunk probable; was Is_In_Space: public lands in its bucket 1931 (private does not, 10898); the parent of the planet unit tests below (types 15..24), as the client's 'GameEditorPlanetUnitTypes'
	bool Unknown_6F5C20();  // NAME 1 neutral: a test for type 16, which has no name; no caller
	bool Unknown_6F5C50();  // NAME 1 neutral: a test for type 17, which has no name; no caller
	bool Is_Planet_Ore();	// NAME 5 thunk probable; was Unknown_6F5C80: one of five hits in the tree of types 15..24, the words from 'Create_Planet_Rover', 'GameEditorPlanetUnitTypes'
	bool Is_Planet_Mobile_Unit();	// NAME 5 thunk probable; was Unknown_6F5CA0: one of five hits in the tree of types 15..24, the words from 'Create_Planet_Rover', 'GameEditorPlanetUnitTypes'
	bool Is_Planet_Vehicle();	// NAME 5 thunk probable; was Unknown_6F5CD0: one of five hits in the tree of types 15..24, the words from 'Create_Planet_Rover', 'GameEditorPlanetUnitTypes'
	bool Unknown_6F5D00();  // NAME 1 neutral: a test for type 21, which has no name; no caller
	bool Unknown_6F5D30();  // NAME 1 neutral: a test for type 22, which has no name; no caller
	bool Is_Planet_Rover();	// NAME 5 thunk probable; was Unknown_6F5D50: one of five hits in the tree of types 15..24, the words from 'Create_Planet_Rover', 'GameEditorPlanetUnitTypes'
	bool Is_Planet_Structure();	// NAME 5 thunk probable; was Unknown_6F5D70: one of five hits in the tree of types 15..24, the words from 'Create_Planet_Rover', 'GameEditorPlanetUnitTypes'
	bool Is_Attachment();	// NAME 5 thunk probable; was Unknown_6F5D90: MainViewClass leaves both types out of the scene (OT's survey)
	bool Is_Decoration();	// NAME 5 thunk probable; was Unknown_6F5DE0: the name was picked from the type's icon or aux root, chance 0.001
	bool Is_Manufacturing_Lab() const;	// NAME 5 thunk probable; was Unknown_6F5E00: the name was picked from the type's icon or aux root, chance 0.0004
	bool Is_Harvestable();								// 0x6F5E20 (Type == 38)  // NAME 5 thunk probable; was Unknown_6F5E20: chance 0.004 (SL, run 2026-12-04); bool: the name hits only so, and the caller tests al
	void Set_Ignore_Warp_State(bool value);					// 0x6FC950  // NAME 2 builder [value 2]: GlobalWarpState is ignored while set (gate, dock and land set it); was Unknown_6FC950
	bool Is_Warping();								// 0x6FC970  // NAME 2 builder: WarpState 2 on a ship; was Unknown_6FC970
	void Update_Bounding_Sphere();								// 0x6FED30 the bounding sphere from the model  // NAME 2 builder: Sphere from the model; was Unknown_6FED30
	const char *Get_Guild_Rank_Name();					// 0x6FFFA0 (client.cpp's 0x7283B0 jumps to it): the ship's aux GuildRankName  // NAME 5 thunk probable; was Unknown_6FFFA0
	bool Get_Guild_Color(Vector3 &color);				// 0x700670 (FAIL_IF '!aux_data' l.2519): the aux data's colour for the same guild as the player's ship or another  // NAME 2 builder [color 2]: the same- or other-guild tag colour; was Unknown_700670
	int Unknown_6F4550();								// 0x6F4550 returns 0 (unreferenced in the client)  // NAME 1 neutral: returns 0, unreferenced
	int Unknown_6F4570();								// 0x6F4570 returns -1 (unreferenced in the client)  // NAME 1 neutral: returns -1, unreferenced
	int Unknown_700800();								// 0x700800 returns 0 (unreferenced in the client)  // NAME 1 neutral: returns 0, unreferenced
	void Set_Masked_Color(const Vector3 &color);		// 0x700820  // NAME 2 builder [color 2]: it sets MaskedColor and starts MaskTimer (a chat speaker's flash); was Unknown_700820
	bool Is_Rescue_Beacon_Active();						// 0x700860: the ship's aux IsRescueBeaconActive  // NAME 2 builder: the field it reads (thunk miss); was Unknown_700860
	void Stop_Warp_Effects();								// 0x6FC880 stops the two sounds, removes the effect, sets the model's state 2 for a type-1 object	// NAME 5 thunk probable; was Unknown_6FC880
	void Update_Light();								// 0x6FC9A0 the aux data's changed values into the model  // NAME 2 builder: the light type's aux fields into the model; was Unknown_6FC9A0
	void Set_Visible(bool visible);					// 0x6FCB20  // NAME 2 builder [visible 2]: it sets IsHidden to the inverse; was Unknown_6FCB20
	void Update_Model_Effects();								// 0x6FD2C0 (FAIL_IF '!RenderObject', l.1779)  // NAME 2 builder: the damage decals, engine sounds and damage state; was Unknown_6FD2C0
	void Update_Damage_Decals();								// 0x6FD310 the damage decals: the aux data's DamageSpot / DamageLine / DamageBlotch items that changed into the three decal pools (exact)  // NAME 2 builder: the DamageSpot / Line / Blotch decals; was Unknown_6FD310
	void Update_Engine_Sounds();								// 0x6FDBD0 the engine sounds: the engine and thrust loops from EngineTrailType, the thrust state from EngineThrustState  // NAME 2 builder: the engine and thrust loops and the engine glow; was Unknown_6FDBD0
	void Add_Engine_Models(RenderObjClass *model);			// 0x6FD7A0 (co.cpp, not rebuilt: the engine sounds call it for a type-1 object in view mode 1 when EngineTrailType changed)  // NAME 2 builder [model 2]: engine models on every exhaust bone; was Unknown_6FD7A0
	void Update_Damage_State();								// 0x6FE1E0 the damage state: the damage sounds of a type-1 object, the shield or hull and the four quadrants' levels (+0x104) into the model  // NAME 2 builder: the damage levels into the model and the damage sounds; was Unknown_6FE1E0
	ReportList *Get_Report_List();					// 0x6F5090 the +0x8C object, made on first use (0x73FDB0 asks for it)  // NAME 2 builder: the list in Reports, made on first use; was Unknown_6F5090

	void Reset_Damage_State();							// 0x6FEAC0 the damage state back to level 1 (no caller in the client: 0x6FCB70 calls it and inlines it)  // NAME 2 builder; was Unknown_6FEAC0 (no thunk slot: not testable against the thunk order)
	void Set_Wings_Open(bool on, bool force);			// 0x7009A0  // NAME 5 thunk probable [on 2, force 2]; was Unknown_7009A0
	void Get_Bounding_Sphere(SphereClass *sphere);			// 0x6FEC40 (FAIL_IF '!sphere', l.2232): the bounding sphere in slot +0x28's frame	// NAME 3 agree qwen+sonnet; was Unknown_6FEC40
	void Set_Relationship(const RelationshipClass &relationship);	// 0x6FEEE0: sets +0x12C and emits PlayerObjectRelationshipChangeEvent  // NAME 2 builder [relationship 2]: it sets Relationship and emits the change event; was Unknown_6FEEE0
	void Set_Render_Object(RenderObjClass *model, int base_asset, float scale);	// 0x6F33F0 (CREATE 4: the new model, the packet's BaseAsset and Scale; a NULL Null3DObjClass, -1 and 1.0f for type 10)  // NAME 5 thunk probable [model 2, base_asset 2, scale 2]: what CREATE passes
	void Refresh_Model();								// 0x6FCB70 (Set_Model calls it last)  // NAME 2 builder: it redoes the damage state, sphere, colorization and thruster models; was Unknown_6FCB70
	AuxDataClass *Create_Aux_Root(int type, int id);	// 0x6F6000 (co.cpp's aux-data roots' block): the root for a CREATE's type, 0 when it has no aux data  // NAME 2 builder [type 2, id 2]: the aux-data root made for a CREATE type; was Unknown_Create_Aux_Root
	static RenderObjClass *Create_Base_Asset_Model(int base_asset, ClientClass *client, float scale, const Vector3 &hsv);	// 0x6F5140 (cdecl; CREATE 4 and 19 other callers: the model for a BaseAsset)  // NAME 2 builder [base_asset 2, client 2, scale 2, hsv 2]: the model of a BaseAsset; was Unknown_6F5140
	Matrix3D Get_Lego_Transform(const LegoBoneNameClass &lego);	// 0x6FED80 (G_ASSERT 'RenderObject', l.2259): +0xB4's transform of the lego or the model's  // NAME 2 builder [lego 2]: as ClientLegoRootClass's, else the model's transform; was Unknown_6FED80
	template<class C> const C *Find_Changed_Field(const C *, const AuxDataName &name) { return(Find_Changed<C>(AuxData, name)); }	// the named aux field of type C when changed (co.cpp 0x6FFC80 and the guild tests after it: one template level over auxdata.h's changed find; the type by a NULL tag, VC6 takes no explicit member template arguments, C2275)  // NAME 2 builder [name 2]: what it does
	HashNodeClass<ClientObjectClass *> Node;			// +0x60 ClientClass::ObjectList's node  // NAME 2: what it is
	ClientClass *Client;								// +0x7C the constructor's first argument (CREATE passes its SpaceClientClass; co_data.cpp calls its slot +0x18)  // NAME 2: what it holds
	char Unknown80[0x88 - 0x80];						// +0x80  // NAME 1 neutral: unused bytes (padding)
	AuxDataClass *AuxData;								// +0x88 (co.cpp's FAIL_IF '!aux_data', l.2461; the root Create_Aux_Root makes, held as the finds take it)  // NAME 2 builder: the FAIL_IF's name
	ReportList *Reports;							// +0x8C (the destructor deletes it)  // NAME 2 builder: the object's report list; was Unknown8C
	unsigned GameID;									// +0x90  // NAME 2 builder: Get_Game_ID's
	char Type;											// +0x94 the constructor's second argument, CREATE's object type (the factory 0x6F6000 switches on it)  // NAME 2: what it holds
	char Unknown95[0x98 - 0x95];						// +0x95  // NAME 1 neutral: unused bytes (padding)
	PositionalStateClass *PositionalState;							// +0x98 (the constructor's new)  // NAME 5: emote_data.cpp's FAIL_IF text 0xBA147C '!Peek_Client_Object()->PositionalState'
	float Radius;										// +0x9C 1.0f (slot +0x34 0x6F3BA0 sets it from 0x6F39F0's radius; 0x6FED30's sphere radius without a model)  // NAME 2: what it holds
	float RadiusAdjust;									// +0xA0 (0x6F39F0: cbasset.ini's RadiusAdjust)  // NAME 2 builder: the INI key
	float Scale;										// +0xA4 1.0f (co.cpp's FAIL_IF 'Scale <= 0.0f', l.331)
	int BaseAsset;										// +0xA8 -1 (CREATE 4 and CHANGE_BASE_ASSET 38 store the packet's BaseAsset; 0x6F39F0's 'BASE-%d' number; D121)
	RenderObjClass *RenderObject;						// +0xAC (cpacket.cpp's render-state handlers: Class_ID, then rs_track.cpp's methods): co.cpp's G_ASSERT 'RenderObject != 0', l.361
	bool IsHidden;										// +0xB0 (0x6FCB20 toggles it)	// NAME 3 agree qwen+sonnet; was UnknownB0
	char UnknownB1[0xB4 - 0xB1];						// +0xB1  // NAME 1 neutral: unused bytes (padding)
	RefCountPtr<ClientLegoRootClass> LegoRoot;				// +0xB4 (the constructor assigns 0x731FA0's result)  // NAME 2 builder: the client's lego root; was UnknownB4
	std::vector<LegoBoneNameClass> SubPartLegos;  // NAME 2 builder: the sub parts' lego ids Set_Sub_Parts added; was UnknownB8
	std::vector<RegionMaterialDefStruct> Colorization;	// +0xC8 the model's colorization regions (cpacket.cpp's COLORIZATION 17 assigns them, 0x73F770 their operator=)  // NAME 2: what it holds
	std::string DecalName;								// +0xD8 (cpacket.cpp's NAME_DECAL 178 sets it through 0x736140)  // NAME 2: what NAME_DECAL stores in it
	SphereClass Sphere;									// +0xE8 (center, radius): 0x6FED30 fills it from the model  // NAME 2: what it holds
	int WarpState;										// +0xF8	// NAME 3 agree qwen+sonnet; was UnknownF8
	bool IsEngineGlowOn;										// +0xFC (0x7008B0 clears it after 0x810750 on the model)  // NAME 2 builder: the engine glow state last set; was UnknownFC
	int EngineGlowDelay;										// +0x100 -1  // NAME 2 builder: frames the glow stays off (the dock camera sets 3); was Unknown100
	int DamageLevels[5];									// +0x104 1 each (the constructor's body)  // NAME 2 builder: the four quadrants' and the hull's damage level last shown; was Unknown104
	AudibleSoundClass *WarpSound;						// +0x118 a sound 0x6FC880 stops (the destructor releases it)  // NAME 2 builder: the engine loop played during a warp; was Unknown118
	AudibleSoundClass *WarpSecondarySound;						// +0x11C a sound 0x6FC880 stops (the destructor releases it)  // NAME 2 builder: 'Warp_Secondary'; was Unknown11C
	AudibleSoundClass *EngineSound;						// +0x120 a sound (the destructor releases it)  // NAME 2 builder: the engine loop; was Unknown120
	AudibleSoundClass *ThrustSound;						// +0x124 a sound (the destructor releases it)  // NAME 2 builder: the thrust loop; was Unknown124
	bool IgnoreWarpState;									// +0x128 (0x6FC950 sets it)  // NAME 2 builder: Set_Ignore_Warp_State's flag; was Unknown128
	char Unknown129[0x12C - 0x129];						// +0x129  // NAME 1 neutral: unused bytes (padding)
	RelationshipClass Relationship;						// +0x12C (pk_player_object_relationship.h; constructor 0x848C80): 0x6FEEE0 sets it  // NAME 2: what it holds
	AccelClass TiltAccel;								// +0x134 accel.h's (the constructor's Set 0x498F00 with the size factors; the tilt 0x6F3FA0 its Set_Target / Update)  // NAME 2 builder: the accelerator of the tilt rate; was Unknown134
	float Tilt;										// +0x144 (slot +0x28 compares it with +-0.157: which thrust models show)  // NAME 2 builder: the roll angle Apply_Tilt steers; also picks the thrust models; was Unknown144
	int PercentFullState;										// +0x148 the render state 0x6FF1D0 last set (0 to 3 from PercentFull)  // NAME 2 builder: the render state last set from PercentFull; was Unknown148
	unsigned WarpEffectID;								// +0x14C an effect's id (0x6FC880 removes the effect through the client's Get_Effect)  // NAME 2 builder: the warp effect's id; was Unknown14C
	int DamageEffectID;										// +0x150  // NAME 2 builder: the damage particles' effect id; was Unknown150
	int NextDamageSoundTime;										// +0x154  // NAME 2 builder: the client time before the next damage sound; was Unknown154
	RefCountPtr<RenderObjClass> ThrusterModels[6];			// +0x158 the models 0x6F3810 hangs on the ~FL ~FR ~BL ~BR ~FL ~FR bones (the constructor's vector constructor 0x5464F0 / 0x4740B0)  // NAME 2 builder: the models Attach_Thruster_Models hangs: four, then the two full-thrust ones; was Unknown158
	bool HasThrusterModels;									// +0x170  // NAME 2 builder: all six models were made; was Unknown170
	float MaskTimer;									// +0x174 (0x700820 sets 2.0f)	// NAME 3 agree qwen+sonnet; was Unknown174
	Vector3 MaskedColor;									// +0x178 (0x700820)	// NAME 3 agree qwen+sonnet; was Unknown178
	bool AreWingsOpen;									// +0x184 (the constructor's 1; 0x7009A0's state)  // NAME 2 builder: the animation state Set_Wings_Open last set; was Unknown184
	char Unknown185[0x188 - 0x185];						// +0x185 (CREATE allocates 0x188 bytes)  // NAME 1 neutral: unused bytes (padding)
};

// (below ClientObjectClass: co's object emits its inline slots 0x6F2CC0-0x6F2D20 before the two states' 0x6F2D40-0x6F2F00)
// co.cpp's +0x98 object, the object's positional state (postate.cpp's states derive from it): vtable
// 0xB00768, its slots +0x04-+0x14 pure (_purecall), +0x18-+0x2C inline (0x6F2D40-0x6F2E10, emitted with
// co.cpp's default state); ADVANCED_POSITIONAL_UPDATE 62 asks a state's type (+0x04), whether it holds
// a second state (+0x2C), that state (+0x28), and replaces it (+0x24)
class PositionalStateClass							// NAME 5: emote_data.cpp's FAIL_IF text 0xBA1404 'PositionalStateClass::CLIENT_SIDE_PROCEDURAL'
{
public:
	virtual ~PositionalStateClass() {}				// 0x6F2FB0 (scalar deleting), 0x6F2F90
	// the states' types: the value each state class's Get_Type returns, and the cases 0-11 of emote_data.cpp's 0x7E7780
	enum
	{
		UNKNOWN_0 = 0,	// NAME 1 neutral: the default state's, co.h's IdentityPositionalStateClass
		CONSTANT,	// NAME 2 builder: its class
		UNKNOWN_2,	// NAME 1 neutral: a case of 0x7E7780, no class returns it
		SIMPLE,	// NAME 2 builder: its class
		AVATAR,	// NAME 2 builder: its class
		PLANET,	// NAME 2 builder: its class
		UNKNOWN_6,	// NAME 1 neutral: a case of 0x7E7780, no class returns it
		UNKNOWN_7,	// NAME 1 neutral: a case of 0x7E7780, no class returns it
		SHIP,	// NAME 2 builder: its class
		RELATIVE_STATE,	// NAME 2 builder: its class
		UNKNOWN_10,	// NAME 1 neutral: a case of 0x7E7780, no class returns it
		COMPONENT,	// NAME 2 builder: its class
		CLIENT_SIDE_LINEAR,	// NAME 2 builder: its class
		CLIENT_SIDE_HERMITE,	// NAME 2 builder: its class
		CLIENT_SIDE_PROCEDURAL,	// NAME 5 assert: CLIENT_SIDE_PROCEDURAL = 14 is ClientSideProceduralPositionalStateClass's; the FAIL_IF text 0xBA1404 against the client's cmp eax, 0xE
		BONE	// NAME 2 builder: its class
	};
	virtual int Get_Type() = 0;	// +0x04 the state's type  // NAME 5 assert: emote_data.cpp's FAIL_IF text 0xBA1404
	virtual Matrix3D Get_Current_Transform(unsigned int time) = 0;	// NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the family (AP2, run 2026-12-04): Get_Current_Transform, Get_Current_Velocity and Get_Current_Rotation_Rate hit at ConstantPositionalStateClass's and ShipPositionalStateClass's slots, Get_Current_Position at the ship's, Predict_Position at two slots, Predict_Transform at one, each only with `unsigned int` (46 to 67 names tried per slot, 6 forms: a name at two slots by chance ~2e-4, the six together < 1e-9)
	virtual Vector3 Get_Current_Position(unsigned int time) = 0;	// NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: Get_Current_Transform's note
	virtual Vector3 Get_Current_Velocity(unsigned int time) = 0;	// +0x10 0x6F5050 passes the client's +0x10BC  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: Get_Current_Transform's note
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time) = 0;	// +0x14 0x6F3ED0 passes the client's +0x10BC  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: Get_Current_Transform's note
	virtual Vector3 Get_Current_Desired_Rotation(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x18 0x6F2D40  // NAME 5 thunk probable [time 2 builder]; was Unknown_18: hits its slot (13 names x 2 forms, chance 0.005; AP2, run 2026-12-04), after the nodes' Get_Desired_Rotation, which the extrapolating state returns; unsigned as its family
	virtual Vector3 Predict_Position(unsigned int time) { return(Get_Current_Position(time)); }		// +0x1C 0x6F2D70  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_1C: Get_Current_Transform's note
	virtual Matrix3D Predict_Transform(unsigned int time) { return(Get_Current_Transform(time)); }		// +0x20 0x6F2DA0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_20: Get_Current_Transform's note
	virtual void Set_Old_State(PositionalStateClass *state) {}							// +0x24 0x6F2DD0  // NAME 5 thunk probable [state 2 builder]; was Unknown_24: 1 hit of 28 names tried, chance 0.0034 (AP2, run 2026-12-04); cpacket.cpp hands a wrapping state the new ship state
	virtual PositionalStateClass *Get_Old_State() { return(0); }						// +0x28 0x6F2DF0  // NAME 5 thunk confirmed; was Unknown_28: hits at the three wrapping states' 0x7182A0, 0x718650 and 0x718E60 (3 of 4 slots; 67 names x 2 forms: chance < 1e-8; AP2, run 2026-12-04); Set_Old_State's reader
	virtual bool Is_Client_Side() { return(false); }								// +0x2C 0x6F2E10  // NAME 5 thunk probable; was Unknown_2C: 1 hit of 25 names tried, chance 0.008 (AP2, run 2026-12-04); true in the states that wrap another (CLIENT_SIDE_PROCEDURAL's family)
};

// The default state co.cpp's constructor news (4 bytes, vtable 0xB006B8): type 0, no motion
class IdentityPositionalStateClass : public PositionalStateClass	// NAME 5 thunk confirmed; was UnknownB006B8Class: 3 of 4 slots, chance 1.6e-8
{
public:
	virtual int Get_Type() { return(UNKNOWN_0); }										// +0x04 0x6F2E30  // NAME 5 assert: the base's
	virtual Matrix3D Get_Current_Transform(unsigned int time) { return(Matrix3D(true)); }		// +0x08 0x6F2E50  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_08: the base's
	virtual Vector3 Get_Current_Position(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x0C 0x6F2EA0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_0C: the base's
	virtual Vector3 Get_Current_Velocity(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x10 0x6F2ED0  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_10: the base's
	virtual Vector3 Get_Current_Rotation_Rate(unsigned int time) { return(Vector3(0.0f, 0.0f, 0.0f)); }	// +0x14 0x6F2F00  // NAME 5 thunk confirmed [time 2 builder]; was Unknown_14: the base's
};

#endif //__CO_H
