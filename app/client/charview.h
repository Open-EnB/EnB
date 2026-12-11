// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\charview.h (PROVISIONAL, after charview.cpp's __FILE__)
**
**	charview.cpp's CharacterViewClass: the front end's view (login, galaxy and character select, the
**	character and ship creators), 0x514 bytes, vtable 0xAFBD5C (24 slots). LoginTaskClass makes it
**	(Create_Character_View 0x769D60) and hands it the step; its +0x08 builds the step's screen.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CHARVIEW_H  // NAME 2 d24 [charview.h]: the header of charview.cpp (its __FILE__ 'e:\build\beta\G\app\Client\charview.cpp')
#define CHARVIEW_H

#include "sclient.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\shipcust_desc.h"
#include "vector2.h"
#include "vector3.h"
#include "vector4.h"
#include <string>
#include <queue>

class LoginTaskClass;
class CameraClass;
class SimpleSceneClass;
class LayerClass;
class RenderObjClass;
class DazzleLayerClass;
class LightClass;
class HAnimClass;
class AudibleSoundClass;
class EnvironmentMapManagerClass;		// sclient.cpp's: env_map_manager.cpp's 'envmaps.ini' (0x24 bytes)
#include "rendobj.h"

#include "avatar.h"

// The view's modes (+0x1AC): the FAIL_IF 'mode < CHARACTER_POPUP_MESSAGE || mode >= CHARACTER_LASTVIEWMODE' (0x67A370)
// and the screens 0x679160 makes for them
enum CharacterViewModeType	// NAME 1 [CharacterViewModeType]: neutral (D10); NAME 2 builder [CHARACTER_POPUP_MESSAGE, CHARACTER_LASTVIEWMODE]: the FAIL_IF's
{
	CHARACTER_POPUP_MESSAGE = 0,						// 0x5DB670's screen
	CHARACTER_LASTVIEWMODE = 15
};

// What the view holds five of at +0x1D4 (0x10 bytes): the animation of the model of the same type (+0x1B8)
struct CharacterViewUnknown1D4Struct	// NAME 1: neutral (D10)
{
	CharacterViewUnknown1D4Struct() : Anim(NULL), Frame(0), Mode(0), Unknown0C(false), Reverse(false) {}
	HAnimClass *Anim;									// +0x00 (0x67AD30 gets it by name; the model's Set_Animation)  // NAME 2: what it holds
	float Frame;										// +0x04 (0x67AD30: -1)  // NAME 1: what it holds
	int Mode;											// +0x08 (0x67ADD0: 1, 0x67AE20 / 0x67AE60: 0)  // NAME 1: Set_Animation's mode
	bool Unknown0C;										// +0x0C (0x67AEA0 tests and clears it)
	bool Reverse;										// +0x0D (0x67AE60 sets it, 0x67AE20 clears it)	// NAME 3 agree qwen+sonnet; was Unknown0D
};

// What the view holds at +0x510: an AudibleSoundClass released by the destructor  // NAME 1: neutral (D10)
class CharacterViewSoundClass	// NAME 1: neutral (D10)
{
public:
	CharacterViewSoundClass() : Sound(NULL) {}
	~CharacterViewSoundClass();							// (inline in 0x678970)
	AudibleSoundClass *Sound;							// +0x00  // NAME 1: neutral
};

// The view's camera at +0x4C (0x1C bytes): a sub-object with an inline constructor (the constructor 0x678450
// matches only so: the try level's store follows the 45)
struct CharacterViewCameraStruct	// NAME 1: neutral (D10)
{
	CharacterViewCameraStruct() : Position(0.0f, 0.0f, 0.0f), Rotation(0.0f, 0.0f, 0.0f), Fov(45.0f) {}
	Vector3 Position;									// +0x00 (the frame translates by it)  // NAME 1: what the frame does with it
	Vector3 Rotation;									// +0x0C in degrees (the frame: Rotate_X, Rotate_Y, Rotate_Z)  // NAME 1: what the frame does with it
	float Fov;											// +0x18 the field of view in degrees (45; 0x67A290's Set_View_Plane)  // NAME 1: what 0x67A290 does with it
};

