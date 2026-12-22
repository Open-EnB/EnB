// Earth & Beyond client (reconstruction): app\client\meshsnd.h, the mesh sound and per-animation sound list
// (meshsnd.cpp, client 0x7ED150-0x7EDCA0; NAME 2 d24 header-from-cpp, split from mv3dview.h per P-L16-1).
#ifndef MESHSND_H  // NAME 2 d24 [meshsnd.h]: split from mv3dview.h for meshsnd.cpp
#define MESHSND_H

#include "sclient.h"
#include "listnode.h"

class RenderObjClass;
class Sound3DClass;

// meshsnd.cpp's sound on a model's bone (0x50 bytes, no table of its own: +0x00 is a member node, table 0xB07968;
// constructor 0x7ED1D0, destructor 0x7ED300, called directly). The scripted movie's Play_Audio makes them (0x806BD0)
// and so does the 3-D movie's sound table (0x7EDCB0), which fills the members from movie3d.ini's entries of the same
// names. Compiled against the client in meshsnd.cpp (M1, 2026-11-12): the layout holds.
class MeshSoundClass	// NAME 2 d24: class-from-file (D24) for meshsnd.cpp
{
public:
	MeshSoundClass(const char *name, const char *bone_name);	// 0x7ED1D0 (the sound's name and the bone's, both copied; no bone: a 2-D sound)  // NAME 2 d24 [name 3 agree, bone_name 1 neutral]: what Play_Audio passes
	~MeshSoundClass();									// 0x7ED300: stopped, out of the scene, everything released  // NAME 2 d24: destructor of MeshSoundClass
	void Start(RenderObjClass *mesh);			// 0x7ED410 (G_ASSERT 'mesh' l.123): the sound made on the model's bone (a 2-D one without a bone), its settings applied  // NAME 3 agree qwen+sonnet [mesh 2 builder]; was Unknown_7ED410: the assert's
	void Stop(bool release);					// 0x7ED630: stopped and out of the scene; true also releases the sound and the model  // NAME 5 thunk probable [release 3 agree qwen+sonnet]; was Unknown_7ED630: chance 0.0033 (SL, run 2026-12-04)
	void Update(int frame, unsigned int ms);	// 0x7ED6C0: a frame: started inside StartFrame..EndFrame, stopped after; the sound follows the bone, its pitch the bone's speed  // NAME 3 agree qwen+sonnet [frame 1 neutral, ms 1 neutral]; was Unknown_7ED6C0: what the list passes
	bool Unknown_7EDA60(const char *name);				// 0x7EDA60: the sound's name is this one  // NAME 1 neutral [name 3 agree]: what it is compared with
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
class MeshSoundAnimClass  // NAME 5 thunk confirmed: 9 of 15 slots, chance 4.5e-28; was MeshSoundListClass
{
public:
	MeshSoundAnimClass() : Frame(0), Started(false) {}	// (inline in 0x7EDCB0)  // NAME 1 neutral: constructor of MeshSoundAnimClass
	~MeshSoundAnimClass() { while (Sounds.First_Valid()) delete Sounds.First_Valid()->Get(); }	// (inline in 0x7EE340)  // NAME 1 neutral: destructor of MeshSoundAnimClass
	void Unknown_7EDAD0(int frame, RenderObjClass *mesh);	// 0x7EDAD0: every sound made on the model; started at frame  // NAME 1 neutral [frame 1 neutral, mesh 1 neutral]: what 0x7EE690 passes
	void Unknown_7EDB60();								// 0x7EDB60: when started, every sound deleted  // NAME 1 neutral: neutral (D10)
	void Update(unsigned int ms);				// 0x7EDBE0: when started, a frame of every sound  // NAME 3 agree qwen+sonnet [ms 1 neutral]; was Unknown_7EDBE0: what 0x7EE7E0 passes

	int Frame;											// +0x00: the animation's frame (0x7EE770 sets it)  // NAME 3 agree qwen+sonnet: what it holds
	bool Started;										// +0x04  // NAME 1: what sets it
	List<DataNode<MeshSoundClass *> *> Sounds;			// +0x08 (table 0xB079F4)  // NAME 1: what it holds
};

#endif
