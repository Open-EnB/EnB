// Earth & Beyond client (reconstruction): app\client\co.cpp. Notes at the end of the file.
#include "co.h"
#include "eff_o.h"
#include "client.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_roots_all.h"
#include "co_data.h"
#include "rendobj.h"
#include "sphere.h"
#include "vector3.h"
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









// The SignalMap the relationship event goes to: a function-static instance (0xBE57C0), not rebuilt
#include "unknown_signalbase.h"	// Unknown_4F7EF0

// The data next to the object's code (.data 0xB93ACC-0xB93AE7): the pool sizes the constructor hands
// MultiFixedPoolDecalSystemClass, then four factors the size functions multiply
int Unknown_B93ACC[3] = { 15, 10, 5 };	// 0xB93ACC
float Unknown_B93AD8 = 0.1f;			// 0xB93AD8
float Unknown_B93ADC = 0.0125f;			// 0xB93ADC
float Unknown_B93AE0 = 0.02f;			// 0xB93AE0
float Unknown_B93AE4 = 0.025f;			// 0xB93AE4
float Unknown_B93AE8 = 1.0f;			// 0xB93AE8
float Unknown_B93AEC = 1.5f;			// 0xB93AEC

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
static inline void Attach_To_Bone(RenderObjClass *model, RenderObjClass *object, const char *bone_name)
{
	int bone = model->Get_Bone_Index(bone_name);
	if (bone) {
		model->Add_Sub_Object_To_Bone(object, bone);
	}
}

// 0x6F3810
void ClientObjectClass::Unknown_6F3810(RenderObjClass *model)
{
	Attach_To_Bone(model, Unknown158[0].Peek(), "~FL");
	Attach_To_Bone(model, Unknown158[1].Peek(), "~FR");
	Attach_To_Bone(model, Unknown158[2].Peek(), "~BL");
	Attach_To_Bone(model, Unknown158[3].Peek(), "~BR");
	Attach_To_Bone(model, Unknown158[4].Peek(), "~FL");
	Attach_To_Bone(model, Unknown158[5].Peek(), "~FR");
	int count = model->Get_Num_Sub_Objects();
	for (int i = 0; i < count; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object(i));
		Unknown_6F3810(sub.Peek());
	}
}

// 0x6F2820
ClientObjectClass::ClientObjectClass(ClientClass *client, int type, int id) :
	UnknownB02C90Class(this),
	MultiFixedPoolDecalSystemClass(3, (const uint32 *)Unknown_B93ACC),
	Client(client),
	Unknown8C(0),
	GameID(id),
	Type(type),
	PositionalState(0),
	Radius(1.0f),
	RadiusAdjust(0),
	Scale(1.0f),
	BaseAsset(-1),
	RenderObject(0),
	IsHidden(false),
	UnknownB8(0),
	Sphere(Vector3(0.0f, 0.0f, 0.0f), 0.0f),
	WarpState(0),
	UnknownFC(false),
	Unknown100(-1),
	Unknown118(0),
	Unknown11C(0),
	Unknown120(0),
	Unknown124(0),
	Unknown128(false),
	Unknown144(0),
	Unknown148(-1),
	Unknown14C(0),
	Unknown150(0),
	Unknown154(0),
	Unknown170(false),
	MaskTimer(0),
	MaskedColor(0.0f, 0.0f, 0.0f),
	Unknown184(true)
{
	AuxData = (char *)Unknown_Create_Aux_Root(type, id);
	PositionalState = new UnknownB006B8Class;
	Node.Set(this);
	UnknownB4 = Unknown_731FA0(this);
	Unknown134.Set(0, 0, Unknown_6F4590());
	int i;
	for (i = 0; i < 5; i++) {
		Unknown104[i] = 1;
	}

	for (i = 0; i < 6; i++) {
		Unknown158[i] = NULL;
	}
}

// 0x6F2FE0
ClientObjectClass::~ClientObjectClass()
{
	ClientObjectDataClass::Remove_All(this);
	if (Unknown118) {
		Unknown118->Stop(true);
		Unknown118->Remove_From_Scene();
		Unknown118->Release_Ref();
		Unknown118 = NULL;
	}
	if (Unknown11C) {
		Unknown11C->Stop(true);
		Unknown11C->Remove_From_Scene();
		Unknown11C->Release_Ref();
		Unknown11C = NULL;
	}
	if (Unknown120) {
		Unknown120->Stop(true);
		Unknown120->Remove_From_Scene();
		Unknown120->Release_Ref();
		Unknown120 = NULL;
	}
	if (Unknown124) {
		Unknown124->Stop(true);
		Unknown124->Remove_From_Scene();
		Unknown124->Release_Ref();
		Unknown124 = NULL;
	}
	if (Unknown8C) {
		delete Unknown8C;
		Unknown8C = NULL;
	}
	if (UnknownB4) {
		UnknownB4->Unknown_732690();
		UnknownB4 = NULL;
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
		delete (UnknownRootClass *)AuxData;
		AuxData = NULL;
	}
	GameID = (unsigned)-1;
	for (int i = 0; i < 6; i++) {
		Unknown158[i] = NULL;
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
		if (Unknown118) {
			Unknown118->Attach_To_Object(NULL, -1);
		}
		if (Unknown11C) {
			Unknown11C->Attach_To_Object(NULL, -1);
		}
		if (Unknown120) {
			Unknown120->Attach_To_Object(NULL, -1);
		}
		if (Unknown124) {
			Unknown124->Attach_To_Object(NULL, -1);
		}
	}
	RenderObject = model;
	BaseAsset = base_asset;
	Scale = scale;
	if (UnknownB4) {
		UnknownB4->Init(base_asset, Create_Peek(RenderObject));
	}
	if (RenderObject) {
		RenderObject->Add_Ref();
		if (scene) {
			RenderObject->Add(scene);
		}
		RenderObject->Set_Render_Hook(new UnknownB007A4Class);
		Update_Radius();
		if (Unknown118) {
			Unknown118->Attach_To_Object(RenderObject, -1);
		}
		if (Unknown11C) {
			Unknown11C->Attach_To_Object(RenderObject, -1);
		}
		if (Unknown120) {
			Unknown120->Attach_To_Object(RenderObject, -1);
		}
		if (Unknown124) {
			Unknown124->Attach_To_Object(RenderObject, -1);
		}
	} else {
		Set_Radius(0);
	}
	if (scene) {
		scene->Release_Ref();
	}
	Unknown_6FCB70();
}

