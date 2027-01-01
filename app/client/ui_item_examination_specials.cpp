#include "ui_item_examination_specials.h"
#include "item/client_item_property_special.h"
#include "dynamic_window_text.h"
#include "gd_dynamicelement.h"
#include "gadget_collection_interface.h"
#include "..\shared\g_assert.h"
#include <algorithm>

ItemExaminationInterfaceSpecialsWindow::ItemExaminationInterfaceSpecialsWindow(GadgetCollectionInterface &listener) :  // NAME 2 builder [listener 2]: what they hold
	BackgroundDynamicWindow("ITEM_EXAMINATION_SPECIALS", 6),
	Listener(&listener)
{
	RefCountPtr<VerticalDynamicWindow> contents = Create_NEW(new VerticalDynamicWindow(6));
	RefCountPtr<TextDynamicWindow> title = TextDynamicWindow::Create("SPECIALS_IEI00", "Specials", 0);  // NAME 2 builder: the section heading
	contents->Add_Element(title);
	List = Create_NEW(new VerticalDynamicWindow(0x16));
	contents->Add_Element(List);
	Set_Contents(contents);
}

ItemExaminationInterfaceSpecialsWindow::~ItemExaminationInterfaceSpecialsWindow()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
	List->Remove_All(true);
	Set_Contents(NULL);
	Specials.clear();
	List = NULL;
}

void ItemExaminationInterfaceSpecialsWindow::Add_Special(ClientItemSpecialProperty *special)
{
	RefCountPtr<ClientItemSpecialProperty> ptr = Create_Peek(special);	// NAME 2 builder
	Specials.push_back(ptr);
}

void ItemExaminationInterfaceSpecialsWindow::Rebuild()
{
	std::sort(Specials.begin(), Specials.end());
	for (std::vector< RefCountPtr<ClientItemSpecialProperty> >::iterator it = Specials.begin(); it != Specials.end(); ++it) {	// NAME 2 builder
		RefCountPtr<UIItemExaminationSpecialRowClass> row = Create_NEW(new UIItemExaminationSpecialRowClass(*it, Listener));
		List->Add_Element(row);
	}
}

void ItemExaminationInterfaceSpecialsWindow::Clear()
{
	List->Remove_All(true);
	Specials.clear();
}

UIItemExaminationSpecialRowClass::UIItemExaminationSpecialRowClass(const RefCountPtr<ClientItemSpecialProperty> &special, GadgetCollectionInterface *listener) :	// NAME 2 builder [special 2, listener 2]
	HorizontalDynamicWindow(0x10),
	Listener(listener),
	Gadget(NULL)
{
	bool usable = special->Is_Usable();
	std::vector<ClientItemPropertySpecialLineStruct> lines = special->Get_Lines();
	for (std::vector<ClientItemPropertySpecialLineStruct>::iterator it = lines.begin(); it != lines.end(); ++it) {
		std::string font = "SPECIALS00_IEI00";
		if (it->Bold) {
			font += "_BOLD";
		}
		if (!usable) {
			font += "_UNUSABLE";
		}
		RefCountPtr<TextDynamicWindow> text = TextDynamicWindow::Create(font.c_str(), it->Text, 0x90);  // NAME 2 builder: the special property line
		Add_Element(text);
	}
	std::string tooltip = special->Get_Tooltip_Text();  // NAME 2 builder
	if (!tooltip.empty()) {
		Gadget = new DynamicWindowElementGadgetClass(*this);
		Gadget->Set_ToolTip(tooltip.c_str());
		Gadget->Unknown2C_06 = false;
		Listener->Add_Gadget(Gadget, Listener->Get_Next_Gadget_Id(), -2);
	}
}

UIItemExaminationSpecialRowClass::~UIItemExaminationSpecialRowClass()
{
	if (Gadget != NULL) {
		Listener->Unknown84_0C(Gadget);
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
	Remove_All(true);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4). PLACEMENT: provisional (D137): a __FILE__ or assert of the object would name the file (named from its window section).
**	Original location: assumed e:\build\beta\G\app\Client\ui_item_examination_specials.cpp (interim, D137: the client
**	holds no string of this file; named after its window section 'ITEM_EXAMINATION_SPECIALS', as
**	ui_item_examination_attributes.cpp, whose code it repeats for ClientItemSpecialProperty).
**
**	Partial (IE2, run 2026-11-05-night): the constructor 0x537AD0, destructor 0x537F00 (deleting 0x537ED0), Add_Special
**	0x5380B0, Rebuild 0x538150 and Clear 0x5382B0 exact. IE3 (run 2026-11-10): the row's constructor 0x538350
**	(one text per line of the special, font 'SPECIALS00_IEI00' with '_BOLD' / '_UNUSABLE'), destructor 0x538770 and
**	deleting 0x538740 exact. 0x539790 is the sort's insertion step with the special's operator< inlined.
*/