class CharacterViewClass : public UIViewClass	// NAME 1 [CharacterViewClass]: the task's member CharacterView (tsk_login.cpp's FAIL_IFs '!CharacterView')
{
public:
	CharacterViewClass(LoginTaskClass *task, int mode);	// 0x678450 (Create_Character_View 0x769D60 passes its Step)  // NAME 2 [mode]: the FAIL_IF's 'mode'
	// +0x00 the implicit destructor 0x678970 (it stores no vtable; deleting 0x678820)
	virtual void Init();							// +0x04 0x678B70 (the constructor calls it: the scenes, cameras, music, env maps)  // NAME 5 thunk confirmed
	virtual void Init_Interface();							// +0x08 0x679160: the mode's screen  // NAME 5 thunk confirmed
	virtual int Render(bool on);					// +0x0C 0x679930 (LoginTaskClass::Render passes true): the frame  // NAME 5 thunk confirmed [on 1]
	virtual void Shutdown();							// +0x10 0x679510 Shutdown (LoginTaskClass::Delete_Character_View)  // NAME 5 thunk confirmed
	virtual void On_Focus(bool on);					// +0x18 0x67A210 (the screen's +0x58 when on, +0x5C when not)  // NAME 5 thunk confirmed [on 1] ; was Unknown_18
	virtual CharacterViewClass *Unknown_28() { return(this); }		// +0x28 0x6787E0 (the screens' views give the character view)  // NAME 1 neutral: returns this (what the slot is for is not shown)
	virtual int Unknown_5C() { return(0); }				// +0x5C 0x678800

	// the inline accessors ui_login.cpp reads the view through
	DialogBoxInterface *Get_Message_Box() { return(Unknown34); }	// NAME 3 agree qwen+sonnet; was Get_Unknown034: neutral (D10)
	AvatarClass *Get_Unknown198() { return(NarratorRObj); }	// NAME 1: neutral (D10)
	int Get_Previous_Mode() { return(PreviousMode); }		// NAME 3 agree qwen+sonnet; was Get_Unknown1B0: neutral (D10)
	RenderObjClass *Peek_Model() { return(ViewRObjs[0]); }	// NAME 1: neutral (D10), as ui_avatr.cpp's
	CameraClass *Peek_Camera() { return(SceneCamera); }	// (ui_class.cpp's 0x574710 and ui_shard.cpp's 0x615A50 read +0x68 through it: eax, then ecx)  // NAME 2 builder: what it returns, as Peek_Model

	AvatarClass *Peek_Unknown194() { return(AvatarRObj); }	// (ui_avatr.cpp reads +0x194 through it)  // NAME 1: neutral (D10)
	void Set_Unknown1CD(bool on) { Unknown1CC[1] = on; }	// (ui_avatr.cpp's 0x554E80 sets +0x1CD through it: the client's eax)  // NAME 1 [Set_Unknown1CD, on]: neutral (D10)
	LayerClass *Get_Layer() { return(Unknown070); }	// (ui_avsel.cpp's 0x55E370 reads +0x70 through it)  // NAME 3 agree qwen+sonnet; was Get_Unknown070: neutral (D10)
	EnvironmentMapManagerClass *Peek_Environment_Map_Manager() { return(EnvironmentMapManager); }	// (ui_avsel.cpp's 0x55E370, charview.cpp's 0x67A440 and avatar cache read +0x3A4 through it)  // NAME 2 builder: what it returns, as SpaceClientClass's
	void Set_Avatar_Description(AvatarDescriptionClass desc);			// 0x5594B0 (+0x88 = desc, by value; out of line in ui_avatr.cpp, ui_avsel.cpp calls it)  // NAME 5 thunk probable [desc 1]
	void Set_Ship_Desc(const ShipCustomizationDesc &desc) { ShipDesc = desc; }	// (ui_avsel.cpp's 0x55D060 copies +0x244 through it: the copy one inline level deep, 0x55D8A0 out of line)  // NAME 3 agree qwen+sonnet [desc 2]; was Set_Unknown244: what it stores