// 0x6F39F0
void ClientObjectClass::Update_Radius()
{
	if (RenderObject) {
		static INIClass ini;
		if (!ini.Is_Loaded()) {
			ini.Load("cbasset.ini");
		}
		char section[64];
		_snprintf(section, sizeof(section), "BASE-%d", BaseAsset);
		float radius = ini.Get_Float(section, "Radius");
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
}
















// 0x6F3BF0
void ClientObjectClass::Unknown_6F3BF0(bool hidden)
{
	G_ASSERT(RenderObject != 0);
	if (RenderObject) {
		RenderObject->Set_Hidden(hidden);
	}
}
#pragma auto_inline(off)
// 0x6F3ED0
float ClientObjectClass::Unknown_6F3ED0()
{
	Vector3 v = PositionalState->Unknown_14(Client->CurrentTime);
	float x = v.Z * -500.0f;
	float k;
	if (Unknown_6F5A40()) {
		k = Unknown_B93AE8;
	} else {
		if (Unknown_6F4290() < 0.174532935f) {
			return(0.0f);
		}
		k = Unknown_B93AEC;
	}
	return(WWMath::Clamp(k * x, -0.628318548f, 0.628318548f));
}
#pragma auto_inline(on)
// 0x6F4550 (unreferenced in the client)
int ClientObjectClass::Unknown_6F4550() { return(0); }
// 0x6F4570 (unreferenced in the client)
int ClientObjectClass::Unknown_6F4570() { return(-1); }
// 0x6F4590
float ClientObjectClass::Unknown_6F4590()
{
	if (Unknown_6F5A40()) {
		return(Unknown_6F45E0() * Unknown_B93AD8);
	}
	return(Unknown_6F45E0() * Unknown_B93ADC);
}

// 0x6F45E0
float ClientObjectClass::Unknown_6F45E0()
{
	if (Unknown_6F5A40()) {
		return(Unknown_B93AE0);
	}
	return(Unknown_B93AE4);
}
static inline bool Clamp_In_Place(float &value, float min, float max)
{
	if (value < min) {
		value = min; return(true);
	} else if (value > max) {
		value = max; return(true);
	} return(false);
}

#include "_mono.h"
#include "ww3d.h"
#include "sclient.h"


#include "camera_manager.h"




// 0x6F3C60 (out of address order: here the includes above it move no assert line)
void ClientObjectClass::Unknown_20()
{
	EmoteDataClass *emote = Get_Emote_Data(this, false);
	if (emote) {
		if (GameID == Client->AvatarID && emote->Has_Pending_Emote()) {
			if (((SpaceClientClass *)Client->As_Space_Client())->CameraManager->Unknown_79B670()) {
				((SpaceClientClass *)Client->As_Space_Client())->CameraManager->Unknown_79B2B0(0x14);
				emote->Enable();
			}
		}
		emote->Unknown_7E6860();
	}
	if (UnknownB4) {
		UnknownB4->Unknown_1C();
	}
	Matrix3D tm = Unknown_28(true);
	if (Client->AvatarID == GameID) {
		Mono.Set_Cursor(0, 1);
		Vector3 pos = tm.Get_Translation(); Mono.Printf("Player Pos(%6.1f,%6.1f,%3.1f) ", pos.X, pos.Y, pos.Z);
	}
	switch (Type) {
		case 8: Unknown_6FC9A0(); break;
		case 41: return;
	}

	if (RenderObject) {
		if (!tm.Is_Orthogonal()) {
			tm.Re_Orthogonalize();
		}
		RenderObject->Set_Transform(tm);
		Unknown_6FD2C0();
	}
	if (Type == 0 || Type == 1) {
		Unknown_6FBEF0();
	}
	if (Type == 38) {
		Unknown_6FF1D0();
	}
	if (MaskTimer > 0.0f) {
		MaskTimer -= (float)WW3D::Get_Frame_Time() * 0.001f;
		if (MaskTimer < 0.0f) {
			MaskTimer = 0.0f;
		}
	}
}
template<class C> inline C *Find_Aux(C *, ClientObjectClass *object, const char *field) { AuxDataName name(field); return(Unknown_Find_Field<C>((DeltaContainer *)object->AuxData, name)); }  // NAME 3 agree qwen+sonnet; was Unknown_Find_Aux: neutral (D10); the field under the aux data, the name built first and the aux data read after it (0x6F4610, 0x6FDBD0: one AuxDataName slot, auxdata.h's find out of line)
static inline bool Clamp_Changed(float &value, float min, float max)
{
	if (value < min) {
		value = min;
		return(true);
	}
	if (value > max) {
		value = max;
		return(true);
	}
	return(false);
}
// NOT EXACT: register (eax / edx swapped for the vtable loads from the thrust sound on to the first Get_Type triple; the second triple matches, so the Z clamp's temp count is the suspect) and the client's 'test al, al' after 'or al, cl'; the find is out of line as the client's since Find_Aux (IB1); 'Type == 1' at done (cmp byte, not the switch 0x6F5A40) and 'x | y' (or al, cl) are the client's (B12)
// 0x6F4610
Matrix3D ClientObjectClass::Unknown_28(bool thrust)
{
	Matrix3D tm = PositionalState->Unknown_08(Client->CurrentTime);
	if (thrust) {
		Unknown_6F3FA0(tm);
		float turn = Unknown144;
		if (Unknown170) {
			bool on = false;

			DeltaTemplateClass<int> *t = Find_Aux((DeltaTemplateClass<int> *)NULL, this, "EngineThrustState");
			if (t && t->Is_Valid()) {
				bool full = (t->Value == 2);
				on = (t->Value == 1 || Unknown_6FC970());
				if (full) {
					if (Unknown124 && !Unknown124->Is_In_Scene()) {
						Unknown124->Add_To_Scene(true);
					}
					Unknown158[0]->Set_Hidden(true);
					Unknown158[1]->Set_Hidden(true);
					Unknown158[2]->Set_Hidden(true);
					Unknown158[3]->Set_Hidden(true);
					Unknown158[4]->Set_Hidden(false);
					Unknown158[5]->Set_Hidden(false);
					goto done;
				}
			}
			if (turn < -0.15707964f) {
				if (Unknown124 && !Unknown124->Is_In_Scene() && !on) {
					Unknown124->Add_To_Scene(true);
				}
				Unknown158[0]->Set_Hidden(true);
				Unknown158[1]->Set_Hidden(false);
				Unknown158[2]->Set_Hidden(false);
				Unknown158[3]->Set_Hidden(true);
				Unknown158[4]->Set_Hidden(true);
				Unknown158[5]->Set_Hidden(true);
			} else if (turn > 0.15707964f) {
				if (Unknown124 && !Unknown124->Is_In_Scene() && !on) {
					Unknown124->Add_To_Scene(true);
				}
				Unknown158[0]->Set_Hidden(false);
				Unknown158[1]->Set_Hidden(true);
				Unknown158[2]->Set_Hidden(true);
				Unknown158[3]->Set_Hidden(false);
				Unknown158[4]->Set_Hidden(true);
				Unknown158[5]->Set_Hidden(true);
			} else {
				if (Unknown124 && Unknown124->Is_In_Scene()) {
					Unknown124->Stop(true);
					Unknown124->Remove_From_Scene();
				}
				Unknown158[0]->Set_Hidden(true);
				Unknown158[1]->Set_Hidden(true);
				Unknown158[2]->Set_Hidden(true);
				Unknown158[3]->Set_Hidden(true);
				Unknown158[4]->Set_Hidden(true);
				Unknown158[5]->Set_Hidden(true);
			}
		}
	}
done:
	if (Type == 1) {
		Vector3 pos = tm.Get_Translation();
		if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			if (Clamp_Changed(pos.Z, Client->ZBand.X, Client->ZBand.Y)) {
				tm.Set_Translation(pos);
			}
		}
		if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			bool x = Clamp_Changed(pos.X, Client->MinBounds.X, Client->MaxBounds.X);
			bool y = Clamp_Changed(pos.Y, Client->MinBounds.Y, Client->MaxBounds.Y);
			if (x | y) {
				tm.Set_Translation(pos);
			}
		}
	}
	return(tm);
}
// 0x6F3ED0 is out of line through auto_inline(off) at its definition, as the client; one Set_Target call per branch (the client pushes each argument and loads &Unknown134 per path), Current read through AccelClass::Get_Current (rate stored at once, the turn +0x140 first, 0x6F45E0 out of line in the inlined 0x6F4590 as the client) and Rotate_X through a Matrix3D reference (its x87 operand order)
// 0x6F3FA0 (slot +0x28's tilt: the turn +0x144 steered toward 0x6F3ED0's angle through +0x134, then the roll)
void ClientObjectClass::Unknown_6F3FA0(Matrix3D &tm)
{
	if (!Is_Ship()) {
		return;
	}
	if (Is_Organic()) {
		return;
	}
	double target = Unknown_6F3ED0();
	double current = Unknown144;
	double rate = Unknown134.Get_Current();
	double stop = (rate * rate) / (Unknown_6F4590() * 2.0f);
	double diff = fabs(target - current);
	double limit = Unknown_6F45E0();
	if (stop > limit) {
		limit = stop;
	}
	if (diff > limit) {
		if (target > current) {
			Unknown134.Set_Target(Unknown_6F45E0());
		} else if (target < current) {
			Unknown134.Set_Target(-Unknown_6F45E0());
		} else Unknown134.Set_Target(0.0f);
	} else {
		Unknown134.Set_Target(0.0f);
	}
	if (Unknown134.IsActive) {
		Unknown134.Update((float)WW3D::Get_Frame_Time());
	}
	Unknown144 = Unknown134.Get_Current() + Unknown144;
	Matrix3D &m = tm; m.Rotate_X(Unknown144);
}













































































































































// 0x6F4C20
Vector3 ClientObjectClass::Unknown_24()
{
	Vector3 pos = PositionalState->Unknown_0C(Client->CurrentTime);
	if (Type == 1) {
		if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			Clamp_In_Place(pos.Z, Client->ZBand.X, Client->ZBand.Y);
		}
		if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
			Clamp_In_Place(pos.X, Client->MinBounds.X, Client->MaxBounds.X);
			Clamp_In_Place(pos.Y, Client->MinBounds.Y, Client->MaxBounds.Y);
		}
	}











	G_ASSERT(pos.Is_Valid());
	return(pos);
}

// 0x6F4E70 (unreferenced in the client: Unknown_24 clamps on its own) the height into the client's bounds unless the state is 12, 13 or 14
bool ClientObjectClass::Unknown_6F4E70(Vector3 &pos)
{
	if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
		return(Clamp_In_Place(pos.Z, Client->ZBand.X, Client->ZBand.Y));
	}
	return(false);
}

// 0x6F4F30 (unreferenced in the client) X and Y into the client's bounds unless the state is 12, 13 or 14
bool ClientObjectClass::Unknown_6F4F30(Vector3 &pos)
{
	if (PositionalState->Get_Type() != 12 && PositionalState->Get_Type() != 13 && PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
		bool clamped = Clamp_In_Place(pos.X, Client->MinBounds.X, Client->MaxBounds.X);
		clamped |= Clamp_In_Place(pos.Y, Client->MinBounds.Y, Client->MaxBounds.Y);
		return(clamped);
	}
	return(false);
}

// 0x6F5050 (defined where the client has it, as 0x6F5120 before 0x6F5140: 0x6F51D0 then its atexit stub 0x6F5830 end the run)
Vector3 ClientObjectClass::Unknown_2C()	// NAME 1 neutral: virtual slot +0x2C, the state's Unknown_10 at the current time (a position?), use not shown
{
	return(PositionalState->Unknown_10(Client->CurrentTime));
}

// 0x6F5090 the +0x8C object, made on first use (0x73FDB0 asks for it)
Unknown8CClass *ClientObjectClass::Unknown_6F5090()
{
	if (!Unknown8C) {
		Unknown8C = new Unknown8CClass;
	}
	return(Unknown8C);
}

