// Earth & Beyond client (reconstruction): app\client\mv3dview.h, the 3-D movie view (Movie3DViewClass,
// client app\Client\mv3dview.cpp per its asserts; meshsnd.h and mv3dsnd.h split out per P-L16-1).
#ifndef MV3DVIEW_H  // NAME 1 [mv3dview.h]: provisional header name for mv3dview.cpp
#define MV3DVIEW_H

#include <stdio.h>
#include "sclient.h"
#include "ini.h"
#include "vector.h"
#include "mv3dsnd.h"
#include "..\shared\observer.h"

class CameraClass;
class SimpleSceneClass;
class LightClass;
class ProxyRenderObjClass;
class UIMeshClass;
class RenderObjClass;
struct ScriptedMovieViewerSettingsStruct;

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
