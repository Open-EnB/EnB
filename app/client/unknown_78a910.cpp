// Earth & Beyond client (reconstruction): the starbase avatar, 0x78A910-0x78BEA0 (PROVISIONAL file, D137: no
// __FILE__; after avatar.cpp's object, before avatar_file's): the constructor 0x78A910 (over avatar.cpp's
// 0x77B870; tables 0xB04808 / 0xB047F0 / 0xB047EC), the destructor, the idle animations and walk points
// (0x78ACE0-0x78BB60; TG3, OD1). Notes at the end.
#include <stdio.h>
#include <vector>
#include <string>
#include "avatar.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\hanim.h"
#include "..\..\ww3d2\hmorphanim.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwlib\ref_ptr.h"
#include "matrix3d.h"
#include "random.h"
#include <hash_map.h>	// its __stl_prime_list copy, the client's 0xB04764 before AvatarAmbientClass's vtables (which hash_map header: interim)
#include "..\main\unknown_4441e0.h"	// GlobalRandom 0xBDBB84

static const char *Unknown_B9D55C[2] = { "AMDEFAULTSKEL", "AFDEFAULTSKEL" };	// NAME 1 [Unknown_B9D55C]: neutral (D10): this object's own copy of avatar.cpp's 0xB9CD28






















#include "unknown_78a910.h"	// AmbientActionsClass, StarbaseAvatarClass







































// 0x78A910
AvatarAmbientClass::AvatarAmbientClass(int a, AvatarDescriptionClass *desc, EnvironmentMapManagerClass *env_maps)
	: AvatarClass(desc, true, false, env_maps),
	  Unknown384(a),
	  Unknown3B8(false),
	  Sequential(false),
	  HasWalkPoints(false),
	  Unknown3BB(true),
	  Unknown3BC(0),
	  Unknown3C0(0),
	  MinWait(5),
	  MaxWait(15),
	  RelocateChance(33),
	  ActionChance(67),
	  IdleTimer(0.0f),
	  Unknown3D8(1.0f)
{
}

// 0x78AA80
AvatarAmbientClass::~AvatarAmbientClass()
{
	Unknown_78BEA0();
	Unknown388.clear();
	Unknown3A8.clear();
}

// 0x78ACE0
void AvatarAmbientClass::Update_Avatar()
{
	if (UpdateMode) {
		if (Unknown384 == 3) {
			Unknown_78B660();
		}
		AvatarClass::Update_Avatar();
	}
}

// 0x78AD20
void AvatarAmbientClass::Unknown_78AD20(int anim, int min, int max, const char *model, const char *motion)
{
	AmbientActionsClass entry(anim, min, max, model, motion);	// NAME 1 [entry]: neutral
	Unknown388.push_back(entry);
	if (Unknown3C0 < max) {
		Unknown3C0 = max;
	}
}

// 0x78B010
void AvatarAmbientClass::Unknown_78B010(const Matrix3D &tm)
{
	Unknown398.push_back(tm);
	HasWalkPoints = true;
}

// 0x78B290
void AvatarAmbientClass::Unknown_78B290(const Matrix3D &tm)
{
	Unknown3A8.push_back(tm);
}

// 0x78B530
void AvatarAmbientClass::Unknown_78B530(int a, int b, int c, int d)
{
	MinWait = a;
	MaxWait = b;
	RelocateChance = c;
	ActionChance = d;
}

// 0x78B570
void AvatarAmbientClass::Set_Sequential(bool a)
{
	Unknown3B8 = !a;
	Unknown_78BEA0();
}

// 0x78B610
void AvatarAmbientClass::Reset_Idle_Timer()
{
	IdleTimer = 0.0f;
	Unknown3D8 = (float)GlobalRandom(MinWait, MaxWait);
}

// 0x78B660
void AvatarAmbientClass::Unknown_78B660()
{
	if (IsIdle && !Unknown3B8) {
		Unknown_78BEA0();
		IdleTimer += (float)WW3D::Get_Frame_Time() / 1000.0f;
		if (IdleTimer > Unknown3D8) {
			int roll = GlobalRandom(0, RelocateChance + ActionChance);  // NAME 2 builder
			if (roll > RelocateChance && (!Unknown3BB || RelocateChance <= 0)) {
				Play_Idle_Animation();
			} else if (HasWalkPoints) {
				Unknown_78B810();
			} else {
				Unknown_78BA20();
			}
			IdleTimer = 0.0f;
			Unknown3D8 = (float)GlobalRandom(MinWait, MaxWait);
			Unknown3BB = false;
		}
	}
}

