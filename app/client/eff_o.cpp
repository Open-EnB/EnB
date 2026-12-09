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
static inline int Unknown_Time(const ClientClass *client) { return(client->CurrentTime); }	// NAME 1 [Unknown_Time]: neutral (D10): the client clock as the link calls read it (evaluated before the other arguments)

// 0x6E6710
EffectClass::EffectClass(ClientClass *client, int id, unsigned start_time, unsigned duration, unsigned cycle_time) :
	Client(client),
	StartTime(start_time),
	CycleTime(cycle_time),
	ID(id),
	Unknown34(NULL),
	Sound(NULL),
	Unknown3C(0),
	Unknown40(0),
	Unknown44(0),
	Unknown48(0),
	Scene(NULL),
	Camera(NULL),
	StartLinkID(-1),
	NextLinkID(-1),
	StartLink(NULL),
	NextLink(NULL),
	Unknown64(0),
	Scale(1.0f),
	HSVShift(0, 0, 0),
	Speedup(1.0f),
	Flags(0)
{
	Unknown_6E6F90(duration);
	Node.Set(this);
	Flag.State = 0;
}

// 0x6E6850
void EffectClass::Unknown_04(int)
{
}

// 0x6E6870
Vector3 EffectClass::Unknown_08(const Vector3 &)
{
	return(Vector3(0, 0, 0));
}

// 0x6E68A0
void EffectClass::Unknown_18()
{
}

// 0x6E68C0
void EffectClass::Unknown_1C()
{
}

// 0x6E68E0
void EffectClass::Unknown_20()
{
}

// 0x6E6930
EffectClass::~EffectClass()
{
	REF_PTR_RELEASE(Scene);
	REF_PTR_RELEASE(Camera);
	if (Unknown34) {
		delete [] Unknown34;
		Unknown34 = NULL;
	}
	if (StartLink) {
		Unknown_6E6A90(StartLink);
	}
	if (NextLink) {
		Unknown_6E6A90(NextLink);
	}
}

// 0x6E6A90
void Unknown_6E6A90(EffectClass *effect)	// NAME 1 [effect 2]: neutral (D10)
{
	if (effect->Flag.State == 1) {
		effect->Unknown_6E7330();
		effect->Unknown_20();
	}
	delete effect;
}

















// 0x6E6AD0
bool EffectClass::Unknown_6E6AD0()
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
			if (!(bool)Flag.Unknown3) {
				Play_SFX();
			}
			Unknown_18();
			Unknown_6E6FE0();
		case 1:
			if (Duration != (unsigned)-1 && (done = (Client->CurrentTime - StartTime - Duration < 0x80000000)) != false) {
				Flag.State = 2;
				Unknown_20();
				if (NextLinkID >= 0) {
					NextLink = Unknown_6E9490(NextLinkID, 0, 0, Unknown_Time(Client), Client, Scale, HSVShift, Speedup, -1, false);
					Unknown_24(1);
				}
				Unknown_6E7330();
			} else {
				Unknown_1C();
				if ((bool)Flag.Unknown3) {
					Vector3 camera = Camera->Get_Position();
					if ((Unknown_08(camera) - camera).Length2() <= Unknown3C && Client->CurrentTime - Unknown48 < 0x80000000) {
						Play_SFX();
						int delay = TheRandom(Unknown40, Unknown44);
						Unknown48 = Client->CurrentTime + delay;
					}
				}
				if (Sound) {
					Sound3DClass *sound = Sound->As_Sound3DClass();
					if (sound) {
						sound->Set_Position(Unknown_08(Camera->Get_Position()));
					}
				}
				break;
			}
		case 2:
			done = true;
			if (NextLink && !NextLink->Unknown_6E6AD0()) {
				Unknown_6E6A90(NextLink);
				NextLink = NULL;
			}
			break;
	}
	if (StartLink && !StartLink->Unknown_6E6AD0()) {
		Unknown_6E6A90(StartLink);
		StartLink = NULL;
	}
	return(!done || StartLink || NextLink);
}

