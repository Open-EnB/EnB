// Earth & Beyond client (reconstruction): app\Client\ui_talkt.cpp (the client's __FILE__ 0xB8BC9C). Notes at the end.
#include <stdio.h>
#include <string>
#include "ui_trade.h"	// TradeInterfaceClass (0x650560; before sclient.h: pdaint.h first)
#include "rendobj.h"
#include "layer.h"
#include "aabox.h"
#include "nstrdup.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "client.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "fontmanager.h"
#include "fontdatabase.h"
#include "dynamic_window_class.h"
#include "unknown_51c800.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\packets\pktalktreeaction.h"
#include "..\shared\unknown_font_split_string.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// The client at InterfaceClass +0x40, as ui_chat_panel.cpp declares it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};









extern FontManagerClass *TheFontManager;				// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)
#include "..\shared\unknown_4a1590.h"
#include "..\input\input.h"	// Clear_Input_Queue (0x42EB20)
RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300 (cdecl, ro_funcs.cpp's neighbourhood: a RefCountPtr over a peek, Add_Ref)  // NAME 3 agree qwen+sonnet [robj]: as ui_avatr.cpp's
#include "control_key_list.h"	// ControlKeyListClass: InterfaceClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










enum { NPC_LINE_COUNT = 6, ANSWER_COUNT = 5, BTTN_EXIT = 6, BTTN_MORE = 7, BTTN_SKILL = 8, BTTN_TRADE = 9, TALK_TREE_QUIT = -26 };	// NAME 3 agree qwen+sonnet [BTTN_MORE, the others 1 neutral]: the FAIL_IF's / neutral

static const char *Mesh_Names[] = { "TLI00A", "TLI02A", NULL };	// 0xB8BBC4: the meshes by Mode  // NAME 3 agree qwen+sonnet; was Unknown_B8BBC4: neutral (D10)

inline bool Quit_Talk_Tree(int action) { return(action < 0); }	// NAME 2 builder [action 3 agree]: the FAIL_IF's
inline void Unknown_Empty(std::string &text) { text.erase(); }	// NAME 1 neutral [text 3 agree]: neutral (D10): a codeless layer
inline void Unknown_Clear1(std::vector<TalkTreeResponseStruct> &responses) { responses.clear(); }	// NAME 1: neutral (D10): a codeless layer
inline void Unknown_Clear(std::vector<TalkTreeResponseStruct> &responses) { Unknown_Clear1(responses); }	// NAME 1: neutral (D10): a codeless layer
inline void Unknown_Append(std::string &text, const char *more) { text += more; }	// NAME 1 neutral [text 3 agree]: neutral (D10): a codeless layer
inline bool Is_Hovered_Front(GadgetClass *gadget) { return((bool)(gadget->Is_Mouse_Over() ? gadget->Unknown2C_03 : 0)); }	// (inline: 0x64E7A0's bit test, one word load)  // NAME 3 agree qwen+sonnet; was Is_Unknown2C_02_03: neutral (D10)

// NOT EXACT: 0x64B6E0 (the constructor: the +0x174 stores scheduled after the fill's setup)
TalkTreeInterface::TalkTreeInterface(SpaceClientClass *client, int mode) :
	Unknown5BB320Class(new UIMeshClass(Mesh_Names[mode], 1), client),
	Mode(mode),
	IniFileName(NULL),
	NPCLineWidth(0),
	AnswerLineWidth(0),
	NextLine(0),
	NPCTextSplit(NULL),
	Unknown150(false),
	SelectedResponse(0),
	QuitAction(0),
	Unknown164(false),
	Unknown174(-1),
	Unknown178(0),
	Unknown17C(0)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Unknown16C, 0, sizeof(Unknown16C));
}

// 0x64B940
TalkTreeInterface::~TalkTreeInterface()
{
	TalkTreeInterface::Deactivate();
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload(IniFileName);
	delete [] IniFileName;
	IniFileName = NULL;
	Unknown_Empty(NPCText);
	if (ActiveUI) {
		ActiveUI = NULL;
	}
	if (TradeWindow) {
		TradeWindow = NULL;
	}
	delete NPCTextSplit;
	NPCTextSplit = NULL;
}

