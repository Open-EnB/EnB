// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The groups' value type FormationState and its pair's type name, for aux_roots.h and aux_roots_group.h (auxroots.py
// GROUP_VTS).
// NAME 1 [aux_formation.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_FORMATION_H
#define __AUX_FORMATION_H

#include "..\kv_pair.h"

// NAME 5: the client's Get_Type_Name string 'FormationState' (KVPair 0x759E80 hands the saved value to Type_Name 0x835CF0; 0x759EA0 / 0x75A200 call 0x835D80 / 0x835D10), leaf vtable 0xB03970: the groups' 'Formation'
#include "..\..\common\faction_and_reputation.h"	// FormationState and its three converters (4 bytes)




#endif //__AUX_FORMATION_H  // PLACEMENT: provisional (D137): D307, no path string pins it
