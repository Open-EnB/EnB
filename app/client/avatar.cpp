#include "avatar.h"
#include "tutorial_manager.h"
#include "nstrdup.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\hanim.h"
#include "..\..\ww3d2\hmorphanim.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\ww3d2\mesh.h"
#include "..\..\ww3d2\meshmdl.h"
#include "..\..\ww3d2\htree.h"
#include "..\..\ww3d2\hlod.h"
#include "..\..\ww3d2\coltest.h"
#include "..\..\wwmath\castres.h"
#include "..\..\ww3d2\matinfo.h"
#include "..\..\ww3d2\vertmaterial.h"
#include "..\..\ww3d2\texture.h"
#include "..\..\ww3d2\mapper.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\audio\surfacetypes.h"
#include "..\shared\message.h"
#include "random.h"
#include "ini.h"
#include "nlp.h"
#include "env_map_manager.h"
#include "..\packets\pkcolorization.h"
#include "time_mgr.h"
#include "..\main\unknown_4441e0.h"
extern const float ANIMATION_BLEND_TIME;	// 0xB04494 (Play_Body_Animation's and 0x783620's; defined after 0x783B50's constants, the order of the object's .rdata)  // NAME 2 builder
// 0xB9CD28: the default skeletons by gender (0x781D10, 0x7826A0)
static const char *Unknown_B9CD28[2] = { "AMDEFAULTSKEL", "AFDEFAULTSKEL" };	// NAME 1 [Unknown_B9CD28]: neutral (D10)

// 0xB9CD30: the gender prefixes, 0xB9CD38 the race letters (0x77DA20, 0x783470)
static const char *Unknown_B9CD30[2] = { "AM", "AF" };	// NAME 1 [Unknown_B9CD30]: neutral (D10)
static const char *Unknown_B9CD38[3] = { "T", "J", "P" };	// NAME 1 [Unknown_B9CD38]: neutral (D10)

// 0xB9CD44: the eye sides (0x7804A0)
static const char *Unknown_B9CD44[2] = { "L", "R" };	// NAME 1 [Unknown_B9CD44]: neutral (D10)

#include "..\shared\ro_funcs.h"



// 0xBFAE52 is WW3D::OverbrightModifyOnLoad (MeshModelClass::post_process 0x9BCC40 reads it): the avatar's models
// (body 0x77E9D0, head 0x77F000, weapon 0x77E0E0, accessory 0x77F960) load overbright (MODULATE2X), as FE_ROOM does
// (the player NLP +0xF4 is read through the inline AvatarClass::Get_NLP)
#include "shiputils.h"


// 0x77B760: a count from first, one more while Random(0, 1000) * 0.001 stays at or above 0.7, up to last (0x781EA0
// inlines it for the breathe animation's number); the client emits it first in the object: interim placement (D137)
float Get_Random_Variant(int first, int last)	// NAME 1 [Get_Random_Variant, first, last]: neutral (D10)
{
	int i = first;
	while (true) {
		if ((float)GlobalRandom(0, 1000) / 1000.0f < 0.7f) {
			return((float)i);
		}
		if (++i == last) {
			return((float)i);	// (the inlined copy in 0x781EA0 loads the constant last here)
		}
	}
}

// 0x77B7D0
// 0..1 eased: a half cosine below 0.5, a half sine above (0x576AC0's planet turn, sbaseview 0x69ED80); interim placement (D137)
float Unknown_77B7D0(float t)	// NAME 3 agree qwen+sonnet [t, Unknown_77B7D0 1 neutral]: neutral (D10)
{
	if (t >= 1.0f) {
		t = 1.0f;
	} else if (t <= 0.0f) {
		t = 0.0f;
	}
	if (t < 0.5f) {
		return((float)(1.0 - cos(t * WWMATH_PI)) * 0.5f);
	}
	return((float)(sin((t - 0.5f) * WWMATH_PI) + 1.0) * 0.5f);
}

// 0x77B870
// (every member in the init list, in declaration order: the client stores them all before the vtable)
AvatarClass::AvatarClass(const AvatarDescriptionClass *desc, bool a, bool b, EnvironmentMapManagerClass *env_maps)
	: CompositeRenderObjClass(),
	  LastUpdateFrame(0),
	  PlayerNLP(NULL),
	  Desc(*desc),
	  UpdateMode(0),
	  AnimState(ANIM_STATE_IDLE),
	  WalkState(WALK_STATE_STOPPED),
	  PostureState(POSTURE_STANDING),
	  ForceNextAnim(false),
	  SkipBlend(false),
	  BlendTime(0.0f),
	  BlendTimeLeft(0.0f),
	  IsIdle(false),
	  IsLoaded(false),
	  RandomFidgetDelay(0),
	  MorphStepTime(0.0f),
	  IdleTime(0.0f),
	  IsLookAroundEnabled(true),
	  IsHeadMode(false),
	  IsFidgetDisabled(false),
	  HasCreationSources(true),
	  HeadHeight(0.0f),
	  FootstepsPlayed(0),
	  SurfaceType(0),
	  BrowKey(0),
	  BoredCount(0),
	  TalkFramesLeft(0),
	  LipSyncFrame(-1),
	  LookYawTarget(0.0f),
	  HeadYaw(0.0f),
	  LookPitchTarget(0.0f),
	  HeadPitch(0.0f),
	  LookStepTime(0.0f),
	  RandomLookYaw(0.0f),
	  RandomLookPitch(0.0f),
	  LookSteps(0),
	  NextLookStep(0),
	  IsBodyMorphing(false),
	  IsHeadMorphing(false),
	  TutorialName(NULL),
	  TutorialRepeatTime(0.0f),
	  IsRunning(true),
	  IsThirdPerson(true),
	  MoveFlags(0),
	  TurnRate(1.0f),
	  TiltRate(1.0f),
	  OrbitRate(1.0f),
	  Speed(0.0f),
	  TiltAngle(0.0f),
	  OrbitAngle(0.0f),
	  BreatheNumber(0),
	  MoveTransform(true),
	  FrameStep(0.0f, 0.0f, 0.0f),
	  KeepMoveTransform(false),
	  TeleportShowTime(-100.0f),
	  TeleportTimeLeft(0.0f),
	  TeleportMode(TELEPORT_NONE)
{
	for (int i = 0; i < 2; i++) {
		GestureAnims[i] = NULL;
		IsGestureDone[i] = false;
		GestureFrames[i] = 0.0f;
		GestureStopFrames[i] = 0.0f;
		GestureFlags[i] = -1;
	}
	for (int w = 0; w < 5; w++) {
		ShownBodyWeight[w] = Desc.Body_Weight[w];
	}
	for (w = 0; w < 5; w++) {
		ShownHeadWeight[w] = Desc.Head_Weight[w];
	}
	Desc.Upgrade();
	if (a) {
		Init_Appearance();
		Apply_Appearance_Colors(env_maps);
		IsLoaded = true;
	} else {
		IsLoaded = false;
	}
	if (!b || Desc.Avatar_Type != 0) {
		Release_Creation_Sources();
	}
}

// 0x77C080
AvatarClass::~AvatarClass()
{
	Clear_Animation_Queue();
	if (PlayerNLP) {
		delete PlayerNLP;
		PlayerNLP = NULL;
	}
	Clear_Walk_Paths(false);
	Clear_Walk_Paths(true);
	Clear_Teleport_Effect();
	Release_Creation_Sources();
	if (HeadMorph) {
		HeadMorph->Free_Morph();
		HeadMorph = NULL;
	}
	for (int a = 0; a < 2; a++) {
		Clear_Gesture_Slot(a);
	}
	if (WeaponHip) {
		BodyObj->Remove_Sub_Object(WeaponHip.Peek());
		WeaponHip = NULL;
	}
	if (WeaponUnique) {
		BodyObj->Remove_Sub_Object(WeaponUnique.Peek());
		WeaponUnique = NULL;
	}
	if (WeaponBack) {
		BodyObj->Remove_Sub_Object(WeaponBack.Peek());
		WeaponBack = NULL;
	}
	if (CollisionObj) {
		BodyObj->Remove_Sub_Object(CollisionObj.Peek());
		CollisionObj = NULL;
	}
	Enable_Shadow(false);
	if (HeadObj) {
		BodyObj->Remove_Sub_Object(HeadObj.Peek());
		HeadObj = NULL;
	}
	if (MaskObj) {
		BodyObj->Remove_Sub_Object(MaskObj.Peek());
		MaskObj = NULL;
	}
	if (BodyObj) {
		BodyObj->Release_Bone(BodyObj->Get_Bone_Index("K_Head"));
		BodyObj->Remove();
		BodyObj = NULL;
	}
	if (TutorialName) {
		delete TutorialName;
		TutorialName = NULL;
	}
}

// 0x77C870
// through the implicit copy constructor (0x77C8F0, out of line)
RenderObjClass *AvatarClass::Clone() const
{
	return new AvatarClass(*this);
}

// 0x77D1E0
void AvatarClass::Set_Transform(const Matrix3D &m)
{
	if (BodyObj) {
		BodyObj->Set_Transform(m);
		RenderObjClass::Set_Transform(m);
		if (!KeepMoveTransform) {
			MoveTransform = m;
		}
	}
}

// 0x77D2B0
void AvatarClass::Set_Position(const Vector3 &v)
{
	if (BodyObj) {
		BodyObj->Set_Position(v);
		RenderObjClass::Set_Position(v);
	}
}

// 0x77D2F0 (the body's and the head's LOD, each clamped to its count)
void AvatarClass::Set_LOD_Level(int lod)
{
	if (lod >= 0) {
		if (BodyObj) {
			BodyObj->Set_LOD_Level(min(BodyObj->Get_LOD_Count() - 1, lod));
		}
		if (HeadObj) {
			HeadObj->Set_LOD_Level(min(HeadObj->Get_LOD_Count() - 1, lod));
		}
	}
}

// 0x77D380 (the body's)
int AvatarClass::Get_LOD_Level() const
{
	if (BodyObj) {
		return(BodyObj->Get_LOD_Level());
	}
	return(0);
}

// 0x77D3B0 (the body's)
int AvatarClass::Get_LOD_Count() const
{
	if (BodyObj) {
		return(BodyObj->Get_LOD_Count());
	}
	return(1);
}

// 0x77D3E0 (the body's LODs, when the avatar is not hidden)
void AvatarClass::Prepare_LOD(CameraClass &camera)
{
	if (Is_Not_Hidden_At_All() && BodyObj) {
		BodyObj->Prepare_LOD(camera);
	}
}

// 0x77D420
void AvatarClass::Render(RenderInfoClass &rinfo)
{
	if (BodyObj) {
		Set_Transform(MoveTransform);
		BodyObj->Render(rinfo);
	}
}

// 0x77D460 (the body is the one sub-object: CompositeRenderObjClass's bounds come from it)
RenderObjClass *AvatarClass::Get_Sub_Object(int index) const
{
	if (index != 0) {
		return(NULL);
	}
	BodyObj->Add_Ref();
	return(BodyObj.Peek());
}

// 0x77D4A0: the accessories' meshes taken out of the head prototype and every creation prototype released
// (0x789FE0 inlined for each; the constructor, unless a player avatar is kept for the creation screens)
void AvatarClass::Release_Creation_Sources()
{
	if (HairSource) {
		Remove_Accessory_Meshes("HAIR");
		HairSource = NULL;
	}
	if (EarSource) {
		Remove_Accessory_Meshes("EAR");
		EarSource = NULL;
	}
	if (GoggleSource) {
		Remove_Accessory_Meshes("GOGGLE");
		GoggleSource = NULL;
	}
	if (BeardSource) {
		Remove_Accessory_Meshes("BEARD");
		BeardSource = NULL;
	}
	if (HeadSource) {
		HeadSource = NULL;
	}
	if (BodySource) {
		BodySource = NULL;
	}
	HasCreationSources = false;
}

// 0x77D7F0: the NLP made again from Desc, the models loaded again (0x77DA20) and, for a player avatar, the morph
// weights normalised and shown at once (unreferenced; the constructor inlines it)
void AvatarClass::Init_Appearance()
{
	Init_NLP();
	int delay = PlayerNLP->Personality->Get_Fidget_Delay() / 2;
	RandomFidgetDelay = GlobalRandom(0, delay);
	Build_Models();
	if (Desc.Avatar_Type == 0) {
		Set_Body_Morph(Desc.Body_Weight);
		Set_Head_Morph(Desc.Head_Weight);
		Step_Body_Morph(1, 0);
		Step_Head_Morph(1, 0);
	}
	Play_Idle();
}

// 0x77D9F0
float AvatarClass::Get_Avatar_Height(bool a)  // NAME 5 thunk probable [a 1]
{
	if (a) {
		const float &h = HeadHeight;	// NAME 1 neutral
		return(h + 1.0f);
	}
	const float &h2 = HeadHeight;	// NAME 1 neutral
	return(h2);
}























































































































































































// 0x77DA20: the models from Desc: body, collision, head, the mask, the face animation and (player avatars) the
// weapons and accessories, then the head object cloned again
// (the mask's index a local: the client's idiv before the asset manager's load)
void AvatarClass::Build_Models()
{
	Load_Body(Desc.Body_Type, Desc.Pants_Type, false);
	CollisionObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("avcollision"));
	if (CollisionObj) {
		Unknown_496AE0(CollisionObj.Peek(), true);
		BodyObj->Add_Sub_Object_To_Bone(CollisionObj.Peek(), "skel_reference");
	}
	Load_Head(Desc.Head_Type);
	if (!HasCreationSources && !Desc.Unknown0C) {
		const char *masks[3] = { "hmask_01", "hmask_02", "hmask_03" };
		int mask = Desc.Head_Type % 3;
		MaskObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(masks[mask]));
		if (MaskObj) {
			Unknown_496AE0(MaskObj.Peek(), true);
			BodyObj->Add_Sub_Object_To_Bone(MaskObj.Peek(), "K_HEAD");
			MaskObj->Set_Hidden(true);
		}
	}
	HAnimClass *anims[3];
	char anim_name[32];
	for (int i = 0; i < 3; i++) {
		_snprintf(anim_name, 0x20, "%sHSKEL.%sHANIM%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD30[Desc.Gender], i);
		anims[i] = WW3DAssetManager::Get_Instance()->Get_HAnim(anim_name);
	}
	if (anims[0] == NULL || anims[1] == NULL || anims[2] == NULL) {
		Message_Error("Avatar Creation", "", __FILE__, __LINE__, "Missing required Anim files for Avatar head");
	} else {
		HeadMorph = Create_NEW(new HMorphAnimClass());
		HeadMorph->Create_New_Morph(3, anims);
	}
	if (Desc.Avatar_Type == 0) {
		Load_Unique_Weapon(Desc.Weapon_Unique_Num);
		Load_Hip_Weapon(Desc.Weapon_Hip_Num);
		Load_Back_Weapon(Desc.Weapon_Back_Num);
		Set_Hair(Desc.Hair_Num, false);
		Set_Ear(Desc.Ear_Num, false);
		Set_Goggles(Desc.Goggle_Num, false);
		Set_Beard(Desc.Beard_Num, false);
		Rebuild_Head();
	}
}














