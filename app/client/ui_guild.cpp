// Earth & Beyond client (reconstruction): app\client\ui_guild.cpp, the guild window (no __FILE__; client 0x8192C0-0x81E02F
// after time_mgr.cpp's end 0x8192A7, its data 0xBA7F10-0xBA81FF after time_mgr.cpp's __FILE__). So far the printf helper,
// the window, its list helpers and chat commands (TM1), 0x81C380 (B9-5; B38) and its helper 0x81D290. Notes at the end.
// PLACEMENT: provisional (D137): the file name from the tooltip section 'UI_GUILD' (the windows' UI_<file> pattern) and the model 'tsi35a'; a __FILE__ or an assert would place it
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <wchar.h>
#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel.h"
#include "ui_guild_list.h"	// UIGuildListClass: the guild list window (the window's +0xBC)
#include "sclient.h"
#include "gadget.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "client.h"
#include "..\input\input.h"
#include "..\packets\pkclientchat.h"
#include "..\packets\pkguildranknamesrequestclient.h"
#include "gd_robj.h"
#include "rendobj.h"
#include "..\audio\soundlib.h"
#include "..\shared\unknown_4fac20.h"	// String_Get_Token 0x4FB810 (0x81D290)
#include "..\shared\auth_product.h"
// One member of the list (0x20 bytes; the window's +0xCC and +0xDC hold them)
class UIGuildMemberClass	// NAME 3 agree qwen+sonnet: neutral, after ui_friends.h's FriendsInfoClass
{
public:
	UIGuildMemberClass() : Name(""), Location("") {}	// (inline: 0x81AEB0, 0x81C380)
	~UIGuildMemberClass() {}							// 0x81AD80 (inline, called out of line; deleting 0x81AD50)
	std::string Name;									// +0x00 (the rows' 'name%02d_TSI35a')  // NAME 2: its style's
	std::string Location;								// +0x10 ('LOCATION%02d_TSI35a'; '(offline)')  // NAME 3 agree qwen+sonnet: its style's
};

#include "ui_guild.h"	// UIGuildClass, the guild window (its declaration, moved out of this file for cpacket.cpp and sclient.cpp)




















































// The client at InterfaceClass +0x40, as ui_chat_panel.cpp declares it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};

// The buttons' tooltips (0xBA7F10)
static const char *ButtonTooltips[13] = { "EXIT", "RECRUIT", "REMOVE", "PROMOTE", "DEMOTE", "DISBAND", "TAG", "MESSAGE", "MAKE_PUBLIC", "MAKE_PRIVATE", "LEAVE", "CONTRIBUTION", "STATS" };	// NAME 3 agree qwen+sonnet; was Unknown_BA7F10: neutral (D10)

// 0x8192C0
std::string Format_String(const char *format, ...)	// NAME 3 agree qwen+sonnet; was Unknown_8192C0: neutral (D10): ui_log.cpp and the guild windows' printf into a std::string
{
	char buffer[256];
	va_list va;
	va_start(va, format);
	vsprintf(buffer, format, va);
	std::string result(buffer);
	return(result);
}

// One member deleted (inline)
static inline void Delete_Member(UIGuildMemberClass *member)	// NAME 3 agree qwen+sonnet [member 1 neutral]; was Unknown_Delete_Member: neutral
{
	delete member;
}

extern FontManagerClass *TheFontManager;				// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

// The buttons' models (0xBA7ED8)
static const char *ButtonModels[13] = { "EXIT", "Recruit", "Remove", "Promote", "Demote", "Disband", "Tag", "Message", "Public", "Private", "Leave", "Contributions", "ShowStats" };	// NAME 3 agree qwen+sonnet; was Unknown_BA7ED8: neutral (D10)

