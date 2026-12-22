// Earth & Beyond client (reconstruction): app\client\ui_guild.h, the guild window (ui_guild.cpp's; both names
// provisional, NAME 1). Moved out of ui_guild.cpp (CP2, 2026-11-10) for its callers: the chat panel's +0xE0
// (cpacket.cpp's CLIENT_CHAT_EVENT 165, sclient.cpp's 0x750210 callers call 0x81BF40).
// PLACEMENT: provisional (D137): the header beside ui_guild.cpp
#ifndef UI_GUILD_H  // NAME 1 [ui_guild.h]: provisional header name for ui_guild.cpp
#define UI_GUILD_H

#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel_base.h"	// ChatPanelUIBase (not ui_chat_panel.h: sclient.cpp declares its own view of the chat panel)
#include "..\packets\guild_rank_name.h"	// RankNamesStruct (the window's +0x180)

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's
class GuildMemberInfo;	// ui_guild.cpp's: one member of the list
class GuildListInterface;		// ui_guild_list.h's: the guild list window (+0xBC)
class StringEntryInterface;	// the text entry (ui_ptrade.cpp's credits entry)

// The guild window (0x190 bytes; constructor 0x819420 over ui_chat_panel_base.cpp's 0x56D280, destructor 0x8196D0,
// tables 0xB081A4 / 0xB08198 / 0xB0818C), ui_friends.cpp's twin; declared as far as the rebuilt functions use it
class GuildInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIGuildClass: 9 of 21 slots land, chance 1.3e-18 (FS 2026-12-04)
{
public:
	GuildInterface(SpaceClientClass *client);						// 0x819420  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~GuildInterface();							// 0x8196D0 (deleting 0x8196A0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x8199F0 ('tsi35a', 'fa_tsi35a.ini': the buttons, the rows, the list window and the two entries, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x819FB0 (activated: the lists emptied; the rank names and the list requested, or 'Create a new Guild')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x81A200 (deactivated: the buttons off, the lists emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x81A330 (every frame: the slider, the rows, the entries; closed when out of a guild)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x81A420 (the buttons 1-13, the rows 15-21)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x81AA50 (the three entries moved too)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x81AAD0 (the slider over count rows, 7 shown)	// NAME 5 thunk confirmed [count 2]; was Unknown_81AAD0: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x81AB50 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Unknown_81AB50: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	private: void Update_Slots(); public:								// 0x81ABA0 (the rows from Top)	// NAME 5 thunk confirmed; was Refresh_Rows (Unknown_81ABA0): Update_Slots family, 4/4 Refresh_Rows 8.3e-7 over 10,594 candidates, 5/5 with CommandsInterface 1.1e-4 over 766k (MH 2026-12-04); private
	private: void Clear_Members(); public:								// 0x81AC90 (the members deleted, the vector emptied)	// NAME 5 thunk probable agree qwen+sonnet; was Unknown_81AC90: one access edit on the class, chance per slot in sigpass (probable)
	void Unknown_81AE10();								// 0x81AE10 (the list's members deleted, the list emptied)  // NAME 1 neutral
	private: void Update_Players(); public:								// 0x81AEB0 (the vector rebuilt from the list, '(offline)' last, by name; the selection kept by name)	// NAME 5 thunk probable; was Unknown_81AEB0: Update_Players NS: 3 of 3 REBUILD slots land, chance 4.6e-4 (L1 12,088 x 9 groups) (NS 2026-12-04)
	private: void Update_Highlights(); public:								// 0x81B350 (the rows under the pointer or selected lit)	// NAME 5 thunk confirmed; was Unknown_81B350: Update_Highlights NS: 5 of 5 list-interface slots land, chance 7.3e-12 (6 predictions), L1 1.5e-8 (NS 2026-12-04)
	private: void Process_Selection(int index); public:						// 0x81B3F0 (a row clicked: its name copied, the buttons updated)	// NAME 5 thunk confirmed [index 3]; was Select_Row (Unknown_81B3F0): Process_Selection 5 of 11 role slots land, chance 6.6e-11 (LX 2026-12-04)
	void Unknown_81B610(int key);						// 0x81B610 (the selected member's /gc remove, promote, demote, contributions)  // NAME 3 agree qwen+sonnet [key]: slot +0x68's
	private: void Enable_Buttons(bool on); public:						// 0x81BA60 (the buttons' slot +0x40 and tooltips by the rank's rights)	// NAME 5 thunk confirmed [on 1]; was Update_Buttons (Unknown_81BA60): Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Request_Member_List(); void Unknown_81C380(std::vector<std::string> lines); void Set_Rank_Names(std::vector<RankNamesStruct> &ranks);	// 0x81BF40 ('/gc list all'); 0x81C380 (sclient.cpp 0x74DFF0, message type 3: the members rebuilt from the lines); 0x81C630 (sclient.cpp 0x751850: Unknown180 = ranks, then 0x81BA60(true); not rebuilt)  // NAME 3 agree qwen+sonnet [lines, Request_Member_List, Unknown_81C380, Set_Rank_Names, ranks 1 neutral]: as 0x81C060's; what it copies
	private: int Find_Rank_Number(std::string rank); public:				// 0x81C930 (a rank name's number: the rank names' vector; private: only Enable_Buttons calls it, 1 of 1 slot)  // NAME 5 thunk probable [rank 1 neutral]; was Unknown_81C930: neutral  // NAME 5 thunk probable (sigpass 2026-12-05): access Q>A
	void Request_Rank_Names();								// 0x81BFD0 (the rank names requested)	// NAME 3 agree qwen+sonnet; was Unknown_81BFD0
	void Add_List_Lines(std::vector<std::string> lines);	// 0x81C060 (sclient.cpp 0x74DFF0: lines added to the list window while it is active)  // NAME 3 agree qwen+sonnet [lines 3 agree]; was Unknown_81C060: neutral
	void Set_List_Lines(std::vector<std::string> lines);	// 0x81C1F0 (the list window activated, its lines replaced)  // NAME 3 agree qwen+sonnet [lines 3 agree]; was Unknown_81C1F0: neutral
	void Unknown_81CB90();								// 0x81CB90 (slot +0x60: an entry answered, its /gc recruit, tag, message, stats or create sent)  // NAME 1 neutral
	void Request_All_Contributions(); void Parse_Member_Line(std::string line, std::string &name, std::string &location);	// 0x81D130 (no caller: every member's '/gc contributions'); 0x81D290 (0x81C380: a member line parsed into its name and location)  // NAME 3 agree qwen+sonnet [line 1 neutral, name 1 neutral, location 1 neutral]; was Unknown_81D290: what 0x81C380 passes (the new member's +0x00 and +0x10)
	void Close_Guild_List_Window();						// 0x81D500 (no caller: Update_Render 0x81A330 inlines it; the guild list window closed in state 1 or 2)  // NAME 2 builder; was Unknown_81D500
	void Set_Rank_Rights(int rights, int unknown1, int unknown2, int unknown3);	// 0x81C5E0 (sclient.cpp: the rank's rights and limits)  // NAME 3 agree qwen+sonnet [rights 1 neutral, unknown1-3 1 neutral]; was Unknown_81C5E0: neutral

