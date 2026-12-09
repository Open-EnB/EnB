// Earth & Beyond client (reconstruction): app\Client\dynamic_window_vertical.cpp (__FILE__ 0xB77010). Notes at the end of the file.
#include "dynamic_window_vertical.h"
#include "aabox.h"
#include "..\shared\g_assert.h"
#include <algorithm>

VerticalDynamicWindow::VerticalDynamicWindow(unsigned int flags) :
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

VerticalDynamicWindow::~VerticalDynamicWindow()
{
	Remove_All(false);
	Elements.clear();
}




















void VerticalDynamicWindow::Insert_Element(const RefCountPtr<DynamicWindowElement> &element, int index)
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

void VerticalDynamicWindow::Add_Element(const RefCountPtr<DynamicWindowElement> &element)
{
	Insert_Element(element, Elements.size());
}

void VerticalDynamicWindow::Set_Min_Size(const Vector2 &min_size)
{
	MinSize = min_size;
	Invalidate();
}
static inline unsigned int Set_Bits(unsigned int &dst, unsigned int bits) { dst |= bits; return(dst); }	// device (D302): inline-helper, holds 0x51EF50 0x51EFB0 (written out as (Flags |= bits) or a read after the store: residue 9 / 15; DV5)	// NAME 3 agree qwen+sonnet [dst 2, bits 2]; was Or_Flags: what it does (D185 variant: the returned copy keeps the client's second register)
void VerticalDynamicWindow::Set_Flags(unsigned int flags)
{
	unsigned int old_flags = Flags;
	unsigned int new_flags = Set_Bits(Flags, flags);
	if (new_flags != old_flags) {
		Invalidate();
	}
}


void VerticalDynamicWindow::Clear_Flags(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~flags;
	if (Flags != old_flags) {
		Invalidate();
	}
}

void VerticalDynamicWindow::Set_Alignment(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~0xF0;
	unsigned int new_flags = Set_Bits(Flags, flags & 0xF0);
	if (new_flags != old_flags) {
		Invalidate();
	}
}

void VerticalDynamicWindow::Invalidate()
{
	Dirty = true;
	ContentDirty = true;
	if (Parent != NULL) {
		Parent->On_Child_Modified(*this);
	}
}

bool VerticalDynamicWindow::Is_Modified()
{
	return Dirty;
}

Vector2 VerticalDynamicWindow::Get_Min_Size() const
{
	if (ContentDirty) {
		((VerticalDynamicWindow *)this)->Calc_Content_Size();
	}
	float x = max(MinSize.X, ContentSize.X);
	float y = max(MinSize.Y, ContentSize.Y);
	return Vector2(x, y);
}

bool VerticalDynamicWindow::Has_Flags(unsigned int flags)
{
	return (Flags & flags) == flags;
}

void VerticalDynamicWindow::Layout(const Vector2 &position, const Vector2 &size)
{
	LayoutPosition = position;
	Size = size;
	Vector2 min_size = Get_Min_Size();
	Vector2 excess_size = size - min_size;
















	FAIL_IF(excess_size.X < 0) { excess_size.X = 0; }
	FAIL_IF(excess_size.Y < 0) { excess_size.Y = 0; }
	if (FillYCount != 0) {
		excess_size.Y /= FillYCount;
	}

	float height = 0.0f;
	float y = position.Y;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (!*it) {
			y -= height;
			continue;
		}
		Vector2 element_position(position.X, y);
		Vector2 element_size = (*it)->Get_Min_Size();
		height = element_size.Y;
		if ((*it)->Has_Flags(4)) {
			element_size.Y += excess_size.Y;
		}
		float extra = size.X - element_size.X;
		if ((*it)->Has_Flags(2)) {
			element_size.X = size.X;
		} else if ((*it)->Has_Flags(0x20)) {
			element_position.X += extra;
		} else if (!(*it)->Has_Flags(0x10)) {
			element_position.X += extra * 0.5f;
		}
		(*it)->Layout(element_position, element_size);
		y -= element_size.Y;
	}
}

Vector2 VerticalDynamicWindow::Get_Current_Size()
{
	return Size;
}

