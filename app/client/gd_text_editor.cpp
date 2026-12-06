// Earth & Beyond client (reconstruction)
#include <string.h>
#include <math.h>
#include <string>
#include <vector>
#include "gd_text_editor.h"
#include "unknown_671300.h"
#include "gd_slider.h"
#include "textgadg.h"
#include "sclient.h"
#include "fontmanager.h"
#include "font32bit.h"
#include "fontsys_cursor.h"
#include "rendobj.h"
#include "layer.h"
#include "scene.h"
#include "..\common\stredit.h"
#include "..\shared\unknown_font_split_string.h"
#include "..\kernel\kernel.h"
#include "..\audio\soundlib.h"
#include "..\input\input.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwmath\vector2.h"
#include "..\shared\auth_product.h"
#include "gadget.h"
// @0x671300
Unknown_671300Class::Unknown_671300Class(RenderObjClass *robj, int bar_model, const LayerClass &layer, int scroll_x, int scroll_y, int flags) :
	ButtonGadgetClass(robj, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE, flags),
	Unknown64(false), Unknown65(false), MiddleButtonHeld(false), UVController(NULL), ScrollTime(0), Unknown70(0), IsScrolling(false),
	Unknown78(scroll_x), ScrollV(scroll_y)
{
	if (bar_model) {
		UVController = new UVControllerClass((RenderObjClass *)bar_model, 0, 0);
	}
}
// @0x671410
Unknown_671300Class::Unknown_671300Class(RenderObjClass *robj, int bar_model, int scroll_x, int scroll_y, int flags) :
	ButtonGadgetClass(robj, GadgetClass::LEFTPRESS | GadgetClass::LEFTHELD | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE, flags),
	Unknown64(false), Unknown65(false), MiddleButtonHeld(false), UVController(NULL), ScrollTime(0), Unknown70(0), IsScrolling(false),
	Unknown78(scroll_x), ScrollV(scroll_y)
{
	if (bar_model) {
		UVController = new UVControllerClass((RenderObjClass *)bar_model, 0, 0);
	}
}
// @0x6714F0
Unknown_671300Class::~Unknown_671300Class()
{
	if (UVController) {
		delete UVController;
		UVController = NULL;
	}
}
// @0x671570
bool Unknown_671300Class::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (Is_Enabled()) {
		if (mask & (LEFTPRESS | RIGHTPRESS)) {
			Unknown_66B770Class::Action(event, x, y, mask);
			Unknown64 = true;
			return true;
		}
		if (mask & (LEFTHELD | RIGHTHELD)) {
			Unknown_66B770Class::Action(event, x, y, mask);
			Unknown65 = true;
			return true;
		}
		if (mask & (LEFTRELEASE | RIGHTRELEASE)) {
			Unknown_66B770Class::Action(event, x, y, mask);
			MiddleButtonHeld = true;
			return true;
		}
	}
	return false;
}
// @0x671630
void Unknown_671300Class::Clear_Button_Flags()
{
	Unknown64 = false;
	Unknown65 = false;
	MiddleButtonHeld = false;
}
// @0x671650
void Unknown_671300Class::Set_Alpha(float speed)
{
	IsScrolling = true;
	Unknown70 = speed;
}
// @0x671670
void Unknown_671300Class::Unknown_A8()
{
	IsScrolling = false;
	ScrollTime = 0;
	Unknown70 = 0;
	UVController->Set_UV_Offset(Vector2(0, 0));
}
// @0x6716B0
void Unknown_671300Class::On_Frame_Update()
{
	if (UVController && IsScrolling) {
		ScrollTime += WW3D::Get_Frame_Time() * 0.001f;
		float offset = ScrollTime * Unknown70;
		UVController->Set_UV_Offset(Vector2(Unknown78 * offset, ScrollV * offset));
	}
}
// @0x671740
void Unknown_671300Class::Unknown_671740(bool on, float speed)
{
	if (on) {
		Set_Alpha(speed);
		Unknown_66C2D0();
		return;
	}
	Unknown_A8();
	Unknown_66C360();
}
// @0x671790
TextEditorGadget::TextEditorGadget(InterfaceMemberClass *iface, const RefCountPtr<RenderObjClass> &model, const char *font, GadgetSlider *slider, int maxlen, const char *text) :  // NAME 2 builder [slider 2]
	RenderObjGadgetClass(NULL, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::KEYBOARD),
	Unknown60(true),
	Edit(NULL),
	Font(font),
	Split(NULL),
	TopLine(0),
	LineCount(0),
	CursorLine(0),
	CursorColumn(0),
	Width(0),
	Slider(slider),
	Unknown_A8(false),
	SliderHeld(false),
	LineHeight(0),
	FirstLineWidth(0),
	Client(NULL)
{
	Unknown5C_03 = false;
	Set_Sort_Order(-1001);
	Set_First_Sort_Group(true);
	if (slider) {
		slider->Unknown_65FFC0(-1, this);
	}
	Cursor = Unknown_685680(iface, RefCountPtr<RenderObjClass>());
	Edit = new StringEditClass(maxlen, text, TEXT_GADGET_FLAGS, NULL);
	Split = new FontSplitStringClass(RefCountPtr<Font32Bit>());
	Split->Set_Escaped_New_Lines(false);
	Split->Set_Trim_Last(false);
	Split->Set_Trim_Lines(false);
	Change_Render_Obj(model.Peek());
}
// @0x671B30
TextEditorGadget::~TextEditorGadget()
{
	Change_Render_Obj(NULL);
	delete Edit;
	Edit = NULL;
	delete Split;
	Split = NULL;
	Slider = NULL;
}

