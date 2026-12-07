// Earth & Beyond client (reconstruction)
/*
**	radar_system's aux headers in the order its object numbers them (0x7BDE30 / 0x7BDEA0): the group family first
**	(T<int>, T<FormationState>, T<bool>; I<GroupMember> the first item array), then the Ship root with its
**	families. One header for the two includes because radar_system.cpp's asserts fix its line count.
**
**	// NAME 1 [aux_group_ship.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_GROUP_SHIP_H
#define __AUX_GROUP_SHIP_H

#include "delta_numbering.h"
#include "aux_group.h"
#include "aux_ship.h"

#endif //__AUX_GROUP_SHIP_H  // PLACEMENT: provisional (D137): D307, no path string pins it