// 0x77E0E0: the weapon model made into *slot and put on the body's bone; kind 0 '<gender><race><part><num>',
// 1 'a<race><part><num>', 2 'a<part><num>'
// (the slot a RefCountPtr: operator =(0), then Create_NEW 0x47D2E0 through its operator =)
void AvatarClass::Attach_Weapon_Mesh(int kind, const char *part, int num, const char *bone, RefCountPtr<RenderObjClass> *slot)
{
	if (*slot) {
		BodyObj->Remove_Sub_Object(slot->Peek());
		*slot = NULL;

	}
	char name[32];
	if (kind == 0) {
		_snprintf(name, 0x20, "%s%s%s%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], part, num);
	} else if (kind == 1) {
		_snprintf(name, 0x20, "a%s%s%02d", Unknown_B9CD38[Desc.Race], part, num);
	} else {
		_snprintf(name, 0x20, "a%s%02d", part, num);
	}
	bool making = WW3D::Is_Overbright_Modify_On_Load_Enabled();
	if (!making) {
		WW3D::Enable_Overbright_Modify_On_Load(true);
	}
	*slot = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	if (!making) {
		WW3D::Enable_Overbright_Modify_On_Load(false);
	}
	if (*slot) {
		Unknown_496AE0(slot->Peek(), true);
		BodyObj->Add_Sub_Object_To_Bone(slot->Peek(), bone);
		return;
	}
	Message_Info("Avatar Creation", "", __FILE__, __LINE__, "Avatar asset file does not exists %s", name);
}

// 0x77E350: empty (unreferenced; ret 4)
void AvatarClass::Unknown_77E350(int a)
{
}

// 0x77E370
void AvatarClass::Set_First_Name(const char *name)
{
	Desc.Set_First_Name(name, true);
}

// 0x77E3A0
void AvatarClass::Set_Last_Name(const char *name)
{
	Desc.Set_Last_Name(name, true);
}

// 0x77E3D0
void AvatarClass::Set_Update_Mode(int mode)
{
	UpdateMode = mode;
}

// 0x77E3F0: unless made (+0x221), the NLP and models made (0x77D7F0) and the creation prototypes released (0x77D4A0);
// one more reference added (SpaceClientClass's 0x74C7B0 and 0x749590 / 0x749A70)
AvatarClass *AvatarClass::Ensure_Loaded_Add_Ref()
{
	if (!IsLoaded) {
		Init_Appearance();
		Release_Creation_Sources();
		IsLoaded = true;
	}
	Add_Ref();
	return(this);
}

// 0x77E610: 0x77E3F0 without the reference (SpaceClientClass's 0x74C840)
AvatarClass *AvatarClass::Ensure_Loaded()
{
	if (!IsLoaded) {
		Init_Appearance();
		Release_Creation_Sources();
		IsLoaded = true;
	}
	return(this);
}




























// 0x77E830: the body morph weights, normalised, into Desc.Body_Weight (+0x29C: step them, 0x781410)
// (the G_ASSERT on the client's line 725)
void AvatarClass::Set_Body_Morph(const float *weights)
{
	float sum = 0.0f;
	IsBodyMorphing = true;
	int i;
	for (i = 0; i < 5; i++) {
		G_ASSERT(weights[i]>=0.0f && weights[i]<=1.0f);
		sum += weights[i];
	}
	if (sum > 0.0f) {
		for (i = 0; i < 5; i++) {
			Desc.Body_Weight[i] = weights[i] / sum;
		}
	}
}






// 0x77E900: the head morph weights, normalised, into Desc.Head_Weight (+0x29D: step them, 0x781570)
// (the G_ASSERT on the client's line 748)
void AvatarClass::Set_Head_Morph(const float *weights)
{
	float sum = 0.0f;
	IsHeadMorphing = true;
	int i;
	for (i = 0; i < 5; i++) {
		G_ASSERT(weights[i]>=0.0f && weights[i]<=1.0f);
		sum += weights[i];
	}
	if (sum > 0.0f) {
		for (i = 0; i < 5; i++) {
			Desc.Head_Weight[i] = weights[i] / sum;
		}
	}
}








// 0x77E9D0: Body_Type / Pants_Type's body '<gender><race>BODY%02d%02d' ('ANPCBODY%03d' for an NPC) loaded
// again: the head, weapons and collision objects come off the old one and onto the new one; +0x234 is
// K_HEAD's height above skel_reference; morph: the body weights shown at once (0x781410)
// (the overbright switch on and off in each Avatar_Type branch; K_HEAD's transform copied: frame 0x50)
void AvatarClass::Load_Body(int body, int pants, bool morph)
{
	char body_name[32];
	Desc.Body_Type = (char)body;
	Desc.Pants_Type = (char)pants;
	if (BodyObj) {
		if (HeadObj) BodyObj->Remove_Sub_Object(HeadObj.Peek());
		if (WeaponHip) BodyObj->Remove_Sub_Object(WeaponHip.Peek());
		if (WeaponUnique) BodyObj->Remove_Sub_Object(WeaponUnique.Peek());
		if (WeaponBack) BodyObj->Remove_Sub_Object(WeaponBack.Peek());
		if (CollisionObj) BodyObj->Remove_Sub_Object(CollisionObj.Peek());
		if (ShadowObj) BodyObj->Remove_Sub_Object(ShadowObj.Peek());
		BodyObj->Release_Bone(BodyObj->Get_Bone_Index("K_Head"));
		BodyObj->Remove();
		BodyObj = NULL;

	}
	if (BodySource) {
		BodySource = NULL;

	}
	bool making = WW3D::Is_Overbright_Modify_On_Load_Enabled();
	if (Desc.Avatar_Type == 0) {
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(true);
		_snprintf(body_name, 0x20, "%s%sBODY%02d%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], (int)Desc.Body_Type, (int)Desc.Pants_Type);
		BodySource = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(body_name));
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(false);
	} else {
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(true);
		_snprintf(body_name, 0x20, "ANPCBODY%03d", (int)Desc.Body_Type);
		BodySource = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(body_name));
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(false);
	}
	if (BodySource) {
	Unknown_496AE0(BodySource.Peek(), true);
	BodyObj = Create_NEW(BodySource->Clone());
	Unknown_496AE0(BodyObj.Peek(), true);
	Unknown_496DB0(BodyObj.Peek());
	Set_Name(BodyObj->Get_Name());
	Set_Base_Model_Name(BodyObj->Get_Base_Model_Name());
	Update_Obj_Space_Bounding_Volumes();
	if (HeadObj) BodyObj->Add_Sub_Object_To_Bone(HeadObj.Peek(), "K_HEAD");
	if (WeaponHip) BodyObj->Add_Sub_Object_To_Bone(WeaponHip.Peek(), "WEAPON02");
	if (WeaponBack) BodyObj->Add_Sub_Object_To_Bone(WeaponBack.Peek(), "WEAPON03");
	if (CollisionObj) BodyObj->Add_Sub_Object_To_Bone(CollisionObj.Peek(), "skel_reference");
	if (ShadowObj) BodyObj->Add_Sub_Object_To_Bone(ShadowObj.Peek(), "skel_reference");
	if (Desc.Gender == 0 && WeaponUnique) {
		BodyObj->Add_Sub_Object_To_Bone(WeaponUnique.Peek(), "WEAPON01");
	} else if (WeaponUnique) {
		BodyObj->Add_Sub_Object_To_Bone(WeaponUnique.Peek(), "WEAPON04");
	}
	Matrix3D head = BodyObj->Get_Bone_Transform("K_HEAD");
	HeadHeight = head[2][3] - BodyObj->Get_Bone_Transform("skel_reference")[2][3];
	if (morph) {
		Step_Body_Morph(1, 0);
	}
	} else {
		Message_Error("Avatar Creation", "", __FILE__, __LINE__, "Error loading up the body asset %s", body_name);
	}
}


































// 0x77F000: Head_Type's head loaded again as the head prototype ('<gender><race>HEAD%02d', 'ANPCHEAD%03d'
// for an NPC); the accessories' meshes come off the old one and onto the new one (0x789D80), the hair
// colour onto its hair and beard, then the head object is cloned again (0x77F750)
// (the four removals through 0x789FE0, inlined; the head loaded in each Avatar_Type branch with overbright switched on and off around it, as 0x77E9D0)
void AvatarClass::Load_Head(int num)
{
	char name[64];
	char head_name[32];

	Desc.Head_Type = (char)num;
	if (BodyObj == NULL) {
		return;
	}
	if (HeadSource) {
		if (HairSource) {
			Remove_Accessory_Meshes("HAIR");
		}
		if (EarSource) {
			Remove_Accessory_Meshes("EAR");
		}
		if (GoggleSource) {
			Remove_Accessory_Meshes("GOGGLE");
		}
		if (BeardSource) {
			Remove_Accessory_Meshes("BEARD");
		}
		HeadSource = NULL;
	}
	bool making = WW3D::Is_Overbright_Modify_On_Load_Enabled();
	if (Desc.Avatar_Type == 0) {
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(true);
		_snprintf(head_name, 0x20, "%s%sHEAD%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], (int)Desc.Head_Type);
		HeadSource = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(head_name));
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(false);
	} else {
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(true);
		_snprintf(head_name, 0x20, "ANPCHEAD%03d", (int)Desc.Head_Type);
		HeadSource = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(head_name));
		if (!making) WW3D::Enable_Overbright_Modify_On_Load(false);
	}

	if (HeadSource) {
		Unknown_496AE0(HeadSource.Peek(), true);
		if (HeadSource) {
			if (HairSource) {
				Attach_Accessory_Meshes(&HairSource, "HAIR");
				Set_Hair_Color(Desc.Hair_Color, false);
			}
			if (EarSource) {
				Attach_Accessory_Meshes(&EarSource, "EAR");
			}
			if (GoggleSource) {
				Attach_Accessory_Meshes(&GoggleSource, "GOGGLE");
			}
			if (BeardSource) {
				Attach_Accessory_Meshes(&BeardSource, "BEARD");
				Set_Beard_Color(Desc.Hair_Color, false);
			}
		}
		Rebuild_Head();
	} else {
		Message_Error("Avatar Creation", "", __FILE__, __LINE__, "Error loading up the head asset %s", head_name);
	}
}

























// 0x77F750: the head object cloned again from the head prototype (with the accessories it now
// holds) and put on the body's K_HEAD bone
// (exact once HeadObj is a RefCountPtr)
void AvatarClass::Rebuild_Head()
{
	FAIL_IF(!HeadSource || !BodyObj) {
		return;
	}
	if (HeadObj) {
		BodyObj->Remove_Sub_Object(HeadObj.Peek());
		HeadObj = NULL;

	}
	HeadObj = Create_NEW(HeadSource->Clone());
	Unknown_496AE0(HeadObj.Peek(), true);
	Unknown_496DB0(HeadObj.Peek());
	if (Desc.Avatar_Type == 0) {
		Apply_Head_Morph();
		Set_Eye_Color(Desc.Eye_Color);
		Set_Face_Texture(Desc.Head_Texture_Num);
		Set_Tattoo_Texture(Desc.Tattoo_Texture_Num);
		Set_Tattoo_Offset(Desc.Tattoo_Offset);
	}
	BodyObj->Add_Sub_Object_To_Bone(HeadObj.Peek(), "K_HEAD");
}