	void Unknown_67A250();								// 0x67A250 (every +0x1CC set: 0x67A9B0)
	void Unknown_67A290(const Vector3 &position, const Vector3 &rotation, float fov);	// 0x67A290 (the camera's: +0x4C, +0x58, +0x64)  // NAME 1 [position, rotation, fov]: what it stores
	void Unknown_67A300();								// 0x67A300 (LoginTaskClass::Run: the screen off and released)
	void Unknown_67A370(int mode);						// 0x67A370 (the FAIL_IF 'mode < CHARACTER_POPUP_MESSAGE ...'): the mode's screen  // NAME 2 [mode]: the FAIL_IF's
	void Unknown_67A3F0();								// 0x67A3F0 (+0x194 released)
	void Unknown_67AB20(int type, const char *name);	// 0x67AB20 (the G_ASSERT 'ViewRObjs[type]'): the model of the type by name  // NAME 2 [type]: the assert's; NAME 1 [name]: what ui_login.cpp passes ('FE01A')
	void Unknown_67B7A0(int set);						// 0x67B7A0 (ui_avsel.cpp's and 0x574710's constructors: the two lights of the 3-D scene, the set's colours and directions)  // NAME 1 [set]: neutral
	void Unknown_67BBE0();								// 0x67BBE0 (0x67AB20, type 4: the two lights into +0x84)
	void Unknown_67A440(AvatarDescriptionClass *desc, bool copy);	// 0x67A440 (the G_ASSERT 'AvatarRObj': ui_avatr.cpp's player avatar, from desc or from a fresh description of its race, profession and gender)  // NAME 1 [desc, copy]: what it does with them
	void Remove_Narrator();								// 0x67A670 (+0x198 released)	// NAME 5 thunk probable; was Unknown_67A670
	void Unknown_67A8D0(bool off);						// 0x67A8D0 (the narrator walks off, or on)  // NAME 1 [off]: what it selects
	void Unknown_67A960();								// 0x67A960 (the narrator's Idle0)
	void Unknown_67ACE0(int type);						// 0x67ACE0 (the type's animation released)  // NAME 2 [type]: as 0x67AB20's
	bool Unknown_67AD30(int type, const char *name);	// 0x67AD30 (the type's animation by name: true when found)  // NAME 2 [type]: as 0x67AB20's; NAME 1 [name]: what ui_login.cpp passes
	void Unknown_67ADD0(int type);						// 0x67ADD0 (the animation started on the model, mode 1)  // NAME 2 [type]: as 0x67AB20's
	void Unknown_67AE20(int type);						// 0x67AE20  // NAME 2 [type]: as 0x67AB20's
	void Unknown_67AE60(int type);						// 0x67AE60  // NAME 2 [type]: as 0x67AB20's
	bool Unknown_67AEA0(int type);						// 0x67AEA0 (+0x0C tested and cleared)  // NAME 2 [type]: as 0x67AB20's
	void Unknown_67AED0(int type, bool first);			// 0x67AED0 (the animation set at its first frame, or its last)  // NAME 2 [type]: as 0x67AB20's; NAME 1 [first]: what it selects
	void Unknown_67B090();								// 0x67B090 (the narrator's walk; inlined in the frame)
	void Unknown_67B120();								// 0x67B120 (the narrator's idle; inlined in the frame)
	void Play_Music(const char *name);				// 0x67B1A0 (the music: the old one stopped, name looped)	// NAME 5 thunk probable [name 1]; was Unknown_67B1A0
	protected: void Stop_Music(); public:								// 0x67B220 (the music stopped)	// NAME 5 thunk probable; was Unknown_67B220
	void Unknown_67B320();								// 0x67B320 (the two avatars of +0x1A4 off the platform and released)
	void Unknown_67B390(int race, int profession);		// 0x67B390 (the cached male and female avatars of +0x3B8 onto the platform)  // NAME 1 [race, profession]: the cache's indices
	void Unknown_67B750();								// 0x67B750 (the lights of +0x3A8 released)
	void Unknown_67BB90();								// 0x67BB90 (the lights of +0x3B0 released)
	void Unknown_67C200(Vector2 *offsets, int size, int which);	// 0x67C200 (FAIL_IF 'size > MAX_OFFSET': +0x400's offsets out)  // NAME 2 builder [size]: the FAIL_IF's; NAME 1 [offsets, which]: neutral
	void Unknown_67C270(const Vector2 *offsets, int size, int which);	// 0x67C270 (FAIL_IF 'size > MAX_OFFSET': +0x400's offsets in)  // NAME 2 builder [size]: the FAIL_IF's; NAME 1 [offsets, which]: neutral
	void Unknown_67C2E0(Vector2 *out, int index);		// 0x67C2E0 (+0x4A0)  // NAME 1 [out, index]: neutral
	void Unknown_67C310(const Vector2 *in, int index);	// 0x67C310 (+0x4A0)  // NAME 1 [in, index]: neutral
	void Unknown_67C340(Vector3 *out, int index);		// 0x67C340 (+0x4B0)  // NAME 1 [out, index]: neutral
	void Unknown_67C380(const Vector3 *in, int index);	// 0x67C380 (+0x4B0)  // NAME 1 [in, index]: neutral
	void Unknown_67B270();								// 0x67B270 ('Are you sure you want to quit?')
	bool Unknown_67B2B0();								// 0x67B2B0 (the quit box answered: yes kills the kernel, no returns true)
	void Create_Narrator();								// 0x67A6C0 (the G_ASSERT 'NarratorRObj': the narrator made, walking on)  // NAME 5 thunk probable
	void Unknown_67B4F0(bool on);						// 0x67B4F0 (the model of type 4's 'platform' shown, or hidden)  // NAME 1 [on]: what it selects
	void Unknown_67C440(int index, bool now);			// 0x67C440 (+0x4D4 the colour index of 0xBE6018's three; with now, +0x4C8 too)  // NAME 1 [index, now]: what they select
	void Stop_Speech();								// 0x67C7B0 (the dialog stopped, the queue +0x4E0 emptied)	// NAME 5 thunk probable; was Unknown_67C7B0
	void Unknown_67A9B0(int type);						// 0x67A9B0 (ui_login.cpp: the destructor passes 0)  // NAME 2 [type]: 0x67AB20's G_ASSERT 'ViewRObjs[type]'
	void Unknown_67AF70(float time);					// 0x67AF70 (the frame passes the frame time in seconds)  // NAME 1 [time]: what the frame passes
	void Unknown_67BEB0();								// 0x67BEB0 (Shutdown: the eighteen avatars of +0x3B8 released)
	void Unknown_67BF20();								// 0x67BF20 (Unknown_04: avatar.cpp's models)
	void Unknown_67C530();								// 0x67C530 (the frame: +0x4C8 eased to +0x4D4, the type-3 model's 'box02' glows with it, the second light of +0x3B0 follows)
	void Unknown_67B5C0();								// 0x67B5C0 (no caller: the platform turned by +0x1A0, ViewRObjs[4] tested)
	void Unknown_67C1E0();								// 0x67C1E0 (no caller: empty)
	void Unknown_67C4C0(const Vector3 &color, bool now);	// 0x67C4C0 (no caller: +0x4D4 set to the colour; with now, +0x4C8 too)  // NAME 1 [color, now]: as 0x67C440's
	void Unknown_Inline_Platform();					// (inline in the frame 0x679930: the platform turned by +0x1A0)  // NAME 1: neutral (D10)
	void Queue_Speech(std::string name);				// 0x67C920 (ui_avsel / ui_avatr screens: a dialog queued on +0x4E0; an empty name is dropped)	// NAME 5 thunk probable [name 1]; was Unknown_67C920
	void Process_Speech();								// 0x67CBD0 (the frame, first: the next queued dialog when none plays)  // NAME 5 thunk probable; was Unknown_67CBD0
	void Unknown_67CD40();								// 0x67CD40 (no caller: the queue +0x4E0 emptied, as 0x67C7B0 without the dialog stop)
	// 0x67CEF0: the queue's pop_front, out of line (Shutdown)

