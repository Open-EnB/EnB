// Earth & Beyond client (reconstruction): app\client\co_subtypes.cpp, a provisional name (D122). Notes at the end of the file.
#include "co_subtypes.h"
#include "client.h"
#include "rendobj.h"
#include "..\shared\heightfield.h"

// 0x70E5A0
ClientTurretClass::ClientTurretClass(ClientClass *client, unsigned id) :  // NAME 2 builder
	ClientObjectClass(client, 28, id),
	TargetID(-1),
	ParentID(-1),
	LastAimRotation(true),
	Bone(-1),
	TargetPosition(1.0f, 0.0f, 0.0f),
	Unknown1D0(1.0f)
{
}

// 0x70E6B0 (scalar deleting 0x70E680)
ClientTurretClass::~ClientTurretClass()  // NAME 2 builder
{
	if (ParentID != -1) {
		ClientObjectClass *parent = Client->Find_Object(ParentID);
		if (parent) {
			parent->RenderObject->Release_Bone(Bone);
		}
	}
}

// 0x70E750
void ClientTurretClass::Set_Target(int id)
{
	Unknown1D0 = 0.0f;
	TargetID = id;
}

// 0x70E780
void ClientTurretClass::On_Attach(ClientLegoClass *parent, int slot, int child_slot)  // NAME 5 thunk probable; was Unknown_14
{
	ClientObjectClass *owner = parent->Owner;	// NAME 2 builder
	ParentID = owner->GameID;
	Bone = owner->Get_Bone(slot);
	owner->RenderObject->Capture_Bone(Bone);
}

// 0x70E7D0
void ClientTurretClass::On_Detach(ClientLegoClass *parent, int slot, int child_slot)  // NAME 5 thunk probable; was Unknown_18
{
	if (ParentID != -1) {
		ClientObjectClass *parent_object = Client->Find_Object(ParentID);
		if (parent_object) {
			parent_object->RenderObject->Release_Bone(Bone);
		}
	}
	ParentID = 0;
	TargetID = -1;
	Bone = -1;
}

// NOT EXACT: order (masked 0, raw 2: the cross product's z.Y = dir.Z * y.X loads y.X first, the client dir.Z; the frame, 0x128, the temporaries and the sums are the client's; attempts.py show 0x70E850)
// 0x70E850
void ClientTurretClass::Unknown_20()  // NAME 1 neutral
{
	if (TargetID == -1 || ParentID == -1) {
		return;
	}
	ClientObjectClass *target = Client->Find_Object(TargetID);
	if (!target) {
		return;
	}
	RenderObjClass *model = Client->Find_Object(ParentID)->RenderObject;
	Vector3 target_pos = target->Unknown_24();
	Matrix3D bone(true);
	bone = model->Get_Bone_Transform(Bone);
	Matrix3D inverse(true);
	LastAimRotation.Get_Orthogonal_Inverse(inverse);
	Matrix3D base(true);
	Matrix3D::Multiply(bone, inverse, &base);
	bone = Matrix3D(base);
	Vector3 local;
	Matrix3D::Inverse_Transform_Vector(bone, target_pos, &local);
	Vector3 dir; dir = Normalize(local);	// NAME 2 builder: the unit direction to the target in the bone's frame
	Vector3 y_axis(-dir.Y, dir.X, 0.0f);
	Vector3 z_axis = Vector3::Cross_Product(dir, y_axis);
	Matrix3D aim;
	aim = Matrix3D(dir, y_axis, z_axis, Vector3(0.0f, 0.0f, 0.0f));
	float x_rotation = (float)fabs(aim.Get_X_Rotation());
	float y_rotation = (float)fabs(aim.Get_Y_Rotation());
	float z_rotation = (float)fabs(aim.Get_Z_Rotation());
	if (x_rotation < WWMATH_PI / 2 && y_rotation < WWMATH_PI / 2 && z_rotation < WWMATH_PI / 2) {
		model->Control_Bone(Bone, aim, false);
		LastAimRotation = aim;
		if (Unknown1D0 == 1.0) {
			TargetPosition = target_pos;
		}
	}
}

/*
** Notes
**
** SG (run 2026-11-18): the run is two objects by the CRT initialiser table: type 24 (0x70E2E0-0x70E590, <string>'s
** guard 0x70E550, entry 555) is unknown_70e2e0.cpp; this file is type 28 (0x70E5A0-0x70F030, guard 0x70F000, entry 556).
** The run 0x70E2E0-0x70F030 lies between co_subtype_base.cpp (type 24's base, 0x70DBC0-0x70E2D0, D132) and
** extrap.cpp (from 0x70F040) and has no assert or string naming its file: D122 names it co_subtypes.cpp until one
** does. It holds CREATE 4's two subclasses of ClientObjectClass (cpacket.cpp's switch: type 24 -> 0x70E2E0, type 28
** -> 0x70E5A0; every other type is a plain ClientObjectClass). The compiler-generated pieces (the scalar deleting
** destructors 0x70E350 / 0x70E680 and the this-adjusting thunks 0x70E580, 0x70E590, 0x70F030) come from the
** declarations.
**
** Type 24 adds the height above the land's height field (+0x20C), kept by its position and
** transform setters and its per-frame update through 0x70E3B0, which VC6 inlines into all three (0x70E3B0 itself has
** no caller). The height field is the client's +0x1144 (client.h's HeightMapClass *).
**
** Type 28 hangs on a parent object's attachment slot: attaching (+0x14 0x70E780) records the parent's id and captures
** the slot's bone (ClientLegoClass 0x725A90); SET_TARGET 25 (0x70E750) sets the target; the per-frame update 0x70E850
** turns the bone towards the target (rotation limits of a quarter turn about each axis) and remembers the target's
** position while +0x1D0 is still 1; detaching (+0x18 0x70E7D0) and the destructor release the bone.
**
** 0x70E850 is NOT EXACT (shape): Inverse_Transform_Vector gives the client's subtractions from memory; the client
** normalises with vector3.h's free Normalize (one Length2, the result copied first; NF: the same bytes as the
** member-wise copy-and-scale S9A wrote out), builds the aim
** in a Matrix3D temporary and takes the CRT's fabs (the fabs instruction, not WWMath::Fabs's and): frame 0x128 as
** the client's; z is Vector3::Cross_Product(dir, y) (the same bytes as the terms written out). X1 (2026-12-03): the
** sums follow the client once bone = Matrix3D(base), the transform reads bone and dir is assigned (scheduler pieces).
*/
