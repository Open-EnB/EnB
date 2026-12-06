// Earth & Beyond client (reconstruction)
/*
**	The Player root (vtable 0xB03360, constructor 0x752510) with its tree, a plain header: the tree's class
**	declarations (aux_roots_player.h: the skill, item, mission, reputation and group classes, then the root's), then
**	the constructors in sclient.obj's COMDAT order (0x7518A0-0x7551D0, children first): the item family's, the
**	skill's, the mission's, the reputation's, the group's, the root's. An object that includes it numbers the whole
**	tree's types (ui_faction 0x58E9F0, ui_missn 0x5C6F10, avatar_pip, ui_line_display after its aux_mission.h).
**
**	// NAME 1 [aux_player.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_PLAYER_H
#define __AUX_PLAYER_H

#include "delta_numbering.h"
#include "aux_roots_player.h"
#include "aux_item.h"
#include "aux_skill.h"
#include "aux_mission.h"
#include "aux_faction.h"
#include "aux_group.h"

// Player (0x752510)
inline
PlayerAuxDataClass::PlayerAuxDataClass() :	// NAME 2 d24: the class's (its declaration's tag)
	UnknownSendRootClass(0, "Player"),
	Money("Money", MoneyType(0)),
	XPDebt("XPDebt"),
	SecureInventory("SecureInventory", 96),
	VendorInventory("VendorInventory", 128),
	RewardInventory("RewardInventory", 1),
	OverflowInventory("OverflowInventory", 8),
	RPGInfo("RPGInfo"),
	CommunityEventFlags("CommunityEventFlags", ""),
	MusicID("MusicID", -1),
	Missions("Missions", 12),
	Reputation("Reputation"),
	PIPAvatarID("PIPAvatarID", -1),
	RegistrationStarbase("RegistrationStarbase", ""),
	RegistrationStarbaseSector("RegistrationStarbaseSector", ""),
	SectorName("SectorName", ""),
	SectorNum("SectorNum"),
	ClientSendUITriggers("ClientSendUITriggers"),
	GroupInfo("GroupInfo")
{
	Add(&Money);
	Add(&XPDebt);
	Add(&SecureInventory);
	Add(&VendorInventory);
	Add(&RewardInventory);
	Add(&OverflowInventory);
	Add(&RPGInfo);
	Add(&CommunityEventFlags);
	Add(&MusicID);
	Add(&Missions);
	Add(&Reputation);
	Add(&PIPAvatarID);
	Add(&RegistrationStarbase);
	Add(&RegistrationStarbaseSector);
	Add(&SectorName);
	Add(&SectorNum);
	Add(&ClientSendUITriggers);
	Add(&GroupInfo);
	Initialize();
}

#endif //__AUX_PLAYER_H  // PLACEMENT: provisional (D137): D307, no path string pins it
