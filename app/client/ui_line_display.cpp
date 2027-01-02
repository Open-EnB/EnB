// Earth & Beyond client (reconstruction): app\Client\ui_line_display.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "ui_line_display.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\wwstring.h"
#include "..\..\wwlib\random.h"
#include "..\..\wwmath\vector3.h"
#include "..\shared\auth_product.h"
#include "..\main\unknown_4441e0.h"
#include "sbaseview.h"	// StarbaseViewClass: SpaceClientClass::StarbaseView's type (0x5A7A80: the view test)
#include "fontdatabase.h"	// FontStringFilesClass at 0xBE67BC: the constructor / destructor load and unload fc_line_display.ini

#include "fontmanager.h"	// FontSys, the text objects
#include "shared/auxdata/auxdata.h"	// Find: 0x5A8350's 'Missions' (its copy 0x5AA9D0 sits in this object)
#include "shared/auxdata/aux_mission.h"			// the mission classes before the skill's: 0x5AA540 numbers T<bool> first, 0x5AADA0 I<MissionStage>
#include "shared/auxdata/aux_player.h"				// PlayerAuxDataClass, DeltaMissionClass, DeltaMissionStageClass (0x5A8350)
#include "..\audio\soundlib.h"		// SoundLibraryClass::Play_2D_Sound (0x5A8350's mission sounds)
#include "ui_missn.h"				// Unknown_Strip_Tags (0x5C69D0)
#include "control_keys_manager.h"	// ControlKeysManager: slots +0x70 / +0x74 call Add_Keys_To_List 0x71A960 / Remove_Keys_From_List 0x71AB40
#include "ui_chat_panel.h"			// SpaceClientClass::ChatPanel (+0x127C), ChatPanelInterface::ChatInt (+0x138)
#include "ui_chat_window.h"			// ChatWindowInterface::Viewport (+0xBC; its Rect.Bottom +0xC8 moves the Simple and MessageLine texts)




// (the stand-ins LineDisplayUnknown138Class, LineDisplayUnknown127CClass and LineDisplaySClientClass went, 2026-12-02: the file reads
// SpaceClientClass's members by name; blank lines keep the asserts' __LINE__ values)



































#include "..\shared\split_string_font.h"	// SplitStringFontClass: the text wrapper Add_Line splits a text with (0x2C bytes, constructor 0x4FA8F0)













// What slot +0x60 builds around the text's +0x34 call (local_interface_sort.cpp's 0x6E1090 / 0x6E18B0)
#include "local_interface_sort.h"	// InterfaceSortClass (0x6E0E80-0x6E18B0) and the windows' scope 0x541980









#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)
// 0xBFAE3C / 0xBFAE40 are WW3D::SyncTime / PreviousSyncTime (WW3D::Sync 0x918200 writes them): read inline through WW3D::Get_Frame_Time


// 0x5A4B50
LineDisplayInfo::LineDisplayInfo(int index, INIClass &ini) : Type(""), Text(""), TotalChance(0)  // NAME 5 thunk confirmed [index 2, ini 2]
{
	for (int i = 0; i < 5; i++) {
		FontType[i] = "";
		Chance[i] = 0;
	}
	char section[64];
	_snprintf(section, sizeof(section), "Ephemeral-%02d", index);
	if (ini.Find_Section(section)) {
		StringClass value;
		ini.Get_String(value, section, "Type", " ");
		Type = value;
		ini.Get_String(value, section, "Text", " ");
		Text = value;
		int font = 0;
		while (true) {
			char entry[64];
			_snprintf(entry, sizeof(entry), "FontType%02d", font);
			if (!ini.Find_Entry(section, entry)) {
				break;
			}
			{
				StringClass type;
				ini.Get_String(type, section, entry, " ");
				FontType[font] = type;
				_snprintf(entry, sizeof(entry), "FontChance%02d", font);
				float chance = ini.Get_Float(section, entry, 0);
				TotalChance = TotalChance + chance;
				Chance[font] = TotalChance;
			}
			font++;
		}
	}
}

