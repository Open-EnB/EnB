// Earth & Beyond client (reconstruction): app\client\ui_chat_panel.h, the chat panel (the client's ui_chat_panel.cpp
// per its asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x561DD0 (0x268 bytes;
// SpaceClientClass::Init news it) and the table 0xAEFF1C (CH1, 2026-10-31).
#ifndef UI_CHAT_PANEL_H  // NAME 1 [ui_chat_panel.h]: provisional header name for ui_chat_panel.cpp
#define UI_CHAT_PANEL_H

#include <string>
#include <vector>
#include "sclient.h"

class RenderObjClass;

class UIMeshBttnClass;	// gd_uimesh.h's (the panel's buttons, +0xA4: Add_Button's)


class AvatarPIPClass;		// avatar_pip.h's (the panel's +0x110)
class PlayerOptionsInterface;		// ui_playeropt.h's (the panel's +0xD8)
class FriendsInterface;		// ui_friends.h's (+0xDC)
class GuildInterface;			// ui_guild.cpp's (+0xE0)
class RadioListInterface;		// ui_radio_list.h's (+0xE4)
class RadioAdminInterface;		// ui_radio_admin.h's (+0xE8)
class ChatReplyInterface;		// ui_chat_reply.h's (+0x1E8)
#include "ui_combobox.h"	// ComboboxInterface: the panel's combos (Combo[]; was UIChatComboClass, P-TG4-1)


class OptionFontInterfaceEvent;	class OptionFontInterface;	// ui_option_font.h's (0x56C7B0's sender)

enum { NUM_COMBO = 5 };	// NAME 2 builder: the assert's

#include "ui_chat_panel_base.h"	// ChatPanelUIBase (moved out of this header for ui_chat_window.h)

// The chat window (ChatInt, +0x138): ui_chat_window.h; the split window the panel makes: ui_chat_window_split.h
#include "ui_chat_window_split.h"

// The chat panel (SpaceClientClass +0x127C; 0x268 bytes, constructor 0x561DD0, table 0xAEFF1C)
class ChatPanelInterface : public ChatPanelUIBase	// NAME 5: the client's RTTI (the receiver in MemberCallback<OptionFontInterface, ChatPanelInterface, ...> 0xB7D308 and MemberCallback<ChatWindowInterface, ChatPanelInterface, ...> 0xB7D408)
{
public:
	ChatPanelInterface(SpaceClientClass *client);					// 0x561DD0
	virtual ~ChatPanelInterface();						// 0x562410
	virtual void One_Time();							// 0x5629E0 (the set-up)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x562F50 (the pip set, the chat window and the reply list activated)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x563060 (the combo released, the chat window deactivated)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x5630B0 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Unknown_64();							// 0x563260 (empty)
	virtual bool Process_Input(int key);					// 0x563280  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x563620 (onto the view with its windows and combos)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	protected: virtual void Install_Control_Keys(ControlKeysManager *manager); public:	// 0x56BC10 (FAIL_IF '!manager' l.2309)  // NAME 3 agree qwen+sonnet [manager 2 builder]; was Unknown_70: the FAIL_IF's
	private: virtual void Remove_Control_Keys(ControlKeysManager *manager); public:	// 0x56BD80 (FAIL_IF '!manager' l.2317)	// NAME 5 thunk confirmed [manager 2]; was Set_Control_Keys: override of the NAME 5 virtual; private (EAE)

