// Earth & Beyond client (reconstruction)
/*
**	The group family (aux_group.h: its classes and constructors first, so the object numbers the group's types and
**	only them), then the player root's class declarations (aux_roots_player.h: no constructor), for the objects that
**	pass SpaceClientClass::AuxData (a PlayerAuxDataClass *) to the lookups as its DeltaContainer base: ui_group,
**	ui_groupopt, ui_friends, ui_starbase, target_find, starmap_pip, galaxy_map_pip, co_player_relationship. One
**	header for the two includes because those files' asserts fix their line counts.
**
**	// NAME 1 [aux_group_player.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_GROUP_PLAYER_H
#define __AUX_GROUP_PLAYER_H

#include "aux_group.h"
#include "aux_roots_player.h"

#endif //__AUX_GROUP_PLAYER_H