// 0x819420
UIGuildClass::UIGuildClass(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selection(-1),
	SelectedName(""),
	Unknown0C8(0),
	SortedMembers(),
	Unknown0DC(),
	RankRights(0),
	PromoteLimit(-1),
	RemoveLimit(-1),
	DemoteLimit(-1),
	RankNames()
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Unknown11C, 0, sizeof(Unknown11C));
	for (int i = 0; i < 7; i++) {
		NameFonts[i] = NULL;
		LocationFonts[i] = NULL;
	}
}

// 0x8196D0
UIGuildClass::~UIGuildClass()
{
	GuildListWindow = NULL;
	LongEntry = NULL;
	ShortEntry = NULL;
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x8199F0
void UIGuildClass::Unknown_54()
{
	if (Load_Interface_Mesh("tsi35a", "fa_tsi35a.ini")) {
		int i;
		for (i = 0; i < 13; i++) {
			Buttons[i] = Add_Button(i + 1, ButtonModels[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_GUILD", ButtonTooltips[i]);
		}
		for (i = 0; i < 7; i++) {
			char name[0x20];
			_snprintf(name, sizeof(name), "NAME%02d", i);
			Unknown11C[i] = Add_Button(i + 15, name, NULL);
			Unknown11C[i]->Unknown2C_0A = true;
			NameFonts[i] = Create_Peek(TheFontManager->Get_Style(Format_String("name%02d_TSI35a", i).c_str(), Interface_Mesh()));
			LocationFonts[i] = Create_Peek(TheFontManager->Get_Style(Format_String("LOCATION%02d_TSI35a", i).c_str(), Interface_Mesh()));
		}
		GuildListWindow = Create_Get(new UIGuildListClass(Client->As_Space_Client()));
		GuildListWindow->Unknown_54();
		LongEntry = Create_Get(new UIPTradeCreditsClass(Client->As_Space_Client(), 2, 0xFE));
		LongEntry->Unknown_54();
		LongEntry->ConvertText = false;
		ShortEntry = Create_Get(new UIPTradeCreditsClass(Client->As_Space_Client(), 1, 0x14));
		ShortEntry->Unknown_54();
		ShortEntry->ConvertText = true;
		Slider = Add_Slider(0x17, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// D272: the six dead Unknown0CC.size() reads after the list call are not the client's: with clear()'s layer they spend the inline budget so the vector's erase 0x81DA90 and the list's ??_G 0x81AD50 are called as in the client
// 0x819FB0
void UIGuildClass::Activate()
{
	if (!Is_Active()) {
		ChatPanelUIBase::Activate();
		std::vector<UIGuildMemberClass *>::iterator it;
		for (it = SortedMembers.begin(); it != SortedMembers.end(); it++) {
			Delete_Member(*it);
		}
		SortedMembers.clear();
		Unknown_81AE10(); SortedMembers.size(); SortedMembers.size(); SortedMembers.size(); SortedMembers.size(); SortedMembers.size(); SortedMembers.size();	// dead reads (D272)
		Selection = -1;
		Top = -1;
		Unknown_81AAD0(0);
		SelectedName = "";
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
		if (!Client->As_Space_Client()->Unknown_728300()) {
			LongEntry->Unknown_64A270("Create a new Guild");
			LongEntry->Activate();
			LongEntry->Unknown_64A2B0("");
			Unknown0C8 = 24;
			Update_Buttons(false);
			InterfaceMesh->Set_Hidden(true);
			return;
		}
		Request_Rank_Names();
		Request_Member_List();
		Update_Buttons(true);
	}
}

// 0x81A200
void UIGuildClass::Deactivate()
{
	if (Active) {
		Update_Buttons(false);
		Clear_Members();
		Unknown_81AE10();
		InterfaceClass::Deactivate();
	}
}

// 0x81A330
void UIGuildClass::Unknown_60()
{
	Unknown_81AB50();
	Unknown_81B350();
	Unknown_81CB90();
	if (Client->As_Space_Client()->Unknown_728300() && GuildListWindow && GuildListWindow->Active) {
		if (GuildListWindow->State == 1) {
			GuildListWindow->Deactivate();
		} else if (GuildListWindow->State == 2) {
			GuildListWindow->Deactivate();
		}
	}
	if (!InterfaceMesh->Is_Hidden() && !Client->As_Space_Client()->Unknown_728300()) {
		Deactivate();
		Closed = 1;
	}
}

// D130: the dead Unknown0CC.size() read after the row click is not the client's: it spends the inline budget so the inlined 0x81B3F0's name assign calls _Eos / _Tidy / _Grow out of line as in the client
// 0x81A420
bool UIGuildClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			Unknown0C8 = 2;
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			ShortEntry->Unknown_64A270("Recruit Member");
			ShortEntry->Activate();
			ShortEntry->Unknown_64A2B0("");
			Update_Buttons(false);
			return(true);
		case 8:
			Unknown0C8 = 8;
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			LongEntry->Unknown_64A270("Enter Guild Message");
			LongEntry->Activate();
			LongEntry->Unknown_64A2B0("");
			Update_Buttons(false);
			return(true);
		case 13:
			Unknown0C8 = 13;
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			LongEntry->Unknown_64A270("Enter Guild Name");
			LongEntry->Activate();
			LongEntry->Unknown_64A2B0("");
			Update_Buttons(false);
			return(true);
		case 7:
			Unknown0C8 = 7;
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			ShortEntry->Unknown_64A270("Set Member Tag");
			ShortEntry->Activate();
			ShortEntry->Unknown_64A2B0("");
			Update_Buttons(false);
			return(true);
		case 3:
		case 4:
		case 5:
		case 12:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_81B610(key);
			return(true);
		case 11:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), "/gc leave", 3, NULL));
			return(true);
		case 6:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), "/gc disband", 3, NULL));
			return(true);
		case 9:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), "/gc publicstats on", 3, NULL));
			return(true);
		case 10:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), "/gc publicstats off", 3, NULL));
			return(true);
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Select_Row(key - 15); SortedMembers.size();	// dead read (D130)
			return(true);
	}
	return(false);
}

