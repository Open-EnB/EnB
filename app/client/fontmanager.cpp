// Earth & Beyond client (reconstruction): app\Client\fontmanager.cpp. Notes at the end of the file.
#include "fontmanager.h"
#include "..\..\wwlib\wwstring.h"
#include "..\shared\split_string_font.h"
#include <stdio.h>
#include <math.h>
FontGroup::FontGroup(RenderObjClass *object)  // NAME 2 builder
{
	Styles.clear();
	Name = object->Get_Name();
	Id = object;
	IsWrapped = 0;
	for (std::hash_map<std::string, StringInfo *>::iterator it = fontDatabase->Strings.begin(); it != fontDatabase->Strings.end(); ++it) {
		StringInfo *def = it->second;
		if (stricmp(def->RenderObj, Name) == 0) {
			if (def->StringID[0] == 'W') {
				Create_Wrapped_Styles(def, object);
			} else {
				Add_Style(new FontSys(*def, Id, 0));
			}
		}
	}
}

FontGroup::FontGroup(const char *name, RenderObjClass *object)  // NAME 2 builder [name 2]
{
	StringInfo *def = fontDatabase->Find_String(name);
	Styles.clear();
	if (def) {
		Create_Wrapped_Styles(def, object);
	}
}

FontGroup::~FontGroup()  // NAME 2 builder
{
	for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
		style->second->Unknown_6D5140();
	}
	Styles.clear();
	Id = 0;
}


void FontGroup::Create_Wrapped_Styles(StringInfo *def, RenderObjClass *object)  // NAME 3 agree qwen+sonnet [def 2]
{

	float width = 640.0f;
	int box_height = 0;
	if (def->Text.Is_Empty()) {
		def->Text = " ";
	}
	float scale;
	FontStruct *font = fontDatabase->Find_Font(def->FontType[0], scale);
	Name = object->Get_Name();
	Id = object;
	IsWrapped = 1;
	float font_height = font->font32Ptr->Get_Char_Height(480.0f);
	if (def->Width > 0.0f) {
		width = def->Width;
	} else {
		RenderObjClass *box = object->Get_Sub_Object_By_Name(def->Attach);
		if (box) {
			int left = (int)(box->Get_Bounding_Box().Center.X - box->Get_Bounding_Box().Extent.X);
			int right = (int)(box->Get_Bounding_Box().Extent.X + box->Get_Bounding_Box().Center.X);
			width = (float)(right - left) - def->BoxOffset.X * 2;
			box->Release_Ref();
			box_height = (int)(box->Get_Bounding_Box().Extent.Y * 2 - def->BoxOffset.Y * 2);
		}
	}
	width -= font->font32Ptr->Get_Text_Width("...", 640.0f);

	SplitStringFontClass split(font->font32Ptr, def->Text, width, 0);	// NAME 2 builder
	int count = split.Count();
	float lines_height = (float)fabs(font_height * def->Spacing) * count;
	for (int i = 0; i < count; i++) {
		StringClass id(def->StringID);
		char suffix[8];
		sprintf(suffix, "_%d", i);
		id += suffix;
		StringInfo copy(*def);
		copy.Unknown04 = id;
		copy.Text = split.Get(i);
		FontSys *style = new FontSys(copy, Id, 0);
		style->ShowDelay = (int)((i * def->TimeSpacing + def->Wait) * 1000.0f);
		style->Position.Y += i * def->Spacing * font_height;
		style->Unknown470 = style->Position;
		style->Unknown454 = WWMath::Max(style->Position.Y, lines_height - box_height + style->Position.Y);
		style->LineCount = count;
		style->CurrentLine = i + 1;
		Add_Style(style);
	}
}

void FontGroup::Set_Sort_Level(int level, const char *name)  // NAME 5 thunk probable [level 2, name 2]; was Unknown_6D01C0
{
	if (name == NULL) {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			style->second->Set_Sort_Level(level);
		}
	} else {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			if (strcmp(name, style->second->Info.StringID) == 0) {
				style->second->Set_Sort_Level(level);
			}
		}
	}
}

void FontGroup::Unknown_6D0390(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	if (name == NULL) {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			style->second->Set_Hidden(false);
		}
	} else {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			if (strcmp(name, style->second->Info.StringID) == 0) {
				style->second->Set_Hidden(false);
			}
		}
	}
}