void VerticalDynamicWindow::Get_Bounding_Box(AABoxClass &box)  // NAME 5 thunk probable [box 2]
{
	Vector2 position = Position + LayoutPosition;
	box.Extent.X = Size.X * 0.5f;
	box.Extent.Y = Size.Y * 0.5f;
	box.Extent.Z = 0.0f;
	box.Center.X = position.X + box.Extent.X;
	box.Center.Y = position.Y - box.Extent.Y;
}


















void VerticalDynamicWindow::Set_Parent(DynamicWindowContainerClass *parent)
{
	G_ASSERT(!Parent);
	FAIL_IF(!parent) return;
	Parent = parent;
	Invalidate();
}



void VerticalDynamicWindow::Clear_Parent()
{
	FAIL_IF(!Parent) return;
	Invalidate();
	Parent = NULL;
}

DynamicWindowContainerClass *VerticalDynamicWindow::Get_Container()
{
	return this;
}

void VerticalDynamicWindow::Add_Scene(SceneClass *scene)  // NAME 5 thunk probable [scene 2]
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (it != NULL) {
			(*it)->Remove_Scene();
			(*it)->Add_Scene(scene);
		}
	}
}

void VerticalDynamicWindow::Remove_Scene()
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (it != NULL) {
			(*it)->Remove_Scene();
		}
	}
}

SceneClass *VerticalDynamicWindow::Peek_Scene() const
{
	return Scene;
}

void VerticalDynamicWindow::Set_Sort_Level(int level)  // NAME 5 thunk probable [level 2]
{
	Level = level;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (it != NULL) {
			(*it)->Set_Sort_Level(level);
		}
	}
}

int VerticalDynamicWindow::Get_Sort_Level()
{
	return Level;
}

void VerticalDynamicWindow::Set_Position(const Vector2 &position)
{
	Position = position;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (it != NULL) {
			(*it)->Set_Position(position);
		}
	}
}

void VerticalDynamicWindow::On_Child_Modified(DynamicWindowElement &child)  // NAME 5 thunk probable [child 2]
{
	FillXCount = 0;
	FillYCount = 0;
	Flags &= ~6;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (*it) {
			if ((*it)->Has_Flags(2) && ++FillXCount == 0) {
				Set_Flags(2);
			}
			if ((*it)->Has_Flags(4) && ++FillYCount == 0) {
				Set_Flags(4);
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

void VerticalDynamicWindow::Remove_All(bool recursive)  // NAME 5 thunk probable [recursive 2]
{
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (it != NULL) {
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

bool VerticalDynamicWindow::Remove(const RefCountPtr<DynamicWindowElement> &child)  // NAME 5 thunk probable [child 2]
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
// 0x51F850
void VerticalDynamicWindow::Calc_Content_Size()
{
	ContentSize.X = 0.0f;
	ContentSize.Y = 0.0f;
	for (std::vector< RefCountPtr<DynamicWindowElement> >::iterator it = Elements.begin(); it != Elements.end(); ++it) {
		if (!*it) {
			Vector2 *content = &ContentSize;
			content->Y = ContentSize.Y;
		} else {
			Vector2 element_size = (*it)->Get_Min_Size();
			ContentSize.Y += element_size.Y;
			if (element_size.X > ContentSize.X) {
				ContentSize.X = element_size.X;
			}
		}
	}
	ContentDirty = false;
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x51EAE0-0x51F8B5: the column. The constructor 0x51EAE0 (table 0xAEDB84, container side
**	0xAEDB74), deleting destructor 0x51EB70, destructor 0x51EBA0, Insert_Element 0x51ECD0 (FAIL_IF
**	'!element' on line 52), Add_Element 0x51EEE0, the slots 0x51EF20-0x51F5B0 (FAIL_IF 'excess_size.X < 0'
**	on 163, G_ASSERT '!Parent' on 229, FAIL_IF '!parent' on 230, FAIL_IF '!Parent' on 239), the container
**	slots 0x51F600 / 0x51F6D0 / 0x51F7C0 and Update_Content_Size 0x51F850. The client's loops test the
**	iterator itself in Add_To_Scene / Remove_From_Scene / Set_Level / Set_Position / Remove_All
**	('if (it)'), the element in On_Child_Modified, Layout and Update_Content_Size. dynamic_window_horizontal.cpp
**	is the same file with X and Y exchanged, except that the row's five loops above test the element.
*/
