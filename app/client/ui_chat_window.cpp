// Earth & Beyond client (reconstruction): app\Client\ui_chat_window.cpp. Notes at the end of the file.
#define __INTRFACE_MEMBERS
#define __UI_CHAT_WINDOW_MEMBERS	// ui_chat_window.h's 0x5719A0 as this file defines it (the other files keep sclient.cpp's pad window)
#include <stdio.h>
#include "ui_chat_window.h"
#include "client.h"
#include "rendobj.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "fontsys_cursor.h"
#include "textgadg.h"
#include "gd_slider.h"
#include "gd_uimesh.h"
#include "chat_window.h"
#include "unknown_67d430.h"
#include "local_interface_sort.h"
#include "control_keys_manager.h"
#include "unknown_signalbase.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// chatgadg.cpp's text entry (0x80 bytes, constructor 0x65BFD0, table 0xAF99D8), as far as this file calls it
class ChatGadgetClass : public TextGadgetClass	// chatgadg.h
{
public:
	void Unknown_65E7C0(bool is_reply);					// 0x65E7C0 (slot +0xAC's)  // NAME 3 agree qwen+sonnet [is_reply]; was reply: as chatgadg.h
	void Unknown_65EBF0(char *buffer, int size, int &cursorpos, bool &insert);	// 0x65EBF0: the text, the cursor position and the insert mode  // NAME 1 [buffer, size, cursorpos, insert]: what 0x571470 does with them
};

// The interface event dispatcher (0x540A20 returns its function-local static at 0xBE5AF0), as ui_chat_panel.cpp declares it


// What InterfaceClass::Client points to, as far as this file calls it (as ui_chat_panel.cpp declares it)
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (ClientClass::As_Space_Client; SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};



// (inline in 0x56FD30)
inline ChatWinStruct::ChatWinStruct(GadgetSlider *slider, unsigned int index) :
	ChatWindow(NULL)
{
	ChatWindow = new ChatWindowClass(slider, 100, index);
}

// (inline in 0x56F560)
inline ChatWinStruct::~ChatWinStruct()
{
	delete ChatWindow;
	ChatWindow = NULL;
}

// 0x56F420
ChatWindowInterface::ChatWindowInterface(SpaceClientClass *client, ChatHistoryClass *history, ChatGadgetClass *edit) :
	ChatPanelUIBase(client),
	ChatHistory(history),
	EntryGadget(edit),
	DestButton(NULL),
	IsHidden(false)
{
	Unknown_BE67BC->Load("fc_chat.ini");
}

// 0x56F560
ChatWindowInterface::~ChatWindowInterface()
{
	Unknown64.Remove_Gadget(EntryGadget);
	EntryGadget = NULL;
	if (DestButton) {
		GadgetClass::Destroy(DestButton);
		DestButton = NULL;
	}
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		delete *it;
	}
	ChatWindows.clear();
	Unknown_BE67BC->Unload("fc_chat.ini");
}

































// 0x56F780
void ChatWindowInterface::Unknown_54()
{
	FAIL_IF(!Interface_Mesh()) return;
	UnknownB8 = Create_NEW(new FontSys("Chat_Line", 0, NULL));
	UnknownB8->Set_Sort_Level(10);
	EntryCursor = Unknown_685680(this, Create_Peek((RenderObjClass *)Unknown44));
	EntryCursor->Set_Sort_Level(9);
	Unknown64.Unknown_6870E0(EntryGadget, 7, View, true, true);
	Initialize();
	Unknown_5715F0(false, true);
}



















// 0x56F9F0
bool ChatWindowInterface::Load_Interface_Mesh(const char *name, const char *ini)
{
	if (!ChatPanelUIBase::Load_Interface_Mesh(name, ini)) return(false);
	DestBttnText = Create_NEW(new FontSys("Chat_Dest_Bttn", 0, NULL));
	Viewport.TLBone = InterfaceMesh->Get_Bone_Index("chat_vp_tl");
	Viewport.BRBone = InterfaceMesh->Get_Bone_Index("chat_vp_br");
	TextBox = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("TEXTBOX"));
	RefCountPtr<RenderObjClass> dest_box = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("DEST_BOX"));
	if (dest_box) {
		DestButton = new ButtonGadgetClass(dest_box.Peek(), 0x55, 3);
		Unknown64.Unknown_6870E0(DestButton, 1, View, true, true);
		int bone = InterfaceMesh->Get_Sub_Object_Bone_Index(dest_box.Peek());
		InterfaceMesh->Add_Sub_Object_To_Bone(DestBttnText.Peek(), bone);
		DestButton->Set_Font_Style(DestBttnText.Peek());
	} else {
		G_ASSERT(false);
	}
	return(true);
}



