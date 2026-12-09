// Earth & Beyond client (reconstruction): app\Client\dynamic_window_horizontal.cpp (__FILE__ 0xB76AC4). Notes at the end of the file.
#include "dynamic_window_horizontal.h"
#include "aabox.h"
#include "..\shared\g_assert.h"
#include <algorithm>

HorizontalDynamicWindow::HorizontalDynamicWindow(unsigned int flags) :
	Elements(),
	MinSize(0.0f, 0.0f),
	ContentSize(0.0f, 0.0f),
	ContentDirty(false),
	FillXCount(0),
	FillYCount(0),
	Size(0.0f, 0.0f),
	Position(0.0f, 0.0f),
	LayoutPosition(0.0f, 0.0f),
	Flags(flags),
	Dirty(true),
	Scene(NULL),
	Level(0),
	Parent(NULL)
{
}

HorizontalDynamicWindow::~HorizontalDynamicWindow()
{
	Remove_All(false);
	Elements.clear();
}




















void HorizontalDynamicWindow::Insert_Element(const RefCountPtr<DynamicWindowElement> &element, int index)
{
	FAIL_IF(!element) return;
	if ((unsigned int)index < Elements.size()) {
		RefCountPtr<DynamicWindowElement> &old_element = Elements[index];
		if (old_element) {
			old_element->Remove_Scene();
			old_element->Clear_Parent();
		}
	}
	if ((unsigned int)index >= Elements.size()) {
		Elements.resize(index + 1);
	}
	Elements[index] = element;
	if (Scene != NULL) {
		element->Add_Scene(Scene);
	}
	element->Set_Sort_Level(Level);
	element->Set_Parent(this);
	Invalidate();
}

void HorizontalDynamicWindow::Add_Element(const RefCountPtr<DynamicWindowElement> &element)
{
	Insert_Element(element, Elements.size());
}

void HorizontalDynamicWindow::Set_Min_Size(const Vector2 &min_size)
{
	MinSize = min_size;
	Invalidate();
}
static inline unsigned int Or_Flags(unsigned int &dst, unsigned int bits) { dst |= bits; return(dst); }	// device (D302): inline-helper, holds 0x518B80 0x518BE0 (written out as (Flags |= bits): both lost, as in its three sibling files; DV5)	// NAME 2 builder [dst 2, bits 2]: what it does (D185 variant: the returned copy keeps the client's second register)
void HorizontalDynamicWindow::Set_Flags(unsigned int flags)
{
	unsigned int old_flags = Flags;
	unsigned int new_flags = Or_Flags(Flags, flags);
	if (new_flags != old_flags) {
		Invalidate();
	}
}


void HorizontalDynamicWindow::Clear_Flags(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~flags;
	if (Flags != old_flags) {
		Invalidate();
	}
}

void HorizontalDynamicWindow::Set_Alignment(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~0xF0;
	unsigned int new_flags = Or_Flags(Flags, flags & 0xF0);
	if (new_flags != old_flags) {
		Invalidate();
	}
}

void HorizontalDynamicWindow::Invalidate()
{
	Dirty = true;
	ContentDirty = true;
	if (Parent != NULL) {
		Parent->On_Child_Modified(*this);
	}
}

bool HorizontalDynamicWindow::Is_Modified()
{
	return Dirty;
}

Vector2 HorizontalDynamicWindow::Get_Min_Size() const
{
	if (ContentDirty) {
		((HorizontalDynamicWindow *)this)->Update_Content_Size();
	}
	float x = max(MinSize.X, ContentSize.X);
	float y = max(MinSize.Y, ContentSize.Y);
	return Vector2(x, y);
}

bool HorizontalDynamicWindow::Has_Flags(unsigned int flags)
{
	return (Flags & flags) == flags;
}

void HorizontalDynamicWindow::Layout(const Vector2 &position, const Vector2 &size)
{
	LayoutPosition = position;
	Size = size;
	Vector2 min_size = Get_Min_Size();
	Vector2 excess_size = size - min_size;
















	FAIL_IF(excess_size.X < 0) { excess_size.X = 0; }
	FAIL_IF(excess_size.Y < 0) { excess_size.Y = 0; }
	if (FillXCount != 0) {
		excess_size.X /= FillXCount;
	}

	float width = 0.0f;
	float x = position.X;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (!*it) {
			x += width;
			continue;
		}
		Vector2 element_position(x, position.Y);
		Vector2 element_size = (*it)->Get_Min_Size();
		width = element_size.X;
		if ((*it)->Has_Flags(2)) {
			element_size.X += excess_size.X;
		}
		float extra = size.Y - element_size.Y;
		if ((*it)->Has_Flags(4)) {
			element_size.Y = size.Y;
		} else if ((*it)->Has_Flags(0x80)) {
			element_position.Y -= extra;
		} else if (!(*it)->Has_Flags(0x40)) {
			element_position.Y -= extra * 0.5f;
		}
		(*it)->Layout(element_position, element_size);
		x += element_size.X;
	}
}

Vector2 HorizontalDynamicWindow::Get_Current_Size()
{
	return Size;
}

