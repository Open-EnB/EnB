// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\dynamic_window_render_object.h (name assumed from
**	dynamic_window_render_object.cpp, whose __FILE__ is 0xB76D68; the client holds no string of this header)
**
**	The dynamic windows' building blocks, declared as far as dynamic_window_background.cpp and
**	dynamic_window_class.cpp use them (DW1, 2026-11-01). Interim placement (D137): the element and the
**	container interface may sit in a header of their own; dynamic_window_render_object.cpp is the base's
**	file (0x51C930-0x51D240).
**
**	  DynamicWindowElement       a ref-counted piece of a window (22 slots; the tables 0xAED490,
**	                                  0xAEDB84 have those, 0xAED8D0 / 0xAED374 / 0xAED40C two more)
**	  DynamicWindowContainerClass     the interface a parent gives its children (3 slots, pure: 0xAED3E8)
**	  RenderObjectDynamicWindow  an element shown by a render object (constructor 0x51C930, table
**	                                  0xAED8D0, 0x4C bytes; FAIL_IF '!RenderObject' on its lines 129 / 215)
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DYNAMIC_WINDOW_RENDER_OBJECT_H  // NAME 2 d24 [dynamic_window_render_object.h]: header name assumed from the client's dynamic_window_render_object.cpp
#define DYNAMIC_WINDOW_RENDER_OBJECT_H

#include "..\..\wwlib\refcount.h"
#include "vector2.h"
#include "vector3.h"
#include "aabox.h"
#include "..\..\wwlib\ref_ptr.h"

class RenderObjClass;
class SceneClass;
class DynamicWindowElement;

// The parent side of an element (the background and the window: +0x4C; the rows and columns: +0x08)
class DynamicWindowContainerClass  // NAME 1: from the asserts' 'child' / 'parent' (0x516CA0, 0x51CD50)
{
public:
	virtual void On_Child_Modified(DynamicWindowElement &child) = 0;							// +0x00 (0x516CA0: 'Contents.Peek() == &child')  // NAME 5 thunk probable [child 1]; was Child_Changed
	virtual void Remove_All(bool recursive) = 0;										// +0x04 (0x516CF0)  // NAME 5 thunk probable [recursive 1]; was Remove_All_Children
	virtual bool Remove(const RefCountPtr<DynamicWindowElement> &child) = 0;		// +0x08 (0x516D70: FAIL_IF '!child')  // NAME 5 thunk probable [child 2] ; was Remove_Child
};
inline unsigned int Or_Flags(unsigned int &dest, unsigned int bits) { dest |= bits; return(dest); }	// the four elements' Set_Flags / Set_Alignment share it (one shape in four units, DV5)  // NAME 2 builder [dest 2, bits 2]: ORs bits in, returns the result  // PLACEMENT: provisional (D137): one inline for the four elements (DV5); the client's header for it is not shown
// A piece of a window (abstract: 22 slots; the render-object elements add +0x58 / +0x5C)
class DynamicWindowElement : public RefCountClass  // NAME 5 thunk confirmed
{
public:
	// +0x04: the destructor, implicit (RefCountClass's is virtual): the client emits its ??_G behind the derived classes' (0x51B370 after 0x51B340)
	virtual void Set_Min_Size(const Vector2 &min_size) = 0;									// +0x08  // NAME 1 [Set_Min_Size, min_size]: 0x5168F0's 'contents_min_size'
	virtual void Set_Flags(unsigned int flags) = 0;												// +0x0C  // NAME 1 [Set_Flags, flags]: ORs into +0x3C
	virtual void Clear_Flags(unsigned int flags) = 0;											// +0x10  // NAME 1 [Clear_Flags, flags]: clears bits of +0x3C
	virtual void Set_Alignment(unsigned int flags) = 0;											// +0x14  // NAME 1 [Set_Alignment, flags]: replaces bits 0xF0 of +0x3C (0x516E00 reads 0x10-0x80 as alignment)
	virtual void Invalidate() = 0;																// +0x18  // NAME 1 [Invalidate]: sets the dirty flag and tells the parent
	virtual bool Is_Modified() const = 0;																// +0x1C  // NAME 5 thunk probable; was Is_Dirty
	virtual Vector2 Get_Min_Size() const = 0;															// +0x20  // NAME 1 [Get_Min_Size]: what 0x517C50 lays out with
	virtual bool Has_Flags(unsigned int flags) = 0;												// +0x24  // NAME 1 [Has_Flags, flags]
	virtual void Layout(const Vector2 &position, const Vector2 &size) = 0;						// +0x28  // NAME 1 [Layout, position, size]
	virtual Vector2 Get_Current_Size() const = 0;																// +0x2C  // NAME 5 thunk probable; was Get_Size
	virtual void Get_Bounding_Box(AABoxClass &box) const = 0;												// +0x30 (0x51CCB0)  // NAME 5 thunk probable [box 2] ; was Get_Bounds
	virtual void Set_Parent(DynamicWindowContainerClass *parent) = 0;							// +0x34 (0x51CD50: G_ASSERT '!Parent', FAIL_IF '!parent')  // NAME 1 [Set_Parent, parent]: the asserts'
	virtual void Clear_Parent() = 0;															// +0x38 (0x51CDD0)  // NAME 1 [Clear_Parent]
	virtual DynamicWindowContainerClass *Get_Container() = 0;									// +0x3C  // NAME 1 [Get_Container]
	virtual void Add_Scene(SceneClass *scene) = 0;											// +0x40  // NAME 5 thunk probable [scene 2] ; was Add_To_Scene
	virtual void Remove_Scene() = 0;														// +0x44  // NAME 5 thunk probable; was Remove_From_Scene
	virtual SceneClass *Peek_Scene() const = 0;														// +0x48 (0x51CEC0: the render object's)  // NAME 1 [Peek_Scene]: RenderObjClass's
	virtual void Set_Sort_Level(int level) = 0;														// +0x4C  // NAME 5 thunk probable [level 2] ; was Set_Level
	virtual int Get_Sort_Level() const = 0;																// +0x50  // NAME 5 thunk probable; was Get_Level
	virtual void Set_Position(const Vector2 &position) = 0;										// +0x54  // NAME 1 [Set_Position, position]
};

