// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\eff_o.cpp (the client's __FILE__)
**
**	The effect object's base (client 0x6E6710-0x6E6F60 so far): see eff_o.h. Notes at the end.
*/
#include "..\shared\auth_product.h"

#include "scene.h"
#include "eff_o.h"
#include "client.h"
#include "co.h"
#include "rendobj.h"
#include "camera.h"
#include "random.h"
#include "segline.h"
#include "ref_ptr.h"
#include "wwmath.h"
#include "ini.h"
#include "colmath.h"
#include "lineseg.h"
#include "sphere.h"
#include "castres.h"
#include "nstrdup.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\Sound3D.h"
#include "..\shared\strconv_lib.h"
#include "..\shared\message.h"
static char *Effect_Class_Names[] = {"RObjLookAtEffect", "RObjEffect", "WarpEffect", "LineEffect", "StraightSeekEffect", "SpiralSeekEffect", "SplineRandomSeekEffect", "LinearRandomSeekEffect", "SoundEffect", "PassEffect", "AttachEffect", "RenderStateEffect", "ParticleJetEffect", NULL};	// 0xB92E30: effect.ini's EffectClass values, the factory's switch  // NAME 3 agree qwen+sonnet; was Unknown_B92E30: neutral (D10)
#include "unknown_82ecb0.h"
// The render-state effect the factory's helper 0x6EC7D0 makes (0xE4 bytes; its file, between eff_robj.cpp and
// eff_seek.cpp, is eff_rs.cpp by a provisional name, D137):
#include "eff_rs.h"	// RenderStateEffectClass, 0x6F0200
// eff_seek.cpp's seekers that the helpers 0x6EAFA0 (StraightSeekEffectClass, 0xE8 bytes), 0x6EB150
// (SpiralSeekEffectClass, 0xF0 bytes), 0x6EB330 (SplineRandomSeekEffectClass, 0x12C bytes) and 0x6EB590
// (LinearRandomSeekEffectClass, 0x114 bytes) make:
#include "eff_seek.h"




#include "eff_robj.h"
// (eff_robj.h: RObjLookAtEffectClass, 0x6EFC70, the effect of 0x6EA5E0, and RObjEffectClass, 0x6EEEA0, the effect of 0x6EA830)
#include "eff_warp.h"	// WarpEffectClass, 0x6F25A0, the effect of 0x6EAA40 (eff_warp.cpp by a provisional name, D137)
#include "eff_attach.h"	// AttachEffectClass, 0x6E4750, eff_attach.cpp's effect of 0x6EC570
#include "eff_particlejet.h"	// ParticleJetEffectClass, 0x6ECC50, eff_particlejet.cpp's effect of 0x6EC950
#include "eff_line.h"
#include "..\shared\ro_funcs.h"
#include "..\main\unknown_4441e0.h"


// 0x6E6710
EffectClass::EffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time) :
	Client(client),
	StartTime(start_time),
	CycleTime(cycle_time),
	ID(id),
	SFXName(NULL),
	Sound(NULL),
	SFXRadiusSquared(0),
	MinSFXDelay(0),
	MaxSFXDelay(0),
	NextSFXTime(0),
	Scene(NULL),
	Camera(NULL),
	StartLinkID(-1),
	NextLinkID(-1),
	StartLink(NULL),
	NextLink(NULL),
	StartLinkDelay(0),
	Scale(1.0f),
	HSVShift(0, 0, 0),
	Speedup(1.0f),
	Flags(0)
{
	Apply_Duration(duration);
	Node.Set(this);
	Flag.State = 0;
}

// 0x6E6850, 0x6E6870, 0x6E68A0, 0x6E68C0, 0x6E68E0 moved in-class in eff_o.h (lines kept for asserts)

























// 0x6E6930
EffectClass::~EffectClass()
{
	REF_PTR_RELEASE(Scene);
	REF_PTR_RELEASE(Camera);
	if (SFXName) {
		delete [] SFXName;
		SFXName = NULL;
	}
	if (StartLink) {
		Delete_Effect(StartLink);
	}
	if (NextLink) {
		Delete_Effect(NextLink);
	}
}

// 0x6E6A90
void Delete_Effect(EffectClass *effect)	// NAME 1 [effect 2]: neutral (D10)
{
	if (effect->Flag.State == 1) {
		effect->Stop_SFX();
		effect->On_End();
	}
	delete effect;
}

















// 0x6E6AD0
bool EffectClass::Process_Effect()
{
	FAIL_IF(!Camera) return(true);
	bool done = false;
	switch (Flag.State) {
		case 0:
			if (Client->CurrentTime - StartTime >= 0x80000000) {
				break;
			}
			StartTime = Client->CurrentTime;
			Flag.State = 1;
			if (!(bool)Flag.RepeatSFX) {
				Play_SFX();
			}
			On_Start();
			Create_Start_Link();
		case 1:
			if (Duration != (unsigned)-1 && (done = (Client->CurrentTime - StartTime - Duration < 0x80000000)) != false) {
				Flag.State = 2;
				On_End();
				Start_Next_Link();



				Stop_SFX();
			} else {
				On_Update();
				if ((bool)Flag.RepeatSFX) {
					Update_Repeat_SFX();
				}





				if (Sound) {
					Sound3DClass *sound = Sound->As_Sound3DClass();
					if (sound) {
						sound->Set_Position(Get_Closest_Position(Camera->Get_Position()));
					}
				}
				break;
			}
		case 2:
			done = true;
			if (NextLink && !NextLink->Process_Effect()) {
				Delete_Effect(NextLink);
				NextLink = NULL;
			}
			break;
	}
	if (StartLink && !StartLink->Process_Effect()) {
		Delete_Effect(StartLink);
		StartLink = NULL;
	}
	return(!done || StartLink || NextLink);
}

