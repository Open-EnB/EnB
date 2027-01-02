// Earth & Beyond client (reconstruction): app\client\unknown_78a910.h, the starbase avatar of unknown_78a910.cpp
// (constructor 0x78A910, 0x3E4 bytes; the .cpp's name is provisional). One definition of the class,
// unknown_78a910.cpp's; ui_starbase.cpp, ui_starbase_light.cpp and unknown_644e50.cpp held views of it (audit
// 2026-11-29, item #2).
#ifndef UNKNOWN_78A910_H  // NAME 1 [unknown_78a910.h]: named after unknown_78a910.cpp, whose name is provisional
#define UNKNOWN_78A910_H

#include <vector>
#include <string>
#include "avatar.h"
#include "..\..\wwlib\ref_ptr.h"
#include "matrix3d.h"

class AvatarDescriptionClass;
class EnvironmentMapManagerClass;
class RenderObjClass;
class HAnimClass;

// One of the avatar's idle animations (0x2C bytes; 0x78BB60 picks the one whose range holds a roll)
class AmbientActionsClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 5 of 8 slots (all-slot search), 6e-9 expected false; was Unknown78A910AnimStruct
{ public:
	AmbientActionsClass(int anim, int min, int max, const char *model, const char *motion)	// (0x78AD20 inlines it)  // NAME 3 agree qwen+sonnet [min, max, anim 1 neutral, model 1 neutral, motion 1 neutral, AmbientActionsClass 1 neutral]: neutral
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
class AvatarAmbientClass : public AvatarClass  // NAME 5 thunk confirmed; was StarbaseAvatarClass
{
public:
	AvatarAmbientClass(int a, AvatarDescriptionClass *desc, EnvironmentMapManagerClass *env_maps);	// 0x78A910 (ui_starbase.cpp's 0x642740)  // NAME 1 [a, AvatarAmbientClass 2 builder, desc 2 builder, env_maps 2 builder]: neutral
	virtual ~AvatarAmbientClass();				// 0x78AA80	// NAME 2 builder
	virtual void Update_Avatar();							// 0x78ACE0 (0x78B660 when +0x384 is 3, then the base's)  // NAME 2 builder; was Unknown_1C4

	void Unknown_78AD20(int anim, int min, int max, const char *model, const char *motion);	// 0x78AD20 (an idle animation added; +0x3C0 the largest top)  // NAME 1 neutral [anim 1 neutral, min 3 agree, max 3 agree, model 1 neutral, motion 1 neutral]: neutral
	void Unknown_78B010(const Matrix3D &tm);			// 0x78B010 (a walk point to +0x398; +0x3BA set)  // NAME 1: neutral  // NAME 1 [tm]: neutral
	void Unknown_78B290(const Matrix3D &tm);			// 0x78B290 (a walk point to +0x3A8)  // NAME 1: neutral  // NAME 1 [tm]: neutral
	void Unknown_78B530(int a, int b, int c, int d);	// 0x78B530 (+0x3C4..+0x3D0)  // NAME 1: neutral  // NAME 1 [a, b, c, d]: neutral
	void Set_Sequential(bool a);						// 0x78B570 (+0x3B8 = !a; the idle animation's model dropped; ui_starbase.cpp's 0x638DA0 / 0x63D2F0)  // NAME 3 agree qwen+sonnet [a 1 neutral]; was Unknown_78B570: neutral
	void Reset_Idle_Timer();								// 0x78B610 (+0x3D4 cleared, +0x3D8 a roll between +0x3C4 and +0x3C8)  // NAME 3 agree qwen+sonnet; was Unknown_78B610: neutral
	void Unknown_78B660();								// 0x78B660 (the idle: after +0x3D8 seconds an animation or a walk)  // NAME 1: neutral
	void Unknown_78BEA0();								// 0x78BEA0 (defined last: the destructor, 0x78B570 and 0x78B660 inline it; the destructor keeps std::copy out of line only with it)  // NAME 1: neutral (D10)
	void Unknown_78B810();								// 0x78B810 (0x78B660, mode +0x3BA set)	// NAME 1 neutral
	void Unknown_78BA20();								// 0x78BA20 (0x78B660, else; 0x78B810 when the two lists differ in size)	// NAME 1 neutral
	void Play_Idle_Animation();								// 0x78BB60 (0x78B660: an idle animation by a roll)	// NAME 3 agree qwen+sonnet; was Unknown_78BB60

	int Unknown384;										// +0x384 (the constructor's first argument; 3: 0x78ACE0 runs 0x78B660)	// NAME 1 neutral
	std::vector<AmbientActionsClass> Unknown388;	// +0x388 (the idle animations)	// NAME 1 neutral
	std::vector<Matrix3D> Unknown398;					// +0x398 (walk points)  // NAME 1: neutral
	std::vector<Matrix3D> Unknown3A8;					// +0x3A8 (walk points)  // NAME 1: neutral
	bool Unknown3B8;									// +0x3B8	// NAME 1 neutral
	bool Sequential;									// +0x3B9 (set: walk through the points between)	// NAME 3 agree qwen+sonnet; was Unknown3B9
	bool HasWalkPoints;									// +0x3BA (0x78B660: 0x78B810, else 0x78BA20)	// NAME 3 agree qwen+sonnet; was Unknown3BA
	bool Unknown3BB;									// +0x3BB (1 from the constructor: point 1 at most)	// NAME 1 neutral
	int Unknown3BC;										// +0x3BC (the point it stands at)	// NAME 1 neutral
	int Unknown3C0;										// +0x3C0 (the idle roll's top)	// NAME 1 neutral
	int MinWait;										// +0x3C4 (5 from the constructor; the delay roll's bottom)	// NAME 3 agree qwen+sonnet; was Unknown3C4
	int MaxWait;										// +0x3C8 (15 from the constructor; the delay roll's top)	// NAME 3 agree qwen+sonnet; was Unknown3C8
	int RelocateChance;										// +0x3CC (33 from the constructor; rolls above it play an animation)	// NAME 3 agree qwen+sonnet; was Unknown3CC
	int ActionChance;										// +0x3D0 (67 from the constructor)	// NAME 3 agree qwen+sonnet; was Unknown3D0
	float IdleTimer;									// +0x3D4	// NAME 3 agree qwen+sonnet; was Unknown3D4
	float Unknown3D8;									// +0x3D8 (1.0 from the constructor)	// NAME 1 neutral
	RefCountPtr<RenderObjClass> IdleModel;				// +0x3DC (the idle animation's model)	// NAME 3 agree qwen+sonnet; was Unknown3DC
	RefCountPtr<HAnimClass> IdleAnim;					// +0x3E0 (its animation)	// NAME 3 agree qwen+sonnet; was Unknown3E0
};

#endif // UNKNOWN_78A910_H