// 0x56FD30 (window at function scope: its own slot at the frame bottom, frame 0x50; min(i, 1) as new's argument, evaluated after the allocation, 0x56FE5D)
void ChatWindowInterface::Create_Windows(unsigned int count)
{
	int window; FAIL_IF(!ChatWindows.empty()) return;
	ChatWindows.reserve(count); ChatWindows.size();	// (dead, D130; not the client's: it sends reserve's size() out of line as the client's 0x571B70)
	for (unsigned int i = 0; i < count; i++) {
		GadgetSlider *slider = Add_Slider(i + 8, 0);
		slider->Attach(InterfaceMesh, false, i);
		ChatWinStruct *chat_win = new ChatWinStruct(slider, (i < 1) ? i : 1);
		ChatWindows.push_back(chat_win); ChatWindows.size(); ChatWindows.size(); ChatWindows.size();	// (dead, D272: insert(P, X) 0x571BD0 out of line as the client, 0x56FEC5)
		char name[32];
		sprintf(name, "vp%d_tl", i);
		chat_win->TLBone = InterfaceMesh->Get_Bone_Index(name);













		G_ASSERT(chat_win->TLBone);
		sprintf(name, "vp%d_br", i);
		chat_win->BRBone = InterfaceMesh->Get_Bone_Index(name);

		G_ASSERT(chat_win->BRBone);
	}
	Unknown_A4();
	ChatHistory->Unknown_67D660(count);
	for (unsigned int index = 0; true; ) {

		const Unknown67D430EntryStruct &entry = ChatHistory->Unknown_67D980(index++, &window);
		if (entry.Text.length() == 0) break;
		if (window < 0) continue;
		ChatWindowClass *chat_win = Unknown_571810(window);










		FAIL_IF(!chat_win) continue;
		Vector3 color; chat_win->Unknown_0C(Get_Line_Color(color, entry), entry.Text);
	}
	Unknown_CC();
}

// 0x5701C0
void ChatWindowInterface::Activate()
{
	EntryGadget->Enable(true);
	if (DestButton->Is_Enabled()) {
		Unknown_5715F0(true, true);
		Unknown_571470(true);
	}
	ChatPanelUIBase::Activate();
}

// 0x570210
void ChatWindowInterface::Deactivate()
{
	EntryGadget->Enable(false);
	if (UnknownB8->Peek_Scene()) UnknownB8->Remove();
	EntryCursor->Hide();
	InterfaceClass::Deactivate();
}

// 0x570260
void ChatWindowInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	InterfaceClass::Unknown_7C(view, arg);
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		ChatWinStruct *chat_win = *it; const int &scene = Unknown44; chat_win->ChatWindow->Change_Scene(Create_Peek((SceneClass *)scene));	// NAME 1 [scene]: neutral (D10)
	}
}

// 0x570340
void ChatWindowInterface::Unknown_60()
{
	Unknown_571470(false);
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		(*it)->ChatWindow->Update();
	}
}




























// 0x570390
bool ChatWindowInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			InterfaceClass::Get_Signal_Map().emit(this, ChatWindowInterfaceEvent(1));
			break;
		case 2:
			Page_Up(1, 0);
			return(true);
		case 3:
			Page_Down(1, 0);
			return(true);
		case 4:
			Scroll_Up(1, 0);
			return(true);
		case 5:
			Scroll_Down(1, 0);
			return(true);
		case 6:
			Unknown_A8();
			return(true);
	}
	unsigned int index = key - 8;
	if (index <= ChatWindows.size()) {
		ChatWindowClass *chat_win = Unknown_571810(index);
		FAIL_IF(!chat_win) return(true);
		chat_win->Unknown_680670();
		return(true);
	}
	return(false);
}




// 0x570510
void ChatWindowInterface::Add_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List((ControlKeyListClass *)&Unknown4C, std::string("Chat Page Up"), (void *)2, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)&Unknown4C, std::string("Chat Page Down"), (void *)3, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)&Unknown4C, std::string("Scroll Chat Up"), (void *)4, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)&Unknown4C, std::string("Scroll Chat Down"), (void *)5, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)&Unknown4C, std::string("Toggle Chat Window"), (void *)6, 0);
}

// 0x5708F0
void ChatWindowInterface::Remove_Control_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List((ControlKeyListClass *)&Unknown4C, std::string("Chat Page Up"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)&Unknown4C, std::string("Chat Page Down"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)&Unknown4C, std::string("Scroll Chat Up"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)&Unknown4C, std::string("Scroll Chat Down"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)&Unknown4C, std::string("Toggle Chat Window"), 0);
}