	CharacterViewCameraStruct Camera;				// +0x4C the camera (0x67A290 sets it; the frame moves the model's CAMERA bone by it)	// NAME 3 agree qwen+sonnet; was Unknown04C
	CameraClass *SceneCamera;							// +0x68 the 3-D camera (Peek_Camera)	// NAME 2 builder: the camera of the 3-D scene +0x6C (Camera is +0x4C's placement); was Unknown068
	SimpleSceneClass *Unknown06C;						// +0x6C the 3-D scene
	LayerClass *Unknown070;								// +0x70 a layer of +0x6C / +0x68
	LayerClass *Unknown074;								// +0x74 a layer of the base's +0x1C / +0x20: what the screens are made over
	CameraClass *BackdropCamera;							// +0x78 the backdrop's camera (rendered first, with +0x7C)	// NAME 3 agree qwen+sonnet; was Unknown078
	SimpleSceneClass *BackdropScene;						// +0x7C	// NAME 3 agree qwen+sonnet; was Unknown07C
	CameraClass *Unknown080;							// +0x80 (rendered after the 3-D scene, with +0x84)
	SimpleSceneClass *Unknown084;						// +0x84
	AvatarDescriptionClass Unknown088;							// +0x88
	AvatarClass *AvatarRObj;				// +0x194 (0x67A440's G_ASSERT 'AvatarRObj')  // NAME 2 builder: the assert's
	AvatarClass *NarratorRObj;				// +0x198 (0x67A6C0's G_ASSERT 'NarratorRObj')  // NAME 2 builder: the assert's
	bool Unknown19C;									// +0x19C
	bool Unknown19D;									// +0x19D
	bool Unknown19E;									// +0x19E
	float PlatformAngle;									// +0x1A0 the platform's angle (the frame adds 0.2 per second)	// NAME 3 agree qwen+sonnet; was Unknown1A0
	AvatarClass *PlatformAvatars[2];			// +0x1A4 (avatar.cpp's, as +0x194)	// NAME 3 agree qwen+sonnet; was Unknown1A4
	int Mode;											// +0x1AC (0x67A370's FAIL_IF 'mode')  // NAME 2: the FAIL_IF's
	int PreviousMode;										// +0x1B0 the mode before (0x622180's screen tests it for 5)	// NAME 3 agree qwen+sonnet; was Unknown1B0
	InterfaceMemberClass *CurrentInterface;							// +0x1B4 the mode's screen (0x679160)	// NAME 3 agree qwen+sonnet; was Unknown1B4
	RenderObjClass *ViewRObjs[5];						// +0x1B8 (0x67AB20's G_ASSERT 'ViewRObjs[type]'; +0x1C8 has the 'platform' bone)  // NAME 2 builder: the assert's
	bool Unknown1CC[5];									// +0x1CC (tsk_login.cpp sets [1]..[4]; 0x67A250 clears them)
	CharacterViewUnknown1D4Struct Animations[5];		// +0x1D4	// NAME 3 agree qwen+sonnet; was Unknown1D4
	AudibleSoundClass *MusicSound;						// +0x224 'fe_music.mp3'	// NAME 3 agree qwen+sonnet; was Unknown224
	bool Unknown228;									// +0x228
	int Unknown22C;										// +0x22C (the frame counts it down before the narrator's next animation)
	DazzleLayerClass *Unknown230;						// +0x230
	int Unknown234;										// +0x234
	int Unknown238;										// +0x238
	int Unknown23C;										// +0x23C
	int Unknown240;										// +0x240
	ShipCustomizationDesc ShipDesc;						// +0x244	// NAME 3 agree qwen+sonnet; was Unknown244
	EnvironmentMapManagerClass *EnvironmentMapManager;				// +0x3A4 'envmaps.ini' (ui_login.cpp's)	// NAME 3 agree qwen+sonnet; was Unknown3A4
	LightClass *SceneLights[2];							// +0x3A8 the two lights of the 3-D scene +0x6C (0x67B7A0; removed with the model of type 1 or 2)	// NAME 3 agree qwen+sonnet; was Unknown3A8
	LightClass *PlatformLights[2];							// +0x3B0 the two lights of the model of type 4 (0x67BBE0)	// NAME 3 agree qwen+sonnet; was Unknown3B0
	AvatarClass *AvatarCache[3][3][2];		// +0x3B8 an avatar for each race, profession and gender (0x67BF20, avatar.cpp's 0x77B870)	// NAME 3 agree qwen+sonnet; was Unknown3B8
	Vector2 TextureOffsets[10][2];							// +0x400 ten pairs of texture offsets (0.5 each; 0x67C200 / 0x67C270 by the pair's index)	// NAME 3 agree qwen+sonnet; was PrimeQ
	Vector2 Unknown4A0[2];								// +0x4A0 (0.5, 0.5)
	Vector3 Unknown4B0[2];								// +0x4B0 (0.5, 0.5, 1)
	Vector3 Unknown4C8;									// +0x4C8 (Unknown_04: the colour at 0xBE6018)
	Vector3 TargetGlowColor;									// +0x4D4 (likewise)	// NAME 3 agree qwen+sonnet; was Unknown4D4
	static Vector3 Glow_Colors[3];								// 0xBE6018: the three glow colours (a class static: its initialiser 0x67C3C0 stands behind Unknown_67C380, after its first use in the constructor)  // NAME 3 agree qwen+sonnet; was Unknown_BE6018: neutral (D10)
	std::queue<std::string> DialogQueue;					// +0x4E0 (the destructor pops it)	// NAME 3 agree qwen+sonnet; was Unknown4E0
	CharacterViewSoundClass DialogSound;					// +0x510	// NAME 3 agree qwen+sonnet; was Unknown510
};

#endif //CHARVIEW_H