// Both lines are push_back: the client calls insert(P, X) 0x6736A0 for the first and, in the loop, push_back's
// insert(P, X) inlined with insert(P, n, X) out of line; the offsets through FontSys::Set_Offset (one load of first)
// @0x671CB0
void TextEditorGadget::Change_Render_Obj(RenderObjClass *robj)  // NAME 5 thunk confirmed [robj 2]; was Set_Render_Obj
{
	for (std::vector<RefCountPtr<FontSys> >::iterator it = Lines.begin(); it != Lines.end(); it++) {
		RefCountPtr<FontSys> line = *it;
		line->Remove();
	}
	Lines.clear();
	RenderObjGadgetClass::Change_Render_Obj(robj);
	RenderObjClass *object = RObj;
	if (object) {
		RenderObjClass *top = object->Get_Container();
		if (top == NULL) {
			top = object;
		}
		RefCountPtr<FontSys> first = Create_NEW(new FontSys(Font.c_str(), top, NULL));	// NAME 2 builder: the first text line
		Lines.push_back(first);
		Split->Set_Font(first->Font);
		float width = 0;
		float height = 0;
		first->Unknown_6D5B10(width, height);
		height = height + 1.0f;
		height = floor(height);
		LineHeight = height;
		FirstLineWidth = width;
		const AABoxClass &box = object->Get_Bounding_Box();
		int rows = box.Extent.Y * 2 / height;
		Width = box.Extent.X * 2;
		height /= 480.0f;
		float y = 0;
		first->Set_Offset(0, 0);
		for (rows--; rows > 0; rows--) {
			first = Create_NEW(new FontSys(Font.c_str(), top, NULL));
			Lines.push_back(first);
			y -= height;
			first->Set_Offset(0, y * 480.0f);
		}
		Update_Lines(true);
		// two dead reads (D272, not the client's; a third was free, NX7): spend the inline budget that sends the first push_back's insert(P, X) out of line
		first.Peek(); first.Peek();	// device (D302): dead-read x2, holds 0x671CB0 0x6736A0 0x6738A0 0x673970 0x673D30 0x673D80 0x673DC0 0x673E10 (Peek_Render_Obj() for RObj does not stand for them, D10)
	}
}
// @0x6720A0
bool TextEditorGadget::Is_Over(float x, float y)
{
	if (Slider) {
		if (Slider->Is_Held()) {
			SliderHeld = true;
			return false;
		}
		if (SliderHeld) {
			Update_Lines(false);
		}
	}
	return RenderObjGadgetClass::Is_Over(x, y);
}

