// Earth & Beyond client (reconstruction): app\Client\dynamic_window_render_object.cpp (__FILE__ 0xB76D68). Notes at the end of the file.
#include "dynamic_window_render_object.h"
#include "rendobj.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"

#include "..\shared\ro_funcs.h"

DynamicWindowRenderObjectClass::DynamicWindowRenderObjectClass(unsigned int flags) :
	RenderObject(),
	MinSize(0.0f, 0.0f),
	NaturalSize(0.0f, 0.0f),
	Size(0.0f, 0.0f),
	Offset(0.0f, 0.0f, 0.0f),
	LayoutOffset(0.0f, 0.0f, 0.0f),
	Flags(flags),
	Dirty(true),
	Level(0),
	Parent(NULL)
{
}

DynamicWindowRenderObjectClass::~DynamicWindowRenderObjectClass()
{
}

void DynamicWindowRenderObjectClass::Set_Min_Size(const Vector2 &min_size)
{
	MinSize = min_size;
	Invalidate();
}

static inline unsigned int Or_Flags(unsigned int &dest, unsigned int bits) {	// device (D302): inline-helper, holds 0x51CA80 0x51CAE0 (written out as (Flags |= bits): residue 9 / 15; DV5)	// NAME 2 builder [dest 2, bits 2]: what it does
	dest |= bits;
	return dest; }
void DynamicWindowRenderObjectClass::Set_Flags(unsigned int flags) {
	unsigned int old_flags = Flags;
	if (Or_Flags(Flags, flags) != old_flags) {
		Invalidate();
	}
}

void DynamicWindowRenderObjectClass::Clear_Flags(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~flags;
	if (Flags != old_flags) {
		Invalidate();
	}
}

void DynamicWindowRenderObjectClass::Set_Alignment(unsigned int flags)
{
	unsigned int old_flags = Flags;
	Flags &= ~0xF0;
	unsigned int new_flags = Or_Flags(Flags, flags & 0xF0);

	if (new_flags != old_flags) {
		Invalidate();
	}
}
// 0x51CB20: calls Update_Bounds 0x51D0D0 out of line as the client does (its named size locals keep it out of line)
void DynamicWindowRenderObjectClass::Invalidate()
{
	Dirty = true;
	Update_Bounds(RenderObject);
	if (Parent != NULL) {
		Parent->On_Child_Modified(*this);
	}
}

bool DynamicWindowRenderObjectClass::Is_Modified()
{
	return Dirty;
}

Vector2 DynamicWindowRenderObjectClass::Get_Min_Size() const
{
	float x = max(MinSize.X, NaturalSize.X);
	float y = max(MinSize.Y, NaturalSize.Y);
	return Vector2(x, y);
}

bool DynamicWindowRenderObjectClass::Has_Flags(unsigned int flags)
{
	return (Flags & flags) == flags;
}
// 0x51CC10
void DynamicWindowRenderObjectClass::Layout(const Vector2 &position, const Vector2 &size)
{
	Size = size;
	const Vector2 *offset = &(const Vector2 &)Fit_Size(position, size);
	LayoutOffset = Vector3(offset->X, offset->Y, 0.0f);
	Dirty = false;
}

Vector2 DynamicWindowRenderObjectClass::Get_Current_Size()
{
	return Size;
}


























void DynamicWindowRenderObjectClass::Get_Bounding_Box(AABoxClass &box)  // NAME 5 thunk probable [box 2]
{
	FAIL_IF(!RenderObject) return;
	Vector3 position = RenderObject->Get_Position();
	position -= Offset;
	box.Extent.X = Size.X * 0.5f;
	box.Extent.Y = Size.Y * 0.5f;
	box.Extent.Z = 0.0f;
	box.Center.X = position.X + box.Extent.X;
	box.Center.Y = position.Y - box.Extent.Y;
}




void DynamicWindowRenderObjectClass::Set_Parent(DynamicWindowContainerClass *parent)
{
	G_ASSERT(!Parent);
	FAIL_IF(!parent) return;
	Parent = parent;
	Invalidate();
}



void DynamicWindowRenderObjectClass::Clear_Parent()
{
	FAIL_IF(!Parent) return;
	Invalidate();
	Parent = NULL;
}

DynamicWindowContainerClass *DynamicWindowRenderObjectClass::Get_Container()
{
	return NULL;
}