// 0x64BCA0
void TalkTreeInterface::Unknown_54()
{
	char name[32];
	sprintf(name, "fa_%s.ini", Mesh_Names[Mode]);
	IniFileName = nstrdup(name);
	Unknown_BE67BC->Load(IniFileName);
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
	for (int lp = 0; lp < NPC_LINE_COUNT; lp++) {
		sprintf(name, "Talk%02d_%s", lp, Mesh_Names[Mode]);
		NPCLines[lp] = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));




















































		G_ASSERT(NPCLines[lp]);
	}
	NPCTextSplit = new FontSplitStringClass(NPCLines[0]->Font);
	for (int i = 0; i < ANSWER_COUNT; i++) {
		sprintf(name, "ANSWER%02d", i);
		Buttons[i + 1] = new ButtonGadgetClass(InterfaceMesh, name, 0x55, 4);
		Unknown64.Unknown_6870E0(Buttons[i + 1], i + 1, View, 1, 0);
	}
	ButtonGadgetClass *button = new ButtonGadgetClass(InterfaceMesh, "MORE", 0x55, 4);
	Buttons[BTTN_MORE] = button;
	sprintf(name, "More_%s", Mesh_Names[Mode]);
	button->Set_Font_Style(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	Unknown64.Unknown_6870E0(button, BTTN_MORE, View, 1, 0);
	GadgetClass::Set_Tooltip(Buttons[BTTN_MORE], "UI_TALKTREE", "MORE");
	button = new ButtonGadgetClass(InterfaceMesh, "SKILL", 0x55, 4);
	Buttons[BTTN_SKILL] = button;
	sprintf(name, "Skill_%s", Mesh_Names[Mode]);
	button->Set_Font_Style(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	Unknown64.Unknown_6870E0(button, BTTN_SKILL, View, 1, 0);
	GadgetClass::Set_Tooltip(Buttons[BTTN_SKILL], "UI_TALKTREE", "SKILLS");
	button = new ButtonGadgetClass(InterfaceMesh, "TRADE", 0x55, 4);
	Buttons[BTTN_TRADE] = button;
	sprintf(name, "Trade_%s", Mesh_Names[Mode]);
	button->Set_Font_Style(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	Unknown64.Unknown_6870E0(button, BTTN_TRADE, View, 1, 0);
	GadgetClass::Set_Tooltip(Buttons[BTTN_TRADE], "UI_TALKTREE", "TRADE");
	Buttons[BTTN_EXIT] = new ButtonGadgetClass(InterfaceMesh, "EXIT", 0x55, 3);
	Unknown64.Unknown_6870E0(Buttons[BTTN_EXIT], BTTN_EXIT, View, 1, 0);
	GadgetClass::Set_Tooltip(Buttons[BTTN_EXIT], "UI_TALKTREE", "EXIT");
	RefCountPtr<RenderObjClass> frame = Create_Peek(InterfaceMesh->Get_Sub_Object_By_Name("frame01"));	// 0x64C134: Create_Peek (0x497300 adds a reference)
	Unknown64.Unknown_6870E0(new UIBackGadget(frame), 12, View, 1, 0);
	((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x1B), (void *)11);
	RenderObjClass *npc_line = InterfaceMesh->Get_Sub_Object_By_Name("TALK00");
	if (npc_line) {
		float width = npc_line->Get_Bounding_Box().Extent.X * 2;
		NPCLineWidth = (int)(width * 0.95f);
		npc_line->Release_Ref();
	} else {

















		G_ASSERT(npc_line);
		NPCLineWidth = 400;
	}
	RenderObjClass *player_line = InterfaceMesh->Get_Sub_Object_By_Name("ANSWER00");
	if (player_line) {
		float width = player_line->Get_Bounding_Box().Extent.X * 2;
		AnswerLineWidth = (int)(width * 0.95f);
		player_line->Release_Ref();
	} else {



		G_ASSERT(player_line);
		AnswerLineWidth = NPCLineWidth;
	}
	sprintf(name, "Reply_%s", Mesh_Names[Mode]);
	ReplyFont = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	sprintf(name, "NAME_%s", Mesh_Names[Mode]);
	NPCName = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	Set_NPC_Name(std::string(" "));
	Unknown168 = Create_NEW(new DynamicWindowClass("TALK_TREE_WINDOW", 10));
	Unknown168->Set_Level(3);
	Initialize();
	Unknown_64D230(2);
	Unknown_64D230(4);
}

// 0x64C7B0
void TalkTreeInterface::Set_NPC_Name(const std::string &name)
{











	FAIL_IF(!NPCName) return;
	NPCName->Change_Text(name.c_str(), 0);
}

// 0x64C800
void TalkTreeInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		if (ActiveUI) {
			Unknown_64DF80(false);
		} else {
			SoundLibrary::Play_2D_Sound("message_1.wav", 2);
			Unknown_64EDC0(true);
		}
		QuitAction = 0;
		Unknown5BB320Class::Activate();
	}
}

