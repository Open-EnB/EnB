// Earth & Beyond client (reconstruction), animation flags shared by the bridge and scripted movies.
// PLACEMENT: provisional (D137): neither caller names the original header.
#ifndef UI_MESH_FLAGS_H  // NAME 2 builder [ui_mesh_flags.h]: animation flags on UIMeshClass
#define UI_MESH_FLAGS_H

#include "ui_mesh.h"

// UIAnimProcessClass checks for pause (2) at 0x5DD475 and single-step (1) at 0x5DD485.
// The bridge sets and clears 1 at 0x53C7DE and 0x53B60B. The movie commands set and
// clear 2 at 0x805292 and 0x805142. Create_Object sets both at 0x8043C4.
inline void Set_Animation_Flag(UIMeshClass *mesh, unsigned flag, bool on)	// NAME 2 builder [mesh 2, flag 2, on 2]: animation flags at +0x70
{
	const int flags = mesh->Unknown70;	// NAME 2 builder: flag word read at 0x53C7DB and 0x8043C1
	mesh->Unknown70 = on ? (flags | flag) : (flags & ~flag);
}

#endif
