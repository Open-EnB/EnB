// Earth & Beyond client (reconstruction): app\client\ui_chat_reply.h, the chat panel's reply list (the symbol chat
// menu of 'fc_symbolchat.ini', a row a name). The file name is by convention (D289): no __FILE__, assert or string
// names the object 0x56E170-0x56F40F. Laid out from the constructor 0x56E2A0 and the destructor 0x56E5A0.
#ifndef UI_CHAT_REPLY_H  // NAME 2 builder [ui_chat_reply.h]; was unknown_56e170.h: by convention from its class ChatReplyInterface (thunk order) and its place in retail's object order (between ui_chat_panel_base and ui_chat_window)
#define UI_CHAT_REPLY_H

#include <list>
#include <string>
#include <vector>
#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;				// sclient.h's
class DynamicWindowClass;	// dynamic_window_class.h's
class Unknown51C800Class;	// unknown_51c800.h's
class GadgetClass;			// gadget.h's

// A row of the list (0x0C bytes: 0x56E7F0 news it)
struct UIChatReplyListOptionStruct	// NAME 1: neutral (D10)
{
	UIChatReplyListOptionStruct();						// 0x56E170 (uncalled out of line: 0x56E7F0 inlines it)
	~UIChatReplyListOptionStruct();						// 0x56E190
	RefCountPtr<DynamicWindowClass> Window;				// +0x00 (SYMBOL_CHAT_OPTION)
	RefCountPtr<Unknown51C800Class> Text;				// +0x04 (the name)
	GadgetClass *Gadget;								// +0x08 (a DynamicWindowGadgetClass over Window; its id the row, from 1)
};

// The reply list at the chat panel's +0x1E8 (0xA4 bytes, the panel's 0x5629E0 makes it; tables 0xAF024C / 0xAF0240 /
// 0xAF0234): SYMBOL_CHAT_WINDOW with one SYMBOL_CHAT_SECTION, a SYMBOL_CHAT_OPTION row for each name handed in; the
// same shape as ui_starbase.cpp's symbol chat menu (StarbaseActionInterface)
class ChatReplyInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UIChatReplyListClass: 8 of 11 slots land, chance 6.5e-15 (FS 2026-12-04)
{
public:
	ChatReplyInterface(SpaceClientClass *client);				// 0x56E2A0  // NAME 5 thunk confirmed [client 2]
	virtual ~ChatReplyInterface();					// +0x00 0x56E5A0 (deleting 0x56E570)  // NAME 5 thunk confirmed
	virtual void Activate();							// +0x58 0x56ED10 (opened at the pointer, 'fontclick.wav')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x56EE40	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x56EE70 (a row chosen: kept in +0x84)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Build_Options(std::list<std::string> &names, int arg);	// 0x56E7F0 (a row for each name)  // NAME 3 agree qwen+sonnet [names 1 neutral, arg 1 neutral]; was Unknown_56E7F0: what 0x56EED0 passes
	void Clear_Options();								// 0x56EC50 (the rows removed; uncalled out of line)	// NAME 3 agree qwen+sonnet; was Unknown_56EC50
	void Unknown_56EEB0();								// 0x56EEB0 (empty; no caller)  // NAME 1 neutral
	void Unknown_56EED0(std::list<std::string> &names, int arg);	// 0x56EED0 (the rows rebuilt unless open; the panel's 0x567540)  // NAME 1 [names, arg]: what 0x567540 passes
	int Get_Selected_Index();								// 0x56EFB0 (the row chosen (1-based), cleared; 0 for none; the panel's 0x567760)	// NAME 3 agree qwen+sonnet; was Unknown_56EFB0
	int Unknown84;										// +0x84 (the row chosen: 0x56EE70)
	RefCountPtr<DynamicWindowClass> Window;				// +0x88 (SYMBOL_CHAT_WINDOW)
	RefCountPtr<DynamicWindowClass> Section;			// +0x8C (SYMBOL_CHAT_SECTION)
	GadgetClass *Gadget;								// +0x90 (a DynamicWindowGadgetClass over Window)
	std::vector<UIChatReplyListOptionStruct *> Options;	// +0x94
};

#endif