	void Unknown_563760(int type, const std::string &text);	// 0x563760 (SpaceClientClass's 0x74D990): a chat line logged, kept and shown  // NAME 1 [type, text]: what 0x74D990 passes
	bool Unknown_5638E0(const char *command);						// 0x5638E0: the chat window's slot +0xB8, false without one  // NAME 1 neutral [command 2]: SpaceClientClass 0x745FF0 passes its chat text, 0x5711C0 hands it to Handle_Chat_Command
	void Unknown_563910(unsigned id, bool flag);		// 0x563910 (CLIENT_CHAT_EVENT 165: the sender's game id, 0; the main view: the target, true)  // NAME 1 [id, flag]: what cpacket.cpp passes
	void Unknown_563C50();								// 0x563C50: the pip's target checked
	void Show_Avatar_Name(bool on);						// 0x563DC0 (G_ASSERT '!font' l.710)  // NAME 3 agree qwen+sonnet [on 1 neutral]; was Unknown_563DC0: neutral
	void Unknown_564030(bool on);						// 0x564030  // NAME 1 [on]: neutral
	void Unknown_564150(bool on);						// 0x564150 (FAIL_IFs '!big_robj', '!bigbutframe' ll.782 / 783)  // NAME 1 [on]: neutral
	void Unknown_564400(bool on);						// 0x564400 (FAIL_IFs '!small_robj', '!smallbutframe' ll.798 / 799)  // NAME 1 [on]: neutral
	bool Set_Channel(int channel);					// 0x5646A0: talk on a channel (false, the reason on the chat, when no one is there)  // NAME 3 agree qwen+sonnet [channel 1 neutral]; was Unknown_5646A0: neutral
	bool Unknown_564F50();								// 0x564F50 (0x65DE90 tests its result): +0x1F4 copied to +0x204, 0x5646A0 on the default channel
	void Unknown_565100();								// 0x565100: 0x5646A0 on +0x14C
	void Unknown_565120();								// 0x565120
	void Cycle_Channel(bool back);						// 0x565390: the next (or with back the previous) channel of +0x228 at +0x238  // NAME 3 agree qwen+sonnet [back 1 neutral]; was Unknown_565390: neutral
	const char *Unknown_565BA0();						// 0x565BA0: +0x248's text
	const char *Unknown_565BC0();						// 0x565BC0: the +0x158 name for +0x148 (6..9), else NULL
	const char *Unknown_565C00();						// 0x565C00: the +0x188 name for +0x150 (0..4), else NULL
	void Set_Reply_Target(int index);						// 0x565C40: talk to the +0x188 name 'index' ('To %s:')  // NAME 2 builder [index 2]: names the +0x188 entry 'index' the reply target ('To %s:'); was Unknown_565C40
	void Unknown_565D80(const char *name);				// 0x565D80 (CLIENT_CHAT_EVENT 165: the private sender, first in the +0x188 names)  // NAME 1 [name]: cpacket.cpp's
	void Unknown_5658B0(const char *name);				// 0x5658B0  // NAME 1 [name]: neutral
	void Unknown_565F30(int arg);
	void Set_Window(int window);					// 0x565F60: +0xFC set (ui_radio_main.cpp's 0x5E9910: 2, 3, 9, 10)  // NAME 3 agree qwen+sonnet [window 1 neutral]; was Unknown_565F60: what +0xFC is
	void Unknown_565F80();								// 0x565F80 (every frame): the window +0x108 asks for opened at +0x104
	void Unknown_566AF0();								// 0x566AF0 (every frame): the window +0xFC asks for opened at +0xF8						// 0x565F30 (0x7436A0: Esc, 2)  // NAME 1 [arg]: what 0x7436A0 passes
	void Unknown_567760();								// 0x567760: the reply list's pick
	private: void Set_Default_Channel(int channel); public:					// 0x567930: the default channel, saved in 'Chat_Default_Channel'  // NAME 5 thunk probable [channel 1]
	void Unknown_567520();								// 0x567520: empty, no caller in the client  // NAME 1 neutral: what it was for is unknown
	bool Unknown_567540(int arg);						// 0x567540: the reply list over the +0x188 names ("Unable to reply")  // NAME 1 [arg]: neutral
	bool Unknown_567970();								// 0x567970: +0x1E8 is active
	void Unknown_5679A0(int event, const std::string &channel, const std::string &name, bool flag);	// 0x5679A0 (CLIENT_CHAT_EVENT 165, events 7, 8, 9, 23, 24)  // NAME 1 [event, channel, name, flag]: cpacket.cpp's
	void On_Chat_Error(int code);						// 0x567DF0 (CLIENT_CHAT_ERROR 166 on entering a channel: the error code, or 2)  // NAME 3 agree qwen+sonnet [code 1 neutral]; was Unknown_567DF0: cpacket.cpp's
	void Unknown_5680B0(const std::string &name);		// 0x5680B0: +0x214 set, +0x224 cleared, combo 0 rebuilt  // NAME 1 [name]: neutral
	std::string Unknown_5682C0();						// 0x5682C0: +0x214
	std::string Unknown_568440();						// 0x568440: +0x204
	void Unknown_5685C0();								// 0x5685C0: the +0xF8 window released
	void Unknown_568690(); RefCountPtr<ChatPanelUIBase> Get_Options_Window() { return(OptionsWindow); }	// 0x568690: the +0x104 window released; 0x694AA0 (inline, out of line in pdaint.cpp's object): +0x104  // NAME 2 builder [Get_Options_Window, Unknown_568690 1]; was Unknown_694AA0: the thunk slot 0x40D012 misses it
	int Unknown_5688E0(const char **list);				// 0x5688E0: the count of a NULL-terminated list  // NAME 1 neutral [list 1]: the callers pass the static string tables (was void **)
	void Unknown_568910();								// 0x568910: the combo released
	void Unknown_568950();								// 0x568950: the five combos rebuilt, the combo released
	void Unknown_5689D0(int index);						// 0x5689D0  // NAME 1 [index]: neutral
	void Unknown_5698F0(int id);						// 0x5698F0 (FAIL_IF '(index < 0) || (index >= NUM_COMBO)' l.1980)  // NAME 1 [id]: neutral
	void Unknown_569A00();								// 0x569A00 (slot +0x68's key 15: the options combo)
	void Send_Chat_Requests();								// 0x56B700: the chat requests sent ('RestrictedStatus'), once	// NAME 3 agree qwen+sonnet; was Unknown_56B700
	void Set_Lag_Flag(bool on);						// 0x56BA40 (SpaceClientClass's Do_Frame, when the lag changes)  // NAME 2 builder [on 2]: the lag flag Do_Frame passes when it changes; was Unknown_56BA40
	bool Unknown_56BA80();								// 0x56BA80
	void Show_Message_Button(bool show, const char *text);	// 0x56BAA0 (FAIL_IF '!font' l.2297; 0x74E710: 1 and the message)	// NAME 5 thunk probable [show 1, text 1]; was Unknown_56BAA0
	void Unknown_56BEF0();								// 0x56BEF0 (FAIL_IF '!sclient' l.2326): talk to the main view's target
	void Unknown_56C0C0();								// 0x56C0C0 (G_ASSERT 'false' l.2377: 'DefaultChatWindow')
	void Set_Chat_Window(int window);					// 0x56C180  // NAME 3 agree qwen+sonnet [window 1 neutral]; was Unknown_56C180: neutral
	void Unknown_56C6A0();								// 0x56C6A0: the chat window's handler removed, the window released
	void Unknown_56C7E0();								// 0x56C7E0 (request 12: the chat font settings)
	void Unknown_56C730(ChatWindowInterfaceEvent *event, ChatWindowInterface *chat_int);	// 0x56C730: the chat window's event handler (FAIL_IF 'chat_int != ChatInt.Peek()' l.2441)  // NAME 2 builder [chat_int]: the FAIL_IF's; NAME 1 [event]: neutral
	void Unknown_56C7B0(OptionFontInterfaceEvent *event, OptionFontInterface *sender);	// 0x56C7B0: the +0xF8 window's event handler (the chat window's 0x571430; the sender's type is the callback's RTTI 0xB7D308)  // NAME 1 [event, sender]: neutral

