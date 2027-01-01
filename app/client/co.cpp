// Earth & Beyond client (reconstruction): app\client\co.cpp. Notes at the end of the file.
#include "co.h"
#include "eff_o.h"
#include "client.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/aux_roots.h"
#include "co_data.h"
#include "rendobj.h"
#include "client_lego_root.h"
#include "sphere.h"
#include "ini.h"
#include <stdio.h>
#include <string.h>
#include "..\..\wwaudio\AudibleSound.h"
#include "control_keys_manager.h"
#include "..\packets\pk_player_object_relationship.h"
#include "..\shared\g_assert.h"
#include "client_object_events.h"
#include "..\shared\auth_product.h"
#include "emote_data.h"

enum {
	DAMAGE_POOL_SPOT,	// NAME 2 builder: DamageSpot at index 0 in 0x6FD310
	DAMAGE_POOL_LINE,	// NAME 2 builder: DamageLine at index 1
	DAMAGE_POOL_BLOTCH,	// NAME 2 builder: DamageBlotch at index 2
	NUM_DAMAGE_POOLS	// NAME 5 assert: num_pools != NUM_DAMAGE_POOLS (0xB941E8)
};

// The SignalMap the relationship event goes to: a function-static instance (0xBE57C0), not rebuilt
#include "..\shared\unknown_signalbase.h"	// Get_Signal_Map_Instance

// 0x6F2820 passes these sizes to MultiFixedPoolDecalSystemClass. The four size factors follow at 0xB93AD8.
uint32 DamagePoolSizes[NUM_DAMAGE_POOLS] = {	// NAME 2 builder; was Unknown_B93ACC: the three sizes at 0xB93ACC
	ShipAuxDataClass::NUM_DAMAGE_SPOTS, ShipAuxDataClass::NUM_DAMAGE_LINES, ShipAuxDataClass::NUM_DAMAGE_BLOTCHES
};
float PCTiltAccelerationFactor = 0.1f;			// 0xB93AD8  // NAME 2 builder: the tilt acceleration per max tilt rate of a PC; was Unknown_B93AD8
float NPCTiltAccelerationFactor = 0.0125f;			// 0xB93ADC  // NAME 2 builder: the same for other objects; was Unknown_B93ADC
float PCMaxTiltRate = 0.02f;			// 0xB93AE0  // NAME 2 builder: the tilt rate of a PC; was Unknown_B93AE0
float NPCMaxTiltRate = 0.025f;			// 0xB93AE4  // NAME 2 builder: the tilt rate of other objects; was Unknown_B93AE4
float PCTiltScale = 1.0f;			// 0xB93AE8  // NAME 2 builder: the target tilt per turn rate of a PC; was Unknown_B93AE8
float NPCTiltScale = 1.5f;			// 0xB93AEC  // NAME 2 builder: the same for other objects; was Unknown_B93AEC

// 0x6F2820
ClientObjectClass::ClientObjectClass(ClientClass *client, int type, int id) :
	ClientLegoClass(this),
	MultiFixedPoolDecalSystemClass(NUM_DAMAGE_POOLS, DamagePoolSizes),
	Client(client),
	Reports(0),
	GameID(id),
	Type(type),
	PositionalState(0),
	Radius(1.0f),
	RadiusAdjust(0),
	Scale(1.0f),
	BaseAsset(-1),
	RenderObject(0),
	IsHidden(false),
	SubPartLegos(0),
	Sphere(Vector3(0.0f, 0.0f, 0.0f), 0.0f),
	WarpState(0),
	IsEngineGlowOn(false),
	EngineGlowDelay(-1),
	WarpSound(0),
	WarpSecondarySound(0),
	EngineSound(0),
	ThrustSound(0),
	IgnoreWarpState(false),
	Tilt(0),
	PercentFullState(-1),
	WarpEffectID(0),
	DamageEffectID(0),
	NextDamageSoundTime(0),
	HasThrusterModels(false),
	MaskTimer(0),
	MaskedColor(0.0f, 0.0f, 0.0f),
	AreWingsOpen(true)
{
	AuxData = Create_Aux_Root(type, id);
	PositionalState = new IdentityPositionalStateClass;
	Node.Set(this);
	LegoRoot = Create_Client_Lego_Root(this);
	TiltAccel.Set(0, 0, Get_Tilt_Acceleration());
	int i;
	for (i = 0; i < 5; i++) {
		DamageLevels[i] = 1;
	}

	for (i = 0; i < 6; i++) {
		ThrusterModels[i] = NULL;
	}
}

// 0x6F2FE0
ClientObjectClass::~ClientObjectClass()
{
	ClientObjectDataClass::Remove_All(this);
	if (WarpSound) {
		WarpSound->Stop(true);
		WarpSound->Remove_From_Scene();
		WarpSound->Release_Ref();
		WarpSound = NULL;
	}
	if (WarpSecondarySound) {
		WarpSecondarySound->Stop(true);
		WarpSecondarySound->Remove_From_Scene();
		WarpSecondarySound->Release_Ref();
		WarpSecondarySound = NULL;
	}
	if (EngineSound) {
		EngineSound->Stop(true);
		EngineSound->Remove_From_Scene();
		EngineSound->Release_Ref();
		EngineSound = NULL;
	}
	if (ThrustSound) {
		ThrustSound->Stop(true);
		ThrustSound->Remove_From_Scene();
		ThrustSound->Release_Ref();
		ThrustSound = NULL;
	}
	if (Reports) {
		delete Reports;
		Reports = NULL;
	}
	if (LegoRoot) {
		LegoRoot->Unknown_732690();
		LegoRoot = NULL;
	}
	if (RenderObject) {
		RenderObject->Remove();
		RenderObject->Release_Ref();
		RenderObject = NULL;
	}
	if (PositionalState) {
		delete PositionalState;
		PositionalState = NULL;
	}
	if (AuxData) {
		delete AuxData;
		AuxData = NULL;
	}
	GameID = (unsigned)-1;
	for (int i = 0; i < 6; i++) {
		ThrusterModels[i] = NULL;
	}
}

#include <list>
#include "scene.h"
#include "unknown_6bb7e0.h"	// the render hook Set_Model 0x6F33F0 gives every model (vtable 0xB007A4; its constructor inline here)

// 0x6F33F0
void ClientObjectClass::Set_Render_Object(RenderObjClass *model, int base_asset, float scale)
{
	SceneClass *scene = NULL;
	if (RenderObject) {
		scene = RenderObject->Get_Scene();
		RenderObject->Remove();
		RenderObject->Release_Ref();
		RenderObject = NULL;
		if (WarpSound) {
			WarpSound->Attach_To_Object(NULL, -1);
		}
		if (WarpSecondarySound) {
			WarpSecondarySound->Attach_To_Object(NULL, -1);
		}
		if (EngineSound) {
			EngineSound->Attach_To_Object(NULL, -1);
		}
		if (ThrustSound) {
			ThrustSound->Attach_To_Object(NULL, -1);
		}
	}
	RenderObject = model;
	BaseAsset = base_asset;
	Scale = scale;
	if (LegoRoot) {
		LegoRoot->Set_Render_Object(base_asset, Create_Peek(RenderObject));
	}
	if (RenderObject) {
		RenderObject->Add_Ref();
		if (scene) {
			RenderObject->Add(scene);
		}
		RenderObject->Set_Render_Hook(new UnknownB007A4Class);
		Update_Radius();
		if (WarpSound) {
			WarpSound->Attach_To_Object(RenderObject, -1);
		}
		if (WarpSecondarySound) {
			WarpSecondarySound->Attach_To_Object(RenderObject, -1);
		}
		if (EngineSound) {
			EngineSound->Attach_To_Object(RenderObject, -1);
		}
		if (ThrustSound) {
			ThrustSound->Attach_To_Object(RenderObject, -1);
		}
	} else {
		Set_Radius(0);
	}
	if (scene) {
		scene->Release_Ref();
	}
	Refresh_Model();
}

// 0x6F3810. Each attachment is read into EBX before Get_Bone_Index (+0xB0). Only a nonzero index reaches +0x84.
void ClientObjectClass::Attach_Thruster_Models(RenderObjClass *model)
{
	RenderObjClass *front_left = ThrusterModels[0].Peek();	// NAME 2 builder: attachment at ~FL
	if (int index = model->Get_Bone_Index("~FL")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(front_left, index);
	}

	RenderObjClass *front_right = ThrusterModels[1].Peek();	// NAME 2 builder: attachment at ~FR
	if (int index = model->Get_Bone_Index("~FR")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(front_right, index);
	}

	RenderObjClass *back_left = ThrusterModels[2].Peek();	// NAME 2 builder: attachment at ~BL
	if (int index = model->Get_Bone_Index("~BL")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(back_left, index);
	}

	RenderObjClass *back_right = ThrusterModels[3].Peek();	// NAME 2 builder: attachment at ~BR
	if (int index = model->Get_Bone_Index("~BR")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(back_right, index);
	}

	RenderObjClass *full_thrust_left = ThrusterModels[4].Peek();	// NAME 2 builder: the full-thrust attachment at ~FL
	if (int index = model->Get_Bone_Index("~FL")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(full_thrust_left, index);
	}

	RenderObjClass *full_thrust_right = ThrusterModels[5].Peek();	// NAME 2 builder: the full-thrust attachment at ~FR
	if (int index = model->Get_Bone_Index("~FR")) {	// NAME 2 builder: bone index
		model->Add_Sub_Object_To_Bone(full_thrust_right, index);
	}

	int sub_count = model->Get_Num_Sub_Objects();	// NAME 2 builder
	for (int index = 0; index < sub_count; index++) {	// NAME 2 builder: sub-object index
		RefCountPtr<RenderObjClass> sub_object = Create_Get(model->Get_Sub_Object(index));	// NAME 2 builder
		Attach_Thruster_Models(sub_object.Peek());
	}
}








































































// 0x6F39F0
void ClientObjectClass::Update_Radius()
{
	if (!RenderObject) return;
	static INIClass ini;	// NAME 2 builder: cbasset.ini
	if (!ini.Is_Loaded()) {
		ini.Load("cbasset.ini");
	}
	char section[64];	// NAME 2 builder: the ini's section, BASE-n
	_snprintf(section, sizeof(section), "BASE-%d", BaseAsset);
	float radius = ini.Get_Float(section, "Radius");	// NAME 2 builder: the ini key
	RadiusAdjust = ini.Get_Float(section, "RadiusAdjust");
	FAIL_IF(Scale <= 0.0f) {
		Scale = 1.0f;
	}
	radius = (radius + RadiusAdjust) * Scale;

	FAIL_IF(radius < 0.0f) {
		radius = 0.0f;
	}
	Set_Radius(radius);

}

// 0x6F3BA0
void ClientObjectClass::Set_Radius(float value)
{
	Radius = value;
}