// 0x77F960: the accessory '<gender><race><part><num>' (AFTHAIR03) made into *slot; the meshes
// '<part>0'..'<part>4' of the head prototype are removed first, the new ones added by 0x789D80
// (the slot a RefCountPtr: Create_NEW, then its operator =; the prototype a RefCountPtr local)
void AvatarClass::Load_Accessory(const char *part, int num, RefCountPtr<RenderObjClass> *slot)
{
	FAIL_IF(!HeadSource) {
		return;
	}
	Remove_Accessory_Meshes(part);
	if (*slot) {
		*slot = NULL;

	}
	bool making = WW3D::Is_Overbright_Modify_On_Load_Enabled();
	if (!making) {
		WW3D::Enable_Overbright_Modify_On_Load(true);
	}
	char model[32];
	_snprintf(model, 0x20, "%s%s%s%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], part, num);
	RefCountPtr<RenderObjClass> proto = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
	if (!making) {
		WW3D::Enable_Overbright_Modify_On_Load(false);
	}
	if (proto) {
		*slot = Create_NEW(proto->Clone());
		Unknown_496AE0(slot->Peek(), true);
		Attach_Accessory_Meshes(slot, part);

	}
}

// 0x77FC20: Hair_Num's hair ('HAIR'), Hair_Color onto it, then (rebuild) the head object cloned again
// (exact once 0x77FFA0 / 0x77FEC0 hold RefCountPtrs)
void AvatarClass::Set_Hair(int num, bool rebuild)
{
	Desc.Hair_Num = (char)num;
	Load_Accessory("HAIR", num, &HairSource);
	Set_Hair_Color(Desc.Hair_Color, false);
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x77FC90: Ear_Num's ear pieces ('EAR'), then (rebuild) the head object cloned again
void AvatarClass::Set_Ear(int num, bool rebuild)
{
	Desc.Ear_Num = (char)num;
	Load_Accessory("EAR", num, &EarSource);
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x77FCE0: Goggle_Num's glasses ('GOGGLE'), then (rebuild) the head object cloned again
void AvatarClass::Set_Goggles(int num, bool rebuild)
{
	Desc.Goggle_Num = (char)num;
	Load_Accessory("GOGGLE", num, &GoggleSource);
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x77FD30: Beard_Num's beard ('BEARD'), Beard_Color onto it, then (rebuild) the head object cloned again
// (exact once 0x7802F0 / 0x77FEC0 hold RefCountPtrs)
void AvatarClass::Set_Beard(int num, bool rebuild)
{
	Desc.Beard_Num = (char)num;
	Load_Accessory("BEARD", num, &BeardSource);
	Set_Beard_Color(Desc.Beard_Color, false);
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x77FDA0
void AvatarClass::Load_Unique_Weapon(int num)
{
	if (BodyObj && num) {
		Desc.Weapon_Unique_Num = num;
		if (Desc.Gender == 0) {
			Attach_Weapon_Mesh(0, "WEAPLEG", Desc.Weapon_Unique_Num, "WEAPON01", &WeaponUnique);
		} else {
			Attach_Weapon_Mesh(0, "WEAPARM", Desc.Weapon_Unique_Num, "WEAPON04", &WeaponUnique);
		}
	}
}

// 0x77FE20
void AvatarClass::Load_Hip_Weapon(int num)
{
	if (BodyObj && num) {
		Desc.Weapon_Hip_Num = num;
		Attach_Weapon_Mesh(0, "WEAPHIP", Desc.Weapon_Hip_Num, "WEAPON02", &WeaponHip);
	}
}

// 0x77FE70
void AvatarClass::Load_Back_Weapon(int num)
{
	if (BodyObj && num) {
		Desc.Weapon_Back_Num = num;
		Attach_Weapon_Mesh(2, "WEAPBAK", Desc.Weapon_Back_Num, "WEAPON03", &WeaponBack);
	}
}

// 0x77FEC0: the colour onto the mesh's vertex material (ambient and diffuse)
// (robj a RefCountPtr slot; the material info a RefCountPtr local, Create_Get 0x47D370)
void AvatarClass::Set_Vertex_Color(RefCountPtr<RenderObjClass> *robj, const Vector3 &color, int index)
{
	if (*robj) {
		RefCountPtr<MaterialInfoClass> info = Create_Get((*robj)->Get_Material_Info());
		if (info) {
			VertexMaterialClass *material = info->Peek_Vertex_Material(index);
			if (material) {
				material->Set_Ambient(color);
				material->Set_Diffuse(color);
			}
		}
		Unknown_496AE0(robj->Peek(), true);



	}
}

// 0x77FFA0: the hair colour onto the head prototype's HAIR0..4 and BEARD0..4 meshes; rebuild: 0x77F750
// (each mesh a RefCountPtr local, Create_Get 0x474080; 0x77FEC0 and 0x7802F0 inline)
void AvatarClass::Set_Hair_Color(const Vector3 &color, bool rebuild)
{
	char name[64];
	int i;
	Desc.Hair_Color = color;
	for (i = 0; i < 5; i++) {
		_snprintf(name, 0x40, "HAIR%d", i);
		RefCountPtr<RenderObjClass> robj = Create_Get(HeadSource->Get_Sub_Object_By_Name(name));
		if (robj) {
			Set_Vertex_Color(&robj, color, 0);

		}
	}
	Set_Beard_Color(color, false);
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x7802F0: the beard colour onto the head prototype's BEARD0..4 meshes; rebuild: 0x77F750
// (each mesh a RefCountPtr local, Create_Get 0x474080; 0x77FEC0 inline)
void AvatarClass::Set_Beard_Color(const Vector3 &color, bool rebuild)
{
	char name[64];
	Desc.Beard_Color = color;
	for (int i = 0; i < 5; i++) {
		_snprintf(name, 0x40, "BEARD%d", i);
		RefCountPtr<RenderObjClass> robj = Create_Get(HeadSource->Get_Sub_Object_By_Name(name));
		if (robj) {
			Set_Vertex_Color(&robj, color, 0);

		}
	}
	if (rebuild) {
		Rebuild_Head();
	}
}

// 0x7804A0: the eye colour onto the head object's LEYE010..4 and REYE010..4 meshes (vertex material 1)
// (each mesh a RefCountPtr local, Create_Get 0x474080; 0x77FEC0 inline)
void AvatarClass::Set_Eye_Color(const Vector3 &color)
{
	Desc.Eye_Color = color;
	if (HeadObj) {
		for (int side = 0; side < 2; side++) {
			for (int i = 0; i < 5; i++) {
				char name[32];
				_snprintf(name, 0x20, "%sEYE01%d", Unknown_B9CD44[side], i);
				RefCountPtr<RenderObjClass> robj = Create_Get(HeadObj->Get_Sub_Object_By_Name(name));
				if (robj) {
					Set_Vertex_Color(&robj, color, 1);

				}
			}
		}
	}
}

// 0x780680: a colour by index: 0 Skin_Color, 1 / 2 the shirt's primary / secondary, 3 / 4 the pants'
void AvatarClass::Set_Part_Color(int index, Vector3 color)
{
	switch (index) {
		case 0: Desc.Skin_Color = color; break;
		case 1: Desc.Shirt_Primary_Color = color; break;
		case 2: Desc.Shirt_Secondary_Color = color; break;
		case 3: Desc.Pants_Primary_Color = color; break;
		case 4: Desc.Pants_Secondary_Color = color; break;
	}
}

// 0x780790: a metal by index: 1 / 2 the shirt's primary / secondary, 3 / 4 the pants'
void AvatarClass::Set_Part_Metal(int index, int metal)
{
	switch (index) {
		case 1: Desc.Shirt_Primary_Metal = metal; break;
		case 2: Desc.Shirt_Secondary_Metal = metal; break;
		case 3: Desc.Pants_Primary_Metal = metal; break;
		case 4: Desc.Pants_Secondary_Metal = metal; break;
	}
}

// 0x780810: two colorization regions from the description, shirt (primary, secondary) and pants (primary, secondary):
// a half's metal and its colour, white when the metal is an environment map (>= 0); then shiputils.cpp's 0x80FCE0 on
// the body and the head with the skin colour
// The region constructs its halves: copy ctor 0x780AC0 at Shirt, inline at Pants; vector insert uses assignment 0x62A5D0.
void AvatarClass::Apply_Appearance_Colors(EnvironmentMapManagerClass *env_maps)
{
	if (env_maps) {
		std::vector<RegionMaterialDefStruct> regions;	// NAME 2 builder [regions]

		ColorizationHalfStruct primary;
		ColorizationHalfStruct secondary;
		primary.Unknown00 = Desc.Shirt_Primary_Metal;
		if (primary.Unknown00 >= 0) {
			primary.Unknown04.Set(1.0f, 1.0f, 1.0f);
		} else {
			primary.Unknown04 = Desc.Shirt_Primary_Color;
		}
		secondary.Unknown00 = Desc.Shirt_Secondary_Metal;
		if (secondary.Unknown00 >= 0) {
			secondary.Unknown04 = Vector3(1.0f, 1.0f, 1.0f);
		} else {
			secondary.Unknown04 = Desc.Shirt_Secondary_Color;
		}



		regions.push_back(RegionMaterialDefStruct(primary, secondary));
		primary.Unknown00 = Desc.Pants_Primary_Metal;
		if (primary.Unknown00 >= 0) {
			primary.Unknown04.Set(1.0f, 1.0f, 1.0f);
		} else {
			primary.Unknown04 = Desc.Pants_Primary_Color;
		}
		secondary.Unknown00 = Desc.Pants_Secondary_Metal;
		if (secondary.Unknown00 >= 0) {
			secondary.Unknown04 = Vector3(1.0f, 1.0f, 1.0f);
		} else {
			secondary.Unknown04 = Desc.Pants_Secondary_Color;
		}



		regions.push_back(RegionMaterialDefStruct(primary, secondary));
		Unknown_80FCE0(BodyObj.Peek(), regions, env_maps, &Desc.Skin_Color);
		Unknown_80FCE0(HeadObj.Peek(), regions, env_maps, &Desc.Skin_Color);
	}
}





































































// 0x780AF0
// (cache the name through the lookups; advance before obj is destroyed)
void AvatarClass::Apply_Body_Morph()
{
	FAIL_IF(!BodyObj || !BodySource) { return; }
	Vector3 scale(0.0f, 0.0f, 0.0f); int i;
	for (i = 0; i < 5; i++) {
		float w = ShownBodyWeight[i];	// NAME 2 builder
		scale += Desc.Get_Body_Morph_Target(i) * w;


	}
	if (scale.X <= 0.0f || scale.Y <= 0.0f || scale.Z <= 0.0f) {
		Message_Error("Avatar Morphing", "", __FILE__, __LINE__, "Encountered bad scale values");
		return;
	}
	const char *names[] = { "ARM0", "ARM1", "ARM2", "ARM3", "ARM4", "SHIRT0", "SHIRT1", "SHIRT2", "SHIRT3", "SHIRT4",
		"PANT0", "PANT1", "PANT2", "PANT3", "PANT4", NULL };
	for (i = 0; names[i] != NULL;) {
		const char *name = names[i];	// NAME 1 [name]: cached subobject name (client 0x780C84)
		RefCountPtr<RenderObjClass> obj = Create_Get(BodySource->Get_Sub_Object_By_Name(name));
		if (obj != NULL && obj->Class_ID() == RenderObjClass::CLASSID_MESH) {
			RefCountPtr<MeshClass> source = Create_Get((MeshClass *)BodySource->Get_Sub_Object_By_Name(name));
			RefCountPtr<MeshClass> dest = Create_Get((MeshClass *)BodyObj->Get_Sub_Object_By_Name(name));
			Copy_Mesh(source.Peek(), dest.Peek());
			dest->Scale(scale.Y, scale.Z, scale.X);
		}
		++i;
	}
	Vector3 tree_scale(scale.Z, scale.X, scale.Y);
	HTreeClass *tree = HTreeClass::Alter_Avatar_HTree(BodySource->Get_HTree(), tree_scale);
	((HLodClass *)BodyObj.Peek())->Set_HTree(tree);
	if (tree) {
		delete tree;
	}
}


















// 0x780F30
// (exact once Get_Head_Morph_Target returns by value and HeadObj is a RefCountPtr)
void AvatarClass::Apply_Head_Morph()
{
	FAIL_IF(HeadObj == 0 || HeadSource == 0) { return; }
	Vector3 scale(0.0f, 0.0f, 0.0f);
	int i;
	for (i = 0; i < 5; i++) {
		float w = ShownHeadWeight[i];	// NAME 2 builder
		scale += Desc.Get_Head_Morph_Target(i) * w;




	}
	if (scale.X <= 0.0f || scale.Y <= 0.0f || scale.Z <= 0.0f) {
		Message_Error("Avatar Morphing", "", __FILE__, __LINE__, "Encountered bad head scale values");
		return;
	}
	for (i = 0; i < HeadObj->Get_Num_Sub_Objects(); i++) {
		RefCountPtr<RenderObjClass> obj = Create_Get(HeadSource->Get_Sub_Object(i));
		if (obj->Class_ID() == RenderObjClass::CLASSID_MESH) {
			RefCountPtr<MeshClass> source = Create_Get((MeshClass *)HeadSource->Get_Sub_Object(i));
			RefCountPtr<MeshClass> dest = Create_Get((MeshClass *)HeadObj->Get_Sub_Object(i));
			Copy_Mesh(source.Peek(), dest.Peek());
			dest->Scale(scale.X, scale.Y, scale.Z);
		}
	}
	HTreeClass *tree = HTreeClass::Alter_Avatar_HTree(HeadSource->Get_HTree(), scale);
	((HLodClass *)HeadObj.Peek())->Set_HTree(tree);
	if (tree) {
		delete tree;
	}
}














// 0x7812A0
// (the FAIL_IF on the client's line 1415)
void AvatarClass::Copy_Mesh(MeshClass *source_mesh, MeshClass *dest_mesh)
{
	FAIL_IF(!source_mesh || !dest_mesh) {
		return;
	}
	RefCountPtr<MeshModelClass> source = Create_Get(source_mesh->Get_Model());
	RefCountPtr<MeshModelClass> dest = Create_Get(dest_mesh->Get_Model());
	int count = source->Get_Vertex_Count();
	Vector3 *from = source->Get_Vertex_Array();
	Vector3 *to = dest->Get_Vertex_Array();
	for (int i = 0; i < count; i++) {
		to[i] = from[i];
	}
}











// 0x781410
// (1 - keep computed once, before the loop; each product parenthesised: the client's x87 order)
void AvatarClass::Step_Body_Morph(int now, int steps)
{
	if (BodyObj == NULL) {
		Message_Error("Avatar Morphing", "", __FILE__, __LINE__, "Missing main avatar body object");
		IsBodyMorphing = false;
		IsHeadMorphing = false;
		return;
	}
	float keep = 1.0f;
	bool moving = false;
	for (; steps > 0; steps--) {
		keep *= 0.75f;
	}
	float rest = 1.0f - keep;
	for (int i = 0; i < 5; i++) {
		if (now == 1 || fabs(ShownBodyWeight[i] - Desc.Body_Weight[i]) < 0.0001f) {
			ShownBodyWeight[i] = Desc.Body_Weight[i];
		} else {
			moving = true;
			ShownBodyWeight[i] = (keep * ShownBodyWeight[i]) + (rest * Desc.Body_Weight[i]);
		}
	}
	if (!moving) {
		IsBodyMorphing = false;
	}
	Apply_Body_Morph();
	Matrix3D head = BodyObj->Get_Bone_Transform("K_HEAD");
	HeadHeight = head[2][3] - BodyObj->Get_Bone_Transform("skel_reference")[2][3];
}
















// 0x781570
// (each product parenthesised: the client's x87 order)
void AvatarClass::Step_Head_Morph(int now, int steps)
{
	if (HeadObj == NULL) {
		Message_Error("Avatar Morphing", "", __FILE__, __LINE__, "Missing main avatar head object");
		IsHeadMorphing = false;
		return;
	}
	float keep = 1.0f;
	bool moving = false;
	for (; steps > 0; steps--) {
		keep *= 0.75f;
	}
	float rest = 1.0f - keep;
	for (int i = 0; i < 5; i++) {
		if (now == 1 || fabs(ShownHeadWeight[i] - Desc.Head_Weight[i]) < 0.0001f) {
			ShownHeadWeight[i] = Desc.Head_Weight[i];
		} else {
			moving = true;
			ShownHeadWeight[i] = (keep * ShownHeadWeight[i]) + (rest * Desc.Head_Weight[i]);
		}
	}
	if (!moving) {
		IsHeadMorphing = false;
	}
	Apply_Head_Morph();
}








// 0x781680: a new NLP from Desc's personality and lexicon (FAIL_IF on the client's line 1524 when one is there)
void AvatarClass::Init_NLP()
{
	FAIL_IF(PlayerNLP != 0) {
		return;
	}
	PlayerNLP = new NLPClass();
	PlayerNLP->Init(Desc.Personality, Desc.NLP);
}

// 0x781760
void AvatarClass::Say_Text(const char *text)
{
	if (PlayerNLP) {
		Stream.Unknown_4C44A0();
		PlayerNLP->Parse_Text(text, strlen(text), &Desc.Mood_Type, &Stream);
		Stream.Unknown_4C4410();
	}
}
ChatEditStream *AvatarClass::Get_Chat_Stream() { return(&Stream); }	// 0x7817E0: the chat stream +0xE8 (chatgadg.cpp's emotes; cpacket.cpp's CLIENT_CHAT_EVENT 165, MESSAGE_CHATSTREAM 95)
// 0x781800
void AvatarClass::Set_Chat_Stream(ChatEditStream *stream)  // NAME 1 neutral
{
	Stream.Unknown_4C44A0();
	void *data = stream->Unknown04;
	Stream.Unknown_4C44E0(data, stream->Get_Size());
}

// 0x781840
void AvatarClass::Set_Chat_Stream_Bytes(const void *data, int size)
{
	Stream.Unknown_4C44A0();
	Stream.Unknown_4C44E0(data, size);
}

// 0x781880
// (push_back: VC6 vector's insert inlined)
void AvatarClass::Enqueue_Animation(char anim, const char *text, int mood)
{
	AnimQueue.push_back(new Unknown_AvatarQueueStruct(anim, text, mood));
}

// 0x781B20
Unknown_AvatarQueueStruct *AvatarClass::Peek_Queued_Animation()
{
	if (AnimQueue.size() > 0) {
		return AnimQueue[0];
	}
	return NULL;
}

// 0x781B50
void AvatarClass::Remove_Queued_Animation(Unknown_AvatarQueueStruct *entry)
{
	if (entry) {
		unsigned int i;
		for (i = 0; i < AnimQueue.size(); i++) {
			if (AnimQueue[i] == entry) {
				AnimQueue.erase(AnimQueue.begin() + i);
				delete entry;
				return;
			}
		}
	}
}

// 0x781C50
// (its callers inline it: the one more inline layer is what leaves their ??_G 0x781C10 and clear 0x78A510 out of line)
void AvatarClass::Clear_Animation_Queue()
{
	unsigned int i;
	for (i = 0; i < AnimQueue.size(); i++) {
		delete AnimQueue[i];
	}
	AnimQueue.clear();
}

// 0x781D10
// one _snprintf per branch (tail-merged at the format)
std::string AvatarClass::Format_Body_Anim_Name(int anim)
{
	char name[256];
	if (Desc.Skeleton.size() != 0) {
		_snprintf(name, 0xFF, "%s.ABANIM%02d-%02d", Desc.Skeleton.c_str(), (int)Desc.Personality, anim);
	} else {
		_snprintf(name, 0xFF, "%s.ABANIM%02d-%02d", Unknown_B9CD28[Desc.Gender], (int)Desc.Personality, anim);
	}



	return(std::string(name));
}

// 0x781EA0
// (the delay through Get_NLP(), and SpeechSound cleared inside its test: the client's first je lands on the PostureState compare, past the store)
void AvatarClass::Play_Idle()
{
	int delay = Get_NLP()->Personality->Get_Fidget_Delay();	// NAME 2 builder
	IsIdle = true;
	if (SpeechSound) {
		SpeechSound->Stop(1);
		SpeechSound = NULL;
	}

	char name[32];
	if (PostureState != 0) {
		_snprintf(name, 0x20, "sit_breathe");
	} else if (IdleTime > (float)(delay + RandomFidgetDelay)) {
		if (BoredCount > 3) {
			_snprintf(name, 0x20, "bored");
			BoredCount = 0;
		} else {
			_snprintf(name, 0x20, "bored%d", GlobalRandom(1, 4));
			BoredCount++;
		}
		IdleTime = 0.0f;
		RandomFidgetDelay = GlobalRandom(0, delay / 2);
		Reset_Head_Look();
	} else if (IsHeadMode) {
		_snprintf(name, 0x20, "stand_still");
	} else if (BreatheNumber != 1) {
		_snprintf(name, 0x20, "breathe1");
		BreatheNumber = 1;
	} else {
		int n = Get_Random_Variant(1, 4);	// NAME 2 builder
		_snprintf(name, 0x20, "breathe%d", n);
		BreatheNumber = n;
	}
	std::string anim = Format_Body_Anim_Name(PlayerNLP->Unknown_78F640(name));	// NAME 2 builder
	Play_Body_Animation(anim.c_str());
	if (HeadMorph && (GestureAnims[0] || GestureAnims[1])) {
		HeadMorph->Release_Keys();
		Set_Lip_Sync_Keys("");
		Set_Default_Face_Keys();
		Apply_Head_Morph_Anim();
	}
}










// 0x782200
// The clears are 0x785480. At 0x78252F the client checks the queue again after the removal.
void AvatarClass::Update_Gesture_State()
{
	std::string name;
	IsIdle = false;
	Reset_Head_Look();



	if (TalkFramesLeft > 0) {
		name = Format_Body_Anim_Name(Get_NLP()->Unknown_78EE00(TalkFramesLeft, PostureState != 0));
		Play_Body_Animation(name.c_str());
		int frames;
		if (GestureAnims[1]) {
			frames = GestureAnims[1]->Get_Num_Frames();
			TalkFramesLeft = (TalkFramesLeft - frames < 0) ? 0 : TalkFramesLeft - frames;
		} else {
			frames = GestureAnims[0]->Get_Num_Frames();
			TalkFramesLeft = (TalkFramesLeft - frames < 0) ? 0 : TalkFramesLeft - frames;
		}

	} else {
	Unknown_AvatarQueueStruct *entry = Peek_Queued_Animation();	// NAME 2 builder
	if (entry != NULL) {
		int anim;
		if (PostureState != 0) {
			int delay = Get_NLP()->Personality->Get_Speech_Delay();	// NAME 2 builder
			int phonemes[256];
			int count = ThePersonalityManager->PhonemeConverter.Get_Phonemes(entry->Text, phonemes, 0xFF);
			anim = PlayerNLP->Unknown_78EE00(count * delay, true);
			name = Format_Body_Anim_Name(anim); Play_Body_Animation(name.c_str());
		} else {
			anim = entry->Anim;
			if (entry->Mood >= 0) {
				Desc.Mood_Type = entry->Mood;
			}
			IdleTime = 0.0f;
			BoredCount = 0;
			name = Format_Body_Anim_Name(anim); Play_Body_Animation(name.c_str());
		}

		if (HeadMorph && (GestureAnims[0] || GestureAnims[1])) {
			HeadMorph->Release_Keys();
			Set_Lip_Sync_Keys(entry->Text);
			name = Format_Body_Anim_Name(anim);
			if (!Load_Face_Keys_From_INI(name.c_str())) {
				Set_Default_Face_Keys();
			}
			Apply_Head_Morph_Anim();
		}
		Remove_Queued_Animation(entry);
	}
	if (!(AnimQueue.size() > 0 && AnimQueue[0]) && TalkFramesLeft == 0) {
		AnimState = ANIM_STATE_IDLE;
	}
	}
}

// 0x7826A0
// (one _snprintf per branch; the back flag read as a bool of the unsigned shift)
void AvatarClass::Update_Walk_State()
{
	IsIdle = false;
	IdleTime = 0.0f;
	BoredCount = 0;
	FootstepsPlayed = 0;
	if (WalkState != 2) {
		if (WalkState == 0) {
			WalkState = 1;
		} else {
			SkipBlend = true;
		}
	}
	char name[32];
	if ((bool)(((unsigned int)MoveFlags >> 1) & 1)) {
		_snprintf(name, 0x20, "%s.ABANIM%02d-%02d", Unknown_B9CD28[Desc.Gender], (int)Desc.Personality, Get_NLP()->Unknown_78F640("walk_backward"));
	} else if (IsRunning) {
		_snprintf(name, 0x20, "%s.ABANIM%02d-%02d", Unknown_B9CD28[Desc.Gender], (int)Desc.Personality, Get_NLP()->Unknown_78F640("run_forward"));
	} else {
		_snprintf(name, 0x20, "%s.ABANIM%02d-%02d", Unknown_B9CD28[Desc.Gender], (int)Desc.Personality, Get_NLP()->Unknown_78F640("walk_forward"));
	}


	Play_Body_Animation(name);
	if (HeadMorph && (GestureAnims[0] || GestureAnims[1])) {
		HeadMorph->Release_Keys();
		Set_Default_Face_Keys();
		Set_Lip_Sync_Keys("");
		Apply_Head_Morph_Anim();
	}
}

// 0x782850
// Get_NLP: the client loads ecx before the argument
void AvatarClass::Update_Posture_State()
{
	char tag[16];
	char name[32];
	IsIdle = false;
	if (PostureState == 1) {
		strcpy(tag, "sit_down");
		PostureState = 3;
	} else if (PostureState == 2) {
		strcpy(tag, "stand_up");
		PostureState = 0;
	}
	int anim = Get_NLP()->Unknown_78F640(tag);	// NAME 2 builder: the animation number of the tag
	_snprintf(name, 0x20, "%s.ABANIM%02d-%02d", Unknown_B9CD28[Desc.Gender], (int)Desc.Personality, anim);
	Play_Body_Animation(name);
	if (HeadMorph && (GestureAnims[0] || GestureAnims[1])) {
		HeadMorph->Release_Keys();
		Set_Default_Face_Keys();
		Set_Lip_Sync_Keys("");
		Apply_Head_Morph_Anim();
	}
	AnimState = 0;
}

// 0x7829B0
// (frames 0 when neither animation is set, the section loop a while)
bool AvatarClass::Load_Face_Keys_From_INI(const char *name)
{
	static char *moods[] = { "Mormal", "Angry", "Happy", "Puzzled", NULL };	// 0xB9CD4C
	static char *brows[] = { "Open1", "Close1", "Open2", "Close2", "Wink", NULL };	// 0xB9CD60
	static char *eyes[] = { "Straight", "Left", "Fullleft", "Right", "Fullright", NULL };	// 0xB9CD78
	INIClass ini(name);
	if (!ini.Is_Loaded()) {
		return(false);
	}
	int frames;
	if (GestureAnims[1]) {
		frames = GestureAnims[1]->Get_Num_Frames();
	} else if (GestureAnims[0]) {
		frames = GestureAnims[0]->Get_Num_Frames();
	} else {
		frames = 0;
	}
	if (frames < 3) {
		return(false);
	}
	HeadMorph->Insert_Morph_Key(1, 0, BrowKey);
	HeadMorph->Insert_Morph_Key(2, 0, 0);
	int mood = 0;
	char section[64];
	int index = 0;
	while (true) {
		_snprintf(section, 0x40, "Index-%04d", index);
		if (!ini.Section_Present(section)) {
			break;
		}
		int frame = ini.Get_Int(section, "Frame", -1);
		if (frame > 0 && frame < frames - 1) {
			if (ini.Is_Present(section, "Mood")) {
				mood = ini.Get_List_Index(section, "Mood", 0, moods);
			}
			int brow = ini.Get_List_Index(section, "Brow", -1, brows);
			if (brow >= 0) {
				int key = brow + mood * 5;
				BrowKey = key;
				HeadMorph->Insert_Morph_Key(1, frame, key);
			}
			int eye = ini.Get_List_Index(section, "Eye", -1, eyes);
			if (eye >= 0) {
				HeadMorph->Insert_Morph_Key(2, frame, eye);
			}
		}
		index++;
	}
	BrowKey = Desc.Mood_Type * 5;
	HeadMorph->Insert_Morph_Key(1, frames - 1, BrowKey);
	HeadMorph->Insert_Morph_Key(2, frames - 1, 0);
	return(true);
}

// 0x782CA0
// (each pass's start written as i * step: the client's induction variables start after the count test)
void AvatarClass::Set_Default_Face_Keys()
{
	int delay = PlayerNLP->Personality->Get_Blink_Delay();
	int step = (delay < 1) ? 1 : delay;
	int frames;
	if (GestureAnims[1] != NULL) {
		frames = GestureAnims[1]->Get_Num_Frames() + TalkFramesLeft;
	} else {
		frames = GestureAnims[0]->Get_Num_Frames() + TalkFramesLeft;
	}
	int count;
	if (frames < step) {
		count = GlobalRandom(0, 1);
		step = frames;
	} else {
		int n = GlobalRandom(1, frames / step);  // NAME 2 builder
		count = (frames / 4 < n) ? frames / 4 : n;
		step = frames / count;
	}
	int brow = Desc.Mood_Type * 5;
	if (AnimState == 1) {
		if (GlobalRandom(0, 1) == 1) {
			brow += 2;
		}
	} else {
		if (GlobalRandom(0, 3) == 1) {
			brow += 2;
		}
	}
	HeadMorph->Insert_Morph_Key(1, 0, BrowKey);
	int i;
	for (i = 0; i < count; i++) {
		int at = i * step + 2;
		int key = GlobalRandom(at, at - 7 + step);  // NAME 2 builder
		HeadMorph->Insert_Morph_Key(1, key, brow);
		HeadMorph->Insert_Morph_Key(1, key + 2, brow + 1);
		HeadMorph->Insert_Morph_Key(1, key + 4, brow);
	}
	int last = frames - 1;
	HeadMorph->Insert_Morph_Key(1, last, brow);
	BrowKey = brow;
	HeadMorph->Insert_Morph_Key(2, 0, 0);
	for (i = 0; i < count; i++) {
		int at2 = i * step;
		int shut = GlobalRandom(0, 1) * 2 + 1;  // NAME 2 builder
		int hold = GlobalRandom(2, step / 4);  // NAME 2 builder
		int key = GlobalRandom(at2 + 1, at2 - hold - 4 + step);  // NAME 2 builder
		HeadMorph->Insert_Morph_Key(2, key, 0);
		HeadMorph->Insert_Morph_Key(2, key + 2, shut);
		HeadMorph->Insert_Morph_Key(2, key + 2 + hold, shut);
		HeadMorph->Insert_Morph_Key(2, key + 4 + hold, 0);
	}
	HeadMorph->Insert_Morph_Key(2, last, 0);
}

// 0x782FF0
// the frame count from the second animation if set, else the first (through a pointer to the two: reads of the member itself swap the loop's lea operands)
void AvatarClass::Set_Lip_Sync_Keys(const char *text)
{
	int delay = PlayerNLP->Personality->Get_Speech_Delay();
	int base;
	if (Desc.Mood_Type == 3) {
		base = 0;
	} else {
		base = Desc.Mood_Type * 17;
	}
	LipSyncFrame = 0;
	int phonemes[256];
	int count = ThePersonalityManager->PhonemeConverter.Get_Phonemes(text, phonemes, 0xFF);
	HeadMorph->Insert_Morph_Key(0, LipSyncFrame, base);
	LipSyncFrame += delay;
	for (int i = 0; i < count; i++) {
		HeadMorph->Insert_Morph_Key(0, LipSyncFrame, phonemes[i] + 1 + base);
		LipSyncFrame += delay;
	}
	LipSyncFrame += delay;
	HeadMorph->Insert_Morph_Key(0, LipSyncFrame, base);
	RefCountPtr<HAnimClass> *anims = GestureAnims;  // NAME 2 builder
	int frames;
	if (anims[1] != NULL) {
		frames = anims[1]->Get_Num_Frames();
	} else {
		frames = anims[0]->Get_Num_Frames();
	}
	TalkFramesLeft = (LipSyncFrame - frames < 0) ? 0 : LipSyncFrame - frames;

	if (strcmp(text, "") == 0) {
		LipSyncFrame = -1;
	}
}

































































































































































































// 0x7831C0
// (the 0.5 a constant in .rdata, 0xB04494, shared with 0x783620; the not-rested test as a bool)
void AvatarClass::Play_Body_Animation(const char *name)
{

	int i = 1;
	bool fresh = !SkipBlend;	// NAME 2 builder
	if (GestureAnims[0] == NULL || !fresh) {
		i = 0;


		Clear_Gesture_Slot(1);





	}


	Clear_Gesture_Slot(i);





	GestureAnims[i] = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim(name));
	if (GestureAnims[i] != NULL) {
		if (i == 1) {
			BlendTime = ANIMATION_BLEND_TIME;
			float rate = GestureAnims[1]->Get_Frame_Rate();	// NAME 2 builder
			if (rate > 0.0001f) {
				float t = (float)GestureAnims[1]->Get_Num_Frames() / rate;	// NAME 1 neutral
				if (t < BlendTime) {
					BlendTime = t;
				}
			}
		} else {
			BlendTime = 0.0f;
		}
		BlendTimeLeft = BlendTime;
	} else {
		Message_Error("Avatar Animation", "", __FILE__, __LINE__, "Cannot Find Gesture Animation file %s for gender %d, persoanlity %d",
			name, Desc.Gender, (int)Desc.Personality);
	}
	SkipBlend = false;
}

// 0x783470
// the head sub-object playing the face animation (+0xBC, a RefCountPtr)
void AvatarClass::Apply_Head_Morph_Anim()
{
	char name[32];
	if (Desc.Avatar_Type == 0) {
		_snprintf(name, 0x20, "%s%sHEAD%02d", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], (int)Desc.Head_Type);
	} else {
		_snprintf(name, 0x20, "ANPCHEAD%03d", (int)Desc.Head_Type);
	}
	RefCountPtr<RenderObjClass> head = Create_Get(BodyObj->Get_Sub_Object_By_Name(name));
	if (head) {
		if (HeadMorph->Get_Num_Frames() > 0) {
			head->Set_Animation(HeadMorph.Peek(), 0.0f, RenderObjClass::ANIM_MODE_ONCE);
		} else {
			head->Set_Animation();
		}

	}
}

// 0x7835D0
bool AvatarClass::Is_Ready_For_Next_Queue_Item()
{
	if (GestureAnims[1] != NULL) {
		return false;
	}
	if (ForceNextAnim) {
		ForceNextAnim = false;
		TalkFramesLeft = 0;
		return true;
	}
	if (GestureAnims[0] == NULL) {
		return true;
	}
	return IsGestureDone[0];
}

























































// 0x783620
// the blend weight is 0x77B7D0's ease written out in the call (the inlined call keeps it in a stack temp)
void AvatarClass::Advance_Body_Animation(float time)
{
	for (int i = 0; i < 2; i++) {
		if (GestureAnims[i] && !IsGestureDone[i]) {
			float rate = GestureAnims[i]->Get_Frame_Rate();	// NAME 2 builder
			float last = (float)(GestureAnims[i]->Get_Num_Frames() - 1);	// NAME 2 builder
			bool done = true;
			if (GestureFlags[i] != -1) {
				float frames = last;
				if (GestureFlags[i] & 1) {
					last = GestureStopFrames[i];
				} else {
					last = last * GestureStopFrames[i];
				}
				if (last > frames) {
					last = frames;
				} else if (last < 0.0f) {
					last = 0.0f;
				}
				if (GestureFlags[i] & 2) {
					done = false;
				}
				if (GestureFlags[i] & 4) {
					GestureFrames[i] = last;
				}
			}
			if (last >= GestureFrames[i]) {
				if (last > GestureFrames[i]) {
					GestureFrames[i] += rate * time;
				}
				if (last <= GestureFrames[i]) {
					GestureFrames[i] = last;
					IsGestureDone[i] = done;
				}
			} else {
				GestureFrames[i] -= rate * time;
				if (GestureFrames[i] <= last) {
					GestureFrames[i] = last;
					IsGestureDone[i] = done;
				}
			}
			if (GestureAnims[1] == NULL && WalkState != 2) {
				float part = GestureFrames[i] / last;	// NAME 2 builder
				if ((FootstepsPlayed == 0 && part > 0.1f) || (FootstepsPlayed == 1 && part > 0.6f)) {
					if (IsRunning) {
						Play_Running_Sound(SurfaceType, MoveTransform);
					} else {
						Play_Walking_Sound(SurfaceType, MoveTransform);
					}
					FootstepsPlayed++;
					if (FootstepsPlayed == 1 && part > 0.6f) {
						FootstepsPlayed = 2;
					}
				}
			}
		}
	}
	if (GestureAnims[0] != NULL && GestureAnims[1] != NULL) {
		BlendTimeLeft -= time;
		FAIL_IF(BlendTime < WWMATH_EPSILON) {

			BlendTime = ANIMATION_BLEND_TIME;
		}
		float t = 1.0f - WWMath::Clamp(BlendTimeLeft / BlendTime, 0.0f, 1.0f);  // NAME 1 neutral
		if (t >= 1.0f) {
			t = 1.0f;
		} else if (t <= 0.0f) {
			t = 0.0f;
		}
		BodyObj->Set_Animation(GestureAnims[0].Peek(), GestureFrames[0], GestureAnims[1].Peek(), GestureFrames[1], (t < 0.5f ? (float)(1.0 - cos(t * WWMATH_PI)) : (float)(sin((t - 0.5f) * WWMATH_PI) + 1.0)) * 0.5f);
		if (BlendTimeLeft >= 0.0f) {
			return;
		}
		BlendTimeLeft = 0.0f;
		BlendTime = 0.0f;



		GestureAnims[0] = GestureAnims[1];
		GestureFrames[0] = GestureFrames[1];
		GestureStopFrames[0] = GestureStopFrames[1];
		GestureFlags[0] = GestureFlags[1];
		IsGestureDone[0] = false;
		GestureAnims[1] = NULL;
		IsGestureDone[1] = false;
		GestureFrames[1] = 0.0f;
		GestureStopFrames[1] = 0.0f;
		GestureFlags[1] = -1;
	} else if (GestureAnims[0] != NULL) {
		BodyObj->Set_Animation(GestureAnims[0].Peek(), GestureFrames[0], RenderObjClass::ANIM_MODE_MANUAL);
		if (LipSyncFrame > 0 && Peek_Queued_Animation() != NULL && GestureFrames[0] > (float)LipSyncFrame) {
			ForceNextAnim = true;
		}
	}
}












// 0x783B50
// (the two RefCountPtr objects go through Message_Error's ellipsis as they are, so the client loads BodyObj again for its push; the flag tests read MoveFlags, no local: the count of the function's local symbols orders the X add of the three inlined Adjust_Translation)
void AvatarClass::Update_Avatar()
{
	if (UpdateMode == 0) {
		return;
	}
	if (LastUpdateFrame == (int)WW3D::Get_Frame_Count()) {
		return;
	}
	LastUpdateFrame = WW3D::Get_Frame_Count();
	if (BodyObj == NULL || HeadObj == NULL || PlayerNLP == NULL) {
		Message_Error("Avatar Animation", "", __FILE__, __LINE__, "Invalid avatar objects (%x %x %x)", BodyObj, HeadObj, PlayerNLP);
		return;
	}
	Update_Path_Movement();
	Update_Teleport_Effect();
	float time = (float)WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
	bool clamped = false;
	if (time > 0.25f) {
		time = 0.25f;
		clamped = true;
	}
	if (MoveFlags != 0 || Speed != 0.0f) {
		static const float run_max = 25.0f;
		static const float walk_max = 10.0f;
		static const float turn_rate = 2.0f;
		static const float pitch_rate = 1.0f;
		static const float accel_rate = 30.0f;
		float accel = accel_rate * time;
		FrameStep.Set(0.0f, 0.0f, 0.0f);
		if (Speed > 0.0f && IsRunning) {
			accel = (run_max / walk_max) * accel;
		}
		float turn = turn_rate * time;
		if (clamped) {
			turn = 0.0f;
		}
		if (WalkPath.size() != 0 && WalkState != 2) {
			turn *= 3.0f;
		}
		if (TurnRate < 0.25) {
			float scale = TurnRate * 4.0f;	// NAME 2 builder
			turn *= scale;
		}
		if (MoveFlags & AVATAR_MOVE_TURN_LEFT) {
			MoveTransform.Rotate_Z(turn);
		} else if (MoveFlags & AVATAR_MOVE_TURN_RIGHT) {
			MoveTransform.Rotate_Z(-turn);
		}
		float pitch = pitch_rate * TiltRate * time;	// NAME 2 builder
		if (clamped) {
			pitch = 0.0f;
		}

		if (MoveFlags & AVATAR_MOVE_TILT_UP) {
			pitch = TiltAngle - pitch;
			if (pitch <= -0.8f) {
				pitch = -0.8f;
			}
			TiltAngle = pitch;
		} else if (MoveFlags & AVATAR_MOVE_TILT_DOWN) {
			pitch = pitch + TiltAngle;
			if (pitch >= 0.4f) {
				pitch = 0.4f;
			}
			TiltAngle = pitch;
		}
		float yaw = turn_rate * OrbitRate * time;	// NAME 2 builder
		if (MoveFlags & AVATAR_MOVE_ORBIT_LEFT) {
			OrbitAngle = OrbitAngle - yaw;
		} else if (MoveFlags & AVATAR_MOVE_ORBIT_RIGHT) {
			OrbitAngle = yaw + OrbitAngle;
		}
		if (MoveFlags & 1) {
			if (WalkState == 2 && PostureState == 0) {
				WalkState = 0;
				ForceNextAnim = true;
				AnimState = 2;
			}
			if (WalkState == 1) {
				if (IsRunning) {
					Speed = WWMath::Min(run_max, accel + Speed);
				} else {
					Speed = WWMath::Min(walk_max, accel + Speed);
				}






				FrameStep = (MoveTransform.Get_X_Vector() * Speed) * time;
				MoveTransform.Adjust_Translation(FrameStep);
			}
		} else if (MoveFlags & 2) {
			if (WalkState == 2 && PostureState == 0) {
				WalkState = 0;
				ForceNextAnim = true;
				AnimState = 2;
			}
			if (WalkState == 1) {
				Speed = WWMath::Max(-walk_max, Speed - accel);




				FrameStep = (MoveTransform.Get_X_Vector() * Speed) * time;
				MoveTransform.Adjust_Translation(FrameStep);
			}
		} else if (Speed != 0.0f) {
			if (Speed > 0.0f) {
				Speed = WWMath::Max(0.0f, Speed - accel);
			} else if (Speed < 0.0f) {
				Speed = WWMath::Min(0.0f, accel + Speed);
			}








			FrameStep = (MoveTransform.Get_X_Vector() * Speed) * time;
			MoveTransform.Adjust_Translation(FrameStep);
		}
	}
	if (!KeepMoveTransform) {
		Set_Transform(MoveTransform);
	}
	if (!IsHeadMode && !IsFidgetDisabled) {
		if (AnimState == 0 && PostureState == 0 && IsLookAroundEnabled) {
			IdleTime += time;
		}
	} else {
		IdleTime = 0.0f;
	}
	if (HasCreationSources) {
		MorphStepTime += time;
		int steps = (int)(MorphStepTime * 20.0f);	// NAME 2 builder
		if (steps > 0) {
			MorphStepTime -= steps * 0.05f;
			if (IsBodyMorphing) {
				Step_Body_Morph(0, steps);
			}
			if (IsHeadMorphing) {
				Step_Head_Morph(0, steps);
			}
		}
	}
	if (TutorialName && (BodyObj == NULL || !BodyObj->Is_Hidden())) {
		TutorialRepeatTime -= time;
		if (TutorialRepeatTime < 0.0f) {
			TutorialManagerClass::TheTutorialManager->Set_Tutorial(TutorialName);
			TutorialRepeatTime = 60.0f;
		}
	}
	Advance_Body_Animation(time);
	Update_Head_Look(time);
	{
		if (Is_Ready_For_Next_Queue_Item()) {
			switch (AnimState) {
				case 0:
					if (UpdateMode == 2) {
						UpdateMode = 0;
						break;
					}
					if (Process_Tutorial()) {
						Update_Gesture_State();
					} else {
						Play_Idle();
					}
					break;
				case 1:
					Update_Gesture_State();
					break;
				case 2:
					Update_Walk_State();
					break;
				case 3:
					Update_Posture_State();
					break;
			}
		}
	}
	if (MaskObj != NULL) {
		if (TimeManagerClass::Get_Instance()->Is_Halloween()) {
			MaskObj->Set_Hidden(0);
			HeadObj->Set_Hidden(1);
		} else {
			MaskObj->Set_Hidden(1);
			HeadObj->Set_Hidden(0);
		}
	}
}
extern const float ANIMATION_BLEND_TIME = 0.5f;	// 0xB04494, after 0x783B50's five  // NAME 2 builder
// 0x784700
// The same posture and walk tests gate chat blocks 0, 1, 2 and 8 (0x78477E, 0x7847BD, 0x7847F1, 0x784922).
void AvatarClass::Process_Chat_Stream()
{
	const Unknown_ChatBlockStruct *block = (const Unknown_ChatBlockStruct *)Stream.Unknown_00();	// NAME 2 builder
	if (block == NULL) {
		return;
	}
	Clear_Animation_Queue();





	int mood = -1;
	for (;;) {
		switch (block->Type) {
			case 0:
				if (Can_Play_Gesture()) {
					mood = (char)block->Value;
				}
				break;
			case 1:
				if (block->Value && Can_Play_Gesture()) {
					Enqueue_Animation(block->Value, (const char *)(block + 1), mood);
					AnimState = 1;
					mood = -1;
				}
				break;
			case 2:
				if (block->Value && Can_Play_Gesture()) {
					Enqueue_Animation(block->Value, "", mood);
					AnimState = 1;
					mood = -1;
				}
				break;
			case 3:
				Get_Desc()->Mood_Type = (char)block->Value;
				break;
			case 4:
				Sit();
				break;
			case 5:
				Stand();
				break;
			case 6:
				Start_Walk();
				break;
			case 7:
				Stop_Walk();
				break;
			case 8:
				if (!Can_Play_Gesture()) {
					return;
				}
				if (UpdateMode == 1 && mood < 0) {
					return;
				}
				Enqueue_Animation((char)Get_NLP()->Unknown_78F640("breathe1"), "", mood);
				BreatheNumber = 1;
				AnimState = 1;
				return;
		}
		block = (const Unknown_ChatBlockStruct *)((const char *)block + block->Length + sizeof(Unknown_ChatBlockStruct));
	}
}

// 0x784A50
// (the asserts' lines written as the client's numbers)
void AvatarClass::Play_Chat_Command(const char *name, bool a, bool b)
{
	if (MoveFlags == 0 && Speed == 0.0f) {
		if (PlayerNLP == NULL) {
			G_Assert_Report("PlayerNLP", __FILE__, 2675);
			Message_Error("Avatar Animation", "", __FILE__, 2676, "Invalid NLP pointer");
			return;
		}
		Say_Text(name);


		Process_Chat_Stream();
		ForceNextAnim = a;
		if (a) {
			LipSyncFrame = -1;
		}
		IsIdle = false;
		SkipBlend = b;
	}
}

// 0x784B80
// (the asserts' lines written as the client's numbers)
void AvatarClass::Play_Chat_Stream(char *data, int size, bool flag)
{
	if (MoveFlags == 0 && Speed == 0.0f) {
		if (PlayerNLP == NULL) {
			G_Assert_Report("PlayerNLP", __FILE__, 2704);
			Message_Error("Avatar Animation", "", __FILE__, 2705, "Invalid NLP pointer");
			return;
		}
		Set_Chat_Stream_Bytes(data, size);

		Process_Chat_Stream();
		ForceNextAnim = flag;
		if (flag) {
			LipSyncFrame = -1;
		}
		IsIdle = false;
		AnimState = 1;
	}
}




































// 0x784C90
// (the asserts on the client's lines 2728 / 2729)
void AvatarClass::Start_Tutorial(const char *name, bool a)
{
	if (PlayerNLP == NULL) {
		G_Assert_Report("PlayerNLP", __FILE__, __LINE__);
		Message_Error("Avatar Animation", "", __FILE__, __LINE__, "Invalid NLP pointer");
		return;
	}
	if (!a) {
		if (TutorialManagerClass::TheTutorialManager->Is_Completed(name)) {
			return;
		}
		TutorialManagerClass::TheTutorialManager->Set_Completed(name);
	}
	Stop_Tutorial();











	TutorialManagerClass::TheTutorialManager->Set_Tutorial(name);
	TutorialRepeatTime = 60.0f;
	TutorialName = nstrdup(name);
}

// 0x784E00
void AvatarClass::Stop_Tutorial()
{
	Stop_Sound();




	TutorialManagerClass::TheTutorialManager->Stop_Tutorial();

	AnimState = 0;
	ForceNextAnim = true;
	if (TutorialName) {
		delete[] TutorialName;
		TutorialName = NULL;
	}
}

bool AvatarClass::Is_Tutorial_Done(const char *name) { return(TutorialManagerClass::TheTutorialManager->Was_Just_Finished(name)); }	// 0x784EA0 (on one line: avatar.cpp's later asserts keep their lines)

// 0x784ED0
void AvatarClass::Start_Walk()
{
	if (WalkState == 2 && PostureState == 0) {
		WalkState = 0;
		ForceNextAnim = true;
		AnimState = 2;
	}
}

// 0x784F20
void AvatarClass::Stop_Walk()
{
	if (WalkState != 2) {
		AnimState = 0;
		WalkState = 2;
		ForceNextAnim = true;
	}
}

// 0x784F60
void AvatarClass::Set_Running(bool on)
{
	if (IsRunning != on) {
		IsRunning = on;
		if (MoveFlags & 1) {
			Stop_Walk();
			Start_Walk();
		}
	}
}

// 0x784FF0
void AvatarClass::Sit()
{
	if (PostureState == 0) {
		PostureState = 1;
		IdleTime = 0.0f;
		BoredCount = 0;
		AnimState = 3;
		ForceNextAnim = true;
		WalkState = 2;
	}
}

// 0x785040
void AvatarClass::Stand()
{
	if (PostureState == 3) {
		PostureState = 2;
		AnimState = 3;
		ForceNextAnim = true;
	}
}

// 0x785080: +0xE8 emptied, then one block by kind (0 type 6, 1 type 7, 2 type 4, 3 type 5, 4..7 type 3 with
// value 0..3) and the end block (unreferenced)
void AvatarClass::Play_Stream_Block(int kind)
{
	Stream.Unknown_4C44A0();
	switch (kind) {
		case 0:
			Stream.Add_Block(6, 0, NULL, 0);
			break;
		case 1:
			Stream.Add_Block(7, 0, NULL, 0);
			break;
		case 2:
			Stream.Add_Block(4, 0, NULL, 0);
			break;
		case 3:
			Stream.Add_Block(5, 0, NULL, 0);
			break;
		case 4:
			Stream.Add_Block(3, 0, NULL, 0);
			break;
		case 5:
			Stream.Add_Block(3, 1, NULL, 0);
			break;
		case 6:
			Stream.Add_Block(3, 2, NULL, 0);
			break;
		case 7:
			Stream.Add_Block(3, 3, NULL, 0);
			break;
	}
	Stream.Unknown_4C4410();
}

// 0x7851F0: the head's look-at angles +0x250 / +0x258 toward target: the direction from K_Head, less the body's X
// axis, against its Y and Z axes, in degrees (unreferenced)
void AvatarClass::Look_At_Point(Vector3 target)
{
	Matrix3D tm = BodyObj->Get_Transform();
	int bone = BodyObj->Get_Bone_Index("K_Head");
	Vector3 head_pos = BodyObj->Get_Bone_Transform(bone).Get_Translation();
	Vector3 x = tm.Get_X_Vector();
	Vector3 dir = target - head_pos;
	dir.Normalize();
	target = dir - x;
	Vector3 z = tm.Get_Z_Vector();
	Vector3 y = tm.Get_Y_Vector();
	LookYawTarget = RAD_TO_DEG(asin(Vector3::Dot_Product(y, target)));
	LookPitchTarget = RAD_TO_DEG(asin(Vector3::Dot_Product(z, target)));
}

// 0x785450
void AvatarClass::Set_Head_Look(float yaw, float pitch)
{
	LookYawTarget = yaw;
	LookPitchTarget = pitch;
}

// 0x785480
void AvatarClass::Reset_Head_Look()
{
	LookYawTarget = 0.0f;
	LookPitchTarget = 0.0f;
	RandomLookYaw = 0.0f;
	RandomLookPitch = 0.0f;
}

// 0x7854B0
void AvatarClass::Update_Head_Look(float time)
{
	if (!IsLookAroundEnabled) {
		return;
	}
	LookStepTime += time;
	int steps = (int)(LookStepTime * 20.0f);	// NAME 2 builder
	if (steps == 0) {
		return;
	}
	LookStepTime -= steps * 0.05f;
	if (LookSteps >= NextLookStep) {
		NextLookStep = LookSteps + GlobalRandom(5, 30);
		RandomLookYaw = (float)GlobalRandom(-10, 10);
		RandomLookPitch = (float)GlobalRandom(-5, 5);
	}
	LookSteps++;
	for (int i = steps; i > 0; i--) {
		HeadYaw = HeadYaw * 0.95f + (RandomLookYaw + LookYawTarget) * 0.05f;
		HeadPitch = HeadPitch * 0.95f + (RandomLookPitch + LookPitchTarget) * 0.05f;
	}
	Matrix3D m(true);
	m.Rotate_Z(DEG_TO_RAD(HeadYaw));
	m.Rotate_Y(DEG_TO_RAD(HeadPitch));
	int bone = BodyObj->Get_Bone_Index("K_Head");
	BodyObj->Capture_Bone(bone);
	BodyObj->Control_Bone(bone, m, false);
}








































































// 0x7857D0: Head_Texture_Num's face texture '<gender><race>FACETEX<num>.tga' onto the head
// object's head0..4 meshes (stage 0)
// (the texture and each mesh RefCountPtr locals: Create_Get 0x47D010 / 0x474080)
void AvatarClass::Set_Face_Texture(int num)
{
	FAIL_IF(!HeadObj) {
		return;
	}
	char name[32];
	char mesh[64];
	_snprintf(name, 0x20, "%s%sFACETEX%02d.tga", Unknown_B9CD30[Desc.Gender], Unknown_B9CD38[Desc.Race], num);
	RefCountPtr<TextureClass> tex = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(name, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	if (tex) {
		Desc.Head_Texture_Num = (char)num;
		for (int i = 0; i < 5; i++) {
			_snprintf(mesh, 0x40, "head%d", i);
			RefCountPtr<RenderObjClass> robj = Create_Get(HeadObj->Get_Sub_Object_By_Name(mesh));
			Unknown_495FD0(robj.Peek(), tex.Peek(), 0);
			Unknown_496AE0(robj.Peek(), true);

		}
	}
	Unknown_496AE0(HeadObj.Peek(), true);

}


// 0x7859F0: Tattoo_Texture_Num's 'ATATTOO<num>.tga' (clamped) onto the head object's HEAD0..4
// meshes (stage 1)
// (the texture and each mesh RefCountPtr locals: Create_Get 0x47D010 / 0x474080)
void AvatarClass::Set_Tattoo_Texture(int num)
{
	FAIL_IF(!HeadObj) {
		return;
	}
	char name[32];
	char mesh[64];
	_snprintf(name, 0x20, "ATATTOO%02d.tga", num);
	RefCountPtr<TextureClass> tex = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(name, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	if (tex) {
		tex->Set_U_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		tex->Set_V_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		for (int i = 0; i < 5; i++) {
			_snprintf(mesh, 0x40, "HEAD%d", i);
			RefCountPtr<RenderObjClass> robj = Create_Get(HeadObj->Get_Sub_Object_By_Name(mesh));
			Unknown_495FD0(robj.Peek(), tex.Peek(), 1);
			Unknown_496AE0(robj.Peek(), true);

		}
		Desc.Tattoo_Texture_Num = (char)num;
	}
	Unknown_496AE0(HeadObj.Peek(), true);

}





// 0x785C00: Tattoo_Offset onto the head object's HEAD0..4 meshes: a linear offset mapper on stage 1
// of vertex material 0 (X, Y the tattoo's place, Z its scale, clamped to 0.5 .. 16)
// (the differences as a Vector2, then each start component divided: the client's x87 order)
void AvatarClass::Set_Tattoo_Offset(const Vector3 &offset)
{
	FAIL_IF(!HeadObj) {
		return;
	}
	float scale = offset.Z;
	if (scale < 0.5f) {
		scale = 0.5f;
	} else if (scale > 16.0f) {
		scale = 16.0f;
	}
	float size = 1.0f / scale;
	float half = size * 0.5f;
	Vector2 scales(scale, scale);
	Vector2 o(offset.X - half, offset.Y - half);
	Vector2 start;
	start.X = -(o.X / size);
	start.Y = -(o.Y / size);
	char mesh[64];
	for (int i = 0; i < 5; i++) {
		_snprintf(mesh, 0x40, "HEAD%d", i);
		RefCountPtr<RenderObjClass> robj = Create_Get(HeadObj->Get_Sub_Object_By_Name(mesh));
		if (robj) {
			RefCountPtr<MaterialInfoClass> info = Create_Get(robj->Get_Material_Info());
			if (info) {
				VertexMaterialClass *material = info->Peek_Vertex_Material(0);
				LinearOffsetTextureMapperClass *mapper = new LinearOffsetTextureMapperClass(Vector2(0.0f, 0.0f), start, true, scales, 1);
				material->Set_Mapper(mapper, 1);
				mapper->Release_Ref();

			}

		}
	}
	Unknown_496AE0(HeadObj.Peek(), true);
	Desc.Tattoo_Offset = offset;
}

// 0x785F20
void AvatarClass::Enable_Shadow(bool on)
{
	if (ShadowObj) {
		BodyObj->Remove_Sub_Object(ShadowObj.Peek());
		ShadowObj->Remove();
		ShadowObj = NULL;
	}
	if (on) {
		ShadowObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("avatar_shadow"));
		if (ShadowObj) {
			Unknown_496AE0(ShadowObj.Peek(), true);
			BodyObj->Add_Sub_Object_To_Bone(ShadowObj.Peek(), "skel_reference");
		}
	}
}

// 0x7860A0: empty (unreferenced)
void AvatarClass::Unknown_7860A0()
{
}

// 0x7860C0
// (bool: mov al, 1 / xor al, al)
bool AvatarClass::Process_Tutorial()
{
	if (Desc.Avatar_Type != 0) {
		TutorialActionClass *line = TutorialManagerClass::TheTutorialManager->Get_Next_Line();  // NAME 2 builder
		if (line) {
			const char *text = line->Text;
			Say_Text(text);





			Play_Sound(line->Speech);
			SkipBlend = line->SkipBlend;
			Process_Chat_Stream();
			LipSyncFrame = -1;
			return(true);
		}
	}
	return(false);
}

// 0x7861B0
// (SpeechSound a RefCountPtr: Create_Get, then its operator=)
void AvatarClass::Play_Sound(const char *speech)
{
	Stop_Sound();
	SpeechSound = Create_Get(SoundLibrary::Play_2D_Sound(speech, 1));
}

// 0x7862D0
void AvatarClass::Stop_Sound()
{
	if (SpeechSound) {
		SpeechSound->Stop(1);
		SpeechSound = NULL;
	}
}

// 0x786320
void AvatarClass::Play_Footstep_Sound()
{
	if (IsRunning) {
		Play_Running_Sound(SurfaceType, MoveTransform);
	} else {
		Play_Walking_Sound(SurfaceType, MoveTransform);
	}
}

// 0x786370
void AvatarClass::Hide_Avatar(bool on)
{
	if (BodyObj) {
		BodyObj->Set_Hidden(on);
	}
	if (HeadObj) {
		HeadObj->Set_Hidden(on);
	}
}

// 0x7863E0
bool AvatarClass::Is_Avatar_Hidden() const
{
	if (BodyObj) {
		if (BodyObj->Is_Hidden()) {
			return(true);
		}
	}
	return(false);
}













































// 0x786410: *camera_m from the avatar's transform turned a quarter about X and Y, then moved to K_HEAD (its offset
// from skel_reference, 0.1 above or below) and 2.5 (close up) or 3.0 along its Z (FAIL_IF on the client's line 3242)

void AvatarClass::Get_Head_Camera(Matrix3D *camera_m, bool close_up)
{
	FAIL_IF(!camera_m) return;
	*camera_m = Get_Transform();
	camera_m->Rotate_X(DEG_TO_RADF(90.0f));
	camera_m->Rotate_Y(DEG_TO_RADF(90.0f));
	Matrix3D head = BodyObj->Get_Bone_Transform("K_HEAD");
	Matrix3D ref = BodyObj->Get_Bone_Transform("skel_reference");
	float height = head.Get_Z_Translation() - ref.Get_Z_Translation();
	Vector3 offset = head.Get_Translation() - ref.Get_Translation();
	float x = Vector3::Dot_Product(camera_m->Get_X_Vector(), offset);
	if (close_up) { float y = height - -0.1f;
		float z = Vector3::Dot_Product(camera_m->Get_Z_Vector(), offset);
		camera_m->Set_Translation(camera_m->Get_Translation() + camera_m->Get_Y_Vector() * y + camera_m->Get_X_Vector() * x + camera_m->Get_Z_Vector() * z);
	} else { float y = height - 0.1f;
		camera_m->Set_Translation(camera_m->Get_Translation() + camera_m->Get_Y_Vector() * y + camera_m->Get_X_Vector() * x);
	} if (close_up) {
		camera_m->Set_Translation(camera_m->Get_Translation() + camera_m->Get_Z_Vector() * 2.5f);
	} else {
		camera_m->Set_Translation(camera_m->Get_Translation() + camera_m->Get_Z_Vector() * 3.0f);
	}
}

// 0x786B60
void AvatarClass::Move_Forward(bool keep)
{
	if (!keep) {
		Stop_Forward_Backward_Inline();
	}
	MoveFlags |= AVATAR_MOVE_FORWARD;
}

// 0x786BF0
void AvatarClass::Move_Backward(bool keep)
{
	if (!keep) {
		Stop_Forward_Backward_Inline();
	}
	MoveFlags |= AVATAR_MOVE_BACKWARD;
}

// 0x786C70
void AvatarClass::Stop_Forward_Backward()
{
	Stop_Walk();




	MoveFlags &= AVATAR_MOVE_CLEAR_FORWARD_BACK;
}

// 0x786CC0
void AvatarClass::Turn_Right(float rate)
{
	MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_TURN) | AVATAR_MOVE_TURN_RIGHT;
	TurnRate = rate;
}

// 0x786CF0
void AvatarClass::Turn_Left(float rate)
{
	MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_TURN) | AVATAR_MOVE_TURN_LEFT;
	TurnRate = rate;
}

// 0x786D20
void AvatarClass::Stop_Turn()
{
	MoveFlags &= AVATAR_MOVE_CLEAR_TURN;
}

// 0x786D40
void AvatarClass::Tilt_Up(float rate)
{
	MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_TILT) | AVATAR_MOVE_TILT_UP;
	TiltRate = rate;
}

// 0x786D70
void AvatarClass::Tilt_Down(float rate)
{
	MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_TILT) | AVATAR_MOVE_TILT_DOWN;
	TiltRate = rate;
}

// 0x786DA0
void AvatarClass::Stop_Tilt()
{
	MoveFlags &= AVATAR_MOVE_CLEAR_TILT;
}

// 0x786DC0
void AvatarClass::Orbit_Left(float rate)
{
	if (IsThirdPerson) {
		MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_ORBIT) | AVATAR_MOVE_ORBIT_LEFT;
		OrbitRate = rate;
	}
}