// @0x672120
bool TextEditorGadget::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (Unknown_BE5F24 == this) {
		if (SliderHeld) {
			SliderHeld = false;
			return true;
		}
		if (!event->Is_Up()) {
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
		}
		if (mask & KEYBOARD) {
			if (!event->Is_Up()) {
				switch (event->Key) {
					case 0x26:
						Cursor_Up(true);
						break;
					case 0x22:
						Page_Down();
						break;
					case 0x28:
						Cursor_Down(true);
						break;
					case 0x21:
						Page_Up();
						break;
					case 0x24:
						Cursor_Home();
						break;
					case 0x23:
						Cursor_End();
						break;
					case 0x1B:
						Drop_Focus();
						break;
					default:
						if (Edit->Process_Key(event)) {
							Update_Lines(true);
						}
						break;
				}
			}
			GadgetClass::Action(event, x, y, mask);
			return true;
		}
		if (mask & (LEFTPRESS | LEFTRELEASE)) {
			GadgetClass::Action(event, x, y, mask);
			if (!RenderObjGadgetClass::Is_Over(x, y) || Unknown_6735A0(x, y)) {
				Drop_Focus();
			} else if (mask & LEFTPRESS) {
				Unknown_6732F0(x, y);
			}
		}
		return true;
	}
	if (mask & LEFTPRESS) {
		GadgetClass::Action(event, x, y, mask);
		SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
		Unknown_6732F0(x, y);
		Lines.size();		// device (D302): dead-read x1, holds 0x672120 (Take_Focus's inlined 0x672A60 out of line as in the client; Has_Focus() for the focus tests or Set_First_Text(false) in Take_Focus do not stand for it, D10)
		Take_Focus();
		return true;
	}
	return false;
}
// @0x6725B0
bool TextEditorGadget::Sticky_Acquire()
{
	if (GadgetClass::Sticky_Acquire()) {
		for (std::vector<RefCountPtr<FontSys> >::iterator it = Lines.begin(); it != Lines.end(); it++) {
			RefCountPtr<FontSys> line = *it;
			line->Set_Has_Focus(true);
		}
		return true;
	}
	return false;
}

// @0x672680
void TextEditorGadget::Sticky_Release()
{
	GadgetClass::Sticky_Release();
	for (std::vector<RefCountPtr<FontSys> >::iterator it = Lines.begin(); it != Lines.end(); it++) {
		RefCountPtr<FontSys> line = *it;
		line->Set_Has_Focus(false);
	}
	Cursor->Hide();
}

// @0x672740
void TextEditorGadget::Add_Layer()
{
	RefCountPtr<SceneClass> scene = Create_Peek(Layer.Peek_Scene());
	Cursor->Set_Scene(scene);
}

// @0x6727E0
void TextEditorGadget::Remove_Layer()
{
	Cursor->Set_Scene(NULL);
}

// @0x672870
std::string TextEditorGadget::Get_Text()
{
	char *string = Edit->Get_String();
	std::string text(string);
	delete string;
	return text;
}

// @0x6729B0
void TextEditorGadget::Set_Text(std::string &text)
{
	Edit->Set_String(const_cast<std::string &>(text));	// the client passes it as a reference
	Update_Lines(true);
	Slider->Set_Value(0, false);
}

// @0x6729F0
void TextEditorGadget::Insert_Text(std::string &text)
{
	if (Unknown60) {
		Edit->Clear();
		Unknown60 = false;
	}
	Edit->Insert_String(const_cast<std::string &>(text));	// the client passes it as a reference
	Update_Lines(true);
}








// @0x672A60
void TextEditorGadget::Unknown_672A60()
{
	FAIL_IF(!Slider) {
		return;
	}
	TopLine = Slider->Value;
	Update_Lines(false);
}

// @0x672AD0
void TextEditorGadget::Update()
{
	if (Slider) {
		Slider->Unknown_66FD80(false);
	}
}

