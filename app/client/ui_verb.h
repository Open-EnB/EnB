// Earth & Beyond client (reconstruction): app\client\ui_verb.h, the verb window (the client's ui_verb.cpp per its asserts;
// this header's name is provisional, NAME 3). Laid out from the constructor 0x6580B0 and the destructor 0x658280.
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_VERB_H  // NAME 2 d24: the header of ui_verb.cpp (the client's __FILE__ 0xB8C43C)
#define UI_VERB_H

#include <set>
#include <vector>
#include "sclient.h"
#include "gd_uimesh.h"
#include "co.h"
#include "..\common\unknown_verb.h"	// VerbEnum

class VerbManagerClass;
class UIMeshClass;
class ClientObjectClass;

// The verb window (0xE0 bytes, tables 0xAF94A4 / 0xAF9498 / 0xAF948C / 0xAF9478; constructor 0x6580B0, destructor 0x658280;
// 0x60D8D0 makes it): the buttons of the watched target's verbs, as the verb manager reports them
class VerbInterface : public InterfaceMemberClass, public ObjectWatchClass  // NAME 5 thunk confirmed
{
public: class ButtonClass;
	VerbInterface(UIViewClass *view, const LayerClass &layer, UIMeshClass *mesh, int arg);	// 0x6580B0  // NAME 1 [view, layer, mesh, arg]: what it does with them
	virtual ~VerbInterface();								// 0x658280 (deleting 0x658250)
	virtual void One_Time();							// 0x6583B0  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x6583D0 (only when not active)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x6583F0 (only when active)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x658410  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int event);					// 0x658430 (a button's event: the verb's packet)  // NAME 5 [event]: the client's assert  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Set_Client_Object(ClientObjectClass *set_target);	// +0x88 0x658C90 (the target; slot +0x0C of the second base calls it with 0)  // NAME 5 thunk [set_target 3 agree]: what it holds / thunk order probable, binary.md 5.11
	virtual void Unknown_Watch_0C() { Set_Client_Object(NULL); }	// second base's +0x0C 0x658220

	void Set_Verbs(const std::set<VerbEnum> &verbs);	// 0x658F40 (for each verb Add_Verb)  // NAME 5 thunk probable [verbs 3]; was Unknown_658F40 taking a pointer: the const reference hashes into the slot (chance 0.0024)
	void Update_Verbs(const std::set<VerbEnum> &adds, const std::set<VerbEnum> &drops);	// 0x659010 (drops first: each one's button disabled; then adds as 0x658F40)  // NAME 5 thunk probable [adds 2, drops 2]; was Unknown_659010 taking pointers: VERB_UPDATE's fields, both const references (chance 0.021)
	ClientObjectClass *Get_Object() { return(Object); }	// NAME 2 builder; was Get_Target: GClass's slot +0x48 is Get_Target (thunk order), which this would override with another return type
	ButtonClass *Find_Button(VerbEnum verb);		// 0x6591F0  // NAME 3 agree qwen+sonnet [verb 2]: what it does
	protected: void Add_Verb_Button(VerbEnum verb); public:						// 0x659240 (makes the button if there is none)	// NAME 5 thunk probable [verb 2] ; was Add_Verb
	private: void Refresh_Verb(VerbEnum verb); public:					// 0x659710 (G_ASSERT 'vb')  // NAME 5 thunk probable [verb 2] ; was Update_Verb
	void Clear_Buttons();								// 0x659870  // NAME 3 agree qwen+sonnet: what it does

	UIMeshClass *Mesh;							// +0x9C (the 0x60D8D0's +0x188)  // NAME 3 agree qwen+sonnet; was InterfaceMesh: ui_group.cpp's
	int UnknownA0;										// +0xA0 (0x60D8D0 passes 0)
	LayerClass Layer;									// +0xA4
	VerbManagerClass *VerbMangerPtr;					// +0xC8  // NAME 5: the client's assert (its spelling)
	int ButtonCount;											// +0xCC (buttons made)  // NAME 3 agree qwen+sonnet; was Count: what it holds
	std::vector<ButtonClass *> Buttons;			// +0xD0 (its allocator; +0xD4 / +0xD8 / +0xDC the pointers)  // NAME 5: the client's assert 'Buttons.empty()'
};

// A verb's button (0x6C bytes, table 0xAF954C; constructor 0x659980): enabled while the verb's low word is 0; the
// Loot verb's flashes once
class VerbInterface::ButtonClass : public UIMeshBttnClass	// NAME 5 thunk confirmed; was UIVerbButtonClass
{
public:
	ButtonClass(VerbEnum verb, RenderObjClass *robj, LayerClass &layer);	// NAME 1 neutral [verb 2, robj 1, layer 1]: 0x659980
	virtual ~ButtonClass();						// +0x00 0x659AA0 (deleting 0x659A70)  // NAME 5 thunk confirmed
	void Set_Verb(VerbEnum verb);						// 0x659AC0  // NAME 3 agree qwen+sonnet [verb 2]: what it does
	VerbEnum Get_Verb();								// 0x659B30 (no callers)  // NAME 3 agree qwen+sonnet: what it does
	void Start_Flash();									// 0x659B50 (Loot only, once)  // NAME 2: what it does
	void Stop_Flash();									// 0x659B90 (no callers)  // NAME 2: what it does

	VerbEnum Verb;										// +0x64  // NAME 5: the client's assert 'Verb_Type(verb)'
	bool HasFlashed;										// +0x68 (0x659B50)  // NAME 3 agree qwen+sonnet; was Flashed: what it holds
};

#endif