// 0x786E00
void AvatarClass::Orbit_Right(float rate)
{
	if (IsThirdPerson) {
		MoveFlags = (MoveFlags & AVATAR_MOVE_CLEAR_ORBIT) | AVATAR_MOVE_ORBIT_RIGHT;
		OrbitRate = rate;
	}
}

// 0x786E40
void AvatarClass::Stop_Orbit()
{
	MoveFlags &= AVATAR_MOVE_CLEAR_ORBIT;
}

// 0x786E60
void AvatarClass::Stop_All_Movement()
{
	MoveFlags = 0;
	Speed = 0.0f;
	if (WalkState != 2) {
		AnimState = 0;
		WalkState = 2;
		ForceNextAnim = true;
	}
}

// 0x786EB0: the transform +0x330 set, then skel_reference's raised to K_HEAD's height + 0.2, moved half a unit along
// its X and pitched by +0x30C (0x787A90 calls it)
Matrix3D AvatarClass::Get_Chase_Camera()
{
	Set_Transform(MoveTransform);
	Matrix3D head = BodyObj->Get_Bone_Transform("K_HEAD");
	Matrix3D m = BodyObj->Get_Bone_Transform("skel_reference");
	float rise = head.Get_Z_Translation() - m.Get_Z_Translation() + 0.2f;	// NAME 2 builder: the height from skel_reference to K_HEAD, plus 0.2
	m.Adjust_Z_Translation(rise);
	m.Adjust_Translation(m.Get_X_Vector() * 0.5f);
	m.Rotate_Y(TiltAngle);
	return(m);
}

