#include "ui_item_examination_options.h"
#include "item/client_item_property_option.h"
#include "dynamic_window_text.h"
#include "dynamic_window_toggle.h"
#include "gd_dynamicelement.h"
#include "gadget_collection_interface.h"
#include "..\shared\unknown_signalbase.h"
#include "..\shared\g_assert.h"
#include <algorithm>
#include "rect.h"

ItemExaminationInterfaceOptionsWindow::ItemExaminationInterfaceOptionsWindow(GadgetCollectionInterface &listener) :  // NAME 2 builder [listener 2]: what they hold
	VerticalDynamicWindow(0x82),
	Listener(&listener)
{
	Frame = Create_NEW(new BackgroundDynamicWindow("ITEM_EXAMINATION_OPTIONS", 2));
	RefCountPtr<VerticalDynamicWindow> contents = Create_NEW(new VerticalDynamicWindow(6));
	RefCountPtr<TextDynamicWindow> title = TextDynamicWindow::Create("OPTIONS_IEI00", "Options", 0);  // NAME 2 builder: the section heading
	contents->Add_Element(title);
	List = Create_NEW(new VerticalDynamicWindow(6));
	contents->Add_Element(List);
	Frame->Set_Contents(contents);
}

ItemExaminationInterfaceOptionsWindow::~ItemExaminationInterfaceOptionsWindow()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
	List->Remove_All(true);
	Remove_All(true);
	Options.clear();
	List = NULL;
}

void ItemExaminationInterfaceOptionsWindow::Add_Option(ClientItemOptionProperty *option)
{
	RefCountPtr<ClientItemOptionProperty> ptr = Create_Peek(option);  // NAME 2 builder: what it holds
	Options.push_back(ptr);
}

void ItemExaminationInterfaceOptionsWindow::Rebuild()
{
	Remove_All(false);
	if (Options.size() != 0) {
		Add_Element(Frame);
		std::sort(Options.begin(), Options.end());
		for (std::vector< RefCountPtr<ClientItemOptionProperty> >::iterator it = Options.begin(); it != Options.end(); ++it) {  // NAME 2 builder: what it holds
			RefCountPtr<ItemOptionObject> option = Create_NEW(new ItemOptionObject(*it, *Listener));	// NAME 2 builder: the row made for it
			List->Add_Element(option);
		}
	}
}

void ItemExaminationInterfaceOptionsWindow::Clear()
{
	List->Remove_All(true);
	Remove_All(false);
	Options.clear();
}

ItemOptionObject::ItemOptionObject(const RefCountPtr<ClientItemOptionProperty> &option, GadgetCollectionInterface &listener) :
	HorizontalDynamicWindow(6),
	Option(option),
	Listener(&listener),
	Gadget(NULL)
{
	const RectClass minimum(0, 0, 24.0f, 0.0f);	// NAME 2 builder: minimum width with no height requirement
	static Vector2 minimum_size = minimum.Lower_Right() - minimum.Upper_Left();	// NAME 2 builder: order-fit, provisional (.bss key before icon_size, 0x535CB0 passes this to Set_Desired_Size); was min_size
	const RectClass button(0, 0, 16.0f, 16.0f);	// NAME 2 builder: bounds of the toggle passed to Create
	static Vector2 toggle_icon_size = button.Lower_Right() - button.Upper_Left();	// NAME 2 builder: order-fit, provisional (.bss key between minimum_size and the guard); was icon_size
	std::vector<std::string> textures;

	textures.push_back("if_check_off.tga");
	textures.push_back("if_check_on.tga");
	Toggle = ToggleButtonDynamicWindow::Create(textures, toggle_icon_size, &listener, 0);
	Toggle->Set_Desired_Size(minimum_size);
	Toggle->Set_State(option->Unknown_14() ? 1 : 0);
	Get_Signal_Map_Instance().Add(Toggle.Peek(), this, &ItemOptionObject::On_Toggle_State, ToggleButtonStateEvent());
	Add_Element(Toggle);
	RefCountPtr<TextDynamicWindow> label = TextDynamicWindow::Create("OPTION00_IEI00", option->Label, 0x12);  // NAME 2 builder: the attribute label
	Add_Element(label);
	std::string tooltip = option->Get_Tooltip_Text();  // NAME 2 builder
	if (!tooltip.empty()) {
		Gadget = new DynamicWindowElementGadgetClass(*this);
		Gadget->Set_ToolTip(tooltip.c_str());
		GadgetClass::Set_Tooltip_Name(Gadget, "ItemOptionObject");
		Listener->Add_Gadget(Gadget, Listener->Get_Next_Gadget_Id(), -1);
	}
}

ItemOptionObject::~ItemOptionObject()
{
	Get_Signal_Map_Instance().disconnect(Toggle.Peek(), this, &ItemOptionObject::On_Toggle_State, ToggleButtonStateEvent());
	if (Gadget != NULL) {
		Listener->Unknown84_0C(Gadget);
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
	Remove_All(true);
}










































































void ItemOptionObject::On_Toggle_State(ToggleButtonStateEvent *event, ToggleButtonDynamicWindow *toggle)
{
	FAIL_IF(!event) return;
	FAIL_IF(!Option) return;
	Option->Unknown_18(event->State != 0);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_item_examination_options.cpp (its __FILE__: the
**	option row's FAIL_IFs '!event' / '!Option', lines 175 / 176, 0x536450).
**
**	Partial (IE1, run 2026-11-05-night): the options panel's constructor 0x5352D0, destructor 0x5357E0 (deleting 0x5357B0),
**	Add_Option 0x535970, Rebuild 0x535A10 and Clear 0x535BF0 exact, with
**	the copies they bring: Create_NEW 0x536610, std::_Sort_0 0x536B20 / _Sort 0x537080 / copy_backward
**	0x536ED0 over the options and RefCountPtr<ClientItemOptionProperty>'s copy 0x536EA0, assignment
**	0x536A80 and destructor 0x5365E0. IE3 (run 2026-11-10): the row's destructor 0x5362F0 (deleting 0x5362C0) and
**	its toggle callback 0x536450 exact with the MemberCallback's slots 0x536F70-0x537050, and the row's constructor
**	0x535CB0 (the MemberCallback's constructor 0x536F40 out of line: four dead size() reads spend the client's inline
**	budget; SignalMap::Add forwarding to the template connect does it too but loses radar_data 0x7BB1D0 and ui_scan
**	0x6100C0). The toggle's event is built through ToggleButtonStateEvent's out-of-line
**	constructor 0x51E7F0 (dynamic_window_toggle.cpp).
*/
