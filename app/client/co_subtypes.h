// Earth & Beyond client (reconstruction)
/*
**	Original location: unknown. The run 0x70DBC0-0x70F030 (after co_player_relationship.cpp, before extrap.cpp)
**	has no assert and no __FILE__, so the file name is provisional (D122): app\client\co_subtypes.cpp.
**	CREATE 4's two object subclasses (type 24 0x70E2E0, type 28 0x70E5A0) and type 24's base 0x70DBC0, which adds
**	dynamic_obj.cpp's DynamicObjectClass to ClientObjectClass. Notes at the end of co_subtypes.cpp.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef CO_SUBTYPES_H  // NAME 1 [co_subtypes.h]: provisional file name (D122)
#define CO_SUBTYPES_H

#include "co.h"
#include "..\shared\dynamic_obj.h"

extern int Frame_Toggle;  // NAME 1: observer.h frame toggle

// type 24's base (constructor 0x70DBC0, vtables 0xB02084 / 0xB0206C / 0xB020E4; 0x20C bytes): a ClientObjectClass that
// is also a proximity object, with two transforms indexed by the frame toggle 0xBE350C
class ClientProximityObjectClass : public ClientObjectClass, public DynamicObjectClass  // NAME 5 thunk confirmed
{
public:
	ClientProximityObjectClass(ClientClass *client, int type, unsigned id);	// 0x70DBC0  // NAME 1 [client, type, id]: as the base's
	virtual ~ClientProximityObjectClass();						// +0x00 0x70E0C0 (scalar deleting 0x70E090; thunks 0x70E2A0, 0x70E2B0)
	virtual void Update();							// +0x20 0x70E150 (this frame's transform from slot +0x4C, then the base's update)  // NAME 2 builder: override
	virtual DynamicObjectClass *As_Dynamic_Object() { return(this); }	// +0x04 0x70DC90  // NAME 2 builder
	virtual int As_Proximity_Object() { return((int)this); }		// +0x40 0x70DCB0  // NAME 2 builder: override; returns this
	virtual float Get_Radius() { return(Radius); }		// +0x30 0x70DCD0  // NAME 5 thunk probable
	virtual void Set_Radius(float radius) { DynamicObjectClass::Unknown04 = radius; ClientObjectClass::Set_Radius(radius); }	// +0x34 0x70DCF0  // NAME 5 thunk confirmed [radius 3 agree]
	virtual const char *Get_Name() { return("Unnamed ClientProximityObject"); }	// +0x30 0x70DD20  // NAME 5 thunk confirmed
	virtual Vector3 Get_World_Position() { return(ClientObjectClass::Get_World_Position()); }		// +0x24 0x70DD40  // NAME 2 builder: override
	virtual Vector3 Unknown_48() { return(Unknown_4C().Get_X_Vector()); }			// +0x48 0x70DD70  // NAME 1: slot +0x48
	virtual Matrix3D Unknown_4C() { return(ClientObjectClass::Unknown_28(true)); }	// +0x4C 0x70DDB0  // NAME 1: slot +0x4C
	virtual Vector3 Unknown_2C() { return(ClientObjectClass::Unknown_2C()); }		// +0x2C 0x70DDE0  // NAME 1: slot +0x2C

	virtual unsigned Unknown_Dyn1C();					// +0x1C 0x70E1F0 (the client's +0x10BC / 100)
	virtual int Get_Type();						// +0x20 0x70E220 (Type)	// NAME 5 thunk probable; was Unknown_Dyn20
	virtual float Unknown_Dyn44() { return(Unknown_2C().Length()); }				// +0x44 0x70DE10  // NAME 1: DynamicObjectClass slot +0x44
	virtual Vector3 Get_Position() { return(Transforms[Frame_Toggle ^ 1].Get_Translation()); }	// +0x48 0x70DE80  // NAME 3 agree qwen+sonnet
	virtual Vector3 Unknown_Dyn4C() { return(Transforms[Frame_Toggle ^ 1].Get_X_Vector()); }		// +0x4C 0x70DEC0  // NAME 1: DynamicObjectClass slot +0x4C
	virtual Matrix3D Unknown_Dyn50() { return(Transforms[Frame_Toggle ^ 1]); }					// +0x50 0x70DF00  // NAME 1: DynamicObjectClass slot +0x50
	virtual Vector3 Unknown_Dyn54() { return(Transforms[Frame_Toggle ^ 1].Get_X_Vector()); }		// +0x54 0x70DF90  // NAME 1: DynamicObjectClass slot +0x54
	virtual float Unknown_Dyn58() { return(Transforms[Frame_Toggle ^ 1].Get_X_Vector().Length()); }	// +0x58 0x70DFD0  // NAME 1: DynamicObjectClass slot +0x58
	virtual void Unknown_Dyn64();						// +0x64 0x70E240 (slot +0x68 with slot +0x48)
	virtual Vector3 Unknown_Dyn70() { return(Unknown_Dyn4C()); }									// +0x70 0x70E040  // NAME 1: DynamicObjectClass slot +0x70
	virtual void Unknown_Dyn74(int a, int b, int c, int d) {}	// +0x74 0x70E070  // NAME 1: slot +0x74  // NAME 1 [a, b, c, d]: as the base's

	Matrix3D Transforms[2];								// +0x1AC by 0xBE350C (slot +0x20 writes this frame's, the proximity slots read the other)	// NAME 3 agree qwen+sonnet; was Unknown1AC
};

// type 24 (constructor 0x70E2E0, vtables 0xB02294 / 0xB0227C / 0xB021B0, 0x224 bytes)
class ClientSurfaceObjectClass : public ClientProximityObjectClass  // NAME 5 thunk confirmed; was Unknown70E2E0Class
{
public:
	ClientSurfaceObjectClass(ClientClass *client, int type, unsigned id);	// 0x70E2E0 (CREATE 4 passes its SpaceClientClass, the packet's Type and GameID)  // NAME 1 [client, type, id, ClientSurfaceObjectClass 2]: as the base's
	virtual ~ClientSurfaceObjectClass();  // NAME 2 builder: +0x00 0x70E380 (scalar deleting 0x70E350; thunks 0x70E580, 0x70E590)
	virtual void Update();							// +0x20 0x70E4E0 (the base's, then the height above the ground)  // NAME 2 builder: override
	virtual void Unknown_3C();							// +0x3C 0x70E530 (empty)
	virtual ClientSurfaceObjectClass *Unknown_44() { return(this); }			// +0x44 0x70E330 (this)  // NAME 1 neutral [Unknown_44]: returns this, in-class before deleting dtor
	virtual void Unknown_Dyn68(Vector3 position);			// +0x68 0x70E3F0 (the base's, then the height above the ground)  // NAME 3 agree qwen+sonnet [position]; was pos: as the base's
	virtual void Unknown_Dyn6C(const Matrix3D &tm);		// +0x6C 0x70E460 (the base's, then the height above the ground)  // NAME 1 [tm]: as the base's
	void Update_Height_Above_Ground(const Vector3 &position);			// 0x70E3B0 (no caller: the height above the ground at pos)  // NAME 3 agree qwen+sonnet [position 3 agree qwen+sonnet]; was Unknown_70E3B0: what it reads / was pos

	float HeightAboveGround;									// +0x20C the height above the land's height field	// NAME 3 agree qwen+sonnet; was Unknown20C
	char Unknown210[0x220 - 0x210];						// +0x210 (no function of the run touches it)
	bool Unknown220;									// +0x220 false
	char Unknown221[0x224 - 0x221];						// +0x221 (CREATE allocates 0x224 bytes)
};

// type 28 (constructor 0x70E5A0, vtables 0xB0230C / 0xB022F4, 0x1D4 bytes, over 0x6F2820): attached to a parent object,
// it turns the parent model's bone towards its target
class ClientTurretClass : public ClientObjectClass  // NAME 5 thunk confirmed; was Unknown70E5A0Class
{
public:
	ClientTurretClass(ClientClass *client, int id);	// 0x70E5A0 (CREATE 4 passes its SpaceClientClass and the packet's GameID)  // NAME 1 [client, id, ClientTurretClass 2]: as the base's
	virtual ~ClientTurretClass();  // NAME 2 builder: +0x00 0x70E6B0 (scalar deleting 0x70E680; thunk 0x70F030): releases the parent's bone
	virtual void On_Attach(ClientLegoClass *parent, int slot, int child_slot);	// +0x14 0x70E780 (attached: the parent's id, its slot's bone, captured)  // NAME 5 thunk probable [parent, slot, child_slot]; was Unknown_14
	virtual void On_Detach(ClientLegoClass *parent, int slot, int child_slot);	// +0x18 0x70E7D0 (detached: the bone released)  // NAME 5 thunk probable [parent, slot, child_slot]; was Unknown_18
	virtual void Update();							// +0x20 0x70E850 (turns the parent's bone towards the target)  // NAME 2 builder: override
	void Set_Target(int id);						// 0x70E750 (cpacket.cpp's SET_TARGET 25 passes its TargetID)  // NAME 3 agree qwen+sonnet [id 1 neutral]; was Unknown_70E750: the packet's TargetID

	int TargetID;										// +0x188 -1 (0x70E750: SET_TARGET's TargetID)  // NAME 3 agree qwen+sonnet: what it holds
	int ParentID;										// +0x18C -1 (0x70E780: the parent's GameID)  // NAME 3 agree qwen+sonnet: what it holds
	Matrix3D LastAimRotation;								// +0x190 identity (0x70E850: the aim's last rotation)	// NAME 3 agree qwen+sonnet; was Unknown190
	int Bone;											// +0x1C0 -1 (0x70E780: the parent's bone for the attachment slot)  // NAME 2: what it holds
	Vector3 TargetPosition;									// +0x1C4 (1, 0, 0) (0x70E850: the target's position while +0x1D0 is 1)	// NAME 3 agree qwen+sonnet; was Unknown1C4
	float Unknown1D0;									// +0x1D0 1.0f (0x70E750 clears it)
};

#endif //CO_SUBTYPES_H