// 0x81AA50
void UIGuildClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		if (GuildListWindow) {
			GuildListWindow->Unknown_7C(view, false);
		}
		if (LongEntry) {
			LongEntry->Unknown_7C(view, false);
		}
		if (ShortEntry) {
			ShortEntry->Unknown_7C(view, false);
		}
		InterfaceClass::Unknown_7C(view, arg);
	}
}

// 0x81AAD0
void UIGuildClass::Unknown_81AAD0(int count)
{
	Slider->Set_Range((float)count, 7.0f, true);
	Unknown_81AB50();
}

// 0x81AB50
void UIGuildClass::Unknown_81AB50()
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Refresh_Rows();
	}
	Slider->Unknown_66FD80(false);
}

// 0x81ABA0
void UIGuildClass::Refresh_Rows()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;	// NAME 3 agree qwen+sonnet
		if (index < SortedMembers.size()) {
			NameFonts[i]->Change_Text(SortedMembers[index]->Name.c_str(), 0);
			LocationFonts[i]->Change_Text(SortedMembers[index]->Location.c_str(), 0);
			Unknown11C[i]->Enable(true);
		} else {
			NameFonts[i]->Change_Text(" ", 0);
			LocationFonts[i]->Change_Text(" ", 0);
			Unknown11C[i]->Enable(false);
		}
	}
}

// 0x81AC90
void UIGuildClass::Clear_Members()
{
	std::vector<UIGuildMemberClass *>::iterator it;
	for (it = SortedMembers.begin(); it != SortedMembers.end(); it++) {
		Delete_Member(*it);
	}
	std::vector<UIGuildMemberClass *> &v = SortedMembers; v.erase(v.begin(), v.end());
}

// 0x81AE10
void UIGuildClass::Unknown_81AE10()
{
	std::list<UIGuildMemberClass *>::iterator it;
	for (it = Unknown0DC.begin(); it != Unknown0DC.end(); ++it) {
		delete *it;
	}
	Unknown0DC.clear();
}

