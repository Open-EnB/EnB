// Earth & Beyond client (reconstruction): app\shared\auxdata\formula_entry.h, the manufacturing windows' aux data classes
// (ui_manu.cpp's, also read by ui_refinery.cpp): the formula lists under the target item's aux data and their entries,
// the component lists and the tech level filter. One definition of each (audit 2026-11-29, item #2: ui_manu.cpp and
// ui_refinery.cpp held identical copies). Each class's per-class global is its aux data base's.
#ifndef FORMULA_ENTRY_H  // NAME 2 builder [formula_entry.h]: named after its first class, the plan's canonical name
#define FORMULA_ENTRY_H

#include "auxdata.h"

// An entry of the formula lists ('KnownFormula', 'PreviousAttempts'; their class's global at +0x04 is 0xC41628)
class FormulaEntryClass : public DeltaContainer	// NAME 3 agree qwen+sonnet; was UIManuEntryClass: neutral (D10)
{
public:
	char Unknown09C[0x120 - 0x9C];						// +0x09C	// NAME 1 neutral
	const char *Unknown120;								// +0x120: the name ("" ends the list)	// NAME 1 neutral
	char Unknown124[0x1A8 - 0x124];						// +0x124	// NAME 1 neutral
	int Unknown1A8;										// +0x1A8: the item id (ui_manu.cpp's 0x5B39B0, ui_refinery.cpp's 0x5ED530)	// NAME 1 neutral
};

#include "aux_manu.h"				// (after auxdata.h, as ui_cpit.cpp): 'Validity' is ManufacturingLabAuxData's DeltaTemplate<ManufacturingValidityEnum> (0xC41640)

// 'KnownFormula'
class UIManuListClass : public DeltaItemArrayClass<KnownFormulaData>	// NAME 1: neutral (D10)
{
public:
	// UnknownGlobal: the base's (0xC41628, numbered by 0x5B71A0, stored by 0x6FA6F0)
};

// 'ManufactureComponents', 'ManufactureTarget' (its global is the item arrays', 0xC41624)
class UIManuComponentsClass : public DeltaItemArrayClass<DeltaItemContainer>	// NAME 1: neutral (D10)
{
public:
	// UnknownGlobal: the base's (0xC41624)
};

// 'TechLevelFilterBitfield' (bit n - 1 set: tech level n shown); ui_refinery.cpp reads 'AdditionalIterations' through it
class UIManuTechLevelFilterClass : public DeltaTemplate<unsigned int>	// NAME 1: neutral (D10)
{
public:
	// UnknownGlobal: the base's (0xC4163C, numbered by 0x5B6FD0, stored by 0x6FA6F0); Value: the base's (+0x84)

};

#endif // FORMULA_ENTRY_H  // PLACEMENT: provisional (D137): D307, no path string pins it
