#include "chat_window.h"
#include "..\shared\g_assert.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ChatWindowClass::ChatWindowClass(GadgetSlider *owner, int unknown, int index) :
	ChatWindowHistory(unknown),
	Rect(0.0f, 0.0f, 0.0f, 0.0f),
	Slider(owner),
	LineHeight(0.0f),
	Unknown90(0),
	Unknown94(0),
	Unknown98(0),
	NeedsUpdate(true),
	Unknown9D(false),
	Hidden(false),
	RenderLimit(0),
	ExtraLines(0),
	UnknownA8(1),
	Name("Chat_Line_")
{
	char buffer[12];
	sprintf(buffer, "%02d", index);
	Name += buffer;
	Init_Font();
}

ChatWindowClass::~ChatWindowClass()
{
	Clear_Fonts();
	Scene = NULL;
	Slider = NULL;
}

void ChatWindowClass::Change_Scene(const RefCountPtr<SceneClass> &scene)
{
	Scene = scene;
	for (std::vector< RefCountPtr<ChatWindowFont> >::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 2 builder
		const RefCountPtr<ChatWindowFont> &font_ptr = *it;  // NAME 2 builder










































































































		FAIL_IF(!font_ptr) continue;
		font_ptr->Remove();
	}
	NeedsUpdate = true;
}

void ChatWindowClass::Unknown_0C(const Vector3 &color, const std::string &text)
{
	Unknown9D = true;
	ChatWindowHistory::Unknown_0C(color, text);
}

int ChatWindowClass::Add_Text(const Vector3 &color, const std::string &text)
{
	int count = ChatWindowHistory::Add_Text(color, text);
	if (count == 0) {
		return 0;
	}
	if (Fonts.empty()) {
		return count;
	}
	NeedsUpdate = true;
	if (ScrollOffset != 0) {
		Slider->Flash_Max_Arrow();
		Update_Slider();
		return count;
	}
	for (int i = 0; i < count; i++) {
		const RefCountPtr<ChatLineData> &chat_line = Unknown_682770(i);


















		FAIL_IF(chat_line->Is_Null()) break;
		const RefCountPtr<ChatWindowFont> &line_ptr = Get_Font(chat_line->ID);  // NAME 2 builder

		FAIL_IF(!line_ptr) continue;
		line_ptr->Set_Line_Always(chat_line);
	}
	Unknown90 = Unknown_682730(Unknown_682840())->ID;
	Unknown_6809B0();
	Update_Slider();
	return count;
}

int ChatWindowClass::Scroll(int unknown)
{
	int result = ChatWindowHistory::Scroll(unknown);
	if (result != 0) {
		Unknown_67FC60();
		Update_Slider();
	}
	return result;
}

bool ChatWindowClass::Handle_Chat_Command(const char *command)
{
	if (strncmp(command, "/chat render", strlen("/chat render")) == 0) {
		RenderLimit = atoi(command + strlen("/chat render") + 1);
		return true;
	}
	if (strncmp(command, "/chat extra", strlen("/chat extra")) == 0) {
		int value = atoi(command + strlen("/chat extra") + 1);
		if (ExtraLines != value) {
			ExtraLines = value;
			Unknown_04(MaxLines, Unknown54);
		}
		return true;
	}
	if (strncmp(command, "/chat build", strlen("/chat build")) == 0) {
		UnknownA8 = atoi(command + strlen("/chat build") + 1);
		return true;
	}
	return false;
}

bool ChatWindowClass::Unknown_04(unsigned int max_lines, unsigned int width)
{
	bool changed = ChatWindowHistory::Unknown_04(max_lines, width);
	if (Resize_Fonts(max_lines)) {
		changed = true;
	}
	if (changed) {
		Unknown_67FC60();
		Update_Slider();
	}
	return changed;
}

// The clamp is macro-style, 8 / width in each arm: the client tests it against 1 twice (0x67E78C, 0x67E79D)
void ChatWindowClass::Init_Font()
{
	RefCountPtr<ChatWindowFont> font = Create_NEW(new ChatWindowFont(Name.c_str()));  // NAME 2 builder
	Font = font->Font;
	int width = (int)(Font->Get_Char_Width(' ', 640.0f) < 1.0f ? 1.0f : Font->Get_Char_Width(' ', 640.0f));
	int count = (unsigned int)(8 / width < 1 ? 1 : 8 / width) > 3 ?
		3 : (8 / width < 1 ? 1 : 8 / width);
	memset(Indent, ' ', count);
	Indent[count] = 0;
	Set_Font(Font);
}

void ChatWindowClass::Clear_Fonts()
{
	for (std::vector< RefCountPtr<ChatWindowFont> >::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 2 builder
		const RefCountPtr<ChatWindowFont> &font_ptr = *it;  // NAME 2 builder


























		FAIL_IF(!font_ptr) continue;
		font_ptr->Set_Line(RefCountPtr<ChatLineData>());
	}
	Fonts.erase(Fonts.begin(), Fonts.end());
}

