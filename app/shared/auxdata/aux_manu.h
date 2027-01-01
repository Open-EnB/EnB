// Earth & Beyond client (reconstruction)
/*
**	The ManufacturingLab root with its nested classes (Subcategory, Category: constructors in their classes;
**	PrimaryCategory, KnownFormula) and the item family, a plain header: the item classes, the manufacturing classes
**	(ui_manu: 0xC41630 before T<bool>), then the constructors in co.obj's COMDAT order: the item's 0x6FA150,
**	PrimaryCategories.N 0x6FB1E0, KnownFormula.N 0x6FB760, the lab's 0x6FA6F0 (ui_manu, ui_refinery, ui_analyze,
**	sbaseview number its types: 0x5B6FD0, 0x5EEC10, 0x546540).
**
**	// NAME 1 [aux_manu.h]: provisional file name and placement, D137 (the client's headers are not named by any string)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUX_MANU_H
#define __AUX_MANU_H

#include "delta_numbering.h"
#include "auxdata.h"	// a root: AuxDataClass
#include "aux_roots_item.h"

enum { NUM_MFG_CATEGORY_CHILDREN = 5 };	// NAME 2 builder: Categories and Subcategories each have five entries

// vtable 0xB01BE8 (e.g. ManufacturingLab.PrimaryCategories.N.Categories.N.Subcategories.N)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxSubCategory confirmed by structure (Net-7 Construct 3 = ours; AuxSubCategories holds SubCategory[5]; C# fields = ours (same names, same order)); C# ItemSubcategoryEntry
class ItemSubcategoryData : public DeltaContainer
{
public:
	ItemSubcategoryData(const char *name) :  // NAME 5 thunk A [name 2]
		DeltaContainer(name),
		Name("Name", ""),
		ID("ID", MFG_SUBCATEGORY_NONE),
		Visible("Visible")
	{
		Add_Child(&Name);
		Add_Child(&ID);
		Add_Child(&Visible);
	}

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<MfgSubCategoryEnum> ID;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<bool> Visible;	// +0x1AC  // NAME 5 string: the aux tree's field name
};

// vtable 0xB014A0 (e.g. ManufacturingLab.PrimaryCategories.N.Categories.N)
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 net7: Net-7 AuxCategory confirmed by structure (Net-7 Construct 3 = ours; AuxCategories holds Category[5]; C# fields = ours (same names, same order)); C# ItemCategoryEntry
class ItemCategoryData : public DeltaContainer
{
public:
	ItemCategoryData(const char *name) :  // NAME 5 thunk A [name 2]
		DeltaContainer(name),
		Name("Name", ""),
		ID("ID", -1),
		Subcategories("Subcategories", NUM_MFG_CATEGORY_CHILDREN)
	{
		Add_Child(&Name);
		Add_Child(&Subcategories);
		Add_Child(&ID);
	}

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ID;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaItemVector<ItemSubcategoryData> Subcategories;	// +0x1AC  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01444 (e.g. ManufacturingLab.PrimaryCategories.N)
// NAME 2 net7: Net-7 AuxPrimaryCategory confirmed by structure (Net-7 Construct 2 = ours; AuxPrimaryCategories holds PrimaryCategory[2] (Init(0), Init(1)); C# fields = ours (same names, same order)); C# ItemCategoryGroup
class DeltaPrimaryCategoryClass : public DeltaContainer
{
public:
	DeltaPrimaryCategoryClass(const char *name);	// 0x6FB1E0	// NAME 2 net7 [name 2]: the class's (Net-7's structure name); the field's name, the base's argument

	DeltaString Name;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaItemVector<ItemCategoryData> Categories;	// +0x124  // NAME 5 string: the aux tree's field name
};

// vtable 0xB015B4 (e.g. ManufacturingLab.KnownFormula.N)
  // NAME 5 thunk confirmed: before the rename NAME 4: Net-7 AuxKnownFormula confirmed by structure (C# fields = ours (same names, same order); Net-7 Construct 3 children = ours); C# Formula
class KnownFormulaData : public DeltaContainer
{
public:
	KnownFormulaData(const char *name);	// 0x6FB760	// NAME 5 thunk A [name 2]

	DeltaString ItemName;	// +0x9C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> ItemID;	// +0x124  // NAME 5 string: the aux tree's field name
	DeltaTemplate<int> TechLevel;	// +0x1AC  // NAME 5 string: the aux tree's field name
};

// vtable 0xB01178, constructor 0x6FA6F0
// NAME 5 thunk A: binary.md 5.11; before the rename NAME 2 d24: the client's root string "ManufacturingLab", Westwood XxxClass (D24); structure = Net-7 AuxManufacturingIndex / C# ManufacturingLabObject (C# fields = ours (same names, same order); Net-7 Construct 21 children = ours)
class ManufacturingLabAuxData : public AuxDataClass
{
public:
	ManufacturingLabAuxData(int unknown);  // NAME 5 thunk A [unknown 2]

	DeltaString Name;	// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<ManufacturingModeEnum> Mode;	// +0x128  // NAME 5 string: the aux tree's field name
	DeltaTemplate<ManufacturingValidityEnum> Validity;	// +0x1B0  // NAME 5 string: the aux tree's field name
	DeltaString FailureMessage;	// +0x238  // NAME 5 string: the aux tree's field name
	DeltaTemplate<ManufacturingDifficultyEnum> Difficulty;	// +0x2C0  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> ManufactureTarget;	// +0x348  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> ManufactureComponents;	// +0x3E4  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaItemContainer> ManufactureOverride;	// +0x480  // NAME 5 string: the aux tree's field name
	DeltaMoney NegotiatedCost;	// +0x520  // NAME 5 string: the aux tree's field name
	DeltaMoney BaseCost;	// +0x5B0  // NAME 5 string: the aux tree's field name
	DeltaItemVector<DeltaPrimaryCategoryClass> PrimaryCategories;	// +0x640  // NAME 5 string: the aux tree's field name
	DeltaItemVector<KnownFormulaData> KnownFormula;	// +0x6DC  // NAME 5 string: the aux tree's field name
	DeltaItemVector<KnownFormulaData> PreviousAttempts;	// +0x778  // NAME 5 string: the aux tree's field name
	DeltaTemplate<MfgSubCategoryEnum> CurrentItemCategory;	// +0x814  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> SuccessProbability;	// +0x89C  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> CriticalSuccessProbability;	// +0x924  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ExpectedQuality;	// +0x9AC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MinimumQuality;	// +0xA34  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> MaximumQuality;	// +0xABC  // NAME 5 string: the aux tree's field name
	DeltaTemplate<unsigned int> AdditionalIterations;	// +0xB44  // NAME 5 string: the aux tree's field name
	DeltaTemplate<unsigned int> TechLevelFilterBitfield;	// +0xBCC  // NAME 5 string: the aux tree's field name
};

#include "aux_item.h"

// ManufacturingLab.PrimaryCategories.N (0x6FB1E0)
inline
DeltaPrimaryCategoryClass::DeltaPrimaryCategoryClass(const char *name) :
	DeltaContainer(name),
	Name("Name", ""),
	Categories("Categories", NUM_MFG_CATEGORY_CHILDREN)
{
	Add_Child(&Name);
	Add_Child(&Categories);
}

// ManufacturingLab.KnownFormula.N (0x6FB760)
inline
KnownFormulaData::KnownFormulaData(const char *name) :
	DeltaContainer(name),
	ItemName("ItemName", ""),
	ItemID("ItemID", -1),
	TechLevel("TechLevel")
{
	Add_Child(&ItemName);
	Add_Child(&ItemID);
	Add_Child(&TechLevel);
}

// ManufacturingLab (0x6FA6F0)
inline ManufacturingLabAuxData::ManufacturingLabAuxData(int unknown) :  // NAME 5 thunk A [unknown 2]
	AuxDataClass(unknown, "ManufacturingLab"),
	Name("Name", "Manufacturing Lab"),
	Mode("Mode", MODE_MANUFACTURING),
	Validity("Validity"),
	FailureMessage("FailureMessage", ""),
	Difficulty("Difficulty", MANUFACTURING_DIFFICULTY_IMPOSSIBLE),
	ManufactureTarget("ManufactureTarget", 2),
	ManufactureComponents("ManufactureComponents", 6),
	ManufactureOverride("ManufactureOverride", 1),
	NegotiatedCost("NegotiatedCost", MoneyType(0)),
	BaseCost("BaseCost", MoneyType(0)),
	PrimaryCategories("PrimaryCategories", 2),
	KnownFormula("KnownFormula", 500),
	PreviousAttempts("PreviousAttempts", 15),
	CurrentItemCategory("CurrentItemCategory", MFG_SUBCATEGORY_NONE),
	SuccessProbability("SuccessProbability", 1.0f),
	CriticalSuccessProbability("CriticalSuccessProbability"),
	ExpectedQuality("ExpectedQuality", 1.0f),
	MinimumQuality("MinimumQuality", 1.0f),
	MaximumQuality("MaximumQuality", 1.0f),
	AdditionalIterations("AdditionalIterations"),
	TechLevelFilterBitfield("TechLevelFilterBitfield", 511)
{
	Add_Child(&Name);
	Add_Child(&Mode);
	Add_Child(&Validity);
	Add_Child(&FailureMessage);
	Add_Child(&Difficulty);
	Add_Child(&ManufactureTarget);
	Add_Child(&ManufactureComponents);
	Add_Child(&ManufactureOverride);
	Add_Child(&NegotiatedCost);
	Add_Child(&BaseCost);
	Add_Child(&PrimaryCategories);
	Add_Child(&KnownFormula);
	Add_Child(&PreviousAttempts);
	Add_Child(&CurrentItemCategory);
	Add_Child(&SuccessProbability);
	Add_Child(&CriticalSuccessProbability);
	Add_Child(&ExpectedQuality);
	Add_Child(&MinimumQuality);
	Add_Child(&MaximumQuality);
	Add_Child(&AdditionalIterations);
	Add_Child(&TechLevelFilterBitfield);
	DeltaContainer::Initialize();
}

#endif //__AUX_MANU_H  // PLACEMENT: provisional (D137): D307, no path string pins it
