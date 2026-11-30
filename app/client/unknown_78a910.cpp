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

extern RandomClass TheRandom;	// NAME 3 agree qwen+sonnet; was Unknown_BDBB84: neutral (D10), as eff_o.cpp's

static const char *Unknown_B9D55C[2] = { "AMDEFAULTSKEL", "AFDEFAULTSKEL" };	// NAME 1 [Unknown_B9D55C]: neutral (D10): this object's own copy of avatar.cpp's 0xB9CD28

// One of the avatar's idle animations (0x2C bytes; 0x78BB60 picks the one whose range holds a roll)
struct Unknown78A910AnimStruct	// NAME 1: neutral (D10)
{
	Unknown78A910AnimStruct(int anim, int min, int max, const char *model, const char *motion)	// (0x78AD20 inlines it)  // NAME 3 agree qwen+sonnet [min, max, anim 1 neutral, model 1 neutral, motion 1 neutral]: neutral
		: Anim(anim), Min(min), Max(max), Model(""), Motion("")
	{
		if (model) {
			Model = model;
		}
		if (motion) {
			Motion = motion;
		}
	}

	int Anim;											// +0x00 (the ABANIM number)  // NAME 3 agree qwen+sonnet: neutral
	int Min;											// +0x04  // NAME 3 agree qwen+sonnet: neutral
	int Max;											// +0x08  // NAME 3 agree qwen+sonnet: neutral
	std::string Model;									// +0x0C (a model added to the body)  // NAME 3 agree qwen+sonnet: neutral
	std::string Motion;									// +0x1C (its animation)  // NAME 3 agree qwen+sonnet: neutral
};

// The starbase avatar (0x3E4 bytes), declared as far as the rebuilt functions use it; the constructor's stores
class StarbaseAvatarClass : public AvatarClass	// NAME 3 agree qwen+sonnet; was Unknown78A910AvatarClass: neutral (D10)
{
public:
	StarbaseAvatarClass(int a, AvatarDescriptionClass *desc, EnvironmentMapManagerClass *env_maps);	// 0x78A910 (ui_starbase.cpp's 0x642740)  // NAME 1 [a]: neutral
	virtual ~StarbaseAvatarClass();				// 0x78AA80
	virtual void Unknown_1C4();							// 0x78ACE0 (0x78B660 when +0x384 is 3, then the base's)

	void Unknown_78AD20(int anim, int min, int max, const char *model, const char *motion);	// 0x78AD20 (an idle animation added; +0x3C0 the largest top)  // NAME 1 neutral [anim 1 neutral, min 3 agree, max 3 agree, model 1 neutral, motion 1 neutral]: neutral
	void Unknown_78B010(const Matrix3D &tm);			// 0x78B010 (a walk point to +0x398; +0x3BA set)  // NAME 1: neutral  // NAME 1 [tm]: neutral
	void Unknown_78B290(const Matrix3D &tm);			// 0x78B290 (a walk point to +0x3A8)  // NAME 1: neutral  // NAME 1 [tm]: neutral
	void Unknown_78B530(int a, int b, int c, int d);	// 0x78B530 (+0x3C4..+0x3D0)  // NAME 1: neutral  // NAME 1 [a, b, c, d]: neutral
	void Set_Sequential(bool a);						// 0x78B570 (+0x3B8 = !a; the idle animation's model dropped; ui_starbase.cpp's 0x638DA0 / 0x63D2F0)  // NAME 3 agree qwen+sonnet [a 1 neutral]; was Unknown_78B570: neutral
	void Reset_Idle_Timer();								// 0x78B610 (+0x3D4 cleared, +0x3D8 a roll between +0x3C4 and +0x3C8)  // NAME 3 agree qwen+sonnet; was Unknown_78B610: neutral
	void Unknown_78B660();								// 0x78B660 (the idle: after +0x3D8 seconds an animation or a walk)  // NAME 1: neutral
	void Unknown_78BEA0();								// 0x78BEA0 (defined last: the destructor, 0x78B570 and 0x78B660 inline it; the destructor keeps std::copy out of line only with it)  // NAME 1: neutral (D10)
	void Unknown_78B810();								// 0x78B810 (0x78B660, mode +0x3BA set)
	void Unknown_78BA20();								// 0x78BA20 (0x78B660, else; 0x78B810 when the two lists differ in size)
	void Play_Idle_Animation();								// 0x78BB60 (0x78B660: an idle animation by a roll)	// NAME 3 agree qwen+sonnet; was Unknown_78BB60