// 0x6F3BC0
RenderObjClass *ClientObjectClass::Get_Render_Object()
{
	if (RenderObject == 0) {
		return(RenderObject);
	}
	RenderObject->Add_Ref();
	return(RenderObject);
}
// 0x6F3BF0
void ClientObjectClass::Set_Hidden(bool hidden)
{
	G_ASSERT(RenderObject != 0);
	if (RenderObject) {
		RenderObject->Set_Hidden(hidden);
	}
}
#include "_mono.h"
#include "ww3d.h"
#include "sclient.h"
#include "camera_manager.h"
#include "vector2.h"
#include <math.h>

// 0x6F3C60
void ClientObjectClass::Update()
{
	EmoteDataClass *emote = Get_Emote_Data(this, false);
	if (emote) {
		if (GameID == Client->AvatarID && emote->Has_Pending_Emote()) {
			if (Client->As_Space_Client()->CameraManager->Unknown_79B670()) {
				Client->As_Space_Client()->CameraManager->Set_Bit(0x14);
				emote->Enable();
			}
		}
		emote->Unknown_7E6860();
	}
	if (LegoRoot) {
		LegoRoot->Process();
	}
	Matrix3D tm = Unknown_28(true);
	if (Client->AvatarID == GameID) {
		Mono.Set_Cursor(0, 1);
		Vector3 pos = tm.Get_Translation(); Mono.Printf("Player Pos(%6.1f,%6.1f,%3.1f) ", pos.X, pos.Y, pos.Z);
	}
	switch (Type) {
		case OBJECT_TYPE_LIGHT: Update_Light(); break;
		case OBJECT_TYPE_UNKNOWN_41: return;
	}

	if (RenderObject) {
		if (!tm.Is_Orthogonal()) {
			tm.Re_Orthogonalize();
		}
		RenderObject->Set_Transform(tm);
		Update_Model_Effects();
	}
	if (Type == OBJECT_TYPE_NPC || Type == OBJECT_TYPE_PC) {
		Update_Warp_State();
	}
	if (Type == OBJECT_TYPE_HARVESTABLE) {
		Update_Harvestable_State();
	}
	if (MaskTimer > 0.0f) {
		MaskTimer -= (float)WW3D::Get_Frame_Time() / 1000.0f;
		if (MaskTimer < 0.0f) {
			MaskTimer = 0.0f;
		}
	}
}





// 0x6F3ED0 computes the target tilt from the current Z rotation rate.
float ClientObjectClass::Get_Target_Tilt()
{
	Vector3 rotation = PositionalState->Get_Current_Rotation_Rate(Client->CurrentTime);	// NAME 2 builder; was v: angular velocity from slot +0x14
	float tilt = rotation.Z * -500.0f;	// NAME 2 builder; was x: the scaled Z component
	float scale;	// NAME 2 builder; was k: the multiplier for the object's type
	if (Is_PC()) {
		scale = PCTiltScale;
	} else {
		float turn = Get_Remaining_Turn();	// NAME 2 builder: remaining turn toward the heading
		if (turn < 0.174532935f) {
			return(0.0f);
		} else {
			scale = NPCTiltScale;
		}
	}
	const float limit = 0.628318548f;	// NAME 2 builder: 36 degrees in radians
	tilt = scale * tilt;
	if (tilt < -limit) {
		return(-limit);
	} else if (tilt > limit) {
		return(limit);
	} else {
		return(tilt);
	}
}

// Each branch loads &TiltAccel and pushes its own argument for Set_Desired. Get_Current preserves the rate store and Rotate_X uses tm directly.
// 0x6F3FA0 (slot +0x28's tilt: the turn +0x144 steered toward 0x6F3ED0's angle through +0x134, then the roll)
void ClientObjectClass::Apply_Tilt(Matrix3D &tm)
{
	if (!Is_Ship()) {
		return;
	}
	if (Is_Organic()) {
		return;
	}
	double target = Get_Target_Tilt();	// NAME 2 builder
	double current = Tilt;	// NAME 2 builder
	double rate = TiltAccel.Get_Current();	// NAME 2 builder
	double stop = (rate * rate) / (Get_Tilt_Acceleration() * 2.0f);	// NAME 2 builder
	double diff = fabs(target - current);
	double limit = Get_Max_Tilt_Rate();	// NAME 2 builder
	if (stop > limit) {
		limit = stop;
	}
	if (diff > limit) {
		if (target > current) {
			TiltAccel.Set_Desired(Get_Max_Tilt_Rate());
		} else if (target < current) {
			TiltAccel.Set_Desired(-Get_Max_Tilt_Rate());
		} else TiltAccel.Set_Desired(0.0f);
	} else {
		TiltAccel.Set_Desired(0.0f);
	}
	if (TiltAccel.IsActive) {
		TiltAccel.Update((float)WW3D::Get_Frame_Time());
	}
	Tilt = TiltAccel.Get_Current() + Tilt;
	tm.Rotate_X(Tilt);
}

// 0x6F4290 (0x6F3ED0 calls it): the turn left toward the heading of the state's matrix, 0 within 0.001
float ClientObjectClass::Get_Remaining_Turn()
{
	if (Is_PC()) return(0.0f);
	int id = Client->CurrentTime;
	Vector3 facing = PositionalState->Get_Current_Desired_Rotation(id);	// NAME 2 builder
	float heading = facing.Z;
	if (facing.Z < 0.0f) heading = facing.Z + 6.28318548f;
	Vector3 rotation = PositionalState->Get_Current_Rotation_Rate(id);	// NAME 2 builder: the rotation rate
	float turn = rotation.Z;
	if (rotation.Z == 0.0f) return(0.0f);
	Vector3 axis = PositionalState->Get_Current_Transform(id).Get_X_Vector();	// NAME 2 builder: the transform's X axis
	Vector2 dir(axis.X, axis.Y);
	dir.Normalize();
	if (dir.X * dir.X + dir.Y * dir.Y < 0.0001f) {
		dir.X = 1.0f;
		dir.Y = 0.0f;
	}
	float angle = (float)acos(WWMath::Clamp(dir.X, -1.0f, 1.0f));
	if (dir.Y < 0.0f) {
		angle = 6.28318548f - angle;
	}
	float result = 0.0f;
	float diff = angle - heading;
	if (fabs(diff) > 0.001) {
		if (turn > 0.0f) {
			if (heading >= angle) return(heading - angle);
			return(heading + 6.28318548f - angle);
		}
		if (heading <= angle) return(diff);
		result = angle + 6.28318548f - heading;
	}
	return(result);
}

// 0x6F4550 (unreferenced in the client)
int ClientObjectClass::Unknown_6F4550() { return(0); }
// 0x6F4570 (unreferenced in the client)
int ClientObjectClass::Unknown_6F4570() { return(-1); }
// 0x6F4590
float ClientObjectClass::Get_Tilt_Acceleration()
{
	if (Is_PC()) {
		return(Get_Max_Tilt_Rate() * PCTiltAccelerationFactor);
	}
	return(Get_Max_Tilt_Rate() * NPCTiltAccelerationFactor);
}

// 0x6F45E0
float ClientObjectClass::Get_Max_Tilt_Rate()
{
	if (Is_PC()) {
		return(PCMaxTiltRate);
	}
	return(NPCMaxTiltRate);
}

// 0x6F4610. Find_Valid reads EngineThrustState by name (C28). At done the client compares the type byte
// with 1 (B12). It tests AL again at 0x6F4A60 after combining the X and Y flags with OR at 0x6F4A5E (X3).
Matrix3D ClientObjectClass::Unknown_28(bool thrust)
{
	Matrix3D tm = PositionalState->Get_Current_Transform(Client->CurrentTime);	// NAME 2 builder: the transform now
	if (thrust) {
		Apply_Tilt(tm);
		float turn = Tilt;	// NAME 2 builder
		if (HasThrusterModels) {
			bool on = false;

			const DeltaTemplate<int> *t = Find_Valid<DeltaTemplate<int> >(AuxData, "EngineThrustState");	// NAME 1 neutral: the set field
			if (t) {
				bool full = (t->Value == 2);
				on = (t->Value == 1 || Is_Warping());
				if (full) {
					if (ThrustSound && !ThrustSound->Is_In_Scene()) {
						ThrustSound->Add_To_Scene(true);
					}
					ThrusterModels[0]->Set_Hidden(true);
					ThrusterModels[1]->Set_Hidden(true);
					ThrusterModels[2]->Set_Hidden(true);
					ThrusterModels[3]->Set_Hidden(true);
					ThrusterModels[4]->Set_Hidden(false);
					ThrusterModels[5]->Set_Hidden(false);
					goto done;
				}
			}
			if (turn < -0.15707964f) {
				if (ThrustSound && !ThrustSound->Is_In_Scene() && !on) {
					ThrustSound->Add_To_Scene(true);
				}
				ThrusterModels[0]->Set_Hidden(true);
				ThrusterModels[1]->Set_Hidden(false);
				ThrusterModels[2]->Set_Hidden(false);
				ThrusterModels[3]->Set_Hidden(true);
				ThrusterModels[4]->Set_Hidden(true);
				ThrusterModels[5]->Set_Hidden(true);
			} else if (turn > 0.15707964f) {
				if (ThrustSound && !ThrustSound->Is_In_Scene() && !on) {
					ThrustSound->Add_To_Scene(true);
				}
				ThrusterModels[0]->Set_Hidden(false);
				ThrusterModels[1]->Set_Hidden(true);
				ThrusterModels[2]->Set_Hidden(true);
				ThrusterModels[3]->Set_Hidden(false);
				ThrusterModels[4]->Set_Hidden(true);
				ThrusterModels[5]->Set_Hidden(true);
			} else {
				if (ThrustSound && ThrustSound->Is_In_Scene()) {
					ThrustSound->Stop(true);
					ThrustSound->Remove_From_Scene();
				}
				ThrusterModels[0]->Set_Hidden(true);
				ThrusterModels[1]->Set_Hidden(true);
				ThrusterModels[2]->Set_Hidden(true);
				ThrusterModels[3]->Set_Hidden(true);
				ThrusterModels[4]->Set_Hidden(true);
				ThrusterModels[5]->Set_Hidden(true);
			}
		}
	}
done:
	if (Type == OBJECT_TYPE_PC) {
		Vector3 pos = tm.Get_Translation();	// NAME 2 builder: position in the current transform
		// As at 0x6F4EA7 and 0x6F4F73, capture the upper limit before the x87 load of the lower
		// limit and then bind the coordinate. The two state tests make separate virtual calls.
		if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			float max_z = Client->ZBand.Y;	// NAME 2 builder
			float min_z = Client->ZBand.X;	// NAME 2 builder
			float &z = pos.Z;	// NAME 2 builder
			bool changed_z = true;	// NAME 2 builder
			if (z < min_z) z = min_z;
			else if (z > max_z) z = max_z;
			else changed_z = false;
			if (changed_z) tm.Set_Translation(pos);
		}

		bool changed;	// NAME 2 builder: whether the X or Y clamp moved the position
		if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			float max_x = Client->MaxBounds.X;	// NAME 2 builder
			float min_x = Client->MinBounds.X;	// NAME 2 builder
			float &x = pos.X;	// NAME 2 builder
			bool changed_x;	// NAME 2 builder
			if (x < min_x) {
				x = min_x;
				changed_x = true;
			} else if (x > max_x) {
				x = max_x;
				changed_x = true;
			} else {
				changed_x = false;
			}

			float max_y = Client->MaxBounds.Y;	// NAME 2 builder
			float min_y = Client->MinBounds.Y;	// NAME 2 builder
			float &y = pos.Y;	// NAME 2 builder
			bool changed_y;	// NAME 2 builder
			if (y < min_y) {
				y = min_y;
				changed_y = true;
			} else if (y > max_y) {
				y = max_y;
				changed_y = true;
			} else {
				changed_y = false;
			}
			changed = changed_x | changed_y;
		} else {
			changed = false;
		}
		if (changed) {
			tm.Set_Translation(pos);
		}
	}
	return(tm);
}




































































