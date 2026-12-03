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

#include "..\shared\auxdata\delta_numbering.h"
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
	Add(&Name);
	Add(&Owner);
	Add(&Inventory);
	Add(&HullIndex);
	Add(&BaseAsset);
	Add(&ExchangeCost);
	Add(&Status);
	Initialize();
}

#include "aux_player.h"

// VC6 symbol pad (not the client's code): sclient.cpp's copy of 0x758210 matches only when the count of
// the declarations it sees falls in a window (set by tools/vc6/sendpad.py or keyshift.py set send N)
enum AuxRootsSendSymbolPadType { AUX_ROOTS_SEND_PAD_00, AUX_ROOTS_SEND_PAD_01, AUX_ROOTS_SEND_PAD_02, AUX_ROOTS_SEND_PAD_03, AUX_ROOTS_SEND_PAD_04, AUX_ROOTS_SEND_PAD_05, AUX_ROOTS_SEND_PAD_06, AUX_ROOTS_SEND_PAD_07, AUX_ROOTS_SEND_PAD_08, AUX_ROOTS_SEND_PAD_09, AUX_ROOTS_SEND_PAD_10, AUX_ROOTS_SEND_PAD_11, AUX_ROOTS_SEND_PAD_12, AUX_ROOTS_SEND_PAD_13, AUX_ROOTS_SEND_PAD_14, AUX_ROOTS_SEND_PAD_15 };	// NAME 1: a build aid (SC1)

#endif //__AUX_ROOTS_SEND_H