// 0x64C8D0; D272: the six dead NpcSoundFileName.max_size() reads are not the client's: a budget device (a pool by count, their place is free), with them the temporary string's _Tidy / _Eos and 0x64E640's erase are called and 0x64D100's erase is inlined one level, as the client does (five inline 0x64E640's erase, seven call both)
void TalkTreeInterface::Deactivate()
{
	NpcSoundFileName.max_size(); NpcSoundFileName.max_size(); NpcSoundFileName.max_size(); NpcSoundFileName.max_size(); NpcSoundFileName.max_size(); NpcSoundFileName.max_size();	// six dead reads (D272)
	if (ActiveUI) {
		if (Active) {
































			G_ASSERT(!ActiveUI->Is_Active());
		} else {
			ActiveUI->Deactivate();
			ActiveUI = NULL;
		}
	} else {
		InterfaceMesh->Unknown_5B9830();
		InterfaceMesh->Unknown_5B9930(-1);
		Unknown_64D230(2);
		Unknown_64D230(4);
		Set_NPC_Name(std::string(" "));
		SpaceClientClass *sclient = Client->As_Space_Client();
		int id = sclient->PlayerID; sclient->Send_Packet(&SelectTalkTreePacketClass(id, TALK_TREE_QUIT));
	}
	Unknown_64E640();
	Unknown_64D100();
	if (Active) {
		Unknown5BB320Class::Deactivate();
	}
}

// 0x64CC40
void TalkTreeInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		if (TradeWindow) {
			TradeWindow->Unknown_7C(view, false);
		}
		Unknown5BB320Class::Unknown_7C(view, arg);
	}
}

static inline void Clear_Responses(std::vector<TalkTreeResponseStruct> &v) { v.erase(v.begin(), v.end()); }	// NAME 3 agree qwen+sonnet: neutral (D10): the layer that gives 0x64CC90 the client's out-of-line operator= 0x64F0B0 and _Destroy 0x64F070
// NOT EXACT: 0x64CC90 (Unknown_90: inline-budget: the client calls the NpcSoundFileName erase's _Split and _Eos and inlines the assign's _Eos, ours the reverse; frame 8 vs the client's 4)
void TalkTreeInterface::Process_Packet(TalkTreePacketClass *packet)
{


































	FAIL_IF(!packet) return;
	if (!Active && !ActiveUI) {
		Activate();
	}
	Clear_Responses(Responses);
	packet->Swap_Responses(Responses);
	NPCTextSplit->Split(packet->NPCSay.c_str(), (float)NPCLineWidth, 0);
	if (NPCSpeechHandle) { NPCSpeechHandle->Stop(true); NPCSpeechHandle = NULL; } NpcSoundFileName.erase();	// Unknown_64E640, written inline
	NpcSoundFileName = packet->NPCSoundFileName;
	Unknown_64DB20(true);
}

// 0x64CF90
const char *TalkTreeInterface::Unknown_64CF90()
{
	if (!NPCText.empty()) {
		return(NPCText.c_str());
	}
	return(NULL);
}

