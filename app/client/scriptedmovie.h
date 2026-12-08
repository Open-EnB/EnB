// Earth & Beyond client (reconstruction): app\client\scriptedmovie.h, scriptedmovie.cpp's view and what it holds. Out of
// sclient.h, where it stood above SpaceClientClass: sclient's object emits RefCountPtr<Font3DInstanceClass>'s members
// (0x755C00, 0x755C30) after the +0x1394 hash_map's (0x755BD0), so SpaceClientClass's Font is the first to name that type
#ifndef __SCRIPTEDMOVIE_H  // NAME 2 d24 [scriptedmovie.h]: by convention (D24) from the client's scriptedmovie.cpp
#define __SCRIPTEDMOVIE_H

#include "sclient.h"

class ScriptedMovieLineClass;			// one line of the script (scriptedmovieline.h)
// (the scripted movie's effects are eff_o.cpp's EffectClass: scriptedmovie.cpp includes eff_o.h first)
// a timed effect of the scripted movie (8 bytes, in a vector at +0x148)
struct ScriptedMovieEffectStruct	// NAME 1: neutral (D10)
{
	int ID;												// +0x00: the effect's id  // NAME 2: what Unknown_50 gets
	unsigned int EndTime;								// +0x04  // NAME 2: what 0x807520 compares
};

class SClientMovieCallbackClass;

// The scripted movie view (constructor 0x8000C0, 0x178 bytes; SpaceClientClass 0x74BD90 makes it, 0x74BF00 deletes it)
// what the scripted movie view's +0x4C points to: ClientInterface (its +0x00 returns the client, ClientClass of client.h:
// Get_Client()'s Add_Effect +0x48 (the effect commands), Get_Effect +0x50 (0x807520), +0x1C (Skip_Frames))

class ScriptedMovieInterfaceClass	// NAME 1: neutral (D10)
{
public:
	virtual ClientClass *Unknown_00();					// +0x00: the client (Skip_Frames 0x8097D0 asks its +0x1C)
	virtual void Unknown_04(CameraClass *camera);		// +0x04 (0x8023A0: the view's camera or NULL)  // NAME 1 [camera]: what 0x8023A0 passes
};
// a Vector3 that fades to a target (0x24 bytes; the scripted movie view's +0x88 and +0xAC): 0x80A5A0 steps it
class ScriptedMovieFadeClass	// NAME 1: neutral (D10)
{
public:
	ScriptedMovieFadeClass();							// 0x80A570: all zero
	void Unknown_80A5A0(float time);					// 0x80A5A0: one step on (time times the rate, stopping at the target)  // NAME 1 [time]: neutral
	void Unknown_80A730(float time, Vector3 from, Vector3 to);	// 0x80A730: from to to over time  // NAME 1 [time, from, to]: neutral
	Vector3 Current;									// +0x00 (what the scene gets)  // NAME 2: what it holds
	Vector3 Target;										// +0x0C  // NAME 2: what it holds
	Vector3 Rate;										// +0x18: per unit of time  // NAME 2: what it holds
};

