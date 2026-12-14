// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\dynamic_window_vertical.h (name assumed from
**	dynamic_window_vertical.cpp, whose __FILE__ is 0xB77010; the client holds no string of this header)
**
**	A column: elements one above the other (table 0xAEDB84, its container side 0xAEDB74 at +0x08; 100 bytes; constructor 0x51EAE0,
**	destructor 0x51EBA0). It has 22 element slots: no render object of its own.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DYNAMIC_WINDOW_VERTICAL_H  // NAME 2 d24 [dynamic_window_vertical.h]: header name assumed from the client's dynamic_window_vertical.cpp
#define DYNAMIC_WINDOW_VERTICAL_H

#include "dynamic_window_render_object.h"
#include <vector>

class VerticalDynamicWindow : public DynamicWindowElement, public DynamicWindowContainerClass  // NAME 5 thunk confirmed [VerticalDynamicWindow 2]: class from file (D24), dynamic_window_vertical.cpp
{
public:
	VerticalDynamicWindow(unsigned int flags);											// 0x51EAE0  // NAME 3 agree qwen+sonnet [flags]: +0x50
	virtual ~VerticalDynamicWindow();													// +0x04 0x51EBA0

	void Insert_Element(const RefCountPtr<DynamicWindowElement> &element, int index);	// 0x51ECD0 (FAIL_IF '!element')  // NAME 1 [Insert_Element, element, index]
	void Add_Element(const RefCountPtr<DynamicWindowElement> &element);				// 0x51EEE0 (at the end)  // NAME 1 [Add_Element, element]

	virtual void Set_Desired_Size(const Vector2 &min_size);  // NAME 5 thunk confirmed [min_size 2]; was Set_Min_Size
	virtual void Set_Flags(unsigned int flags);	// NAME 3 agree qwen+sonnet [flags]
	virtual void Clear_Flags(unsigned int flags);	// NAME 3 agree qwen+sonnet [flags]
	virtual void Set_Alignment(unsigned int flags);	// NAME 3 agree qwen+sonnet [flags]
	virtual void Invalidate();
	virtual bool Is_Modified() const;  // NAME 5 thunk probable; was Is_Dirty
	virtual Vector2 Get_Min_Size() const;  // NAME 5 thunk confirmed
	virtual bool Has_Flags(unsigned int flags);	// NAME 3 agree qwen+sonnet [flags]
	virtual void Layout(const Vector2 &position, const Vector2 &size);						// (FAIL_IF 'excess_size.X < 0')
	virtual Vector2 Get_Current_Size() const;  // NAME 5 thunk probable; was Get_Size
	virtual void Get_Bounding_Box(AABoxClass &box) const;  // NAME 5 thunk probable [box 2] ; was Get_Bounds
	virtual void Set_Parent(DynamicWindowContainerClass *parent);
	virtual void Clear_Parent();
	virtual DynamicWindowContainerClass *Get_Container();
	virtual void Add_Scene(SceneClass *scene);  // NAME 5 thunk probable [scene 2] ; was Add_To_Scene
	virtual void Remove_Scene();  // NAME 5 thunk probable; was Remove_From_Scene
	virtual SceneClass *Peek_Scene() const;  // NAME 5 thunk confirmed
	virtual void Set_Sort_Level(int level);  // NAME 5 thunk probable [level 2] ; was Set_Level
	virtual int Get_Sort_Level() const;  // NAME 5 thunk probable; was Get_Level
	virtual void Set_Position(const Vector2 &position);

	virtual void On_Child_Modified(DynamicWindowElement &child);							// +0x08 +0x00  // NAME 5 thunk probable [child 2] ; was Child_Changed
	virtual void Remove_All(bool recursive);										// +0x08 +0x04  // NAME 5 thunk probable [recursive 2] ; was Remove_All_Children
	virtual bool Remove(const RefCountPtr<DynamicWindowElement> &child);		// +0x08 +0x08  // NAME 5 thunk probable [child 2] ; was Remove_Child

protected:
	public: void Calc_Content_Size(); protected:																// 0x51F850  // NAME 5 thunk probable; was Update_Content_Size

	std::vector< RefCountPtr<DynamicWindowElement> > Elements;						// +0x0C  // NAME 1 [Elements]
	Vector2 MinSize;																		// +0x1C  // NAME 3 agree qwen+sonnet: Set_Desired_Size's
	Vector2 ContentSize;																	// +0x24  // NAME 3 agree qwen+sonnet: the widest child, the heights summed
	bool ContentDirty;																		// +0x2C  // NAME 1 [ContentDirty]
	int FillXCount;																			// +0x30 (children with flag 2)  // NAME 1 [FillXCount]
	int FillYCount;																			// +0x34 (children with flag 4)  // NAME 1 [FillYCount]
	Vector2 Size;																			// +0x38  // NAME 3 agree qwen+sonnet: Layout's
	Vector2 Position;																		// +0x40  // NAME 3 agree qwen+sonnet: Set_Position's
	Vector2 LayoutPosition;																	// +0x48  // NAME 3 agree qwen+sonnet: Layout's
	unsigned int Flags;																		// +0x50  // NAME 1 [Flags]
	bool Dirty;																				// +0x54  // NAME 1 [Dirty]
	SceneClass *Scene;																		// +0x58  // NAME 3 agree qwen+sonnet: Peek_Scene's
	int Level;																				// +0x5C  // NAME 1 [Level]
	DynamicWindowContainerClass *Parent;													// +0x60 (G_ASSERT '!Parent')
};

#endif