// 0x64CFC0
const char *TalkTreeInterface::Unknown_64CFC0()
{
	if (!PlayerReplyText.empty()) {
		return(PlayerReplyText.c_str());
	}
	return(NULL);
}

// 0x64CFF0
void TalkTreeInterface::Unknown_64CFF0()
{
	NPCText.erase();
}

// 0x64D100
void TalkTreeInterface::Unknown_64D100()
{
	PlayerReplyText.erase();
	for (int lp = 1; lp <= ANSWER_COUNT; lp++) {
		Buttons[lp]->Enable(false);
	}
	Unknown_64DF80(true);
	if (Unknown174 != -1) {
		Unknown174 = -1;
		Unknown168->Remove_All(true);
		Unknown168->Remove_From_Scene();
	}
}

// 0x64D230
void TalkTreeInterface::Unknown_64D230(int action)
{
	switch (action) {
		case 0:



















			G_ASSERT(false);
			return;
		case 1:
			Buttons[BTTN_SKILL]->Enable(true);
			return;
		case 2:
			Buttons[BTTN_SKILL]->Enable(false);
			return;
		case 3:
			Buttons[BTTN_TRADE]->Enable(true);
			return;
		case 4:
			Buttons[BTTN_TRADE]->Enable(false);
			return;
		case 5:
			Unknown_64E430(!Active);
			return;
		case 6:
		case 7:
			Unknown_64EDC0(false);
			return;
	}








	FAIL_IF(!Quit_Talk_Tree(action)) action = -30;
	QuitAction = action;
}

// 0x64D360
void TalkTreeInterface::Unknown_64D360(char *text)
{
	int out = 0;
	bool keep = true;
	for (int in = 0; text[in] != 0; in++) {
		if (keep || text[in] != ' ') {
			if (text[in] == '/') {
				keep = false;
			} else if (keep) {
				if (out != in) {
					text[out] = text[in];
				}
				out++;
			}
		} else {
			keep = true;
		}
		if (text[in] == '?' && text[in + 1] == '.') {
			in++;
		}
	}
	text[out] = 0;
}

// 0x64D3E0
bool TalkTreeInterface::Unknown_64D3E0()
{
	return(Quit_Talk_Tree(QuitAction));
}

// 0x64D400; D130: the dead Responses.size() read after the second append is not the client's: it sends that append's _Grow out of line as in the client
bool TalkTreeInterface::Process_Input(int event_id)
{
	switch (event_id) {
		case 6:
		case 11:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			SelectedResponse = TALK_TREE_QUIT;
			Unknown150 = true;
			return(true);
		case 7:
			if (!Buttons[BTTN_MORE]->Is_Enabled()) {
				return(true);
			}
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Buttons[BTTN_MORE]->Enable(false);
			Unknown_64DB20(false);
			return(true);
		case 9:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_64E430(false);
			return(true);
		case 12:
			return(true);
	}
	event_id--;











































	FAIL_IF(event_id < 0) return(true);



	FAIL_IF(event_id >= (int)Responses.size()) return(true);
	SelectedResponse = Responses[event_id].Unknown00;
	Unknown_64D100();
	PlayerReplyText += Responses[event_id].Text;
	Unknown_Append(PlayerReplyText, " "); Responses.size();	// dead read (D130)
	SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
	Unknown150 = true;
	return(true);
}

// 0x64D770; D272: the two dead NpcSoundFileName.max_size() reads before the erase are not the client's: a budget device, with them the erase's nested _Grow calls max_size out of line as the client does (one read changes nothing, four send more out)
void TalkTreeInterface::Unknown_60()
{
	Unknown5BB320Class::Unknown_60();
	if (Unknown150) {
		int response = SelectedResponse;
		Unknown150 = false;
		SpaceClientClass *sclient = Client->As_Space_Client();
		int id = sclient->PlayerID; sclient->Send_Packet(&SelectTalkTreePacketClass(id, response));
	}
	if (QuitAction < 0) {
		Deactivate();
	}
	if (!NpcSoundFileName.empty() && !NPCSpeechHandle) {
		NPCSpeechHandle = Create_Get(SoundLibrary::Play_Dialog(NpcSoundFileName.c_str(), 1));
		if (!NPCSpeechHandle) {
			NpcSoundFileName.max_size(); NpcSoundFileName.max_size(); NpcSoundFileName.erase();	// two dead reads (D272)
		}
	}
	Unknown_64E7A0();
}

