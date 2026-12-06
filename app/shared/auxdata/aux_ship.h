// Earth & Beyond client (reconstruction)
/*
**	The ship family for an object that numbers it (ship_stats_display 0x6A3C30; radar_system and sclient through
**	their own headers): the Ship root with its families (aux_roots_ship.h), then the item family's constructors
**	(Ship.Inventory.Cargo.N 0x6FA150) and the buff element's (0x707430), which the objects emit after the root's.
**	co.cpp takes aux_roots_ship.h itself: its item constructor stands in the Harvestable's group.
**
**	// NAME 1 [aux_ship.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_SHIP_H
#define __AUX_SHIP_H

#include "delta_numbering.h"
#include "aux_roots_ship.h"
#include "aux_item.h"
#include "aux_buff.h"

#endif //__AUX_SHIP_H  // PLACEMENT: provisional (D137): D307, no path string pins it