// 0x81AEB0
void UIGuildClass::Unknown_81AEB0()
{
	Clear_Members();
	for (std::list<UIGuildMemberClass *>::iterator node = Unknown0DC.begin(); node != Unknown0DC.end(); node++) {
		UIGuildMemberClass *info = *node;
		std::vector<UIGuildMemberClass *>::iterator pos;
		for (pos = SortedMembers.begin(); pos != SortedMembers.end(); pos++) {
			UIGuildMemberClass *other = *pos;
			bool offline = strstr(info->Location.c_str(), "(offline)") != NULL;
			bool other_offline = strstr(other->Location.c_str(), "(offline)") != NULL;
			if (offline == false && other_offline == true) {
				break;
			}
			if (offline == true && other_offline == false) {
				continue;
			}
			if (wcscoll((const wchar_t *)info->Name.c_str(), (const wchar_t *)other->Name.c_str()) < 0) {
				break;
			}
		}
		UIGuildMemberClass *member = new UIGuildMemberClass();
		member->Name = info->Name;
		member->Location = info->Location;
		SortedMembers.insert(pos, member);
	}
	if (SelectedName.size() != 0) {
		int i = 0;
		for (;;) {
			if (i < (int)SortedMembers.size()) {
				if (SelectedName == SortedMembers[i]->Name) {
					Selection = i;
					break;
				}
				i++;
			} else {
				SelectedName.max_size();	// dead read (D272): the clear's terminator store [ecx+eax] as the client
				SelectedName = "";
				Selection = -1;
				break;
			}
		}
	} else {
		Selection = -1;
	}
	int last = SortedMembers.size() - 1;
	Top = (Top < last) ? Top : last;
	Unknown_81AAD0(SortedMembers.size());
	Buttons[3]->Enable(false);
	Buttons[4]->Enable(false);
	Buttons[2]->Enable(false);
	Buttons[6]->Enable(false);
	Buttons[11]->Enable(false);
}

// 0x81B350
void UIGuildClass::Unknown_81B350()
{
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Unknown11C[i]->Is_Over(x, y) || Top + i == Selection) {
			NameFonts[i]->Set_Has_Focus(true);
			LocationFonts[i]->Set_Has_Focus(true);
		} else {
			NameFonts[i]->Set_Has_Focus(false);
			LocationFonts[i]->Set_Has_Focus(false);
		}
	}
}

// 0x81B3F0
void UIGuildClass::Select_Row(int index)
{
	Selection = Top + index;
	if (Selection >= 0 && Selection < (int)SortedMembers.size()) {
		SelectedName = SortedMembers[Selection]->Name;
		Update_Buttons(true);
	}
}

// 0x81B610
void UIGuildClass::Unknown_81B610(int key)
{
	if (Selection >= 0 && Selection < (int)SortedMembers.size()) {
		std::string name = SortedMembers[Selection]->Name;
		switch (key) {
			case 3:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc remove %s", name.c_str()).c_str(), 3, NULL));
				break;
			case 4:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc promote %s", name.c_str()).c_str(), 3, NULL));
				break;
			case 5:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc demote %s", name.c_str()).c_str(), 3, NULL));
				break;
			case 12:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc contributions %s", name.c_str()).c_str(), 3, NULL));
				if (GuildListWindow->Is_Active()) {
					GuildListWindow->Deactivate();
				}
				break;
		}
	}
}

