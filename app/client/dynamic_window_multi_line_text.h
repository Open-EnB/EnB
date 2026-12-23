// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\dynamic_window_multi_line_text.h (name assumed from
**	dynamic_window_multi_line_text.cpp, whose __FILE__ is 0xB76C68; the client holds no string of this header)
**
**	A dynamic window's wrapped text: the text split to the element's width (SplitStringFontClass), one
**	DynamicWindowTextClass per line, a window of DisplayedLines lines from TopLineIndex (table 0xAED784,
**	its container side 0xAED774 at +0x08; 0x84 bytes; constructor 0x51B180, destructor 0x51B3A0; made by
**	Create 0x51AFA0).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DYNAMIC_WINDOW_MULTI_LINE_TEXT_H  // NAME 2 d24 [dynamic_window_multi_line_text.h]: header name assumed from the client's dynamic_window_multi_line_text.cpp
#define DYNAMIC_WINDOW_MULTI_LINE_TEXT_H

#include "dynamic_window_render_object.h"
#include <string>
#include <vector>

class FontSys;

class MultiLineTextDynamicWindow : public DynamicWindowElement, public DynamicWindowContainerClass  // NAME 5 thunk confirmed: 17 of 37 slots, chance 3.9e-52; was DynamicWindowMultiLineTextClass
{
public:
	MultiLineTextDynamicWindow(const std::string &font_name, const RefCountPtr<FontSys> &sample_font, const Vector2 &min_size, unsigned int flags);	// 0x51B180 (G_ASSERT 'CharacterHeight > 0')  // NAME 3 agree qwen+sonnet [font_name 1 neutral, sample_font 1 neutral, min_size 1 neutral, flags 1 neutral]: the FAIL_IFs'; Set_Desired_Size's; the base's
	virtual ~MultiLineTextDynamicWindow();													// +0x04 0x51B3A0 (deleting 0x51B340)  // NAME 2 builder

	static RefCountPtr<MultiLineTextDynamicWindow> Create(const std::string &font_name, const Vector2 &min_size, unsigned int flags);	// 0x51AFA0 (FAIL_IF 'font_name.empty()', '!sample_font')  // NAME 1 [Create, font_name 2, min_size 2, flags 2]
	void Set_Text(const std::string &text);														// 0x51B560  // NAME 1 [Set_Text, text]
	void Scroll_Up();																			// 0x51C390 (FAIL_IF 'TopLineIndex <= 0')  // NAME 1 [Scroll_Up]
	void Scroll_Down();																			// 0x51C470 (FAIL_IF 'Lines.size() > TopLineIndex + DisplayedLines')  // NAME 1 [Scroll_Down]

	virtual void Set_Desired_Size(const Vector2 &min_size);  // NAME 5 thunk confirmed [min_size 2]; was Set_Min_Size
	virtual void Set_Flags(unsigned int flags);
	virtual void Clear_Flags(unsigned int flags);
	virtual void Set_Alignment(unsigned int flags);
	virtual void Invalidate();
	virtual bool Is_Modified() const;  // NAME 2 builder
	virtual Vector2 Get_Min_Size() const;
	virtual bool Has_Flags(unsigned int flags);
	virtual void Layout(const Vector2 &position, const Vector2 &size);							// (FAIL_IF 'height <= 0')
	virtual Vector2 Get_Current_Size() const;  // NAME 2 builder
	virtual void Get_Bounding_Box(AABoxClass &box) const;  // NAME 2 builder [box 2]
	virtual void Set_Parent(DynamicWindowContainerClass *parent);
	virtual void Clear_Parent();
	virtual DynamicWindowContainerClass *Get_Container();
	virtual void Add_Scene(SceneClass *scene);  // NAME 2 builder [scene 2]
	virtual void Remove_Scene();  // NAME 2 builder
	virtual SceneClass *Peek_Scene() const;
	virtual void Set_Sort_Level(int level);  // NAME 2 builder [level 2]
	virtual int Get_Sort_Level() const;  // NAME 2 builder
	virtual void Set_Position(const Vector2 &position);

	virtual void On_Child_Modified(DynamicWindowElement &child);								// +0x08 +0x00 0x51BDE0  // NAME 5 thunk probable [child 2] ; was Child_Changed
	virtual void Remove_All(bool recursive);											// +0x08 +0x04 0x51BE00 (G_ASSERT(0))  // NAME 5 thunk probable [recursive 2] ; was Remove_All_Children
	virtual bool Remove(const RefCountPtr<DynamicWindowElement> &child);  // NAME 2 builder [child 2]: +0x08 +0x08 0x51BE30 (G_ASSERT(0))

protected:
	void Refresh();																				// 0x51BE60 (re-split at the laid-out width, then tell the parent)  // NAME 1 [Refresh]
	void Clear_Lines();																			// 0x51BEE0  // NAME 1 [Clear_Lines]
	void Split_Lines(float width);																// 0x51BFB0 (FAIL_IF 'CharacterHeight <= 0', '!line_element')  // NAME 1 [Split_Lines, width]
	void Position_Lines();																		// 0x51C580  // NAME 1 [Position_Lines]

	bool Dirty;																					// +0x0C  // NAME 1 [Dirty]
	DynamicWindowContainerClass *Parent;														// +0x10 (G_ASSERT '!Parent')
	SceneClass *Scene;																			// +0x14  // NAME 1 [Scene]
	int Level;																					// +0x18  // NAME 1 [Level]
	std::string FontName;																		// +0x1C ('font_name')
	RefCountPtr<FontSys> SampleFont;														// +0x2C ('sample_font')
	float CharacterHeight;																		// +0x30 (G_ASSERT 'CharacterHeight > 0')
	Vector2 MinSize;																			// +0x34  // NAME 1 [MinSize]
	Vector2 Size;																				// +0x3C  // NAME 1 [Size]
	Vector2 LayoutPosition;																		// +0x44  // NAME 1 [LayoutPosition]
	Vector2 Position;																			// +0x4C  // NAME 1 [Position]
	unsigned int Flags;																			// +0x54  // NAME 1 [Flags]
	std::string Text;																			// +0x58  // NAME 1 [Text]
	std::vector< RefCountPtr<DynamicWindowElement> > Lines;								// +0x68 (FAIL_IF 'Lines.size() > ...')
	RefCountPtr<DynamicWindowElement> Unknown78;											// +0x78 (released by the destructor)  // NAME 1: neutral
	unsigned int TopLineIndex;																			// +0x7C (FAIL_IF 'TopLineIndex <= 0')
	unsigned int DisplayedLines;																			// +0x80 (FAIL_IF '... TopLineIndex + DisplayedLines')
};

#endif