// @0x672B00
void TextEditorGadget::Update_Lines(bool split)
{
	if (split) {
		char *text = Edit->Get_String();
		Split->Split(text, (float)Width, Edit->Cursor - Edit->String);
		delete text;
		CursorLine = Split->CursorLine;
		CursorColumn = Split->CursorColumn;
		LineCount = Split->Count();
		int rows = Lines.size();
		if (LineCount - rows <= 0) {
			TopLine = 0;
			if (Slider) {
				Slider->Set_Range(0, 0, true);
			}
		} else {
			if (CursorLine < TopLine) {
				TopLine = CursorLine;
			}
			if (CursorLine >= TopLine + rows) {
				TopLine = CursorLine - rows + 1;
			}
			if (Slider) {
				Slider->Set_Range((float)LineCount, (float)rows, true);
				Slider->Set_Value((float)TopLine, false);
			}
		}
	}
	int index = TopLine;
	bool shown = false;
	for (std::vector<RefCountPtr<FontSys> >::iterator it = Lines.begin(); it != Lines.end(); it++) {
		RefCountPtr<FontSys> line = *it;
		line->Change_Text(Split->Get(index), 0);
		if (index == CursorLine) {
			Cursor->Unknown_685AB0(line, CursorColumn, Edit->Get_Insert_Mode(), false);
			shown = true;
		}
		index++;
	}
	if (!shown || Unknown_BE5F24 != this) {
		Cursor->Hide();
	}
}

// @0x672DC0
bool TextEditorGadget::Cursor_Up(bool update)
{
	bool moved = false;
	if (CursorLine) {
		int length = strlen(Split->Get(CursorLine - 1));
		Edit->Move_Cursor(-(length < CursorColumn ? CursorColumn + 1 : length));
		moved = true;
	}
	if (update) {
		Update_Lines(true);
	}
	return moved;
}


// @0x672E40
bool TextEditorGadget::Cursor_Down(bool update)
{
	bool moved = false;
	if (CursorLine + 1 < LineCount) {
		int rest = strlen(Split->Get(CursorLine)) - CursorColumn;
		int next = strlen(Split->Get(CursorLine + 1));
		int move;	// NAME 2 builder: the cursor move
		if (CursorColumn >= next) {
			move = next + rest;
		} else {
			move = CursorColumn + rest;
		}
		Edit->Move_Cursor(move);
		moved = true;
	}
	if (update) {
		Update_Lines(true);
	}
	return moved;
}


// @0x672F00
bool TextEditorGadget::Page_Up()
{
	int count = Lines.size() - 1;
	while (count--) {
		Cursor_Up(false);
	}
	return Cursor_Up(true);
}

// @0x672FF0
void TextEditorGadget::Page_Down()
{
	int count = Lines.size() - 1;
	while (count--) {
		Cursor_Down(false);
	}
	Cursor_Down(true);
}

// @0x673040
bool TextEditorGadget::Cursor_Home()
{
	bool moved;
	if (CursorColumn) {
		moved = Edit->Move_Cursor(-CursorColumn);
		CursorColumn = 0;
	} else {
		moved = Edit->Set_Cursor_Position(0);
		CursorLine = 0;
	}
	if (moved) {
		Update_Lines(false);
		return true;
	}
	return false;
}

// @0x6730B0
bool TextEditorGadget::Cursor_End()
{
	const char *line = Split->Get(CursorLine);
	if (line) {
		int rest = strlen(line) - CursorColumn - 1;
		if (rest) {
			if (Edit->Move_Cursor(rest)) {
				CursorColumn += rest;
				Update_Lines(false);
				return true;
			}
		} else {
			if (Edit->Set_Cursor_Position(Edit->Get_Max_Len())) {
				Update_Lines(true);
				return true;
			}
		}
	}
	return false;
}

// @0x673150
void TextEditorGadget::Take_Focus()
{
	if (Unknown_BE5F24 != this && Unknown_BE5F24 == NULL) {
		if ((Unknown_BE5F34 & (LEFTPRESS | LEFTHELD | LEFTRELEASE | LEFTUP)) == 0) {
			Unknown_BE5F34 = 1;
		}
		Sticky_Acquire();
		Unknown_A8 = Unknown_42EE00(true);
		if (Unknown60) {
			Edit->Clear();
			Unknown60 = false;
		}
		Update_Lines(true);
		Unknown_672A60();
	}
}

// @0x673240
void TextEditorGadget::Drop_Focus()
{
	if (Unknown_BE5F24 == this) {
		Sticky_Release();
		Unknown_42EE00(Unknown_A8);
	}
}

