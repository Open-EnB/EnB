#include "chat_window_history.h"
#include "..\shared\g_assert.h"
#include <string.h>

ChatWindowHistory::ChatWindowHistory(int unknown) :
	Splitter(RefCountPtr<Font32Bit>(), NULL, 0.0f, 0),
	Unknown44(unknown),
	MaxLines(0),
	ScrollOffset(0),
	VisibleLines(0),
	Unknown54(0x7FFFFF),
	Unknown58(0),
	PageMode(false)
{
	History.size(); History.size();	// device (D302): dead-read x2, holds 0x6812C0 (DV2 2026-12-09: without them 0x6812C0 is lost, ChatLineData's constructor inlined differently; 0x42CAB0 and 0x42D120 gained as shared copies)
	NullLine = Create_NEW(new ChatLineData(-1, "", Vector3(0.0f, 0.0f, 0.0f), true, true));
	NullLine->Null = true;
	Splitter.Set_Trim_Lines(false);
	Splitter.Set_Escaped_New_Lines(false);
}

ChatWindowHistory::~ChatWindowHistory()
{
	History.clear();
	ScrollOffset = 0;
	VisibleLines = 0;
}

void ChatWindowHistory::Set_Font(const RefCountPtr<Font32Bit> &font)
{
	Splitter.Set_Font(font);
	Unknown_681DB0();
	Unknown_6818C0();
}

bool ChatWindowHistory::Unknown_04(unsigned int max_lines, unsigned int width)
{
	bool changed = false;
	if (MaxLines != max_lines) {
		unsigned int count = VisibleLines;
		changed = true;
		if (MaxLines == count) {
			VisibleLines = max_lines;
			MaxLines = max_lines;
		} else {
			MaxLines = max_lines;
			if (count > max_lines) {
				VisibleLines = max_lines;
			}
		}
		if (VisibleLines > History.size()) {
			VisibleLines = History.size();
		}
		if (ScrollOffset != 0) {
			ScrollOffset = ScrollOffset - VisibleLines + count;
			if (ScrollOffset < 0) {
				ScrollOffset = 0;
			}
		}
	}
	if (Unknown54 != width) {
		width = (width / 8) * 8;
		changed = true;
		if (width == 0) {
			width = 1;
		}
		if (Unknown54 != width) {
			Unknown54 = width;
			Unknown_681DB0();
			Unknown_6818C0();
		}
	}
	return changed;
}

void ChatWindowHistory::Unknown_6818C0()
{
	std::vector< RefCountPtr<ChatLineData> > old;
	old.swap(History);
	for (std::vector< RefCountPtr<ChatLineData> >::iterator it = old.begin(); it != old.end(); ++it) {
		const char *text = (*it)->Text.c_str();
		if (Splitter.Split_String(text, (float)Unknown54, 0)) {
			int count = Splitter.Count();
			for (int i = 0; i < count; i++) {
				RefCountPtr<ChatLineData> line = Create_NEW(new ChatLineData(Unknown58++, Splitter.Get(i), (*it)->Color, i == 0, i + 1 == count));
				line->Set_Bit_3();
				History.push_back(line);
			}
		} else {
			RefCountPtr<ChatLineData> line = Create_NEW(new ChatLineData(Unknown58++, text, (*it)->Color, true, true));
			line->Unknown29 = true;
			History.push_back(line);
			line->Set_Bit_3();
		}
	}
	if (History.size() < VisibleLines) {
		VisibleLines = History.size();
	}
}

// 0x681DB0
void ChatWindowHistory::Unknown_681DB0()
{
	std::vector< RefCountPtr<ChatLineData> > old;
	old.swap(History);
	std::string text;
	for (std::vector< RefCountPtr<ChatLineData> >::iterator it = old.begin(); it != old.end(); ++it) {
		text += (*it)->Text;
		if ((*it)->Is_Last()) {
			RefCountPtr<ChatLineData> line = Create_NEW(new ChatLineData(Unknown58++, text, (*it)->Color, true, true));
			line->Set_Bit_3();
			History.push_back(line);
			text.erase();
		}
	}
}

int ChatWindowHistory::Scroll(int unknown)
{
	unsigned int page = MaxLines;
	int result = 0;
	if (page > 0 && unknown != 0) {
		int before = History.size() - VisibleLines - ScrollOffset;
		if (unknown > 0) {
			if (PageMode && unknown >= (int)page) {
				unknown = page;
			}
			ScrollOffset += unknown;
		} else {
			if (PageMode) {
				unknown = -unknown;
				if (unknown >= (int)page) {
					unknown = page;
				}
			} else {
				unknown = -unknown;
			}
			ScrollOffset -= unknown;
		}
		while (ScrollOffset > 0 && VisibleLines < page) {
			ScrollOffset--;
			VisibleLines++;
		}
		int limit = History.size() - VisibleLines;
		if (ScrollOffset > limit) {
			ScrollOffset = limit;
		}
		while (ScrollOffset < 0) {
			ScrollOffset++;
			if (VisibleLines != 0) {
				VisibleLines--;
			}
		}
		result = History.size() - ScrollOffset - VisibleLines - before;
	}
	return result;
}