// 0x787130: the transform +0x330 set, then skel_reference's raised by +0x234 + 2, turned by +0x310 about Z, moved
// 11 back and pitched by +0x30C + 0.3 (unreferenced)
// (height a local: VC6 moves a literal summand after m[2][3], as the client's second 1.0f)
Matrix3D AvatarClass::Get_Orbit_Camera()
{
	Set_Transform(MoveTransform);
	Matrix3D m = BodyObj->Get_Bone_Transform("skel_reference");
	float height = HeadHeight + 1.0f;	// NAME 2 builder
	m.Adjust_Z_Translation(height + 1.0f);
	m.Rotate_Z(OrbitAngle);
	m.Adjust_Translation(m.Get_X_Vector() * -11.0f);
	m.Rotate_Y(TiltAngle + 0.3f);
	return(m);
}

// 0x787450: the transform +0x330 set, then a camera 3.5 behind skel_reference (away from other), 3.5 aside, 8.5 up, looking at
// the point 7 above the middle between it and other's (the UI's 0x63D2F0)

Matrix3D AvatarClass::Get_Dialogue_Camera(RenderObjClass *other) {
	Set_Transform(MoveTransform);
	Matrix3D a = BodyObj->Get_Bone_Transform("skel_reference");
	Matrix3D b = other->Get_Bone_Transform("skel_reference");
	Vector3 up(0.0f, 0.0f, 1.0f);
	Vector3 center = (a.Get_Translation() + b.Get_Translation()) * 0.5f;
	Vector3 dir = center - a.Get_Translation();
	dir.Normalize();
	Vector3 side = Vector3::Cross_Product(up, dir);
	center.Z += 7.0f;
	Vector3 pos = a.Get_Translation() - side * 3.5f;
	pos += -dir * 3.5f;
	pos.Z += 8.5f;
	Vector3 x = center - pos;
	x.Normalize();
	Vector3 y = Vector3::Cross_Product(up, x);
	Vector3 z = Vector3::Cross_Product(x, y);
	Matrix3D m(x, y, z, pos);
	m.Re_Orthogonalize();
	return(m);
}

