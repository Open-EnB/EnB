// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: assumed e:\build\beta\G\app\Client\ui_item_examination_specials.h (interim, D137:
**	the client holds no string of this file or its .cpp; named after its window section 'ITEM_EXAMINATION_SPECIALS'
**	as ui_item_examination_options.cpp's panel is 'ITEM_EXAMINATION_OPTIONS')
**
**	The item examination window's specials panel ('ITEM_EXAMINATION_SPECIALS', 'SPECIALS_IEI00'; 0x7C bytes,
**	table 0xAEE718, its container side 0xAEE708 at +0x4C; constructor 0x537AD0, destructor 0x537F00, deleting
**	0x537ED0; made by the examination window 0x531660) and one special's row (0x6C bytes, table 0xAEE79C,
**	constructor 0x538350).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_ITEM_EXAMINATION_SPECIALS_H  // NAME 2 d24 [ui_item_examination_specials.h]: assumed from the window section 'ITEM_EXAMINATION_SPECIALS' (interim, D137)
#define UI_ITEM_EXAMINATION_SPECIALS_H

#include "dynamic_window_vertical.h"
#include "dynamic_window_horizontal.h"
#include "dynamic_window_background.h"
#include "..\..\wwlib\ref_ptr.h"
#include <vector>

class ClientItemSpecialProperty;
class GadgetCollectionInterface;
class DynamicWindowElementGadgetClass;

class UIItemExaminationSpecialRowClass : public HorizontalDynamicWindow  // NAME 3 agree qwen+sonnet; was UIItemExaminationSpecialClass: as the attributes panel's row
{
public:
	UIItemExaminationSpecialRowClass(const RefCountPtr<ClientItemSpecialProperty> &special, GadgetCollectionInterface *listener);	// 0x538350  // NAME 1 [special, listener]	// NAME 2 builder [special 2, listener 2]
	virtual ~UIItemExaminationSpecialRowClass();												// +0x04 0x538770 (deleting 0x538740)

protected:
	GadgetCollectionInterface *Listener;													// +0x64 (takes the tooltip's gadget)  // NAME 1 [Listener]: as the panel's
	DynamicWindowElementGadgetClass *Gadget;														// +0x68 (the tooltip's, when there is one)  // NAME 3 agree qwen+sonnet: what it holds
};

class ItemExaminationInterfaceSpecialsWindow : public BackgroundDynamicWindow  // NAME 5 thunk confirmed: name-bounties-tried.tsv 2027-01-01; from 'ITEM_EXAMINATION_SPECIALS', as ItemExaminationInterfaceOptionsWindow
{
public:
	ItemExaminationInterfaceSpecialsWindow(GadgetCollectionInterface &listener);		// 0x537AD0  // NAME 1 [listener 2]	// NAME 3 agree qwen+sonnet
	virtual ~ItemExaminationInterfaceSpecialsWindow();											// +0x04 0x537F00 (deleting 0x537ED0)  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv

	void Add_Special(ClientItemSpecialProperty *special);						// 0x5380B0  // NAME 1 [Add_Special, special]: appends to Specials
	void Rebuild();																			// 0x538150  // NAME 3 agree qwen+sonnet: one row per special, as the options panel's
	void Clear();																			// 0x5382B0  // NAME 3 agree qwen+sonnet: as the options panel's

protected:
	GadgetCollectionInterface *Listener;											// +0x64  // NAME 1 [Listener]: passed to each row
	std::vector< RefCountPtr<ClientItemSpecialProperty> > Specials;				// +0x68  // NAME 1 [Specials]	// NAME 2 builder
	RefCountPtr<VerticalDynamicWindow> List;											// +0x78 (the rows)  // NAME 1 [List]
};

#endif