void FontGroup::Unknown_6D0550(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	if (name == NULL) {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			style->second->Set_Hidden(true);
		}
	} else {
		for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
			if (strcmp(name, style->second->Info.StringID) == 0) {
				style->second->Set_Hidden(true);
			}
		}
	}
}

void FontGroup::Set_State(int value)  // NAME 5 thunk probable [value 1]; was Unknown_Set_Styles
{
	for (std::hash_map<std::string, FontSys *>::iterator it = Styles.begin(); it != Styles.end(); ++it) {	// NAME 2 builder [it 2]: walks Styles
		std::hash_map<std::string, FontSys *>::const_iterator style = it;	// NAME 2 builder [style 2]: reads the current style at 0x6D2901
		style->second->Unknown250 = value;
	}
}

void FontGroup::Unknown_6D07D0(int unknown)  // NAME 3 agree qwen+sonnet [unknown 1]
{
	for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
		style->second->Unknown_6CE7D0(unknown);
	}
}

void FontGroup::Unknown_6D0890()
{
	for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
		style->second->Reset_Effects();
	}
}

void FontGroup::Trigger_Effects(int index, float time)  // NAME 5 thunk probable [index 2, time 2]; was Unknown_All_Styles
{
	for (std::hash_map<std::string, FontSys *>::iterator style = Styles.begin(); style != Styles.end(); ++style) {
		style->second->Trigger_Effect(index, time);
	}
}

void FontGroup::Change_Style_Text(const char *name, const char *text, int unknown)  // NAME 3 agree qwen+sonnet [name 2, text 2, unknown 1]
{
	Get_Style(name)->Change_Text(text, unknown);
}

// 0x6D0A70 (exact with StringInfo's implicit operator= over its TPoint2D<float> points: the written-out one spent the budget the key's std::string("") needs, F1B)
void FontGroup::Unknown_6D0A70(const char *name, const char *text)  // NAME 3 agree qwen+sonnet [name 2, text 2]
{
	StringInfo def;
	std::hash_map<std::string, FontSys *>::iterator it = Styles.begin();
	while (it != Styles.end()) {
		FontSys *style = (*it).second;
		std::hash_map<std::string, FontSys *>::iterator next = ++it;
		if (strcmp(name, style->Info.StringID) == 0) {
			def = style->Info;
			style->Unknown_6D5140();
			std::string key = "";
			key = def.Unknown04.Is_Empty() ? (const char *)def.StringID : (const char *)def.Unknown04;
			Styles.erase(key);
		}
		it = next;
	}
	def.Text = text;
	Create_Wrapped_Styles(&def, Id);
}

// 0x6D1010: Get_Style takes a string by value (constructor at 0x6D1027).
// Change_Color copies the new RGB and the existing alpha to TargetColor.
void FontGroup::Set_Style_Color(const char *name, Vector3 color)  // NAME 3 agree qwen+sonnet [name 2, color 2]
{
	Get_Style(name)->Change_Color(color);
}

// 0x6D10B0 (exact with the colour typed as floats: the client copies the three dwords)
void FontGroup::Change_Color(const char *name, Vector3 color)  // NAME 5 thunk probable [name 2, color 2]; was Unknown_6D10B0
{
	for (std::hash_map<std::string, FontSys *>::iterator it = Styles.begin(); it != Styles.end(); ++it) {
		FontSys *style = it->second;
		if (strcmp(name, style->Info.StringID) == 0) {
			style->Change_Color(color);
		}
	}
}






































































































































void FontGroup::Add_Style(FontSys *style)  // NAME 3 agree qwen+sonnet [style 2]
{
	if (style && style->Info.StringID) {
		std::string key = "";
		if (!style->Info.Unknown04.Is_Empty()) {
			key = style->Info.Unknown04;
		} else {
			key = style->Info.StringID;
		}
		if (Get_Style(key)) {





			G_ASSERT(0);
		} else {
			Styles[key] = style;
		}
	}
}

// 0x6D1480 (D185's variant: the iterator assigned, the test an if / else; kept on 3 lines: G_ASSERT's __LINE__ in 0x6D2700)
FontSys *FontGroup::Unknown_6D1480(std::string name)  // NAME 3 agree qwen+sonnet [name 2]
{
	std::string key = name;
	key += "_0";
	std::hash_map<std::string, FontSys *>::iterator it;
	it = Styles.find(key);
	if (it == Styles.end()) return NULL; else return it->second;
}