// 0x787A90: the camera matrix, behind the avatar (0x787130, inlined) while +0x2F5 is set, else at its head (0x786EB0);
// the UI's 0x63BDB0 / 0x63C080 call it
Matrix3D AvatarClass::Get_Camera_Transform()
{
	if (IsThirdPerson) {
		return(Get_Orbit_Camera());
	}
	return(Get_Chase_Camera());
}

// 0x787DE0
Matrix3D AvatarClass::Get_Previous_Transform()
{
	Matrix3D m = MoveTransform;	// NAME 1 neutral
	m.Adjust_Translation(-FrameStep);
	return m;
}

// 0x787F40: the frame's step +0x360 taken back off +0x330, swept as the collision object's box (0.1 up) against obj;
// on a hit the step slides along the wall's normal flattened to XY; the step is put back on +0x330 (the UI's 0x63BC30)
bool AvatarClass::Slide_Along_Collision(RenderObjClass *obj)
{
	if (obj) {
		if (FrameStep.Length() != 0.0f) {
			CastResultStruct result;
			bool hit = false;
			MoveTransform.Adjust_Translation(-FrameStep);
			Matrix3D tm(true);
			tm.Set_Translation(Get_Transform().Get_Translation());
			AABoxClass box;
			CollisionObj->Get_Obj_Space_Bounding_Box(box);
			box.Center.Z += 0.1f;
			OBBoxClass obox(box.Center, box.Extent);
			OBBoxClass world;
			OBBoxClass::Transform(tm, obox, &world);
			OBBoxCollisionTestClass test(world, FrameStep, &result, COLLISION_TYPE_0);	// NAME 1 neutral
			Matrix3D objtm = obj->Get_Transform();
			Matrix3D inv;
			objtm.Get_Orthogonal_Inverse(inv);
			OBBoxCollisionTestClass local_test(test, inv);
			if (obj->Cast_OBBox(local_test)) {
				hit = true;
				Vector3 normal;
				Matrix3D::Rotate_Vector(objtm, result.Normal, &normal);
				normal.Z = 0.0f;
				normal.Normalize();
				float d = Vector3::Dot_Product((MoveTransform.Get_Translation() + FrameStep * result.Fraction) - (MoveTransform.Get_Translation() + FrameStep), normal) + 0.001f;	// NAME 1 neutral
				FrameStep += normal * d;
			}
			MoveTransform.Adjust_Translation(FrameStep);
			return(hit);
		}
	}
	return(false);
}