// 0x6F4C20
Vector3 ClientObjectClass::Get_World_Position()
{
	Vector3 pos = PositionalState->Get_Current_Position(Client->CurrentTime);	// NAME 2 builder: the position now
	if (Type == OBJECT_TYPE_PC) {
		if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			float max_z = Client->ZBand.Y;	// NAME 2 builder
			float min_z = Client->ZBand.X;	// NAME 2 builder
			float &z = pos.Z;	// NAME 2 builder
			if (z < min_z) z = min_z;
			else if (z > max_z) z = max_z;
		}
		if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
			PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			float max_x = Client->MaxBounds.X;	// NAME 2 builder
			float min_x = Client->MinBounds.X;	// NAME 2 builder
			float &x = pos.X;	// NAME 2 builder
			if (x < min_x) x = min_x;
			else if (x > max_x) x = max_x;

			float max_y = Client->MaxBounds.Y;	// NAME 2 builder
			float min_y = Client->MinBounds.Y;	// NAME 2 builder
			float &y = pos.Y;	// NAME 2 builder
			if (y < min_y) y = min_y;
			else if (y > max_y) y = max_y;
		}
	}
	G_ASSERT(pos.Is_Valid());
	return(pos);
}

// 0x6F4E70 (unreferenced in the client). Clamp Z to the height band unless the state is 12, 13 or 14.
bool ClientObjectClass::Clamp_Height(Vector3 &pos)
{
	if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
		PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
		PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
		float max_z = Client->ZBand.Y;	// NAME 2 builder
		float min_z = Client->ZBand.X;	// NAME 2 builder
		float &z = pos.Z;	// NAME 2 builder
		if (z < min_z) {
			z = min_z;
			return(true);
		} else if (z > max_z) {
			z = max_z;
			return(true);
		}
	}
	return(false);
}

// 0x6F4F30 (unreferenced in the client). Clamp X and Y independently and return whether either changed.
bool ClientObjectClass::Clamp_To_Bounds(Vector3 &pos)
{
	if (PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_LINEAR &&
		PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_HERMITE &&
		PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
		float max_x = Client->MaxBounds.X;	// NAME 2 builder
		float min_x = Client->MinBounds.X;	// NAME 2 builder
		float &x = pos.X;	// NAME 2 builder
		bool clamped;	// NAME 2 builder
		if (x < min_x) {
			x = min_x;
			clamped = true;
		} else if (x > max_x) {
			x = max_x;
			clamped = true;
		} else {
			clamped = false;
		}

		float max_y = Client->MaxBounds.Y;	// NAME 2 builder
		float min_y = Client->MinBounds.Y;	// NAME 2 builder
		float &y = pos.Y;	// NAME 2 builder
		bool changed_y;	// NAME 2 builder
		if (y < min_y) {
			y = min_y;
			changed_y = true;
		} else if (y > max_y) {
			y = max_y;
			changed_y = true;
		} else {
			changed_y = false;
		}
		clamped |= changed_y;
		return(clamped);
	}
	return(false);
}

// 0x6F5050 (defined where the client has it, as 0x6F5120 before 0x6F5140: 0x6F51D0 then its atexit stub 0x6F5830 end the run)
Vector3 ClientObjectClass::Unknown_2C()  // NAME 1 neutral: virtual slot +0x2C, the state's velocity now; kept because claimed 0x5821C0 (ui_cpit.cpp) calls it
{
	return(PositionalState->Get_Current_Velocity(Client->CurrentTime));
}

// 0x6F5090 the +0x8C object, made on first use (0x73FDB0 asks for it)
ReportList *ClientObjectClass::Get_Report_List()  // NAME 2 builder: as the declaration
{
	if (!Reports) {
		Reports = new ReportList;
	}
	return(Reports);
}
// (the set find: auxdata.h's Find_Valid; was this file's Unknown_Find_Valid, the same code)
#include "sclient.h"
#define RSTRACK_CLASSID	0x10001	// NAME 2: the class id the handlers test
#include "assetmgr.h"
#include "ww3d.h"
#include "nullrobj.h"
// The model loader's helpers, declared as far as 0x6F51D0 calls them (none rebuilt):
// E&B's asset manager (the object at *0xBDADC0, a WW3DAssetManager): its first own slot makes a model at a scale and HSV shift
#include "..\shared\enbassetmgr.h"





// rs_track.cpp's render object (ACTIVATE_RENDER_STATE 48 and INIT_RENDER_STATE 47 call the same two)
#include "..\shared\rs_track.h"

// the holder of a segmented line (segline_create.cpp: 0x4981E0 makes one, 0x4983A0 reads it from an INI section)
#include "..\shared\segline_create.h"

#include "..\shared\message.h"	// Message_Error 0x4BC260
static RenderObjClass *Make_Render_Obj(int base_asset, ClientClass *client, float scale, const Vector3 &hsv_shift);	// NAME 2 builder [base_asset 2, client 2, scale 2, hsv_shift 2]: order-fit, provisional; was Unknown_6F51D0: it makes the model of a BASE-n section; the parameters are 0x6F5140's

// 0x6F5120
void ClientObjectClass::Clear_Changed()  // NAME 2 builder: as the declaration
{
	if (AuxData) {
		((DeltaItem *)AuxData)->Clear_Changed();
	}
}

// 0x6F5140
RenderObjClass *ClientObjectClass::Create_Base_Asset_Model(int base_asset, ClientClass *client, float scale, const Vector3 &hsv)
{
	SpaceClientClass *sclient = client ? client->As_Space_Client() : NULL;	// NAME 2 builder: the client as its space client, NULL without one
	WW3DAssetManager::Get_Instance()->Set_Activate_Fog_On_Load(true);
	if (sclient && sclient->Get_Unknown1320()) {
		WW3D::Enable_Overbright_Modify_On_Load(true);
	}
	RenderObjClass *robj = Make_Render_Obj(base_asset, client, scale, hsv);	// NAME 2 builder: the model made
	WW3D::Enable_Overbright_Modify_On_Load(false);
	WW3DAssetManager::Get_Instance()->Set_Activate_Fog_On_Load(true);
	return(robj);
}
// (basset.ini: 0x6F51D0's guarded static, its guard 0xBE6D02 tested at 0x6F51DE)
// 0x6F51D0
static RenderObjClass *Make_Render_Obj(int base_asset, ClientClass *client, float scale, const Vector3 &hsv_shift)	// NAME 2 builder [base_asset 2, client 2, scale 2, hsv_shift 2]: as the prototype
{
	static INIClass ini; if (!ini.Is_Loaded()) { ini.Load("basset.ini"); }	// NAME 2 builder: basset.ini's sections
	
	
	
	char section[256];
	sprintf(section, "BASE-%d", base_asset);
	if (base_asset == -1) {
		return(new Null3DObjClass("NULL"));
	}
	if (!ini.Find_Section(section)) {
		return(AssetManager->Create_Render_Obj("missing"));
	}
	if (ini.Get_Bool(section, "OverbrightOff", false)) {
		WW3D::Enable_Overbright_Modify_On_Load(false);
	}
	if (ini.Is_Present(section, "NULLOBJECT")) {
		return(new Null3DObjClass("NULL"));
	}
	if (ini.Is_Present(section, "RSLID")) {
		int rslid = ini.Get_Int(section, "RSLID", -1);
		if (rslid == -1 || client == NULL) {
			return(AssetManager->Create_Render_Obj("missing"));
		}
		RenderStateListClass *list = (RenderStateListClass *)client->RSLRegistry->Unknown_764030(rslid);	RenderStateTrackerClass *track = new RenderStateTrackerClass(*list, scale, hsv_shift);	// NAME 2 builder [list, track]: the render-state list of the RSLID section and the track model made of it
		int link_id = ini.Get_Int(section, "LINKID", -1);
		int rs_id = ini.Get_Int(section, "RSID", -1);
		if (link_id == -1) {
			track->Activate_Render_State(rs_id);
			return((RenderObjClass *)track);
		}
		track->Unknown_460880(link_id, rs_id);
		track->Activate_Render_State(link_id);
		return((RenderObjClass *)track);
	}
	if (ini.Is_Present(section, "FILE")) {
		char name[256];
		char file[256];
		ini.Get_String(section, "FILE", "", file, 255);
		ini.Get_String(section, "NAME", "", name, 255);
		RenderObjClass *robj = AssetManager->Create_Render_Obj(name, scale, hsv_shift);	// NAME 1 neutral: a filler kept (the model the asset manager made)
		if (robj) {
			return(robj);
		}
		AssetManager->Load_3D_Assets(file);
		robj = AssetManager->Create_Render_Obj(name, scale, hsv_shift);
		if (robj) {
			return(robj);
		}
		Message_Error("Base Asset", "", __FILE__, __LINE__, "Could not create render object %s from file %s", name, file);
		return(AssetManager->Create_Render_Obj("missing"));





	}
	if (ini.Is_Present(section, "Width")) {
		SegmentedLineCreatorClass segline(true);
		segline.Load_From_INI(&ini, section, scale, hsv_shift);
		RenderObjClass *line = segline.Line.Peek();
		FAIL_IF(!segline) return(NULL);
		line->Add_Ref();
		return(line);
	}
	return(NULL);
}















































// 0x6F5850
bool ClientObjectClass::Is_Ship_Or_Hulk()
{
	if (Type >= OBJECT_TYPE_NPC && (Type <= OBJECT_TYPE_PC || Type == OBJECT_TYPE_HULK)) {
		return(true);
	}
	return(false);
}
bool ClientObjectClass::Unknown_6F5880() { if (Type >= OBJECT_TYPE_NPC && (Type <= OBJECT_TYPE_PC || Type == OBJECT_TYPE_HULK)) return(true); return(false); }	// 0x6F5880 (0x6F5850's twin; 0x6FCB70 calls it out of line)  // NAME 1 neutral: a type test
// 0x6F58B0
bool ClientObjectClass::Is_Mechanical_Ship()
{
	if (Is_Ship_Or_Hulk()) {
		return(!Is_Organic());
	}
	return(false);
}