// 0x6D1600 (exact with a const_iterator: the client calls hashtable::find out of line, the by-value copy inline; N4 2026-12-05: the const_iterator replaced two dead size() reads, D302)
FontSys *FontGroup::Get_Style(std::string name)  // NAME 3 agree qwen+sonnet [name 2]
{
	std::hash_map<std::string, FontSys *>::const_iterator it = Styles.find(name);	// NAME 2 builder



	if (it == Styles.end()) return Unknown_6D1480(name);
	return it->second;
}













FontManager::FontManager()
{
	Fonts.clear();
	DebugFont = Create_NEW(new FontSys("DebugFont", 0, 0));
}

FontManager::~FontManager()  // NAME 5 thunk probable
{
	DebugFont = NULL;
	Clear();
}

void FontManager::Clear()
{
	for (std::hash_map<RenderObjClass *, FontGroup *>::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 1 neutral
		delete it->second;
	}
	Fonts.clear();
}

void FontManager::Unknown_6D1C10(int index, float time)  // NAME 2 builder [index 2, time 2]
{
	for (std::hash_map<RenderObjClass *, FontGroup *>::iterator it = Fonts.begin(); it != Fonts.end(); ++it) {  // NAME 1 neutral
		it->second->Trigger_Effects(index, time);
	}
}

// 0x6D1D80 (returns the font: ui_skill_info.cpp's FAIL_IF '!font_group' tests it)
FontGroup *FontManager::Add(RenderObjClass *object)  // NAME 3 agree qwen+sonnet [object 1]
{
	FontGroup *font = new FontGroup(object);  // NAME 2 builder
	if (font && font->Id) {
		Fonts[font->Id] = font;
	}
	return(font);
}
// 0x6D1FB0 (returns 0x6D1D80's font)
FontGroup *FontManager::Add(const RefCountPtr<RenderObjClass> &object)  // NAME 3 agree qwen+sonnet [object 1]
{
	return(Add(object.Peek()));
}

FontGroup *FontManager::Create(const char *name, RenderObjClass *object)  // NAME 3 agree qwen+sonnet [name 2, object 1]
{
	FontGroup *font = new FontGroup(name, object);  // NAME 2 builder
	Add(font);
	return font;
}

void FontManager::Remove(RenderObjClass *object)  // NAME 2 builder [object 2]
{
	std::hash_map<RenderObjClass *, FontGroup *>::iterator it = Fonts.find(object);  // NAME 1 neutral
	if (it != Fonts.end()) {
		delete it->second;
		Fonts.erase(it);
	}
}

void FontManager::Remove_Fonts(const RefCountPtr<RenderObjClass> &object)  // NAME 2 builder [object 2]
{
	RenderObjClass *key = object.Peek();
	std::hash_map<RenderObjClass *, FontGroup *>::iterator it = Fonts.find(key);  // NAME 1 neutral
	if (it != Fonts.end()) {
		delete it->second;
		Fonts.erase(it);
	}
}

void FontManager::Show_Font(RenderObjClass *object)  // NAME 2 builder [object 2]
{
	Find(object)->Unknown_6D0390(NULL);
}

void FontManager::Hide_Font(RenderObjClass *object)  // NAME 2 builder [object 2]
{
	Find(object)->Unknown_6D0550(NULL);
}

void FontManager::Set_Text(const char *name, const char *text, RenderObjClass *object, int unknown)  // NAME 2 builder [name 2, text 2, object 2, unknown 1]
{
	Find(object)->Change_Style_Text(name, text, unknown);
}

// 0x6D2580 calls Find directly. Show_Font, Hide_Font and Set_Text inline it.
void FontManager::Set_Style_Color(const char *name, Vector3 color, RenderObjClass *object)  // NAME 2 builder [name 2, color 2, object 2]
{
	Find(object)->Set_Style_Color(name, color);
}































// 0x6D25D0 inlines Find with a const_iterator. The string terminator uses [ebx+eax].
FontSys *FontManager::Get_Style(const char *name, RenderObjClass *object)  // NAME 2 builder [name 2, object 2]
{
	FontGroup *font = Find(object);  // NAME 2 builder
	if (!font) {
		G_ASSERT(0);
		return DebugFont.Peek();
	}

	FontSys *style = font->Get_Style(name);
	if (!style) {



		G_ASSERT(0);
		return DebugFont.Peek();
	}
	return style;
}
// 0x6D2700 inlines the reference lookup at 0x6D2AE0. The style test also covers a missing font.
RefCountPtr<FontSys> FontManager::Unknown_6D2700(const char *name, const RefCountPtr<RenderObjClass> &object)  // NAME 2 builder [name 2, object 2]
{
	RefCountPtr<FontSys> style;	// NAME 2 builder: the requested style or an empty reference

	FontGroup *font = Unknown_6D2AE0(object);  // NAME 2 builder
	if (font) {
		style = Create_Peek(font->Get_Style(name));
	}
	if (style) {
		return style;
	}
	G_ASSERT(0);
	return DebugFont;
}