// An element shown by a render object (0x4C bytes)
class RenderObjectDynamicWindow : public DynamicWindowElement  // NAME 5 thunk A; was DynamicWindowRenderObjectClass: 11 of 34 thunk slots, chance 1.2e-25
{
public:
	RenderObjectDynamicWindow(unsigned int flags);											// 0x51C930  // NAME 5 thunk A [flags 1 neutral]: the class; +0x3C
	virtual ~RenderObjectDynamicWindow();													// 0x51C9D0  // NAME 5 thunk A: ??1RenderObjectDynamicWindow@@UAE@XZ on order

	virtual void Set_Min_Size(const Vector2 &min_size);										// +0x08 0x51CA50  // NAME 2 builder [min_size 2]: thunk miss at 0x51CA50
	virtual void Set_Flags(unsigned int flags);													// +0x0C 0x51CA80  // NAME 2 builder [flags 2]: thunk miss
	virtual void Clear_Flags(unsigned int flags);												// +0x10 0x51CAB0  // NAME 2 builder [flags 2]: thunk miss
	virtual void Set_Alignment(unsigned int flags);												// +0x14 0x51CAE0  // NAME 2 builder [flags 2]: thunk miss
	virtual void Invalidate();																	// +0x18 0x51CB20  // NAME 2 builder: thunk miss
	virtual bool Is_Modified() const;																	// +0x1C 0x51CB50  // NAME 5 thunk probable; was Is_Dirty
	virtual Vector2 Get_Min_Size() const;																// +0x20 0x51CB70  // NAME 5 thunk probable: on order in the class test (slot 0x410CF8)
	virtual bool Has_Flags(unsigned int flags);													// +0x24 0x51CBE0  // NAME 2 builder [flags 2]: thunk miss
	virtual void Layout(const Vector2 &position, const Vector2 &size);							// +0x28 0x51CC10  // NAME 5 thunk probable [position 2, size 2]
	virtual Vector2 Get_Current_Size() const;																	// +0x2C 0x51CC80  // NAME 5 thunk probable; was Get_Size
	virtual void Get_Bounding_Box(AABoxClass &box) const;													// +0x30 0x51CCB0 (FAIL_IF '!RenderObject')  // NAME 5 thunk probable [box 2] ; was Get_Bounds
	virtual void Set_Parent(DynamicWindowContainerClass *parent);								// +0x34 0x51CD50  // NAME 2 builder [parent 2]: thunk miss
	virtual void Clear_Parent();																// +0x38 0x51CDD0  // NAME 2 builder: thunk miss
	virtual DynamicWindowContainerClass *Get_Container();										// +0x3C 0x51CE20  // NAME 2 builder: thunk miss
	virtual void Add_Scene(SceneClass *scene);												// +0x40 0x51CE40  // NAME 5 thunk probable [scene 2] ; was Add_To_Scene
	virtual void Remove_Scene();															// +0x44 0x51CE90  // NAME 5 thunk probable; was Remove_From_Scene
	virtual SceneClass *Peek_Scene() const;															// +0x48 0x51CEC0  // NAME 5 thunk probable
	virtual void Set_Sort_Level(int level);															// +0x4C 0x51CEE0  // NAME 5 thunk probable [level 2] ; was Set_Level
	virtual int Get_Sort_Level() const;																	// +0x50 0x51CF10  // NAME 5 thunk probable; was Get_Level
	virtual void Set_Position(const Vector2 &position);											// +0x54 0x51CF30  // NAME 5 thunk probable [position 2]
	protected: virtual void Set_Render_Object(const RefCountPtr<RenderObjClass> &robj); public:					// +0x58 0x51CFD0  // NAME 5 thunk probable [robj 1 neutral]: retail declares it protected (MAE)
	virtual Vector2 Fit_Size(const Vector2 &position, const Vector2 &size);						// +0x5C 0x51D160  // NAME 1 neutral [position 2, size 2]: thunk miss; Layout asks it where the content goes

