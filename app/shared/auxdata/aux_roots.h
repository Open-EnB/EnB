// Earth & Beyond client (reconstruction)
/*
**	The aux-data roots co.cpp's CREATE factory 0x6F6000 builds, for co.cpp alone (the roots' constructors are in
**	co.obj, 0x6F6000-0x6FBEF0): the Ship root's header, then Starbase, Planet, Hulk (constructors in their classes),
**	Light, the Decoration root's header, Stargate, the Harvestable root's, the ManufacturingLab's, Component, in
**	co.obj's COMDAT order. Functional (D42).
**
**	// NAME 1 [aux_roots.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_H
#define __AUX_ROOTS_H

#include "delta_numbering.h"
#include "aux_roots_ship.h"

// vtable 0xB00838
// NAME 2 d24: the client's root string "Starbase", Westwood XxxClass (D24); structure = C# StarbaseObject (C# fields = ours (same names, same order))
class StarBaseAuxDataClass : public AuxDataClass	// NAME 5 thunk confirmed: class-renames.tsv keep (3 of 3 slots, 3.5e-7 alone); was DeltaStarbaseClass
{
public:
	StarBaseAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Starbase"),
		Name("Name", "")
	{
		Add_Child(&Name);
		DeltaContainer::Initialize();
	}

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00894
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Planet", Westwood XxxClass (D24); structure = C# PlanetObject (C# fields = ours (same names, same order))
class PlanetAuxDataClass : public AuxDataClass
{
public:
	PlanetAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Planet"),
		Name("Name", "")
	{
		Add_Child(&Name);
		DeltaContainer::Initialize();
	}

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// vtable 0xB008F0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Hulk", Westwood XxxClass (D24); structure = Net-7 AuxHulkIndex / C# HulkObject (C# fields = ours (same names, same order); Net-7 Construct 8 children = ours)
class HulkAuxDataClass : public AuxDataClass
{
public:
	HulkAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Hulk"),
		Name("Name", ""),
		Owner("Owner", ""),
		VisibleQuadrantDamagePercent("VisibleQuadrantDamagePercent", ShipAuxDataClass::NUM_DAMAGE_QUADRANTS, 1.0f),
		DamageSpot("DamageSpot", ShipAuxDataClass::NUM_DAMAGE_SPOTS),
		DamageLine("DamageLine", ShipAuxDataClass::NUM_DAMAGE_LINES),
		DamageBlotch("DamageBlotch", ShipAuxDataClass::NUM_DAMAGE_BLOTCHES),
		Unknown420(0),
		Unknown424(0),
		Unknown428(0),
		Equipped("Equipped", DeltaShipInvClass::NUM_EQUIPMENT_SLOTS),
		Cargo("Cargo", DeltaShipInvClass::NUM_CARGO_SLOTS)
	{
		Add_Child(&Name);
		Add_Child(&Owner);
		Add_Child(&VisibleQuadrantDamagePercent);
		Add_Child(&DamageSpot);
		Add_Child(&DamageLine);
		Add_Child(&DamageBlotch);
		Add_Child(&Equipped);
		Add_Child(&Cargo);
		Equipped.EncoderMask = 0xCF;
		Cargo.EncoderMask = 0xCF;
		DeltaContainer::Initialize();
	}

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaString Owner;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaArray<float> VisibleQuadrantDamagePercent;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageSpot;	// +0x24C  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageLine;	// +0x2E8  // NAME 5 string: the aux tree's field name
	DeltaArray<ProjectedDecalClass> DamageBlotch;	// +0x384  // NAME 5 string: the aux tree's field name
	int Unknown420;	// +0x420  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown424;	// +0x424  // NAME 1: neutral (D10): a member, not a field of the tree
	int Unknown428;	// +0x428  // NAME 1: neutral (D10): a member, not a field of the tree
	DeltaItemVector<DeltaItemContainer> Equipped;	// +0x42C  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> Cargo;	// +0x4C8  // NAME 5 string: the aux tree's field name
};

// vtable 0xB00FB0, constructor 0x6F9870
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Light", Westwood XxxClass (D24); structure = C# LightObject (C# fields = ours (same names, same order))
class LightAuxDataClass : public AuxDataClass
{
public:
	LightAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> Intensity;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> DiffuseRGB;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> SpecularRGB;	// +0x240  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> AmbientRGB;	// +0x2D0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<WW3DLightAttenuationType> Attenuation;	// +0x360  // NAME 5 string: the aux tree's field name
	DeltaTemplate<Vector3> AttenuationFactors;	// +0x3E8  // NAME 5 string: the aux tree's field name
};

// Light (0x6F9870)
inline LightAuxDataClass::LightAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Light"),
	Name("Name", ""),
	Intensity("Intensity"),
	DiffuseRGB("DiffuseRGB"),
	SpecularRGB("SpecularRGB"),
	AmbientRGB("AmbientRGB"),
	Attenuation("Attenuation"),
	AttenuationFactors("AttenuationFactors")
{
	Add_Child(&Name);
	Add_Child(&Intensity);
	Add_Child(&DiffuseRGB);
	Add_Child(&SpecularRGB);
	Add_Child(&AmbientRGB);
	Add_Child(&Attenuation);
	Add_Child(&AttenuationFactors);
	DeltaContainer::Initialize();
}

#include "aux_decoration.h"	// Decoration (0x6F9C30)

// vtable 0xB007DC
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Stargate", Westwood XxxClass (D24); structure = C# StargateObject (C# fields = ours (same names, same order))
class GateAuxDataClass : public AuxDataClass
{
public:
	GateAuxDataClass(int unknown) :	// NAME 2 d24 [unknown 1]: the class's (the client's root string); the base's argument
		AuxDataClass(unknown, "Stargate"),
		Name("Name", "")
	{
		Add_Child(&Name);
		DeltaContainer::Initialize();
	}

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

#include "aux_harvestable.h"	// Harvestable (0x6F9ED0)
#include "aux_manu.h"	// ManufacturingLab (0x6FA6F0) and the item constructor 0x6FA150

// vtable 0xB01610, constructor 0x6FBDA0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "Component", Westwood XxxClass (D24); structure = C# ComponentObject (C# fields = ours (same names, same order))
class ComponentAuxDataClass : public AuxDataClass
{
public:
	ComponentAuxDataClass(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
};

// Component (0x6FBDA0)
inline ComponentAuxDataClass::ComponentAuxDataClass(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "Component"),
	Name("Name", "")
{
	Add_Child(&Name);
	DeltaContainer::Initialize();
}

#endif //__AUX_ROOTS_H  // PLACEMENT: provisional (D137): D307, no path string pins it
