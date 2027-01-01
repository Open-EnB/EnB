// Earth & Beyond client (reconstruction): app\client\ui_commands.cpp, the slash commands window ('tsi29a').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "ui_commands.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "..\input\input.h"
#include "..\audio\soundlib.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\wwstring.h"
#include "..\shared\auth_product.h"


// The buttons Unknown_54 makes: their models' names (0xB7E4D4), also their tooltips' entries
static const char *CommandsButtonNames[3] = { "exit", "add" };	// 0xB7E4D4: three entries, the third empty (the client's zero dword 0xB7E4DC is initialised data)  // NAME 2 builder: what it holds; was Unknown_B7E4D4

// @0x57BAD0
CommandsInterface::CommandsInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selected(-1)
{
	memset(Buttons, 0, sizeof(Buttons));
}

// @0x57BBE0
CommandsInterface::~CommandsInterface()
{
	Deactivate();
	if (Slider != NULL) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	Commands.clear();
}

// @0x57BE50
void CommandsInterface::One_Time()
{
	if (Load_Interface_Mesh("tsi29a", "fa_tsi29a.ini")) {
		int i;
		for (i = 0; i < 2; i++) {
			Buttons[i] = Add_Button(i + 1, CommandsButtonNames[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_COMMANDS", CommandsButtonNames[i]);
		}
		for (i = 0; i < 7; i++) {
			char name[64];
			_snprintf(name, sizeof(name), "name%02d", i);
			Rows[i] = Add_Button(i + 4, name, NULL);
			Rows[i]->HighlightDisabled = true;
			_snprintf(name, sizeof(name), "name%02d_tsi29a", i);
			RowFonts[i] = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh.Peek()));
		}
		Slider = Add_Slider(12, false);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		Load_Commands();
	}
}

// @0x57C080
void CommandsInterface::Activate()
{
	if (!Active) {
		ChatPanelUIBase::Activate();
		Top = -1;
		Setup_List_Slider(Commands.size());
		Enable_Buttons(true);
		if (Buttons[0] != NULL) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
	}
}

// @0x57C1C0
void CommandsInterface::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		InterfaceMemberClass::Deactivate();
	}
}

// @0x57C210
void CommandsInterface::Update_Render()
{
	Update_List_Slider();
	Update_Selection_Highlight();
}

// @0x57C320
bool CommandsInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close();

			return(true);
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Process_Selection(key - 4);
			return(true);
	}
	return(false);
}

// @0x57C450
void CommandsInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	if (View != view) {
		InterfaceMemberClass::Change_View(view, arg);
	}
}

// @0x57C480
void CommandsInterface::Load_Commands()
{
	Commands.clear();
	INIClass ini("slash_commands.ini");
	if (!ini.Is_Loaded()) {
		return;
	}
	int i = 0;
	while (true) {
		{
			char section[64];
			_snprintf(section, sizeof(section), "SLASH-%03d", i);
			if (ini.Find_Section(section) == NULL) {
				return;
			}
			CommandPairClass command;	// NAME 2 builder
			StringClass value;
			ini.Get_String(value, section, "Command", "Undefined");
			if ((const char *)value != NULL) {
				command.Command = (const char *)value;
			}
			ini.Get_String(value, section, "Desc", "No Description available");
			if ((const char *)value != NULL) {
				command.Desc = (const char *)value;
			}
			Commands.push_back(command);
		}
		i++;
	}
}

// @0x57C8B0
void CommandsInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Set_Slider_Range
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_List_Slider();
}

// @0x57C980
void CommandsInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Update_Top_Row
{
	int value = (int)Slider->Value;
	if (Top != value) {
		Top = value;
		Update_Slots();
	}
}

// @0x57CA20
void CommandsInterface::Update_Selection_Highlight()
{
	float x, y;
	Get_Pointer_Position(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Top + i == Selected) {
			RowFonts[i]->Set_Has_Focus(true);
		} else {
			RowFonts[i]->Set_Has_Focus(false);
		}
	}
}

// @0x57CAA0
void CommandsInterface::Update_Slots()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;
		if (index < Commands.size()) {
			RowFonts[i]->Change_Text(Commands[index].Command.c_str(), 0);
		} else {
			RowFonts[i]->Change_Text("", 0);
		}
	}
}

// @0x57CB20
void CommandsInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_57CB20
{
	for (int i = 0; i < 2; i++) {
		if (Buttons[i] != NULL) {
			Buttons[i]->Enable(on);
		}
	}
}

// @0x57CB60
void CommandsInterface::Process_Selection(int row)	// NAME 5 thunk confirmed; was Unknown_57CB60
{
	Selected = Top + row;
	if ((unsigned int)Selected < Commands.size()) {
		FontGroup *font = TheFontManager->Find(InterfaceMesh.Peek());	// NAME 1: neutral (D10)
		if (font != NULL) {
			font->Unknown_6D0A70("WRAP_DESC_TSI29A", Commands[Selected].Desc.c_str());
		}
	}
}

/*
** Notes.
**	The object 0x57BAD0-0x57D540: the constructor first, the guarded <string> initialiser 0x57D4F0 and the adjustor
**	thunks 0x57D520 / 0x57D530 (the second and third tables' deleting destructor) last; ui_combobox.cpp's thunks
**	0x57BAB0 / 0x57BAC0 before it, the next object's PermStringInit initialiser 0x57D540 after (the function
**	records start it at 0x57D530, size 0x165: the thunk and the initialiser as one). 0x57CC00 (the vector's destructor, the
**	constructor's unwind), 0x57CC50, 0x57CC90, 0x57D070, 0x57D340 are the std::vector<CommandPairClass> instances
**	its code makes; 0x57C820 CommandPairClass's destructor.
**	Forms the bytes settle (appfile.py match, every function exact): clear() in the destructor and in 0x57C480 (an
**	explicit erase inlines std::copy, the client calls 0x57D070 from 0x57C480); 0x57C480's loop body in its own block
**	with the index counted after it (the entry's strings freed before the increment), the index declared before the
**	loop, a NULL test on each Get_String result; the rows' if / else calls (0x57CA20, 0x57CAA0: two pushes, not a
**	sete or a ?:); memset of Buttons in the constructor (both stores through ecx).
*/
