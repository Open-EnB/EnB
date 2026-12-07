// Earth & Beyond client (reconstruction)
/*
**	ui_mfd_extended_context_harvestable's aux headers in the order its object numbers them (0x5C0FD0): the skill
**	classes, the item family, the Harvestable root, the skill constructors, then the player root's class
**	declarations (it reads the player through SpaceClientClass::AuxData). One header for the five includes because
**	the file's asserts fix its line count.
**
**	// NAME 1 [aux_harvestable_player.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_HARVESTABLE_PLAYER_H
#define __AUX_HARVESTABLE_PLAYER_H

#include "delta_numbering.h"
#include "aux_roots_skill.h"
#include "aux_item.h"
#include "aux_harvestable.h"
#include "aux_skill.h"
#include "aux_roots_player.h"

#endif //__AUX_HARVESTABLE_PLAYER_H  // PLACEMENT: provisional (D137): D307, no path string pins it