#include "vector2.h"
#include <math.h>
// 0x6F4290 (0x6F3ED0 calls it): the turn left toward the heading of the state's matrix, 0 within 0.001
float ClientObjectClass::Unknown_6F4290()
{
	if (Unknown_6F5A40()) return(0.0f);
	int id = Client->CurrentTime;
	Vector3 facing = PositionalState->Unknown_18(id);
	float heading = facing.Z;
	if (facing.Z < 0.0f) heading = facing.Z + 6.28318548f;
	Vector3 rotation = PositionalState->Unknown_14(id);
	float turn = rotation.Z;
	if (rotation.Z == 0.0f) return(0.0f);
	Vector3 axis = PositionalState->Unknown_08(id).Get_X_Vector();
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


template<class C> inline C *Unknown_Find_Valid(DeltaContainer *root, const AuxDataName &name) { C *t = Unknown_Find_Field<C>(root, name); if (t && t->Is_Valid()) return(t); return(NULL); }	// NAME 1 neutral [t 1]: neutral (D10)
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
static RenderObjClass *Unknown_6F51D0(int base_asset, ClientClass *client, float scale, float *hsv);

// 0x6F5120
void ClientObjectClass::Unknown_1C()	// NAME 1 neutral: virtual slot +0x1C, forwards to the aux data's slot +0x20, use not shown
{
	if (AuxData) {
		((DeltaItem *)AuxData)->Unknown_20();
	}
}

// 0x6F5140
RenderObjClass *ClientObjectClass::Unknown_6F5140(int base_asset, ClientClass *client, float scale, float *hsv)
{
	SpaceClientClass *sclient = client ? (SpaceClientClass *)client->As_Space_Client() : NULL;
	WW3DAssetManager::Get_Instance()->Set_Activate_Fog_On_Load(true);
	if (sclient && sclient->Unknown1320) {
		WW3D::Enable_Overbright_Modify_On_Load(true);
	}
	RenderObjClass *robj = Unknown_6F51D0(base_asset, client, scale, hsv);
	WW3D::Enable_Overbright_Modify_On_Load(false);
	WW3DAssetManager::Get_Instance()->Set_Activate_Fog_On_Load(true);
	return(robj);
}
static inline INIClass &Unknown_Basset_INI() { static INIClass ini; if (!ini.Is_Loaded()) { ini.Load("basset.ini"); } return(ini); }	// (the function's guarded static, as 0x6F51D0 reaches it)  // NAME 1 [Unknown_Basset_INI]: what it holds
// 0x6F51D0
static RenderObjClass *Unknown_6F51D0(int base_asset, ClientClass *client, float scale, float *hsv)
{
	INIClass &ini = Unknown_Basset_INI();
	
	
	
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
		RenderStateListClass *list = (RenderStateListClass *)client->RSLRegistry->Unknown_764030(rslid);	RsTrackClass *track = new RsTrackClass(list, scale, hsv);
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
		RenderObjClass *robj = AssetManager->Unknown_78(name, scale, hsv);
		if (robj) {
			return(robj);
		}
		AssetManager->Load_3D_Assets(file);
		robj = AssetManager->Unknown_78(name, scale, hsv);
		if (robj) {
			return(robj);
		}
		Message_Error("Base Asset", "", __FILE__, __LINE__, "Could not create render object %s from file %s", name, file);
		return(AssetManager->Create_Render_Obj("missing"));





	}
	if (ini.Is_Present(section, "Width")) {
		SegmentedLineCreatorClass segline(true);
		segline.Load_From_INI(&ini, section, scale, hsv);
		RenderObjClass *line = segline.Line.Peek();
		FAIL_IF(!segline) return(NULL);
		line->Add_Ref();
		return(line);
	}
	return(NULL);
}















































// 0x6F5850
bool ClientObjectClass::Unknown_6F5850()
{
	if (Type >= 0 && (Type <= 1 || Type == 25)) {
		return(true);
	}
	return(false);
}
bool ClientObjectClass::Unknown_6F5880() { if (Type >= 0 && (Type <= 1 || Type == 25)) return(true); return(false); }	// 0x6F5880 (0x6F5850's twin; 0x6FCB70 calls it out of line)
// 0x6F5980
bool ClientObjectClass::Is_Targetable()
{
	switch (Type) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 11:
		case 12:
		case 24:
		case 25:
		case 34:
		case 35:
		case 38:
			return(true);
		case 37:
			if (AuxData) {
				return(((DeltaDecorationClass *)AuxData)->AppearsInRadar.Value);
			}
			break;
	}
	return(false);
}

// 0x6F5A10
bool ClientObjectClass::Is_Ship()
{
	if (Type >= 0 && Type <= 1) {
		return(true);
	}
	return(false);
}

// 0x6F5A40
bool ClientObjectClass::Unknown_6F5A40()
{
	switch (Type) {
		case 1:
			return(true);
	}
	return(false);
}

// 0x6F5A60
bool ClientObjectClass::Unknown_6F5A60() { if (Type == 3) return(true); return(false); }

// 0x6F5A80
bool ClientObjectClass::Is_Component()
{
	if (Type == 4 || Type == 35) {
		return(true);
	}
	return(false);
}

// 0x6F5AB0
bool ClientObjectClass::Unknown_6F5AB0() { if (Type == 5) return(true); return(false); }
// 0x6F5AD0
bool ClientObjectClass::Unknown_6F5AD0() { if (Type == 6) return(true); return(false); }
// 0x6F5AF0
bool ClientObjectClass::Unknown_6F5AF0() { if (Type == 7) return(true); return(false); }
// 0x6F5B10
bool ClientObjectClass::Unknown_6F5B10() { if (Type == 8) return(true); return(false); }
// 0x6F5B30
bool ClientObjectClass::Unknown_6F5B30() { if (Type == 9) return(true); return(false); }
// 0x6F5B50
bool ClientObjectClass::Unknown_6F5B50() { if (Type == 10) return(true); return(false); }
// 0x6F5B70
bool ClientObjectClass::Is_Stargate() { if (Type == 11) return(true); return(false); }
// 0x6F5B90
bool ClientObjectClass::Unknown_6F5B90() { if (Type == 12) return(true); return(false); }
// 0x6F5BB0
bool ClientObjectClass::Unknown_6F5BB0() { if (Type == 13) return(true); return(false); }
// 0x6F5BD0
bool ClientObjectClass::Unknown_6F5BD0() { if (Type == 14) return(true); return(false); }

// 0x6F5BF0
bool ClientObjectClass::Is_In_Space()
{
	if (Type >= 15 && Type <= 24) {
		return(true);
	}
	return(false);
}

// 0x6F5C20
bool ClientObjectClass::Unknown_6F5C20()
{
	if (Type >= 16 && Type <= 18) {
		return(true);
	}
	return(false);
}

// 0x6F5C50
bool ClientObjectClass::Unknown_6F5C50()
{
	if (Type >= 17 && Type <= 18) {
		return(true);
	}
	return(false);
}

// 0x6F5C80
bool ClientObjectClass::Unknown_6F5C80() { if (Type == 18) return(true); return(false); }

// 0x6F5CA0
bool ClientObjectClass::Unknown_6F5CA0()
{
	if (Type >= 19 && Type <= 23) {
		return(true);
	}
	return(false);
}

// 0x6F5CD0
bool ClientObjectClass::Unknown_6F5CD0()
{
	if (Type >= 20 && Type <= 23) {
		return(true);
	}
	return(false);
}

// 0x6F5D00
bool ClientObjectClass::Unknown_6F5D00()
{
	if (Type >= 21 && Type <= 23) {
		return(true);
	}
	return(false);
}

// 0x6F5D30
bool ClientObjectClass::Unknown_6F5D30() { if (Type == 22) return(true); return(false); }
// 0x6F5D50
bool ClientObjectClass::Unknown_6F5D50() { if (Type == 23) return(true); return(false); }
// 0x6F5D70
bool ClientObjectClass::Unknown_6F5D70() { if (Type == 24) return(true); return(false); }

// 0x6F5D90
bool ClientObjectClass::Unknown_6F5D90()
{
	switch (Type) {
		case 28:
			return(true);
		case 29:
			return(true);
	}
	return(false);
}

// 0x6F5DC0
bool ClientObjectClass::Unknown_6F5DC0() { if (Type == 28) return(true); return(false); }
// 0x6F5DE0
int ClientObjectClass::Unknown_6F5DE0() { return(Type == 37); }
// 0x6F5E00
int ClientObjectClass::Unknown_6F5E00() { return(Type == 39); }
// 0x6F5E20
int ClientObjectClass::Unknown_6F5E20() { return(Type == 38); }


// 0x6F5E40
bool ClientObjectClass::Is_Organic()
{
	AuxDataName name("IsOrganic");
	DeltaTemplateClass<bool> *t = Unknown_Find_Valid<DeltaTemplateClass<bool> >((DeltaContainer *)AuxData, name);
	if (t) return(t->Value);
	return(false);
}

// 0x6F5ED0
bool ClientObjectClass::Is_In_PVP()
{
	AuxDataName name("IsInPVP");
	DeltaTemplateClass<bool> *t = Unknown_Find_Field<DeltaTemplateClass<bool> >((DeltaContainer *)AuxData, name);
	if (t && t->Is_Valid()) return(t->Value);
	return(false);
}

