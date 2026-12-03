// Earth & Beyond client (reconstruction)
/*
**	The lego family: Attachment, Lego (aux_roots_lego.h's classes; Attachment's constructor is in its class there:
**	co's COMDAT order has it before Stats's) and Lego's inline constructor (Ship.Legos), a plain header: an object
**	that includes it numbers the lego family's types in the order the classes are first instantiated, T<int>,
**	T<float>, I<Attachment> (client_lego_impl 0x731490, client_lego_root 0x7331B0, tsk_smovie 0x76D2C0: the Delta
**	templates' per-class globals, workflow.md 3.4), and no other family's. The ship's root includes it at the lego
**	constructor's place in co's COMDAT order (aux_roots.h). AUX_CTORS_LEGO still opens Attachment's in-class
**	constructor until aux_roots_lego.h's only includers are the ship's objects.
**
**	// NAME 1 [aux_lego.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_LEGO_H
#define __AUX_LEGO_H

#include "..\shared\auxdata\delta_numbering.h"
#define AUX_CTORS_LEGO
#include "aux_roots_lego.h"	// the lego classes: T<int>, T<float>, I<Attachment> (client_lego_impl 0x731490)

// Ship.Legos
inline DeltaLegoClass::DeltaLegoClass(const char *name) :	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument
	DeltaContainer(name),
	Scale("Scale", 1.0f),
	Attachments("Attachments", 18)
{
	Add(&Scale);
	Add(&Attachments);
}

#endif //__AUX_LEGO_H