// 0x6E6E30
void EffectClass::End_Now()
{
	unsigned elapsed = Client->CurrentTime - StartTime;
	if (elapsed < 0x80000000) {
		Apply_Duration(elapsed);
	} else {
		Apply_Duration(0);
	}
	Set_Flag(4, true);
	if (StartLink) {
		StartLink->End_Now();
	}
	if (NextLink) {
		NextLink->End_Now();
	}
}

// 0x6E6ED0
void EffectClass::Set_Camera(CameraClass *camera)
{
	// (Add_Effect's camera, or the linking effect's own: 0x6E78A0)
	REF_PTR_SET(Camera, camera);
}

// 0x6E6F10
void EffectClass::Set_Duration(unsigned duration)
{
	Apply_Duration(duration);
	if (StartLink && (bool)Flag.PassDurationToStartLink) {
		StartLink->Set_Duration(duration);
	}
}
void EffectClass::Apply_Duration(unsigned duration) { if (CycleTime == 0 || duration == (unsigned)-1) { Duration = duration; } else if (duration == 0) { Duration = CycleTime; } else { Duration = (duration / CycleTime) * CycleTime; if (duration > Duration) { Duration += CycleTime; } } }	// 0x6E6F90	// NAME 1 neutral [duration 2]: sets Duration from it
// 0x6E6FE0
void EffectClass::Create_Start_Link()
{
	if (StartLinkID >= 0) {
		int start = Client->CurrentTime + StartLinkDelay;	// NAME 2 builder
		unsigned duration = 0;
		if ((bool)Flag.PassDurationToStartLink) {
			duration = Duration;
			if (!(bool)Flag.OffsetStartLinkDuration) {
				if (duration > (unsigned)StartLinkDelay) {
					duration -= StartLinkDelay;
				} else {
					duration = 0;
				}
			}
		}
		StartLink = Create_Effect(StartLinkID, 0, duration, start, Client, Scale, HSVShift, Speedup, -1, false);
		Link_Effect(0);
	}
}

// 0x6E7080
void EffectClass::Start_Next_Link()
{
	if (NextLinkID >= 0) {
		int now = Client->CurrentTime; NextLink = Create_Effect(NextLinkID, 0, 0, now, Client, Scale, HSVShift, Speedup, -1, false);	// NAME 2 builder [now]
		Link_Effect(1);
	}
}

// 0x6E70F0
void EffectClass::Play_SFX()
{
	if (Client->Unknown_1C()) {
		return;
	}
	Stop_SFX();
	if (SFXName && *SFXName) {
		if (!(bool)Flag.SFX2D) {
			Sound = SoundLibrary::Play_3D_Sound(SFXName, Matrix3D(true), 0, 1.0f);
		} else {
			Sound = SoundLibrary::Play_2D_Sound(SFXName, 0);
		}
	}
	if (Sound) {
		Sound3DClass *sound = Sound->As_Sound3DClass();
		if (sound) {
			sound->Set_Position(Get_Closest_Position(Camera->Get_Position()));
			sound->Add_To_Scene(true);
		} else {
			Sound->Play(true);
		}
	}
}

// 0x6E7260
void EffectClass::Update_Repeat_SFX()
{
	Vector3 camera = Camera->Get_Position();
	if ((Get_Closest_Position(camera) - camera).Length2() <= SFXRadiusSquared && Client->CurrentTime - NextSFXTime < 0x80000000) {
		Play_SFX();
		int delay = GlobalRandom(MinSFXDelay, MaxSFXDelay);  // NAME 2 builder
		NextSFXTime = Client->CurrentTime + delay;
	}
}

// 0x6E7330
void EffectClass::Stop_SFX()
{
	if (Sound) {
		if (Sound->Get_Loop_Count() == 0) {
			Sound3DClass *sound = Sound->As_Sound3DClass();
			if (sound) {
				if (Camera) {
					sound->Set_Position(Get_Closest_Position(Camera->Get_Position()));
				}
				sound->Remove_From_Scene();
			} else {
				Sound->Stop(true);
			}
		}
		Sound->Release_Ref();
		Sound = NULL;
	}
}

// 0x6E73F0
void EffectClass::Set_SFX(const char *name, bool sfx_2d, float radius, int min_time, int max_time)
{
	Stop_SFX();
	if (SFXName) {
		delete [] SFXName;
	}
	SFXName = nstrdup(name);
	if (radius >= 0.0f) {
		Set_Flag(8, true);
		SFXRadiusSquared = radius * radius;
		MinSFXDelay = min_time;
		MaxSFXDelay = max_time;
		NextSFXTime = Client->CurrentTime;
	} else {
		Set_Flag(8, false);
	}
	Set_Flag(0x10, sfx_2d);
}

// 0x6E74B0
void EffectClass::Set_Scene(SceneClass *scene)
{
	// (Add_Effect's scene, or the linking effect's own: 0x6E78A0)
	if (scene != Scene) {
		if (Flag.State == 1) {
			On_End();
			REF_PTR_SET(Scene, scene);
			On_Start();
		} else {
			REF_PTR_SET(Scene, scene);
		}
	}
}

// 0x6E7540
UnaryEffectClass::UnaryEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time) :
	EffectClass(client, id, start_time, duration, cycle_time),
	SourceObject(NULL),
	SourceNode(NULL),
	SourceTransform(true)
{
}

// 0x6E7690
void UnaryEffectClass::Unknown_04(int arg)
{
	if ((DataNode<UnknownAF0DD0Class *> *)arg == &SourceNode) {
		SourceObject = NULL;
		if ((bool)Flag.Unknown8) {
			End_Now();
		}
	}
}





























































