// 0x6F58B0
bool ClientObjectClass::Unknown_6F58B0()
{
	if (Unknown_6F5850()) {
		return(!Is_Organic());
	}
	return(false);
}

// 0x6F5F60
bool ClientObjectClass::Unknown_6F5F60()
{
	AuxDataName name("IsInPVP");
	DeltaTemplateClass<bool> *t = Unknown_Find_Field<DeltaTemplateClass<bool> >((DeltaContainer *)AuxData, name);
	// the valid test as one ternary inside the compare: the client's ja over the NULL store and the duplicated setne tail
	return((t && t->Is_Changed() ? t : NULL) != NULL);
}


#include "..\audio\soundlib.h"		// the warp state 0x6FBEF0, the engine sounds 0x6FDBD0
#include "..\..\wwaudio\Sound3D.h"
// eff_o.cpp's effects, their factory (cdecl) and the unary end the warp state fills: eff_o.h, included first
// GENERATED by tools/re/auxroots.py from here to its end line, do not edit: the aux-data roots' constructors and the CREATE factory (0x6F6000-0x6FBEF0)
// the CREATE factory (0x6F6000)
UnknownRootClass *ClientObjectClass::Unknown_Create_Aux_Root(int type, int unknown)
{
	switch (type) {
		case 0:
		case 1:
			return new DeltaShipClass(unknown);
		case 25:
			return new DeltaHulkClass(unknown);
		case 3:
			return new DeltaPlanetClass(unknown);
		case 12:
			return new DeltaStarbaseClass(unknown);
		case 8:
			return new DeltaLightClass(unknown);
		case 34:
		case 37:
		case 41:
			return new DeltaDecorationClass(unknown);
		case 11:
			return new DeltaStargateClass(unknown);
		case 39:
			return new DeltaManufacturingLabClass(unknown);
		case 38:
			return new DeltaHarvestableClass(unknown);
		case 4:
			return new DeltaComponentClass(unknown);
	}
	return 0;
}

// Ship's narrow Add (0x6F8C70)
void DeltaShipClass::Add(int narrow, DeltaItem *child)  // NAME 2 builder [narrow 2, child 2]
{
	DeltaContainer::Add(child); child->DeltaItem::As_Delta();	// the dead read spends inline budget as the client's (D272): Ship inlines four narrow Adds (Name-Rank), calls the rest
	if (narrow == 1) {
		child->EncoderMask = 0xCF;
	}
}

#include "aux_item.h"	// Ship.Inventory.Cargo.N (0x6FA150): the item family's constructor

#include "aux_manu.h"	// ManufacturingLab.PrimaryCategories.N (0x6FB1E0): the manufacturing family's

// ManufacturingLab.KnownFormula.N (0x6FB760)
inline
KnownFormulaData::KnownFormulaData(const char *name) :
	DeltaContainer(name),
	ItemName("ItemName", ""),
	ItemID("ItemID", -1),
	TechLevel("TechLevel")
{
	Add(&ItemName);
	Add(&ItemID);
	Add(&TechLevel);
}

#include "aux_buff.h"	// Ship.BuffArray.N.Elements.N (0x707430): the buff family's constructor
// (end of the region tools/re/auxroots.py generates)















































































































































































template<class C> static inline C *Unknown_Find_Inner(DeltaContainer *root, const AuxDataName &name) {	// NAME 1: neutral (D10)
	DeltaContainer *r = root; C *t = Unknown_Find_Field<C>(r, name); if (!t) return(NULL); return(t);
}
static inline bool Unknown_Read_Changed_2L(ClientObjectClass *o, const AuxDataName &name, int &out) {	// NAME 1: neutral (D10)
	DeltaContainer *r = (DeltaContainer *)o->AuxData; DeltaTemplateClass<int> *t = Unknown_Find_Inner<DeltaTemplateClass<int> >(r, name); o->Get_Game_ID(); if (!t || t->ChangeState <= DELTA_APPLIED) return(false); out = t->Value; return(true);	// direct ChangeState test: the member form loses 0x6FBEF0 (inline budget)	// dead Get_Game_ID() spends inline budget (D272)	// NAME 2 builder [r 1, t 1]
}
static inline bool Unknown_Check_Global_2L(ClientObjectClass *o, const AuxDataName &name) {	// NAME 1: neutral (D10)
	DeltaContainer *r = (DeltaContainer *)o->AuxData; DeltaTemplateClass<int> *t = Unknown_Find_Inner<DeltaTemplateClass<int> >(r, name); o->Get_Game_ID(); if (!t || t->ChangeState <= DELTA_APPLIED) return(false); if (o->Unknown128) return(false); o->WarpState = t->Value; return(true);	// direct ChangeState test: the member form loses 0x6FBEF0 (inline budget)	// NAME 2 builder [r 1, t 1]
}
template<class C> static inline C *Unknown_Find_Valid_2L(ClientObjectClass *o, const AuxDataName &name) {	// NAME 1: neutral (D10)
	DeltaContainer *r = (DeltaContainer *)o->AuxData; C *t = Unknown_Find_Inner<C>(r, name); o->Get_Game_ID(); if (!t || !t->ChangeState) return(NULL); return(t);	// direct ChangeState test: the member form loses 0x6FBEF0 (inline budget)	// NAME 2 builder [r 1, t 1]
}