void DynamicWindowRenderObjectClass::Add_Scene(SceneClass *scene)  // NAME 5 thunk probable [scene 2]
{
	if (RenderObject && scene != RenderObject->Peek_Scene()) {
		Remove_Scene();
		if (RenderObject && scene != NULL) {
			RenderObject->Add(scene);
		}
	}
}

void DynamicWindowRenderObjectClass::Remove_Scene()
{
	if (RenderObject && RenderObject->Peek_Scene() != NULL) {
		RenderObject->Remove();
	}
}

SceneClass *DynamicWindowRenderObjectClass::Peek_Scene() const
{
	if (!RenderObject) {
		return NULL;
	}
	return RenderObject->Peek_Scene();
}

void DynamicWindowRenderObjectClass::Set_Sort_Level(int level)  // NAME 5 thunk probable [level 2]
{
	Level = level;
	if (RenderObject) {
		Unknown_496730(RenderObject.Peek(), level, 0);
	}
}

int DynamicWindowRenderObjectClass::Get_Sort_Level()
{
	return Level;
}












void DynamicWindowRenderObjectClass::Set_Position(const Vector2 &position)
{
	FAIL_IF(!RenderObject) return;
	Vector3 pos(position.X, position.Y, 0.0f);
	RenderObject->Set_Position(pos + LayoutOffset + Offset);
}
// 0x51CFD0
void DynamicWindowRenderObjectClass::Set_Render_Object(const RefCountPtr<RenderObjClass> &robj)
{
	SceneClass *scene = Peek_Scene();
	Remove_Scene();
	RefCountPtr<RenderObjClass> &ro = RenderObject;
	ro = robj;
	if (scene != NULL) {
		Add_Scene(scene);
	}
	Set_Sort_Level(Level);
	Update_Bounds(ro);
	Invalidate();
}

void DynamicWindowRenderObjectClass::Replace_Render_Object(const RefCountPtr<RenderObjClass> &robj)
{
	Vector3 position;
	if (RenderObject) {
		position = RenderObject->Get_Position();
	}
	Set_Render_Object(robj);
	if (RenderObject) {
		RenderObject->Set_Position(position);
	}
}


void DynamicWindowRenderObjectClass::Update_Bounds(const RefCountPtr<RenderObjClass> &robj)
{
	if (!robj) {
		NaturalSize.Set(0.0f, 0.0f);
		Offset.Set(0.0f, 0.0f, 0.0f);
		return;
	}
	AABoxClass box;
	robj->Get_Obj_Space_Bounding_Box(box);
	float width = box.Extent.X * 2.0f;	// NAME 2 builder: the natural width, twice the box extent
	float height = box.Extent.Y * 2.0f;	// NAME 2 builder: the natural height
	NaturalSize.Set(width, height);
	Offset.X = -(box.Center.X - box.Extent.X);
	Offset.Y = -(box.Center.Y + box.Extent.Y);
}

Vector2 DynamicWindowRenderObjectClass::Fit_Size(const Vector2 &position, const Vector2 &size)
{
	Vector2 result = position;
	Vector2 min_size = Get_Min_Size();
	float dx = Size.X - min_size.X;
	if (!Has_Flags(0x10)) {
		if (Has_Flags(0x20)) {
			result.X += dx;
		} else {
			result.X += dx * 0.5f;
		}
	}
	float dy = Size.Y - min_size.Y;
	if (!Has_Flags(0x40)) {
		if (Has_Flags(0x80)) {
			result.Y -= dy;
		} else {
			result.Y -= dy * 0.5f;
		}
	}
	return result;
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x51C930-0x51D240: the base of the dynamic windows' model-backed elements. The constructor
**	0x51C930 (table 0xAED8D0), deleting destructor 0x51C9A0, destructor 0x51C9D0, the slots 0x51CA50-0x51CF30
**	(FAIL_IF '!RenderObject' on lines 129 / 215, G_ASSERT '!Parent' on 144, FAIL_IF '!parent' on 145,
**	FAIL_IF '!Parent' on 154), Set_Render_Object 0x51CFD0, Replace_Render_Object 0x51D060, Update_Bounds
**	0x51D0D0 (the model's object-space box: twice its extent the natural size, its top-left corner the
**	offset), Fit_Size 0x51D160 (alignment flags 0x10 / 0x20 horizontal, 0x40 / 0x80 vertical).
*/