// 0x6E6E30
void EffectClass::Unknown_6E6E30()
{
	unsigned elapsed = Client->CurrentTime - StartTime;
	if (elapsed < 0x80000000) {
		Unknown_6E6F90(elapsed);
	} else {
		Unknown_6E6F90(0);
	}
	Set_Flag(4, true);
	if (StartLink) {
		StartLink->Unknown_6E6E30();
	}
	if (NextLink) {
		NextLink->Unknown_6E6E30();
	}
}

// 0x6E6ED0
void EffectClass::Set_Camera(CameraClass *camera)
{
	// (Add_Effect's camera, or the linking effect's own: 0x6E78A0)
	REF_PTR_SET(Camera, camera);
}

// 0x6E6F10
void EffectClass::Unknown_0C(unsigned duration)
{
	Unknown_6E6F90(duration);
	if (StartLink && (bool)Flag.Unknown5) {
		StartLink->Unknown_0C(duration);
	}
}
void EffectClass::Unknown_6E6F90(unsigned duration) { if (CycleTime == 0 || duration == (unsigned)-1) { Duration = duration; } else if (duration == 0) { Duration = CycleTime; } else { Duration = (duration / CycleTime) * CycleTime; if (duration > Duration) { Duration += CycleTime; } } }	// 0x6E6F90	// NAME 1 neutral [duration 2]: sets Duration from it
// 0x6E6FE0
void EffectClass::Unknown_6E6FE0()
{
	if (StartLinkID >= 0) {
		int start = Unknown_Time(Client) + Unknown64;
		unsigned duration = 0;
		if ((bool)Flag.Unknown5) {
			duration = Duration;
			if (!(bool)Flag.Unknown6) {
				if (duration > (unsigned)Unknown64) {
					duration -= Unknown64;
				} else {
					duration = 0;
				}
			}
		}
		StartLink = Unknown_6E9490(StartLinkID, 0, duration, start, Client, Scale, HSVShift, Speedup, -1, false);
		Unknown_24(0);
	}
}

// 0x6E7080
void EffectClass::Unknown_6E7080()
{
	if (NextLinkID >= 0) {
		NextLink = Unknown_6E9490(NextLinkID, 0, 0, Unknown_Time(Client), Client, Scale, HSVShift, Speedup, -1, false);
		Unknown_24(1);
	}
}

// 0x6E70F0
void EffectClass::Play_SFX()
{
	if (Client->Unknown_1C()) {
		return;
	}
	Unknown_6E7330();
	if (Unknown34 && *Unknown34) {
		if (!(bool)Flag.Unknown4) {
			Sound = SoundLibrary::Play_3D_Sound(Unknown34, Matrix3D(true), 0, 1.0f);
		} else {
			Sound = SoundLibrary::Play_2D_Sound(Unknown34, 0);
		}
	}
	if (Sound) {
		Sound3DClass *sound = Sound->As_Sound3DClass();
		if (sound) {
			sound->Set_Position(Unknown_08(Camera->Get_Position()));
			sound->Add_To_Scene(true);
		} else {
			Sound->Play(true);
		}
	}
}

// 0x6E7260
void EffectClass::Unknown_6E7260()
{
	Vector3 camera = Camera->Get_Position();
	if ((Unknown_08(camera) - camera).Length2() <= Unknown3C && Client->CurrentTime - Unknown48 < 0x80000000) {
		Play_SFX();
		int delay = TheRandom(Unknown40, Unknown44);
		Unknown48 = Client->CurrentTime + delay;
	}
}