// 0x6E7770
void UnaryEffectClass::Set_Source_Object_ID(int game_id)
{
	SourceObject = Client->Find_Object(game_id);
	if (SourceObject) {
		Unknown_73FDB0(&SourceNode, SourceObject);
		Update_Source_Transform();
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Source_Object_ID couldn't find the object!");
	Flag.State = 2;
	On_End();
	Stop_SFX();
}

// 0x6E7810
void UnaryEffectClass::Set_Source_Lego(int game_id, const LegoBoneNameClass &lego)  // NAME 1 neutral
{
	SourceLego = lego;
	Set_Source_Object_ID(game_id);
}

// 0x6E7850
void UnaryEffectClass::On_Start()
{
	if (SourceObject) {
		Update_Source_Transform();
	}
}

// 0x6E7870
void UnaryEffectClass::On_Update()
{
	if (SourceObject && (bool)Flag.TrackSource) {
		Update_Source_Transform();
	}
}
















// 0x6E78A0
void UnaryEffectClass::Link_Effect(int next)
{
	EffectClass *link = (next == 0) ? StartLink : NextLink;
	if (link) {
		link->Set_Scene(Scene);
		link->Set_Camera(Camera);
		if ((bool)Flag.IsEndedEarly) {
			link->End_Now();
		}
		UnaryEffectClass *unary = link->As_Unary_Effect();
		if (unary) {
			if (SourceObject) {
				if (!SourceLego.Is_Empty()) {
					unary->Set_Source_Lego(SourceObject->Get_Game_ID(), SourceLego);
				} else {
					unary->Set_Source_Object_ID(SourceObject->Get_Game_ID());
				}
			} else {
				unary->Set_Transform(SourceTransform);
			}
			return;
		}
		G_ASSERT(0);

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Unary effect linked to non-unary effect %d", (next == 0) ? StartLinkID : NextLinkID);
	}
}

// 0x6E7AA0
void UnaryEffectClass::Update_Source_Transform()
{


	FAIL_IF(!SourceObject) return;
	if (SourceLego.Is_Empty()) {
		SourceTransform = SourceObject->Get_World_Transform();
	} else {
		LegoBoneNameClass lego(SourceLego);  // NAME 2 builder
		lego.Push_Back(std::string("EMITTER"));
		SourceTransform = SourceObject->Get_Lego_Transform(lego);
	}
}

// 0x6E7D70
BinaryEffectClass::BinaryEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time) :
	EffectClass(client, id, start_time, duration, cycle_time),
	SourceObject(NULL),
	TargetObject(NULL),
	SourceNode(NULL),
	TargetNode(NULL),
	SourcePosition(0, 0, 0),
	TargetPosition(0, 0, 0),
	TargetOffset(0, 0, 0)
{
}

// 0x6E7ED0
void BinaryEffectClass::Unknown_04(int arg)
{
	if ((DataNode<UnknownAF0DD0Class *> *)arg == &SourceNode) {
		SourceObject = NULL;
		if (Is_Flag_Set(9)) {
			End_Now();
		}
	} else if ((DataNode<UnknownAF0DD0Class *> *)arg == &TargetNode) {
		TargetObject = NULL;
		if (Is_Flag_Set(10)) {
			End_Now();
		}
	}
}

























