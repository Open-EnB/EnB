// Earth & Beyond client (reconstruction): app\client\mv3dview.h, the 3-D movie family: the 3-D movie view (the client's
// app\Client\mv3dview.cpp per its asserts), the sounds it plays (mv3dsnd.cpp) and the mesh sound both it and the
// scripted movie put on a model's bone (meshsnd.cpp). The header's name is provisional (NAME 1): one header for the
// three objects, meshsnd.cpp and mv3dsnd.cpp now built on it (L16, 2026-11-11). Include it after sclient.h.
#ifndef MV3DVIEW_H  // NAME 1 [mv3dview.h]: provisional header name for mv3dview.cpp
#define MV3DVIEW_H

#include <stdio.h>
#include "sclient.h"
#include "ini.h"
#include "vector.h"
#include "listnode.h"
#include "hashlist.h"
#include "..\shared\observer.h"

class CameraClass;
class SimpleSceneClass;
class LightClass;
class ProxyRenderObjClass;
class UIMeshClass;
class RenderObjClass;
struct ScriptedMovieViewerSettingsStruct;

class Sound3DClass;

// meshsnd.cpp's sound on a model's bone (0x50 bytes, no table of its own: +0x00 is a member node, table 0xB07968;
// constructor 0x7ED1D0, destructor 0x7ED300, called directly). The scripted movie's Play_Audio makes them (0x806BD0)
// and so does the 3-D movie's sound table (0x7EDCB0), which fills the members from movie3d.ini's entries of the same
// names. Compiled against the client in meshsnd.cpp (M1, 2026-11-12): the layout holds.
class MeshSoundClass	// NAME 2 d24: class-from-file (D24) for meshsnd.cpp
{
public:
	MeshSoundClass(const char *name, const char *bone_name);	// 0x7ED1D0 (the sound's name and the bone's, both copied; no bone: a 2-D sound)  // NAME 3 agree qwen+sonnet [name, bone_name 1 neutral]: what Play_Audio passes
	~MeshSoundClass();									// 0x7ED300: stopped, out of the scene, everything released
	void Start(RenderObjClass *mesh);			// 0x7ED410 (G_ASSERT 'mesh' l.123): the sound made on the model's bone (a 2-D one without a bone), its settings applied  // NAME 3 agree qwen+sonnet [mesh 2 builder]; was Unknown_7ED410: the assert's
	void Stop(bool release);					// 0x7ED630: stopped and out of the scene; true also releases the sound and the model  // NAME 5 thunk probable [release 3 agree qwen+sonnet]; was Unknown_7ED630: chance 0.0033 (SL, run 2026-12-04)
	void Update(int frame, unsigned int ms);	// 0x7ED6C0: a frame: started inside StartFrame..EndFrame, stopped after; the sound follows the bone, its pitch the bone's speed  // NAME 3 agree qwen+sonnet [frame 1 neutral, ms 1 neutral]; was Unknown_7ED6C0: what the list passes
	bool Unknown_7EDA60(const char *name);				// 0x7EDA60: the sound's name is this one  // NAME 3 agree qwen+sonnet [name]: what it is compared with
	void Set_Start_Frame(int frame) { StartFrame = frame; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [frame 2 builder]: StartFrame's setter
	void Set_End_Frame(int frame) { EndFrame = frame; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [frame 2 builder]: EndFrame's setter
	void Set_Volume(float volume) { Volume = volume; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [volume 2 builder]: Volume's setter
	void Set_Priority(float priority) { Priority = priority; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [priority 2 builder]: Priority's setter
	void Set_DropOff_Radius(float radius) { DropOffRadius = radius; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [radius 2 builder]: DropOffRadius's setter
	void Set_Loop(bool loop) { Loop = loop; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [loop 2 builder]: Loop's setter
	void Set_Pitch_Speed(float speed) { PitchSpeed = speed; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [speed 2 builder]: PitchSpeed's setter
	void Set_Pitch_Change(float change) { PitchChange = change; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [change 2 builder]: PitchChange's setter
	void Set_Playback_Rate(int rate) { PlaybackRate = rate; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [rate 2 builder]: PlaybackRate's setter
	void Set_Mono(bool mono) { Mono = mono; }	// (inline: Movie3DSoundClass's constructor 0x7EDCB0 stores the INI entry through it)  // NAME 2 builder [mono 2 builder]: Mono's setter

	DataNode<MeshSoundClass *> Node;					// +0x00 (table 0xB07968; the node's value is this)  // NAME 3 agree qwen+sonnet: what it is
	int StartFrame;										// +0x10: the entry 'Time%d' in frames  // NAME 3 agree qwen+sonnet: what 0x7ED6C0 compares
	int EndFrame;										// +0x14: 'Duration%d' after it (-1: no end)  // NAME 3 agree qwen+sonnet: what 0x7ED6C0 compares
	bool Loop;											// +0x18  // NAME 2: the INI entry's
	float PitchSpeed;									// +0x1C (-1: the pitch is left alone)  // NAME 2: the INI entry's
	float PitchChange;									// +0x20  // NAME 2: the INI entry's
	int PlaybackRate;									// +0x24 (0: the sound's own)  // NAME 2: the INI entry's
	float Volume;										// +0x28 (below 0: left alone, as the next three)  // NAME 3 agree qwen+sonnet: the INI entry's
	float Priority;										// +0x2C  // NAME 3 agree qwen+sonnet: the INI entry's
	float DropOffRadius;								// +0x30  // NAME 3 agree qwen+sonnet: the INI entry's
	float MaxVolRadius;									// +0x34  // NAME 3 agree qwen+sonnet: Set_Max_Vol_Radius's
	char *BoneName;										// +0x38 (NULL: a 2-D sound)  // NAME 3 agree qwen+sonnet: the constructor's
	char *Name;											// +0x3C  // NAME 2: the INI entry's
	RenderObjClass *Model;								// +0x40 (referenced)  // NAME 3 agree qwen+sonnet: what it holds
	int BoneIndex;										// +0x44  // NAME 3 agree qwen+sonnet: Get_Bone_Index's result
	bool Playing;										// +0x48  // NAME 3 agree qwen+sonnet: what 0x7ED6C0 keeps in it
	bool Mono;											// +0x49: the debug lines on the mono screen  // NAME 2: the INI entry's
	Sound3DClass *Sound;								// +0x4C  // NAME 3 agree qwen+sonnet: what it holds
};

// The sounds of one animation (0x24 bytes; meshsnd.cpp's 0x7EDAD0 / 0x7EDB60 / 0x7EDBE0; table 0xB079F4 is the list's)
class MeshSoundListClass	// NAME 1: after MeshSoundClass
{
public:
	MeshSoundListClass() : Frame(0), Started(false) {}	// (inline in 0x7EDCB0)
	~MeshSoundListClass() { while (Sounds.First_Valid()) delete Sounds.First_Valid()->Get(); }	// (inline in 0x7EE340)
	void Unknown_7EDAD0(int frame, RenderObjClass *mesh);	// 0x7EDAD0: every sound made on the model; started at frame  // NAME 1 [frame, mesh]: what 0x7EE690 passes
	void Unknown_7EDB60();								// 0x7EDB60: when started, every sound deleted
	void Update(unsigned int ms);				// 0x7EDBE0: when started, a frame of every sound  // NAME 3 agree qwen+sonnet [ms 1 neutral]; was Unknown_7EDBE0: what 0x7EE7E0 passes

	int Frame;											// +0x00: the animation's frame (0x7EE770 sets it)  // NAME 3 agree qwen+sonnet: what it holds
	bool Started;										// +0x04  // NAME 1: what sets it
	List<DataNode<MeshSoundClass *> *> Sounds;			// +0x08 (table 0xB079F4)  // NAME 1: what it holds
};

// The 3-D movie's sounds (mv3dsnd.cpp, 0x40 bytes, no table of its own): each animation id's sounds, read from the
// movie's 'SFX' section of movie3d.ini (constructor 0x7EDCB0, destructor 0x7EE340). Whether the hash list is a base or
// a member is not settled by the bytes (both compile the same, mv3dsnd.cpp M1 2026-11-12); the base is kept.
class Movie3DSoundClass : public HashListClass<MeshSoundListClass *, HashDefaultUserClass, 7>	// NAME 2 d24: class-from-file (D24) for mv3dsnd.cpp, after Movie3DViewClass
{
public:
	Movie3DSoundClass(INIClass &ini, const char *section);	// 0x7EDCB0 (G_ASSERT 'false' l.160: an entry without a 'Name')  // NAME 1 [ini, section]: what 0x7EF220 passes
	~Movie3DSoundClass();								// 0x7EE340
	void Unknown_7EE690(int id, int frame, RenderObjClass *mesh);	// 0x7EE690: the animation's sounds started on the model  // NAME 3 agree qwen+sonnet [id, frame 1 neutral, mesh 1 neutral]: what 0x7EF850 passes
	void Unknown_7EE700(int id);						// 0x7EE700: the animation's sounds ended  // NAME 3 agree qwen+sonnet [id]: as above
	void Set_Frame(int id, int frame);				// 0x7EE770: the animation's frame  // NAME 3 agree qwen+sonnet [id 3 agree, frame 1 neutral]; was Unknown_7EE770: as above
	void Update_Sounds(unsigned int ms);				// 0x7EE7E0: a frame of every animation's sounds  // NAME 3 agree qwen+sonnet [ms 1 neutral]; was Unknown_7EE7E0: WW3D's frame time
	MeshSoundListClass *Get_Sound_List(int id);			// 0x7EE830: the animation's sounds or NULL (no callers)  // NAME 3 agree qwen+sonnet [id 3 agree]; was Unknown_7EE830: as above
};

// One movie of movie3d.ini: its section and which of the section's 'Movie%d' lists to play (mv3dview.cpp's table 0xBA1E50)
struct Movie3DStruct	// NAME 1: neutral (D10)
{
	const char *Section;								// +0x00  // NAME 3 agree qwen+sonnet: what the INI calls take it as
	int Movie;											// +0x04  // NAME 2: the 'Movie%d' entry's number
};

// The 3-D movie view (0x2A8 bytes, tables 0xB07A94 / 0xB07A88; SpaceClientClass 0x74BC20 makes it, 0x74BD10 deletes it): the
// meshes of one of movie3d.ini's movies, each playing its channels' animations, in a scene of its own under the
// interface; it observes the meshes to start and stop the animations' sounds
class Movie3DViewClass : public Unknown65B810ViewClass, public ObserverClass	// NAME 3 agree qwen+sonnet: SpaceClientClass's member 'Movie3DView' (G_ASSERT l.4104)
{
public:
	Movie3DViewClass(ClientTaskClass *task, int movie);	// 0x7EEF90 (movie: 1..5 of the table, 0: movie3d.ini's [TEST] or a random one)  // NAME 3 agree qwen+sonnet [task 1 neutral, movie 1 neutral]: what 0x74BC20 passes / what it selects
	virtual ~Movie3DViewClass();						// +0x00 0x7EF5F0 (deleting 0x7EF1B0)
	virtual void Init();							// +0x04 0x7EF220: the scene, the camera, the movie's meshes, lights, ship and sounds  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Init_Interface();							// +0x08 0x7EF5D0: empty  // NAME 2 d24: override of the NAME 5 virtual
	virtual int Render(bool on);					// +0x0C 0x7EF8C0: the movie's scene, then the interface's two; the sounds' frame
	virtual void Shutdown();							// +0x10 0x7EF7D0: the lights out of the scene, the scene and camera released
	virtual void Process();							// +0x14 0x7EFAE0: a frame of every mesh, then the camera  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_18(bool arg);					// +0x18 0x7EFA40: shown (the client's camera is the movie's; the movie starts) or hidden  // NAME 1 [arg]: the base's
	virtual Movie3DViewClass *Unknown_34() { return(this); }		// +0x34 0x7EF170  // NAME 1 neutral: returns this (what the slot is for is not shown)
	virtual SimpleSceneClass *Unknown_5C() { return(Scene); }	// +0x5C 0x7EF190
	virtual void Unknown_00(ObserverSubjectClass *subject, void *event);	// ObserverClass +0x00 0x7EF850: a mesh's process moved, started or ended: its sound  // NAME 1 [subject, event]: the base's

	bool Is_Done();								// 0x7EFCC0 (SpaceClientClass::Do_Frame in view mode 3: true ends the movie, 0x74BD10)	// NAME 3 agree qwen+sonnet; was Unknown_7EFCC0
	bool Load_Movie();								// 0x7EFD00 (G_ASSERT '!Started' l.472): the movie's meshes and their channels' animations; false without a 'Movie%d' entry	// NAME 3 agree qwen+sonnet; was Unknown_7EFD00
	void Start_Movie();								// 0x7F0410: the meshes' animations let go (flag 2 cleared), once	// NAME 3 agree qwen+sonnet; was Unknown_7F0410
	void Unknown_7F0460();								// 0x7F0460: the lights ('Lights', 'Light%d': the viewer settings' INI) into the scene
	void Unknown_7F06C0();								// 0x7F06C0: the camera and the light onto the camera mesh's 'camera' bone
	char *Build_Section_Name(int count, ...);				// 0x7F0880 (G_ASSERT 'str && *str' l.697): SectionName = the movie's section and count more names, '\' between  // NAME 3 agree qwen+sonnet [count 3 agree]; was Unknown_7F0880: what it counts
	char *Format_Entry_Name(const char *format, int number);	// 0x7F09B0: EntryName printed (defined after its callers, which inline it)  // NAME 3 agree qwen+sonnet [format 1 neutral, number 1 neutral]; was Unknown_7F09B0: sprintf's

	void Add_Mesh(UIMeshClass *mesh) { mesh->Unknown_5B9290(Scene); mesh->Attach(this); mesh->Unknown70 |= 3; Meshes.Add(mesh); }	// (inline in 0x7EFD00, with its own copy of this: into the scene, observed, held (flags 1 and 2) and listed)  // NAME 3 agree qwen+sonnet: what it does

	CameraClass *Camera;								// +0x54  // NAME 3 agree qwen+sonnet: what it holds
	SimpleSceneClass *Scene;							// +0x58  // NAME 3 agree qwen+sonnet: what it holds
	DynamicVectorClass<UIMeshClass *> Meshes;			// +0x5C (tables 0xB07B24 / 0xB07B08)  // NAME 3 agree qwen+sonnet: what it holds
	Movie3DSoundClass *Sounds;							// +0x74 (Unknown_04 makes it from the section's 'SFX')  // NAME 1: what it holds
	ScriptedMovieViewerSettingsStruct *Settings;		// +0x78: the scene light and the background colour  // NAME 3 agree qwen+sonnet: after the struct
	LightClass *Light;									// +0x7C: the light that follows the camera  // NAME 3 agree qwen+sonnet: what it holds
	ProxyRenderObjClass *Ship;									// +0x80: the avatar's model, on the 'Ship' mesh's bone  // NAME 2: the INI entry's
	int CameraMeshIndex;										// +0x84: the mesh whose 'camera' bone carries the camera (-1: none)  // NAME 3 agree qwen+sonnet; was CameraMesh: the INI entry 'Camera'
	INIClass INI;										// +0x88: movie3d.ini  // NAME 3 agree qwen+sonnet: what it holds
	int Frames;											// +0x98: frames rendered (the fifth clears the meshes' flag 1)  // NAME 3 agree qwen+sonnet: what it counts
	Movie3DStruct *Movie;								// +0x9C: the movie playing  // NAME 1: what it points to
	int MovieIndex;										// +0xA0: the constructor's  // NAME 3 agree qwen+sonnet: what it indexes
	bool Loaded;										// +0xA4: Unknown_04 found the movie  // NAME 3 agree qwen+sonnet: what sets it
	bool Started;										// +0xA5  // NAME 2 builder: the G_ASSERT's '!Started' (l.472)
	char SectionName[256];								// +0xA6 (0x7F0880 builds it)  // NAME 3 agree qwen+sonnet: what the INI calls take it as
	char EntryName[256];								// +0x1A6 (0x7F09B0 prints it)  // NAME 3 agree qwen+sonnet: what the INI calls take it as
};

#endif
