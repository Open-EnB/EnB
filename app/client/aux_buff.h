// Earth & Beyond client (reconstruction)
/*
**	The buff family: aux_roots_buff.h's classes and the element's constructor 0x707430 (the Elements and BuffMap
**	arrays are delta_item_array.h's DeltaDerivedItemArrayClass<T>; ui_buff 0x561C10-0x561D30, mainview), a plain
**	header: an object that includes it numbers the buff family's types and no other family's. The ship's root
**	includes it last (the element's constructor follows the item family's in co's and sclient's objects).
**
**	// NAME 1 [aux_buff.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_BUFF_H
#define __AUX_BUFF_H

#include "..\shared\auxdata\delta_numbering.h"
#include "aux_roots_buff.h"

// Ship.BuffArray.N.Elements.N (0x707430)
#if !defined(AUX_BUFF_ELEMENT_OUT_OF_LINE)	// co.cpp's copy is a plain function (0x707430 is lost when it is inline, measured: aux_roots.h)
inline
#endif
DeltaBuffElementContainer::DeltaBuffElementContainer(const char *name) :  // NAME 5 thunk A [name 2]
	DeltaContainer(name),
	SourceEntity("SourceEntity", ""),
	SourceObject("SourceObject", ""),
	Magnitude("Magnitude"),
	IsActive("IsActive"),
	ExpirationTime("ExpirationTime", 0)
{
	Add(&SourceEntity);
	Add(&SourceObject);
	Add(&Magnitude);
	Add(&IsActive);
	Add(&ExpirationTime);
}

#endif //__AUX_BUFF_H