// 0x64DA40
void TalkTreeInterface::Unknown_64()
{
	if (ActiveUI) {
		if (QuitAction != 0) {
			ActiveUI->Deactivate();
			ActiveUI = NULL;
			Deactivate();
		} else if (!ActiveUI->Is_Active()) {
			if (Unknown164) {
				QuitAction = TALK_TREE_QUIT;
				ActiveUI = NULL;
				Deactivate();
			} else {
				Activate();
				ActiveUI = NULL;
			}
		}
	}
}

// 0x64DB20
void TalkTreeInterface::Unknown_64DB20(bool restart)
{
	if (restart) {
		NextLine = 0;










































		FAIL_IF(NPCSpeechHandle) {
			Unknown_64E640();
		}
	}
	NPCText.erase();
	bool shown = Unknown_64DD50();
	bool more = NextLine < (int)NPCTextSplit->Count();
	if (!Unknown_64DF80(more)) {
		more = true;
		if (!shown) {
			SelectedResponse = 0;
			Unknown150 = true;
		}
	}
	Buttons[BTTN_MORE]->Enable(more);
	ReplyFont->Set_Hidden(more);
}

// 0x64DD50
bool TalkTreeInterface::Unknown_64DD50()
{
	bool shown = false;
	for (int lp = 0; lp < NPC_LINE_COUNT; lp++) {
		const char *line = NPCTextSplit->Get(NextLine++);
		if (line) {
			char buffer[1024];
			Safe_Strncpy(buffer, sizeof(buffer), line);
			Unknown_64D360(buffer);
			NPCLines[lp]->Change_Text(buffer, 0);
			NPCText += line;
			NPCText += " ";
			shown = true;
		} else {
			NPCLines[lp]->Change_Text(NULL, 0);
		}
	}
	return(shown);
}

bool TalkTreeInterface::Unknown_64DF80(bool clear)
{
	int count = clear ? 0 : Responses.size();
	Clear_Input_Queue();
	for (int lp = 0; lp < ANSWER_COUNT; lp++) {
		char name[64];
		sprintf(name, "Answer%02d_%s", lp, Mesh_Names[Mode]);
		FontSys *font = TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object());






















		FAIL_IF(!font) continue;
		if (lp < count) {
			TalkTreeResponseStruct &entry = Responses[lp];
			FontSplitStringClass split(font->Font, entry.Text.c_str(), (float)AnswerLineWidth, 0);
			std::string text(split.Get(0));	// NAME 3 agree qwen+sonnet
			if (split.Count() > 1) {
				Unknown16C[lp] = true;
				text += "...";
			} else {
				Unknown16C[lp] = false;
			}
			font->Change_Text(text.c_str(), 0);
			font->Set_Hidden(false);
			Buttons[lp + 1]->Enable(true);
		} else {
			font->Set_Hidden(true);
			Buttons[lp + 1]->Enable(false);
			Unknown16C[lp] = false;
		}
	}
	return(count > 0);
}

// 0x64E370
void TalkTreeInterface::Unknown_64E370(const RefCountPtr<InterfaceClass> &ui, bool quit)
{
	if (!Active) {
		Activate();
	}






	G_ASSERT(!ActiveUI);
	ActiveUI = ui;
	Unknown164 = quit;
	Deactivate();
	ActiveUI->Unknown_7C(View, true);
}

// 0x64E430
void TalkTreeInterface::Unknown_64E430(bool quit)
{
	if (!TradeWindow) {
		TradeWindow = Create_NEW(new TradeInterfaceClass(Client->As_Space_Client()));
		TradeWindow->Unknown_54();
	}
	Unknown_64E370(TradeWindow, quit);
}

// 0x64E640
void TalkTreeInterface::Unknown_64E640()
{
	if (NPCSpeechHandle) {
		NPCSpeechHandle->Stop(true);
		NPCSpeechHandle = NULL;
	}
	NpcSoundFileName.erase();
}

