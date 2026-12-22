// Earth & Beyond client (reconstruction), animation flags shared by the bridge and movie views.
// PLACEMENT: provisional (D137): no caller names the original header.
#ifndef UI_MESH_FLAGS_H  // NAME 2 builder [ui_mesh_flags.h]: animation flags on UIMeshClass
#define UI_MESH_FLAGS_H

#include "ui_mesh.h"

// UIAnimProcessClass checks for pause (2) at 0x5DD475 and single-step (1) at 0x5DD485.
// The bridge sets and clears 1 at 0x53C7DE and 0x53B60B. The movie commands set and
// clear 2 at 0x805292 and 0x805142. Create_Object sets both at 0x8043C4.
// Movie3DView sets both bits in Add_Mesh (or edx,3 at 0x7EFF77), then clears them separately.
// Add_Mesh keeps |= 3. Either one setter call or two makes VC6 call Meshes.Add out of line in Load_Movie (0x7EFD00).
// The setter is inferred from VC6's inline budgets in Set_View (0x53C670) and Create_Object
// (0x804290). The client gives no name or standalone copy. A direct |= gives the same
// load, OR and store at 0x53C7DB, but changes which later calls VC6 inlines.
inline void Set_Animation_Flag(UIMeshClass *mesh, unsigned flag, bool on)	// NAME 2 builder [mesh 2, flag 2, on 2]: animation flags at +0x70
{
	const int flags = mesh->Unknown70;	// NAME 2 builder: flag word read at 0x53C7DB and 0x8043C1
	mesh->Unknown70 = on ? (flags | flag) : (flags & ~flag);
}

#endif