// 0x81BA60
void UIGuildClass::Update_Buttons(bool on)
{
	int i;
	for (i = 0; i < 13; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
			if (on) {
				GadgetClass::Set_Tooltip(Buttons[i], "UI_GUILD", ButtonTooltips[i]);
			} else {
				Buttons[i]->Set_Unknown14(NULL);
			}
		}
	}
	for (i = 0; i < 7; i++) {
		if (Unknown11C[i]) {
			Unknown11C[i]->Enable(on);
		}
	}
	if (on && Client->As_Space_Client()->Unknown_728300()) {
		Buttons[12]->Enable(RankRights & 1);
		Buttons[10]->Enable((RankRights >> 2) & 1);
		Buttons[1]->Enable((RankRights >> 3) & 1);
		Buttons[2]->Enable((RankRights >> 4) & 1);
		Buttons[7]->Enable((RankRights >> 5) & 1);
		Buttons[5]->Enable((RankRights >> 8) & 1);
		Buttons[8]->Enable((RankRights >> 10) & 1);
		Buttons[9]->Enable((RankRights >> 11) & 1);
	}
	if (Selection < 0) {
		Buttons[2]->Enable(false);
		Buttons[3]->Enable(false);
		Buttons[4]->Enable(false);
		Buttons[6]->Enable(false);
		Buttons[11]->Enable(false);
		Refresh_Rows();
		return;
	}
	int rank = Get_Rank_Number(SortedMembers[Selection]->Location);
	int own = Client->As_Space_Client()->Unknown_728370();
	Buttons[3]->Enable(rank < PromoteLimit && rank < own);
	Buttons[2]->Enable(rank <= RemoveLimit && rank <= own);
	Buttons[4]->Enable(rank > DemoteLimit && rank < own);
	Buttons[6]->Enable((RankRights >> 9) & 1);
	Buttons[11]->Enable((RankRights >> 1) & 1);
	Refresh_Rows();
}

// 0x81BF40
void UIGuildClass::Request_Member_List()
{
	((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), "/gc list all", 3, NULL));
}

// 0x81BFD0
void UIGuildClass::Request_Rank_Names()
{
	((ClientClass *)Client)->Send_Packet(&GuildRankNamesRequestClientPacket(((ClientClass *)Client)->Get_Avatar_ID()));
}

// 0x81C060
void UIGuildClass::Add_List_Lines(std::vector<std::string> lines)
{
	if (GuildListWindow->Is_Active()) {
		GuildListWindow->Add_Lines(lines);
	}
}

// 0x81C1F0
void UIGuildClass::Set_List_Lines(std::vector<std::string> lines)
{
	if (!GuildListWindow->Is_Active()) {
		GuildListWindow->Activate();
	}
	GuildListWindow->Set_Lines(lines);
}

// 0x81AE10's ++it and plain delete (no helper layer) leave the inlined copy here the nested budget for the member's
// deleting destructor (0x81AD80 + operator delete) with the list's clear() a call, as the client's
// 0x81C380 (sclient.cpp 0x74DFF0, guild message type 3): the members rebuilt from the lines (0x81D290 parses each
// into its name and location), then sorted (0x81AEB0), the buttons (0x81BA60) and the rows (0x81ABA0)
void UIGuildClass::Unknown_81C380(std::vector<std::string> lines)
{
	Unknown_81AE10();
	for (std::vector<std::string>::iterator it = lines.begin(); it != lines.end(); it++) {
		UIGuildMemberClass *member = new UIGuildMemberClass;
		Parse_Member_Line(*it, member->Name, member->Location);
		Unknown0DC.push_back(member);
	}
	Unknown_81AEB0();
	Update_Buttons(true);
	Refresh_Rows();
}

// 0x81C5E0
void UIGuildClass::Set_Rank_Rights(int rights, int unknown1, int unknown2, int unknown3)
{
	RankRights = rights;
	PromoteLimit = unknown1;
	RemoveLimit = unknown2;
	DemoteLimit = unknown3;
	Update_Buttons(true);
}

// 0x81C630 (sclient.cpp 0x751850: GUILD_RANK_NAMES_SECTOR 211's rank names; vector::operator= inline)
void UIGuildClass::Set_Rank_Names(std::vector<GuildRankNameStruct> &ranks)
{
	RankNames = ranks;
	Update_Buttons(true);
}