	int Unknown384;										// +0x384 (the constructor's first argument; 3: 0x78ACE0 runs 0x78B660)
	std::vector<Unknown78A910AnimStruct> Unknown388;	// +0x388 (the idle animations)
	std::vector<Matrix3D> Unknown398;					// +0x398 (walk points)  // NAME 1: neutral
	std::vector<Matrix3D> Unknown3A8;					// +0x3A8 (walk points)  // NAME 1: neutral
	bool Unknown3B8;									// +0x3B8
	bool Sequential;									// +0x3B9 (set: walk through the points between)	// NAME 3 agree qwen+sonnet; was Unknown3B9
	bool HasWalkPoints;									// +0x3BA (0x78B660: 0x78B810, else 0x78BA20)	// NAME 3 agree qwen+sonnet; was Unknown3BA
	bool Unknown3BB;									// +0x3BB (1 from the constructor: point 1 at most)
	int Unknown3BC;										// +0x3BC (the point it stands at)
	int Unknown3C0;										// +0x3C0 (the idle roll's top)
	int MinWait;										// +0x3C4 (5 from the constructor; the delay roll's bottom)	// NAME 3 agree qwen+sonnet; was Unknown3C4
	int MaxWait;										// +0x3C8 (15 from the constructor; the delay roll's top)	// NAME 3 agree qwen+sonnet; was Unknown3C8
	int RelocateChance;										// +0x3CC (33 from the constructor; rolls above it play an animation)	// NAME 3 agree qwen+sonnet; was Unknown3CC
	int ActionChance;										// +0x3D0 (67 from the constructor)	// NAME 3 agree qwen+sonnet; was Unknown3D0
	float IdleTimer;									// +0x3D4	// NAME 3 agree qwen+sonnet; was Unknown3D4
	float Unknown3D8;									// +0x3D8 (1.0 from the constructor)
	RefCountPtr<RenderObjClass> IdleModel;				// +0x3DC (the idle animation's model)	// NAME 3 agree qwen+sonnet; was Unknown3DC
	RefCountPtr<HAnimClass> IdleAnim;					// +0x3E0 (its animation)	// NAME 3 agree qwen+sonnet; was Unknown3E0
};

// 0x78A910
StarbaseAvatarClass::StarbaseAvatarClass(int a, AvatarDescriptionClass *desc, EnvironmentMapManagerClass *env_maps)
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
StarbaseAvatarClass::~StarbaseAvatarClass()
{
	Unknown_78BEA0();
	Unknown388.clear();
	Unknown3A8.clear();
}

// 0x78ACE0
void StarbaseAvatarClass::Unknown_1C4()
{
	if (Unknown204) {
		if (Unknown384 == 3) {
			Unknown_78B660();
		}
		AvatarClass::Unknown_1C4();
	}
}

// 0x78AD20
void StarbaseAvatarClass::Unknown_78AD20(int anim, int min, int max, const char *model, const char *motion)
{
	Unknown78A910AnimStruct entry(anim, min, max, model, motion);	// NAME 1 [entry]: neutral
	Unknown388.push_back(entry);
	if (Unknown3C0 < max) {
		Unknown3C0 = max;
	}
}

// 0x78B010
void StarbaseAvatarClass::Unknown_78B010(const Matrix3D &tm)
{
	Unknown398.push_back(tm);
	HasWalkPoints = true;
}

// 0x78B290
void StarbaseAvatarClass::Unknown_78B290(const Matrix3D &tm)
{
	Unknown3A8.push_back(tm);
}

// 0x78B530
void StarbaseAvatarClass::Unknown_78B530(int a, int b, int c, int d)
{
	MinWait = a;
	MaxWait = b;
	RelocateChance = c;
	ActionChance = d;
}

// 0x78B570
void StarbaseAvatarClass::Set_Sequential(bool a)
{
	Unknown3B8 = !a;
	Unknown_78BEA0();
}

// 0x78B610
void StarbaseAvatarClass::Reset_Idle_Timer()
{
	IdleTimer = 0.0f;
	Unknown3D8 = (float)TheRandom(MinWait, MaxWait);
}