	RefCountPtr<RenderObjClass> UnknownA0;										// +0xA0
	UIMeshBttnClass *Buttons[7];						// +0xA4 (the constructor clears all seven)	// NAME 3 agree qwen+sonnet; was UnknownA4
	RefCountPtr<ComboboxInterface> Combos[NUM_COMBO];				// +0xC0 (NUM_COMBO, the assert's)  // NAME 3 agree qwen+sonnet; was Combo: the assert's NUM_COMBO
	RefCountPtr<ComboboxInterface> ActiveCombo;				// +0xD4: the combo shown (0x5698F0)	// NAME 3 agree qwen+sonnet; was UnknownD4
	PlayerOptionsInterface *UnknownD8;									// +0xD8 (the +0xF8 window's parts: 0x5685C0 clears +0xD8..+0xEC)
	FriendsInterface *UnknownDC;									// +0xDC  // NAME 2 builder
	GuildInterface *UnknownE0;									// +0xE0  // NAME 2 builder
	RadioListInterface *UnknownE4;									// +0xE4  // NAME 2 builder
	RadioAdminInterface *UnknownE8;									// +0xE8  // NAME 2 builder
	ChatPanelUIBase *UnknownEC;							// +0xEC  // NAME 1 neutral: the window last opened, UnknownF8.Peek() or OptionsWindow.Peek() (was void *)
	RefCountPtr<InterfaceMemberClass> UnknownF0;							// +0xF0  // NAME 2 builder
	bool UnknownF4;										// +0xF4
	RefCountPtr<ChatPanelUIBase> UnknownF8;		// +0xF8
	RefCountPtr<ChatPanelUIBase> Get_UnknownF8() { return(UnknownF8); }	// 0x739690 (out of line in cpacket.cpp's object, after FIND_MEMBER 83, the first caller)  // NAME 1: neutral (D10): the member it returns
	int UnknownFC;										// +0xFC
	int Unknown100;										// +0x100
	RefCountPtr<ChatPanelUIBase> OptionsWindow;		// +0x104 (0x565F80: the window requested through +0x108)	// NAME 3 agree qwen+sonnet; was Unknown104
	int Unknown108;										// +0x108
	bool Unknown10C;									// +0x10C
	bool Unknown10D;									// +0x10D (an event handler registered on +0xF8)
	AvatarPIPClass *AvatarPip;							// +0x110	// NAME 3 agree qwen+sonnet; was Unknown110
	RefCountPtr<RenderObjClass> Unknown114;							// +0x114 (slot +0x184)
	unsigned Unknown118;								// +0x118 (a game id)
	int Unknown11C;										// +0x11C
	bool Unknown120;									// +0x120 (constructor: true)
	std::string AvatarName;								// +0x124	// NAME 3 agree qwen+sonnet; was Unknown124
	int Unknown134;										// +0x134 (the chat window's kind, 'DefaultChatWindow')
	RefCountPtr<ChatWindowInterface> ChatInt;				// +0x138  // NAME 5 assert: ui_chat_panel.cpp l.2441
	ChatHistoryManager *ChatHistory;							// +0x13C	// NAME 3 agree qwen+sonnet; was Unknown13C
	ChatGadgetClass *ChatGadget;							// +0x140	// NAME 3 agree qwen+sonnet; was Unknown140
	int DefaultChannel;										// +0x144 (the default channel)	// NAME 3 agree qwen+sonnet; was Unknown144
	int Unknown148;										// +0x148
	int Unknown14C;										// +0x14C (constructor: 6)
	int Unknown150;										// +0x150
	bool Unknown154;									// +0x154
	std::string Unknown158[3];							// +0x158
	std::string ReplyNames[5];							// +0x188	// NAME 3 agree qwen+sonnet; was Unknown188
	std::string Unknown1D8;								// +0x1D8
	RefCountPtr<ChatReplyInterface> ReplyList;							// +0x1E8 (a RefCountPtr<ChatReplyInterface>, not <InterfaceMemberClass>: the panel's Create_NEW 0x56CDD0 is the ChatReplyInterface friend, thunk order 0.0012, N24 2026-12-05)	// NAME 3 agree qwen+sonnet; was Unknown1E8
	int ReplyListMode;										// +0x1EC	// NAME 3 agree qwen+sonnet; was Unknown1EC
	bool Unknown1F0;									// +0x1F0
	std::string Unknown1F4;								// +0x1F4
	std::string Unknown204;								// +0x204
	std::string PrivateChannelName;								// +0x214	// NAME 3 agree qwen+sonnet; was Unknown214
	bool Unknown224;									// +0x224
	bool Is_Request_Pending() { return(RequestPending); }	// (inline: ui_radio_join.cpp's and ui_radio_main.cpp's tests)  // NAME 2 builder: what it returns (the file-static helpers' agreed name)
	void Set_Request_Pending(bool on) { RequestPending = on; }	// (inline: ui_radio_main.cpp's 0x5EA370 spends one unit at its closing store, the client's inline decisions without a dead comparison; the setter of Is_Request_Pending)  // NAME 2 builder [on 2]: what it sets, after Is_Request_Pending
	bool RequestPending;									// +0x225	// NAME 3 agree qwen+sonnet; was Unknown225
	bool Unknown226;									// +0x226
	bool ChatRequestsSent;									// +0x227	// NAME 3 agree qwen+sonnet; was Unknown227
	std::vector<std::string> ChannelList;				// +0x228 (0x565120: the channels offered, +0x214 last)	// NAME 3 agree qwen+sonnet; was Unknown228
	std::string CurrentChannelName;								// +0x238	// NAME 3 agree qwen+sonnet; was Unknown238
	std::string Unknown248;								// +0x248
	RefCountPtr<RenderObjClass> LagLight;							// +0x258 (slot +0x184)	// NAME 3 agree qwen+sonnet; was Unknown258
	bool LagFlag;									// +0x25C (the lag flag: 0x56BA40 / 0x56BA80)	// NAME 3 agree qwen+sonnet; was Unknown25C
	float Unknown260;									// +0x260 (the lag light's blink time, 0x5630B0)
	bool MessageShown;							// +0x264 (sclient.cpp's getter)  // NAME 3 agree qwen+sonnet; was MessageButtonShowing: its getter's
	bool Is_Message_Button_Showing() { return(MessageShown); }	// (sclient.cpp 0x74FEC0's FAIL_IF names it)  // NAME 2 builder: the FAIL_IF's
	bool Unknown265;									// +0x265
	bool Unknown266;									// +0x266
	bool Unknown267;									// +0x267
};