// 0x78B810
void AvatarAmbientClass::Unknown_78B810()
{
	if (Unknown398.size() != Unknown3A8.size()) {
		Unknown_78BA20();
	}
	int last = Unknown3A8.size() - 1;
	int index = GlobalRandom(0, last);  // NAME 2 builder
	if (Unknown3BB) {
		index = (last > 1) ? 1 : last;
	}
	if (Unknown3BC != index) {
		if (Sequential) {
			int i;
			if (index > Unknown3BC) {
				for (i = Unknown3BC + 1; i <= index; i++) {
					Add_Walk_Goal(Unknown398[i], false);
					if (i == index) {
						Add_Walk_Goal(Unknown3A8[i], false);
					}
				}
			} else {
				for (i = Unknown3BC - 1; i >= index; i--) {
					Add_Walk_Goal(Unknown398[i], false);
					if (i == index) {
						Add_Walk_Goal(Unknown3A8[i], false);
					}
				}
			}
		} else {
			Add_Walk_Goal(Unknown398[index], true);
			Add_Walk_Goal(Unknown3A8[index], true);
		}
		Unknown3BC = index;
	}
}

// 0x78BA20
void AvatarAmbientClass::Unknown_78BA20()
{
	int last = Unknown3A8.size() - 1;
	int index = GlobalRandom(0, last);  // NAME 2 builder
	if (Unknown3BB) {
		index = (last > 1) ? 1 : last;
	}
	if (Unknown3BC != index) {
		if (Sequential) {
			int i;
			if (index > Unknown3BC) {
				for (i = Unknown3BC + 1; i <= index; i++) {
					Add_Walk_Goal(Unknown3A8[i], false);
				}
			} else {
				for (i = Unknown3BC - 1; i >= index; i--) {
					Add_Walk_Goal(Unknown3A8[i], false);
				}
			}
		} else {
			Add_Walk_Goal(Unknown3A8[index], true);
		}
		Unknown3BC = index;
	}
}

// 0x78BB60
void AvatarAmbientClass::Play_Idle_Animation()
{
	int count = Unknown388.size();
	int roll = GlobalRandom(0, Unknown3C0);  // NAME 2 builder
	for (int i = 0; i < count; i++) {
		int min = Unknown388[i].Min;	// NAME 3 agree qwen+sonnet: neutral
		int max = Unknown388[i].Max;	// NAME 3 agree qwen+sonnet: neutral
		if (roll >= min && roll <= max) {
			char name[64];
			_snprintf(name, sizeof(name), "%s.ABANIM%02d-%02d", Unknown_B9D55C[Desc.Gender], (int)Desc.Personality, Unknown388[i].Anim);
			Play_Body_Animation(name);
			if (!Unknown388[i].Model.empty() && !Unknown388[i].Motion.empty()) {
				IdleModel = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown388[i].Model.c_str()));
				BodyObj->Add_Sub_Object(IdleModel.Peek());
				IdleAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim(Unknown388[i].Motion.c_str()));
				IdleModel->Set_Animation(IdleAnim.Peek(), 0.0f, RenderObjClass::ANIM_MODE_ONCE);
			}
			if (HeadMorph && (GestureAnims[0] || GestureAnims[1])) {
				HeadMorph->Release_Keys();
				Set_Default_Face_Keys();
				Set_Lip_Sync_Keys("");
				Apply_Head_Morph_Anim();
			}
			AnimState = 1;
			IsIdle = false;
			return;
		}
	}
}

void AvatarAmbientClass::Unknown_78BEA0()
{
	if (IdleModel) {
		IdleModel->Set_Animation();
		IdleModel->Remove();
		IdleModel = NULL;
	}
	if (IdleAnim) {
		IdleAnim = NULL;
	}
}

/*
**	Reconstruction notes (unknown_78a910.cpp)
**
**	* The object: the constructor 0x78A910 follows avatar.cpp's last template copies (0x78A3E0-0x78A900)
**	  and this file has its own copy of avatar.cpp's skeleton-name table (0xB9D55C against 0xB9CD28):
**	  another object, the starbase avatar (ui_starbase.cpp's 0x642740 constructs it; 0x638DA0 / 0x63D2F0
**	  call 0x78B570). The file's name is unknown (PROVISIONAL, D137).
**	* 0x78B810, 0x78BA20 and 0x78BB60 exact (TG3). 0x78BB60 reads an entry's Min and Max into locals
**	  before comparing (the client's roll stays in memory) and tests the strings with empty().
**	* 0x78A910-0x78B660 exact (OD1), with the compiler's own 0x78AA50, 0x78AF80 and the template copies after
**	  0x78BEA0. The constructor initialises every member in its list (all stores precede the vtables), so
**	  +0x3C4..+0x3D0 are four members, not an array. 0x78AD20 keeps its entry in a named local (+0x3C0 is
**	  compared before the entry dies). The destructor keeps std::copy<AmbientActionsClass *> out of
**	  line (0x78C4B0, operator= inlined in it) only when the release of +0x3DC / +0x3E0 is an inline helper
**	  (Unknown_78BEA0, also inlined by 0x78B570 and 0x78B660); written out, copy inlines.
*/