// 0x7885D0
// (list clear(): the second clear() inlines the whole erase; the first one, budget spent, calls its iterator ++ 0x78A7F0 and erase 0x78A730)
void AvatarClass::Clear_Walk_Paths(bool second)
{
	std::list<Matrix3D *>::iterator it;
	if (second) {
		for (it = SavedWalkPath.begin(); it != SavedWalkPath.end(); ++it) {
			delete *it;
		}
		SavedWalkPath.clear();
	} else {
		for (it = WalkPath.begin(); it != WalkPath.end(); ++it) {
			delete *it;
		}
		WalkPath.clear();
	}
}

// 0x788700
void AvatarClass::Set_Walk_Goal(const Matrix3D &goal)
{
	Clear_Walk_Paths(false);
	Add_Walk_Goal(goal, true);
}

// 0x788730
void AvatarClass::Add_Walk_Goal(const Matrix3D &goal, bool trim)
{
	WalkPath.push_back(new Matrix3D(goal));
	if (trim) {
		for (int i = WalkPath.size() - 4; i > 0; i--) {	// NAME 1 neutral
			Pop_Walk_Goal();
		}
	}
}

// 0x788890
void AvatarClass::Pop_Walk_Goal()
{
	if (WalkPath.size() != 0) {
		delete WalkPath.front();
		WalkPath.pop_front();
	}
}

