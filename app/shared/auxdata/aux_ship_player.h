// Earth & Beyond client (reconstruction)
/*
**	sclient.cpp's aux headers in the order its object numbers them (0x758CD0, 0x7598E0, 0x75A250): the item
**	classes, the Hull root's and the player tree's declarations, the Ship root with its families (ship last), then
**	sclient's own constructors (aux_roots_send.h: Hull's, the player's tree). One header for the includes because
**	sclient.cpp's asserts fix its line count. No light, decoration, harvestable, manufacturing lab or component
**	root: co.cpp's factory builds those.
**
**	// NAME 1 [aux_ship_player.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_SHIP_PLAYER_H
#define __AUX_SHIP_PLAYER_H

#include "delta_numbering.h"
#include "aux_roots_item.h"
#include "aux_roots_hull.h"
#include "aux_roots_player.h"
#include "aux_ship.h"
#include "aux_roots_send.h"

#endif //__AUX_SHIP_PLAYER_H  // PLACEMENT: provisional (D137): D307, no path string pins it