// 0x64E7A0
void TalkTreeInterface::Unknown_64E7A0()
{
	RefCountPtr<RenderObjClass> bttn_obj;
	int active = -1;
	for (int lp = 1; lp <= ANSWER_COUNT; lp++) {
		if (!Buttons[lp]->Is_Enabled()) {
			break;
		}
		if (Is_Hovered_Front(Buttons[lp])) {
			bttn_obj = Unknown_497300(Buttons[lp]->Peek_Render_Obj());
			active = lp - 1;
			break;
		}
	}
	if (active == Unknown174) {
		return;
	}
	Unknown174 = active;
	Unknown168->Remove_All(true);
	if (Unknown174 == -1 || !Unknown16C[Unknown174]) {
		Unknown168->Remove_From_Scene();
		return;
	}
















	FAIL_IF(!bttn_obj) return;
	char name[128];
	sprintf(name, "FULL_ANSWER__%s", Mesh_Names[2]);
	RefCountPtr<FontSys> font = Create_NEW(new FontSys(name, 0, 0));



	FAIL_IF(!font) return;
	const TalkTreeResponseStruct &response = Responses[Unknown174];	FontSplitStringClass split(font->Font, response.Text.c_str(), (float)AnswerLineWidth, 0);
	int count = split.Count();
	for (int i = 0; i < count; i++) {
		if (!font) {
			font = Create_NEW(new FontSys(name, 0, 0));




			FAIL_IF(!font) continue;
		}
		font->Change_Text(split.Get(i), 0);
		RefCountPtr<DynamicWindowElement> element = Create_NEW((DynamicWindowElement *)new Unknown51C800Class(font.Peek(), 0x10));
		Unknown168->Add_Object(element.Peek(), i);
		font = NULL;
	}
	InterfaceSortScopeClass sort(this);
	const AABoxClass &box = bttn_obj->Get_Bounding_Box();

	Unknown168->Set_Center(Vector2(box.Center.X, box.Center.Y));
	Unknown168->Add_To_Scene(Peek_Scene());
}

// 0x64EDC0
void TalkTreeInterface::Unknown_64EDC0(bool more_text)
{





	FAIL_IF(!Buttons[BTTN_MORE]) return;
	FontSys *more = Buttons[BTTN_MORE]->Unknown34;
	FAIL_IF(!more) return;
	if (more_text) {
		more->Change_Text("More", 0);
		GadgetClass::Set_Tooltip(Buttons[BTTN_MORE], "UI_TALKTREE", "MORE");
	} else {
		more->Change_Text("Done", 0);
		GadgetClass::Set_Tooltip(Buttons[BTTN_MORE], "UI_TALKTREE", "DONE");
	}
}

// 0x64EEA0
bool TalkTreeInterface::Unknown_64EEA0()
{
	if (ActiveUI) {
		return(ActiveUI.Peek() == (InterfaceClass *)TradeWindow.Peek());
	}
	return(false);
}

// 0x64EED0
void TalkTreeInterface::Unknown_64EED0()
{
	if (ActiveUI) {
		ActiveUI->Deactivate();
		ActiveUI = NULL;
		Deactivate();
	} else if (Active) {
		Deactivate();
	}
}

/*
** Reconstruction notes. Placement: the asserts name this file (__FILE__ 0xB8BC9C, lines 171-920). The object runs from
** 0x64B6E0 to the response vector's destructor 0x64EF40 and its COMDATs; ui_talkt_space.cpp follows at 0x64F310.
** Line 267's FAIL_IF '!NPCName' and line 812's G_ASSERT '!ActiveUI' occur twice: 0x64C7B0 and 0x64E370 inlined in their callers.
** Member names come from the asserts where they have one ('Buttons[BTTN_MORE]', 'NPCLines[lp]', 'NPCSpeechHandle', 'ActiveUI',
** 'Responses'); TradeInterfaceClass is ui_trade.h's (0x650560; the local stand-in retired 2026-11-14, O23).
*/
