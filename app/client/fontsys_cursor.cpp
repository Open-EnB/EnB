// Earth & Beyond client (reconstruction): app\client\fontsys_cursor.cpp. Notes at the end of the file.
#include "fontsys_cursor.h"
#include "fontmanager.h"
#include "font32bit.h"
#include "..\shared\g_assert.h"

#include "local_interface_sort.h"









#include "..\shared\unknown_4a1590.h"

RefCountPtr<FontSysCursor> Unknown_685680(InterfaceMemberClass *iface, const RefCountPtr<RenderObjClass> &unknown)  // NAME 1 neutral
{
	return Create_NEW(new FontSysCursor(iface, unknown));
}

FontSysCursor::FontSysCursor(InterfaceMemberClass *iface, const RefCountPtr<RenderObjClass> &unknown) :  // NAME 2 builder
	Rectangle3DClass(Vector4(0, 0.7f, 0.1f, 0.5f), Vector4(0, 0, 1, 1)),
	Scene(NULL),
	Interface(iface)
{
	SortLevel = 1;
	Disable_Sort();
}

FontSysCursor::~FontSysCursor()
{
	Hide();
	Interface = NULL;
}




void FontSysCursor::Set_Scene(const RefCountPtr<SceneClass> &scene)
{
	if (Peek_Scene()) {
		Remove();
	}
	Scene = scene;
}

void FontSysCursor::Unknown_685AB0(const RefCountPtr<FontSys> &line, int cursorpos, bool insert, bool center)
{
	if (Scene == NULL) {
		return;
	}























	FAIL_IF(!line) return;
	if (!Peek_Scene()) {
		LocalInterfaceSort sort(Interface);
		Add(Scene.Peek());
	}


	const char *text = line->Peek_Text();	// NAME 2 builder [text 2]
	FAIL_IF(!text) return;

	FontSys *style = line.Peek();
	int level = style->Get_Sort_Level() - 1;
	if (level <= 1) level = 1;
	Set_Sort_Level(level);

	char *buffer = new char[cursorpos + 2];
	Safe_Strncpy(buffer, cursorpos + 2, text);
	char c = buffer[cursorpos];
	int width = (int)(c ? style->Font->Get_Char_Width(c, 640.0f) : style->Font->Get_Char_Width('n', 640.0f)) + 1;
	if (width < 2) {
		width = 2;
	}
	buffer[cursorpos] = 0;
	int x = (int)style->Font->Get_Text_Width(buffer, 640.0f);
	float height = style->Font->Get_Char_Height(480.0f);

	Vector3 pos = line->Get_Text_Position();	// NAME 2 builder [pos 2]
	if (center) {
		pos.X -= (float)((int)style->Font->Get_Text_Width(text, 640.0f) / 2);
	}
	if (line->Info.Justify[0] == 0) {
		pos.Y += height * 0.5f;
	}
	if (insert) {
		Set_Rect(Vector4(x + pos.X, pos.Y - (height - 2.0f), (float)width, 2.0f));
	} else {
		Set_Rect(Vector4(x + pos.X, pos.Y, (float)width, height - 1.0f));
	}
	delete [] buffer;
}

void FontSysCursor::Hide()
{
	if (Peek_Scene()) {
		Remove();
	}
}

/*
**	Reconstruction notes (fontsys_cursor.cpp, client 0x685680-0x685E70; __FILE__ 0xB8FD0C, FAIL_IF on the
**	client's lines 78 ('!line') and 86 ('!text'); D25: blank lines keep them there).
**
**	FontSysCursor: a Rectangle3DClass in (0, 0.7, 0.1, 0.5) over (0, 0, 1, 1), sort level 1, unsorted.
**	0x685AB0 puts it into its scene (inside local_interface_sort.cpp's scope over the interface) at the
**	line's cursor: one level under the line, as wide as the character at the cursor (an 'n' at the end;
**	at least 2), at the width of the text before it; an underline 2 high when inserting, else the font's
**	height less one; centered lines move it back by half the text's width. 0x6857C0 / 0x685800 / 0x685840
**	are the inline virtuals this object emitted first (DynamicMeshClass's bounding volumes, Rectangle3DClass's
**	Class_ID); 0x685E00 is RefCountPtr's Create_NEW, 0x685E30 <string>'s guarded static (0xC416FC).
*/
