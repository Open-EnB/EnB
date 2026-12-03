// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// The manufacturing classes (SubCategory, Category, PrimaryCategory, KnownFormula, the lab's root).
// Included back in its place (aux_roots.h; Hull's in aux_roots_send.h); the family headers (aux_<family>.h) include
// it first, in the order the client's objects number the classes (auxroots.py SPLITS).
// Functional (D42) as aux_roots.h is: a function not byte-exact is marked on its own address line.
// NAME 1 [aux_roots_manu.h]: provisional file name (the client's headers are not named by any string)

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_ROOTS_MANU_H
#define __AUX_ROOTS_MANU_H

#include "aux_roots_item.h"

// vtable 0xB01BE8 (e.g. ManufacturingLab.PrimaryCategories.N.Categories.N.Subcategories.N)
// NAME 2 net7: Net-7 AuxSubCategory confirmed by structure (Net-7 Construct 3 = ours; AuxSubCategories holds SubCategory[5]; C# fields = ours (same names, same order)); C# ItemSubcategoryEntry
class DeltaSubCategoryClass : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_MANU)
	DeltaSubCategoryClass(const char *name) :
		DeltaContainer(name),
		Name("Name", ""),
		ID("ID", (UnknownB0122CEnum)-1),
		Visible("Visible")
	{
		Add(&Name);
		Add(&ID);
		Add(&Visible);
	}
#else
	DeltaSubCategoryClass(const char *name);
#endif

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<UnknownB0122CEnum> ID;	// +0x124
	DeltaTemplateClass<bool> Visible;	// +0x1AC
};

// vtable 0xB014A0 (e.g. ManufacturingLab.PrimaryCategories.N.Categories.N)
// NAME 2 net7: Net-7 AuxCategory confirmed by structure (Net-7 Construct 3 = ours; AuxCategories holds Category[5]; C# fields = ours (same names, same order)); C# ItemCategoryEntry
class DeltaCategoryClass : public DeltaContainer
{
public:
#if defined(AUX_ROOTS_ALL) || defined(AUX_CTORS_MANU)
	DeltaCategoryClass(const char *name) :
		DeltaContainer(name),
		Name("Name", ""),
		ID("ID", -1),
		Subcategories("Subcategories", 5)
	{
		Add(&Name);
		Add(&Subcategories);
		Add(&ID);
	}
#else
	DeltaCategoryClass(const char *name);
#endif

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> ID;	// +0x124
	DeltaItemArrayClass<DeltaSubCategoryClass> Subcategories;	// +0x1AC
};

// vtable 0xB01444 (e.g. ManufacturingLab.PrimaryCategories.N)
// NAME 2 net7: Net-7 AuxPrimaryCategory confirmed by structure (Net-7 Construct 2 = ours; AuxPrimaryCategories holds PrimaryCategory[2] (Init(0), Init(1)); C# fields = ours (same names, same order)); C# ItemCategoryGroup
class DeltaPrimaryCategoryClass : public DeltaContainer
{
public:
	DeltaPrimaryCategoryClass(const char *name);	// 0x6FB1E0

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaCategoryClass> Categories;	// +0x124
};

// vtable 0xB015B4 (e.g. ManufacturingLab.KnownFormula.N)
// NAME 5: thunk order A, binary.md 5.11; before the rename NAME 4: Net-7 AuxKnownFormula confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 3 children = ours); C# Formula
class KnownFormulaData : public DeltaContainer
{
public:
	KnownFormulaData(const char *name);	// 0x6FB760	// NAME 5 thunk A [name 2]

	DeltaString ItemName;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<int> ItemID;	// +0x124
	DeltaTemplateClass<int> TechLevel;	// +0x1AC
};

// vtable 0xB01178, constructor 0x6FA6F0
// NAME 2 d24: the client's root string "ManufacturingLab", Westwood XxxClass (D24); structure = Net-7 AuxManufacturingIndex / C# ManufacturingLabObject (C# fields = ours (same names, same order); Net-7 Construct 21 children = ours)
class DeltaManufacturingLabClass : public AuxDataClass
{
public:
	DeltaManufacturingLabClass(int unknown);

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<UnknownB013ECEnum> Mode;	// +0x128
	DeltaTemplateClass<UnknownB01394Enum> Validity;	// +0x1B0
	DeltaString FailureMessage;	// +0x238  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<UnknownB0133CEnum> Difficulty;	// +0x2C0
	DeltaItemArrayClass<DeltaItemClass> ManufactureTarget;	// +0x348
	DeltaItemArrayClass<DeltaItemClass> ManufactureComponents;	// +0x3E4
	DeltaItemArrayClass<DeltaItemClass> ManufactureOverride;	// +0x480
	DeltaTemplateClass<MoneyType> NegotiatedCost;	// +0x520  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<MoneyType> BaseCost;	// +0x5B0  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<DeltaPrimaryCategoryClass> PrimaryCategories;	// +0x640
	DeltaItemArrayClass<KnownFormulaData> KnownFormula;	// +0x6DC  // NAME 5 string: the aux tree's field name
	DeltaItemArrayClass<KnownFormulaData> PreviousAttempts;	// +0x778  // NAME 5 string: the aux tree's field name
	DeltaTemplateClass<UnknownB0122CEnum> CurrentItemCategory;	// +0x814
	DeltaTemplateClass<float> SuccessProbability;	// +0x89C
	DeltaTemplateClass<float> CriticalSuccessProbability;	// +0x924
	DeltaTemplateClass<float> ExpectedQuality;	// +0x9AC
	DeltaTemplateClass<float> MinimumQuality;	// +0xA34
	DeltaTemplateClass<float> MaximumQuality;	// +0xABC
	DeltaTemplateClass<unsigned int> AdditionalIterations;	// +0xB44
	DeltaTemplateClass<unsigned int> TechLevelFilterBitfield;	// +0xBCC
};

#endif //__AUX_ROOTS_MANU_H
