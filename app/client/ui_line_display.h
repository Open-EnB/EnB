// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_line_display.h (name assumed from
**	ui_line_display.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\ui_line_display.cpp')
**
**	The line display: a screen of the UI kit (intrface.cpp's class, intrface.h) that shows one message line at a time from a queue, keeps a history of the shown
**	lines (Prev / Next Ephemeral History), picks random texts and fonts from ephemeral.ini and keeps one
**	text object per STR-n section of fc_line_display.ini, both in SGI hash_maps keyed by name
**	(libs/sgistl, D87). The client names neither the classes nor the members (D10, D24); the ini keys
**	and the asserts ('Client', 'Current->DisplayTimeMS > 0') name what they can.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __UI_LINE_DISPLAY_H  // NAME 2 d24 [ui_line_display.h]: header name assumed from the client's ui_line_display.cpp
#define __UI_LINE_DISPLAY_H

#include <string>
#include <vector>
#include <hash_map.h>
#include "..\shared\g_assert.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "intrface.h"

class INIClass; class SpaceClientClass;

// The text object of one STR-n section is fontmanager.h's FontSys (0x4E8 bytes, constructor 0x6D47C0)
class FontSys;
typedef FontSys LineDisplayTextClass;  // NAME 1: neutral (D10): what the line display keeps per STR-n

// One Ephemeral-%02d section of ephemeral.ini (0x88 bytes)
class LineDisplayInfo  // NAME 5 thunk A: binary.md 5.11
{ public:
	LineDisplayInfo(int index, INIClass &ini);												// 0x5A4B50  // NAME 5 thunk confirmed [index 2, ini 2]
	std::string Pick_Font();																// 0x5A5080: a FontType by the FontChance weights  // NAME 3 agree qwen+sonnet: describes what it does
	std::string Get_Type() const { return Type; }											// 0x5A6200 (out of line in Load)  // NAME 3 agree qwen+sonnet: describes what it does
	std::string Get_Text() const { return Text; }											// 0x5A7C60  // NAME 2: describes what it does

	std::string Type;																		// +0x00, Type  // NAME 2: the ini key
	std::string Text;																		// +0x10, Text  // NAME 2: the ini key
	std::string FontType[5];																// +0x20, FontType%02d  // NAME 2: the ini key
	int Chance[5];																			// +0x70, FontChance%02d summed up  // NAME 2: the ini key
	int TotalChance;																		// +0x84  // NAME 3 agree qwen+sonnet: describes what it holds
};

// One STR-n section of fc_line_display.ini (0x14 bytes)
class LineDisplayFont  // NAME 5 thunk confirmed: 11 of 18 slots, chance 3.4e-33, a class by 8 of 14 more (keyflip.py, 4.4e-23); was LineDisplayStringStruct
{
public:
	LineDisplayFont(const char *name);												// 0x5A52A0  // NAME 2 builder [name 2]
	void Show(int on);																		// 0x5A53E0  // NAME 2: describes what it does
	std::string Get_Name() const { return Name; }											// 0x5A6380 (out of line in Load)  // NAME 3 agree qwen+sonnet: describes what it does
	RefCountPtr<LineDisplayTextClass> Get_Text() const { return Text; }					// 0x5A80D0  // NAME 2: describes what it does

	std::string Name;																		// +0x00, StringID  // NAME 2: the ini key
	RefCountPtr<LineDisplayTextClass> Text;													// +0x10  // NAME 2: describes what it holds
};


// the UI kit's base classes: intrface.h

class LineDisplayInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed
{
public: struct LineStruct;
	LineDisplayInterface(SpaceClientClass *client);										// 0x5A5410  // NAME 5 thunk confirmed builder [client 2 builder]: the class's constructor: ctor takes SpaceClientClass *, family 3 of 17 (sigpass) / 4 of 27 (S2) slots, chance 7.2e-11
	virtual ~LineDisplayInterface();															// 0x5A58A0
	virtual void One_Time();																// 0x5A5DA0: loads ephemeral.ini and fc_line_display.ini  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();																// 0x5A6500  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();																// 0x5A6520	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();																// 0x5A69B0: shows the next line  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);														// 0x5A70B0: 1 = previous, 2 = next history line  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Install_Control_Keys(ControlKeysManager *manager);								// 0x5A6550: registers the history keys	// NAME 3 agree qwen+sonnet [manager 2] ; was Unknown_70
	virtual void Remove_Control_Keys(ControlKeysManager *manager);								// 0x5A6780: removes them	// NAME 5 thunk confirmed; was Set_Control_Keys: override of the slot the rows name (0x405862, 0x40816B, 0x40B0F5); override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);									// 0x5A7E80  // NAME 5 thunk confirmed [view 2, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)

	std::string Format_Line(const char *text, int count, int index);				// 0x5A72B0: one of count lines, '...' where it was split  // NAME 2: describes what it does
	void Add_Line(const char *text, int display_time, const char *font, int priority);	// 0x5A7690  // NAME 2: describes what it does
	void Add_Line_7(const char *text, int display_time, const char *font);				// 0x5A7A20  // NAME 1: neutral (D10): Add_Line at priority 7
	void Add_Line_3(const char *text, int display_time, const char *font);				// 0x5A7A50  // NAME 1: neutral (D10): Add_Line at priority 3
	void Show_Ephemeral(const char *type);													// 0x5A7A80  // NAME 2: describes what it does
	void Flush_Lines();																		// 0x5A7DE0: every queued line into the history  // NAME 2: describes what it does
	void Clear();																			// 0x5A8100  // NAME 2: describes what it does
	void Skip();																			// 0x5A8310  // NAME 2: describes what it does
	void Update_Mission_Messages();																	// 0x5A8350: the mission messages	// NAME 3 agree qwen+sonnet; was Unknown_5A8350
	LineDisplayInfo *Find_Ephemeral(const char *type);										// 0x5A8B60  // NAME 3 agree qwen+sonnet [type 2]: describes what it does
	RefCountPtr<LineDisplayTextClass> Find_Text(const char *name);							// 0x5A8C70  // NAME 2: describes what it does

private:
	LineStruct *Current;															// +0x84 (the assert's name)  // NAME 2 builder
	std::vector<LineStruct *> Queue;												// +0x88: queued, by priority  // NAME 3 agree qwen+sonnet; was Lines: describes what it holds
	std::vector<LineStruct *> History;											// +0x98: shown  // NAME 3 agree qwen+sonnet: describes what it holds
	int HistoryIndex;																		// +0xA8: -1 when not browsing  // NAME 3 agree qwen+sonnet: describes what it holds
	bool HistoryMode;																		// +0xAC  // NAME 2: describes what it holds
	bool UnknownAD;																			// +0xAD
	int UnknownB0;																			// +0xB0
	int UnknownB4;																			// +0xB4
	bool MissionsInitialized;																			// +0xB8	// NAME 3 agree qwen+sonnet; was UnknownB8
	std::hash_map<std::string, LineDisplayInfo *> EphemeralMap;								// +0xBC  // NAME 3 agree qwen+sonnet; was Ephemerals: describes what it holds
	std::hash_map<std::string, LineDisplayFont *> Strings;							// +0xD4  // NAME 2: describes what it holds
	std::string Style;																		// +0xEC: "Simple", "MessageLine"  // NAME 2: describes what it holds
	bool IsPersistent;																			// +0xFC	// NAME 3 agree qwen+sonnet; was UnknownFC
};

// One queued or shown line (0x28 bytes)
struct LineDisplayInterface::LineStruct	// NAME 5 thunk confirmed; was LineDisplayLineStruct: what it holds
{
	std::string Text;																		// +0x00  // NAME 2: describes what it holds
	std::string Font;																		// +0x10  // NAME 2: describes what it holds
	unsigned int DisplayTimeMS;																		// +0x20 (the assert's name)  // NAME 2 builder
	unsigned int Priority;																			// +0x24  // NAME 3 agree qwen+sonnet: describes what it holds
};

#endif //__UI_LINE_DISPLAY_H