// 0x78B660
void StarbaseAvatarClass::Unknown_78B660()
{
	if (Unknown220 && !Unknown3B8) {
		Unknown_78BEA0();
		IdleTimer += (float)WW3D::Get_Frame_Time() * 0.001f;
		if (IdleTimer > Unknown3D8) {
			int roll = TheRandom(0, RelocateChance + ActionChance);
			if (roll > RelocateChance && (!Unknown3BB || RelocateChance <= 0)) {
				Play_Idle_Animation();
			} else if (HasWalkPoints) {
				Unknown_78B810();
			} else {
				Unknown_78BA20();
			}
			IdleTimer = 0.0f;
			Unknown3D8 = (float)TheRandom(MinWait, MaxWait);
			Unknown3BB = false;
		}
	}
}

// 0x78B810
void StarbaseAvatarClass::Unknown_78B810()
{
	if (Unknown398.size() != Unknown3A8.size()) {
		Unknown_78BA20();
	}
	int last = Unknown3A8.size() - 1;
	int index = TheRandom(0, last);
	if (Unknown3BB) {
		index = (last > 1) ? 1 : last;
	}
	if (Unknown3BC != index) {
		if (Sequential) {
			int i;
			if (index > Unknown3BC) {
				for (i = Unknown3BC + 1; i <= index; i++) {
					Unknown_788730(Unknown398[i], false);
					if (i == index) {
						Unknown_788730(Unknown3A8[i], false);
					}
				}
			} else {
				for (i = Unknown3BC - 1; i >= index; i--) {
					Unknown_788730(Unknown398[i], false);
					if (i == index) {
						Unknown_788730(Unknown3A8[i], false);
					}
				}
			}
		} else {
			Unknown_788730(Unknown398[index], true);
			Unknown_788730(Unknown3A8[index], true);
		}
		Unknown3BC = index;
	}
}

// 0x78BA20
void StarbaseAvatarClass::Unknown_78BA20()
{
	int last = Unknown3A8.size() - 1;
	int index = TheRandom(0, last);
	if (Unknown3BB) {
		index = (last > 1) ? 1 : last;
	}
	if (Unknown3BC != index) {
		if (Sequential) {
			int i;
			if (index > Unknown3BC) {
				for (i = Unknown3BC + 1; i <= index; i++) {
					Unknown_788730(Unknown3A8[i], false);
				}
			} else {
				for (i = Unknown3BC - 1; i >= index; i--) {
					Unknown_788730(Unknown3A8[i], false);
				}
			}
		} else {
			Unknown_788730(Unknown3A8[index], true);
		}
		Unknown3BC = index;
	}
}

// 0x78BB60
void StarbaseAvatarClass::Play_Idle_Animation()
{
	int count = Unknown388.size();
	int roll = TheRandom(0, Unknown3C0);
	for (int i = 0; i < count; i++) {
		int min = Unknown388[i].Min;	// NAME 3 agree qwen+sonnet: neutral
		int max = Unknown388[i].Max;	// NAME 3 agree qwen+sonnet: neutral
		if (roll >= min && roll <= max) {
			char name[64];
			_snprintf(name, sizeof(name), "%s.ABANIM%02d-%02d", Unknown_B9D55C[Desc.Gender], (int)Desc.Personality, Unknown388[i].Anim);
			Play_Body_Animation(name);
			if (!Unknown388[i].Model.empty() && !Unknown388[i].Motion.empty()) {
				IdleModel = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown388[i].Model.c_str()));
				BodyObj->Add_Sub_Object(IdleModel.Peek());
				IdleAnim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim(Unknown388[i].Motion.c_str()));
				IdleModel->Set_Animation(IdleAnim.Peek(), 0.0f, 2);
			}
			if (HeadMorph && (Unknown0C0[0] || Unknown0C0[1])) {
				HeadMorph->Release_Keys();
				Unknown_782CA0();
				Unknown_782FF0("");
				Unknown_783470();
			}
			Unknown208 = 1;
			Unknown220 = false;
			return;
		}
	}
}

void StarbaseAvatarClass::Unknown_78BEA0()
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
**	  compared before the entry dies). The destructor keeps std::copy<Unknown78A910AnimStruct *> out of
**	  line (0x78C4B0, operator= inlined in it) only when the release of +0x3DC / +0x3E0 is an inline helper
**	  (Unknown_78BEA0, also inlined by 0x78B570 and 0x78B660); written out, copy inlines.
*/