// @0x673280
bool TextEditorGadget::Has_Focus()
{
	return Unknown_BE5F24 == this;
}

// @0x6732A0
bool TextEditorGadget::Unknown_6732A0()
{
	if (Unknown_BE5F24 != this) {
		Unknown_BE5F34 = 1;
		Delete();
		Sticky_Acquire();
		Unknown_A8 = Unknown_42EE00(true);
		return true;
	}
	return false;
}

// 0x6732F0 reads the offset through this layer: the client schedules the column's copy after the fcomp
static inline float Offset_From_First_Line(const TextEditorGadget *editor, float px) { return(px - editor->FirstLineWidth); }	// NAME 2 builder [editor 2 builder, px 2 builder]: what it returns
// @0x6732F0
void TextEditorGadget::Unknown_6732F0(float x, float y)
{
	const Matrix3D &tm = Get_Transform();
	float top = tm[1][3];
	float left = tm[0][3];
	float sx = x * 640.0f - 320.0f;
	float sy = 240.0f - y * 480.0f;
	float px = sx - left;
	float py = top - sy;
	int count = Split->Count();
	int row = py / LineHeight + TopLine;
	if (count == 0) {
		row = 0;
	} else if (row >= count - 1) {
		row = count - 1;
	}
	const char *line = Split->Get(row);
	int length = 0;
	if (line) {
		length = strlen(line);
	}
	RefCountPtr<FontSys> measure = Create_NEW(new FontSys(Font.c_str(), 0, NULL));	// NAME 2 builder: a text line used only to measure
	int column = 0;
	char buffer[1025];
	for (int i = 1; i < length; i++) {
		float width;
		float height;
		strncpy(buffer, line, i);
		buffer[i] = '\0';
		measure->Change_Text(buffer, 0);
		measure->Unknown_6D5B10(width, height);
		column = i;
		if (width >= Offset_From_First_Line(this, px)) {
			break;
		}
	}
	CursorLine = row;
	CursorColumn = column;
	length = column;
	for (int j = 0; j < row; j++) {
		const char *text = Split->Get(j);
		if (text) {
			length += strlen(text);
		}
	}
	Edit->Set_Cursor_Position(length);
	Update_Lines(false);
}
#include "sbaseview.h"	// StarbaseViewClass: SpaceClientClass::StarbaseView's type (0x6735A0)
#pragma auto_inline(off)	// device (D302): auto-inline, holds 0x672120 (0x6735A0 out of line: the client calls it from 0x672120)
// 0x6735A0: each arm tests its own view; VC6 merges the two equal tests into one and loads Client once before the branch
// @0x6735A0
bool TextEditorGadget::Unknown_6735A0(float x, float y)
{
	if (Client) {
		if (Client->Is_In_Space()) {
			StarbaseViewClass *view = Client->StarbaseView;	// NAME 2 builder: what it holds
			if (view && view->Get_Unknown34() && view->Get_Unknown34()->Unknown_5898F0(x, y)) {
				return true;
			}
		} else {
			UIViewClass *view = Client->MainView;	// NAME 2 builder: what it holds
			if (view && view->Get_Unknown34() && view->Get_Unknown34()->Unknown_5898F0(x, y)) {
				return true;
			}
		}
	}
	return false;
}
#pragma auto_inline(on)

/*
**	Reconstruction notes (gd_text_editor.cpp, client 0x671300-0x673EB0; __FILE__ 0xB8D6FC, FAIL_IF '!Slider' on the
**	client's line 361, D25: blank lines keep it there).
**
**	The object's bounds: <string>'s initialiser (workflow.md 3.3) ends the object before at 0x6712D0 and this one at
**	0x673EB0, with none between, and every gadget object of the range carries one. So Unknown_671300Class (0x671300-0x671790,
**	table 0xAFB278, no string of its own) sits in this object: D137, the placement is evidence of bounds only, the header
**	unknown_671300.h is interim. The table 0xAFB3D4 follows 0xAFB278 in .rdata.
**
**	The rest of the object: std::vector<RefCountPtr<FontSys> >'s instances 0x673620-0x673E80 and the initialiser.
*/