// 0x6F5980
bool ClientObjectClass::Is_Targetable()
{
	switch (Type) {
		case OBJECT_TYPE_NPC:
		case OBJECT_TYPE_PC:
		case OBJECT_TYPE_CAPITAL:
		case OBJECT_TYPE_PLANET:
		case OBJECT_TYPE_ITEM:
		case OBJECT_TYPE_GATE:
		case OBJECT_TYPE_STARBASE:
		case OBJECT_TYPE_PLANET_STRUCTURE:
		case OBJECT_TYPE_HULK:
		case OBJECT_TYPE_RESOURCE:
		case OBJECT_TYPE_DRONE:
		case OBJECT_TYPE_HARVESTABLE:
			return(true);
		case OBJECT_TYPE_DECO:
			if (AuxData) {
				return(((DecoAuxDataClass *)AuxData)->AppearsInRadar.Value);
			}
			break;
	}
	return(false);
}

// 0x6F5A10
bool ClientObjectClass::Is_Ship() const
{
	if (Type >= OBJECT_TYPE_NPC && Type <= OBJECT_TYPE_PC) {
		return(true);
	}
	return(false);
}

// 0x6F5A40
bool ClientObjectClass::Is_PC()
{
	switch (Type) {
		case OBJECT_TYPE_PC:
			return(true);
	}
	return(false);
}

// 0x6F5A60
bool ClientObjectClass::Is_Planet() { if (Type == OBJECT_TYPE_PLANET) return(true); return(false); }  // NAME 5 thunk probable: the declaration's

// 0x6F5A80
bool ClientObjectClass::Is_Component()
{
	if (Type == OBJECT_TYPE_ITEM || Type == OBJECT_TYPE_DRONE) {
		return(true);
	}
	return(false);
}