// 0x788900

void AvatarClass::Update_Path_Movement()
{
	while (WalkPath.size() != 0) {
		Vector3 pos = MoveTransform.Get_Translation();	// NAME 1 neutral
		Matrix3D *goal = WalkPath.front();	// NAME 2 builder
		Vector3 delta = goal->Get_Translation() - pos;
		float dist = delta.Length();
		if (dist < 3.0f) {
			if (WalkPath.size() > 1) {
				Pop_Walk_Goal();
				continue;
			}
			Stop_Forward_Backward();

			float facing = Vector3::Dot_Product(MoveTransform.Get_X_Vector(), goal->Get_Y_Vector());	// NAME 2 builder
			if (fabs(facing) < 0.0436193f) {
				Stop_Turn();
				Pop_Walk_Goal();
				return;
			}
			if (facing < 0.0f) {
				Turn_Left((float)fabs(facing));
			} else {
				Turn_Right((float)fabs(facing));
			}
			return;
		}
		Vector3 dir = delta; dir.Normalize();
		float side = Vector3::Dot_Product(MoveTransform.Get_Y_Vector(), dir); float forward = Vector3::Dot_Product(MoveTransform.Get_X_Vector(), dir); // NAME 2 [forward]: inferred name for the X-axis/direction dot product	// NAME 1 neutral
		Vector3 goal_x = goal->Get_X_Vector();
		Vector3 my_x = MoveTransform.Get_X_Vector();	// NAME 1 neutral
		if (forward <= 0.0f
			&& Vector3::Dot_Product(my_x, goal_x) >= 0.0f
			&& dist <= 10.0f) {
			bool full = false;
			if (fabs(side) < 0.5) {
				if (MoveFlags & AVATAR_MOVE_FORWARD) {
					if (dist < 10.0f) {
						Stop_Forward_Backward_Inline();
						MoveFlags |= AVATAR_MOVE_BACKWARD;
					} else {
						full = true;
					}
				} else {
					MoveFlags |= AVATAR_MOVE_BACKWARD;
				}
			}
			if (side < 0.0f) {
				if (full) {
					Turn_Left(1.0f);
				} else {
					Turn_Left((float)fabs(side));
				}
			} else {
				if (full) {
					Turn_Right(1.0f);
				} else {
					Turn_Right((float)fabs(side));
				}
			}
			return;
		}
		if (fabs(side) < 0.5) {
			if (MoveFlags & AVATAR_MOVE_BACKWARD) {
				Stop_Forward_Backward_Inline(); MoveFlags |= AVATAR_MOVE_FORWARD;
			} else { MoveFlags |= AVATAR_MOVE_FORWARD; }

		}
		if (side < 0.0f) {
			Turn_Right((float)fabs(side));
		} else {
			Turn_Left((float)fabs(side));
		}
		return;
	}
}































// 0x788EF0
// the teleport effect dropped at once (charview 0x67B390)
// (exact once +0x370 / +0x374 are RefCountPtrs)
void AvatarClass::Clear_Teleport_Effect()
{
	if (TeleportObj) {
		TeleportObj->Set_Animation();
		TeleportObj->Remove();
		TeleportObj = NULL;
	}
	if (TeleportAnim) {
		TeleportAnim = NULL;
	}
	TeleportMode = TELEPORT_NONE;
	TeleportShowTime = -100.0f;
	TeleportTimeLeft = 0.0f;
}

// 0x788F90
// the teleport effect 'av_tele0N' and its animation into +0x370 / +0x374, put in the body's scene on the avatar,
// hidden until 0x7896B0 plays it; +0x37C the time it runs, +0x378 the time left at which 0x7897D0 shows / hides the body
// the reset is 0x788EF0 called (its operator=(NULL) pair out of line), case 2's hide is 0x786370(true), the render objects Create_NEW (the client calls 0x47D2E0, 0x77DA20's Create_NEW) and the matrix copy-constructed (terra50 v41, B12)
void AvatarClass::Start_Teleport_Effect(int mode)
{
	if (BodyObj == NULL || TeleportMode == mode) {
		return;
	}
	Clear_Teleport_Effect();









	TeleportMode = mode;
	if (mode == 0) {
		return;
	}
	switch (mode) {
		case TELEPORT_BEAM_OUT:
			TeleportObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("av_tele01"));
			TeleportAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("av_tele01a.Av_tele01a-1"));
			TeleportShowTime = 0.7f;
			TeleportTimeLeft = 3.2f;
			break;
		case TELEPORT_BEAM_IN:
			TeleportObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("av_tele03"));
			TeleportAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("av_tele03a.Av_tele03a-1"));
			Hide_Avatar(true);





			TeleportShowTime = 0.5f;
			TeleportTimeLeft = 1.0f;
			break;
		case TELEPORT_DISAPPEAR:
			TeleportObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("av_tele02"));
			TeleportAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("av_tele02a.Av_tele02a-1"));
			TeleportShowTime = 0.5f;
			TeleportTimeLeft = 1.0f;
			break;
		case TELEPORT_APPEAR:
			TeleportObj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("av_tele04"));
			TeleportAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim("av_tele04a.Av_tele04a-1"));
			Hide_Avatar(true);
			TeleportShowTime = 0.0f;
			TeleportTimeLeft = 0.5f;
			break;
	}
	Unknown_496AE0(TeleportObj.Peek(), true);
	BodyObj->Peek_Scene()->Add_Render_Object(TeleportObj.Peek());
	if (!KeepMoveTransform) {
		TeleportObj->Set_Transform(Get_Transform());
	} else {
		Matrix3D m(MoveTransform);	// NAME 1 neutral

		TeleportObj->Set_Transform(m);
	}
	TeleportObj->Set_Hidden(1);
	TeleportObj->Set_Animation_Hidden(1);
}

// 0x7896B0
// the teleport effect 'mode' (0x788F90) shown and its animation played once (charview 0x67B390: 4, ui_avsel 0x55D9C0: 1)
// (its tail is 0x788EF0 inlined)
void AvatarClass::Trigger_Teleport(int mode)
{
	Start_Teleport_Effect(mode);
	if (TeleportObj) {
		if (TeleportAnim) {
			Reset_All_Texture_Mappers(TeleportObj.Peek(), false);
			TeleportObj->Set_Animation(TeleportAnim.Peek(), 0.0f, RenderObjClass::ANIM_MODE_ONCE);
			TeleportObj->Set_Hidden(0);
			TeleportObj->Set_Animation_Hidden(0);
			return;
		}
	}
	Clear_Teleport_Effect();












}

// 0x7897D0
// (the teardown written in both branches)
void AvatarClass::Update_Teleport_Effect()
{
	if (TeleportMode == TELEPORT_NONE) {
		return;
	}
	if (TeleportObj != NULL && TeleportAnim != NULL) {
		TeleportTimeLeft -= (float)WW3D::Get_Frame_Time() / 1000.0f;
		if (TeleportTimeLeft <= TeleportShowTime) {
			TeleportShowTime = -100.0f;
			if (TeleportMode == TELEPORT_BEAM_IN || TeleportMode == TELEPORT_APPEAR) {
				if (BodyObj) BodyObj->Set_Hidden(0);
				if (HeadObj) HeadObj->Set_Hidden(0);
			} else {
				if (BodyObj) BodyObj->Set_Hidden(1);
				if (HeadObj) HeadObj->Set_Hidden(1);
			}
		}
		if (TeleportTimeLeft <= 0.0f) {
			if (TeleportObj) {
				TeleportObj->Set_Animation();
				TeleportObj->Remove();
				TeleportObj = NULL;
			}
			if (TeleportAnim) {
				TeleportAnim = NULL;
			}
			TeleportMode = TELEPORT_NONE;
			TeleportShowTime = -100.0f;
			TeleportTimeLeft = 0.0f;
		}
	} else {
		if (TeleportObj) {
			TeleportObj->Set_Animation();
			TeleportObj->Remove();
			TeleportObj = NULL;
		}
		if (TeleportAnim) {
			TeleportAnim = NULL;
		}
		TeleportMode = TELEPORT_NONE;
		TeleportShowTime = -100.0f;
		TeleportTimeLeft = 0.0f;
	}
}
































































































// 0x7899F0: the personality's body animation by tag played as the gesture, from frame with flags (0x789C10 inlined;
// the UI's 0x53CD60 calls it; FAIL_IFs on the client's lines 3895 / 3898 / 3901: '!anim' tests the tag, not the result)
void AvatarClass::Play_Body_Anim_Tag(const char *anim, float frame, int flags)
{
	FAIL_IF(!Get_NLP()) return;
	PersonalityClass *personality = Get_NLP()->Personality;

	FAIL_IF(!personality) return;
	PersonalityClass::BAnimStruct *body_anim = personality->Find_BAnim(anim);

	FAIL_IF(!anim) return;
	std::string name = Format_Body_Anim_Name(body_anim->AnimNumber);	// NAME 2 builder
	Play_Body_Animation(name.c_str());
	Set_Gesture_Stop_Frame(frame, flags);
}







// 0x789C10: the gesture's frame to stop at (below 0: its frame now, flags | 1)
// (one store of flags after the if: the client's write-back of flags | 1 into the parameter)
void AvatarClass::Set_Gesture_Stop_Frame(float frame, int flags)
{
	int i;
	if (GestureAnims[1]) i = 1;
	else if (GestureAnims[0]) i = 0;
	else { G_ASSERT(false);
		return;
	}
	if (frame < 0.0f) {
		GestureStopFrames[i] = GestureFrames[i];
		flags |= 1;
	} else {
		GestureStopFrames[i] = frame;
	}
	GestureFlags[i] = flags;
}

// 0x789CD0
void AvatarClass::Clear_Gesture_Slot(int slot)
{
	GestureAnims[slot] = NULL;
	IsGestureDone[slot] = false;
	GestureFrames[slot] = 0.0f;
	GestureStopFrames[slot] = 0.0f;
	GestureFlags[slot] = -1;
}

// 0x789D40
bool AvatarClass::Is_Gesture_Active()
{
	if (GestureAnims[1]) {
		return GestureFlags[1] != -1;
	}
	return GestureFlags[0] != -1;
}

// 0x789D80: the accessory's meshes '<part>0'..'<part>4' copied into the head prototype as LOD models,
// each into the LOD that holds it in the accessory
// (the sub-object and its clone RefCountPtr locals, Create_Get 0x474080)
void AvatarClass::Attach_Accessory_Meshes(RefCountPtr<RenderObjClass> *slot, const char *part)
{
	if (HeadSource == NULL || *slot == NULL || part == NULL) {
		return;
	}
	char name[64];
	for (int i = 0; i < 5; i++) {
		_snprintf(name, 0x40, "%s%d", part, i);
		RefCountPtr<RenderObjClass> sub = Create_Get((*slot)->Get_Sub_Object_By_Name(name));
		if (sub && sub->Class_ID() == RenderObjClass::CLASSID_MESH) {
			HLodClass *head = (HLodClass *)HeadSource.Peek();
			HLodClass *source = (HLodClass *)slot->Peek();
			RefCountPtr<RenderObjClass> copy = Create_Get(sub->Clone());
			Unknown_496AE0(copy.Peek(), true);
			copy->Set_Container(NULL);
			for (int lod = 0; lod < source->Get_Lod_Count(); lod++) {
				for (int j = 0; j < source->Get_Lod_Model_Count(lod); j++) {
					if (sub.Peek() == source->Peek_Lod_Model(lod, j)) {
						head->Add_Lod_Model(lod, copy.Peek(), 0);
						Unknown_496AE0(HeadSource.Peek(), true);
						lod = 100;
						break;
					}
				}
			}
		}
	}
}

// 0x789FE0
void AvatarClass::Remove_Accessory_Meshes(const char *part)
{
	if (HeadSource && part) {
		char name[64];
		for (int i = 0; i < 5; i++) {
			_snprintf(name, 0x40, "%s%d", part, i);
			RenderObjClass *robj = HeadSource->Get_Sub_Object_By_Name(name);
			if (robj) {
				HeadSource->Remove_Sub_Object(robj);
				robj->Release_Ref();
			}
		}
	}
}

// 0x78A080
void AvatarClass::Suspend_Walk_Path()
{
	if (WalkPath.size() != 0) {
		Clear_Walk_Paths(true);
		for (std::list<Matrix3D *>::iterator it = WalkPath.begin(); it != WalkPath.end(); ++it) {	// NAME 1 neutral
			Matrix3D *old_m = *it;
			Matrix3D *m = new Matrix3D(*old_m);
			SavedWalkPath.push_back(m);
		}
		Clear_Walk_Paths(false);
	}
	if (WalkState != 2) {
		AnimState = 0;
		WalkState = 2;
		ForceNextAnim = true;
	}
	MoveFlags &= 0xFFFC;
}

// 0x78A200
void AvatarClass::Resume_Walk_Path()
{
	if (SavedWalkPath.size() != 0) {
		Clear_Walk_Paths(false);
		for (std::list<Matrix3D *>::iterator it = SavedWalkPath.begin(); it != SavedWalkPath.end(); ++it) {	// NAME 1 neutral
			Matrix3D *old_m = *it;
			Matrix3D *m = new Matrix3D(*old_m);
			WalkPath.push_back(m);
		}
		Clear_Walk_Paths(true);
	}
	Clear_Animation_Queue();
}

// Layout (CS12, 2026-11-05): the functions stand in the client's address order, and blank lines put each assert and
// __LINE__ user on the client's line (D25): 0x77E830 725, 0x77E900 748, 0x7812A0 1415, 0x784C90 2728 ...

// Factory identity (claim #244): the twelve creation/clone call sites whose retail helper is
// 0x47D2E0 use EA's Create_NEW; getter/adopt sites at 0x474080 keep Create_Get. Both factories
// construct GET mode. These helper identities are inferred from distinct retail thunks and
// producer contracts; the original factory spellings are not recovered client symbols.
// The clone at 0x789E3F explicitly keeps Create_Get. No blanket creation/clone rename is intended.
// 0x780AF0 caches each name and advances the index between inner mesh cleanup and outer obj cleanup.