// 0x6E80D0
void BinaryEffectClass::Set_Source_Object_ID(int game_id)
{
	SourceObject = Client->Find_Object(game_id);
	if (SourceObject) {
		Unknown_73FDB0(&SourceNode, SourceObject);
		Update_Source_Position();
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Source_Object_ID couldn't find the object!");
	Flag.State = 2;
	On_End();
	Stop_SFX();
}

// 0x6E8170
void BinaryEffectClass::Set_Source_Lego(int game_id, const LegoBoneNameClass &lego)  // NAME 1 neutral
{
	SourceLego = lego;
	Set_Source_Object_ID(game_id);
}






// 0x6E81B0
void BinaryEffectClass::Set_Target_Object_ID(int game_id)
{
	TargetObject = Client->Find_Object(game_id);
	Unknown_73FDB0(&TargetNode, TargetObject);
	if (TargetObject) {
		TargetPosition = TargetObject->Get_World_Position() + TargetOffset;
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Target_Object_ID couldn't find the object!");
	Flag.State = 2;
	On_End();
	Stop_SFX();
}

// 0x6E82A0
void BinaryEffectClass::Compute_Target_Offset(short roll_degrees, short offset_scale, Vector3 target_offset)	// NAME 2 builder [roll_degrees 2, offset_scale 2, target_offset 2]
{
	if (TargetObject) {
		if (offset_scale == 0) {
			Matrix3D inverse;
			TargetObject->Get_World_Transform().Get_Inverse(inverse);
			TargetOffset.X = Vector3::Dot_Product(inverse.Get_X_Vector(), target_offset);
			TargetOffset.Y = Vector3::Dot_Product(inverse.Get_Y_Vector(), target_offset);
			TargetOffset.Z = Vector3::Dot_Product(inverse.Get_Z_Vector(), target_offset);
			return;
		}
		Vector3 delta;
		if (SourceObject == NULL) {
			delta = TargetObject->Get_World_Position() - SourcePosition;
		} else {
			delta = TargetObject->Get_World_Position() - SourceObject->Get_World_Position();
		}
		float spread = WWMath::Sqrt(delta.Length2()) * 0.005f;
		Vector3 dir = delta;
		dir.Normalize();
		Vector3 right = Vector3::Cross_Product(Vector3(0.0f, 0.0f, 1.0f), dir);
		Vector3 up = Vector3::Cross_Product(dir, right);
		Matrix3D tm(dir, right, up, TargetObject->Get_World_Position());	// NAME 1 neutral
		tm.Rotate_X(DEG_TO_RAD(roll_degrees));
		TargetOffset.X = tm[0][2]; TargetOffset.Y = tm[1][2]; TargetOffset.Z = tm[2][2];
		float scale = (offset_scale < 0) ? -offset_scale : offset_scale * spread + TargetObject->Get_Radius() * 0.67f;	// NAME 2 builder
		TargetOffset *= scale;
		target_offset = (delta + TargetOffset) * 1.25f;
		if (SourceObject == NULL) {
			TargetOffset = (SourcePosition + target_offset) - TargetObject->Get_World_Position();
		} else {
			TargetOffset = (SourceObject->Get_World_Position() + target_offset) - TargetObject->Get_World_Position();
		}
	}
}

// 0x6E87C0
void BinaryEffectClass::Set_Target_Offset(const Vector3 &offset)
{
	TargetOffset = offset;
}

// 0x6E8800
void BinaryEffectClass::On_Start()
{
	if (SourceObject) {
		Update_Source_Position();
	}
	if (TargetObject) {
		TargetPosition = TargetObject->Get_World_Position() + TargetOffset;
	}
}


// 0x6E8890
void BinaryEffectClass::On_Update()
{
	if (SourceObject && (bool)Flag.TrackSource) {
		Update_Source_Position();
	}
	if (TargetObject && (bool)Flag.Unknown8) {
		TargetPosition = TargetObject->Get_World_Position() + TargetOffset;
	}
	if ((bool)Flag.OutsideTargetRadius && TargetObject) {
		SphereClass sphere(TargetObject->Get_World_Position(), TargetObject->Get_Radius());	// NAME 2 builder
		LineSegClass line(SourcePosition, TargetPosition);
		CastResultStruct result;
		if (CollisionMath::Collide(line, sphere, &result)) {
			line.Compute_Point(result.Fraction, &TargetPosition);
		}
	}
}







































// 0x6E8B60
void BinaryEffectClass::Link_Effect(int next)
{
	EffectClass *link = (next == 0) ? StartLink : NextLink;
	if (link) {
		link->Set_Scene(Scene);
		link->Set_Camera(Camera);
		if ((bool)Flag.IsEndedEarly) {
			link->End_Now();
		}
		BinaryEffectClass *binary = link->As_Binary_Effect();
		if (binary) {
			if (SourceObject) {
				if (!SourceLego.Is_Empty()) {
					binary->Set_Source_Lego(SourceObject->Get_Game_ID(), SourceLego);
				} else {
					binary->Set_Source_Object_ID(SourceObject->Get_Game_ID());
				}
			} else {
				binary->Set_Source_Position(SourcePosition);
			}
			if (TargetObject) {
				binary->Set_Target_Object_ID(TargetObject->Get_Game_ID());
			} else {
				binary->Set_Target_Position(TargetPosition);
			}
			binary->TargetOffset = TargetOffset;
			return;
		}
		UnaryEffectClass *unary = link->As_Unary_Effect();
		if (unary) {
			Link_Unary_Effect(unary, next);
			return;
		}
		G_ASSERT(0);

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Invalid effect %d (neither unary nor binary!)", (next == 0) ? StartLinkID : NextLinkID);
	}
}

// 0x6E8DD0
void BinaryEffectClass::Link_Unary_Effect(UnaryEffectClass *unary, int next)
{
	if (Flags & ((next != 0) ? 0x1000 : 0x800)) {
		if (TargetObject) {
			unary->Set_Source_Object_ID(TargetObject->Get_Game_ID());
			return;
		}
		unary->Set_Transform(Unknown_82ECB0(SourcePosition - TargetPosition, TargetPosition));
	} else {
		if (SourceObject) {
			if (!SourceLego.Is_Empty()) {
				unary->Set_Source_Lego(SourceObject->Get_Game_ID(), SourceLego);
			} else {
				unary->Set_Source_Object_ID(SourceObject->Get_Game_ID());
			}
			return;
		}
		unary->Set_Transform(Unknown_82ECB0(TargetPosition - SourcePosition, SourcePosition));
	}
}







// 0x6E8F80
void BinaryEffectClass::Update_Source_Position()
{
	FAIL_IF(!SourceObject) return;
	if (SourceLego.Is_Empty()) {
		SourcePosition = SourceObject->Get_World_Position();
		return;
	}
	LegoBoneNameClass lego(SourceLego);  // NAME 2 builder
	lego.Push_Back(std::string("EMITTER"));
	SourcePosition = SourceObject->Get_Lego_Transform(lego).Get_Translation();
}









// 0x6E9190
void BinaryEffectClass::Update_Target_Position()
{
	FAIL_IF(!TargetObject) return;
	TargetPosition = TargetObject->Get_World_Position() + TargetOffset;
}

// 0x6E9230
SoundEffectClass::SoundEffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time) :  // NAME 2 builder [client 2, id 1, start_time 2, duration 2, cycle_time 2]
	UnaryEffectClass(client, id, start_time, duration, cycle_time)
{
	Set_Flag(0x80, true);
}

// (0x6E9360, slot +0x08, is inline: eff_o.h)






























































// 0x6E9490
EffectClass *Create_Effect(int desc_id, unsigned id, unsigned duration, unsigned start_time, ClientClass *client, float scale, const Vector3 &hsv_shift, float speedup, int linked_desc_id, bool check_infinite)	// NAME 2 builder
{
	FAIL_IF(speedup <= 0.0f) speedup = 1.0f;
	float inv_speedup = 1.0f / speedup;
	INIClass *ini = Get_Effect_INI();	// NAME 2 builder: effect.ini
	char section[256];
	sprintf(section, "EFFECT-%d", desc_id);
	if (!ini->Find_Section(section) || !ini->Is_Present(section, "EffectClass")) {




		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Missing or invalid effect entry %d", desc_id);
		return(NULL);
	}
	float robj_scale = ini->Get_Float(section, "RObjScale", 1.0f);
	Vector3 robj_hsv(0.0f, 0.0f, 0.0f);
	char hsv_text[256];
	ini->Get_String(section, "RObjHSV", "", hsv_text, 255);
	if (strlen(hsv_text) != 0) {
		String_To_Value(hsv_text, &robj_hsv);
	}
	float effect_scale = robj_scale * scale;
	Vector3 hsv = robj_hsv + hsv_shift;
	float start_delay = ini->Get_Float(section, "StartDelay", 0.0f);
	if (start_delay < 0.0f) {
		start_delay = 0.0f;
	}
	start_time += (int)(start_delay * 1000.0f);
	int effect_class = ini->Get_List_Index(section, "EffectClass", -1, Effect_Class_Names);
	char string[256];
	if ((duration == 0 || check_infinite) && (ini->Get_String(section, "Duration", "", string, 254), strcmp(string, "INFINITE") == 0)) {
		duration = (unsigned)-1;
	} else if (duration == 0) {
		if (linked_desc_id < 0) {
			float f_client_duration = ini->Get_Float(section, "Duration", 0.0f);





























			FAIL_IF(f_client_duration <= 0.0f) { Message_Error("A/V Effects", "", __FILE__, __LINE__, "Client & server duration are 0 for effect %d", desc_id); f_client_duration = 1.0f; }
			duration = f_client_duration * 1000.0f;
			if (effect_class == 3) {
				duration = duration * inv_speedup;
			}
		} else {
			float delay = 0.0f;
			int linked_class;
			for (;;) {
				sprintf(string, "EFFECT-%d", linked_desc_id);
				linked_class = ini->Get_List_Index(string, "EffectClass", -1, Effect_Class_Names);
				delay += ini->Get_Float(string, "StartDelay", 0.0f);
				bool use_start_link = ini->Get_Bool(string, "DurationLinkedEffectUseStartLink", false);
				bool use_next_link = ini->Get_Bool(string, "DurationLinkedEffectUseNextLink", false);
				int start_link = ini->Get_Int(string, "StartLinkID", -1);
				int next_link = ini->Get_Int(string, "NextLinkID", -1);
				if (use_start_link && start_link >= 0) {
					delay += ini->Get_Float(string, "StartLinkDelay", 0.0f);
					linked_desc_id = start_link;
				} else if (use_next_link && next_link >= 0) {
					float link_duration = ini->Get_Float(string, "Duration", 0.0f);
					if (linked_class == 3) {
						link_duration *= inv_speedup;
					}
					delay += link_duration;
					linked_desc_id = next_link;
				} else {
					break;
				}
			}
			float f_client_duration = ini->Get_Float(string, "Duration", 0.0f);







			FAIL_IF(f_client_duration <= 0.0f) { Message_Error("A/V Effects", "", __FILE__, __LINE__, "Both server duration for effect %d and client duration of it's linked effect %d are 0", desc_id, linked_desc_id); f_client_duration = 1.0f; }
			duration = f_client_duration * 1000.0f;
			if (linked_class == 3) {
				duration = duration * inv_speedup;
			}
			start_time += (int)(delay * 1000.0f);
		}
	}
	float cycle = ini->Get_Float(section, "CycleTime", 0.0f);
	if (effect_class == 3) {
		cycle *= inv_speedup;
	}
	unsigned cycle_time = cycle * 1000.0f;
	EffectClass *effect;
	switch (effect_class) {
		case 0:
			effect = Create_Look_At_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 1:
			effect = Create_RObj_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 2:
			effect = Create_Warp_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 3:
			effect = Create_Line_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv, speedup);
			break;
		case 4:
			effect = Create_Straight_Seek_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 5:
			effect = Create_Spiral_Seek_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 6:
			effect = Create_Spline_Seek_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 7:
			effect = Create_Linear_Seek_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 8:
			effect = Create_Sound_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 9:
			effect = Create_Pass_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 10:
			effect = Create_Attach_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 11:
			effect = Create_Render_State_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 12:
			effect = Create_Particle_Jet_Effect(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		default:
			effect = NULL;
			break;
	}
	if (effect) {
		effect->Scale = scale;
		effect->HSVShift = hsv_shift;
		effect->Speedup = speedup;
		bool pass_duration = ini->Get_Bool(section, "PassDurationToStartLink", false);
		bool offset_duration = ini->Get_Bool(section, "OffsetDurationPassedToStartLink", false);
		effect->Set_Flag(0x20, pass_duration);
		effect->Set_Flag(0x40, offset_duration);
		effect->StartLinkID = ini->Get_Int(section, "StartLinkID", -1);
		effect->NextLinkID = ini->Get_Int(section, "NextLinkID", -1);
		unsigned start_link_delay = ini->Get_Float(section, "StartLinkDelay", 0.0f) * 1000.0f;
		if (effect_class == 3) {
			start_link_delay = start_link_delay * inv_speedup;
		}
		effect->StartLinkDelay = start_link_delay;
		ini->Get_String(section, "SFX", "", string, 256);
		if (string[0] != '\0') {
			float min_time = ini->Get_Float(section, "TriggerSFXMinElapsedTime", 1.0f);
			float max_time = ini->Get_Float(section, "TriggerSFXMaxElapsedTime", 1.0f);
			float radius = ini->Get_Float(section, "TriggerSFXRadius", -1.0f);
			int min_ms = min_time * 1000.0f;
			int max_ms = max_time * 1000.0f;
			bool sfx_2d = ini->Get_Bool(section, "SFX2D", false);
			effect->Set_SFX(string, sfx_2d, radius, min_ms, max_ms);
		}
		if (effect->As_Unary_Effect()) {
			if (ini->Is_Present(section, "TrackSource")) {
				effect->Set_Flag(0x80, ini->Get_Bool(section, "TrackSource", false));
			}
			effect->Set_Flag(0x100, duration == (unsigned)-1 || ini->Get_Bool(section, "GoAwayWhenSourceDoes", false));
		} else if (effect->As_Binary_Effect()) {
			if (ini->Is_Present(section, "TrackSource")) {
				effect->Set_Flag(0x80, ini->Get_Bool(section, "TrackSource", false));
			}
			if (ini->Is_Present(section, "TrackTarget")) {
				effect->Set_Flag(0x100, ini->Get_Bool(section, "TrackTarget", false));
			}
			effect->Set_Flag(0x200, duration == (unsigned)-1 || ini->Get_Bool(section, "GoAwayWhenSourceDoes", false));
			effect->Set_Flag(0x400, duration == (unsigned)-1 || ini->Get_Bool(section, "GoAwayWhenTargetDoes", false));
			effect->Set_Flag(0x800, ini->Get_Bool(section, "UnaryStartLinkToTarget", false));
			effect->Set_Flag(0x1000, ini->Get_Bool(section, "UnaryNextLinkToTarget", false));
		}
	} else {

























































		G_ASSERT(0);
		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Failed to create effect %d", desc_id);
	}
	return(effect);
}

// 0x6EA550
INIClass *Get_Effect_INI()	// NAME 2 builder: order-fit, provisional; was Unknown_6EA550 (eff_o.h has the grounds)
{
	static INIClass ini;
	if (!ini.Is_Loaded()) {
		ini.Load("effect.ini");
	}
	return(&ini);
}






// 0x6EA5E0
EffectClass *Create_Look_At_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool scale_to_radius = ini->Get_Bool(section, "ScaleToRadius", false);
	bool source_based = ini->Get_Bool(section, "SourceBased", false);
	bool target_center_to_point = ini->Get_Bool(section, "TargetCenterToPoint", false);
	bool next_link_to_robj = ini->Get_Bool(section, "UnaryNextLinkToRObj", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	RObjLookAtEffectClass *effect = new RObjLookAtEffectClass(client, id, start_time, duration, cycle_time, robj);
	effect->Set_Flag(0x10000, scale_to_radius);
	effect->Set_Flag(0x20000, source_based);
	effect->Set_Flag(0x40000, target_center_to_point);
	effect->Set_Flag(0x4000, next_link_to_robj);
	effect->Set_Flag(0x8000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}







// 0x6EA830
EffectClass *Create_RObj_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool scale_to_radius = ini->Get_Bool(section, "ScaleToRadius", false);
	bool in_front_of_object = ini->Get_Bool(section, "InFrontOfObject", false);
	bool face_camera = ini->Get_Bool(section, "FaceCamera", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	RObjEffectClass *effect = new RObjEffectClass(client, id, start_time, duration, cycle_time, robj);
	effect->Set_Flag(0x200, scale_to_radius);
	effect->Set_Flag(0x400, in_front_of_object);
	effect->Set_Flag(0x800, face_camera);
	effect->Set_Flag(0x1000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}







// 0x6EAA40
EffectClass *Create_Warp_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool scale_to_radius = ini->Get_Bool(section, "ScaleToRadius", false);
	bool in_front_of_object = ini->Get_Bool(section, "InFrontOfObject", false);
	bool face_camera = ini->Get_Bool(section, "FaceCamera", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	WarpEffectClass *effect = new WarpEffectClass(client, id, start_time, duration, cycle_time, robj);
	effect->Set_Flag(0x200, scale_to_radius);
	effect->Set_Flag(0x400, in_front_of_object);
	effect->Set_Flag(0x800, face_camera);
	effect->Set_Flag(0x1000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}







// 0x6EAC50
EffectClass *Create_Line_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv, float speedup)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	LineEffectClass *effect = NULL;
	if (robj->Class_ID() == RenderObjClass::CLASSID_SEGLINE) {
		bool invert_grow = ini->Get_Bool(section, "InvertGrow", false);
		bool invert_shrink = ini->Get_Bool(section, "InvertShrink", false);
		float start_offset = ini->Get_Float(section, "StartOffset", 0.0f) * scale;
		float end_offset = ini->Get_Float(section, "EndOffset", 0.0f) * scale;
		int grow_time = WWMath::Max(ini->Get_Float(section, "GrowTime", 0.0f), 0.0f) * 1000.0f;
		int shrink_time = WWMath::Max(ini->Get_Float(section, "ShrinkTime", 0.0f), 0.0f) * 1000.0f;
		float grow_accel = ini->Get_Float(section, "GrowAccelFactor", 0.0f);
		float shrink_accel = ini->Get_Float(section, "ShrinkAccelFactor", 0.0f);
		float tiling_min_length = ini->Get_Float(section, "TilingMinLength", 0.0f);
		((SegmentedLineClass *)robj)->Set_UV_Offset_Rate(speedup * ((SegmentedLineClass *)robj)->Get_UV_Offset_Rate());
		effect = new LineEffectClass(client, id, start_time, duration, cycle_time, (SegmentedLineClass *)robj, start_offset, end_offset, grow_time, shrink_time, grow_accel, shrink_accel, tiling_min_length);
		effect->Set_Flag(0x4000, invert_grow);
		effect->Set_Flag(0x8000, invert_shrink);
		robj->Release_Ref();
	} else {











		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Base asset for line effect %d isn't a line", section);
	}
	return(effect);
}



// 0x6EAFA0
EffectClass *Create_Straight_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool next_link_to_robj = ini->Get_Bool(section, "UnaryNextLinkToRObj", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	StraightSeekEffectClass *effect = new StraightSeekEffectClass(client, id, start_time, duration, cycle_time, robj);
	effect->Set_Flag(0x4000, next_link_to_robj);
	effect->Set_Flag(0x8000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}







// 0x6EB150 (the spin rate's 2 pi / 1000 as a statement of its own: the client loads ResetMappers before the fmul)
EffectClass *Create_Spiral_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool next_link_to_robj = ini->Get_Bool(section, "UnaryNextLinkToRObj", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	float radius = ini->Get_Float(section, "SpiralRadius", 0.0f);
	float spin_rate = ini->Get_Float(section, "SpiralSpinRate", 0.0f);
	spin_rate *= WWMATH_PI * 2.0f / 1000.0f;
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	SpiralSeekEffectClass *effect = new SpiralSeekEffectClass(client, id, start_time, duration, cycle_time, robj, radius, spin_rate);
	effect->Set_Flag(0x4000, next_link_to_robj);
	effect->Set_Flag(0x8000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}











// 0x6EB330
EffectClass *Create_Spline_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool one_change = ini->Get_Bool(section, "OneChange", false);
	bool next_link_to_robj = ini->Get_Bool(section, "UnaryNextLinkToRObj", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	float distance = ini->Get_Float(section, "Distance", 0.0f);
	int change_time = WWMath::Clamp(ini->Get_Float(section, "ChangeTime", 0.0f), 0.0f, 4000000.0f) * 1000.0f;
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	SplineRandomSeekEffectClass *effect = new SplineRandomSeekEffectClass(client, id, start_time, duration, cycle_time, robj, change_time, distance);
	effect->Set_Flag(0x10000, one_change);
	effect->Set_Flag(0x4000, next_link_to_robj);
	effect->Set_Flag(0x8000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}













// 0x6EB590
EffectClass *Create_Linear_Seek_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	bool one_change = ini->Get_Bool(section, "OneChange", false);
	bool next_link_to_robj = ini->Get_Bool(section, "UnaryNextLinkToRObj", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	float distance = ini->Get_Float(section, "Distance", 0.0f);
	int change_time = WWMath::Clamp(ini->Get_Float(section, "ChangeTime", 0.0f), 0.0f, 4000000.0f) * 1000.0f;
	int time_to_change = WWMath::Clamp(ini->Get_Float(section, "TimeToChange", 0.0f), 0.0f, 4000000.0f) * 1000.0f;
	if (reset_mappers) {
		Unknown_496AE0(robj, 0);
	}
	LinearRandomSeekEffectClass *effect = new LinearRandomSeekEffectClass(client, id, start_time, duration, cycle_time, robj, change_time, time_to_change, distance);
	effect->Set_Flag(0x10000, one_change);
	effect->Set_Flag(0x4000, next_link_to_robj);
	effect->Set_Flag(0x8000, reset_mappers);
	robj->Release_Ref();
	return(effect);
}

// 0x6EB850
EffectClass *Create_Sound_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	return(new SoundEffectClass(client, id, start_time, duration, cycle_time));
}

// 0x6EB9B0 (the pass effect's helper; its declarations first)
#include "assetmgr.h"
#include "point.h"
#include "mesh.h"
#include "meshmdl.h"
#include "matpass.h"
#include "vertmaterial.h"
#include "texture.h"
#include "vector2.h"
// E&B's asset manager (as co.cpp declares it): its first own slot makes a model at a scale and HSV shift
#include "..\shared\enbassetmgr.h"





#include "eff_pass.h"

static char *ProjectionAxisNames[] = {"X", "Y", "Z", NULL};	// 0xB92E68: effect.ini's Projection0Axis / Projection1Axis values  // NAME 3 agree qwen+sonnet; was Unknown_B92E68: neutral (D10)
EffectClass *Create_Pass_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	RefCountPtr<MaterialPassClass> pass;
	char swatch[252];
	ini->Get_String(section, "Swatch", "", swatch, sizeof(swatch) - 1);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	bool hide_base_mesh = ini->Get_Bool(section, "HideBaseMesh", false);
	bool projection0 = ini->Is_Present(section, "Projection0Axis");
	bool projection1 = ini->Is_Present(section, "Projection1Axis");
	if (swatch[0] != '\0') {
		char filename[256];
		sprintf(filename, "%s.w3d", swatch);
		RenderObjClass *robj = AssetManager->Create_Render_Obj(swatch, 1.0f, hsv);	// NAME 1 neutral [robj 1]: a filler kept (the swatch model)
		if (robj == NULL) {
			AssetManager->Load_3D_Assets(filename);
			robj = AssetManager->Create_Render_Obj(swatch, 1.0f, hsv);
		}
		if (robj) {
			if (robj->Class_ID() == RenderObjClass::CLASSID_MESH) {
				MeshModelClass *model = ((MeshClass *)robj)->Peek_Model();
				pass = Create_NEW(new MaterialPassClass);
				pass->Set_Texture(model->Peek_Single_Texture(0, 0), 0);
				pass->Set_Texture(model->Peek_Single_Texture(0, 1), 1);
				pass->Set_Shader(model->Get_Single_Shader(0));
				if (!reset_mappers && !projection0 && !projection1) {
					pass->Set_Material(model->Peek_Single_Material(0));
				} else {
					VertexMaterialClass *source = model->Peek_Single_Material(0);
					VertexMaterialClass *material = new VertexMaterialClass;
					*material = *source;
					pass->Set_Material(material);
					material->Release_Ref();
				}
				pass->Enable_On_Translucent_Meshes(false);
			} else {











				G_ASSERT(0);
				Message_Error("A/V Effects", "", __FILE__, __LINE__, "Swatch %s for PassEffect %d is not a mesh!", swatch, section);
			}
			robj->Release_Ref();
		} else {


			G_ASSERT(0);
			Message_Error("A/V Effects", "", __FILE__, __LINE__, "Could not create swatch %s from file %s for PassEffect %d", swatch, filename, section);
		}
	} else {

		G_ASSERT(0);
		Message_Error("A/V Effects", "", __FILE__, __LINE__, "No Swatch specified in effect.ini for PassEffect %d", section);
	}
	if (!pass) {
		pass = Create_NEW(new MaterialPassClass);
		TextureClass *texture = AssetManager->Get_Texture("missingtexture.tga");
		pass->Set_Texture(texture, 0);
		texture->Release_Ref();
		pass->Set_Shader(ShaderClass::_PresetOpaqueShader);
		VertexMaterialClass *material = VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_NODIFFUSE);
		if (reset_mappers || projection0 || projection1) {
			VertexMaterialClass *copy = new VertexMaterialClass;
			*copy = *material;
			material->Release_Ref();
			material = copy;
		}
		pass->Set_Material(material);
		material->Release_Ref();
	}
	PassEffectClass *effect = new PassEffectClass(client, id, start_time, duration, cycle_time, pass, projection0, projection1);
	effect->Set_Flag(0x200, hide_base_mesh);
	effect->Set_Flag(0x400, reset_mappers);
	if (projection0) {
		int axis = ini->Get_List_Index(section, "Projection0Axis", 0, ProjectionAxisNames);
		effect->Set_Flag(0x800, axis == 1);
		effect->Set_Flag(0x1000, axis == 2);
		Vector2 projection_scale(0.0f, 0.0f);
		if (ini->Is_Present(section, "Projection0WorldScale")) {
			effect->Set_Flag(0x2000, true);
			projection_scale.X = ini->Get_Float(section, "Projection0WorldScale", 1.0f);
		} else if (ini->Is_Present(section, "Projection0BoxScale")) {
			effect->Set_Flag(0x4000, true);
			TPoint2D<float> box = ini->Get_Point(section, "Projection0BoxScale", TPoint2D<float>(1.0f, 1.0f));
			projection_scale.X = (box.X != 0.0f) ? 1.0f / box.X : 0.0f;
			projection_scale.Y = (box.Y != 0.0f) ? 1.0f / box.Y : 0.0f;
		} else {
			float cylinder = ini->Get_Float(section, "Projection0CylinderScale", 1.0f);
			projection_scale.X = (cylinder != 0.0f) ? 1.0f / cylinder : 0.0f;
		}
		effect->Set_Projection_Scale(projection_scale, 0);
	}
	if (projection1) {
		int axis = ini->Get_List_Index(section, "Projection1Axis", 0, ProjectionAxisNames);
		effect->Set_Flag(0x8000, axis == 1);
		effect->Set_Flag(0x10000, axis == 2);
		Vector2 projection_scale(0.0f, 0.0f);
		if (ini->Is_Present(section, "Projection1WorldScale")) {
			effect->Set_Flag(0x20000, true);
			projection_scale.X = ini->Get_Float(section, "Projection1WorldScale", 1.0f);
		} else if (ini->Is_Present(section, "Projection1BoxScale")) {
			effect->Set_Flag(0x40000, true);
			TPoint2D<float> box = ini->Get_Point(section, "Projection1BoxScale", TPoint2D<float>(1.0f, 1.0f));
			projection_scale.X = (box.X != 0.0f) ? 1.0f / box.X : 0.0f;
			projection_scale.Y = (box.Y != 0.0f) ? 1.0f / box.Y : 0.0f;
		} else {
			float cylinder = ini->Get_Float(section, "Projection1CylinderScale", 1.0f);
			projection_scale.X = (cylinder != 0.0f) ? 1.0f / cylinder : 0.0f;
		}
		effect->Set_Projection_Scale(projection_scale, 1);
	}
	return(effect);
}





















// 0x6EC570
EffectClass *Create_Attach_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RefCountPtr<RenderObjClass> robj = Create_Get(ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv));	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	char bone_prefix[256];
	ini->Get_String(section, "BoneNamePrefix", "", bone_prefix, 254);
	bool hide_as_other_objects = ini->Get_Bool(section, "HideAsOtherObjects", false);
	bool reset_mappers = ini->Get_Bool(section, "ResetMappers", false);
	if (reset_mappers) {
		Unknown_496AE0(robj.Peek(), 0);
	}
	AttachEffectClass *effect = new AttachEffectClass(client, id, start_time, duration, cycle_time, robj, bone_prefix);
	effect->Set_Flag(0x200, hide_as_other_objects);
	effect->Set_Flag(0x400, reset_mappers);
	return(effect);
}

