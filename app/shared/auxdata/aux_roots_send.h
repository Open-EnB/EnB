// Earth & Beyond client (reconstruction)
/*
**	sclient.cpp's own aux constructors: the Hull root's (SpaceClientClass::Init 0x7518A0 builds it inline; out of
**	its class: sclient.obj's COMDAT order, 0x751BE0), the Player root's tree (aux_player.h), and sclient's symbol pad.
**
**	// NAME 1 [aux_roots_send.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_SEND_H
#define __AUX_ROOTS_SEND_H

#include "delta_numbering.h"
#include "aux_roots_hull.h"

// Hull (out of its class: sclient's COMDAT order, 0x751BE0)
inline
HullPreviewAuxDataClass::HullPreviewAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (its declaration's tag)
	UnknownSendRootClass(unknown, "Hull"),
	Name("Name", ""),
	Owner("Owner", ""),
	Inventory("Inventory"),
	HullIndex("HullIndex"),
	BaseAsset("BaseAsset"),
	ExchangeCost("ExchangeCost"),
	Status("Status")
{
	Add_Child(&Name);
	Add_Child(&Owner);
	Add_Child(&Inventory);
	Add_Child(&HullIndex);
	Add_Child(&BaseAsset);
	Add_Child(&ExchangeCost);
	Add_Child(&Status);
	Initialize();
}

#include "aux_player.h"

#endif //__AUX_ROOTS_SEND_H  // PLACEMENT: provisional (D137): D307, no path string pins it