// 0x6FBEF0 (the warp state: PrivateWarpState's messages, then GlobalWarpState's sounds, effects and camera modes)
void ClientObjectClass::Unknown_6FBEF0()
{
	bool player = (Unknown_6F5A40() && GameID == Client->AvatarID);
	{
		AuxDataName name("PrivateWarpState");
		if (Unknown_Read_Changed_2L(this, name, WarpState)) {


			switch (WarpState) {
				case 5:
					((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0x11, "Engine unavailable. Please wait.", 0);
					SoundLibrary::Play_2D_Sound("On_Fail", 2);
					break;
				case 6:
					if (Type == 1) {
						SoundLibrary::Play_2D_Sound("On_Fail", 2);
						((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0x11, "Warp failed - local gravity interference.", 0);
					}
					break;
				case 7:
					((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0x11, "Warp target lost.", 0);
					break;
				case 8:
					((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0, "Warp target reached.", 0);
					break;
				case 9:
					((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0x11, "Warp followers disrupted.", 0);
					break;
				case 11:
					((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(0x11, "Warp interrupted - out of energy.", 0);
					break;
			}
		}
	}
	{ AuxDataName name("GlobalWarpState"); if (!Unknown_Check_Global_2L(this, name)) return; }








	DeltaStatsContainer *stats;	// NAME 2 builder
	{ AuxDataName stats_name("CurrentStats"); stats = Unknown_Find_Valid_2L<DeltaStatsContainer>(this, stats_name); }	// NAME 2 builder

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
			AuxDataName trail_name("EngineTrailType");
			DeltaTemplateClass<int> *trail = Unknown_Find_Valid_2L<DeltaTemplateClass<int> >(this, trail_name);
			int trail_id = 22; if (trail) trail_id = trail->Value + 22;
			_snprintf(loop, sizeof(loop), "engine_loop_%d", trail_id);
			_snprintf(sound, sizeof(sound), "warp_start_%d", level);
			if (player) {
				SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (Unknown118) {
				Unknown118->Stop(true);
				Unknown118->Remove_From_Scene();
				Unknown118->Release_Ref();
			}
			if (Unknown11C) {
				Unknown11C->Stop(true);
				Unknown11C->Remove_From_Scene();
				Unknown11C->Release_Ref();
			}
			if (player) { static const float v25 = 2.5f; Unknown118 = SoundLibrary::Play_3D_Sound(loop, Unknown_28(true), 0, v25); } else { Unknown118 = SoundLibrary::Play_3D_Sound(loop, Unknown_28(true), 0, 1.0f); }	// two calls, as the client pushes 2.5f and 1.0f separately (F8)
			Unknown11C = SoundLibrary::Play_3D_Sound("Warp_Secondary", Unknown_28(true), 0, 1.0f);
			if (Unknown118) {
				Unknown118->Attach_To_Object(RenderObject, -1);
			}
			if (Unknown11C) {
				Unknown11C->Attach_To_Object(RenderObject, -1);
			}
			if (player) {
				((SpaceClientClass *)Client)->CameraManager->Unknown_79B2B0(2);
			}
			if (Unknown_6F5A40() && Unknown184) {
				Play_State_Animation(RenderObject, 1, 0);
				Unknown184 = false;
			}
			Unknown14C = Client->Next_Local_ID();
			effect = Unknown_6E9490(0x1BB, Unknown14C, -1, Client->CurrentTime, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);
			if (!effect) {
				return;
			}
			UnaryEffectClass *target = effect->As_Unary_Effect();
			if (target) {
				target->Set_Source_Object_ID(GameID);
			} else {
				G_ASSERT(0);
			}
			MainViewClass *view = ((SpaceClientClass *)Client->As_Space_Client())->MainView;
			Client->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
			break;
		}






		case 2: {
			_snprintf(sound, sizeof(sound), "warp_enter_%d", level);
			if (player) {
				((SpaceClientClass *)Client)->CameraManager->Unknown_79B2B0(3);
				SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (Unknown118) {
				Unknown118->Add_To_Scene(true);
			}
			if (Unknown11C) {
				Unknown11C->Add_To_Scene(true);
			}
			if (!Unknown14C) {
				return;
			}
			EffectClass *old = Client->Get_Effect(Unknown14C);
			if (old) {
				old->Unknown_6E6E30();
			}
			Unknown14C = Client->Next_Local_ID();
			effect = Unknown_6E9490(0x2C6, Unknown14C, -1, Client->CurrentTime, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, 0);
			if (!effect) {
				return;
			}
			UnaryEffectClass *target = effect->As_Unary_Effect();
			if (target) {
				target->Set_Source_Object_ID(GameID);
			} else {
				G_ASSERT(0);
			}
			MainViewClass *view = ((SpaceClientClass *)Client->As_Space_Client())->MainView;
			Client->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
			break;
		}
		case 3: case 7: case 8: case 9: case 11:	// (the lines after l.1620 are short: 0x6FC880 follows)
			_snprintf(sound, sizeof(sound), "warp_exit_%d", level);
			if (player) {
				((SpaceClientClass *)Client)->CameraManager->Unknown_79B2B0(4); SoundLibrary::Play_2D_Sound(sound, 2);
			} else {
				SoundLibrary::Play_3D_Sound(sound, Unknown_28(true), 2, 1.0f);
			}
			if (Unknown_6F5A40() && Unknown184 != true) {
				Play_State_Animation(RenderObject, 2, 0); Unknown184 = true;
			}
			Stop_Warp_Effects(); break;
	}
}

// 0x6FC880
void ClientObjectClass::Stop_Warp_Effects()
{
	if (Unknown118) {
		Unknown118->Stop(true);
		Unknown118->Remove_From_Scene();
	}
	if (Unknown11C) {
		Unknown11C->Stop(true);
		Unknown11C->Remove_From_Scene();
	}
	if (Unknown14C) {
		EffectClass *effect = Client->Get_Effect(Unknown14C);
		if (effect) {
			effect->Unknown_6E6E30();
		}
		Unknown14C = 0;
	}
	if (Unknown_6F5A40() && Unknown184 != true) {
		Play_State_Animation(RenderObject, 2, 0);
		Unknown184 = true;
	}
}
// 0x6FC950
void ClientObjectClass::Unknown_6FC950(bool value)
{
	Unknown128 = value;
}

// 0x6FC970
bool ClientObjectClass::Unknown_6FC970()
{
	if (Type == 0 || Type == 1) {
		return(WarpState == 2);
	}
	return(false);
}
#include "light.h"	// LightClass (0x6FC9A0)
// (0x6FC9A0 goes through LightClass's setters, the far range through Set_Far_Attenuation_Range's doubles: exact, as the char * Get_Float / Set_Floats pair was; Set_Floats on (char *)light + 0xC8, or typed aux reads into the char * model, lose it)
//
// 0x6FC9A0
void ClientObjectClass::Unknown_6FC9A0()
{
	DeltaLightClass *aux = (DeltaLightClass *)AuxData;	// NAME 2 builder: a light's aux root (CREATE type 8)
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
void ClientObjectClass::Unknown_6FCB20(bool visible)
{

	if (visible != !IsHidden) {
		IsHidden = !visible;
		if (UnknownB4) {
			UnknownB4->Unknown_18(visible);
		}
	}
}

// delta_array.h's item accessor (its G_ASSERT on that header's line 93, inline in the damage decals 0x6FD310), written
// here with the client's file string for the assert, 0xB80078 (the header's own Get_Value names the path this tree includes it by)
template<class T> static inline DeltaTemplateClass<T> *Unknown_Get_Item(DeltaArrayClass<T> *array, unsigned index) { std::vector<DeltaItem *> &Items = array->Children; if (!(index < Items.size())) G_Assert_Report("index < Items.size()", "..\\shared/auxdata/delta_array.h", 93); return((DeltaTemplateClass<T> *)Items[index]); }	// NAME 2 builder [array 2, index 2, Items 2]: what it does; the client's name is unknown (D198)
// the decal pools of co.cpp's decal system (the constructor's MultiFixedPoolDecalSystemClass(3, ...))
#define NUM_DAMAGE_POOLS 3	// NAME 2 builder: the FAIL_IF's name
#include "proj_decal_manager.h"




#include "shiputils.h"	// Apply_Ship_Colorization, Update_Damage_Particles, Update_Blood_Particles
// a field that is set (+0x70 not 0), else NULL (auxdata.h's find; the bool copy 0x705450 is out of line in 0x6FCB70)


inline void ClientObjectClass::Unknown_Damage_Reset() { if ((Unknown_6F58B0() || Unknown_6F5880()) && RenderObject) { int levels[4]; levels[3] = levels[2] = levels[1] = levels[0] = 1; Set_Engine_Glow(RenderObject, 0); Unknown150 = Update_Damage_Particles(RenderObject, levels, 1, Client, GameID, Unknown150); UnknownFC = false; for (int j = 0; j < 4; j++) Unknown104[j] = 1; Unknown104[4] = 1; } }
// Seven dead Colorization.size() and two dead Get_Game_ID() reads at the top spend the inline budget (D272): the client inlines 0x6F5140 and operator= at three sites, only the temporary's destructor at the fourth, nothing at the last two
// 0x6FCB70 (Set_Model and SUBPARTS 0x6FEF70 call it last): the damage state reset, the sphere, the colorization,
// then for an organic type 0 or 1 that isn't IsOrganic the six bone models (+0x158) from base assets 0x618 / 0x617 / 0x73F, hidden
void ClientObjectClass::Unknown_6FCB70()
{
	Colorization.size(); Colorization.size(); Colorization.size(); Colorization.size(); Colorization.size(); Colorization.size(); Colorization.size(); Get_Game_ID(); Get_Game_ID(); Unknown_Damage_Reset();
	Unknown_6FED30();
	if (!Colorization.empty() && RenderObject) Apply_Ship_Colorization(RenderObject, Colorization);
	SpaceClientClass *sclient = (SpaceClientClass *)Client->As_Space_Client(); if (sclient && sclient->Get_Avatar_ID() == GameID) sclient->Unknown_74D950();	// NAME 2 builder: the client as its SpaceClientClass
	if (Is_Ship()) {


		if (!Is_Organic()) {
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[0] = Create_Get(Unknown_6F5140(0x618, Get_Client(), 1.0f, hsv)); }
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[2] = Create_Get(Unknown_6F5140(0x618, Get_Client(), 1.0f, hsv)); }
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[1] = Create_Get(Unknown_6F5140(0x617, Get_Client(), 1.0f, hsv)); }
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[3] = Create_Get(Unknown_6F5140(0x617, Get_Client(), 1.0f, hsv)); }
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[4] = Create_Get(Unknown_6F5140(0x73F, Get_Client(), 1.0f, hsv)); }
			{ float hsv[3] = { 0.0f, 0.0f, 0.0f }; Unknown158[5] = Create_Get(Unknown_6F5140(0x73F, Get_Client(), 1.0f, hsv)); }
			Unknown170 = true;
			for (int i = 0; i < 6; i++) {
				if (Unknown158[i]) {
					Unknown158[i]->Set_Hidden(true);
				} else {
					G_ASSERT(0); Unknown170 = false;
				}
			}
			if (Unknown170) Unknown_6F3810(RenderObject);
		}
	}
}


// 0x6FD2C0
void ClientObjectClass::Unknown_6FD2C0()
{
	FAIL_IF(!RenderObject) {return;}
	Unknown_6FD310();
	Unknown_6FDBD0();
	Unknown_6FE1E0();
}
template<class C> static inline C *Unknown_Find_Changed(DeltaContainer *root, const AuxDataName &name) { C *t = Unknown_Find_Inner<C>(root, name); if (t) { if (t->Is_Changed()) { return(t); } } return(NULL); }	// NAME 1 neutral [t 1]: neutral (D10): a field under root that changed (+0x70 > 1), else NULL (as auxdata.h's Unknown_Find_Set_Field over the NULL-tail Unknown_Find_Inner: 0x6FD310's damage pools, the client's Cast-success test below each pool's loop)
// 0x6FD310 (the damage decals: the DamageSpot / DamageLine / DamageBlotch items that changed, one decal pool each; the generator first: the client tests ProjDecalAssetID with jl to Clear_Decal_Slot; the array Cast 0x709A40 out of line at Spot / Line, inline at Blotch: the two dead finds after the Line pool)
void ClientObjectClass::Unknown_6FD310()
{
	if (!Unknown_6F5850()) {
		return;
	}
	ProjDecalManagerClass *proj_decal_manager = ((SpaceClientClass *)Client)->ProjDecalManager;




	FAIL_IF(!proj_decal_manager) {return;}
	bool spot_changed[15];
	bool line_changed[10];
	bool blotch_changed[5];
	DeltaArrayClass<ProjectedDecalClass> *arrays[NUM_DAMAGE_POOLS];
	{
		AuxDataName name("DamageSpot");
		DeltaArrayClass<ProjectedDecalClass> *t = Unknown_Find_Changed<DeltaArrayClass<ProjectedDecalClass> >((DeltaContainer *)AuxData, name);

		arrays[0] = t;
		if (t) {
			for (int i = 0; i < 15; i++) spot_changed[i] = t->Children[i]->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(spot_changed, 0, sizeof(spot_changed));
		}
	}
	{
		AuxDataName name("DamageLine");
		DeltaArrayClass<ProjectedDecalClass> *t = Unknown_Find_Changed<DeltaArrayClass<ProjectedDecalClass> >((DeltaContainer *)AuxData, name);
		arrays[1] = t;
		if (t) {
			for (int i = 0; i < 10; i++) line_changed[i] = t->Children[i]->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(line_changed, 0, sizeof(line_changed));
		}
		Unknown_Find_Field<DeltaArrayClass<ProjectedDecalClass> >(NULL, name); Unknown_Find_Field<DeltaArrayClass<ProjectedDecalClass> >(NULL, name);	// two dead finds (root NULL: no code, D272) spend the inline budget: the Cast 0x709A40 out of line at Spot and Line as the client's
	}
	{
		AuxDataName name("DamageBlotch");
		DeltaArrayClass<ProjectedDecalClass> *t = Unknown_Find_Changed<DeltaArrayClass<ProjectedDecalClass> >((DeltaContainer *)AuxData, name);

		arrays[2] = t;
		if (t) {
			for (int i = 0; i < 5; i++) blotch_changed[i] = t->Children[i]->Is_Changed();	// NAME 2 builder [i 1]
		} else {
			memset(blotch_changed, 0, sizeof(blotch_changed));
		}
	}
	if (arrays[0] || arrays[1] || arrays[2]) {
		bool *changed[NUM_DAMAGE_POOLS] = { spot_changed, line_changed, blotch_changed };
		int num_pools = PoolCount;







		FAIL_IF(num_pools != NUM_DAMAGE_POOLS) {
			if (num_pools >= NUM_DAMAGE_POOLS) num_pools = NUM_DAMAGE_POOLS;
		}
		for (int pool = 0; pool < num_pools; pool++) {
			DeltaArrayClass<ProjectedDecalClass> *array = arrays[pool];
			bool *pool_changed = changed[pool];
			if (array) {
				int size = Pools[pool].Size;
				for (int slot = 0; slot < size; slot++) {
					if (pool_changed[slot]) {
						const ProjectedDecalClass &decal = Unknown_Get_Item(array, slot)->Value;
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
void ClientObjectClass::Unknown_6FD7A0(RenderObjClass *robj)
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
		Unknown_6FD7A0(sub.Peek());
	}
}










static inline DeltaTemplateClass<int> *Unknown_Find_Engine_Changed(ClientObjectClass *o, const char *f) { AuxDataName n(f); DeltaTemplateClass<int> *t = Unknown_Find_Field<DeltaTemplateClass<int> >((DeltaContainer *)o->AuxData, n); if (t && t->Is_Changed()) return(t); return(NULL); }	// NAME 1 neutral [o 1, f 1, n 1, t 1]: neutral (D10)
static inline DeltaTemplateClass<int> *Unknown_Find_Engine_Changed_2L(ClientObjectClass *o, const char *f) { return(Unknown_Find_Engine_Changed(o, f)); }	// NAME 1: neutral (D10)
static inline DeltaTemplateClass<int> *Unknown_Find_Engine_Valid(ClientObjectClass *o, const char *f) { AuxDataName n(f); DeltaTemplateClass<int> *t = Unknown_Find_Field<DeltaTemplateClass<int> >((DeltaContainer *)o->AuxData, n); if (t && t->Is_Valid()) return(t); return(NULL); }	// NAME 1 neutral [o 1, f 1, n 1, t 1]: neutral (D10)


// 0x6FDBD0 (the engine sounds: the engine and thrust loops when EngineTrailType changed, then EngineThrustState)
void ClientObjectClass::Unknown_6FDBD0()
{
	// (a dead NULL-root DeltaTemplateClass<int> find stood here, D272: free since run 2026-11-30; the line stays, since dropping it shifts co.cpp's later lines and loses 11 pairs)
	if (!Unknown_6F58B0()) {
		return;
	}
	{
		DeltaTemplateClass<int> *t = Unknown_Find_Engine_Changed_2L(this, "EngineTrailType");
		if (t) {
			if (Type == 1 && ((SpaceClientClass *)Client->As_Space_Client())->ViewMode == 1) {
				Unknown_6FD7A0(RenderObject);
			}
			if (Unknown120) {
				Unknown120->Stop(true);
				Unknown120->Remove_From_Scene();
				Unknown120->Release_Ref();
				Unknown120 = NULL;
			}
			int trail = t->Value;
			char sound[128];
			if (Unknown_6F5A40()) {
				_snprintf(sound, sizeof(sound), "engine_loop_%d", trail + 1);
			} else {
				_snprintf(sound, sizeof(sound), "npc_engine_loop_%d", BaseAsset % 6);
			}
			Unknown120 = SoundLibrary::Play_3D_Sound(sound, Unknown_28(false), 0, 1.0f);
			if (!Unknown120) {
				Unknown120 = SoundLibrary::Play_3D_Sound("engine_loop_1", Unknown_28(false), 0, 1.0f);
			}
			if (Unknown120) {
				Unknown120->Attach_To_Object(RenderObject, -1);
			}
			if (Unknown124) {
				Unknown124->Stop(true);
				Unknown124->Remove_From_Scene();
				Unknown124->Release_Ref();
				Unknown124 = NULL;
			}
			if (Unknown_6F5A40()) {
				_snprintf(sound, sizeof(sound), "thrust_loop_%d", trail + 1);
			} else {
				_snprintf(sound, sizeof(sound), "npc_thrust_loop_%d", BaseAsset % 6);
			}
			Unknown124 = SoundLibrary::Play_3D_Sound(sound, Unknown_28(false), 0, 1.0f);
			if (!Unknown124) {
				Unknown124 = SoundLibrary::Play_3D_Sound("imploop1.wav", Unknown_28(false), 0, 1.0f);
			}
			if (Unknown124) {
				Unknown124->Attach_To_Object(RenderObject, -1);
			}
		}
	}

	DeltaTemplateClass<int> *t = Unknown_Find_Engine_Valid(this, "EngineThrustState");
	if (!t) {
		return;
	}
	int state = t->Value;
	bool emote = false;
	EmoteDataClass *data = Get_Emote_Data(this, false);
	if (data) {
		emote = data->Unknown_7E7A70();
	}
	bool camera = (GameID == Client->AvatarID && ((SpaceClientClass *)Client->As_Space_Client())->CameraManager->Unknown_79B690());
	bool forced = (emote || camera);
	bool on = (state == 1 || Unknown_6FC970() || forced);
	if (UnknownFC != on) {
		if (Unknown120) {
			if (on && WarpState != 1) {
				if (!Unknown_6FC970()) {
					Unknown120->Add_To_Scene(true);
				}
				if (Unknown124) {
					Unknown124->Stop(true);
					Unknown124->Remove_From_Scene();
				}
			} else {
				Unknown120->Stop(true);
				Unknown120->Remove_From_Scene();
			}
		}
		Set_Engine_Glow(RenderObject, on);
		UnknownFC = on;
	}
	if (UnknownFC) {
		if (Unknown100 > 0) {
			Unknown100--;
			Set_Engine_Glow(RenderObject, false);
			return;
		}
		if (Unknown100 == 0) {
			Unknown100 = -1;
			Set_Engine_Glow(RenderObject, true);
		}
	}
}











































































// a damage fraction's level: 4 from one half, 3 from a quarter, 2 above 0, else 1 (inline in 0x6FE1E0)
static inline int Unknown_Damage_Level(const float &damage) { if (damage >= 0.5f) return(4); if (damage >= 0.25f) return(3); if (damage > 0.0f) return(2); return(1); }	// NAME 1 [damage]: what it is


// 0x6FE1E0 (the damage state: the damage sounds of a type-1 object, then the shield or hull and the four quadrants' levels into the model)
void ClientObjectClass::Unknown_6FE1E0()
{	Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(AuxDataName *)this); Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(AuxDataName *)this); Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(AuxDataName *)this); Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(AuxDataName *)this); 	// dead finds (root NULL: no code) spend the inline budget (P-IB1-1): the float field's Cast 0x546970 then goes out of line as the client's; with Unknown_Find_Valid on ShieldPercent and the quadrants 96 -> 73 rows
	if (!Unknown_6F5850()) {
		return;
	}
	if (Client && Unknown_6F5A40()) {
		unsigned now = Client->CurrentTime;
		if ((unsigned)Unknown154 < now) {
			if (Unknown104[0] == 4 || Unknown104[1] == 4 || Unknown104[2] == 4 || Unknown104[3] == 4 || Unknown104[4] == 4) {
				SoundLibrary::Play_3D_Sound("Level_3_Ship_Damage", Unknown_28(true), 2, 1.0f);
				Unknown154 = now + 4000;
			} else if (Unknown104[0] == 3 || Unknown104[1] == 3 || Unknown104[2] == 3 || Unknown104[3] == 3 || Unknown104[4] == 3) {
				SoundLibrary::Play_3D_Sound("Level_2_Ship_Damage", Unknown_28(true), 2, 1.0f);
				Unknown154 = now + 5000;
			} else if (Unknown104[0] == 2 || Unknown104[1] == 2 || Unknown104[2] == 2 || Unknown104[3] == 2 || Unknown104[4] == 2) {
				SoundLibrary::Play_3D_Sound("Level_1_Ship_Damage", Unknown_28(true), 2, 1.0f);
				Unknown154 = now + 6000;
			}
		}
	}
	float hull = 0.0f;
	if (Is_Organic()) {
		AuxDataName name("ShieldPercent");
		DeltaInterpolator *t = Unknown_Find_Valid<DeltaInterpolator>((DeltaContainer *)AuxData, name);
		float shield;
		if (t) shield = t->Get_Value(DurationClass((unsigned)Client->CurrentTime));
		else shield = 1.0f;
		hull = WWMath::Clamp(1.0f - shield, 0.0f, 1.0f);
	} else {

		AuxDataName hp_name("HullPoints");
		DeltaTemplateClass<float> *points = Unknown_Find_Valid<DeltaTemplateClass<float> >((DeltaContainer *)AuxData, hp_name);
		AuxDataName max_name("MaxHullPoints");
		DeltaTemplateClass<float> *max = Unknown_Find_Valid<DeltaTemplateClass<float> >((DeltaContainer *)AuxData, max_name);

		if (points && max && max->Value != 0.0f) {
			hull = 1.0f - WWMath::Clamp(points->Value / max->Value, 0.0f, 1.0f);
		}
	}
	float quadrant[4];
	{
		AuxDataName name("VisibleQuadrantDamagePercent");
		DeltaArrayClass<float> *t = Unknown_Find_Valid<DeltaArrayClass<float> >((DeltaContainer *)AuxData, name);

		if (t) {
			for (int i = 0; i < 4; i++) {
				quadrant[i] = 1.0f - WWMath::Clamp(Unknown_Get_Item(t, i)->Value, 0.0f, 1.0f);
			}
		} else {
			for (int i = 0; i < 4; i++) quadrant[i] = 0.0f;



		}
	}
	int level[4];
	for (int i = 0; i < 4; i++) {
		level[i] = Unknown_Damage_Level(quadrant[i]);
		if (level[i] == Unknown104[i]) level[i] = 0;
	}
	int hull_level = Unknown_Damage_Level(hull);
	if (hull_level == Unknown104[4]) hull_level = 0;
	if (level[0] == 0 && level[1] == 0 && level[2] == 0 && level[3] == 0 && hull_level == 0) {
		return;
	}
	if (Unknown_6F5A40()) {
		Unknown150 = Update_Damage_Particles(RenderObject, level, hull_level, Client, GameID, Unknown150);
	} else {
		bool view = false;
		switch (((SpaceClientClass *)Client->As_Space_Client())->ViewMode) {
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
		Unknown150 = Update_Blood_Particles(RenderObject, hull_level, BaseAsset, GameID, is_organic, view, Client, Unknown150);
	}
	for (int j = 0; j < 4; j++) {
		if (level[j]) Unknown104[j] = level[j];
	}
	if (hull_level) Unknown104[4] = hull_level;
}

// The levels as one chained assignment: VC6 then keeps the 1 in ebx for the levels, the hull level, the +0x104 stores and the Type <= 1 compare (the client's)
// 0x6FEAC0 (unreferenced in the client) the damage state back to level 1: the model's levels and +0x104
void ClientObjectClass::Unknown_6FEAC0()
{	Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(AuxDataName *)this); 	// a dead find (root NULL: no code, P-IB1-1): the bool Cast 0x584FF0 then stays out of line, as the client's
	Unknown_Damage_Reset();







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
void ClientObjectClass::Unknown_6FED30()
{
	if (RenderObject == 0) {
		Sphere.Init(Vector3(0.0f, 0.0f, 0.0f), Radius);
	} else {
		RenderObject->Get_Obj_Space_Bounding_Sphere(Sphere);
	}
}





// 0x6FED80
Matrix3D ClientObjectClass::Unknown_6FED80(const LegoIdentifierClass &lego)
{
	if (UnknownB4) {
		return(UnknownB4->Get_Lego_Transform(lego));
	}
	if (RenderObject) {
		return(RenderObject->Get_Transform());
	}
	G_ASSERT(RenderObject);
	return(Matrix3D::Identity);
}
// 0x6FEEE0
void ClientObjectClass::Unknown_6FEEE0(const RelationshipClass &relationship)
{
	PlayerObjectRelationshipChangeEvent event(this, Relationship, relationship);
	Relationship = relationship;
	Unknown_4F7EF0().emit(this, event);
}
#include "..\packets\pk_sub_parts.h"
#include "client_lego_impl.h"	// the sub parts' legos (SUBPARTS 0x6FEF70)
// 0x6FEF70 (cpacket.cpp's SUBPARTS 180): the +0xB4 object drops the old sub parts' legos (last first), the
// list takes the packet's names, and each gets its lego from 0x7294D0; then 0x6FCB70
#include "unknown_7294d0.h"
void ClientObjectClass::Unknown_6FEF70(SubPartsPacket *packet)
{	UnknownB8.size();	// a dead read (no code) spends the inline budget: the vector's _Destroy 0x700E60 then stays out of line as the client's (P-IB1-1)
	if (UnknownB4) {
		for (std::vector<LegoIdentifierClass>::reverse_iterator it = UnknownB8.rbegin(); it != UnknownB8.rend(); it++) {

			UnknownB4->Remove(*it);
		}
	}
	UnknownB8.clear();
	ClientClass *client = Client;
	G_ASSERT(client);
	unsigned count = packet->Get_Count();
	for (unsigned i = 0; i < count; i++) {
		const SubPartStruct &part = packet->Get(i);
		LegoIdentifierClass id(part.Name);
		UnknownB8.push_back(id);
		if (UnknownB4 && client) {
			RefCountPtr<LegoClass> lego = Unknown_7294D0(id, 1, part.Value, client, 1.0f); UnknownB4->Add(lego);
		}
	}
	Unknown_6FCB70();
}



























static __forceinline DeltaString *Unknown_Valid_F(DeltaContainer *root, const AuxDataName &name) { DeltaString *t = Unknown_Find_Field<DeltaString>(root, name); if (t && t->Is_Valid()) return(t); return(NULL); }	// NAME 1 neutral [root 2, name 2, t 1]: neutral (D10)
static inline DeltaString *Unknown_Name_Sel(ClientObjectClass *o) { DeltaString *t; switch (o->Type) { default: { AuxDataName n1("Name"); t = Unknown_Valid_F((DeltaContainer *)o->AuxData, n1); if (!t) { AuxDataName o1("Owner"); t = Unknown_Valid_F((DeltaContainer *)o->AuxData, o1); } } break; case 1: { AuxDataName o2("Owner"); t = Unknown_Valid_F((DeltaContainer *)o->AuxData, o2); if (!t) { AuxDataName n2("Name"); t = Unknown_Valid_F((DeltaContainer *)o->AuxData, n2); } } break; } return(t); }	// NAME 1: neutral (D10)
// (Unknown_Field_Changed's test is DeltaItem::Is_Changed (delta.h); this line held a free Is_Field_Changed(DeltaItem *) before the member)
// 0x6FF4B0 the Name / Owner pick of 0x6FF7A0 (Unknown_Name_Sel: the client's four unshared AuxDataName slots, frame 0xD0, its Casts out of line in the default arm)  // NOT EXACT: inline-budget (the client also calls rtti.h's cast 0x5469C0 at the type-1 arm's two lookups and the assign's max_size / _Eos; ours inlines them; a dead read after the assign sends the assign's out but Name's whole Find_Field with them)
void ClientObjectClass::Get_Name(std::string &name)
{
	DeltaString *t = Unknown_Name_Sel(this);
	name = t ? t->String : "Unknown";















}

// A field of the aux data holds a new value not yet taken up (ChangeState above DELTA_APPLIED)
template<class C> inline bool Unknown_Field_Changed(C *, ClientObjectClass *object, const char *field)  // NAME 1: neutral (D10)
{
	AuxDataName name(field);
	C *t = Unknown_Find_Field<C>((DeltaContainer *)object->AuxData, name);
	return(t && t->Is_Changed());
}

// 0x6FFC80 (the two dead type tests spend the inline budget: rtti.h's cast then stays out of line for Owner only, as the client's)
bool ClientObjectClass::Unknown_6FFC80(std::string &text)
{
	Unknown_6F5A40(); Unknown_6F5A40(); if (Unknown_Field_Changed((DeltaString *)NULL, this, "Owner")
		|| Unknown_Field_Changed((DeltaString *)NULL, this, "Name")
		|| Unknown_Field_Changed((DeltaString *)NULL, this, "Rank")
		|| Unknown_Field_Changed((DeltaString *)NULL, this, "Title")) {
		Get_Display_Name(text);
		return(true);
	}
	return(false);
}

// 0x700400
bool ClientObjectClass::Unknown_700400()
{
	if (Unknown_Field_Changed((DeltaString *)NULL, this, "GuildName")
		|| Unknown_Field_Changed((DeltaTemplateClass<GuildRankType> *)NULL, this, "GuildRank")
		|| Unknown_Field_Changed((DeltaString *)NULL, this, "GuildRankName")
		|| Unknown_Field_Changed((DeltaTemplateClass<Vector3> *)NULL, this, "SameGuildTagColor")
		|| Unknown_Field_Changed((DeltaTemplateClass<Vector3> *)NULL, this, "OtherGuildTagColor")) return(true);
	return(false);
}















// 0x6FF1D0
void ClientObjectClass::Unknown_6FF1D0()
{
	if (Type == 38 && RenderObject && RenderObject->Class_ID() == RSTRACK_CLASSID && AuxData) {
		AuxDataName name("PercentFull");
		DeltaTemplateClass<float> *t = Unknown_Find_Field<DeltaTemplateClass<float> >((DeltaContainer *)AuxData, name);
		if (t && t->Is_Changed()) {
			float percent = t->Value;
			int state;
			if (percent < 0.0001f) state = 3;
			else if (percent < 0.3f) state = 2;
			else if (percent < 0.75f) state = 1;
			else state = 0;
			if (Unknown148 != state) {
				Unknown148 = state;
				((RsTrackClass *)RenderObject)->Activate_Render_State(state);
			}
		}
	}
}

// 0x6FF330
void ClientObjectClass::Get_Combat_Level(std::string &text)
{
	int level = 0;
	AuxDataName name("CombatLevel");
	DeltaTemplateClass<int> *t = Unknown_Find_Field<DeltaTemplateClass<int> >((DeltaContainer *)AuxData, name);
	if (t && t->Is_Valid()) level = t->Value;
	char buf[64];
	_snprintf(buf, sizeof(buf), " (%d)", level);
	text = buf;
}

// 0x6FFE90
bool ClientObjectClass::Is_Guilded()
{
	if (!Is_Ship()) return(false);
	DeltaShipClass *aux_data = (DeltaShipClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildRank.Value != GUILD_RANK_NONE);
}



// 0x6FFF00
const char *ClientObjectClass::Get_Guild_Name()
{
	if (!Is_Ship()) return(0);
	DeltaShipClass *aux_data = (DeltaShipClass *)AuxData; FAIL_IF(!aux_data) return(0);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildName.String);
}



// 0x6FFF50
GuildRankType ClientObjectClass::Get_Guild_Rank()
{
	if (!Is_Ship()) return((GuildRankType)GUILD_RANK_NONE);
	DeltaShipClass *aux_data = (DeltaShipClass *)AuxData; FAIL_IF(!aux_data) return((GuildRankType)GUILD_RANK_NONE);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->GuildRank.Value);
}



// 0x6FFFA0
const char *ClientObjectClass::Get_Guild_Rank_Name()
{
	if (!Is_Ship()) return(0);
	char *aux_data = AuxData; FAIL_IF(!aux_data) return(0);
	return(*(char **)(aux_data + 0x39C4));	// DeltaShipClass::GuildRankName.String; read by offset: the member form costs 0x6FFFF0 its inline of the last += (lost in verify)
}

// 0x6FFFF0
void ClientObjectClass::Unknown_6FFFF0(std::string &text)
{
	if (Is_Guilded()) {
		const char *guild = Get_Guild_Name();	// NAME 2 builder: the ship's guild name
		const char *own = Client->Get_Guild_Name();	// NAME 2 builder: the player's own guild name
		if (guild && own && strcmp(own, guild) == 0) {
			text = "[";
			text += guild;
			text += " ";
			text += Get_Guild_Rank_Name();
			text += "]"; text.size();
		} else {
			text = "[";
			text += guild;
			text += "]";
		}
	}
}






// 0x7008B0
bool ClientObjectClass::Unknown_7008B0()
{
	if (!Unknown_6F58B0()) return(false);
	if (!RenderObject) return(false);
	Set_Engine_Glow(RenderObject, 0);
	UnknownFC = false;
	return(true);
}








// 0x700670
bool ClientObjectClass::Unknown_700670(Vector3 &color)
{
	if (!Is_Guilded()) {
		return(false);
	}
	const char *guild = Get_Guild_Name();	// NAME 2 builder: the ship's guild name
	const char *own_guild = Client->Get_Guild_Name();	// NAME 2 builder: the player's own guild name
	bool same = guild && own_guild && strcmp(guild, own_guild) == 0;



	DeltaShipClass *aux_data = (DeltaShipClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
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
void ClientObjectClass::Unknown_700820(const Vector3 &position)
{
	MaskTimer = 2.0f;
	MaskedColor = position;
}










// 0x700860
bool ClientObjectClass::Is_Rescue_Beacon_Active()
{
	if (!Is_Ship()) return(false);
	DeltaShipClass *aux_data = (DeltaShipClass *)AuxData; FAIL_IF(!aux_data) return(false);	// NAME 5 assert: the FAIL_IF's '!aux_data'
	return(aux_data->IsRescueBeaconActive.Value);
}

// 0x7009A0
void ClientObjectClass::Unknown_7009A0(bool on, bool force)
{
	if (force || on != Unknown184) {
		if (on) {
			Play_State_Animation(RenderObject, 2, 0);
			Unknown184 = true;
			return;
		}
		Play_State_Animation(RenderObject, 1, 0);
		Unknown184 = false;
	}
}


// 0x6FF7A0 the name label: the object's name, behind its Title or Rank for a type other than 0. The Name / Owner pick is an inline of its own (Unknown_Name_Sel: an inlined function's AuxDataName locals each keep a slot, as the client's four; inside the function the two arms share theirs), Title / Rank in closed scopes (they take the last slot, the client's esp+0x74); the valid-or-NULL lookup __forceinline inside the pick (a plain inline is called there)  // NOT EXACT: branch (two jump targets: the first lookup's valid exit of each arm passes the join's test eax where the client jumps past it, 0x6FF7FC / 0x6FF868; all else identical, the frame slots included)
void ClientObjectClass::Get_Display_Name(std::string &text)
{
	DeltaString *t = Unknown_Name_Sel(this);
	const char *name = t ? t->String : "Unknown";
	if (Type == 0) {
		text = std::string(name);
	} else {
		const char *title; { AuxDataName ti("Title"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ti); title = t ? t->String : ""; }
		if (*title) {
			text = std::string(title) + " " + name;
		} else {
			const char *rank; { AuxDataName ra("Rank"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ra); rank = t ? t->String : ""; }
			if (*rank) {
				text = std::string(rank) + " " + name;
			} else {
				text = name;
			}
		}
	}


















}
template class UnknownRTTIClass<DeltaStatsContainer>;	// the CurrentStats find's Cast 0x7099F0: the client calls it out of line (0x6FC0F3 in 0x6FBEF0, whose copy here inlines it: parked, inline budget)
/*
**	Reconstruction notes (T11, 2026-10-27)
**
**	co.cpp in the client: 0x6F2820-0x700A50 (__FILE__ e:\build\beta\G\app\Client\co.cpp). Not rebuilt
**	yet: the constructor 0x6F2820, the destructor 0x6F2FE0, the slots +0x20 0x6F3C60 and +0x28 0x6F4610,
**	the damage / engine / warp members (0x6FCB70, 0x6FE1E0; the warp state 0x6FBEF0, the damage decals 0x6FD310 (exact, R10d) and the engine sounds 0x6FDBD0 written by DF1, exact), 0x6FEF70 (l.2284) and
**	0x6F5F60. The aux-data roots' constructors and the CREATE factory 0x6F6000-0x6FBEF0 are the region
**	tools/re/auxroots.py generates after 0x6F5F60 (D58; aux_roots.cpp until 2026-11-19b). The asserts sit on the client's lines (D25): the blank stretches hold the
**	members not yet written; members without asserts (0x6FF4B0-0x700400, 0x6FF7A0) sit where room was.
**
**	The constructor (T17's reading of 0x6F2820, for whoever rebuilds it): ClientObjectClass is
**	'UnknownB02C90Class (client.h, +0x00, 0x4C bytes, constructed with the object itself), then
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
**	+0x184 true; then the two vtables, AuxData = the factory Unknown_Create_Aux_Root(type, id),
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
**	0x6FFFF0 under D165's FAIL_IF (the && form, cheaper for the inline budget than the ?: form): a dead
**	'text.size();' after the guild-tag branch's last append keeps the result's append out of line, as the
**	client calls it (FI1, 2026-10-31; one at the else branch's start works too).
*/
// VC6 symbol pad (not the client's code): the aux-data constructors (auxroots.py's region above) match only when the
// count of the declarations this file sees falls in a window of a cycle of 64 (tools/re/auxroots.py SYMBOL_PAD)
enum CoSymbolPadType { CO_PAD_00, CO_PAD_01, CO_PAD_02, CO_PAD_03, CO_PAD_04, CO_PAD_05, CO_PAD_06, CO_PAD_07, CO_PAD_08, CO_PAD_09, CO_PAD_10, CO_PAD_11, CO_PAD_12, CO_PAD_13, CO_PAD_14, CO_PAD_15, CO_PAD_16, CO_PAD_17, CO_PAD_18, CO_PAD_19, CO_PAD_20, CO_PAD_21, CO_PAD_22, CO_PAD_23, CO_PAD_24, CO_PAD_25, CO_PAD_26, CO_PAD_27, CO_PAD_28, CO_PAD_29, CO_PAD_30, CO_PAD_31, CO_PAD_32, CO_PAD_33, CO_PAD_34, CO_PAD_35, CO_PAD_36, CO_PAD_37, CO_PAD_38, CO_PAD_39, CO_PAD_40 };	// NAME 1: a build aid (HX1)