extern char *Unknown_BA8C20;	// 0xBA8C20 (ui_chat_panel.cpp): 'General'  // NAME 1 [Unknown_BA8C20]: neutral (D10)
extern char *Unknown_BA8C24;	// 0xBA8C24: 'Out of Context'  // NAME 1 [Unknown_BA8C24]: neutral (D10)
extern char *Unknown_BA8C28;	// 0xBA8C28: 'Market'  // NAME 1 [Unknown_BA8C28]: neutral (D10)
extern char *Unknown_BA8C2C;	// 0xBA8C2C: 'New Players'  // NAME 1 [Unknown_BA8C2C]: neutral (D10)
extern char *Unknown_BA8C30;	// 0xBA8C30: 'Terran'  // NAME 1 [Unknown_BA8C30]: neutral (D10)
extern char *Unknown_BA8C34;	// 0xBA8C34: 'Jenquai'  // NAME 1 [Unknown_BA8C34]: neutral (D10)
extern char *Unknown_BA8C38;	// 0xBA8C38: 'Progen'  // NAME 1 [Unknown_BA8C38]: neutral (D10)
extern char *Unknown_BA8C3C;	// 0xBA8C3C: 'Explorers'  // NAME 1 [Unknown_BA8C3C]: neutral (D10)
extern char *Unknown_BA8C40;	// 0xBA8C40: 'Warriors'  // NAME 1 [Unknown_BA8C40]: neutral (D10)
extern char *Unknown_BA8C44;	// 0xBA8C44: 'Tradesmen'  // NAME 1 [Unknown_BA8C44]: neutral (D10)
extern char *Unknown_BA8C48;	// 0xBA8C48: 'Sentinels'  // NAME 1 [Unknown_BA8C48]: neutral (D10)
extern char *Unknown_BA8C4C;	// 0xBA8C4C: 'Defenders'  // NAME 1 [Unknown_BA8C4C]: neutral (D10)
extern char *Unknown_BA8C50;	// 0xBA8C50: 'Enforcers'  // NAME 1 [Unknown_BA8C50]: neutral (D10)

#endif