// 0x6E7330
void EffectClass::Unknown_6E7330()
{
	if (Sound) {
		if (Sound->Get_Loop_Count() == 0) {
			Sound3DClass *sound = Sound->As_Sound3DClass();
			if (sound) {
				if (Camera) {
					sound->Set_Position(Unknown_08(Camera->Get_Position()));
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
void EffectClass::Unknown_6E73F0(const char *name, bool sfx_2d, float radius, int min_time, int max_time)
{
	Unknown_6E7330();
	if (Unknown34) {
		delete [] Unknown34;
	}
	Unknown34 = nstrdup(name);
	if (radius >= 0.0f) {
		Set_Flag(8, true);
		Unknown3C = radius * radius;
		Unknown40 = min_time;
		Unknown44 = max_time;
		Unknown48 = Client->CurrentTime;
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
			Unknown_20();
			REF_PTR_SET(Scene, scene);
			Unknown_18();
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
			Unknown_6E6E30();
		}
	}
}





























































































// 0x6E7770
void UnaryEffectClass::Set_Source_Object_ID(int game_id)
{
	SourceObject = Client->Find_Object(game_id);
	if (SourceObject) {
		Unknown_73FDB0(&SourceNode, SourceObject);
		Unknown_6E7AA0();
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Source_Object_ID couldn't find the object!");
	Flag.State = 2;
	Unknown_20();
	Unknown_6E7330();
}

// 0x6E7810
void UnaryEffectClass::Unknown_6E7810(int game_id, const LegoBoneNameClass &lego)  // NAME 1 neutral
{
	SourceLego = lego;
	Set_Source_Object_ID(game_id);
}

// 0x6E7850
void UnaryEffectClass::Unknown_18()
{
	if (SourceObject) {
		Unknown_6E7AA0();
	}
}

// 0x6E7870
void UnaryEffectClass::Unknown_1C()
{
	if (SourceObject && (bool)Flag.Unknown7) {
		Unknown_6E7AA0();
	}
}
















// 0x6E78A0
void UnaryEffectClass::Unknown_24(int next)
{
	EffectClass *link = (next == 0) ? StartLink : NextLink;
	if (link) {
		link->Set_Scene(Scene);
		link->Set_Camera(Camera);
		if ((bool)Flag.Unknown2) {
			link->Unknown_6E6E30();
		}
		UnaryEffectClass *unary = link->As_Unary_Effect();
		if (unary) {
			if (SourceObject) {
				if (!SourceLego.Is_Empty()) {
					unary->Unknown_6E7810(SourceObject->Get_Game_ID(), SourceLego);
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
void UnaryEffectClass::Unknown_6E7AA0()
{


	FAIL_IF(!SourceObject) return;
	if (SourceLego.Is_Empty()) {
		SourceTransform = SourceObject->Get_World_Transform();
	} else {
		LegoBoneNameClass lego(SourceLego);  // NAME 2 builder
		lego.Push_Back(std::string("EMITTER"));
		SourceTransform = SourceObject->Unknown_6FED80(lego);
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
			Unknown_6E6E30();
		}
	} else if ((DataNode<UnknownAF0DD0Class *> *)arg == &TargetNode) {
		TargetObject = NULL;
		if (Is_Flag_Set(10)) {
			Unknown_6E6E30();
		}
	}
}

























// 0x6E80D0
void BinaryEffectClass::Set_Source_Object_ID(int game_id)
{
	SourceObject = Client->Find_Object(game_id);
	if (SourceObject) {
		Unknown_73FDB0(&SourceNode, SourceObject);
		Unknown_6E8F80();
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Source_Object_ID couldn't find the object!");
	Flag.State = 2;
	Unknown_20();
	Unknown_6E7330();
}

// 0x6E8170
void BinaryEffectClass::Unknown_2C(int game_id, const LegoBoneNameClass &lego)  // NAME 1 neutral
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
		TargetPosition = TargetObject->Unknown_24() + TargetOffset;
		return;
	}
	Message_Error("A/V Effects", "", __FILE__, __LINE__, "Set_Target_Object_ID couldn't find the object!");
	Flag.State = 2;
	Unknown_20();
	Unknown_6E7330();
}

// 0x6E82A0
void BinaryEffectClass::Unknown_6E82A0(short unknown36, short unknown34, Vector3 target_offset)
{
	if (TargetObject) {
		if (unknown34 == 0) {
			Matrix3D inverse;
			TargetObject->Get_World_Transform().Get_Inverse(inverse);
			TargetOffset.X = Vector3::Dot_Product(inverse.Get_X_Vector(), target_offset);
			TargetOffset.Y = Vector3::Dot_Product(inverse.Get_Y_Vector(), target_offset);
			TargetOffset.Z = Vector3::Dot_Product(inverse.Get_Z_Vector(), target_offset);
			return;
		}
		Vector3 delta;
		if (SourceObject == NULL) {
			delta = TargetObject->Unknown_24() - SourcePosition;
		} else {
			delta = TargetObject->Unknown_24() - SourceObject->Unknown_24();
		}
		float spread = WWMath::Sqrt(delta.Length2()) * 0.005f;
		Vector3 dir = delta;
		dir.Normalize();
		Vector3 right = Vector3::Cross_Product(Vector3(0.0f, 0.0f, 1.0f), dir);
		Vector3 up = Vector3::Cross_Product(dir, right);
		Matrix3D tm(dir, right, up, TargetObject->Unknown_24());
		tm.Rotate_X(DEG_TO_RAD(unknown36));
		TargetOffset.X = tm[0][2]; TargetOffset.Y = tm[1][2]; TargetOffset.Z = tm[2][2];
		float scale = (unknown34 < 0) ? -unknown34 : unknown34 * spread + TargetObject->Get_Radius() * 0.67f;
		TargetOffset *= scale;
		target_offset = (delta + TargetOffset) * 1.25f;
		if (SourceObject == NULL) {
			TargetOffset = (SourcePosition + target_offset) - TargetObject->Unknown_24();
		} else {
			TargetOffset = (SourceObject->Unknown_24() + target_offset) - TargetObject->Unknown_24();
		}
	}
}

// 0x6E87C0
void BinaryEffectClass::Unknown_6E87C0(const Vector3 &offset)
{
	TargetOffset = offset;
}

// 0x6E8800
void BinaryEffectClass::Unknown_18()
{
	if (SourceObject) {
		Unknown_6E8F80();
	}
	if (TargetObject) {
		TargetPosition = TargetObject->Unknown_24() + TargetOffset;
	}
}


// 0x6E8890
void BinaryEffectClass::Unknown_1C()
{
	if (SourceObject && (bool)Flag.Unknown7) {
		Unknown_6E8F80();
	}
	if (TargetObject && (bool)Flag.Unknown8) {
		TargetPosition = TargetObject->Unknown_24() + TargetOffset;
	}
	if ((bool)Flag.Unknown13 && TargetObject) {
		SphereClass sphere(TargetObject->Unknown_24(), TargetObject->Get_Radius());
		LineSegClass line(SourcePosition, TargetPosition);
		CastResultStruct result;
		if (CollisionMath::Collide(line, sphere, &result)) {
			line.Compute_Point(result.Fraction, &TargetPosition);
		}
	}
}







































// 0x6E8B60
void BinaryEffectClass::Unknown_24(int next)
{
	EffectClass *link = (next == 0) ? StartLink : NextLink;
	if (link) {
		link->Set_Scene(Scene);
		link->Set_Camera(Camera);
		if ((bool)Flag.Unknown2) {
			link->Unknown_6E6E30();
		}
		BinaryEffectClass *binary = link->As_Binary_Effect();
		if (binary) {
			if (SourceObject) {
				if (!SourceLego.Is_Empty()) {
					binary->Unknown_2C(SourceObject->Get_Game_ID(), SourceLego);
				} else {
					binary->Set_Source_Object_ID(SourceObject->Get_Game_ID());
				}
			} else {
				binary->Unknown_30(SourcePosition);
			}
			if (TargetObject) {
				binary->Set_Target_Object_ID(TargetObject->Get_Game_ID());
			} else {
				binary->Unknown_38(TargetPosition);
			}
			binary->TargetOffset = TargetOffset;
			return;
		}
		UnaryEffectClass *unary = link->As_Unary_Effect();
		if (unary) {
			Unknown_3C(unary, next);
			return;
		}
		G_ASSERT(0);

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "Invalid effect %d (neither unary nor binary!)", (next == 0) ? StartLinkID : NextLinkID);
	}
}

// 0x6E8DD0
void BinaryEffectClass::Unknown_3C(UnaryEffectClass *unary, int next)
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
				unary->Unknown_6E7810(SourceObject->Get_Game_ID(), SourceLego);
			} else {
				unary->Set_Source_Object_ID(SourceObject->Get_Game_ID());
			}
			return;
		}
		unary->Set_Transform(Unknown_82ECB0(TargetPosition - SourcePosition, SourcePosition));
	}
}







// 0x6E8F80
void BinaryEffectClass::Unknown_6E8F80()
{
	FAIL_IF(!SourceObject) return;
	if (SourceLego.Is_Empty()) {
		SourcePosition = SourceObject->Unknown_24();
		return;
	}
	LegoBoneNameClass lego(SourceLego);  // NAME 2 builder
	lego.Push_Back(std::string("EMITTER"));
	SourcePosition = SourceObject->Unknown_6FED80(lego).Get_Translation();
}









// 0x6E9190
void BinaryEffectClass::Unknown_6E9190()
{
	FAIL_IF(!TargetObject) return;
	TargetPosition = TargetObject->Unknown_24() + TargetOffset;
}

// 0x6E9230
SoundEffectClass::SoundEffectClass(ClientClass *client, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time) :  // NAME 2 builder [client 2, id 1, start_time 2, duration 2, cycle_time 2]
	UnaryEffectClass(client, id, start_time, duration, cycle_time)
{
	Set_Flag(0x80, true);
}

// (0x6E9360, slot +0x08, is inline: eff_o.h)






























































// 0x6E9490
EffectClass *Unknown_6E9490(int desc_id, unsigned id, unsigned duration, unsigned start_time, ClientClass *client, float scale, const Vector3 &hsv_shift, float speedup, int linked_desc_id, bool unknown)
{
	FAIL_IF(speedup <= 0.0f) speedup = 1.0f;
	float inv_speedup = 1.0f / speedup;
	INIClass *ini = Unknown_6EA550();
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
	if ((duration == 0 || unknown) && (ini->Get_String(section, "Duration", "", string, 254), strcmp(string, "INFINITE") == 0)) {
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
			effect = Unknown_6EA5E0(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 1:
			effect = Unknown_6EA830(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 2:
			effect = Unknown_6EAA40(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 3:
			effect = Unknown_6EAC50(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv, speedup);
			break;
		case 4:
			effect = Unknown_6EAFA0(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 5:
			effect = Unknown_6EB150(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 6:
			effect = Unknown_6EB330(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 7:
			effect = Unknown_6EB590(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 8:
			effect = Unknown_6EB850(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 9:
			effect = Unknown_6EB9B0(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 10:
			effect = Unknown_6EC570(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 11:
			effect = Unknown_6EC7D0(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
			break;
		case 12:
			effect = Unknown_6EC950(ini, section, id, start_time, duration, cycle_time, client, effect_scale, hsv);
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
		effect->Unknown64 = start_link_delay;
		ini->Get_String(section, "SFX", "", string, 256);
		if (string[0] != '\0') {
			float min_time = ini->Get_Float(section, "TriggerSFXMinElapsedTime", 1.0f);
			float max_time = ini->Get_Float(section, "TriggerSFXMaxElapsedTime", 1.0f);
			float radius = ini->Get_Float(section, "TriggerSFXRadius", -1.0f);
			int min_ms = min_time * 1000.0f;
			int max_ms = max_time * 1000.0f;
			bool sfx_2d = ini->Get_Bool(section, "SFX2D", false);
			effect->Unknown_6E73F0(string, sfx_2d, radius, min_ms, max_ms);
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
INIClass *Unknown_6EA550()
{
	static INIClass ini;
	if (!ini.Is_Loaded()) {
		ini.Load("effect.ini");
	}
	return(&ini);
}






// 0x6EA5E0
EffectClass *Unknown_6EA5E0(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EA830(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EAA40(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EAC50(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv, float speedup)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EAFA0(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EB150(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EB330(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EB590(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
EffectClass *Unknown_6EB850(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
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
EffectClass *Unknown_6EB9B0(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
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
EffectClass *Unknown_6EC570(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RefCountPtr<RenderObjClass> robj = Create_Get(ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv));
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
EffectClass *Unknown_6EC7D0(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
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
EffectClass *Unknown_6EC950(INIClass *ini, const char *section, unsigned id, unsigned start_time, unsigned duration, unsigned cycle_time, ClientClass *client, float scale, const Vector3 &hsv)	// NAME 1 neutral: a placeholder kept (eff_o.h's declaration scores the parameters)
{
	int base_asset = ini->Get_Int(section, "BaseAssetID", -1);
	RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(base_asset, client, scale, hsv);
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
**	empty slots +0x04 / +0x18 / +0x1C / +0x20 are here. Unknown_6E6A90 is called directly by
**	SpaceClientClass (Shutdown, Process_AI) and inlined here, so it comes before the destructor. Slot +0x0C
**	tests flag 0x20 as (bool) (shr 5 / test 1; the plain bitfield test is a test byte).
*/
