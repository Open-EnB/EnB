// Earth & Beyond client (reconstruction): app\Client\dynamic_window_multi_line_text.cpp (__FILE__ 0xB76C68). Notes at the end of the file.
#include "dynamic_window_multi_line_text.h"
#include "dynamic_window_text.h"
#include "fontmanager.h"
#include "aabox.h"
#include "..\shared\split_string_font.h"
#include "..\shared\g_assert.h"




















RefCountPtr<MultiLineTextDynamicWindow> MultiLineTextDynamicWindow::Create(const std::string &font_name, const Vector2 &min_size, unsigned int flags)  // NAME 2 builder [font_name 2, min_size 2, flags 2]
{
	FAIL_IF(font_name.empty()) return NULL;

	RefCountPtr<FontSys> sample_font = Create_NEW(new FontSys(font_name.c_str(), 0, "W"));

	FAIL_IF(!sample_font) return NULL;

	return Create_NEW(new MultiLineTextDynamicWindow(font_name, sample_font, min_size, flags));
}





MultiLineTextDynamicWindow::MultiLineTextDynamicWindow(const std::string &font_name, const RefCountPtr<FontSys> &sample_font, const Vector2 &min_size, unsigned int flags) :
	Dirty(false),
	Parent(NULL),
	Scene(NULL),
	Level(0),
	FontName(font_name),
	SampleFont(sample_font),
	CharacterHeight(0.0f),
	MinSize(min_size),
	Size(0.0f, 0.0f),
	LayoutPosition(0.0f, 0.0f),
	Position(0.0f, 0.0f),
	Flags(flags),
	Text(""),
	Lines(),
	Unknown78(),
	TopLineIndex(0),
	DisplayedLines(0)
{
	float width = 0.0f;
	SampleFont->Unknown_6D5A80(width, CharacterHeight);
	G_ASSERT(CharacterHeight > 0);
}
// 0x51B3A0
MultiLineTextDynamicWindow::~MultiLineTextDynamicWindow()  // NAME 2 builder
{
	Clear_Lines();
}







void MultiLineTextDynamicWindow::Set_Text(const std::string &text)  // NAME 2 builder [text 2]
{
	Text = text;
	Dirty = true;
	Refresh();
}

void MultiLineTextDynamicWindow::Set_Desired_Size(const Vector2 &min_size)
{
	MinSize = min_size;
	Refresh();
	Invalidate();
}

void MultiLineTextDynamicWindow::Set_Flags(unsigned int flags)  // NAME 2 builder [flags 2]
{
	unsigned int old_flags = Flags;
	unsigned int new_flags = Or_Flags(Flags, flags);

	if (new_flags != old_flags) {
		Invalidate();
	}
}

void MultiLineTextDynamicWindow::Clear_Flags(unsigned int flags)  // NAME 2 builder [flags 2]
{
	unsigned int old_flags = Flags;
	Flags &= ~flags;
	if (Flags != old_flags) {
		Invalidate();
	}
}

void MultiLineTextDynamicWindow::Set_Alignment(unsigned int flags)  // NAME 2 builder [flags 2]
{
	unsigned int old_flags = Flags;
	Flags &= ~0xF0;
	unsigned int new_flags = Or_Flags(Flags, flags & 0xF0);
	if (new_flags != old_flags) {
		Invalidate();
	}
}

void MultiLineTextDynamicWindow::Invalidate()  // NAME 2 builder
{
	Dirty = true;
	if (Parent != NULL) {
		Parent->On_Child_Modified(*this);
	}
}

bool MultiLineTextDynamicWindow::Is_Modified() const  // NAME 2 builder
{
	return Dirty;
}

Vector2 MultiLineTextDynamicWindow::Get_Min_Size() const  // NAME 2 builder
{
	return MinSize;
}

bool MultiLineTextDynamicWindow::Has_Flags(unsigned int flags)  // NAME 2 builder [flags 2]
{
	return (Flags & flags) == flags;
}

