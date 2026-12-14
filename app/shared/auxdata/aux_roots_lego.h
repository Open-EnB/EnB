// Earth & Beyond client (reconstruction)
// The lego classes (Ship.Legos and its attachments). Attachment's constructor is in its class: co.obj emits T<int>'s
// destructor 0x6F8660 before ??_GDeltaStatsContainer 0x6F8680, so a constructor with T<int> members is compiled
// before Stats's (the ship root includes this header ahead of Stats; with Attachment's constructor at Lego's place
// the two swap, measured). Lego's constructor is aux_lego.h's. Functional (D42).
// NAME 1 [aux_roots_lego.h]: provisional file name, D137 (the client's headers are not named by any string)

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
	DeltaAttachmentClass(const char *name) :
		DeltaContainer(name),
		BoneName("BoneName", ""),
		Type("Type"),
		Assets("Assets"),
		Data("Data", "")
	{
		Add_Child(&BoneName);
		Add_Child(&Type);
		Add_Child(&Assets);
		Add_Child(&Data);
	}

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
	DeltaItemVector<DeltaAttachmentClass> Attachments;	// +0x124  // NAME 2 builder
};

#endif //__AUX_ROOTS_LEGO_H  // PLACEMENT: provisional (D137): D307, no path string pins it