// 0x570CD0
void ChatWindowInterface::Unknown_A4()
{
	Unknown_571A70(&Viewport);
	Unknown_571470(true);
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		ChatWinStruct *chat_win = *it; Unknown_571A70(chat_win);
		chat_win->ChatWindow->Set_Rect(chat_win->Rect);
	}
}

// 0x570E40
void ChatWindowInterface::Unknown_CC()
{
	Unknown_571A70(&Viewport);
	Unknown_571470(true);
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		ChatWinStruct *chat_win = *it; chat_win->ChatWindow->Unknown_680700(false);
	}
}

// 0x570F20
ChatGadgetClass *ChatWindowInterface::Unknown_570F20()
{
	return((EntryGadget != NULL && EntryGadget->Active) ? EntryGadget : NULL);
}

// 0x570F50
void ChatWindowInterface::Unknown_AC(bool is_reply)
{
	InterfaceSortScopeClass scope(this);
	EntryGadget->Unknown_65E7C0(is_reply);
	const int &scene = Unknown44; if (!UnknownB8->Peek_Scene()) UnknownB8->Add((SceneClass *)scene);	// NAME 1 [scene]: neutral (D10)
}


















// 0x570FF0
void ChatWindowInterface::Unknown_B0()
{
	FAIL_IF(!ChatHistory) return;
	int window = 0;
	const Unknown67D430EntryStruct &entry = ChatHistory->Unknown_67DA60(0, &window);
	if (window < 0) return;
	ChatWindowClass *chat_win = Unknown_571810(window);




	FAIL_IF(!chat_win) return;
	Vector3 color; chat_win->Add_Text(Get_Line_Color(color, entry), entry.Text);
}




// 0x571170
void ChatWindowInterface::Set_Destination_Text(const char *text)
{
	FAIL_IF(!DestBttnText) return;
	DestBttnText->Change_Text(text, 0);
}

// 0x5711C0
bool ChatWindowInterface::Unknown_B8(int key)
{
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		ChatWinStruct *chat_win = *it; chat_win->ChatWindow->Handle_Chat_Command((const char *)key);
	}
	return(false);
}
















// 0x571210
void ChatWindowInterface::Unknown_A8()
{
	IsHidden = !IsHidden;
	const char *names[] = { "NEW_FRAME01", "center bar", NULL };
	if (names[0] != NULL) {
		const char **name = names; do {
			RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(*name));
			if (robj) robj->Set_Hidden(IsHidden);
			name++; } while (*name != NULL);
	}
	int bar = 0;
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		ChatWinStruct *window = *it;
		FAIL_IF(!window || !window->ChatWindow) continue;
		window->ChatWindow->Unknown_680700(IsHidden);
		char bar_name[32];
		sprintf(bar_name, "bar_cargo%02d", bar++);
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(bar_name));
		if (robj) robj->Set_Hidden(IsHidden);
	}
}

// 0x571430
void ChatWindowInterface::Unknown_571430()
{
	for (std::vector<ChatWinStruct *>::iterator it = ChatWindows.begin(); it != ChatWindows.end(); it++) {
		(*it)->ChatWindow->Unknown_6806C0();
	}
}

// 0x571470
void ChatWindowInterface::Unknown_571470(bool force)
{
	if (EntryGadget == NULL) return;
	ChatGadgetClass *edit = Unknown_570F20();
	if (edit != NULL) {
		Unknown_5715F0(true, false);
		bool changed = edit->Dirty;
		edit->Dirty = false;
		if (changed || force) {
			char buffer[512];
			int cursorpos;
			bool insert; FontSys *line = UnknownB8.Peek();
			edit->Unknown_65EBF0(buffer, sizeof(buffer), cursorpos, insert);
			int width = (int)(Viewport.Rect.Right - Viewport.Rect.Left);
			char *text = UnknownTextGadgetClass::Wrap_Text(buffer, (float)width, line->Font, cursorpos); UnknownB8->Change_Text(text, 0);	// NAME 3 agree qwen+sonnet
			Vector3 position(Viewport.Rect.Left, (Viewport.Rect.Top - Viewport.Rect.Bottom) * 0.5f + Viewport.Rect.Bottom, 0.0f);
			UnknownB8->Set_Position(position);
			EntryCursor->Unknown_685AB0(UnknownB8, cursorpos, insert, false);
		}
	} else {
		Unknown_5715F0(false, false);
	}
}