void HorizontalDynamicWindow::Get_Bounding_Box(AABoxClass &box)  // NAME 5 thunk probable [box 2]
{
	Vector2 position = Position + LayoutPosition;
	box.Extent.X = Size.X * 0.5f;
	box.Extent.Y = Size.Y * 0.5f;
	box.Extent.Z = 0.0f;
	box.Center.X = position.X + box.Extent.X;
	box.Center.Y = position.Y - box.Extent.Y;
}


















void HorizontalDynamicWindow::Set_Parent(DynamicWindowContainerClass *parent)
{
	G_ASSERT(!Parent);
	FAIL_IF(!parent) return;
	Parent = parent;
	Invalidate();
}



void HorizontalDynamicWindow::Clear_Parent()
{
	FAIL_IF(!Parent) return;
	Invalidate();
	Parent = NULL;
}

DynamicWindowContainerClass *HorizontalDynamicWindow::Get_Container()
{
	return this;
}

void HorizontalDynamicWindow::Add_Scene(SceneClass *scene)  // NAME 5 thunk probable [scene 2]
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			(*it)->Remove_Scene();
			(*it)->Add_Scene(scene);
		}
	}
}

void HorizontalDynamicWindow::Remove_Scene()
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			(*it)->Remove_Scene();
		}
	}
}

SceneClass *HorizontalDynamicWindow::Peek_Scene() const
{
	return Scene;
}

void HorizontalDynamicWindow::Set_Sort_Level(int level)  // NAME 5 thunk probable [level 2]
{
	Level = level;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			(*it)->Set_Sort_Level(level);
		}
	}
}

int HorizontalDynamicWindow::Get_Sort_Level()
{
	return Level;
}

void HorizontalDynamicWindow::Set_Position(const Vector2 &position)
{
	Position = position;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			(*it)->Set_Position(position);
		}
	}
}

void HorizontalDynamicWindow::On_Child_Modified(DynamicWindowElement &child)  // NAME 5 thunk probable [child 2]
{
	FillXCount = 0;
	FillYCount = 0;
	Flags &= ~6;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			if ((*it)->Has_Flags(2)) {
				FillXCount++;
			}
			if ((*it)->Has_Flags(4)) {
				FillYCount++;
			}
		}
	}
	if (FillXCount != 0) {
		Flags |= 2;
	}
	if (FillYCount != 0) {
		Flags |= 4;
	}
	Invalidate();
}

void HorizontalDynamicWindow::Remove_All(bool recursive)  // NAME 5 thunk probable [recursive 2]
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			if (recursive) {
				DynamicWindowContainerClass *container = (*it)->Get_Container();
				if (container != NULL) {
					container->Remove_All(recursive);
				}
			}
			(*it)->Remove_Scene();
			(*it)->Clear_Parent();
		}
	}
	Elements.clear();
	Invalidate();
}

bool HorizontalDynamicWindow::Remove(const RefCountPtr<DynamicWindowElement> &child)  // NAME 5 thunk probable [child 2]
{
	std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = std::find(Elements.begin(), Elements.end(), child);
	if (it == Elements.end()) {
		return false;
	}
	child->Remove_Scene();
	child->Clear_Parent();
	Invalidate();
	*it = NULL;
	return true;
}
// 0x519460
void HorizontalDynamicWindow::Update_Content_Size()
{
	ContentSize.X = 0.0f;
	ContentSize.Y = 0.0f;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (!*it) {
			float *width = &ContentSize.X;
			*width = ContentSize.X;
		} else {
			Vector2 element_size = (*it)->Get_Min_Size();
			ContentSize.X += element_size.X;
			if (element_size.Y > ContentSize.Y) {
				ContentSize.Y = element_size.Y;
			}
		}
	}
	ContentDirty = false;
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x5186F0-0x5194C5: the row, dynamic_window_vertical.cpp with X and Y exchanged (the same
**	lines), except that the row's loops in Add_To_Scene 0x5190E0, Remove_From_Scene 0x519130, Set_Level
**	0x519190, Set_Position 0x5191F0 and Remove_All 0x5192E0 test the element ('if (*it)': the
**	client loads it and tests ecx), where the column's test the iterator; Remove_Child leaves a NULL in
**	the row (a message box's options, removed when the next box is built), so the column's form crashed
**	there (DynamicWindowClass::Set_Center on the second message box, MRC 2026-11-03).The constructor 0x5186F0 (table 0xAED490, container side 0xAED480), deleting destructor
**	0x518780, destructor 0x5187B0, Insert_Element 0x518900 (FAIL_IF '!element' on line 52), Add_Element
**	0x518B10, the slots 0x518B50-0x5191F0 (FAIL_IF 'excess_size.X < 0' on 163, G_ASSERT '!Parent' on 229,
**	FAIL_IF '!parent' on 230, FAIL_IF '!Parent' on 239), the container slots 0x519240 / 0x5192E0 / 0x5193D0
**	and Update_Content_Size 0x519460. The vector's template instances 0x519570-0x519A20 (size, resize's
**	insert and erase) follow.
*/
