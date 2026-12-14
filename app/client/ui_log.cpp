// Earth & Beyond client (reconstruction): app\client\ui_log.cpp, the log book window (no __FILE__; client
// 0x5AAE40-0x5ACB7F between ui_line_display.cpp's tables and ui_login.cpp's constructor 0x5ACB80). Notes at the end.
// PLACEMENT: provisional (D137): the file name from the tooltip section 'UI_LOG' (the windows' UI_<file> pattern) and the model 'log00a'; a __FILE__ or an assert would place it
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string>
#include <vector>
#include "ui_chat_panel.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "gd_text_editor.h"
#include "textgadg.h"
#include "option.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\wwstring.h"
#include "..\shared\auth_product.h"













// 0x8192C0: a printf into a std::string (ui_guild.cpp's)
#include "ui_guild.h"

#include "ui_log.h"


























// The buttons' models and their texts (0xB80F58, 0xB80F74)
static const char *LogEntryButtonNames[7] = { NULL, "exit2", "previous", "next", "date_stamp", "Entry_Field00" };	// 0xB80F54: by the button's id, entries 0 and 6 empty  // NAME 2 builder: what it holds; was Unknown_B80F58  // PLACEMENT: provisional (D137): both tables ui_log.cpp's by .data position alone (0xB80F54, 0xB80F70)
static const char *LogEntryTextNames[7] = { NULL, NULL, "PREV_log00a", "NEXT_log00a", "DATESTAMP_log00a" };	// 0xB80F70: by the button's id  // NAME 2 builder: what it holds; was Unknown_B80F74

// 0x5AAE40
LogEntryInterface::LogEntryInterface(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Editor(NULL),
	Page(1),
	DateInserted(false),
	Unknown0C9(false)
{
	for (int i = 0; i < 6; i++) {
		Buttons[i] = NULL;
	}
	Page = OptionManagerClass::Instance->Get_Int("Current_Log_Page");
	Page = (Page >= 999) ? 999 : ((Page < 1) ? 1 : Page);
}

// 0x5AAF60
LogEntryInterface::~LogEntryInterface()
{
	Save_Page();
	GadgetClass::Destroy(Editor);
	Editor = NULL;
	GadgetClass::Destroy(PageEntry);
	PageEntry = NULL;
	GadgetClass::Destroy(Slider);
	Slider = NULL;
}


// 0x5AB030
void LogEntryInterface::One_Time()
{
	if (Load_Interface_Mesh("log00a", "fa_log00a.ini")) {
		InterfaceSortScopeClass sort(this);
		for (int id = 1; id < 6; id++) {
			Buttons[id] = Add_Button(id, LogEntryButtonNames[id], LogEntryTextNames[id]);
			GadgetClass::Set_Tooltip(Buttons[id], "UI_LOG", LogEntryButtonNames[id]);
		}
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
		Slider = new GadgetSlider(false);
		Slider->Attach(InterfaceMesh, 0, 0);
		Slider->Set_Range(0, 0, true);
		RefCountPtr<RenderObjClass> message = Create_NEW(InterfaceMesh->Get_Sub_Object_By_Name("message"));
		Editor = new TextEditorGadget(this, message, "UI_LOG_FONT", Slider, 0x400, "");
		GadgetClass::Set_Tooltip(Editor, "UI_LOG", "DETAILS");
		SpaceClientClass *space_client = Client->As_Space_Client();	// NAME 2 builder: the client assigned to the log editor
		TextEditorGadget *details_editor = Editor;	// NAME 2 builder: the DETAILS gadget
		details_editor->Client = space_client;
		RefCountPtr<RenderObjClass> entry = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("Entry_Field00"));
		PageEntry = new FontSysEditGadget(this, 3, "PAGE_EDIT_log00a", entry.Peek(), Unknown_B08C98 | Unknown_B08CA8, 0);
		PageEntry->Set_String("", 0);
		PageEntry->Set_Unknown58(0.95f);
		GadgetClass::Set_Tooltip(PageEntry, "UI_LOG", "PAGE");
		Unknown64.Unknown_6870E0(Slider, 9, View, 1, 1);
		Unknown64.Unknown_6870E0(Editor, 7, View, 1, 1);
		Unknown64.Unknown_6870E0(PageEntry, 8, View, 1, 1);
		Initialize();
	}
}

// 0x5AB3F0
void LogEntryInterface::Activate()
{
	Page = OptionManagerClass::Instance->Get_Int("Current_Log_Page");
	Page = (Page >= 999) ? 999 : ((Page < 1) ? 1 : Page);
	PageEntry->Set_String(Format_String("%d", Page).c_str(), 0);
	Load_Page();
	ChatPanelUIBase::Activate();
}

// 0x5AB510
void LogEntryInterface::Update_Render()
{
	Editor->Update();
	PageEntry->Update();
	if (DateInserted && Editor->Unknown_6732A0()) {
		((RenderObjGadgetClass *)Buttons[4])->Unknown_66C360();
		Editor->Update_Lines(true);
		Editor->Unknown_672A60();
		DateInserted = false;
	}
	if (Page <= 1) {
		Buttons[2]->Enable(false);
	} else {
		Buttons[2]->Enable(true);
	}
	if (Page >= 999) {
		Buttons[3]->Enable(false);
	} else {
		Buttons[3]->Enable(true);
	}
	if (Unknown0C9 && !PageEntry->Active) {
		Save_Page();
		int page = atoi(PageEntry->Get_String());  // NAME 2 builder
		Page = (page >= 999) ? 999 : ((page < 1) ? 1 : page);
		PageEntry->Set_String(Format_String("%d", Page).c_str(), 0);
		Load_Page();
		Unknown0C9 = false;
	}
}