void MultiLineTextDynamicWindow::Layout(const Vector2 &position, const Vector2 &size)  // NAME 2 builder [position 2, size 2]
{
	Size = size;
	LayoutPosition = position;
	Split_Lines(size.X);
	float width = 0.0f;
	float height = 0.0f;
	SampleFont->Unknown_6D5A80(width, height);



	FAIL_IF(height <= 0) return;
	Vector2 line_position = position;
	Vector2 line_size(size.X, height);
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Lines.begin(); it != Lines.end(); ++it) {
		(*it)->Layout(line_position, line_size);
		line_position.Y -= height;
	}
	Dirty = false;
	Position_Lines();
}

Vector2 MultiLineTextDynamicWindow::Get_Current_Size() const  // NAME 2 builder
{
	return Size;
}

void MultiLineTextDynamicWindow::Get_Bounding_Box(AABoxClass &box) const  // NAME 2 builder [box 2]
{
	box.Extent.X = Size.X * 0.5f;
	box.Extent.Y = Size.Y * 0.5f;
	Vector2 position = Position + LayoutPosition;
	box.Center.X = position.X + box.Extent.X;
	box.Center.Y = position.Y - box.Extent.Y;
}









void MultiLineTextDynamicWindow::Set_Parent(DynamicWindowContainerClass *parent)  // NAME 2 builder [parent 2]
{
	G_ASSERT(!Parent);
	FAIL_IF(!parent) return;
	Parent = parent;
	Invalidate();
}


void MultiLineTextDynamicWindow::Clear_Parent()  // NAME 2 builder
{
	FAIL_IF(!Parent) return;
	Invalidate();
	Parent = NULL;
}

DynamicWindowContainerClass *MultiLineTextDynamicWindow::Get_Container()  // NAME 2 builder
{
	return NULL;
}

void MultiLineTextDynamicWindow::Add_Scene(SceneClass *scene)  // NAME 2 builder [scene 2]
{
	if (Scene != NULL) {
		Remove_Scene();
	}
	Scene = scene;
	int last = TopLineIndex + DisplayedLines - 1;
	for (int i = TopLineIndex; i <= last; i++) {
		Lines[i]->Add_Scene(scene);
	}
}

void MultiLineTextDynamicWindow::Remove_Scene()  // NAME 2 builder
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Lines.begin(); it != Lines.end(); ++it) {
		(*it)->Remove_Scene();
	}
	Scene = NULL;
}

SceneClass *MultiLineTextDynamicWindow::Peek_Scene() const  // NAME 2 builder
{
	return Scene;
}

void MultiLineTextDynamicWindow::Set_Sort_Level(int level)  // NAME 2 builder [level 2]
{
	Level = level;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Lines.begin(); it != Lines.end(); ++it) {
		(*it)->Set_Sort_Level(Level);
	}
}

int MultiLineTextDynamicWindow::Get_Sort_Level() const  // NAME 2 builder
{
	return Level;
}

void MultiLineTextDynamicWindow::Set_Position(const Vector2 &position)  // NAME 2 builder [position 2]
{
	Position = position;
	Position_Lines();
}

void MultiLineTextDynamicWindow::On_Child_Modified(DynamicWindowElement &child)  // NAME 5 thunk probable [child 2]
{
	Invalidate();
}















void MultiLineTextDynamicWindow::Remove_All(bool recursive)  // NAME 5 thunk probable [recursive 2]
{
	G_ASSERT(0);
}





bool MultiLineTextDynamicWindow::Remove(const RefCountPtr<DynamicWindowElement> &child)  // NAME 2 builder [child 2]
{
	G_ASSERT(0);
	return false;
}

void MultiLineTextDynamicWindow::Refresh()  // NAME 2 builder
{
	Vector2 size = Get_Current_Size();  // NAME 2 builder
	if (size.Y > 0) {
		if (Size.X > 0) {
			Split_Lines(Size.X);
		}
		MultiLineTextDynamicWindow::Invalidate();
	}
}