	GadgetSlider *Slider;								// +0xA0  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	int Selection;										// +0xA8 (-1 from the constructor)  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	std::string SelectedName;								// +0xAC (the selected member's name)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	RefCountPtr<GuildListInterface> GuildListWindow;			// +0xBC the guild list window	// NAME 3 agree qwen+sonnet; was Unknown0BC
	RefCountPtr<StringEntryInterface> LongEntry;		// +0xC0 the long text entry (ui_ptrade.cpp's credits entry: 2, 0xFE: the message, the guild name)	// NAME 3 agree qwen+sonnet; was Unknown0C0
	RefCountPtr<StringEntryInterface> ShortEntry;		// +0xC4 the short one (1, 0x14: a member's name, the tag)	// NAME 3 agree qwen+sonnet; was Unknown0C4
	int Unknown0C8;										// +0xC8 the key the entries answer (2, 7, 8, 13, 24)
	std::vector<GuildMemberInfo *> SortedMembers;		// +0xCC the members, sorted	// NAME 3 agree qwen+sonnet; was Unknown0CC
	std::list<GuildMemberInfo *> Unknown0DC;			// +0xDC the members as received  // NAME 1 neutral: the use does not say what it is
	GadgetClass *Buttons[13];						// +0xE8 the buttons	// NAME 3 agree qwen+sonnet; was Unknown0E8
	GadgetClass *Unknown11C[7];							// +0x11C the rows
	RefCountPtr<FontSys> NameFonts[7];					// +0x138 the rows' names ('name%02d_TSI35a')	// NAME 3 agree qwen+sonnet; was Unknown138
	RefCountPtr<FontSys> LocationFonts[7];					// +0x154 the rows' locations ('LOCATION%02d_TSI35a')	// NAME 3 agree qwen+sonnet; was Unknown154
	unsigned int RankRights;							// +0x170 the rank's rights (bits 0-11: the buttons)	// NAME 3 agree qwen+sonnet; was Unknown170
	int PromoteLimit;										// +0x174 (-1 from the constructor)	// NAME 3 agree qwen+sonnet; was Unknown174
	int RemoveLimit;										// +0x178 (-1 from the constructor)	// NAME 3 agree qwen+sonnet; was Unknown178
	int DemoteLimit;										// +0x17C (-1 from the constructor)	// NAME 3 agree qwen+sonnet; was Unknown17C
	std::vector<RankNamesStruct> RankNames;		// +0x180 the rank names	// NAME 3 agree qwen+sonnet; was Unknown180
};

std::string Format_String(const char *format, ...);	// 0x8192C0: ui_log.cpp and the guild windows' printf into a std::string  // NAME 3 agree qwen+sonnet [format 2 builder]; was Unknown_8192C0: neutral (D10)

#endif // UI_GUILD_H
