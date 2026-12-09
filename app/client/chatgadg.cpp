// Earth & Beyond client (reconstruction): app\client\chatgadg.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <string>

#include "chatgadg.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "avatar.h"
#include "ui_chat_panel.h"
#include "control_keys_manager.h"
#include "..\common\stredit.h"
#include "..\kernel\kernel.h"
#include "..\audio\soundlib.h"
#include "..\packets\pkclientchat.h"
#include "..\packets\pkchatstream.h"
#include "shared/auxdata/auxdata.h"
#include "..\shared\auxdata\delta_string.h"
#include "..\shared\g_assert.h"
#include "ini.h"
#include "..\shared\auth_product.h"
#include "..\..\libs\wwonline\wlib\unknown_8b4560.h"

#define NUM_QUICK_MESSAGES 9	// the FAIL_IFs' constant (the keys 'Save / Send Quick Message 1..9')
#include "textgadg.h"
// The 'chatgadg' module's control keys (ControlKeysManager): the dynamic initialiser 0x65BEA0, atexit 0x65BF60
static std::string ModuleName("chatgadg");	// 0xBE5E78  // NAME 3 agree qwen+sonnet: neutral (D10): what it holds

// 0x65BFD0
ChatGadgetClass::ChatGadgetClass(ClientClass *client) :
	TextGadgetClass(0xFF, Unknown_B08CA8, NULL),
	Client(client),
	HistoryNext(0),
	HistoryIndex(0),
	Unknown7C(false)
{
	static bool first = true;
	if (first) {
		first = false;
		ControlKeysRegistry::Register_Key(ModuleName, "Channel Message", 0);
		ControlKeysRegistry::Register_Key(ModuleName, "Radio Message", 1);
		ControlKeysRegistry::Register_Key(ModuleName, "Group Message", 2);
		ControlKeysRegistry::Register_Key(ModuleName, "Guild Message", 3);
		ControlKeysRegistry::Register_Key(ModuleName, "Local Message", 4);
		ControlKeysRegistry::Register_Key(ModuleName, "Sector Message", 5);
		ControlKeysRegistry::Register_Key(ModuleName, "Command Message", 6);
		ControlKeysRegistry::Register_Key(ModuleName, "Target Message", 7);
		ControlKeysRegistry::Register_Key(ModuleName, "Reply Last Message", 8);
		ControlKeysRegistry::Register_Key(ModuleName, "Reply Menu", 9);
		ControlKeysRegistry::Register_Key(ModuleName, "Target Position", 10);
		ControlKeysRegistry::Register_Key(ModuleName, "Player Position", 11);
		int i = 0;
		while (i < NUM_QUICK_MESSAGES) {
			char name[64];
			sprintf(name, "Save Quick Message %d", i + 1);
			ControlKeysRegistry::Register_Key(ModuleName, name, i + 12);
			sprintf(name, "Send Quick Message %d", i + 1);
			ControlKeysRegistry::Register_Key(ModuleName, name, i + 21);
			i++;
		}
	}
	memset(History, 0, sizeof(History));
	ChatINI = new INIClass;
	ChatINI->Load("chat.ini");
}

// 0x65C970 (deleting 0x65C940)
ChatGadgetClass::~ChatGadgetClass()
{
	delete ChatINI;
	for (int i = 0; i < 10; i++) {
		if (History[i] != NULL) {
			delete History[i];
		}
	}
}

// 0x65CA10
bool ChatGadgetClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	if (sclient->LoadingView != NULL && sclient->LoadingView->IsLoading) {
		return(true);
	}
	if (!(mask & KEYBOARD)) {
		return(false);
	}
	if (!Active) {
		if (Unknown_65DE90(event)) {
			GadgetClass::Action(event, x, y, mask);
			return(true);
		}
		return(false);
	}
	if (!event->Is_Up()) {
		switch (event->Key) {
			case 9:
				if (sclient != NULL && sclient->ChatPanel.Peek() != NULL) {
					ChatPanelInterface *chatpanel = sclient->ChatPanel.Peek();
					chatpanel->Unknown_565120();
					if (event->Is_Shift()) {
						chatpanel->Cycle_Channel(true);
					} else {
						chatpanel->Cycle_Channel(false);
					}
				}
				break;
			case 0x0D:
				Unknown_65CCD0();
				break;
			case 0x1B:
				Activate(false);
				Edit->Clear();
				break;
			case 0x28:
				if (History[HistoryIndex] != NULL) {
					do {
						if (++HistoryIndex >= 10) {
							HistoryIndex = 0;
						}
					} while (History[HistoryIndex] == NULL);
					Edit->Clear();
					Edit->Insert(History[HistoryIndex]);
					Dirty = true;
					Unknown7C = true;
				}
				break;
			case 0x26:
				if (History[HistoryIndex] != NULL) {
					if (Unknown7C) {
						do {
							if (--HistoryIndex < 0) {
								HistoryIndex = 9;
							}
						} while (History[HistoryIndex] == NULL);
					}
					Edit->Clear();
					Edit->Insert(History[HistoryIndex]);
					Dirty = true;
					Unknown7C = true;
				}
				break;
			default:
				if (Edit->Process_Key(event)) {
					SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
					Dirty = true;
				} else {
					Unknown_65DE90(event);
				}
				break;
		}
	}
	GadgetClass::Action(event, x, y, mask);
	return(true);
}





















































































































