// 0x5AB720
bool LogEntryInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
		{
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Save_Page();
			Close();

			OptionIntClass *option = OptionManagerClass::Instance->Find_Int("Current_Log_Page");  // NAME 2 builder
			if (option) {
				option->Value = Page;
				OptionManagerClass::Instance->Save_Options();
			}
			return(true);
		}
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Previous_Page();
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Next_Page();
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Insert_Date_Stamp();
			return(true);
		case 5:
			PageEntry->Set_String("", 0);
			PageEntry->Activate(true);
			Unknown0C9 = true;
			return(true);
		case 7:
			if (PageEntry->Active) {
				PageEntry->Activate(false);
			}
			return(true);
		case 9:
			Editor->Unknown_672A60();
			break;
	}
	return(false);
}

// 0x5AB8B0
void LogEntryInterface::Next_Page()
{
	if (PageEntry->Active) {
		PageEntry->Activate(false);
		return;
	}
	if (Page < 999) {
		Save_Page();
		Page++;
		Load_Page();
		PageEntry->Set_String(Format_String("%d", Page).c_str(), 0);
	}
}

// 0x5AB9E0
void LogEntryInterface::Previous_Page()
{
	if (PageEntry->Active) {
		PageEntry->Activate(false);
		return;
	}
	if (Page > 1) {
		Save_Page();
		Page--;
		Load_Page();
		PageEntry->Set_String(Format_String("%d", Page).c_str(), 0);
	}
}


// 0x5ABB10
void LogEntryInterface::Insert_Date_Stamp() {
	bool active = PageEntry->Active;
	if (active) {
		PageEntry->Activate(false);
		return;
	}
	time_t now = time(NULL);
	char date[100];
	strftime(date, sizeof(date), "%B %d, %Y: ", localtime(&now));
	std::string text(date);
	Editor->Insert_Text(text);
	Editor->Unknown_6732A0();
	DateInserted = true;
}

// 0x5ABCC0
void LogEntryInterface::Load_Page()
{
	std::string text("<blank>");
	Editor->Set_First_Text(true);
	char name[0x40];
	_snprintf(name, sizeof(name), "player%d_log-%d.ini", OptionManagerClass::Instance->Get_Character_ID(), Page);
	INIClass ini(name);
	int count = ini.Get_Int("NUM_LINES", "LINES", 0);
	int i = 0;
	while (i < count) {
		char key[0x40];
		_snprintf(key, sizeof(key), "LINE-%04d", i);
		StringClass line;
		ini.Get_String(line, key, "TEXT", "");
		Editor->Set_First_Text(false);
		if (i == 0) {
			text = line;
		} else {
			text += line;
		}
		if (i != count - 1) {
			text += "\n";
		}
		i++;
	}
	Editor->Set_Text(Unescape_Text(text));
	Editor->Unknown_672A60();
}

// 0x5AC0D0
void LogEntryInterface::Save_Page()
{
	std::string blank("<blank>");
	std::string text = Editor->Get_Text();
	std::vector<std::string> lines;
	char buffer[0x1000];
	char line[0x1000];
	_snprintf(buffer, sizeof(buffer), "%s", text.c_str());
	int n = 0;
	for (char *p = buffer; ; p++) {
		if (*p == '\n' || *p == '\0') {
			line[n] = '\0';
			std::string s("");
			if (line && n > 0) {
				s = line;
			}
			lines.push_back(s);
			n = 0;
			if (*p == '\0') {
				break;
			}
		} else {
			line[n] = *p;
			n++;
		}
	}
	if (text == blank) {
		return;
	}
	char name[0x40];
	_snprintf(name, sizeof(name), "player%d_log-%d.ini", OptionManagerClass::Instance->Get_Character_ID(), Page);
	INIClass ini(name);
	int count = lines.size();
	ini.Put_Int("NUM_LINES", "LINES", count, 0);
	for (int i = 0; i < count; i++) {
		char key[0x40];
		_snprintf(key, sizeof(key), "LINE-%04d", i);
		ini.Put_String(key, "TEXT", Escape_Text(lines[i]).c_str());
	}
	ini.Save(name);
}

// 0x5AC580
std::string LogEntryInterface::Escape_Text(const std::string &text)
{
	std::string result(text);
	int pos;
	while ((pos = result.find(";", 0, strlen(";"))) >= 0) {
		result.replace(pos, 1, "/:,");
	}
	return(result);
}

// 0x5AC750
std::string LogEntryInterface::Unescape_Text(const std::string &text)
{
	std::string result(text);
	int pos;
	while ((pos = result.find("/:,", 0, strlen("/:,"))) >= 0) {
		result.replace(pos, strlen("/:,"), ";");
	}
	return(result);
}

/*
**	Reconstruction notes (TM1, 2026-11-09)
**
**	The object runs 0x5AAE40-0x5ACB7F: the constructor, the deleting destructor 0x5AAF30, the destructor, the slots
**	+0x54-+0x68 and the page helpers in address order, then std::string's replace(pos, n, s, n) 0x5AC930 (the
**	escapes' out-of-line instance) and the deleting destructor's two this-adjusting entries 0x5ACB60 / 0x5ACB70
**	(tables 0xAF2A68, 0xAF2A5C). ui_login.cpp's constructor follows at 0x5ACB80. Its data runs 0xB80F58-0xB810D7
**	('Missions' at 0xB80F44 is ui_line_display.cpp's), before ui_login.cpp's button names 0xB810DC.
*/
