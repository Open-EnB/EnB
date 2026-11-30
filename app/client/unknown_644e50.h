// Earth & Beyond client (reconstruction): app\client\unknown_644e50.h, a row of the starbase symbol chat menu
// (unknown_644e50.cpp's 0x644E50 / 0x644E70; the .cpp's name is provisional). One definition, the copy
// unknown_644e50.cpp, ui_starbase.cpp and ui_starbase_light.cpp each held (audit 2026-11-29, item #2).
#ifndef UNKNOWN_644E50_H  // NAME 1 [unknown_644e50.h]: named after unknown_644e50.cpp, whose name is provisional
#define UNKNOWN_644E50_H

#include "..\..\wwlib\ref_ptr.h"

class DynamicWindowClass;
class Unknown51C800Class;
class GadgetClass;

struct UIStarbaseSymbolChatOptionStruct	// NAME 3 agree qwen+sonnet: neutral (D10): a row of the menu (0x0C bytes: 0x645510 news it)
{
	UIStarbaseSymbolChatOptionStruct();								// 0x644E50 (uncalled out of line: 0x645510 inlines it)
	~UIStarbaseSymbolChatOptionStruct();				// 0x644E70	// NAME 2 builder
	RefCountPtr<DynamicWindowClass> Window;				// +0x00 (SYMBOL_CHAT_OPTION)	// NAME 2 builder
	RefCountPtr<Unknown51C800Class> Text;				// +0x04 (the option's name)	// NAME 2 builder
	GadgetClass *Gadget;								// +0x08 (a DynamicWindowGadgetClass over Window; its id the option)	// NAME 2 builder
};

#endif // UNKNOWN_644E50_H
