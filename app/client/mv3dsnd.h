// Earth & Beyond client (reconstruction): app\client\mv3dsnd.h, the 3-D movie's sound table
// (mv3dsnd.cpp, client 0x7EDCB0-0x7EEF50; NAME 2 d24 header-from-cpp, split from mv3dview.h per P-L16-1).
#ifndef MV3DSND_H  // NAME 2 d24 [mv3dsnd.h]: split from mv3dview.h for mv3dsnd.cpp
#define MV3DSND_H

#include "meshsnd.h"
#include "ini.h"
#include "hashlist.h"

// The 3-D movie's sounds (mv3dsnd.cpp, 0x40 bytes, no table of its own): each animation id's sounds, read from the
// movie's 'SFX' section of movie3d.ini (constructor 0x7EDCB0, destructor 0x7EE340). Whether the hash list is a base or
// a member is not settled by the bytes (both compile the same, mv3dsnd.cpp M1 2026-11-12); the base is kept.
class Movie3DSoundClass : public HashListClass<MeshSoundListClass *, HashDefaultUserClass, 7>	// NAME 2 d24: class-from-file (D24) for mv3dsnd.cpp, after Movie3DViewClass
{
public:
	Movie3DSoundClass(INIClass &ini, const char *section);	// 0x7EDCB0 (G_ASSERT 'false' l.160: an entry without a 'Name')  // NAME 2 d24 [ini 1 neutral, section 1 neutral]: what 0x7EF220 passes
	~Movie3DSoundClass();								// 0x7EE340  // NAME 2 d24: destructor of Movie3DSoundClass
	void Unknown_7EE690(int id, int frame, RenderObjClass *mesh);	// 0x7EE690: the animation's sounds started on the model  // NAME 1 neutral [id 3 agree, frame 1 neutral, mesh 1 neutral]: what 0x7EF850 passes
	void Unknown_7EE700(int id);						// 0x7EE700: the animation's sounds ended  // NAME 1 neutral [id 3 agree]: as above
	void Set_Frame(int id, int frame);				// 0x7EE770: the animation's frame  // NAME 3 agree qwen+sonnet [id 3 agree, frame 1 neutral]; was Unknown_7EE770: as above
	void Update_Sounds(unsigned int ms);				// 0x7EE7E0: a frame of every animation's sounds  // NAME 3 agree qwen+sonnet [ms 1 neutral]; was Unknown_7EE7E0: WW3D's frame time
	MeshSoundListClass *Get_Sound_List(int id);			// 0x7EE830: the animation's sounds or NULL (no callers)  // NAME 3 agree qwen+sonnet [id 3 agree]; was Unknown_7EE830: as above
};

#endif