// 0x6D28C0
void FontManager::Unknown_6D28C0(int value, RenderObjClass *object)  // NAME 2 builder [value 2, object 2]
{
	Find(object)->Set_State(value);
}

void FontManager::Add(FontGroup *font)  // NAME 3 agree qwen+sonnet [font 2]
{
	if (font && font->Id) {
		Fonts[font->Id] = font;
	}
}

// 0x6D2A70
FontGroup *FontManager::Find(RenderObjClass *object)  // NAME 3 agree qwen+sonnet [object 1]
{
	std::hash_map<RenderObjClass *, FontGroup *>::const_iterator it = Fonts.find(object);	// NAME 2 builder: font table entry for the render object
	FontGroup *font;	// NAME 2 builder: the group found for the object, or NULL
	if (it == Fonts.end()) {
		font = NULL;
	} else {
		font = it->second;
	}
	return font;
}

FontGroup *FontManager::Unknown_6D2AE0(const RefCountPtr<RenderObjClass> &object)  // NAME 3 agree qwen+sonnet [object 1]
{
	return Find(object.Peek());
}

/*
**	Reconstruction notes
**
**	client.exe: the window 0x6CE990-0x6D2A70 (asserts on lines 360, 524, 533 and 550), then the
**	containers' instances. 0x6D0A70 is this file's: it calls the table instances 0x6D2D70, 0x6D3350,
**	0x6D3730 and 0x6D3DB0, which the linker placed after 0x6D2A70, so its object is this one (so is
**	FontGroup's block from 0x6CE990: its constructor calls 0x6D2BA0 / 0x6D3F40, 0x6CF520 calls
**	0x6D3350). 0x6D0F70 is FontSoundStruct's implicit operator=, emitted after its first caller
**	0x6D0A70 (FU1). 0x6D0A70 inlines StringInfo's implicit operator= (F1B: with Offset / Target /
**	BoxOffset as TPoint2D<float>, as Load_String's Get_Point copies show; with float[2] arrays the implicit
**	one is called out of line, and written out it costs the key's std::string("") its inlining). 0x6D2700 exact (H21: a flat style test and a key copy). 0x6D2400 / 0x6D2480 / 0x6D2500 exact once their callees 0x6D0390 / 0x6D0550 / 0x6D0A20 are
**	defined (FU1). FontSys is a DynamicMeshClass (0x6D47C0 builds the base, vtable 0xAFECB4): its
**	+0x16C is Set_Sort_Level (0x6D01C0), its +0x184 Set_Hidden (0x6D0390 / 0x6D0550; its override 0x67EF40).
**	The font is keyed by its render object's address: the constructor 0x6CE990 takes the object (its Get_Name
**	is the font's name, its address the id) and loads the database's templates whose RenderObj is that name;
**	StringInfo's implicit copy constructor 0x6CECC0 and the styles table's destructor 0x6CEBF0 follow it.
**	0x6CF930 (LS1): a 'W' template's lines as styles, one each, through SplitStringFontClass
**	(split_string_font.cpp) at the template's width less "..."'s; exact once the lines' bottom
**	is WWMath::Max(y, height - box + y) with height kept apart from the box (VC6 hoists only the
**	difference into the loop's preheader; a precomputed total or a ternary leave fisub / fcom forms).
**	The depth lever (workflow.md 3.1) made the destructor and 0x6D1C10 exact: the client calls the
**	nested table helpers out of line when they sit one inline level deeper.
**	Find 0x6D2A70 is called by 0x6D2580 and at 0x6D273B. The reference lookup 0x6D2AE0 reads the key
**	once, then uses Find. In 0x6D2700 that read is inline and the call to Create_Peek is at 0x6D27B4.
**	The raw pointer lookups in Show_Font, Hide_Font, Set_Text, Get_Style and 0x6D28C0 inline Find.
*/

// The font manager WinMain makes (.bss 0xBE67C4, before fonttexture.cpp's 0xBE67C8)
FontManager *TheFontManager;  // NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)
