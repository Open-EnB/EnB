// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tutorial_manager.h (name assumed from
**	tutorial_manager.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\tutorial_manager.cpp')
**
**	The tutorial steps read from tutorialdef.ini (sections TUTORIAL-0, TUTORIAL-1, ..., each a Step name
**	and its Speech%d / Text%d lines) into an SGI hash_map keyed by the step name (libs/sgistl, D87), the
**	names of the completed tutorials, and the step being played. The client names neither the classes nor
**	the members (D10, D24); the ini keys and the messages ('Tutorial Manager') name what they can.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __TUTORIAL_MANAGER_H  // NAME 2 d24 [tutorial_manager.h]: header name assumed from the client's tutorial_manager.cpp
#define __TUTORIAL_MANAGER_H

#include <string>
#include <vector>
#include <list>
#include <hash_map.h>
#include "..\..\wwlib\nstrdup.h"

struct TutorialLineStruct  // NAME 2: what it holds (one Speech%d / Text%d pair, 0xC bytes)
{
	TutorialLineStruct(const char *speech, const char *text, bool skip_blend);	// 0x6AC180
	~TutorialLineStruct();															// 0x6AC1C0

	char *Speech;																			// +0x00, Speech%d  // NAME 3 agree qwen+sonnet: the ini key
	char *Text;																				// +0x04, Text%d  // NAME 2: the ini key
	bool SkipBlend;																		// +0x08, SkipBlend  // NAME 3 agree qwen+sonnet: the ini key
};

class TutorialInfoClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 12 of 17 slots as a class (dictionary, 1.8e6 names), 1e-4 on the key-blind pass expected false; was TutorialStepStruct
{ public:
	TutorialInfoClass(const char *name);											// 0x6AC200
	~TutorialInfoClass();																// 0x6AC280  // NAME 2 builder

	void Add_Line(const char *speech, const char *text, bool skip_blend);	// 0x6AC340 (no caller; inlined in the loaders)  // NAME 3 agree qwen+sonnet: describes what it does
	TutorialLineStruct *Get_Line(int index);										// 0x6AC5C0 (no caller; inlined in Get_Next_Line)  // NAME 3 agree qwen+sonnet: describes what it does

	char *Name;																				// +0x00, Step  // NAME 2: the ini key
	std::vector<TutorialLineStruct *> Lines;										// +0x04  // NAME 3 agree qwen+sonnet: describes what it holds
};

class TutorialManagerClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's file tutorial_manager.cpp ('Tutorial Manager' in its messages, 'starting up Tutorial Manager system')
{
public:
	TutorialManagerClass();																// 0x6AC600: loads tutorialdef.ini	// NAME 3 agree qwen+sonnet
	~TutorialManagerClass();															// 0x6ACD10

	static void Set_Instance(TutorialManagerClass *manager);					// 0x6ACF30 (0xBE66C8)  // NAME 3 agree qwen+sonnet: describes what it does
	void Set_Tutorial(const char *name);												// 0x6ACF50  // NAME 5 thunk probable [name 2] ; was Start_Step
	void Stop_Tutorial();																		// 0x6AD080  // NAME 5 thunk probable; was Stop_Step
	void Set_Completed(const char *name);											// 0x6AD0A0  // NAME 2: describes what it does
	bool Is_Completed(const char *name);											// 0x6AD120  // NAME 3 agree qwen+sonnet: describes what it does
	bool Was_Just_Finished(const char *name);										// 0x6AD1A0  // NAME 2: describes what it does
	TutorialInfoClass *Find(const char *name);									// 0x6AD230 (no caller)  // NAME 2: describes what it does
	TutorialLineStruct *Get_Next_Line();													// 0x6AD350  // NAME 3 agree qwen+sonnet; was Next_Line: describes what it does
	void Write_Completed_File();														// 0x6AD3E0: writes tutorial.dat  // NAME 2: describes what it does
	bool Read_Completed_File(bool ignore);											// 0x6AD4B0: reads tutorial.dat  // NAME 2: describes what it does
	void Reload();																			// 0x6AD7B0 (no caller)  // NAME 3 agree qwen+sonnet: describes what it does

	static TutorialManagerClass *Get_Instance() { return TheTutorialManager; }				// 0x5F8130 (ui_registration's copy, called at the last tutorial sites of 0x5F3770 / 0x5FBD30)  // NAME 3 agree qwen+sonnet: pairs with Set_Instance
	static TutorialManagerClass *TheTutorialManager;											// 0xBE66C8  // NAME 3 agree qwen+sonnet; was Instance: describes what it holds

private:
	std::hash_map<std::string, TutorialInfoClass *> Steps;					// +0x00  // NAME 3 agree qwen+sonnet: describes what it holds
	std::list<char *> Completed;														// +0x18  // NAME 2: describes what it holds
	TutorialInfoClass *CurrentStep;													// +0x24  // NAME 3 agree qwen+sonnet: describes what it holds
	int CurrentLine;																		// +0x28  // NAME 2: describes what it holds
	char *LastFinished;																	// +0x2C  // NAME 2: describes what it holds
};

#endif //__TUTORIAL_MANAGER_H