// 0x6EC7D0
EffectClass *Create_Render_State_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int render_state = ini->Get_Int(section, "RenderStateID", -1);
	char *actions[] = { "Activate", "Deactivate", "Linger", "Ramp", "ActivateNextStateOnce", NULL };
	int action = ini->Get_List_Index(section, "ActionType", -1, actions);
	int action_time = ini->Get_Float(section, "ActionTime", 1.0f) * 1000.0f;
	bool force = ini->Get_Bool(section, "ForceReactivate", false);
	RenderStateEffectClass *effect = new RenderStateEffectClass(client, id, start_time, duration, cycle_time, render_state, action, action_time);
	effect->Set_Flag(0x200, force);
	return(effect);
}
























// 0x6EC950
EffectClass *Create_Particle_Jet_Effect(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 2 builder: the EffectClass name effect.ini gives it
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Create_Base_Asset_Model(base_asset, client, scale, hsv);	// NAME 2 builder
	FAIL_IF(!robj) return(NULL);
	ParticleJetEffectClass *effect = NULL;
	if (robj->Class_ID() == RenderObjClass::CLASSID_PARTICLEEMITTER) {
		bool invert = ini->Get_Bool(section, "Invert", false);
		float min_lifetime = ini->Get_Float(section, "MinLifetime", -1.0f);
		effect = new ParticleJetEffectClass(client, id, start_time, duration, cycle_time, robj, min_lifetime);
		effect->Set_Flag(0x4000, invert);
		robj->Release_Ref();
	} else {




		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Base asset for particle jet effect %d isn't a particle emitter", section);
	}
	return(effect);
}

/*
**	Reconstruction notes (EF1, 2026-10-28)
**
**	The window: eff_line.cpp's <string> guarded static ends at 0x6E66E0; the base's constructor
**	0x6E6710 is this file's first function. The base's slots +0x10 / +0x14 are inline in eff_o.h
**	(their copies 0x6E5420 / 0x6E4860 sit in eff_line.cpp's and eff_attach.cpp's windows), the
**	empty slots +0x04 / +0x18 / +0x1C / +0x20 are here. Delete_Effect is called directly by
**	SpaceClientClass (Shutdown, Process_AI) and inlined here, so it comes before the destructor. Slot +0x0C
**	tests flag 0x20 as (bool) (shr 5 / test 1; the plain bitfield test is a test byte).
*/