	void Replace_Render_Object(const RefCountPtr<RenderObjClass> &robj);						// 0x51D060 (keeps the old one's position)  // NAME 1 neutral [robj 1 neutral]: thunk miss
	void Update_Bounds(const RefCountPtr<RenderObjClass> &robj);								// 0x51D0D0 (from the model's object-space box)  // NAME 1 neutral [robj 1 neutral]: thunk miss
	const RefCountPtr<RenderObjClass> &Get_Render_Object() const { return(RenderObject); }			// (inline: the message box 0x5875C0 / 0x588DC0 reads +0x08)  // NAME 1 [Get_Render_Object]

protected:
	RefCountPtr<RenderObjClass> RenderObject;													// +0x08 (FAIL_IF '!RenderObject')
	Vector2 MinSize;																			// +0x0C  // NAME 3 agree qwen+sonnet: Set_Min_Size's
	Vector2 NaturalSize;																		// +0x14  // NAME 3 agree qwen+sonnet: twice the model's box extent (0x51D0D0)
	Vector2 Size;																				// +0x1C  // NAME 3 agree qwen+sonnet: Get_Size's
	Vector3 Offset;																				// +0x24  // NAME 3 agree qwen+sonnet: Set_Position adds it (the model's top-left corner, 0x51D0D0)
	Vector3 LayoutOffset;																		// +0x30  // NAME 3 agree qwen+sonnet: Layout's Fit_Size result
	unsigned int Flags;																			// +0x3C  // NAME 1 [Flags]
	bool Dirty;																					// +0x40  // NAME 1 [Dirty]
	int Level;																					// +0x44  // NAME 1 [Level]
	DynamicWindowContainerClass *Parent;														// +0x48 (G_ASSERT '!Parent')
};

#endif