// NOT EXACT 0x67F7F0: registers only, res 46 (max_lines / old_size take ebp / ebx, the client ebx / ebp; so our loop keeps max_lines in ebp and makes index * 4 after the slot test, where the client divides by max_lines' slot, gives ebp to the font and tests [index4 + first])
bool ChatWindowClass::Resize_Fonts(unsigned int max_lines)
{
	max_lines += ExtraLines * 2;
	if (max_lines < 4) {
		max_lines = 4;
	}
	unsigned int old_size = Fonts.size();
	if (old_size == max_lines) {
		return false;
	}
	if (old_size < max_lines) {
		max_lines += 4;
	} else if (max_lines + 4 > old_size) {
		return false;
	}
	std::vector< RefCountPtr<ChatWindowFont> > old;  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
	old.swap(Fonts);
	Fonts.resize(max_lines);
	for (unsigned int i = 0; i < old_size; i++) {
		RefCountPtr<ChatWindowFont> &font = old[i];  // NAME 2 builder
		if (font.Peek()) {
			if (font->Line.Peek()) {
				unsigned int index = font->Line->ID % max_lines;
				if (!Fonts[index].Peek()) {
					Fonts[index] = font;
				} else {
					font->Set_Line(RefCountPtr<ChatLineData>());
				}
			}
			font = NULL;
		}
	}
	for (std::vector< RefCountPtr<ChatWindowFont> >::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 2 builder
		if (!it->Peek()) {
			*it = Create_NEW(new ChatWindowFont(Name.c_str()));
		}
	}
	return true;
}

void ChatWindowClass::Unknown_67FC60()
{
	int count = Fonts.size();
	if (count != 0) {
		int pos = Unknown_682840();
		int extra = ExtraLines;
		int line = pos - extra;
		line -= (ScrollOffset < extra) ? ScrollOffset : extra;
		if (line < 0) {
			line = 0;
		}
		unsigned int id = 0;
		int i = 0;
		for (; i < count; i++, line++) {
			const RefCountPtr<ChatLineData> &chat_line = Unknown_682730(line);
			if (chat_line->Is_Null()) {
				break;
			}
			id = chat_line->ID;
			if (line == pos) {
				Unknown90 = id;
			}
			const RefCountPtr<ChatWindowFont> &line_ptr = Get_Font(id);  // NAME 2 builder


















































			FAIL_IF(!line_ptr) continue;
			line_ptr->Set_Line_Always(chat_line);
		}
		id++;
		for (; i < count; i++, id++) {
			const RefCountPtr<ChatWindowFont> &line_ptr = Get_Font(id);  // NAME 2 builder


			FAIL_IF(!line_ptr) continue;
			line_ptr->Set_Line(RefCountPtr<ChatLineData>());
		}
		Unknown_6809B0();
		NeedsUpdate = true;
		Unknown9D = false;
	}
}

