// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: assumed e:\build\beta\G\app\Client\ui_item_examination_attributes.h (interim, D137:
**	the client holds no string of this file or its .cpp; named after its window section 'ITEM_EXAMINATION_ATTRIBUTES'
**	as ui_item_examination_options.cpp's panel is 'ITEM_EXAMINATION_OPTIONS')
**
**	The item examination window's attributes panel ('ITEM_EXAMINATION_ATTRIBUTES', 'ATTRIBUTES_IEI00'; 0x7C bytes,
**	table 0xAEE390, its container side 0xAEE380 at +0x4C; constructor 0x532BA0, destructor 0x533000, deleting
**	0x532FD0; made by the examination window 0x531660) and one attribute's row ('ATTRIBUTE00_IEI00'; 0x6C bytes,
**	constructor 0x533450).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_ITEM_EXAMINATION_ATTRIBUTES_H  // NAME 2 d24 [ui_item_examination_attributes.h]: assumed from the window section 'ITEM_EXAMINATION_ATTRIBUTES' (interim, D137)
#define UI_ITEM_EXAMINATION_ATTRIBUTES_H

#include "dynamic_window_vertical.h"
#include "dynamic_window_horizontal.h"
#include "dynamic_window_background.h"
#include "..\..\wwlib\ref_ptr.h"
#include <vector>

class ClientItemAttributeProperty;
class GadgetCollectionInterface;
class DynamicWindowElementGadgetClass;

class ItemAttributeObject : public HorizontalDynamicWindow  // NAME 5 thunk confirmed: 2/2 slots, its guard .bss key; was UIItemExaminationAttributeClass
{
public:
	ItemAttributeObject(const RefCountPtr<ClientItemAttributeProperty> &attribute, GadgetCollectionInterface *listener);	// 0x533450  // NAME 5 thunk confirmed [attribute 1 neutral, listener 1 neutral]: as the class
	virtual ~ItemAttributeObject();												// +0x04 0x533AC0 (deleting 0x533A90)  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv

protected:
	GadgetCollectionInterface *Listener;													// +0x64 (takes the tooltip's gadget)  // NAME 1 [Listener]: as the panel's
	DynamicWindowElementGadgetClass *Gadget;														// +0x68 (the tooltip's, when there is one)  // NAME 3 agree qwen+sonnet: what it holds
};

class ItemExaminationInterfaceAttributesWindow : public BackgroundDynamicWindow  // NAME 5 thunk confirmed: name-bounties-tried.tsv 2027-01-01; from 'ITEM_EXAMINATION_ATTRIBUTES', as ItemExaminationInterfaceOptionsWindow
{
public:
	ItemExaminationInterfaceAttributesWindow(GadgetCollectionInterface *listener);		// 0x532BA0  // NAME 1 [listener 2]	// NAME 3 agree qwen+sonnet
	virtual ~ItemExaminationInterfaceAttributesWindow();											// +0x04 0x533000 (deleting 0x532FD0)  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv

	void Add_Attribute(ClientItemAttributeProperty *attribute);						// 0x5331B0  // NAME 1 [Add_Attribute, attribute]: appends to Attributes
	void Rebuild();																			// 0x533250  // NAME 3 agree qwen+sonnet: one row per attribute, as the options panel's
	void Clear();																			// 0x5333B0  // NAME 3 agree qwen+sonnet: as the options panel's

protected:
	GadgetCollectionInterface *Listener;											// +0x64  // NAME 1 [Listener]: passed to each row
	std::vector< RefCountPtr<ClientItemAttributeProperty> > Attributes;				// +0x68  // NAME 2 builder: the attributes it shows
	RefCountPtr<VerticalDynamicWindow> List;											// +0x78 (the rows)  // NAME 1 [List]
};

#endif