std::string LineDisplayInfo::Pick_Font()
{
	int roll = GlobalRandom(0, TotalChance);  // NAME 2 builder
	for (int i = 0; i < 5; i++) {
		if (Chance[i] > roll && FontType[i] != "") {
			return FontType[i];
		}
	}
	return std::string("");
}

LineDisplayFont::LineDisplayFont(const char *name) : Name(name)  // NAME 2 builder [name 2]
{
	Text = Create_NEW(new LineDisplayTextClass(Name.c_str(), 0, 0));
}


void LineDisplayFont::Show(int on)  // NAME 2 builder [on 2]
{
	Text->Set_Sort_Level(on);
}









LineDisplayInterface::LineDisplayInterface(SpaceClientClass *client) :	// NAME 2 builder [client 2 builder]: the class's constructor
	InterfaceMemberClass(0, 0),
	Current(0),
	HistoryIndex(-1),
	HistoryMode(false),
	UnknownAD(true),
	MissionsInitialized(false),
	Style(""),
	IsPersistent(true)
{
	Unknown_BE67BC->Load("fc_line_display.ini");
	Client = client;
	G_ASSERT(Client);
}


// The hash_map iterators declared before their loops (registers as the client, as 0x677410); two padding lines below Unknown_5C removed for the later reports' lines
LineDisplayInterface::~LineDisplayInterface()
{
	Unknown_BE67BC->Unload("fc_line_display.ini");
	Clear();
	for (std::vector<LineDisplayInterface::LineStruct *>::iterator line = Queue.begin(); line != Queue.end(); ++line) {  // NAME 2 builder
		delete *line;
	}
	Queue.clear();
	for (line = History.begin(); line != History.end(); ++line) {
		delete *line;
	}
	History.clear();
	std::hash_map<std::string, LineDisplayInfo *>::iterator e;  // NAME 2 builder
	for (e = EphemeralMap.begin(); e != EphemeralMap.end(); ++e) {
		delete (*e).second;
	}
	EphemeralMap.clear();
	std::hash_map<std::string, LineDisplayFont *>::iterator s;  // NAME 2 builder [s 2]
	for (s = Strings.begin(); s != Strings.end(); ++s) {
		delete (*s).second;
	}
	Strings.clear();
}


void LineDisplayInterface::One_Time()
{
	char section[64];
	INIClass ini("ephemeral.ini");
	EphemeralMap.clear();
	int index = 0;
	while (true) {
		_snprintf(section, sizeof(section), "Ephemeral-%02d", index);
		if (!ini.Find_Section(section)) {
			break;
		}
		LineDisplayInfo *ephemeral = new LineDisplayInfo(index, ini);  // NAME 2 builder
		EphemeralMap[ephemeral->Get_Type()] = ephemeral;
		index++;
	}
	Strings.clear();
	INIClass strings("fc_line_display.ini");
	int id = 1;
	while (true) {
		{
			_snprintf(section, sizeof(section), "STR-%d", id);
			if (!strings.Find_Section(section)) {
				break;
			}
			StringClass name;
			strings.Get_String(name, section, "StringID", " ");
			LineDisplayFont *string = new LineDisplayFont(name);  // NAME 2 builder [string 2]
			string->Show(true);
			Strings[string->Get_Name()] = string;
		}
		id++;
	}
}


void LineDisplayInterface::Activate()
{
	MissionsInitialized = false;
	InterfaceMemberClass::Activate();
}


void LineDisplayInterface::Deactivate()
{
	Clear();
	InterfaceMemberClass::Deactivate();
}
































