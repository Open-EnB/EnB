// Earth & Beyond client (reconstruction): app\Client\dynamic_window_class.cpp (__FILE__ 0xB76A30). Notes at the end of the file.
#include "dynamic_window_class.h"
#include "..\shared\g_assert.h"

DynamicWindowClass::DynamicWindowClass(const char *name, int unknown) :
	BackgroundDynamicWindow(name, 6),
	Rows(),
	RowElements(),
	Position(0.0f, 0.0f)
{
	Rows = Create_NEW(new VerticalDynamicWindow(6));
	Set_Contents(Rows);
}

DynamicWindowClass::~DynamicWindowClass()
{
	BackgroundDynamicWindow::Remove_All(true);
}

void DynamicWindowClass::Remove_All_Objects(bool recursive)  // NAME 2 builder
{
	Remove_All(recursive);
}






















void DynamicWindowClass::Add_Object(DynamicWindowElement *object, int row_index)
{
	FAIL_IF(!object) return;
	RefCountPtr<DynamicWindowElement> element = Create_Peek(object);
	Add_Element(element, row_index);
}


void DynamicWindowClass::Add_Object(RenderObjectDynamicWindow *object, int row_index)
{
	FAIL_IF(!object) return;
	RefCountPtr<DynamicWindowElement> element = Create_Peek((DynamicWindowElement *)object);
	Add_Element(element, row_index);
}


void DynamicWindowClass::Add_Element(const RefCountPtr<DynamicWindowElement> &element, int row_index)
{
	FAIL_IF(!element) return;
	if (row_index < 0) {
		row_index += RowElements.size();
		if (row_index < 0) {
			row_index = 0;
		}
	}
	for (int i = RowElements.size(); i <= row_index; i++) {
		RefCountPtr<HorizontalDynamicWindow> row = Create_NEW(new HorizontalDynamicWindow(2));
		Rows->Insert_Element(row, i);
		RowElements.push_back(row);
	}
	RowElements[row_index]->Add_Element(element);
}












bool DynamicWindowClass::Remove_Object(DynamicWindowElement *object, int row_index)
{
	FAIL_IF(!object) return false;
	RefCountPtr<DynamicWindowElement> element = Create_Peek(object);
	return Remove_Element(element, row_index);
}


bool DynamicWindowClass::Remove_Object(RenderObjectDynamicWindow *object, int row_index)
{
	FAIL_IF(!object) return false;
	RefCountPtr<DynamicWindowElement> element = Create_Peek((DynamicWindowElement *)object);
	return Remove_Element(element, row_index);
}


bool DynamicWindowClass::Remove_Element(const RefCountPtr<DynamicWindowElement> &element, int row_index)
{
	FAIL_IF(!element) return false;




	if (row_index < 0) {
		row_index += RowElements.size();
		FAIL_IF(row_index < 0) { row_index = 0; }
	}

	FAIL_IF((unsigned int)row_index >= RowElements.size()) return false;
	return RowElements[row_index]->Remove(element);
}

void DynamicWindowClass::Layout_Size(const Vector2 &size)
{
	BackgroundDynamicWindow::Layout(Vector2(0.0f, 0.0f), size);
}
static const float WINDOW_MARGIN = 5.0f;	// 0xAED3F8: the object's .rdata before its vtables, read by Set_Center  // NAME 2 builder
void DynamicWindowClass::Set_Center(Vector2 &center)
{
	if (Is_Modified()) {
		Vector2 min_size = Get_Min_Size();
		Layout_Size(min_size);
	}
	Vector2 size = Get_Current_Size();  // NAME 2 builder
	Vector2 position = center;
	position.X -= size.X * 0.5f;
	position.Y += size.Y * 0.5f;

	static Vector2 scr_size(640.0f, 480.0f);	// NAME 2 builder; was screen_size: an order fit (bssorder: Set_Center's six .bss entries in the client's order 0xBE5A10-0xBE5A2C with left_edge; 8 of 324 name pairs fit, a weak tiebreak)
	static float left_edge = WINDOW_MARGIN - scr_size.X * 0.5f;	// NAME 2 builder; was left: an order fit with scr_size (as scr_size's)
	static float right = scr_size.X * 0.5f - WINDOW_MARGIN;	// NAME 2 builder
	static float top = scr_size.Y * 0.5f - WINDOW_MARGIN;	// NAME 2 builder
	static float bottom = WINDOW_MARGIN - scr_size.Y * 0.5f;	// NAME 2 builder

	if (position.X < left_edge) {
		position.X = left_edge;
	} else if (position.X + size.X > right) {
		position.X = right - size.X;
	}
	if (position.Y > top) {
		position.Y = top;
	} else if (position.Y - size.Y < bottom) {
		position.Y = bottom + size.Y;
	}
	Set_Position(position);
	center.X += size.X * 0.5f;
	center.Y -= size.Y * 0.5f;
}

void DynamicWindowClass::Get_Center(Vector2 &center)
{
	Vector2 size = Get_Current_Size();  // NAME 2 builder
	center.X = size.X * 0.5f + Position.X;
	center.Y = Position.Y - size.Y * 0.5f;
}

void DynamicWindowClass::Update_Layout()
{
	if (Is_Modified()) {
		Vector2 center;
		Get_Center(center);
		Vector2 min_size = Get_Min_Size();
		Layout_Size(min_size);
		Set_Center(center);
	}
}

void DynamicWindowClass::Set_Position(const Vector2 &position)
{
	Position = position;
	BackgroundDynamicWindow::Set_Position(position);
}

void DynamicWindowClass::Remove_All(bool recursive)  // NAME 5 thunk probable [recursive 2]
{
	for (std::vector< RefCountPtr<HorizontalDynamicWindow> >::iterator it = RowElements.begin(); it != RowElements.end(); ++it) {
		(*it)->Remove_All(recursive);
	}
	Rows->Remove_All(true);
	RowElements.clear();
}



































bool DynamicWindowClass::Remove(const RefCountPtr<DynamicWindowElement> &element)  // NAME 5 thunk probable [element 2]
{
	FAIL_IF(!element) return false;
	for (std::vector< RefCountPtr<HorizontalDynamicWindow> >::iterator it = RowElements.begin(); it != RowElements.end(); ++it) {
		if ((*it)->Remove(element)) {
			return true;
		}
	}
	return false;
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x517240-0x5180E0: the constructor 0x517240 (the column 0x51EAE0 as the background's contents),
**	deleting destructor 0x517460, destructor 0x517490, Remove_All_Objects 0x517580, the row adders and removers
**	0x5175B0-0x517B40 (FAIL_IF '!object' on lines 48 / 56 / 92 / 100, '!element' on 64 / 108, 'row_index < 0'
**	on 115, '(unsigned int)row_index >= RowElements.size()' on 118), Layout_Size 0x517C10, Set_Center
**	0x517C50 (its statics 0xBE5A10-0xBE5A2C, guard 0xBE5A24, the screen size's atexit 0x517EC0), Get_Center
**	0x517EE0, Update_Layout 0x517F30, slot +0x54 0x517FD0, the container slots 0x518000 / 0x5180E0 (FAIL_IF
**	'!element' on 228). The direct calls of the background's Layout (0x516AE0), Set_Position (0x516C70) and
**	Remove_All (0x516CF0, from the destructor) are qualified calls.
*/
