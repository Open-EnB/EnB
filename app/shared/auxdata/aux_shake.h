// Earth & Beyond client (reconstruction)
/*
**	The shake family: Ship.Shake's class and inline constructor (ForceX, ForceY, ForceZ, Damage), a plain header:
**	an object that includes it numbers T<float> by itself, before <string>'s guard, as the client's cameraeffects and
**	bridge_int objects do (CRT entries 533 / 212: 0x6E46F0, 0x53D0A0; the Delta templates' per-class globals,
**	workflow.md 3.4). The ship's root includes it after the ship inventory's (co's COMDAT order: Stats, Lego,
**	ShipInv, Shake).
**
**	// NAME 1 [aux_shake.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_SHAKE_H
#define __AUX_SHAKE_H

#include "delta_numbering.h"
#include "aux_roots_types.h"

// vtable 0xB00CD8 (e.g. Ship.Shake)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxShake confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# ShipShake
class DeltaShakeContainer : public DeltaContainer
{
public:
	DeltaShakeContainer(const char *name);

	int Unknown9C;	// +0x9C  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaTemplate<float> ForceX;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ForceY;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ForceZ;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Damage;	// +0x238  // NAME 5 string: the aux tree's field name
};

inline DeltaShakeContainer::DeltaShakeContainer(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	Unknown9C(0),
	ForceX("ForceX"),
	ForceY("ForceY"),
	ForceZ("ForceZ"),
	Damage("Damage")
{
	Add_Child(&ForceX);
	Add_Child(&ForceY);
	Add_Child(&ForceZ);
	Add_Child(&Damage);
}

#endif //__AUX_SHAKE_H  // PLACEMENT: provisional (D137): D307, no path string pins it
