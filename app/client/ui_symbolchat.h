// Earth & Beyond client (reconstruction): app\client\ui_symbolchat.h, the symbol chat menu of the group window (the
// client's ui_symbolchat.cpp per its __FILE__; this header's name is provisional, NAME 1). Laid out from the
// constructor 0x64A480 and the destructor 0x64A7D0.
#ifndef UI_SYMBOLCHAT_H  // NAME 1 [ui_symbolchat.h]: provisional header name for ui_symbolchat.cpp
#define UI_SYMBOLCHAT_H

#include <vector>
#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;				// sclient.h's
class DynamicWindowClass;	// dynamic_window_class.h's
class Unknown51C800Class;	// unknown_51c800.h's
class GadgetClass;			// gadget.h's

// A symbol of the menu (0x14 bytes: 0x64A9B0 news it)
class SymbolOptionClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 4 of 4 slots (all-slot search, 2.6e7 names), 5e-7 expected false; was UISymbolChatOptionStruct
{ public:
	SymbolOptionClass();							// 0x64A330 (uncalled out of line: 0x64A9B0 inlines it)  // NAME 2 builder
	~SymbolOptionClass();						// 0x64A360  // NAME 2 builder
	RefCountPtr<DynamicWindowClass> Window;				// +0x00 (SYMBOL_CHAT_OPTION)
	RefCountPtr<Unknown51C800Class> Text;				// +0x04 (the SymbolString)
	GadgetClass *Gadget;								// +0x08 (a DynamicWindowGadgetClass over Window; its id the symbol, from 1)
	char *Unknown0C;									// +0x0C (the SymbolAsset, nstrdup'd)
	bool Unknown10;										// +0x10 (a CONTEXT symbol: the third section)
};

// ui_symbolchat.cpp's symbol chat menu, the group window's +0xAC (0xAC bytes, the group window's 0x594040 makes it;
// tables 0xAF8A08 / 0xAF89FC / 0xAF89F0): SYMBOL_CHAT_WINDOW with a SYMBOL_CHAT_SECTION for each of the GENERIC, TEAM
// and CONTEXT symbols of 'symbolchatdef.ini' ('fc_symbolchat.ini' its text)
class SymbolChatInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UISymbolChatClass: 8 of 9 slots land, chance 6.4e-19 (FS 2026-12-04)
{
public:
	SymbolChatInterface(SpaceClientClass *client);				// 0x64A480 (0x594040)  // NAME 5 thunk confirmed [client 2]; was sclient
	virtual ~SymbolChatInterface();						// +0x00 0x64A7D0 (deleting 0x64A7A0)  // NAME 5 thunk confirmed
	virtual void Activate();							// +0x58 0x64B050 (opened at the pointer, 'fontclick.wav')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x64B180	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x64B230 (closed by a click outside it)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x64B1C0 (a symbol chosen: kept in +0x84)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x64B200 (only onto another view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_64A9B0();								// 0x64A9B0 (the symbols of 'symbolchatdef.ini' made)  // NAME 1 neutral
	void Unknown_64AF80();								// 0x64AF80 (the symbols removed)  // NAME 1 neutral
	void Unknown_64B2C0();								// 0x64B2C0 (the symbols rebuilt unless open; 0x594040, after its slot +0x54)  // NAME 1 neutral
	int Get_Selected_Symbol(char *text, bool *leader);		// 0x64B2F0: the symbol picked, as text, and whether the leader sent it (0x596DB0)  // NAME 3 agree qwen+sonnet [text 1 neutral, leader 1 neutral]; was Unknown_64B2F0: what 0x596DB0 hands on
	int Unknown84;										// +0x84 (the symbol chosen: 0x64B1C0)
	RefCountPtr<DynamicWindowClass> Window;				// +0x88 (SYMBOL_CHAT_WINDOW)
	RefCountPtr<DynamicWindowClass> Sections[3];		// +0x8C (SYMBOL_CHAT_SECTION: GENERIC, TEAM, CONTEXT)
	GadgetClass *Gadget;								// +0x98 (a DynamicWindowGadgetClass over Window)
	std::vector<SymbolOptionClass *> Options;	// +0x9C  // NAME 2 builder
};

#endif