void ChatWindowClass::Update()
{
	if (Hidden) {
		return;
	}
	if (Unknown9D) {
		Unknown_67FC60();
	}
	if (NeedsUpdate) {
		int limit = RenderLimit ? RenderLimit : VisibleLines;
		unsigned int id = Unknown90;
		int done = 0;
		unsigned int i = 0;
		for (; i < VisibleLines && done < limit; i++, id++) {
			const RefCountPtr<ChatWindowFont> &font_ptr = Get_Font(id);  // NAME 2 builder












			FAIL_IF(!font_ptr) continue;
			if (font_ptr->Unknown_680320(Indent, Scene)) {
				done++;
			}
		}
		if (done != 0) {
			return;
		}
		unsigned int size = Fonts.size();
		int extra = UnknownA8 ? UnknownA8 : size;
		done = 0;
		for (; i < size && done < extra; i++, id++) {
			const RefCountPtr<ChatWindowFont> &font_ptr = Get_Font(id);  // NAME 2 builder



			FAIL_IF(!font_ptr) continue;
			if (font_ptr->Unknown_680320(Indent, RefCountPtr<SceneClass>())) { done++; }
		}
		if (done != 0) { return; }
		NeedsUpdate = false;
	}
}
bool ChatWindowFont::Unknown_680320(const char *indent, RefCountPtr<SceneClass> scene)  // NAME 1 neutral: placeholder or filler name, not examined in the class rename
{
	bool changed = false;
	if (Line.Peek() && !Line->Unknown29) {
		if (Line->Flags & 1) {
			Line->Flags &= ~1;
			Change_Color(Line->Color);
			const char *text = Line->Text.c_str();
			while (*text == ' ') { text++; }
			if (Line->Is_First()) {
				Set_Text(0, "%c%s", Line->Is_Bit_3() ? '^' : ' ', text);
			} else {
				Set_Text(0, "%c%s%s", Line->Is_Bit_3() ? '^' : ' ', indent, text);
			}
			changed = true;
		}
		if (scene.Peek() && Peek_Scene() == NULL) {
			Add(scene.Peek());
			changed = true;
		}
	}
	return changed;
}
// The height and the count are each Top - Bottom: the client stores both (fst [esp+0xC]; fstp [esp+8])
void ChatWindowClass::Set_Rect(const RectClass &rect)
{
	Rect = rect;
	float line_height = Font->Get_Line_Height(480.0f);
	float height = Rect.Top - Rect.Bottom;
	float count = Rect.Top - Rect.Bottom;
	int lines = 1;
	LineHeight = line_height;
	if (count > 0.0f && line_height > 0.0001f) {
		count /= line_height;
		if (count >= 1.0f) { lines = (int)count; }
	}
	Vector3 extent((Rect.Right - Rect.Left) * 0.5f, height * 0.5f, 0.0f);
	Vector3 center(extent.X + Rect.Left, Rect.Top - extent.Y, 0.0f);
	AABoxClass box(center, extent);
	Slider->Unknown_670230(box, false);
	int width = (int)((Rect.Right - Rect.Left) - Font->Get_Text_Width(Indent, 640.0f));
	if (width < 1) { width = 1; }
	Unknown_04(lines, width);
}
void ChatWindowClass::Unknown_680670()
{
	if (Scroll(Unknown94 - Get_Slider_Value())) { NeedsUpdate = true; }
	Unknown94 = Get_Slider_Value();
}
void ChatWindowClass::Unknown_6806C0()
{
	Clear_Fonts();
	Init_Font();
	Resize_Fonts(MaxLines);
	Set_Rect(Rect);
	Unknown9D = true;
}
void ChatWindowClass::Unknown_680700(bool unknown)
{
	Hidden = unknown;
	Update_Slider();
	if (Hidden) {
		for (std::vector< RefCountPtr<ChatWindowFont> >::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 2 builder
			const RefCountPtr<ChatWindowFont> &font_ptr = *it;  // NAME 2 builder



			FAIL_IF(!font_ptr) continue;
			font_ptr->Remove();
		}
	} else {
		NeedsUpdate = true;
	}
}

void ChatWindowClass::Update_Slider()
{
	if (Slider == NULL) {
		return;
	}
	int total = History.size() + MaxLines;
	int pos = Unknown_682840();
	if (Unknown98 != total) {
		Unknown98 = total;
		bool at_end = false;
		if ((float)Get_Slider_Value() == Slider->UnknownC0 - Slider->UnknownC8) {
			at_end = true;
		}
		Slider->Set_Range((float)total, (float)MaxLines, true);
		if (at_end) {
			Slider->Set_Value((float)(Unknown98 - MaxLines), true);
		}
	} else if (pos != Get_Slider_Value()) {
		Slider->Set_Value((float)pos, false);
	}
	Unknown94 = Get_Slider_Value();
	Slider->Unknown_8C(Hidden);
}

const RefCountPtr<ChatWindowFont> &ChatWindowClass::Get_Font(unsigned int index)
{
	static RefCountPtr<ChatWindowFont> null_font;  // NAME 2 builder
	unsigned int size = Fonts.size();















	FAIL_IF(!size) return null_font;
	return Fonts[index % size];
}

void ChatWindowClass::Unknown_6809B0()
{
	Vector3 pos(Rect.Left, Rect.Top + 3.0f, 0.0f);
	unsigned int id = Unknown90;
	unsigned int i = 0;
	for (; i < VisibleLines; i++, id++) {
		const RefCountPtr<ChatWindowFont> &font_ptr = Get_Font(id);  // NAME 2 builder







		FAIL_IF(!font_ptr) continue;
		font_ptr->Set_Position(pos);
		pos.Y -= LineHeight;
	}
	unsigned int size = Fonts.size();
	for (; i < size; i++, id++) {
		const RefCountPtr<ChatWindowFont> &font_ptr = Get_Font(id);  // NAME 2 builder



		FAIL_IF(!font_ptr) continue;
		font_ptr->Remove();
	}
}

void ChatWindowClass::Unknown_680BD0(int arg)
{
	RenderLimit = arg;
}

void ChatWindowClass::Unknown_680BF0(int arg)
{
	if (ExtraLines != arg) {
		ExtraLines = arg;
		Unknown_04(MaxLines, Unknown54);
	}
}

void ChatWindowClass::Unknown_680C30(int arg)
{
	UnknownA8 = arg;
}

/*
**	Reconstruction notes (client.exe, the object 0x67DC80-0x68128F; vtable 0xAFBEF0).
**	The client's __FILE__ 0xB8DAC8 and its first literals: 'Chat_Line_' 0xB8DAAC (the constructor), '!font_ptr' 0xB8DABC.
**	The FAIL_IF on line 293 is Clear_Fonts's (the destructor inlines it; its own copy is 0x67F680).
*/