void MultiLineTextDynamicWindow::Clear_Lines()  // NAME 2 builder
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Lines.begin(); it != Lines.end(); ++it) {
		(*it)->Remove_Scene();
		(*it)->Clear_Parent();
	}
	Lines.clear();
	TopLineIndex = 0;
	DisplayedLines = 0;
}

void MultiLineTextDynamicWindow::Split_Lines(float width)  // NAME 2 builder [width 2]
{
	Clear_Lines();















	FAIL_IF(CharacterHeight <= 0) return;

	SplitStringFontClass split(SampleFont->Font, Text.c_str(), width, 0);	// NAME 2 builder
	split.Split_String(Text.c_str(), width, 0);
	int count = split.Count();
	float height = count * CharacterHeight;
	DisplayedLines = count;
	if (height > Size.Y) {
		Size.Y = height;
		Vector2 min_size = Get_Min_Size();
		min_size.Y = height;
		Set_Desired_Size(min_size);
	}

	unsigned int shown = 0;
	for (int i = 0; i < count; i++) {
		std::string line(split.Get(i));
		RefCountPtr<DynamicWindowElement> line_element = TextDynamicWindow::Create(FontName, line, Flags);  // NAME 2 builder: the text window for one visible line


















		FAIL_IF(!line_element) continue;
		Lines.push_back(line_element);
		line_element->Set_Sort_Level(Level);
		if (shown < DisplayedLines) {
			line_element->Add_Scene(Scene);
			shown++;
		}
		line_element->Set_Parent(this);
	}
}




void MultiLineTextDynamicWindow::Scroll_Up()  // NAME 2 builder
{
	FAIL_IF(TopLineIndex <= 0) return;
	TopLineIndex--;
	Lines[TopLineIndex + DisplayedLines]->Remove_Scene();
	Lines[TopLineIndex]->Add_Scene(Scene);
	Position_Lines();
}











void MultiLineTextDynamicWindow::Scroll_Down()  // NAME 2 builder
{
	FAIL_IF(Lines.size() > TopLineIndex + DisplayedLines) return;
	Lines[TopLineIndex]->Remove_Scene();
	TopLineIndex++;
	Lines[TopLineIndex + DisplayedLines - 1]->Add_Scene(Scene);
	Position_Lines();
}

void MultiLineTextDynamicWindow::Position_Lines()  // NAME 2 builder
{
	Vector2 position = Position;
	position.Y += TopLineIndex * CharacterHeight;
	int last = TopLineIndex + DisplayedLines - 1;
	for (int i = TopLineIndex; i <= last; i++) {
		Lines[i]->Set_Position(position);
	}
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x51AEE0-0x51C650: the wrapped text. Create 0x51AFA0 (FAIL_IF 'font_name.empty()' on line 30,
**	'!sample_font' on 34; the sample font measures "W"), the constructor 0x51B180 (G_ASSERT 'CharacterHeight > 0'
**	on 64; the element's abstract table 0xAED7F0 is stored first, its deleting destructor 0x51B370), the
**	slots 0x51B340-0x51BD50 (FAIL_IF 'height <= 0' on 155, G_ASSERT '!Parent' on 190, FAIL_IF '!parent' on 191,
**	'!Parent' on 199), the container slots 0x51BDE0-0x51BE30 (G_ASSERT(0) on 274 / 283: a text has no
**	children), Refresh 0x51BE60, Clear_Lines 0x51BEE0, Split_Lines 0x51BFB0 (FAIL_IF 'CharacterHeight <= 0' on
**	327, '!line_element' on 363), Scroll_Up 0x51C390 (379), Scroll_Down 0x51C470 (398: the client scrolls when
**	the FAIL_IF's condition is false, i.e. only while every line is shown), Position_Lines 0x51C580; then the
**	template instances 0x51C600-0x51C780. 0x51AEE0 (a call through +0xA4's slot +0x30) and 0x51C800-0x51C910
**	(a render-object element with table 0xAED85C) are outside this file's classes and not rebuilt.
**	Every client function of the file is exact.
*/