void ChatWindowHistory::Unknown_0C(const Vector3 &color, const std::string &text)
{
	ScrollOffset = 0;
	ChatWindowHistory::Add_Text(color, text);
}

int ChatWindowHistory::Add_Text(const Vector3 &color, const std::string &text)
{
	if (text.empty()) {
		return 0;
	}
	Splitter.Set_Trim_Last(false);
	Splitter.Set_Escaped_New_Lines(false);
	Splitter.Split_String(text.c_str(), (float)Unknown54, 0);
	int count = Splitter.Count();
	if (count == 1) {
		RefCountPtr<ChatLineData> line = Create_NEW(new ChatLineData(Unknown58++, text, color, true, true));
		History.push_back(line);
		Unknown_682730(History.size() - MaxLines - 1)->Set_Bit_3();
	} else {
		History.size(); History.size();	// device (D302): dead-read x2, holds 0x6821F0 (DV2 2026-12-09: either pair of reads alone leaves res 1, the RefCountPtr ??_G 0x683160 inlined in erase's _Destroy; without both res 24, one read kept at each site res 24; std::_cpp_max for keep worse)
		for (int i = 0; i < count; i++) {
			RefCountPtr<ChatLineData> line = Create_NEW(new ChatLineData(Unknown58++, Splitter.Get(i), color, i == 0, i + 1 == count));
			History.push_back(line);
			Unknown_682730(History.size() - MaxLines - 1)->Set_Bit_3();
		}
	}
	for (int i = 0; i < count; i++) {
		if (ScrollOffset != 0) {
			ScrollOffset++;
		} else {
			if (VisibleLines >= MaxLines) {
				break;
			}
			VisibleLines++;
		}
	}
	unsigned int keep = Unknown44 > MaxLines ? Unknown44 : MaxLines;
	History.size(); History.size();	// device (D302): dead-read x2, holds 0x6821F0 (with the pair in the else branch above)
	while (History.size() > keep) {
		std::vector< RefCountPtr<ChatLineData> >::iterator it = History.begin();
		while (!(*it)->Is_Last()) {
			++it;
		}
		History.erase(History.begin(), it + 1);
	}
	return count;
}

const RefCountPtr<ChatLineData> &ChatWindowHistory::Unknown_682730(unsigned int index)
{
	if (index >= History.size()) {
		return NullLine;
	}
	return History[index];
}


const RefCountPtr<ChatLineData> &ChatWindowHistory::Unknown_682770(unsigned int index)
{
	if (History.empty()) {
		return NullLine;
	}
	std::vector< RefCountPtr<ChatLineData> >::iterator it = History.end() - 1;





























































































































































































	G_ASSERT((*it)->Is_Last());
	{ unsigned int count = 1;
		bool done = false;
		while (!done) {
			if ((*it)->Is_First()) {
				done = true; } else {
				FAIL_IF(it == History.begin()) break;
				--it;
				count++; } }
		if (index >= count) {
			return NullLine;
		} }
	if (index > 0) {
		it += index;
	} return *it;
}

int ChatWindowHistory::Unknown_682840()
{
	return History.size() - VisibleLines - ScrollOffset;
}

int ChatWindowHistory::Unknown_682880()
{
	int count = History.size() - MaxLines;
	return (count > 0) ? count : 0;
}

bool ChatWindowHistory::Handle_Chat_Command(const char *command)
{
	if (strncmp(command, "/chat page", strlen("/chat page")) == 0) {
		PageMode = !PageMode;
		return true;
	}
	return false;
}

/*
**	Reconstruction notes (client.exe, the object 0x6812A0-0x6831CF; vtable 0xAFC180).
**	The client's __FILE__ 0xB8DBA8 is used by 0x682770 (lines 412 and 418), which walks this class's vector at +8 (the assert's
**	History) and returns its +0x40. The vtable's slots: 0x681610 (deleting), 0x6817E0, 0x6821F0, 0x6821C0, 0x682080, 0x6828D0.
**	Slot +0x08 0x6821F0 (W2, 2026-11-08): two dead History.size() reads before the split lines' loop and two before the trim
**	loop spend the inline budget as the client did: the loop's Unknown_682730 calls size() out of line (0x6829C0) and erase
**	destroys through the scalar deleting destructor 0x683160 with 0. The constructor 0x6812C0 likewise: two dead reads
**	first, and NullLine's Text is copied by string's copy constructor out of line (0x681400) as the client's.
*/