// 0x65CCD0
void ChatGadgetClass::Unknown_65CCD0()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return;
	ChatPanelInterface *chatpanel = sclient->ChatPanel.Peek();
	int channel = 0;
	if (chatpanel != NULL) {
		channel = chatpanel->Unknown148;
	}
	char *text = Edit->Get_String();
	if (text != NULL) {
		if (*text != 0) {


			if (*text != '/' || !Client->Handle_Command(text)) {
				switch (channel) {
					case 6:
					case 7:
					case 8:
					case 9:
						{
							AvatarClass *avatar = (AvatarClass *)sclient->Unknown_74C840(Client->Get_Avatar_ID());
							if (avatar != NULL) {
								avatar->Say_Text(text);
								ClientChatRequestPacketClass packet(1, Client->Get_Player_ID());	// NAME 2 builder
								packet.Unknown14 = std::string(chatpanel->Unknown_565BA0());
								packet.Unknown_878D90((ChatEditStream *)avatar->Get_Chat_Stream());
								packet.Unknown34 = std::string(text);
								Client->Send_Packet(&packet);
							} else {
								ClientChatRequestPacketClass packet(1, Client->Get_Player_ID());	// NAME 2 builder
								packet.Unknown14 = std::string(chatpanel->Unknown_565BA0());
								packet.Unknown34 = std::string(text);
								Client->Send_Packet(&packet);
							}
							if (*text != '/') {
								Client->As_Space_Client()->Print(0x10, "To %s: %s", chatpanel->Unknown_565BA0(), text);
							}
						}
						break;
					case 1:
						if (sclient->Is_In_Space()) {
							AvatarClass *avatar = sclient->Unknown_74C840(Client->Get_Avatar_ID());
							if (avatar != NULL) {
								((AvatarClass *)avatar)->Say_Text(text);
								
								Client->Send_Packet(&ChatstreamPacketClass(Client->Get_Avatar_ID(), (ChatEditStream *)avatar->Get_Chat_Stream(), 1, NULL));
								if (avatar->Get_Chat_Stream()->Has_Text()) {
									char line[512] = "";
									avatar->Get_Chat_Stream()->Get_Text(line);
									
									Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), line, CLIENT_CHAT_TO_LOCAL_AREA, NULL));
								}
							}
						} else {
							
							Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), text, CLIENT_CHAT_TO_LOCAL_AREA, NULL));
						}
						break;
					case 0:
						if (sclient->Is_In_Space()) {
							AvatarClass *avatar = sclient->Unknown_74C840(Client->Get_Avatar_ID());
							if (avatar != NULL) {
								((AvatarClass *)avatar)->Say_Text(text);
								
								Client->Send_Packet(&ChatstreamPacketClass(Client->Get_Avatar_ID(), (ChatEditStream *)avatar->Get_Chat_Stream(), 1, NULL));
								if (avatar->Get_Chat_Stream()->Has_Text()) {
									char line[512] = "";
									avatar->Get_Chat_Stream()->Get_Text(line);
									
									Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), line, CLIENT_CHAT_TO_ENTIRE_SECTOR, NULL));
								}
							}
						} else {
							
							Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), text, CLIENT_CHAT_TO_ENTIRE_SECTOR, NULL));
						}
						break;
					case 4:
						if (!strcmp(chatpanel->Unknown_5682C0().c_str(), "")) {
							sclient->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not subscribed to any channels.", 0);
						} else {
							ClientChatRequestPacketClass packet(0, Client->Get_Player_ID());	// NAME 2 builder
							packet.Unknown24 = chatpanel->Unknown_5682C0();
							packet.Unknown34 = std::string(text);
							Client->Send_Packet(&packet);
						}
						break;
					case 5:
						if (!strcmp(chatpanel->Unknown_568440().c_str(), "")) {
							sclient->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not monitoring any public channels.", 0);
						} else {
							ClientChatRequestPacketClass packet(0, Client->Get_Player_ID());	// NAME 2 builder
							packet.Unknown24 = chatpanel->Unknown_568440();
							packet.Unknown34 = std::string(text);
							Client->Send_Packet(&packet);
						}
						break;
					case 3:
						if (Client->As_Space_Client()->Is_In_Group()) {
							
							Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), text, CLIENT_CHAT_TO_GROUP, NULL));
						} else {
							Client->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not in a group.", 0);
						}
						break;
					case 2:
						if (Client->As_Space_Client()->Is_Guilded()) {
							
							Client->Send_Packet(&ClientChatPacketClass(Client->Get_Avatar_ID(), text, CLIENT_CHAT_TO_GUILD, NULL));
						} else {
							Client->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not in a guild.", 0);
						}
						break;
				}
			}
			if (History[HistoryIndex] == NULL || strcmp(History[HistoryIndex], text) != 0) {
				if (History[HistoryNext] != NULL) {
					delete History[HistoryNext];
				}
				History[HistoryNext] = text;
				HistoryIndex = HistoryNext;
				if (++HistoryNext == 10) {
					HistoryNext = 0;
				}
			} else { delete text; }
		} else {
			delete text;
		}
	}
	Unknown7C = false;
	Activate(false);
	Edit->Clear();
}





























