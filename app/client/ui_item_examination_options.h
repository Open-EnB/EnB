// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_item_examination_options.h (name assumed from
**	ui_item_examination_options.cpp, whose __FILE__ the client holds; no string of this header)
**
**	The item examination window's options panel ('ITEM_EXAMINATION_OPTIONS', 'OPTIONS_IEI00'; 0x80 bytes,
**	constructor 0x5352D0, made by the examination window 0x531660 at its +0xD4) and one option's row
**	('OPTION00_IEI00', 'ItemOptionObject'; 0x74 bytes, constructor 0x535CB0, destructor 0x5362F0).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_ITEM_EXAMINATION_OPTIONS_H  // NAME 2 d24 [ui_item_examination_options.h]: header name assumed from the client's ui_item_examination_options.cpp
#define UI_ITEM_EXAMINATION_OPTIONS_H

#include "dynamic_window_vertical.h"
#include "dynamic_window_horizontal.h"
#include "dynamic_window_background.h"
#include "..\..\wwlib\ref_ptr.h"
#include <vector>

class ClientItemOptionProperty;
class GadgetCollectionInterface;  // ui_dynamicwindow.h's gadget side (the examination window's +0x84, table 0xAEE298)
class DynamicWindowElementGadgetClass;
class ToggleButtonDynamicWindow;
class ToggleButtonStateEvent;

class ItemOptionObject;  // NAME 5 [ItemOptionObject]: forward decl

class ItemExaminationInterfaceOptionsWindow : public VerticalDynamicWindow  // NAME 5 thunk confirmed: name-bounties-tried.tsv 2027-01-01; class from file (D24), ui_item_examination_options.cpp
{
public:
	ItemExaminationInterfaceOptionsWindow(GadgetCollectionInterface &listener);			// 0x5352D0  // NAME 1 [listener 2]	// NAME 3 agree qwen+sonnet
	virtual ~ItemExaminationInterfaceOptionsWindow();											// +0x04 0x5357E0  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv

	void Add_Option(ClientItemOptionProperty *option);								// 0x535970  // NAME 1 [Add_Option, option]: appends to Options
	void Rebuild();																			// 0x535A10  // NAME 3 agree qwen+sonnet: empties the panel, adds the frame and one row per option
	void Clear();																			// 0x535BF0  // NAME 3 agree qwen+sonnet: removes the rows and drops the options

protected:
	GadgetCollectionInterface *Listener;											// +0x64  // NAME 1 [Listener]: passed to each row
	std::vector< RefCountPtr<ClientItemOptionProperty> > Options;						// +0x68  // NAME 2 builder: the options it shows
	RefCountPtr<BackgroundDynamicWindow> Frame;										// +0x78 ('ITEM_EXAMINATION_OPTIONS')  // NAME 1 neutral [Frame]
	RefCountPtr<VerticalDynamicWindow> List;											// +0x7C (the rows)  // NAME 1 [List]
};

class ItemOptionObject : public HorizontalDynamicWindow  // NAME 5 [ItemOptionObject]: the client's RTTI (the receiver of the callback 0xAEE684: MemberCallback<ToggleButtonDynamicWindow, ItemOptionObject, ...>)
{
public:
	ItemOptionObject(const RefCountPtr<ClientItemOptionProperty> &option, GadgetCollectionInterface &listener);	// 0x535CB0  // NAME 1 [ItemOptionObject, option, listener]: client ctor
	virtual ~ItemOptionObject();												// +0x04 0x5362F0 (deleting 0x5362C0)  // NAME 1 [~ItemOptionObject]: virtual dtor

protected:
	void On_Toggle_State(ToggleButtonStateEvent *event, ToggleButtonDynamicWindow *toggle);	// 0x536450 (FAIL_IFs '!event', '!Option': the option's slot +0x18 with the state)  // NAME 1 [On_Toggle_State, toggle]; NAME 2 builder [event, On_Toggle_State, toggle]: the FAIL_IF's

	RefCountPtr<ClientItemOptionProperty> Option;										// +0x64  // NAME 5 assert: ui_item_examination_options.cpp l.176
	GadgetCollectionInterface *Listener;													// +0x68 (takes the tooltip's gadget)  // NAME 1 [Listener]: as the panel's
	DynamicWindowElementGadgetClass *Gadget;														// +0x6C (the tooltip's, 'ItemOptionObject')  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<ToggleButtonDynamicWindow> Toggle;											// +0x70 (if_check_off.tga / if_check_on.tga)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif
