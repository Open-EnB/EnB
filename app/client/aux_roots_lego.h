// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The lego classes (Attachment, Lego).
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_lego.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_LEGO_H
#define __AUX_ROOTS_LEGO_H

#include "aux_roots_types.h"

// vtable 0xB01680 (e.g. Ship.Legos.Attachments.N)
// NAME 2 net7: Net-7 AuxAttachment confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 4 children = ours); C# LegoAttachment
class DeltaAttachmentClass : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_LEGO)
	DeltaAttachmentClass(const char *name) :
		DeltaContainer(name),
		BoneName("BoneName", ""),
		Type("Type"),
		Assets("Assets"),
		Data("Data", "")
	{
		Add(&BoneName);
		Add(&Type);
		Add(&Assets);
		Add(&Data);
	}
#else
	DeltaAttachmentClass(const char *name);
#endif

	DeltaString BoneName;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Type;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> Assets;	// +0x1AC  // NAME 5 string: the aux tree's field name
	DeltaString Data;	// +0x234  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00B68 (e.g. Ship.Legos)
// NAME 2 net7: Net-7 AuxLego confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 2 children = ours); C# ShipLegos
class DeltaLegoClass : public DeltaContainer
{
public:
	DeltaLegoClass(const char *name);

	DeltaTemplate<float> Scale;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaAttachmentClass> Attachments;	// +0x124
};

#endif //__AUX_ROOTS_LEGO_H