// 0x65DE90  // NOT EXACT: shape (residue 47, N31 2026-12-02): the client keeps the activation block in line in case 1 (je to the shared return); VC6 puts ours after the default's last goto
bool ChatGadgetClass::Unknown_65DE90(KernelEventClass *event)
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return(false);
	int key = ControlKeysRegistry::Get_Key_Id(sclient, ModuleName, *(ControlKeyValueStruct *)event);  // NAME 2 builder
	if (key == -1) {
		return(false);
	}
	ChatPanelInterface *chatpanel = sclient->ChatPanel.Peek();
	switch (key) {
		case 0:
			if (Active) break;
			Edit->Clear();
			if (chatpanel == NULL) break;
			if (!chatpanel->Unknown_564F50()) break;
			goto activate;
		case 1:
			if (chatpanel == NULL || !chatpanel->Set_Channel(4)) break;
		activate:
			if (!Active) {
				SoundLibrary::Play_2D_Sound("message_1.wav", 2);
				Activate(true);
			}
			Dirty = true;
			break;
		case 2:
			if (chatpanel == NULL) break;
			if (!chatpanel->Set_Channel(3)) break;
			goto activate;
		case 3:
			if (chatpanel == NULL) break;
			if (!chatpanel->Set_Channel(2)) break;
			goto activate;
		case 4:
			if (chatpanel != NULL) {
				chatpanel->Set_Channel(1);
			}
			goto activate;
		case 6:
			if (Active) break;
			Edit->Insert("/"); TextChanged = true;
			goto activate;
		case 7:
			if (Reply_To_Target()) goto activate;
		case 5:
			if (chatpanel != NULL) {
				chatpanel->Set_Channel(0);
			}
			goto activate;
		case 8:
			if (chatpanel == NULL) break;
			if (!chatpanel->Set_Channel(9)) break;
			goto activate;
		case 9:
			if (chatpanel == NULL) break;
			chatpanel->Unknown_567540(1);
			break;
		case 10:
			Insert_Target_Position();
			if (!Active) Unknown_65CCD0();
			break;
		case 11:
			Insert_Position();
			if (!Active) Unknown_65CCD0();
			break;
		default:
			if (key >= 0x15 && key <= 0x1D) {
				if (Unknown_65E3E0(key - 0x14)) {
					if (!Active) {
						Unknown_65CCD0();
						break;
					}
					Dirty = true;
				}
				break;
			}
			if (key < 0x0C || key > 0x14) {
				return(false);
			}
			if (Active) {
				Unknown_65E250(key - 0x0B);
				break;
			}
			Unknown_65E3E0(key - 0x0B);
			TextChanged = true;
			goto activate;
	}
	return(true);
}


















































// 0x65E250
bool ChatGadgetClass::Unknown_65E250(int index)
{
	FAIL_IF(index < 1) return(false);
	FAIL_IF(index > NUM_QUICK_MESSAGES) return(false);

	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return(false);
	char message[0x100];
	char text[0x100];
	struct {	// the client's frame holds the two side by side, the section first  // NAME 1: neutral (D10)
		char section[0x18];
		char entry[0x20];
	} key;
	sprintf(key.entry, "MSG_%d", index);
	Edit->Get_String(0x100, text);
	Unknown_8B44E0(sclient->Ticket.Character_ID, key.section);
	ChatINI->Put_String(key.section, key.entry, text);
	ChatINI->Save("chat.ini");
	sprintf(message, "Quick message %s has been saved in %s.", key.entry, "chat.ini");
	sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, message, 0);
	return(true);
}





// 0x65E3E0
bool ChatGadgetClass::Unknown_65E3E0(int index)
{
	FAIL_IF(index < 1) return(false);
	FAIL_IF(index > NUM_QUICK_MESSAGES) return(false);

	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return(false);
	char text[0x100];
	char section[0x18];
	char entry[0x14];
	sprintf(entry, "MSG_%d", index);
	Unknown_8B44E0(sclient->Ticket.Character_ID, section);
	ChatINI->Get_String(section, entry, "", text, 0x100);
	Edit->Insert(text);
	return(true);
}

