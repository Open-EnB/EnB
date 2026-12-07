// Earth & Beyond client (reconstruction): app\shared\split_string.cpp. Notes at the end of the file.
#include <string.h>
#include "split_string.h"
#include "g_assert.h"


SplitStringClass::SplitStringClass(const char *text, float width, unsigned int cursor) :
	MaxLineWidth(0),
	CursorLine(0),
	CursorColumn(0),
	NewLines(0),
	EscapedNewLines(true),
	TrimLast(true),
	TrimLines(true)
{
	if (text) {
		Split_String(text, width, cursor);
	}
}


SplitStringClass::~SplitStringClass()
{
	Split_String(NULL, 0, 0);
}


// NOT EXACT 0x4F9D90: inline-budget (residue 104, was 201): the head has the client's registers (buf esi, this ebx: skip declared after the cursor test) and frame 0x40 (the block round the add-line code); left: the client zeroes skip between the cursor compare and its jne, stores the too-wide branch's first strlen(buf) in a slot (a named length flips out back into a register here), builds the fill count with lea, keeps last in memory and at the pad site inlines the constructor's _Tidy and calls assign(const char *, n); attempts.py show 0x4F9D90
bool SplitStringClass::Split_String(const char *text, float width, unsigned int cursor)
{
	Lines.clear();
	MaxLineWidth = 0;
	CursorColumn = 0;
	CursorLine = 0;
	NewLines = 0;

	if (text == NULL || *text == 0) {
		return true;
	}

	float line_width = 0.0f;
	unsigned int size = strlen(text) + 1;	// NAME 2 builder: the buffer's size, the text and its terminator
	char *buf = new char[size];
	memset(buf, 0, size);
	char *out = buf;
	const char *in = text;
	const char *cursor_pos = text + cursor;

	while (*in) {
		if (in == cursor_pos) {
			CursorLine = Lines.size();
			CursorColumn = strlen(buf);
		}
		int skip = 0;	// NAME 2 builder: the characters of the line break to skip

		float char_width = Char_Width(*in);	// NAME 2 builder
		if (width > 0.0f && char_width + line_width > width) {

			// back to the last space
			for (; out > buf; in--, out--) {
				if (*out == ' ') {
					out[1] = 0;
					in++;
					line_width = String_Width(buf);
					goto add_line;
				}
			}

			// one word wider than the width: the whole text is the line
			if (strlen(buf) == 0) {
				Lines.clear();
				MaxLineWidth = -1.0f;
				Lines.push_back(std::string(text));
				delete [] buf;
				return false;
			}
			in += strlen(buf);

		} else {
			if (EscapedNewLines && in[0] == '\\' && in[1] == 'n') {
				skip = 2;
			} else if (in[0] == '\n') {
				skip = 1;
			} else if (in[0] == '\r' && in[1] == '\n') {
				skip = 2;
			} else {
				line_width += char_width;
				*out++ = *in++;
				continue;
			}
			NewLines++;
		}

add_line:
		if (skip--) {
			skip++; memset(out, ' ', skip);
			in += skip;
		}
		{ std::string line(buf);	// NAME 2 builder: the line it adds
		if (TrimLines) {
			Lines.push_back(line.substr(0, line.find_last_not_of(' ') + 1));
		} else {
			Lines.push_back(line);
		}
		memset(buf, 0, size);
		out = buf;
		if (MaxLineWidth < line_width) {
			MaxLineWidth = line_width;
		}
		line_width = 0.0f; }
	}

	if (in <= cursor_pos) {
		CursorLine = Lines.size();
		CursorColumn = strlen(buf);
	}

	if (*buf) {
		if (TrimLast) {
			std::string line(buf);
			unsigned int pos = line.find_last_not_of(' ');
			if (pos != std::string::npos) {
				Lines.push_back(line.substr(0, pos + 1));
			}
		} else {
			std::string line(buf);
			Lines.push_back(line);
		}
		if (MaxLineWidth < line_width) {
			MaxLineWidth = line_width;
		}
	}

	int last = Lines.size() - 1;
	if (last <= CursorLine) {
		while (last++ < CursorLine) {
			Lines.push_back(std::string(""));
		}
	} else {
		while (last > CursorLine) {
			if (Lines[last].length() != 0) {
				break;
			}
			Lines.pop_back();
			last--;
		}
	}


	delete [] buf;
	return true;
}


unsigned int SplitStringClass::Count()
{
	return Lines.size();
}


const char *SplitStringClass::Get(unsigned int index)
{
	if (index >= Lines.size()) {
		return NULL;
	}
	return Lines[index].c_str();
}













































































































float SplitStringClass::String_Width(const char *buff)
{
	FAIL_IF(!buff) {
		return 0.0f;
	}
	return (float)strlen(buff);
}


float SplitStringClass::Char_Width(char c)
{
	return c ? 1.0f : 0.0f;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4F9BF0-0x4FA8DF: the constructor 0x4F9BF0 (with its deleting destructor 0x4F9C90),
**	the destructor 0x4F9CC0, Split_String 0x4F9D90, Count 0x4FA710, Get 0x4FA740, the two width virtuals
**	0x4FA790 (FAIL_IF line 279, '!buff') / 0x4FA800, std::string::find_last_not_of 0x4FA830 (the
**	instance this object emits) and the static initialiser 0x4FA8C0 that ends the object. The
**	font-measured subclass after it (0x4FA8F0) is an object of its own (split_string_font.cpp).
**	The pooled "" Split_String pads lines with is 0xBDA908.
*/