void LineDisplayInterface::Install_Control_Keys(ControlKeysManager *manager)  // NAME 3 agree qwen+sonnet [manager 2]
{
	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List(&KeyList, std::string("Prev Ephemeral History"), (void *)1, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Next Ephemeral History"), (void *)2, 0);
}

void LineDisplayInterface::Remove_Control_Keys(ControlKeysManager *manager)
{
	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List(&KeyList, std::string("Prev Ephemeral History"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Next Ephemeral History"), 0);
}






















// 0x5A69B0: the chat test reads the client through Get_Client() (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; with it insert(P, x) 0x5A8DD0 stays out of line, as the client's)
void LineDisplayInterface::Update_Render()
{
	Update_Mission_Messages();
	if (!Scene) {
		return;
	}
	if (Current) {
		unsigned int elapsed = WW3D::Get_Frame_Time();
		if (Current->DisplayTimeMS) {
			if (Current->DisplayTimeMS <= elapsed) {
				Current->DisplayTimeMS = 0;
				if (HistoryMode) {
					HistoryIndex = -1;
					Clear();
				} else {
					if (Queue.size() && Current == Queue[0]) {
						while (History.size() >= 30) {
							delete History[0];
							History.erase(History.begin());
						}
						History.push_back(Current);
						Queue.erase(Queue.begin());
					}
					Clear();
				}
			} else {
				if (!HistoryMode && Queue.size() && Current != Queue[0]) {
					Clear();
				} else {
					Current->DisplayTimeMS -= elapsed;
					G_ASSERT(Current->DisplayTimeMS > 0);
				}
			}
			if (Current) {
				return;
			}
		} else {
			LineDisplayTextClass *text = Find_Text(Style.c_str()).Peek();
			if (!text) {
				return;
			}
			if (!((text->Get_Effect_Phase() == 2 && text->Is_Complete()) || text->Get_Effect_Phase() == 3 || text->Has_No_Phase_Effects())) {
				return;
			}
			if (Queue.size() && Current == Queue[0]) {
				History.push_back(Current);
				Queue.erase(Queue.begin());
			}
			Clear();
		}
	}







	FAIL_IF(Current) {
		Current = 0;
	}
	if (Queue.size()) {
		Current = Queue[0];
	}
	if (!Current || Current->DisplayTimeMS) {
		if (HistoryIndex >= 0) {
			Current = History[HistoryIndex];
			Current->DisplayTimeMS = 5000;
			HistoryMode = true;
		}
		if (!Current) {
			return;
		}
	}
	Style = Current->Font;
	LineDisplayTextClass *text = Find_Text(Style.c_str()).Peek();
	if (!text) {
		return;
	}
	if (Current->DisplayTimeMS) {
		IsPersistent = false;
	} else {
		IsPersistent = true;
	}
	text->Set_Has_Focus(HistoryMode);
	if (HistoryMode) {
		text->Set_Text(2, "(%d) %s", History.size() - HistoryIndex, Current->Text.c_str());
	} else {
		text->Change_Text(Current->Text.c_str(), 1);
	}
	if (Style == "Simple" || Style == "MessageLine") {
		SpaceClientClass *sclient;	// NAME 2 builder: the client as its SpaceClientClass
		ChatPanelInterface *panel; ChatWindowInterface *object;	// NAME 2 builder [panel 2 builder, object 1 neutral]: the client's chat panel and its chat window (what the texts are moved by)
		if (Client && (sclient = Get_Client()->As_Space_Client()) != 0 && (panel = sclient->ChatPanel.Peek()) != 0 && (object = panel->ChatInt.Peek()) != 0) {
			Vector3 offset(0.0f, object->Viewport.Rect.Bottom, 0.0f);	// NAME 2 builder: what Set_Position takes
			text->Set_Position(offset);
		}
	}
	LocalInterfaceSort sort(Find_Static_Sort_List(), 1);	// NAME 2 builder
	text->Add(Scene);
}


bool LineDisplayInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			if (HistoryIndex == -1) {
				if (!IsPersistent && Style != "") {
					Clear();
				}
				HistoryIndex = History.size() - 1;
			} else if (HistoryIndex > 0) {
				Skip();
				HistoryIndex--;
			} else {
				Skip();
				HistoryIndex = -1;
			}
			break;
		case 2:
			if (HistoryIndex == -1) {
				if (Current && Current->DisplayTimeMS) {
					Current->DisplayTimeMS = 1;
				}
			} else {
				HistoryIndex++;
				if (HistoryIndex >= (int)History.size()) {
					HistoryIndex = -1;
				}
				Skip();
			}
			break;
	}
	return(true);
}


std::string LineDisplayInterface::Format_Line(const char *text, int count, int index)
{
	std::string line("");
	if (count == 1) {
		line = text;
	} else if (index == 0) {
		line = text;
		line += "...";
	} else if (index == count - 1) {
		line = "...";
		line += text;
	} else {
		line = "...";
		line += text;
		line += "...";
	}
	return line;
}


void LineDisplayInterface::Add_Line(const char *text, int display_time, const char *font, int priority)
{
	if (!text || !font) {
		return;
	}
	RefCountPtr<LineDisplayTextClass> font_text = Find_Text(font);
	if (font_text) {
		SplitStringFontClass *wrap = new SplitStringFontClass(font_text->Font);	// NAME 2 builder
		wrap->Split_String(text, 575.0f, 0);
		int count = wrap->Count();
		if (!count) {
			return;
		}
		std::vector<LineDisplayInterface::LineStruct *>::iterator pos = Queue.begin();  // NAME 2 builder
		while (pos != Queue.end() && (*pos)->Priority <= priority) {
			pos++;
		}
		for (int index = count - 1; index >= 0; index--) {
			const char *line_text = wrap->Get(index);
			if (line_text) {
				LineDisplayInterface::LineStruct *line = new LineDisplayInterface::LineStruct;  // NAME 2 builder
				line->Font = font;
				line->Text = Format_Line(line_text, count, index);
				line->DisplayTimeMS = display_time;
				line->Priority = priority;
				pos = Queue.insert(pos, line);
			}
		}
		delete wrap;
	}
}


void LineDisplayInterface::Add_Line_7(const char *text, int display_time, const char *font)
{
	Add_Line(text, display_time, font, 7);
}


void LineDisplayInterface::Add_Line_3(const char *text, int display_time, const char *font)
{
	Add_Line(text, display_time, font, 3);
}


// 0x5A7A80: Find_Ephemeral inlined (its copy 0x5A8B60 has no caller); its const_iterator conversions 0x5A9010 stay out of line
void LineDisplayInterface::Show_Ephemeral(const char *type)
{
	if (type) {
		LineDisplayInfo *e = Find_Ephemeral(type);  // NAME 2 builder
		if (e) {
			Add_Line(e->Get_Text().c_str(), 0, e->Pick_Font().c_str(), 2);
		}
	}
}


void LineDisplayInterface::Flush_Lines()
{
	for (std::vector<LineDisplayInterface::LineStruct *>::iterator line = Queue.begin(); line != Queue.end(); ++line) {  // NAME 2 builder
		History.push_back(*line);
	}
	Queue.clear();
	Clear();
}


















































// The iterator declared before the loop (registers as the client); the called string in a named local (the client loads it before the argument)
void LineDisplayInterface::Change_View(UIViewClass *view, bool arg)
{
	Clear();
	SpaceClientClass *sclient = Client ? Client->As_Space_Client() : 0;	// NAME 2 builder: the client as its SpaceClientClass
	FAIL_IF(!sclient) {
		view = 0;
	}
	Vector3 offset(0.0f, 0.0f, 0.0f);
	if (view) {
		if (view == (UIViewClass *)sclient->MainView) {
			offset.Set(0.0f, -161.0f, 0.0f);
			UnknownAD = false;
		} else if (view == sclient->StarbaseView) {
			offset.Set(0.0f, -161.0f, 0.0f);
			UnknownAD = true;
		} else {
			view = 0;
		}
	}
	std::hash_map<std::string, LineDisplayFont *>::iterator s;  // NAME 2 builder [s 2]
	for (s = Strings.begin(); s != Strings.end(); ++s) {
		LineDisplayFont *string = (*s).second;  // NAME 2 builder [string 2]
		string->Get_Text()->Set_Position(offset);
	}
	InterfaceMemberClass::Change_View(view, arg);
}


// The hash_map iterator declared before the loop and assigned from begin() keeps it in registers as the client (0x5A7E80, 0x5A8100, 0x677410, 0x6ACD10)
void LineDisplayInterface::Clear()
{
	Style = "";
	IsPersistent = false;
	std::hash_map<std::string, LineDisplayFont *>::iterator s;  // NAME 2 builder [s 2]
	for (s = Strings.begin(); s != Strings.end(); ++s) {
		LineDisplayFont *string = (*s).second;  // NAME 2 builder [string 2]
		if (string->Get_Text()->Peek_Scene()) {
			string->Get_Text()->Remove();
		}
	}
	Current = 0;
	HistoryMode = false;
}


void LineDisplayInterface::Skip()
{
	if (HistoryMode && Current) {
		Current->DisplayTimeMS = 0;
		Clear();
	}
}








// auxdata.h's set-field find (a field that is set, else NULL; the client's test eax / cmp 1 pair): the layer leaves the find 0x5AA9D0 out of line as the client calls it


// 0x5A8350: the mission messages (the stage, completed, expired and failed lines and their sounds); the client's Add_Line_3 / Add_Line_7 wrappers and the stage item in a local
void LineDisplayInterface::Update_Mission_Messages()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	FAIL_IF(!sclient) return;

	PlayerAuxDataClass *ad_player = sclient->AuxData;  // NAME 2 builder
	FAIL_IF(!ad_player) return;


	const DeltaItemVector<DeltaMission> *missions = Find_Valid<DeltaItemVector<DeltaMission> >((AuxDataClass *)ad_player, "Missions");	// NAME 2 builder
	if (missions && missions->Is_Changed()) {
		if (MissionsInitialized) {
			for (int i = 0; i < 12; i++) {
				DeltaMission *delta_item = (DeltaMission *)missions->Items[i];	// NAME 2 builder


				FAIL_IF(!delta_item) continue;

				const char *mission_name = delta_item->Name.Get();
				if (mission_name && *mission_name) {
					std::string text;
					char buffer[32];
					int stage = delta_item->Stage.Value;
					int stage_idx = stage - 1;
					const char *sound = 0;
					if (delta_item->Stage.Is_Changed()) {
						if (stage > 1) {
							sprintf(buffer, "%d", stage_idx);
							text = "Completed Stage ";
							text += buffer;
							text += " of ";
							text += mission_name;
							text += ".";
							Unknown_Strip_Tags(text);
							Add_Line_3(text.c_str(), 5000, "MessageLine");
						} else {
							sound = "Mission_New";
							if (delta_item->HasGivenNewMissionMessage.Value) {
								sound = "Mission_Updated";
							}
						}
					}
					if (delta_item->IsComplete.Is_Changed() && delta_item->IsComplete.Value) {
						text = mission_name;
						text += " Completed!";
						Add_Line_3(text.c_str(), 5000, "MessageLine");
						if (!sound) {
							sound = "Mission_Accomplished";
						}
					} else if (delta_item->IsExpired.Is_Changed() && delta_item->IsExpired.Value) {
						text = mission_name;
						text += " Time Expired!";
						Add_Line_3(text.c_str(), 5000, "MessageLine");
						if (!sound) {
							sound = "Mission_Failed";
						}
					} else if (delta_item->IsFailed.Is_Changed() && delta_item->IsFailed.Value) {
						text = mission_name;
						text += " Failed!";
						Add_Line_3(text.c_str(), 5000, "MessageLine");
						if (!sound) {
							sound = "Mission_Failed";
						}
					} else if (delta_item->Stage.Is_Changed()) {
						if (delta_item->StageCount.Value) {
							sprintf(buffer, "(%d/%d) ", stage, delta_item->StageCount.Value);
						} else {
							sprintf(buffer, "(%d) ", stage);
						}
						text = buffer;










						G_ASSERT(stage_idx >= 0);
						if (stage_idx >= 0) {
							DeltaMissionStage *stage_item = (DeltaMissionStage *)delta_item->Stages.Items[stage_idx]; text += stage_item->Text.Get();	// NAME 2 builder
						}
						Unknown_Strip_Tags(text);
						Add_Line_7(text.c_str(), 5000, "MessageLine");
						if (!sound) {
							sound = "Mission_Updated";
						}
					}
					if (sound) {
						SoundLibrary::Play_2D_Sound(sound, 2);
					}
				}
			}
		}
		MissionsInitialized = true;
	}
}



