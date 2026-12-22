#include "unknown_67d430.h"
#include "option.h"
#include <string.h>

ChatHistoryManager::ChatHistoryManager(unsigned int capacity)
{
	Level = 0;
	Capacity = capacity < 1 ? 1 : capacity;
	Count = 0;
	Entries = NULL;
	memset(Colors, -1, sizeof(Colors));
	Entries = new ChatHistoryClass[capacity];
}

ChatHistoryManager::~ChatHistoryManager()
{
	delete [] Entries;
	Entries = NULL;
}

void ChatHistoryManager::Set_Level(int level)
{
	Level = level;
	int max = level - 1;
	Colors[0] = max > 1 ? 1 : max;
	Colors[1] = max > 1 ? 1 : max;
	Colors[2] = max > 0 ? 0 : max;
	Colors[3] = max > 0 ? 0 : max;
	Colors[4] = max > 0 ? 0 : max;
	Colors[5] = max > 1 ? 1 : max;
	Colors[6] = max > 1 ? 1 : max;
	Colors[7] = max > 0 ? 0 : max;
	Colors[8] = max > 0 ? 0 : max;
	Colors[9] = max > 0 ? 0 : max;
	Colors[10] = max > 0 ? 0 : max;
	Colors[11] = max > 0 ? 0 : max;
	Colors[12] = max > 0 ? 0 : max;
	Colors[14] = max > 0 ? 0 : max;
	Colors[15] = max > 0 ? 0 : max;
	Colors[13] = max > 0 ? 0 : max;
	Colors[16] = max > 0 ? 0 : max;
	Colors[17] = max > 2 ? 2 : max;
	Colors[18] = max > 2 ? 2 : max;
	Colors[19] = max > 2 ? 2 : max;
	Colors[20] = max > 1 ? 1 : max;
	Colors[21] = max > 2 ? 2 : max;
	Colors[22] = max > 1 ? 1 : max;
	Colors[23] = max > 3 ? 3 : max;
}

ChatHistoryClass &ChatHistoryManager::Unknown_67D780(int type, const std::string &text)
{
	unsigned int index = Count++ % Capacity;
	ChatHistoryClass &entry = Entries[index];	// NAME 2 builder
	entry.Type = type;
	entry.Text = text;
	return Entries[index];
}

const ChatHistoryClass &ChatHistoryManager::Get_Oldest_Line(unsigned int index, int *color) const
{
	static ChatHistoryClass empty;	// NAME 2 builder; was null_entry: order-fit, 45 names tried; both functions' .bss keys fit with it; the line of an index past the end
	int &out = color ? *color : *(int *)&color;
	unsigned int count = Capacity < Count ? Capacity : Count;
	if (index >= count) {
		out = -1;
		return empty;
	}
	if (Count >= Capacity) {
		index += Count - Capacity;
	}
	const ChatHistoryClass *entry = &Entries[index % Capacity];	// NAME 2 builder
	out = Unknown_67DB40(entry->Get_Type());
	return *entry;
}

const ChatHistoryClass &ChatHistoryManager::Get_Newest_Line(unsigned int index, int *color) const
{
	static ChatHistoryClass empty;	// NAME 2 builder; was null_entry: order-fit, 45 names tried; both functions' .bss keys fit with it; the line of an index past the end
	int &out = color ? *color : *(int *)&color;
	unsigned int count = Capacity < Count ? Capacity : Count;
	if (index >= count) {
		out = -1;
		return empty;
	}
	const ChatHistoryClass *entry = &Entries[(Count - index - 1) % Capacity];	// NAME 2 builder
	out = Unknown_67DB40(entry->Get_Type());
	return *entry;
}

int ChatHistoryManager::Unknown_67DB40(int type) const
{
	switch (type) {
		case 2:		if (!OptionManagerClass::Instance->Get_Bool("Channel_Broadcast")) return -1;	break;
		case 7:		if (!OptionManagerClass::Instance->Get_Bool("Channel_Local")) return -1;		break;
		case 4:		if (!OptionManagerClass::Instance->Get_Bool("Channel_Group")) return -1;		break;
		case 8:		if (!OptionManagerClass::Instance->Get_Bool("Channel_Guild")) return -1;		break;
		case 3:		if (!OptionManagerClass::Instance->Get_Bool("Chat_Tell")) return -1;			break;
		case 6:		if (!OptionManagerClass::Instance->Get_Bool("Chat_Tips")) return -1;			break;
		case 5:		if (!OptionManagerClass::Instance->Get_Bool("Chat_NPC")) return -1;			break;
		case 21:	if (!OptionManagerClass::Instance->Get_Bool("Chat_Warnings")) return -1;		break;
		case 22:	if (!OptionManagerClass::Instance->Get_Bool("Chat_Attention")) return -1;		break;
		case 17:	if (!OptionManagerClass::Instance->Get_Bool("Chat_Errors_IC")) return -1;		break;
		case 0:		if (!OptionManagerClass::Instance->Get_Bool("Chat_Status_IC")) return -1;		break;
	}
	return Colors[type];
}

/*
**	Reconstruction notes (client.exe, the object 0x67D430-0x67DC6F).
**	PLACEMENT: provisional (D137): a string, assert or link map naming the object. Its bounds are firm: every object that
**	includes <string> ends its code with the same 32-byte guarded initialiser of std::ctype<unsigned short>::id ($E<n>,
**	guard 0xC416FC), and those stand at 0x67D400 (charview.cpp's last), 0x67DC50 (this object's last), 0x681270
**	(chat_window.cpp's last) and 0x6831B0 (chat_window_history.cpp's last). It links between charview.obj and
**	chat_window.obj (app\client, in name order), so its real name sorts between those two.
**
**	Only ui_chat_window.cpp's functions call it: 0x5629E0 (constructor), 0x562440 (destructor), 0x56FD30 (0x67D660),
**	0x563760 (0x67D780).
**
**	The 0x67D980, 0x67DA60 and 0x67DB40 markers report PREFIX: function_starts lacks the atexit thunks 0x67DA40 and 0x67DB20
**	and the initialiser 0x67DC50, which follow them. Their own bytes are the client's.
*/