// 0x5715F0
void ChatWindowInterface::Unknown_5715F0(bool on, bool force)
{
	if (on == DestButton->Is_Enabled() && !force) return;
	if (on) {
		if (!Unknown44) return;
		InterfaceSortScopeClass scope(this);
		DestButton->Enable(true);
		DestButton->Unknown_8C(false);
		const int &scene = Unknown44; if (!UnknownB8->Peek_Scene()) UnknownB8->Add((SceneClass *)scene);	// NAME 1 [scene]: neutral (D10)
		TextBox->Set_Hidden(false);
		EntryCursor->Set_Scene(Create_Peek((SceneClass *)scene));
	} else {
		DestButton->Enable(false);
		DestButton->Unknown_8C(true);
		if (UnknownB8->Peek_Scene()) UnknownB8->Remove();
		TextBox->Set_Hidden(true);
		EntryCursor->Set_Scene(RefCountPtr<SceneClass>());
	}
}

// 0x571810
ChatWindowClass *ChatWindowInterface::Unknown_571810(unsigned int index)
{
	if (index >= ChatWindows.size()) return(NULL);
	return(ChatWindows[index]->ChatWindow);
}

// 0x571860
void ChatWindowInterface::Scroll_Up(int lines, unsigned int index)
{
	ChatWindowClass *chat_win = Unknown_571810(index);
	if (chat_win) chat_win->Scroll(lines);
}

// 0x5718B0
void ChatWindowInterface::Scroll_Down(int lines, unsigned int index)
{
	ChatWindowClass *chat_win = Unknown_571810(index);
	if (chat_win) chat_win->Scroll(-lines);
}

// 0x571900
void ChatWindowInterface::Page_Up(int pages, unsigned int index)
{
	ChatWindowClass *chat_win = Unknown_571810(index);
	if (chat_win) chat_win->Scroll(chat_win->MaxLines * pages);
}

// 0x571950
void ChatWindowInterface::Page_Down(int pages, unsigned int index)
{
	ChatWindowClass *chat_win = Unknown_571810(index);
	if (chat_win) chat_win->Scroll(-(int)(chat_win->MaxLines * pages));
}











































// 0x5719A0 (its callers 0x56FD30 / 0x570FF0 inline it; the colour goes into the caller's slot, as the client's)
Vector3 &ChatWindowInterface::Get_Line_Color(Vector3 &color, const Unknown67D430EntryStruct &entry)
{
	int type = entry.Get_Type();
	color.Set(1.0f, 1.0f, 1.0f); LineDisplayClientClass *client = Client;
	FAIL_IF(!client) return(color);
	SpaceClientClass *sclient = client->As_Space_Client();

	FAIL_IF(!sclient) return(color);
	color = sclient->Unknown13CC.Unknown_765DF0(type);
	return(color);
}



// 0x571A70
void ChatWindowInterface::Unknown_571A70(ChatViewportStruct *vp)
{
	FAIL_IF(!vp) return;
	Vector3 tl = InterfaceMesh->Get_Bone_Transform(vp->TLBone).Get_Translation();

	Vector3 br = InterfaceMesh->Get_Bone_Transform(vp->BRBone).Get_Translation();	// NAME 1: neutral (D10)
	vp->Rect.Bottom = br.Y; vp->Rect.Right = br.X; vp->Rect.Top = tl.Y; vp->Rect.Left = tl.X;
}

/*
**	0x570F50 is exact: bind the stored scene through a const integer reference at its existing Add site.
**	0x5715F0 is exact: use the stored scene through one const integer reference at both existing input sites,
**	so the later value read remains after Set_Hidden and reference-counted temporary cleanup is preserved.
**	0x570260 is exact: bind the stored scene value through a const reference to its declared integer type
**	and convert it at the existing Create_Peek argument site. Reference-counted temporary lifetime is unchanged.
**	0x571A70 and its inlined callers 0x570CD0 / 0x570E40 are exact: copy both bone translations
**	through Vector3 locals and store Bottom, Right, Top, Left. The helper also retains its out-of-line copy.
**	The chat window (CW2, 2026-11-08): __FILE__ 0xB7D76C ('e:\build\beta\G\app\Client\ui_chat_window.cpp'),
**	0x56F420-0x571EAF (the <string> initialiser 0x571EB0 ends the object; 0x56F400 / 0x56F410 before it are the
**	previous object's adjustor thunks). ChatWindowInterface is the client's RTTI name; its table 0xAF0390 (with
**	0xAF0384 / 0xAF0378 for the bases). The split window derived from it (ui_chat_window_split.cpp, 0x571F00) is what
**	the chat panel makes. 0x571810, 0x5719A0 and 0x571A70 are out of line and uncalled: the file's callers inline
**	them (F2, 2026-11-19: 0x5719A0 as Vector3 &f(Vector3 &color, entry) makes it and 0x570FF0 exact). 0x571B30-0x571E80 are the object's std::vector<ChatWinStruct *> instances.
*/