// one of the scripted movie's objects (0x0C bytes, in a vector at +0x58)
struct ScriptedMovieObjectStruct	// NAME 1: neutral (D10)
{	ScriptedMovieObjectStruct() : Mesh(NULL), Slot(-1), Unknown08(0) {}	// (Create_Object 0x804290 stores all three first)
	UIMeshClass *Mesh;									// +0x00  // NAME 2 builder: the asserts' '(*itor).Mesh'
	int Slot;											// +0x04: the script's slot number  // NAME 2: the user errors' 'Need slot number'
	int Unknown08;										// +0x08
};
struct ScriptedMovieBoneObjectStruct { RenderObjClass *RenderObject; int Bone; int ClientID; };	// 0x0C bytes at +0x100 (0x802D80; the destructor releases RenderObject); then one of the cameras (0x10 bytes, in a vector at +0x110)  // NAME 1: neutral (D10); NAME 2 builder [RenderObject, ClientID]: the asserts'; NAME 2 [Bone]: what it holds
struct ScriptedMovieCameraStruct  // NAME 2 builder: camera attachment and field of view for scripted movies
{
	ScriptedMovieCameraStruct() : RenderObject(NULL), Bone(-1), HFov(0.0f), VFov(0.0f) {}  // NAME 2 builder: default camera attachment
	ScriptedMovieCameraStruct(const ScriptedMovieCameraStruct &source_camera) { *this = source_camera; }  // NAME 2 builder [source_camera 2]: copies camera fields without changing reference counts
	ScriptedMovieCameraStruct &operator = (const ScriptedMovieCameraStruct &source_camera) { RenderObject = source_camera.RenderObject; Bone = source_camera.Bone; HFov = source_camera.HFov; VFov = source_camera.VFov; return(*this); }  // NAME 2 builder [source_camera 2]: @0x80B100; copies camera fields without changing reference counts
	RenderObjClass *RenderObject;						// +0x00: the model whose bone carries the camera  // NAME 2 builder: the assert's 'CameraList[CurrentCameraIndex].RenderObject'
	int Bone;											// +0x04  // NAME 2: Add_Sub_Object_To_Bone's argument
	float HFov;											// +0x08 (0: the camera's own)  // NAME 2: Set_View_Plane's argument
	float VFov;											// +0x0C  // NAME 2: Set_View_Plane's argument
};
class MeshSoundClass;	// meshsnd.h: meshsnd.cpp's sound on a model's bone (0x50 bytes, constructor 0x7ED1D0)
class ScriptedMovieViewClass : public UIViewClass	// NAME 2: SpaceClientClass's member 'ScriptedMovieView' (G_ASSERT l.4127)
{
public:
	ScriptedMovieViewClass(ClientTaskClass *task, const char *filename, SClientMovieCallbackClass *callback); virtual ~ScriptedMovieViewClass();	// 0x8000C0, 0x8008B0  // NAME 2 builder [ScriptedMovieViewClass, ~ScriptedMovieViewClass, task 2, filename 2, callback 2]: what 0x74BD90 passes (filename: the constructor hands it to 0x8099B0 as a const char *; mclient.cpp passes its file name)
	bool Unknown_802930();								// 0x802930 (SpaceClientClass::Do_Frame in view mode 6: true ends the movie, 0x74BF00)
	void Unknown_802960(KernelEventClass event);		// 0x802960 (SpaceClientClass::Do_Frame: the input events while the scripted movie view is up)  // NAME 1 [event]: what it gets
	void Unknown_8027C0();								// 0x8027C0 (G_ASSERTs 'CurrentCameraIndex < size' l.972, 973; 0x802960's key 0x22): the camera onto the next one of CameraList
	void Unknown_801860();								// 0x801860 (G_ASSERT 'ScriptedCamera', l.548): the +0x120 scene's pass
	void Unknown_8019A0();								// 0x8019A0 (G_ASSERT 'ScriptedCamera', l.589): the stars' pass
	bool Unknown_804A70(ScriptedMovieLineClass *params);	// 0x804A70 (G_ASSERTs 'StarsScene == NULL' / 'Stars == NULL', l.1598 / 1599): the star field (its system, 800, and polygon budget, 1000)  // NAME 1 [params]: neutral
	void Render_Orbitals(float znear, float zfar);		// 0x801AE0 (G_ASSERTs 'OrbitalScene' / 'ScriptedCamera', l.624 / 625; the render 0x8012C0): the orbital scene's pass  // NAME 5 thunk probable [znear 2, zfar 2] ; was Unknown_801AE0
	void Unknown_801C40(float znear, float zfar);		// 0x801C40 (G_ASSERTs 'ScriptedCamera' / 'BackgroundDazzleLayer', l.661 / 662): the background dazzle's pass  // NAME 2 [znear, zfar]: Set_Clip_Planes'
	private: void Get_Orbital_Clip_Planes(float *znear, float *zfar); public:		// 0x801D70 (G_ASSERTs 'ScriptedCamera' / 'OrbitalManager', l.702 / 703): the orbitals' clip planes for the camera's FOV (as the main view's 0x50CCF0)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_801D70
	ClientClass *Get_Client() { return(ClientInterface->Unknown_00()); }	// (inline: 0x807520's G_ASSERT 'Get_Client()')  // NAME 2 builder: the assert's
	void Unknown_807520(unsigned int time);				// 0x807520 (G_ASSERT 'Get_Client()', l.2546): the effects whose time is up ended  // NAME 1 [time]: neutral
	bool Unknown_803310(ScriptedMovieLineClass *line);	// 0x803310: one line's command run (false: not a command)  // NAME 1 [line]: neutral
	void Unknown_802B20();								// 0x802B20 (G_ASSERTs '*itor' l.1142, '!"Invalid command.  Ending Movie"' 1149): the script run up to the movie's time
	void Update_Ambient_Light(float time);					// 0x8022C0 (FAIL_IF 'ScriptedScene == NULL', l.832): the ambient light's fade one step on  // NAME 5 thunk probable [time 2] ; was Unknown_8022C0
	void Update_Fog(float time);					// 0x802330 (FAIL_IF 'ScriptedScene == NULL', l.855): the fog colour's fade one step on  // NAME 5 thunk probable [time 2] ; was Unknown_802330
	virtual void On_Focus(bool on);					// +0x18 0x8023A0 (the client's table 0xB07C84 holds it at ViewClass's +0x18; G_ASSERT 'ClientInterface', l.877)  // NAME 5 thunk confirmed [on 1] ; was Unknown_18
	void Unknown_802900();								// 0x802900: +0x6D set once +0x6C is
	void Unknown_802AD0(int arg);						// 0x802AD0: every sound of +0xF0 gets arg twice (0x7ED6C0)  // NAME 1 [arg]: neutral
	static void Unknown_802D30(); void Unknown_8099B0(const char *filename);	// 0x802D30 (G_ASSERT 'AssetManager', l.1178; the destructor inlines it): the unused assets released, the mesh renderer invalidated; 0x8099B0 (G_ASSERTs 'filename' l.3632, 'scriptfile' 3634; the constructor passes arg): the script loaded  // NAME 2 [filename]: the assert's
	bool End_Movie();								// 0x806AD0: +0x6E set	// NAME 3 agree qwen+sonnet; was Unknown_806AD0
	bool Unknown_809710();								// 0x809710: +0x7C cleared
	bool Unknown_809730();								// 0x809730: +0x7C set
	bool Attach_Camera(ScriptedMovieLineClass *params);		// 0x8052E0 (FAIL_IF lines 1780 / 1789, G_ASSERTs 1787 / 1791): the camera onto a bone of the slot's mesh  // NAME 2: the user error's 'Attach_Camera'; NAME 1 [params]: neutral
	bool Attach_To_Bone(ScriptedMovieLineClass *params);		// 0x805810 (FAIL_IF lines 1881 / 1885 / 1913, G_ASSERTs 1905 / 1906): an object onto a bone of the host's mesh  // NAME 2: the user error's 'Attach_To_Bone'; NAME 1 [params]: neutral
	bool Attach_Light_To_Bone(ScriptedMovieLineClass *params);	// 0x8059A0 (FAIL_IF lines 1923 / 1930 / 1954, G_ASSERTs 1926 / 1927 / 1947): a light onto a bone of the host's mesh  // NAME 2: the user error's 'Attach_Light_To_Bone'; NAME 1 [params]: neutral
	bool Set_Light_Intensity(ScriptedMovieLineClass *params);	// 0x806100 (FAIL_IF lines 2096-2104): Lights[slot]'s intensity  // NAME 2: the user error's 'Set_Light_Intensity'; NAME 1 [params]: neutral
	bool Set_Light_Far_Attenuation(ScriptedMovieLineClass *params);	// 0x806280 (FAIL_IF lines 2130-2138)  // NAME 2: the user error's 'Set_Light_Far_Attenuation'; NAME 1 [params]: neutral
	bool Set_Light_Ambient_Color(ScriptedMovieLineClass *params);	// 0x806440 (FAIL_IF lines 2170-2186)  // NAME 2: the user error's 'Set_Light_Ambient_Color'; NAME 1 [params]: neutral
	bool Set_Light_Specular_Color(ScriptedMovieLineClass *params);	// 0x806670 (FAIL_IF lines 2212-2228)  // NAME 2: the user error's 'Set_Light_Specular_Color'; NAME 1 [params]: neutral
	bool Set_Light_Diffuse_Color(ScriptedMovieLineClass *params);	// 0x8068A0 (FAIL_IF lines 2254-2270)  // NAME 2: the user error's 'Set_Light_Diffuse_Color'; NAME 1 [params]: neutral
	bool Set_Camera_Viewplane(ScriptedMovieLineClass *params);	// 0x806AF0 (FAIL_IF lines 2318 / 2323): the camera's view plane, in degrees  // NAME 5 thunk probable [params 2] ; was Set_Camera_View_Plane
	bool Shake_Camera(ScriptedMovieLineClass *params);		// 0x808220 (FAIL_IF lines 2905 / 2909, G_ASSERT 'CameraEffects' 2912)  // NAME 2: the user error's 'Shake_Camera'; NAME 1 [params]: neutral
	bool Set_Ambient_Light(ScriptedMovieLineClass *params);	// 0x808330 (FAIL_IF lines 2935-2946): the scene's ambient light, at once or faded over a time  // NAME 2: the user error's 'Set_Ambient_Light'; NAME 1 [params]: neutral
	private: bool Turn_Off_Fog(); public:								// 0x808840 (FAIL_IF 'ScriptedScene == NULL', l.3045): the scene's fog off	// NAME 5 thunk probable; was Unknown_808840
	bool Set_Screen_Fade_Color(ScriptedMovieLineClass *params);	// 0x808880 (FAIL_IF lines 3069-3081): the screen fade's colour over a time (0x7FFA30)  // NAME 2: the user error's 'Set_Screen_Fade_Color'; NAME 1 [params]: neutral
	bool Set_Screen_Fade_Opacity(ScriptedMovieLineClass *params);	// 0x808A00 (FAIL_IF lines 3107 / 3111): its opacity over a time (0x7FFBE0)  // NAME 2: the user error's 'Set_Screen_Fade_Opacity'; NAME 1 [params]: neutral
	bool Enable_Letterbox(ScriptedMovieLineClass *params, bool on);	// 0x808BB0 (FAIL_IF line 3167): the letterbox in or out over a time (0x7FF830)  // NAME 2: the user error's 'Enable_Letterbox'; NAME 1 [params, on]: neutral
	bool Set_Clip_Plane(ScriptedMovieLineClass *params);		// 0x808AD0 (FAIL_IF lines 3137 / 3141): the camera's clip planes  // NAME 2: the user error's 'Set_Clip_Plane'; NAME 1 [params]: neutral
	bool Stop_Audio(ScriptedMovieLineClass *params);			// 0x807020 (FAIL_IF line 2435): the sound of that name stopped  // NAME 2: the user error's 'Stop_Audio'; NAME 1 [params]: neutral
	bool Play_Animation(ScriptedMovieLineClass *params);		// 0x805000 (FAIL_IF lines 1673 / 1682, G_ASSERT 1679): the slot's animation (loop, two numbers)  // NAME 2: the user error's 'Play_Animation'; NAME 1 [params]: neutral
	bool Unknown_8051B0(ScriptedMovieLineClass *params);		// 0x8051B0 (FAIL_IF lines 1731 / 1740, G_ASSERT 1737; its user errors say Play_Animation): the slot's animation, held  // NAME 1 [params]: neutral
	bool Destroy_Object(ScriptedMovieLineClass *params);		// 0x8046E0 (FAIL_IF line 1494, G_ASSERT 'mesh' 1501): the slot's object deleted  // NAME 2: the user error's 'Destroy_Object'; NAME 1 [params]: neutral
	bool Toggle_Engine_Trails(ScriptedMovieLineClass *params, bool on);	// 0x808F00 (FAIL_IF line 3252, G_ASSERT 3258): the slot's engine trails (shiputils.cpp's 0x810750)  // NAME 2: the user error's 'Toggle_Engine_Trails'; NAME 1 [params, on]: neutral
	bool Hide_Object(ScriptedMovieLineClass *params, bool hide);	// 0x809890 (FAIL_IF line 3595, G_ASSERTs 3601 / 3602): the slot's model hidden or shown, its trails the other way  // NAME 2: the user error's 'Hide_Object'; NAME 1 [params, hide]: neutral
	bool Skip_Frames(ScriptedMovieLineClass *params);			// 0x8097D0 (FAIL_IF line 3567): +0x164 on by the frames at 30 a second  // NAME 2: the user error's 'Skip_Frames'; NAME 1 [params]: neutral
	bool Turn_On_Damage_Particles(ScriptedMovieLineClass *params); bool Unknown_809600(ScriptedMovieLineClass *params, int metal); bool Unknown_809750(bool value, ScriptedMovieLineClass *params); bool Create_Special_Effect_On_Object(ScriptedMovieLineClass *params); EffectClass *Unknown_8070C0(ClientClass *client, ScriptedMovieLineClass *params); int Unknown_803180(RenderObjClass *robj, const char *bone_name); int Unknown_802D80(RenderObjClass *model, const char *bone_name); bool Create_Special_Effect_Between_Objects(ScriptedMovieLineClass *params); bool Create_Special_Effect_Between_Bones(ScriptedMovieLineClass *params); bool Create_Special_Effect_Between_Object_And_Bone(ScriptedMovieLineClass *params); bool Create_Special_Effect_On_Bone(ScriptedMovieLineClass *params); bool Set_Fog(ScriptedMovieLineClass *params); bool Add_Camera(ScriptedMovieLineClass *params); bool Create_Skybox(ScriptedMovieLineClass *params); bool Create_Orbital(ScriptedMovieLineClass *params); virtual int Render(bool on); virtual void Shutdown(); virtual void Process(); void Unknown_802420(); bool Play_Audio(ScriptedMovieLineClass *params); bool Create_Object(ScriptedMovieLineClass *params, bool ship); bool Create_Light(ScriptedMovieLineClass *params, int type, bool from_bone); virtual SimpleSceneClass *Unknown_5C() { return(ScriptedScene); } virtual CameraClass *Unknown_54() { return(ScriptedCamera); } virtual CameraClass *Unknown_58() { return(ScriptedCamera); } void Unknown_8020B0(RenderObjClass *model, Vector3 a, Vector3 b, int metal); bool Change_Ship_Color(ScriptedMovieLineClass *params); bool Add_Name_Decal(ScriptedMovieLineClass *params); bool Add_Decal_To_Ship(ScriptedMovieLineClass *params);	// 0x808FD0 (FAIL_IF lines 3286-3298), 0x809600 (FAIL_IF 3452: MAKE_SHIP_CHROME / BRONZE / COPPER), 0x809750 (G_ASSERT 3533), 0x8020B0 (the ship's metal colours, shiputils.cpp's 0x80EFF0)  names: the user errors' 'Turn_On_Damage_Particles', 'Change_Ship_Color' (0x808C30), 'Add_Name_Decal' (0x8091B0), 'Add_Decal_To_Ship' (0x8093D0), 'Create_Special_Effect_On_Object' (0x808090), '..._Between_Objects' (0x807600), '..._Between_Bones' (0x8078D0), '..._Between_Object_And_Bone' (0x807BE0), '..._On_Bone' (0x807EB0), 'Set_Fog' (0x808590), 'Add_Camera' (0x805420), 'Create_Skybox' (0x804800), 'Create_Orbital' (0x804CA0), the render +0x0C (0x8012C0), the shutdown +0x10 (0x8010A0), the frame +0x14 (0x801E60), 'Play_Audio' (0x806BD0), 'Create_Object' (0x804290: CREATE_OBJECT 0 / CREATE_SHIP_OBJECT 1), 'Create_Light' (0x805B60: point 0, directional 1, from a bone; 0x802D80 a bone's object id; 0x8070C0 makes its effect, 0x803180 its object's id, +0x5C 0x800820 is the scene); [params, metal, a, b, model]: neutral; [value]: the assert's  // NAME 5 thunk confirmed [Turn_On_Damage_Particles, Unknown_809600, Unknown_809750, Create_Special_Effect_On_Object, Unknown_8070C0, Unknown_803180, Unknown_802D80, Create_Special_Effect_Between_Objects, Create_Special_Effect_Between_Bones, Create_Special_Effect_Between_Object_And_Bone, Create_Special_Effect_On_Bone, Set_Fog, Add_Camera, Create_Skybox, Create_Orbital, Render, Shutdown, Process, Unknown_802420, Play_Audio, Create_Object, Create_Light, Unknown_54, Unknown_58, Unknown_5C, Unknown_8020B0, Change_Ship_Color, Add_Name_Decal, Add_Decal_To_Ship, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, metal 1, metal 1, a 1, b 1, model 1, model 1, bone_name 1, value 2, client 1, robj 1, bone_name 1, on 2, ship 2, type 2, from_bone 2]: binary.md 5.11
	ScriptedMovieInterfaceClass *ClientInterface;		// +0x4C (0x8023A0's G_ASSERT)  // NAME 2 builder: the assert's
	CameraClass *ScriptedCamera;						// +0x50: the camera (Set_Camera_View_Plane, Set_Clip_Plane; 0x8023A0 hands it to ClientInterface's +0x04)  // NAME 5 assert: scriptedmovie.cpp l.548
	SimpleSceneClass *ScriptedScene;					// +0x54 (its ambient light +0x1C, its fog colour +0x2C)  // NAME 5 assert: scriptedmovie.cpp l.469
	std::vector<ScriptedMovieObjectStruct> Objects;		// +0x58: the script's objects by slot  // NAME 2: what it holds
	struct ScriptedMovieViewerSettingsStruct *ViewerSettings;	// +0x68 (scriptedmovie.cpp declares it; the shutdown 0x8010A0 calls its first member's slot +0x38)  // NAME 5 assert: scriptedmovie.cpp l.315
	bool Unknown6C;										// +0x6C
	bool Unknown6D;										// +0x6D
	bool Unknown6E;										// +0x6E (0x802930: the movie ends once +0x6C..+0x6E are set)
	bool Unknown6F; float Unknown70; float Unknown74; float Unknown78;	// +0x6F, +0x78: an angle in radians (0x809750 sets both); +0x70 / +0x74: the pointer's last position (0x802420 turns the camera by it while +0x6F)
	bool Unknown7C;										// +0x7C
	char Unknown7D[0x80 - 0x7D];						// +0x7D
	unsigned int Unknown80;								// +0x80: the movie's time (0x802B20 adds the frame time)
	int CurrentCameraIndex;								// +0x84: CameraList's next  // NAME 5 assert: scriptedmovie.cpp l.972
	ScriptedMovieFadeClass Unknown88;					// +0x88: the ambient light (0x8022C0)
	ScriptedMovieFadeClass UnknownAC;					// +0xAC: the fog colour (0x802330)
	enum { MAX_LIGHTS_PER_SCENE = 4 };					// NAME 2 builder: the FAIL_IFs' 'lightslot >= MAX_LIGHTS_PER_SCENE' ('Exceeding 4 lights per scene')
	LightClass *Lights[MAX_LIGHTS_PER_SCENE];			// +0xD0: the script's lights by slot  // NAME 2 builder: the FAIL_IFs' 'Lights[lightslot]'
	std::vector<ScriptedMovieLineClass *> Lines;		// +0xE0: the script's lines still to run, by frame  // NAME 2: what it holds
	std::vector<MeshSoundClass *> UnknownF0;	// +0xF0: meshsnd.cpp's sounds (0x802AD0)
	std::vector<ScriptedMovieBoneObjectStruct> BoneClientObjectList;	// +0x100: the bones' client objects (0x802D80)  // NAME 2 builder: the asserts' 'BoneClientObjectList[i]'
	std::vector<ScriptedMovieCameraStruct> CameraList;	// +0x110  // NAME 2 builder: the asserts' 'CameraList[CurrentCameraIndex]'
	SimpleSceneClass *BackgroundScene;					// +0x120: the skybox's scene, rendered at depth 1 between clip planes 20 and 100000 (0x801860)  // NAME 5 assert: scriptedmovie.cpp l.1540
	BackgroundInt *BackInterface;					// +0x124: the skybox's interface (backint.h)  // NAME 5 assert: scriptedmovie.cpp l.1541
	SimpleSceneClass *StarsScene;						// +0x128: the stars' scene, rendered between 50 and 150 (0x8019A0)  // NAME 5 assert: scriptedmovie.cpp l.1598
	RefCountPtr<StarFieldClass> Stars;					// +0x12C (stars.h)  // NAME 5 assert: scriptedmovie.cpp l.1599
	class OrbitalManagerClass *OrbitalManager;				// +0x130: its near / far planes (0x801D70)  // NAME 5 assert: scriptedmovie.cpp l.703
	SimpleSceneClass *OrbitalScene;						// +0x134 (0x801AE0 renders it at depth 0.95..1)  // NAME 5 assert: scriptedmovie.cpp l.624
	unsigned Unknown138;								// +0x138: the orbital%04d.ini number (Create_Orbital; the orbital callback 0x804FE0 returns it)
	DazzleLayerClass *BackgroundDazzleLayer;			// +0x13C (0x801C40 renders it at depth 1)  // NAME 5 assert: scriptedmovie.cpp l.662
	EnvironmentMapManagerClass *Unknown140; DecalLibraryClass *DecalMaterialManager;	// +0x140 (0x8020B0 hands it to shiputils.cpp's 0x80EFF0), +0x144 (Add_Decal_To_Ship hands it to 0x80E8C0)  // NAME 1 neutral [DecalMaterialManager 2 builder]: the assert's (0x8093D0)
	std::vector<ScriptedMovieEffectStruct> Effects;		// +0x148: the timed effects  // NAME 2: what it holds
	bool Unknown158; char Unknown159[3]; Render2DTextClass *Unknown15C; RefCountPtr<Font3DInstanceClass> Unknown160;	// +0x158: the stats shown (with +0x171), +0x15C: their text (the render 0x8012C0), +0x160: its font (the constructor: font12x16.tga)
	int Unknown164;										// +0x164 (Skip_Frames adds to it)
	bool Unknown168;									// +0x168 (0x802960: the space key toggles it)
	char Unknown169[0x16C - 0x169]; unsigned int Unknown16C; bool Unknown170;	// +0x169, +0x16C: the end time (0x801E60 fades out once Unknown80 reaches it), +0x170: faded
	bool Unknown171;									// +0x171 (Skip_Frames only while it is set)
	bool Unknown172; char Unknown173; char *Unknown174;	// +0x172 (0x8070C0: the effects are kept only while it is set; 0x801E60 sets it), +0x174: a sound's name (0x801E60 plays it once, then frees it)
};

#endif //__SCRIPTEDMOVIE_H