// 0x81C930
int UIGuildClass::Get_Rank_Number(std::string rank)
{
	if (RankNames.size() == 0) {
		return(0);
	}
	std::string name = rank.substr(1, rank.find_first_of("\"", 1) - 1);
	for (int i = 0; i < (int)RankNames.size(); i++) {
		if (name == RankNames[i].Name) {
			return(RankNames[i].Rank);
		}
	}
	return(-1);
}

// 0x81CB90
void UIGuildClass::Unknown_81CB90()
{
	RefCountPtr<UIPTradeCreditsClass> entry;
	if (ShortEntry && ShortEntry->Active) {
		entry = ShortEntry;
	} else if (LongEntry && LongEntry->Active) {
		entry = LongEntry;
	}
	int state;
	if (entry && (state = entry->Unknown_64A220()) != 0) {
		if (state == 2) {
			switch (Unknown0C8) {
				case 2:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc recruit %s", entry->Unknown_64A240()).c_str(), 3, NULL));
					break;
				case 13:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc stats %s", entry->Unknown_64A240()).c_str(), 3, NULL));
					if (GuildListWindow->Is_Active()) {
						GuildListWindow->Deactivate();
					}
					break;
				case 8:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc message %s", entry->Unknown_64A240()).c_str(), 3, NULL));
					break;
				case 7:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc tag %s \"%s\"", SortedMembers[Selection]->Name.c_str(), entry->Unknown_64A240()).c_str(), 3, NULL));
					break;
				case 24:
				((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc create %s", entry->Unknown_64A240()).c_str(), 3, NULL));
					break;
			}
		}
		entry->Deactivate();
		if (Unknown0C8 == 24) {
			Deactivate();
			Closed = 1;
		} else {
			Update_Buttons(true);
		}
	}
}

// 0x81D130
void UIGuildClass::Request_All_Contributions()
{
	for (int i = 0; i < (int)SortedMembers.size(); i++) {
		((ClientClass *)Client)->Send_Packet(&ClientChatPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (char *)Format_String("/gc contributions %s", SortedMembers[i]->Name.c_str()).c_str(), 3, NULL));
	}
}

// 0x81D290 (0x81C380): a member line's first token (a word or a "quoted string") is the name, the rest the location
void UIGuildClass::Parse_Member_Line(std::string line, std::string &name, std::string &location)
{
	const char *next = line.begin();
	if (!String_Get_Token(next, line.end(), &name, &next)) {
		return;
	}
	location.assign(next, line.end());
}

// 0x81D500 (no caller): the guild list window's slot +0x5C while it is active in state 1 or 2, as slot +0x60's
void UIGuildClass::Unknown_81D500()
{
	if (Client->As_Space_Client()->Unknown_728300() && GuildListWindow && GuildListWindow->Active) {
		if (GuildListWindow->State == 1) {
			GuildListWindow->Deactivate();
		} else if (GuildListWindow->State == 2) {
			GuildListWindow->Deactivate();
		}
	}
}

/*
**	Reconstruction notes (TM1, 2026-11-09)
**
**	The object runs 0x8192C0-0x81C5FF: 0x8192C0 (a printf into a std::string, called from ui_log.cpp and the guild list
**	window 0x81CB90 too: it may be a header's inline vararg function emitted here), the constructor 0x819420, the deleting
**	destructor 0x8196A0, the destructor 0x8196D0, the slots +0x54 0x8199F0, +0x58 0x819FB0, +0x5C 0x81A200, +0x60 0x81A330,
**	+0x68 0x81A420, +0x7C 0x81AA50, the list helpers to 0x81C5E0, with the member's destructor 0x81AD80 (deleting 0x81AD50),
**	the rank packet's destructor 0x81C040, the list window's forwards 0x81C060 / 0x81C1F0 (GL1), the rank lookup 0x81C930, the
**	entries' answers 0x81CB90 (slot +0x60's) and 0x81D130 (no caller), then the templates to the deleting destructor's
**	adjustor entry 0x81E010 (table 0xB08198). The guild list window ('UI_GUILD_LIST', 'tsi36a') follows.
*/