// 0x65E520
bool ChatGadgetClass::Insert_Position()
{
	ClientObjectClass *avatar = Client->Get_Avatar();
	if (avatar != NULL) {
		Matrix3D transform = avatar->Unknown_28(true); Vector3 position = transform.Get_Translation();
		char text[0x100];
		sprintf(text, "Position (%1.2f, %1.2f, %1.2f) ", position.X * 0.001f, position.Y * 0.001f, position.Z * 0.001f);
		Edit->Insert(text);
		Dirty = true;
		return(true);
	}
	return(false);
}

// 0x65E5E0
bool ChatGadgetClass::Insert_Target_Position()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	ClientObjectClass *target;
	if (sclient != NULL && sclient->MainView != NULL && (target = sclient->MainView->Get_Target_Object()) != NULL) {
		char text[0x100];
		text[0] = 0;
		if (target->AuxData != NULL) {

			const DeltaString *name = Find_Valid<DeltaString>(target->AuxData, "Name");	// NAME 2 builder: the target's set Name field
			const char *string = name->String;

			if (string != NULL && *string != 0) {
				sprintf(text, "Target '%s' at ", string);
			}
		}
		if (text[0] == 0) {
			sprintf(text, "Target at ");
		}
		Matrix3D transform = target->Unknown_28(true); Vector3 position = transform.Get_Translation();
		sprintf(text + strlen(text), "(%1.2f, %1.2f, %1.2f) ", position.X * 0.001f, position.Y * 0.001f, position.Z * 0.001f);
		Edit->Insert(text);
		Dirty = true;
		return(true);
	}
	Edit->Insert("No target.");
	Dirty = true;
	return(true);
}

// 0x65E7C0
void ChatGadgetClass::Unknown_65E7C0(bool is_reply)
{
	if (!Active) {
		if (is_reply && !Reply_To_Target()) {
			return;
		}
		Activate(true);
		Dirty = true;
		Edit->Clear();
	}
}











// 0x65E840
bool ChatGadgetClass::Reply_To_Target()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return(false);

	ChatPanelInterface *chatpanel = sclient->ChatPanel.Peek();
	FAIL_IF(!chatpanel) return(false);
	ClientObjectClass *target;
	if (sclient->MainView != NULL && (target = sclient->MainView->Get_Target_Object()) != NULL && target->Unknown_6F5A40() && target->AuxData != NULL) {

		const DeltaString *owner = Find_Valid<DeltaString>(target->AuxData, "Owner");	// NAME 2 builder: the target's set Owner field
		const char *string = owner->String;

		if (string != NULL && *string != 0) {
			std::string name(string);
			unsigned int start = name.find('[');
			unsigned int end = name.find(']');
			if (start != std::string::npos && end != std::string::npos) {
				name.erase(start, end + 2);
			}
			chatpanel->Unknown_5658B0(name.c_str());
			return(true);
		}
	}
	chatpanel->Set_Channel(1);
	return(false);
}



























// 0x65EBF0
void ChatGadgetClass::Unknown_65EBF0(char *print, int s_size, int &cursorpos, bool &insert)
{
	G_ASSERT(s_size > 10);
	G_ASSERT(print);
	Unknown_6AA340(print, s_size, &cursorpos, &insert, "", false);
}

/*
**	Reconstruction notes (ChatGadg.cpp, client 0x65BEA0-0x65ECCF; __FILE__ 0xB8C8A8 'e:\build\beta\G\app\Client\ChatGadg.cpp',
**	asserts on the client's lines 310-784, D25: blank lines keep them there).
**
**	ChatGadgetClass is the chat panel's text entry (ui_chat_panel.cpp makes it at the panel's +0x140; the chat window
**	gets it as its gadget 7). Idle, slot +0x2C hands the keys to the 'chatgadg' module's control keys (0x65DE90: the
**	channel keys open the entry on a channel, the command key types '/', the positions and the quick messages insert
**	text); active, enter sends the line (0x65CCD0) on the chat panel's channel +0x148: 0 / 1 a chat (or with
**	0x744B60 an emote through the avatar's chat stream), 2 guild, 3 group, 4 / 5 the channel requests, 6-9 a private
**	message to the panel's +0x248 name. A line not like the last one goes into the ten-line history.
**	The switch cases sit in the client's code order (6-9, 1, 0, 4, 5, 3, 2; 0x65DE90's 0-4, 6, 7, 5, 8-11).
**	NUM_QUICK_MESSAGES is 9 (the FAIL_IFs' constant; the keys 'Save / Send Quick Message 1..9').
*/