// 0x6F5AB0
bool ClientObjectClass::Unknown_6F5AB0() { if (Type == OBJECT_TYPE_UNKNOWN_5) return(true); return(false); }  // NAME 1 neutral: a type test
// 0x6F5AD0
bool ClientObjectClass::Unknown_6F5AD0() { if (Type == OBJECT_TYPE_UNKNOWN_6) return(true); return(false); }  // NAME 1 neutral: a type test
// 0x6F5AF0
bool ClientObjectClass::Unknown_6F5AF0() { if (Type == OBJECT_TYPE_UNKNOWN_7) return(true); return(false); }  // NAME 1 neutral: a type test
// 0x6F5B10
bool ClientObjectClass::Is_Light() { if (Type == OBJECT_TYPE_LIGHT) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5B30
bool ClientObjectClass::Is_Missile() { if (Type == OBJECT_TYPE_MISSILE) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5B50
bool ClientObjectClass::Is_Nebula() { if (Type == OBJECT_TYPE_NEBULA) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5B70
bool ClientObjectClass::Is_Stargate() { if (Type == OBJECT_TYPE_GATE) return(true); return(false); }
// 0x6F5B90
bool ClientObjectClass::Is_Starbase() { if (Type == OBJECT_TYPE_STARBASE) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5BB0
bool ClientObjectClass::Unknown_6F5BB0() { if (Type == OBJECT_TYPE_UNKNOWN_13) return(true); return(false); }  // NAME 1 neutral: a type test
// 0x6F5BD0
bool ClientObjectClass::Unknown_6F5BD0() { if (Type == OBJECT_TYPE_UNKNOWN_14) return(true); return(false); }  // NAME 1 neutral: a type test

// 0x6F5BF0
bool ClientObjectClass::Is_Planet_Unit()
{
	if (Type >= OBJECT_TYPE_PLANET_UNIT && Type <= OBJECT_TYPE_PLANET_STRUCTURE) {
		return(true);
	}
	return(false);
}

// 0x6F5C20
bool ClientObjectClass::Unknown_6F5C20()
{
	if (Type >= OBJECT_TYPE_UNKNOWN_16 && Type <= OBJECT_TYPE_PLANET_ORE) {
		return(true);
	}
	return(false);
}

// 0x6F5C50
bool ClientObjectClass::Unknown_6F5C50()
{
	if (Type >= OBJECT_TYPE_UNKNOWN_17 && Type <= OBJECT_TYPE_PLANET_ORE) {
		return(true);
	}
	return(false);
}

// 0x6F5C80
bool ClientObjectClass::Is_Planet_Ore() { if (Type == OBJECT_TYPE_PLANET_ORE) return(true); return(false); }  // NAME 5 thunk probable: the declaration's

// 0x6F5CA0
bool ClientObjectClass::Is_Planet_Mobile_Unit()
{
	if (Type >= OBJECT_TYPE_PLANET_MOBILE_UNIT && Type <= OBJECT_TYPE_PLANET_ROVER) {
		return(true);
	}
	return(false);
}

// 0x6F5CD0
bool ClientObjectClass::Is_Planet_Vehicle()
{
	if (Type >= OBJECT_TYPE_PLANET_VEHICLE && Type <= OBJECT_TYPE_PLANET_ROVER) {
		return(true);
	}
	return(false);
}

// 0x6F5D00
bool ClientObjectClass::Unknown_6F5D00()
{
	if (Type >= OBJECT_TYPE_UNKNOWN_21 && Type <= OBJECT_TYPE_PLANET_ROVER) {
		return(true);
	}
	return(false);
}

// 0x6F5D30
bool ClientObjectClass::Unknown_6F5D30() { if (Type == OBJECT_TYPE_UNKNOWN_22) return(true); return(false); }  // NAME 1 neutral: a type test
// 0x6F5D50
bool ClientObjectClass::Is_Planet_Rover() { if (Type == OBJECT_TYPE_PLANET_ROVER) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5D70
bool ClientObjectClass::Is_Planet_Structure() { if (Type == OBJECT_TYPE_PLANET_STRUCTURE) return(true); return(false); }  // NAME 5 thunk probable: the declaration's

// 0x6F5D90
bool ClientObjectClass::Is_Attachment()
{
	switch (Type) {
		case OBJECT_TYPE_TURRET:
			return(true);
		case OBJECT_TYPE_UNKNOWN_29:
			return(true);
	}
	return(false);
}

// 0x6F5DC0
bool ClientObjectClass::Is_Turret() { if (Type == OBJECT_TYPE_TURRET) return(true); return(false); }  // NAME 5 thunk probable: the declaration's
// 0x6F5DE0
bool ClientObjectClass::Is_Decoration() { return(Type == OBJECT_TYPE_DECO); }  // NAME 5 thunk probable: the declaration's
// 0x6F5E00
bool ClientObjectClass::Is_Manufacturing_Lab() const { return(Type == OBJECT_TYPE_MANUFACTURING_LAB); }  // NAME 5 thunk probable: the declaration's
// 0x6F5E20
bool ClientObjectClass::Is_Harvestable() { return(Type == OBJECT_TYPE_HARVESTABLE); }


// 0x6F5E40
bool ClientObjectClass::Is_Organic()
{
	const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(AuxData, "IsOrganic");	// NAME 1 neutral [t 1]: the found field
	if (t) return(t->Get_Value());
	return(false);

}

// 0x6F5ED0
bool ClientObjectClass::Is_In_PVP() const
{
	const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(AuxData, "IsInPVP");	// NAME 1 neutral [t 1]: the found field

	if (t) return(t->Value);
	return(false);
}

// 0x6F5F60
bool ClientObjectClass::Is_PVP_Changed()
{
	return(Find_Changed<DeltaTemplate<bool> >(AuxData, "IsInPVP") != NULL);



}


#include "..\audio\soundlib.h"		// the warp state 0x6FBEF0, the engine sounds 0x6FDBD0
#include "..\..\wwaudio\Sound3D.h"
// eff_o.cpp's effects, their factory (cdecl) and the unary end the warp state fills: eff_o.h, included first
// The aux-data roots' constructors and the CREATE factory (0x6F6000-0x6FBEF0), to the end line below (tools/re/auxroots.py wrote them until 2026-12-03)
// the CREATE factory (0x6F6000)
AuxDataClass *ClientObjectClass::Create_Aux_Root(int type, int id)  // NAME 2 builder [type 2, id 2]: as the declaration
{
	switch (type) {
		case OBJECT_TYPE_NPC:
		case OBJECT_TYPE_PC:
			return new ShipAuxDataClass(id);
		case OBJECT_TYPE_HULK:
			return new HulkAuxDataClass(id);
		case OBJECT_TYPE_PLANET:
			return new PlanetAuxDataClass(id);
		case OBJECT_TYPE_STARBASE:
			return new StarBaseAuxDataClass(id);
		case OBJECT_TYPE_LIGHT:
			return new LightAuxDataClass(id);
		case OBJECT_TYPE_RESOURCE:
		case OBJECT_TYPE_DECO:
		case OBJECT_TYPE_UNKNOWN_41:
			return new DecoAuxDataClass(id);
		case OBJECT_TYPE_GATE:
			return new GateAuxDataClass(id);
		case OBJECT_TYPE_MANUFACTURING_LAB:
			return new ManufacturingLabAuxData(id);
		case OBJECT_TYPE_HARVESTABLE:
			return new HarvestableAuxDataClass(id);
		case OBJECT_TYPE_ITEM:
			return new ComponentAuxDataClass(id);
	}
	return 0;
}
#include "shiputils.h"	// Apply_Ship_Colorization, Update_Damage_Particles, Update_Blood_Particles
#include "shared/auxdata/aux_item.h"	// Ship.Inventory.Cargo.N (0x6FA150): the item family's constructor

#include "shared/auxdata/aux_buff.h"	// Ship.BuffArray.N.Elements.N (0x707430): the buff family's constructor
// (end of the aux-data roots' constructors and the CREATE factory)
































































































































































































































// 0x6FBEF0 (the warp state: PrivateWarpState's messages, then GlobalWarpState's sounds, effects and camera modes)
void ClientObjectClass::Update_Warp_State()
{
	bool player = (Is_PC() && GameID == Get_Client()->AvatarID);	// NAME 2 builder: the object is the player's own ship (type 1, the client's avatar id)
	{
		const DeltaTemplate<int> *t = Find_Changed<DeltaTemplate<int> >(AuxData, "PrivateWarpState");	// NAME 1 neutral [t 1]: the changed field
		if (t) {
			WarpState = t->Value;

			switch (WarpState) {
				case 5:
					Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Engine unavailable. Please wait.", 0);
					SoundLibrary::Play_2D_Sound("On_Fail", 2);
					break;
				case 6:
					if (Type == OBJECT_TYPE_PC) {
						SoundLibrary::Play_2D_Sound("On_Fail", 2);
						Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Warp failed - local gravity interference.", 0);
					}
					break;
				case 7:
					Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Warp target lost.", 0);
					break;
				case 8:
					Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_CONTEXT, "Warp target reached.", 0);
					break;
				case 9:
					Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Warp followers disrupted.", 0);
					break;
				case 11:
					Get_Client()->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Warp interrupted - out of energy.", 0);
					break;
			}
		}
	}
	const DeltaTemplate<int> *t = Find_Changed<DeltaTemplate<int> >(AuxData, "GlobalWarpState");	// NAME 1 neutral [t 1]: the changed field
	if (!t || IgnoreWarpState) {
		return;
	}
	WarpState = t->Value;




	const DeltaStatsContainer *stats = Find_Valid<DeltaStatsContainer>(AuxData, "CurrentStats");	// NAME 2 builder


	int level = 1;
	if (stats) {
		level = stats->WarpPowerLevel.Value;
		if (level < 1) {
			level = 1;
		} else if (level > 6) {
			level = 6;
		}
	}
	char loop[128];
	char sound[128];
	EffectClass *effect;
	switch (WarpState) {
		case 1: {
			const DeltaTemplate<int> *trail = Find_Valid<DeltaTemplate<int> >(AuxData, "EngineTrailType");  // NAME 2 builder

			int trail_id = 22; if (trail) trail_id = trail->Value + 22;
			_snprintf(loop, sizeof(loop), "engine_loop_%d", trail_id);
			_snprintf(sound, sizeof(sound), "warp_start_%d", level);
			if (player) {
				SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (WarpSound) {
				WarpSound->Stop(true);
				WarpSound->Remove_From_Scene();
				WarpSound->Release_Ref();
			}
			if (WarpSecondarySound) {
				WarpSecondarySound->Stop(true);
				WarpSecondarySound->Remove_From_Scene();
				WarpSecondarySound->Release_Ref();
			}
			if (player) { static const float v25 = 2.5f; WarpSound = SoundLibrary::Play_3D_Sound(loop, Unknown_28(true), 0, v25); } else { WarpSound = SoundLibrary::Play_3D_Sound(loop, Unknown_28(true), 0, 1.0f); }	// two calls, as the client pushes 2.5f and 1.0f separately (F8)	// NAME 1 neutral
			WarpSecondarySound = SoundLibrary::Play_3D_Sound("Warp_Secondary", Unknown_28(true), 0, 1.0f);
			if (WarpSound) {
				WarpSound->Attach_To_Object(RenderObject, -1);
			}
			if (WarpSecondarySound) {
				WarpSecondarySound->Attach_To_Object(RenderObject, -1);
			}
			if (player) {
				((SpaceClientClass *)Get_Client())->CameraManager->Set_Bit(2);
			}
			if (Is_PC() && AreWingsOpen) {
				Play_State_Animation(RenderObject, 1, 0);
				AreWingsOpen = false;
			}
			WarpEffectID = Get_Client()->Next_Local_ID();
			effect = Create_Effect(0x1BB, WarpEffectID, -1, Client->CurrentTime, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);
			if (!effect) {
				return;
			}
			UnaryEffectClass *target = effect->As_Unary_Effect();
			if (target) {
				target->Set_Source_Object_ID(GameID);
			} else {
				G_ASSERT(0);
			}
			MainViewClass *view = Get_Client()->As_Space_Client()->MainView;	// NAME 2 builder
			Client->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
			break;
		}






		case 2: {
			_snprintf(sound, sizeof(sound), "warp_enter_%d", level);
			if (player) {
				((SpaceClientClass *)Get_Client())->CameraManager->Set_Bit(3);
				SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (WarpSound) {
				WarpSound->Add_To_Scene(true);
			}
			if (WarpSecondarySound) {
				WarpSecondarySound->Add_To_Scene(true);
			}
			if (!WarpEffectID) {
				return;
			}
			EffectClass *old = Get_Client()->Get_Effect(WarpEffectID);	// NAME 2 builder: the previous warp effect
			if (old) {
				old->End_Now();
			}
			WarpEffectID = Get_Client()->Next_Local_ID();
			effect = Create_Effect(0x2C6, WarpEffectID, -1, Client->CurrentTime, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);
			if (!effect) {
				return;
			}
			UnaryEffectClass *target = effect->As_Unary_Effect();
			if (target) {
				target->Set_Source_Object_ID(GameID);
			} else {
				G_ASSERT(0);
			}
			MainViewClass *view = Get_Client()->As_Space_Client()->MainView;	// NAME 2 builder
			Client->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
			break;
		}
		case 3: case 7: case 8: case 9: case 11:	// (the lines after l.1620 are short: 0x6FC880 follows)
			_snprintf(sound, sizeof(sound), "warp_exit_%d", level);
			if (player) {
				((SpaceClientClass *)Get_Client())->CameraManager->Set_Bit(4); SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (Is_PC() && AreWingsOpen != true) {
				Play_State_Animation(RenderObject, 2, 0); AreWingsOpen = true;
			}
			Stop_Warp_Effects(); break;
	}
}

// 0x6FC880
void ClientObjectClass::Stop_Warp_Effects()
{
	if (WarpSound) {
		WarpSound->Stop(true);
		WarpSound->Remove_From_Scene();
	}
	if (WarpSecondarySound) {
		WarpSecondarySound->Stop(true);
		WarpSecondarySound->Remove_From_Scene();
	}
	if (WarpEffectID) {
		EffectClass *effect = Client->Get_Effect(WarpEffectID);	// NAME 2 builder
		if (effect) {
			effect->End_Now();
		}
		WarpEffectID = 0;
	}
	if (Is_PC() && AreWingsOpen != true) {
		Play_State_Animation(RenderObject, 2, 0);
		AreWingsOpen = true;
	}
}
// 0x6FC950
void ClientObjectClass::Set_Ignore_Warp_State(bool value)
{
	IgnoreWarpState = value;
}

// 0x6FC970
bool ClientObjectClass::Is_Warping()
{
	if (Type == OBJECT_TYPE_NPC || Type == OBJECT_TYPE_PC) {
		return(WarpState == 2);
	}
	return(false);
}
#include "light.h"	// LightClass (0x6FC9A0)
// (0x6FC9A0 goes through LightClass's setters, the far range through Set_Far_Attenuation_Range's doubles: exact, as the char * Get_Float / Set_Floats pair was; Set_Floats on (char *)light + 0xC8, or typed aux reads into the char * model, lose it)
//
// 0x6FC9A0
void ClientObjectClass::Update_Light()
{
	LightAuxDataClass *aux = (LightAuxDataClass *)AuxData;	// NAME 2 builder: a light's aux root (CREATE type 8)
	LightClass *light = (LightClass *)RenderObject;	// NAME 2 builder: its model, a ww3d2 light (+0x98 Intensity ... +0xC8 FarAttenStart)
	if (aux->Intensity.Is_Changed()) {
		light->Set_Intensity(aux->Intensity.Value);
	}
	if (aux->DiffuseRGB.Is_Changed()) {
		light->Set_Diffuse(aux->DiffuseRGB.Value);
	}
	if (aux->SpecularRGB.Is_Changed()) {
		light->Set_Specular(aux->SpecularRGB.Value);
	}
	if (aux->AmbientRGB.Is_Changed()) {
		light->Set_Ambient(aux->AmbientRGB.Value);
	}
	if (aux->Attenuation.Is_Changed() || aux->AttenuationFactors.Is_Changed()) {
		switch (aux->Attenuation.Value) {
			case 0:
				light->Set_Far_Attenuation_Range(1000000.0f, 1000000.0f);
				return;
			case 1:
				light->Set_Far_Attenuation_Range(aux->AttenuationFactors.Value.X, aux->AttenuationFactors.Value.Y);
				break;
			case 2:
				light->Set_Far_Attenuation_Range(aux->AttenuationFactors.Value.X, aux->AttenuationFactors.Value.X);
				break;
			case 3:
				light->Set_Far_Attenuation_Range(aux->AttenuationFactors.Value.X, aux->AttenuationFactors.Value.Y);
				break;
		}
	}
}

// (the new flag is !visible, not !UnknownB0: the client keeps the argument in eax for it and the call)
// 0x6FCB20
void ClientObjectClass::Set_Visible(bool visible)
{

	if (visible != !IsHidden) {
		IsHidden = !visible;
		if (LegoRoot) {
			LegoRoot->Unknown_18(visible);
		}
	}
}

// (0x6FD310 and 0x6FE1E0 read the decal and damage arrays through delta_array.h's Get_Value: its G_ASSERT on
// that header's line 93, the client's string 0xB80078, inline in 0x6FD310 as in inv_data_peek's 0x68AB80)



#include "proj_decal_manager.h"





// a field that is set (+0x70 not 0), else NULL (auxdata.h's find; the bool copy 0x705450 is out of line in 0x6FCB70)



// No dead read (run 2026-12-03 eve, F5): the hue shift is 0x6F5140's const Vector3 & (a Vector3 temporary per site: the six share one slot as the client's, frame 0x58, with no braces), 0x6F5140 picks its space client in one conditional expression and reads +0x1320 through SpaceClientClass's inline Get_Unknown1320(), and the reset is 0x6FEAC0 itself, which the client holds out of line with no caller: so the client inlines 0x6F5140 and operator= at three sites, only the temporary's destructor at the fourth, nothing at the last two
// 0x6FCB70 (Set_Model and SUBPARTS 0x6FEF70 call it last): the damage state reset, the sphere, the colorization,
// then for an organic type 0 or 1 that isn't IsOrganic the six bone models (+0x158) from base assets 0x618 / 0x617 / 0x73F, hidden
void ClientObjectClass::Refresh_Model()
{
	Reset_Damage_State();
	Update_Bounding_Sphere();
	if (!Colorization.empty() && RenderObject) Apply_Ship_Colorization(RenderObject, Colorization);
	SpaceClientClass *sclient = Get_Client()->As_Space_Client(); if (sclient && sclient->Get_Avatar_ID() == Get_Game_ID()) sclient->Request_Ship_Rebuild();	// NAME 2 builder: the client as its SpaceClientClass
	if (Is_Ship()) {


		if (!Is_Organic()) {
			ThrusterModels[0] = Create_Get(Create_Base_Asset_Model(0x618, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			ThrusterModels[2] = Create_Get(Create_Base_Asset_Model(0x618, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			ThrusterModels[1] = Create_Get(Create_Base_Asset_Model(0x617, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			ThrusterModels[3] = Create_Get(Create_Base_Asset_Model(0x617, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			ThrusterModels[4] = Create_Get(Create_Base_Asset_Model(0x73F, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			ThrusterModels[5] = Create_Get(Create_Base_Asset_Model(0x73F, Get_Client(), 1.0f, Vector3(0.0f, 0.0f, 0.0f)));
			HasThrusterModels = true;
			for (int i = 0; i < 6; i++) {
				if (ThrusterModels[i]) {
					ThrusterModels[i]->Set_Hidden(true);
				} else {
					G_ASSERT(0); HasThrusterModels = false;
				}
			}
			if (HasThrusterModels) Attach_Thruster_Models(RenderObject);
		}
	}
}


// 0x6FD2C0
void ClientObjectClass::Update_Model_Effects()
{
	FAIL_IF(!RenderObject) {return;}
	Update_Damage_Decals();
	Update_Engine_Sounds();
	Update_Damage_State();
}
// (the changed find: auxdata.h's Find_Changed; was this file's Find_Changed_Field, nested ifs: the same code)
// 0x6FD310 (the damage decals: the DamageSpot / DamageLine / DamageBlotch items that changed, one decal pool each; the generator first: the client tests ProjDecalAssetID with jl to Clear_Decal_Slot; the array Cast 0x709A40 out of line at Spot / Line, inline at Blotch: the loops' Is_Changed calls spend the budget, no dead code)
void ClientObjectClass::Update_Damage_Decals()
{
	if (!Is_Ship_Or_Hulk()) {
		return;
	}
	ProjDecalManagerClass *proj_decal_manager = ((SpaceClientClass *)Client)->ProjDecalManager;




	FAIL_IF(!proj_decal_manager) {return;}
	bool spot_changed[ShipAuxDataClass::NUM_DAMAGE_SPOTS];	// NAME 2 builder: one flag per decal slot
	bool line_changed[ShipAuxDataClass::NUM_DAMAGE_LINES];	// NAME 2 builder: one flag per decal slot
	bool blotch_changed[ShipAuxDataClass::NUM_DAMAGE_BLOTCHES];	// NAME 2 builder: one flag per decal slot
	const DeltaArray<ProjectedDecalClass> *arrays[NUM_DAMAGE_POOLS];  // NAME 2 builder
	{
		const DeltaArray<ProjectedDecalClass> *t = Find_Changed<DeltaArray<ProjectedDecalClass> >(AuxData, "DamageSpot");	// NAME 1 neutral [t 1]: the changed array, if any


		arrays[DAMAGE_POOL_SPOT] = t;
		if (t) {
			for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_SPOTS; i++) spot_changed[i] = t->Get_Item(i)->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(spot_changed, 0, sizeof(spot_changed));
		}
	}
	{
		const DeltaArray<ProjectedDecalClass> *t = Find_Changed<DeltaArray<ProjectedDecalClass> >(AuxData, "DamageLine");	// NAME 1 neutral [t 1]: the changed array, if any

		arrays[DAMAGE_POOL_LINE] = t;
		if (t) {
			for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_LINES; i++) line_changed[i] = t->Get_Item(i)->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(line_changed, 0, sizeof(line_changed));
		}

	}
	{
		const DeltaArray<ProjectedDecalClass> *t = Find_Changed<DeltaArray<ProjectedDecalClass> >(AuxData, "DamageBlotch");	// NAME 1 neutral [t 1]: the changed array, if any


		arrays[DAMAGE_POOL_BLOTCH] = t;
		if (t) {
			for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_BLOTCHES; i++) blotch_changed[i] = t->Get_Item(i)->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(blotch_changed, 0, sizeof(blotch_changed));
		}
	}
	if (arrays[DAMAGE_POOL_SPOT] || arrays[DAMAGE_POOL_LINE] || arrays[DAMAGE_POOL_BLOTCH]) {
		bool *changed[NUM_DAMAGE_POOLS] = { spot_changed, line_changed, blotch_changed };
		int num_pools = PoolCount;







		FAIL_IF(num_pools != NUM_DAMAGE_POOLS) {
			if (num_pools >= NUM_DAMAGE_POOLS) num_pools = NUM_DAMAGE_POOLS;
		}
		for (int pool = 0; pool < num_pools; pool++) {
			const DeltaArray<ProjectedDecalClass> *array = arrays[pool];  // NAME 2 builder
			bool *pool_changed = changed[pool];
			if (array) {
				int size = Pools[pool].Size;
				for (int slot = 0; slot < size; slot++) {
					if (pool_changed[slot]) {
						const ProjectedDecalClass &decal = array->Get_Value(slot);	// NAME 2 builder
						if (decal.ProjDecalAssetID >= 0) {
							Generator_PoolID = pool;
							Generator_SlotID = slot;
							DecalGeneratorClass *generator = Lock_Decal_Generator();
							proj_decal_manager->Unknown_7633E0(generator, decal, RenderObject);
							RenderObject->Create_Decal(generator);
							Unlock_Decal_Generator(generator);
						} else {
							Clear_Decal_Slot(pool, slot);
						}
						pool_changed[slot] = false;
					}
				}
			} else {
				Clear_Pool(pool);
			}
		}
	}
}















// 0x6FD7A0 (the engine sounds 0x6FDBD0 call it for a type-1 object in view mode 1; its four creates read E&B's AssetManager 0xBDADC0 at 0x6FD82E / 0x6FD872 / 0x6FD909 / 0x6FD9A0, not WW3DAssetManager::TheInstance 0xBFAEE0): the engine models
// plnt_eng_p1 / p2 and ste01p1 / p2, hidden, on every 'exhaust' bone of robj and its sub-objects
void ClientObjectClass::Add_Engine_Models(RenderObjClass *robj)	// NAME 2 builder [robj 2]
{
	FAIL_IF(!robj) {return;}
	int count = robj->Get_Num_Bones();
	for (int i = 0; i < count; i++) {
		const char *bone = robj->Get_Bone_Name(i); if (strnicmp(bone, "exhaust", 7) == 0) {
			robj->Remove_Sub_Objects_From_Bone(i);
			RefCountPtr<RenderObjClass> obj = Create_Get(AssetManager->Create_Render_Obj("plnt_eng_p1"));
			if (obj) {
				robj->Add_Sub_Object_To_Bone(obj.Peek(), i);
				obj->Set_Hidden(true);
			}
			obj = Create_Get(AssetManager->Create_Render_Obj("plnt_eng_p2"));
			if (obj) {
				robj->Add_Sub_Object_To_Bone(obj.Peek(), i);
				obj->Set_Hidden(true);
			}
			obj = Create_Get(AssetManager->Create_Render_Obj("ste01p1"));
			if (obj) {
				robj->Add_Sub_Object_To_Bone(obj.Peek(), i);
				obj->Set_Hidden(true);
			}
			obj = Create_Get(AssetManager->Create_Render_Obj("ste01p2"));
			if (obj) {
				robj->Add_Sub_Object_To_Bone(obj.Peek(), i);
				obj->Set_Hidden(true);
			}
		}
	}
	int sub_count = robj->Get_Num_Sub_Objects();
	for (int j = 0; j < sub_count; j++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(robj->Get_Sub_Object(j));
		Add_Engine_Models(sub.Peek());
	}
}










// (0x6FDBD0's finds: auxdata.h's Find_Changed and Find_Valid, one call each, the field name a literal)




// 0x6FDBD0 (the engine sounds: the engine and thrust loops when EngineTrailType changed, then EngineThrustState)
void ClientObjectClass::Update_Engine_Sounds()
{
	// (a dead NULL-root DeltaTemplate<int> find stood here, D272: free since run 2026-11-30; the line stays, since dropping it shifts co.cpp's later lines and loses 11 pairs)
	if (!Is_Mechanical_Ship()) {
		return;
	}
	{
		const DeltaTemplate<int> *t = Find_Changed<DeltaTemplate<int> >(AuxData, "EngineTrailType");	// NAME 1 neutral [t 1]: the changed EngineTrailType field
		if (t) {
			if (Type == OBJECT_TYPE_PC && Client->As_Space_Client()->ViewMode == 1) {
				Add_Engine_Models(RenderObject);
			}
			if (EngineSound) {
				EngineSound->Stop(true);
				EngineSound->Remove_From_Scene();
				EngineSound->Release_Ref();
				EngineSound = NULL;
			}
			int trail = t->Value;
			char sound[128];
			if (Is_PC()) {
				_snprintf(sound, sizeof(sound), "engine_loop_%d", trail + 1);
			} else {
				_snprintf(sound, sizeof(sound), "npc_engine_loop_%d", BaseAsset % 6);
			}
			EngineSound = SoundLibrary::Play_3D_Sound(sound, Unknown_28(false), 0, 1.0f);
			if (!EngineSound) {
				EngineSound = SoundLibrary::Play_3D_Sound("engine_loop_1", Unknown_28(false), 0, 1.0f);
			}
			if (EngineSound) {
				EngineSound->Attach_To_Object(RenderObject, -1);
			}
			if (ThrustSound) {
				ThrustSound->Stop(true);
				ThrustSound->Remove_From_Scene();
				ThrustSound->Release_Ref();
				ThrustSound = NULL;
			}
			if (Is_PC()) {
				_snprintf(sound, sizeof(sound), "thrust_loop_%d", trail + 1);
			} else {
				_snprintf(sound, sizeof(sound), "npc_thrust_loop_%d", BaseAsset % 6);
			}
			ThrustSound = SoundLibrary::Play_3D_Sound(sound, Unknown_28(false), 0, 1.0f);
			if (!ThrustSound) {
				ThrustSound = SoundLibrary::Play_3D_Sound("imploop1.wav", Unknown_28(false), 0, 1.0f);
			}
			if (ThrustSound) {
				ThrustSound->Attach_To_Object(RenderObject, -1);
			}
		}
	}

	const DeltaTemplate<int> *t = Find_Valid<DeltaTemplate<int> >(AuxData, "EngineThrustState");	// NAME 1 neutral [t 1]: the set EngineThrustState field
	if (!t) {
		return;
	}
	int state = t->Value;
	bool emote = false;
	EmoteDataClass *data = Get_Emote_Data(this, false);
	if (data) {
		emote = data->Unknown_7E7A70();
	}
	bool camera = (GameID == Client->AvatarID && Client->As_Space_Client()->CameraManager->Unknown_79B690());	// NAME 2 builder
	bool forced = (emote || camera);
	bool on = (state == 1 || Is_Warping() || forced);	// NAME 2 builder
	if (IsEngineGlowOn != on) {
		if (EngineSound) {
			if (on && WarpState != 1) {
				if (!Is_Warping()) {
					EngineSound->Add_To_Scene(true);
				}
				if (ThrustSound) {
					ThrustSound->Stop(true);
					ThrustSound->Remove_From_Scene();
				}
			} else {
				EngineSound->Stop(true);
				EngineSound->Remove_From_Scene();
			}
		}
		Set_Engine_Glow(RenderObject, on);
		IsEngineGlowOn = on;
	}
	if (IsEngineGlowOn) {
		if (EngineGlowDelay > 0) {
			EngineGlowDelay--;
			Set_Engine_Glow(RenderObject, false);
			return;
		}
		if (EngineGlowDelay == 0) {
			EngineGlowDelay = -1;
			Set_Engine_Glow(RenderObject, true);
		}
	}
}











































































// a damage fraction's level: 4 from one half, 3 from a quarter, 2 above 0, else 1 (inline in 0x6FE1E0)
static inline int Get_Damage_Level(const float &damage) { if (damage >= 0.5f) return(4); if (damage >= 0.25f) return(3); if (damage > 0.0f) return(2); return(1); }  // NAME 2 builder [damage 2]: a damage fraction's level 1 to 4; was Unknown_Damage_Level


// 0x6FE1E0 (the damage state: the damage sounds of a type-1 object, then the shield or hull and the four quadrants' levels into the model)
void ClientObjectClass::Update_Damage_State()
{
	if (!Is_Ship_Or_Hulk()) {
		return;
	}
	if (Client && Is_PC()) {
		unsigned now = Client->CurrentTime;
		if ((unsigned)NextDamageSoundTime < now) {
			if (DamageLevels[0] == 4 || DamageLevels[1] == 4 || DamageLevels[2] == 4 || DamageLevels[3] == 4 || DamageLevels[4] == 4) {
				SoundLibrary::Play_3D_Sound("Level_3_Ship_Damage", Unknown_28(true), 2, 1.0f);
				NextDamageSoundTime = now + 4000;
			} else if (DamageLevels[0] == 3 || DamageLevels[1] == 3 || DamageLevels[2] == 3 || DamageLevels[3] == 3 || DamageLevels[4] == 3) {
				SoundLibrary::Play_3D_Sound("Level_2_Ship_Damage", Unknown_28(true), 2, 1.0f);
				NextDamageSoundTime = now + 5000;
			} else if (DamageLevels[0] == 2 || DamageLevels[1] == 2 || DamageLevels[2] == 2 || DamageLevels[3] == 2 || DamageLevels[4] == 2) {
				SoundLibrary::Play_3D_Sound("Level_1_Ship_Damage", Unknown_28(true), 2, 1.0f);
				NextDamageSoundTime = now + 6000;
			}
		}
	}
	float hull = 0.0f;
	if (Is_Organic()) {
		const DeltaInterpolator *t = Find_Valid<DeltaInterpolator>(AuxData, "ShieldPercent");	// NAME 1 neutral [t 1]: the found field

		float shield;
		if (t) shield = t->Get_Value(Client->Get_Time());
		else shield = 1.0f;
		hull = WWMath::Clamp(1.0f - shield, 0.0f, 1.0f);
	} else {

		const DeltaTemplate<float> *points = Find_Valid<DeltaTemplate<float> >(AuxData, "HullPoints");	// NAME 2 builder [points 2]: the hit points field

		const DeltaTemplate<float> *max = Find_Valid<DeltaTemplate<float> >(AuxData, "MaxHullPoints");	// NAME 2 builder [max 2]: the maximum hit points field


		if (points && max && max->Value != 0.0f) {
			hull = 1.0f - WWMath::Clamp(points->Value / max->Value, 0.0f, 1.0f);
		}
	}
	float quadrant[ShipAuxDataClass::NUM_DAMAGE_QUADRANTS];	// NAME 2 builder: damage fraction in each quadrant
	{
		const DeltaArray<float> *t = Find_Valid<DeltaArray<float> >(AuxData, "VisibleQuadrantDamagePercent");	// NAME 1 neutral [t 1]: the found field


		if (t) {
			for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_QUADRANTS; i++) {	// NAME 2 builder [i]: quadrant
				quadrant[i] = 1.0f - WWMath::Clamp(t->Get_Value(i), 0.0f, 1.0f);
			}
		} else {
			for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_QUADRANTS; i++) quadrant[i] = 0.0f;	// NAME 2 builder [i]: quadrant



		}
	}
	int level[ShipAuxDataClass::NUM_DAMAGE_QUADRANTS];	// NAME 2 builder: damage level in each quadrant
	for (int i = 0; i < ShipAuxDataClass::NUM_DAMAGE_QUADRANTS; i++) {	// NAME 2 builder [i]: quadrant
		level[i] = Get_Damage_Level(quadrant[i]);
		if (level[i] == DamageLevels[i]) level[i] = 0;
	}
	int hull_level = Get_Damage_Level(hull);	// NAME 2 builder
	if (hull_level == DamageLevels[4]) hull_level = 0;
	if (level[0] == 0 && level[1] == 0 && level[2] == 0 && level[3] == 0 && hull_level == 0) {
		return;
	}
	if (Is_PC()) {
		DamageEffectID = Update_Damage_Particles(RenderObject, level, hull_level, Client, GameID, DamageEffectID);
	} else {
		bool view = false;
		switch (Client->As_Space_Client()->ViewMode) {
			case 0:
				view = false;
				break;
			case 1:
			case 5:
				view = true;
				break;
			default:
				G_ASSERT(0);
				break;
		}
		bool is_organic = Is_Organic();
		DamageEffectID = Update_Blood_Particles(RenderObject, hull_level, BaseAsset, GameID, is_organic, view, Client, DamageEffectID);
	}
	for (int j = 0; j < ShipAuxDataClass::NUM_DAMAGE_QUADRANTS; j++) {	// NAME 2 builder [j]: quadrant
		if (level[j]) DamageLevels[j] = level[j];
	}
	if (hull_level) DamageLevels[4] = hull_level;
}

// The levels as one chained assignment: VC6 then keeps the 1 in ebx for the levels, the hull level, the +0x104 stores and the Type <= 1 compare (the client's)
// 0x6FEAC0 (no caller in the client: 0x6FCB70 inlines it, with 0x6F58B0 / 0x6F5880 called there) the damage state back to level 1: the model's levels and +0x104
void ClientObjectClass::Reset_Damage_State()
{
	if ((Is_Mechanical_Ship() || Unknown_6F5880()) && RenderObject) {
		int levels[4]; levels[3] = levels[2] = levels[1] = levels[0] = 1;	// NAME 2 builder [levels 2]: the four quadrants' damage levels
		Set_Engine_Glow(RenderObject, 0);
		DamageEffectID = Update_Damage_Particles(RenderObject, levels, 1, Client, GameID, DamageEffectID);
		IsEngineGlowOn = false;
		for (int j = 0; j < 4; j++) DamageLevels[j] = 1;	// NAME 2 builder [j 1]
		DamageLevels[4] = 1;
	}
}






// The sphere moved by slot +0x28's transform (Matrix3D * Vector3: the client's sum order is VC6's own, the source's is EA's)
// 0x6FEC40
void ClientObjectClass::Get_Bounding_Sphere(SphereClass *sphere)
{

	FAIL_IF(!sphere) {return;}
	sphere->Init(Sphere.Center, Sphere.Radius);
	sphere->Transform(Unknown_28(0));
}
// 0x6FED30
void ClientObjectClass::Update_Bounding_Sphere()
{
	if (RenderObject == 0) {
		Sphere.Init(Vector3(0.0f, 0.0f, 0.0f), Radius);
	} else {
		RenderObject->Get_Obj_Space_Bounding_Sphere(Sphere);
	}
}





// 0x6FED80
Matrix3D ClientObjectClass::Get_Lego_Transform(const LegoBoneNameClass &lego)  // NAME 2 builder: as the declaration
{
	if (LegoRoot) {
		return(LegoRoot->Get_Lego_Transform(lego));
	}
	if (RenderObject) {
		return(RenderObject->Get_Transform());
	}
	G_ASSERT(RenderObject);
	return(Matrix3D::Identity);
}
// 0x6FEEE0
void ClientObjectClass::Set_Relationship(const RelationshipClass &relationship)
{
	PlayerObjectRelationshipChangeEvent event(this, Relationship, relationship);
	Relationship = relationship;
	Get_Signal_Map_Instance().emit(this, event);
}
#include "..\packets\pk_sub_parts.h"
#include "client_lego_impl.h"	// the sub parts' legos (SUBPARTS 0x6FEF70)
// 0x6FEF70 (cpacket.cpp's SUBPARTS 180): the +0xB4 object drops the old sub parts' legos (last first), the
// list takes the packet's names, and each gets its lego from 0x7294D0; then 0x6FCB70
#include "unknown_7294d0.h"
void ClientObjectClass::Set_Sub_Parts(SubPartsPacket *packet)
{
	if (LegoRoot) {
		for (std::vector<LegoBoneNameClass>::reverse_iterator it = SubPartLegos.rbegin(); it != SubPartLegos.rend(); it++) {  // NAME 1 neutral

			LegoRoot->Remove(*it);
		}
	}
	SubPartLegos.clear();
	ClientClass *client = Get_Client();	// NAME 2 builder: the object's client
	G_ASSERT(client);
	unsigned count = packet->Get_Count();
	for (unsigned i = 0; i < count; i++) {
		const SubPart &part = packet->Get(i);  // NAME 2 builder: the sub part read
		LegoBoneNameClass id(part.Name);  // NAME 1 neutral
		SubPartLegos.push_back(id);
		if (LegoRoot && client) {
			RefCountPtr<ClientLegoInterface> lego = Unknown_7294D0(id, 1, part.Value, client, 1.0f); LegoRoot->Add(lego);  // NAME 2 builder [lego 2]
		}
	}
	Refresh_Model();
}



























// 0x6FF1D0
void ClientObjectClass::Update_Harvestable_State()
{
	if (Type == OBJECT_TYPE_HARVESTABLE && RenderObject && RenderObject->Class_ID() == RSTRACK_CLASSID && AuxData) {
		const DeltaTemplate<float> *t = Find_Changed<DeltaTemplate<float> >(AuxData, "PercentFull");	// NAME 1 neutral [t 1]: the changed field
		if (t) {

			float percent = t->Value;
			int state;
			if (percent < 0.0001f) state = 3;
			else if (percent < 0.3f) state = 2;
			else if (percent < 0.75f) state = 1;
			else state = 0;
			if (PercentFullState != state) {
				PercentFullState = state;
				((RenderStateTrackerClass *)RenderObject)->Activate_Render_State(state);
			}
		}
	}
}

// 0x6FF330
void ClientObjectClass::Get_Combat_Level(std::string &text)
{
	int level = 0;
	const DeltaTemplate<int> *t = Find_Valid<DeltaTemplate<int> >(AuxData, "CombatLevel");	// NAME 1 neutral [t 1]: the found field

	if (t) level = t->Value;
	char buf[64];
	_snprintf(buf, sizeof(buf), " (%d)", level);
	text = buf;
}

// (Get_Name 0x6FF4B0 and Get_Display_Name 0x6FF7A0 pick Name or Owner, Owner first for type 1, in one conditional expression on the inline Is_PC(): the client tests the type with its movsx / dec / je, and the four implicit AuxDataName temporaries of the one full expression take a slot each (the client's four, frame 0xD0 in Get_Name; an if / else on it gives the same code with the arms' slots shared, frame 0x68, and a switch (Type) one inline call fewer: Get_Name's assign then inlines its last _Eos, which the client calls))
// 0x6FF4B0 the object's name: Name, else Owner (Owner first for type 1), else "Unknown" (the name read through DeltaString::Get(), as Get_Display_Name's)
void ClientObjectClass::Get_Name(std::string &name)
{
	const DeltaString *t;	// NAME 1 neutral [t 1]: the set field
	!Is_PC() ? ((t = Find_Valid<DeltaString>(AuxData, "Name")) || (t = Find_Valid<DeltaString>(AuxData, "Owner"))) : ((t = Find_Valid<DeltaString>(AuxData, "Owner")) || (t = Find_Valid<DeltaString>(AuxData, "Name")));
	name = t ? t->Get() : "Unknown";
}

// 0x6FF7A0 the name label: the object's name, behind its Title or Rank for a type other than 0 (the Name / Owner pick as Get_Name's)
void ClientObjectClass::Get_Display_Name(std::string &text)
{
	const DeltaString *t;	// NAME 1 neutral [t 1]: the set field
	!Is_PC() ? ((t = Find_Valid<DeltaString>(AuxData, "Name")) || (t = Find_Valid<DeltaString>(AuxData, "Owner"))) : ((t = Find_Valid<DeltaString>(AuxData, "Owner")) || (t = Find_Valid<DeltaString>(AuxData, "Name")));
	const char *name = t ? t->Get() : "Unknown";	// NAME 2 builder: the picked Name / Owner text
	if (Type == OBJECT_TYPE_NPC) {
		text = std::string(name);
	} else {
		const char *title; t = Find_Valid<DeltaString>(AuxData, "Title"); title = t ? t->String : "";	// NAME 2 builder [title 2]: the title text
		if (*title) {
			text = std::string(title) + " " + name;
		} else {
			const char *rank; t = Find_Valid<DeltaString>(AuxData, "Rank"); rank = t ? t->String : "";	// NAME 2 builder [rank 2]: the rank text
			if (*rank) {
				text = std::string(rank) + " " + name;
			} else {
				text = name;
			}
		}
	}
}


// 0x6FFC80 (Owner's Cast out of line, the other three inline, as the client's: each test through co.h's member template Find_Changed_Field, one level over the changed find, as ui_buff 0x561030)
bool ClientObjectClass::Get_Changed_Display_Name(std::string &text)
{
	if (Find_Changed_Field((const DeltaString *)NULL, "Owner")
		|| Find_Changed_Field((const DeltaString *)NULL, "Name")
		|| Find_Changed_Field((const DeltaString *)NULL, "Rank")
		|| Find_Changed_Field((const DeltaString *)NULL, "Title")) {
		Get_Display_Name(text);
		return(true);
	}
	return(false);
}


























// 0x6FFE90
bool ClientObjectClass::Is_Guilded()
{
	if (!Is_Ship()) return(false);
	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildRank.Value != GUILD_RANK_NONE);
}



// 0x6FFF00
const char *ClientObjectClass::Get_Guild_Name()
{
	if (!Is_Ship()) return(0);
	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(0);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildName.String);
}



// 0x6FFF50
GuildRankType ClientObjectClass::Get_Guild_Rank()
{
	if (!Is_Ship()) return(GUILD_RANK_NONE);
	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(GUILD_RANK_NONE);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildRank.Value);
}



// 0x6FFFA0
const char *ClientObjectClass::Get_Guild_Rank_Name()
{
	if (!Is_Ship()) return(0);
	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(0);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildRankName.String);
}

// 0x6FFFF0
void ClientObjectClass::Get_Guild_Label(std::string &text)
{
	if (Is_Guilded()) {
		const char *guild = Get_Guild_Name();	// NAME 2 builder: the ship's guild name
		const char *own = Client->Get_Guild_Name();	// NAME 2 builder: the player's own guild name
		if (guild && own && strcmp(own, guild) == 0) {
			text = "[";
			text += guild;
			text += " ";
			text += Get_Guild_Rank_Name();
			text += "]";
		} else {
			text = "[";
			text += guild;
			text += "]";
		}
	}
}


// 0x700400
bool ClientObjectClass::Is_Guild_Info_Changed()
{
	if (Find_Changed_Field((const DeltaString *)NULL, "GuildName")
		|| Find_Changed<DeltaTemplate<GuildRankType> >(AuxData, "GuildRank")
		|| Find_Changed_Field((const DeltaString *)NULL, "GuildRankName")
		|| Find_Changed<DeltaTemplate<Vector3> >(AuxData, "SameGuildTagColor")
		|| Find_Changed<DeltaTemplate<Vector3> >(AuxData, "OtherGuildTagColor")) return(true);
	return(false);
}











// 0x700670
bool ClientObjectClass::Get_Guild_Color(Vector3 &color)
{
	if (!Is_Guilded()) {
		return(false);
	}
	const char *guild = Get_Guild_Name();	// NAME 2 builder: the ship's guild name
	const char *own_guild = Client->Get_Guild_Name();	// NAME 2 builder: the player's own guild name
	bool same = guild && own_guild && strcmp(guild, own_guild) == 0;



	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	if (same) {
		color = aux_data->SameGuildTagColor.Value;
	} else {
		color = aux_data->OtherGuildTagColor.Value;
	}
	return(true);
}







































// 0x700800 (unreferenced in the client)
int ClientObjectClass::Unknown_700800() { return(0); }


// 0x700820
void ClientObjectClass::Set_Masked_Color(const Vector3 &color)
{
	MaskTimer = 2.0f;
	MaskedColor = color;
}










// 0x700860
bool ClientObjectClass::Is_Rescue_Beacon_Active()
{
	if (!Is_Ship()) return(false);
	ShipAuxDataClass *aux_data = (ShipAuxDataClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->IsRescueBeaconActive.Value);
}


// 0x7008B0
bool ClientObjectClass::Turn_Off_Engine_Glow()
{
	if (!Is_Mechanical_Ship()) return(false);
	if (!RenderObject) return(false);
	Set_Engine_Glow(RenderObject, 0);
	IsEngineGlowOn = false;
	return(true);
}

// 0x7009A0
void ClientObjectClass::Set_Wings_Open(bool on, bool force)
{
	if (force || on != AreWingsOpen) {
		if (on) {
			Play_State_Animation(RenderObject, 2, 0);
			AreWingsOpen = true;
			return;
		}
		Play_State_Animation(RenderObject, 1, 0);
		AreWingsOpen = false;
	}
}































/*
**	Reconstruction notes (T11, 2026-10-27)
**
**	co.cpp in the client: 0x6F2820-0x700A50 (__FILE__ e:\build\beta\G\app\Client\co.cpp). Not rebuilt
**	yet: the constructor 0x6F2820, the destructor 0x6F2FE0, the slots +0x20 0x6F3C60 and +0x28 0x6F4610,
**	the damage / engine / warp members (0x6FCB70, 0x6FE1E0; the warp state 0x6FBEF0, the damage decals 0x6FD310 (exact, R10d) and the engine sounds 0x6FDBD0 written by DF1, exact), 0x6FEF70 (l.2284) and
**	0x6F5F60. The aux-data roots' constructors and the CREATE factory 0x6F6000-0x6FBEF0 are the
**	block after 0x6F5F60 (D58; aux_roots.cpp until 2026-11-19b; tools/re/auxroots.py wrote it until 2026-12-03). The asserts sit on the client's lines (D25): the blank stretches hold the
**	members not yet written; members without asserts (0x6FF4B0-0x700400, 0x6FF7A0) sit where room was.
**
**	The constructor (T17's reading of 0x6F2820, for whoever rebuilds it): ClientObjectClass is
**	'ClientLegoClass (client.h, +0x00, 0x4C bytes, constructed with the object itself), then
**	MultiFixedPoolDecalSystemClass (+0x4C, 0x14 bytes, ww3d2's decalsys.h; constructed (3, the pool sizes at
**	0xB93ACC); its vtable in the object 0xB006F4: 0x709E90, ww3d2's 0x981A40 / 0x981BB0 / 0x981CC0 and
**	Generate_Decal_Id 0x6F2C90)'. Then in order: the node at +0x60 (vtable 0xB00764, GenericNode; +0x6C the
**	node's address, +0x74 -1, +0x78 4), +0x7C the client, +0x8C 0, +0x90 the id (third argument), +0x94 the type
**	(second argument, a byte), +0x98 0, +0x9C 1.0f, +0xA0 0, +0xA4 1.0f, +0xA8 -1, +0xAC 0, +0xB0 false,
**	+0xB4 0, an object at +0xB8 (0x843910; byte +0xB8 = type), +0xBC/+0xC0/+0xC4 one 0x4E9CB0(0) result,
**	+0xC8 (0x843DB0; +0xCC 0, byte +0xC8 = type), +0xD0/+0xD4 0, byte +0xD8 = type, a std::string at +0xDC,
**	+0xE8-+0xF4 0 (the sphere), +0xF8 0, +0xFC false, +0x100 -1, +0x118-+0x124 0, +0x128 false, the
**	RelationshipClass at +0x12C (0x848C80), 0x498C10 at +0x134, +0x144 0, +0x148 -1, +0x14C-+0x154 0, six
**	RefCountPtr at +0x158 (vector constructor 0x5464F0 / 0x4740B0), +0x170 false, +0x174-+0x180 0,
**	+0x184 true; then the two vtables, AuxData = the factory Create_Aux_Root(type, id),
**	+0x98 = new PositionalStateClass (4 bytes, vtable 0xB006B8), +0x70 = this, +0xB4 = 0x731FA0(...) (a
**	RefCountPtr assignment), 0x498F00 at +0x134 with a radius from the floats 0xB93AD8-0xB93AE4 by type,
**	+0x104-+0x114 = 1 and the six RefCountPtrs cleared. The destructor 0x6F2FE0 has 7 EH states and
**	releases +0x118-+0x124 (slots +0xA0 / +0x70, a ref count at +0x14), +0x8C, +0xB4 (0x732690), +0xAC.
**
**	Forms: the aux-data accessors leave through 'if (!Is_Ship()) return(x);' (the inline type
**	test): a plain '(Type >= 0 && Type <= 1)' merges the early return with the FAIL_IF's tail. Tests of
**	type 1 go through the inline one-case switch 0x6F5A40 (movsx, dec, jne) where the client has that
**	form, and a plain 'Type == 1' where it compares the byte. Float copies the client makes through the
**	FPU need an inline getter or setter (LightClass's setters in 0x6FC9A0, SphereClass::Init).
**	0x6FFFF0 under D165's FAIL_IF (the && form) has no dead read. The call at 0x6F3FF9 stays out of line
**	with the turn and tilt named in 0x6F3ED0 and explicit returns at both limits.
**	0x6FEAC0's dead find went with Is_Organic's Get_Value(), 0x6FFC80's dead reads with the member Is_String_Field_Changed, 0x6FCB70's with 0x6F5140's Vector3 temporaries and SpaceClientClass::Get_Unknown1320(), run 2026-12-03 eve.
*/