LineDisplayInfo *LineDisplayInterface::Find_Ephemeral(const char *type)  // NAME 2 builder [type 2]
{
	std::hash_map<std::string, LineDisplayInfo *>::const_iterator i = EphemeralMap.find(std::string(type));  // NAME 2 builder
	if (i == EphemeralMap.end()) {
		return NULL;
	}
	return (*i).second;
}



RefCountPtr<LineDisplayTextClass> LineDisplayInterface::Find_Text(const char *name)
{
	std::hash_map<std::string, LineDisplayFont *>::const_iterator i = Strings.find(std::string(name));  // NAME 2 builder [i 1]
	if (i == Strings.end()) {
		return 0;
	}
	return (*i).second->Get_Text();
}

/*
**	Reconstruction notes (builder H10, 2026-10-27)
**
**	The client's object: 0x5A4B50-0x5AAE30 (the __FILE__ window 0x5A5410-0x5A8350, its template
**	instances after it, the destructor's adjustor thunks 0x5AAE20 / 0x5AAE30 last). Order of the file:
**	the ephemeral entry (0x5A4B50 constructor, 0x5A5080 Pick_Font), the STR-n entry (0x5A52A0, 0x5A53E0),
**	the screen's constructor 0x5A5410 (G_ASSERT(Client) on the client's line 172), destructor 0x5A58A0,
**	slots +0x54 0x5A5DA0 (the ini loaders), +0x58, +0x5C, +0x70 / +0x74 (the history keys, FAIL_IF on
**	lines 283 / 290), +0x68 0x5A70B0 (the keys: 1 previous, 2 next), the two Add_Line wrappers, Show_Ephemeral,
**	Flush_Lines, slot +0x7C 0x5A7E80 (FAIL_IF(!sclient) on line 595), Clear, Skip, Find_Ephemeral, Find_Text.
**
**	Slot +0x60 0x5A69B0 (shows the next line, asserts on lines 347 / 375), Format_Line 0x5A72B0 and Add_Line
**	0x5A7690 (splits a text through the 0x4FA8F0 wrapper, '...' where it was split) follow slot +0x74.
**	0x5A8350 (builder O6, 2026-11-14), the mission messages (FAIL_IFs on lines 658 / 661 / 671, G_ASSERT on 735), slot +0x60's
**	first call: once UnknownB8 is set (the first pass only sets it), each changed mission of Player.Missions gives
**	"Completed Stage N of <name>.", "<name> Completed!", " Time Expired!", " Failed!" or "(stage/count) <stage text>" and
**	a sound (Mission_New / _Updated / _Accomplished / _Failed). Forms that mattered: the find through a set-field
**	layer (out of line as 0x5AA9D0), the Add_Line_3 / _7 wrappers, the stage item in a named local (registers); the
**	three dead size() reads after the expired / failed appends were removed (N36, 2026-12-06: budgetdev measured them
**	free, D302); Unknown_Strip_Tags is ui_missn.cpp's 0x5C69D0.
**
**	Layout (the constructor's stores, in initialiser-list order before the vtables): +0x84 Current, +0x88
**	and +0x98 two std::vector<LineDisplayInterface::LineStruct *>, +0xA8 -1, +0xAC false, +0xAD true, +0xB8 false
**	(+0xB0 / +0xB4 are not set), +0xBC and +0xD4 the two hash_maps (their constructors inlined: next_prime(100),
**	reserve, insert), +0xEC a std::string from "" and +0xFC true; 0x100 bytes. The base's three tables
**	(+0x00, +0x04, +0x38 RefCountClass) give the derived destructor two adjustor thunks.
**
**	Forms that mattered: while (true) loops with the counter stepped after an inner block (the ini loops
**	rotate under for (;;)); History.push_back in Flush_Lines (insert(end()) reads end() through another
**	register); `Chance[i] > roll` (operand order); the 0x4E8-byte size of the text object (its new).
*/
