// Earth & Beyond client (reconstruction): app\client\scriptedmovieline.cpp (provisional name). Notes at the end of the file.
#include <string.h>
#include "scriptedmovieline.h"

// 0x7FFC50
ScriptCommandClass::ScriptCommandClass()
{
	Frame = 0;
	Text = NULL;
	Cursor = NULL;
}

// 0x7FFC70
ScriptCommandClass::~ScriptCommandClass()
{
	if (Text != NULL) {
		delete [] Text;
		Text = NULL;
	}
	Cursor = NULL;
}

// 0x7FFCB0
void ScriptCommandClass::Set_Text(const char *text)
{
	Text = new char[strlen(text) + 1];
	strcpy(Text, text);
	strupr(Text);
	Cursor = Text;
}

// 0x7FFD30: the line starts with name (any case): the cursor past it and its comma
bool ScriptCommandClass::Unknown_7FFD30(const char *name)  // NAME 1 neutral: the use does not say what it is
{
	int len = strlen(name);
	if (strnicmp(Cursor, name, len) == 0) {
		Cursor += len;
		while (*Cursor != 0 && *Cursor != ',') {
			Cursor++;
		}
		if (*Cursor == ',') {
			Cursor++;
		}
		return(true);
	}
	return(false);
}

// 0x7FFDC0: the next parameter (up to a comma; leading blanks skipped, a quoted one unquoted, trailing blanks cut)
char *ScriptCommandClass::Unknown_7FFDC0()  // NAME 1 neutral: the use does not say what it is
{
	if (Cursor == NULL || *Cursor == 0) {
		return(NULL);
	}
	char *param = Cursor;
	while (*param != 0 && *param <= ' ') {
		param++;
	}
	if (*param == '"') {
		param++;
		Cursor = param;
		while (*Cursor != 0 && *Cursor != '"') {
			Cursor++;
		}
	}
	while (*Cursor != 0 && *Cursor != ',') {
		Cursor++;
	}
	if (*Cursor != 0) {
		*Cursor = 0;
		Cursor++;
	}
	unsigned int len = strlen(param);
	while (len != 0 && param[len - 1] <= ' ') {
		param[--len] = 0;
	}
	if (len != 0 && param[len - 1] == '"') {
		param[len - 1] = 0;
	}
	return(param);
}

// 0x7FFEA0: by frame; within a frame the objects and lights are made first
bool Script_Line_Order(ScriptCommandClass *first, ScriptCommandClass *second)	// NAME 2 builder [first 2, second 2]: std::sort's order (0x8099B0); was Unknown_7FFEA0
{
	if (first->Frame < second->Frame) {
		return(true);
	}
	if (first->Frame == second->Frame) {
		if (strncmp(first->Text, "CREATE_OBJECT", 13) == 0 && strncmp(second->Text, "CREATE_OBJECT", 13) != 0) {
			return(true);
		}
		if (strncmp(first->Text, "CREATE_OBJECT", 13) != 0 && strncmp(second->Text, "CREATE_OBJECT", 13) == 0) {
			return(false);
		}
		if (strncmp(first->Text, "CREATE_SHIP_OBJECT", 18) == 0 && strncmp(second->Text, "CREATE_SHIP_OBJECT", 18) != 0) {
			return(true);
		}
		if (strncmp(first->Text, "CREATE_SHIP_OBJECT", 18) != 0 && strncmp(second->Text, "CREATE_SHIP_OBJECT", 18) == 0) {
			return(false);
		}
		if (strncmp(first->Text, "CREATE_POINT_LIGHT", 18) == 0 && strncmp(second->Text, "CREATE_POINT_LIGHT", 18) != 0) {
			return(true);
		}
		if (strncmp(first->Text, "CREATE_POINT_LIGHT", 18) != 0 && strncmp(second->Text, "CREATE_POINT_LIGHT", 18) == 0) {
			return(false);
		}
		if (strncmp(first->Text, "CREATE_DIRECTIONAL_LIGHT", 24) == 0 && strncmp(second->Text, "CREATE_DIRECTIONAL_LIGHT", 24) != 0) {
			return(true);
		}
		if (strncmp(first->Text, "CREATE_DIRECTIONAL_LIGHT", 24) != 0 && strncmp(second->Text, "CREATE_DIRECTIONAL_LIGHT", 24) == 0) {
			return(false);
		}
	}
	return(false);
}

// Reconstruction notes (LC1, 2026-10-31; placement D137 from SM2's report):
// - The object: client 0x7FFC50-0x80009F, after the screen fade / letterbox object (unknown_screenfade.cpp, 0x7FF010-0x7FFC4F) and before
//   scriptedmovie.cpp's (from 0x8000C0). No asserts, so no __FILE__: the name scriptedmovieline.cpp is provisional
//   (NAME 1).
// - 0x7FFEA0 (std::sort's order of the lines) is this object's (IM5 2026-12-10): scriptedmovie's "2184" pointer
//   0xBA2448 follows the CREATE_* literals 0xBA23E8..0xBA2438 that 0x7FFEA0 pushes (the dispatcher 0x803310 shares them),
//   so the object holding 0x7FFEA0 is linked before scriptedmovie's.
// - One class: the dispatcher passes the line itself to 0x7FFD30, whose cursor (+0x08) 0x7FFCB0 sets (P-SM1-1).
