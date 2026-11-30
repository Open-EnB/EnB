// Earth & Beyond client (reconstruction): app\Client\gd_robj.cpp (__FILE__ 0xB8D374). Notes at the end of the file.
#include "gd_robj.h"
#include "rendobj.h"
#include "scene.h"
#include "fontmanager.h"
#include "aabox.h"
#include "..\shared\g_assert.h"

// ro_funcs.cpp (app\shared, cdecl), as far as this file calls it
bool Unknown_496110(RenderObjClass *robj, float a, float b, float c);	// 0x496110: a model's highlight  // NAME 3 agree qwen+sonnet [robj, a 1 neutral, b 1 neutral, c 1 neutral]: as ui_group.h
bool Unknown_496240(RenderObjClass *robj, float opacity);	// 0x496240 (over the sub-objects)  // NAME 3 agree qwen+sonnet [opacity, robj 1 neutral]: as ro_funcs.cpp's
bool Unknown_495FD0(RenderObjClass *robj, class TextureClass *tex, int index);	// 0x495FD0 (into the material's table at index)  // NAME 1 [robj, tex, index]: ro_funcs.cpp's
class TextureClass *Unknown_4960C0(RenderObjClass *robj, int index);	// 0x4960C0 (out of the material's table at index)  // NAME 3 agree qwen+sonnet [robj, index 1 neutral]: neutral
bool Unknown_496960(RenderObjClass *robj, float x, float y, const LayerClass &layer);	// 0x496960 (FAIL_IFs on the layer's scene and camera: a pick)  // NAME 1 [robj, x, y, layer]: neutral

// NOT EXACT: scheduling (similarity 0.93): the client stores the table after the flags byte; 0x66BEC0, the same source, is exact
RenderObjGadgetClass::RenderObjGadgetClass(RenderObjClass *robj, const LayerClass &layer, unsigned int mask) :
	GadgetClass(mask),
	RObj(NULL),
	Unknown34(NULL),
	Layer(layer)
{
	Highlighted = false;
	InScene = false;
	Hidden = false;
	Unknown5C_03 = true;
	Set_Render_Obj(robj);
}

RenderObjGadgetClass::RenderObjGadgetClass(RenderObjClass *robj, unsigned int mask) :
	GadgetClass(mask),
	RObj(NULL),
	Unknown34(NULL)
{
	Highlighted = false;
	InScene = false;
	Hidden = false;
	Unknown5C_03 = true;
	Set_Render_Obj(robj);
}

RenderObjGadgetClass::~RenderObjGadgetClass()
{
	Set_Render_Obj(NULL);
	if (Unknown34) {
		Unknown34->Release_Ref();
	}
	Unknown34 = NULL;
}

void RenderObjGadgetClass::Set_Render_Obj(RenderObjClass *robj)
{
	if (robj == RObj) {
		return;
	}
	bool highlighted = Highlighted;
	bool inscene = InScene;
	bool visible = Hidden;
	if (RObj) {
		if (highlighted) {
			Unknown_66C360();
		}
		if (inscene) {
			Unknown_78();
		}
		if (visible) {
			Unknown_8C(false);
		}
		if (RObj) {
			RObj->Release_Ref();
		}
		RObj = NULL;
	}
	if (robj) {
		RObj = robj;
		RObj->Add_Ref();
		if (highlighted) {
			Unknown_66C2D0();
		}
		if (inscene) {
			Unknown_74();
		}
		if (visible) {
			Unknown_8C(true);
		}
	}
}

void RenderObjGadgetClass::Set_Font_Style(FontSys *style)
{
	if (style) {
		style->Add_Ref();
	}
	if (Unknown34) {
		Unknown34->Release_Ref();
	}
	Unknown34 = style;
}

void RenderObjGadgetClass::Unknown_66C220(float r, float g, float b)
{
	if (!(bool)Unknown2C_0A) {
		Unknown_496110(RObj, r, g, b);
	}
}

void RenderObjGadgetClass::Unknown_66C260(const Vector3 &color)
{
	if (!(bool)Unknown2C_0A) {
		Unknown_496110(RObj, color.X, color.Y, color.Z);
	}
}

void RenderObjGadgetClass::Set_Opacity(float opacity)
{
	Unknown_496240(RObj, opacity);
}

void RenderObjGadgetClass::Unknown_66C2D0()
{
	if (!(bool)Unknown2C_0A && !Highlighted) {
		Vector3 color = Unknown_9C();	// NAME 3 agree qwen+sonnet
		Unknown_66C220(color.X, color.Y, color.Z);
		if (Unknown34) {
			Unknown34->Set_Has_Focus(true);
		}
		Highlighted = true;
	}
}

void RenderObjGadgetClass::Unknown_66C360()
{
	if (!(bool)Unknown2C_0A && Highlighted) {
		Vector3 color = Unknown_A0();	// NAME 3 agree qwen+sonnet
		Unknown_66C220(color.X, color.Y, color.Z);
		if (Unknown34) {
			Unknown34->Set_Has_Focus(false);
		}
		Highlighted = false;
	}
}

void RenderObjGadgetClass::Unknown_8C(bool hidden)
{
	if (Hidden != hidden) {
		if (RObj) {
			RObj->Set_Hidden(hidden);
		}
		if (Unknown34) {
			Unknown34->Set_Hidden(hidden);
		}
		Hidden = hidden;
	}
}

void RenderObjGadgetClass::Set_Texture(TextureClass *texture)
{
	Unknown_495FD0(RObj, texture, 0);
}

TextureClass *RenderObjGadgetClass::Peek_Texture()
{
	return(Unknown_4960C0(RObj, 0));
}

bool RenderObjGadgetClass::Is_Over(float x, float y)
{
	if (RObj && !RObj->Is_Hidden() && RObj->Peek_Scene()) {
		return(Unknown_496960(RObj, x, y, Layer));
	}
	return(false);
}

RenderObjClass *RenderObjGadgetClass::Unknown_24(Vector3 *position, float *frame, bool indicator)
{
	if (!Unknown5C_03) {
		return(NULL);
	}
	if (RObj) {
		*position = RObj->Get_Position();
	} else {
		position->Set(0.0f, 0.0f, 0.0f);
	}
	return(RObj);
}

void RenderObjGadgetClass::Unknown_28(LayerClass *layer)
{
	bool inscene = InScene;
	if (inscene) {
		Unknown_78();
	}
	Layer.Set(*layer);
	if (inscene) {
		Unknown_74();
	}
}

void RenderObjGadgetClass::Unknown_74()
{
	if (RObj) {
		InScene = true;
		RObj->Add(Layer.Peek_Scene());
	}
}

void RenderObjGadgetClass::Unknown_78()
{
	Stop_Flashing();
	if (RObj) {
		InScene = false;
		RObj->Remove();
	}
}

void RenderObjGadgetClass::Unknown_54(GadgetListManagerClass *manager, InterfaceClass *iface)
{
	Unknown_74();
	GadgetClass::Unknown_54(manager, iface);
}

void RenderObjGadgetClass::Unknown_58(GadgetListManagerClass *manager)
{
	Unknown_78();
	GadgetClass::Unknown_58(manager);
}

const Matrix3D &RenderObjGadgetClass::Get_Transform() const
{
	if (RObj) {
		return(RObj->Get_Transform());
	}
	static Matrix3D identity(true);
	return(identity);
}












void RenderObjGadgetClass::Get_Bounding_Box(AABoxClass &box) const
{
	G_ASSERT(RObj);
	if (RObj) {
		box = RObj->Get_Bounding_Box();
		return;
	}
	GadgetClass::Get_Bounding_Box(box);
}

Vector3 RenderObjGadgetClass::Unknown_9C()
{
	return(Vector3(0.35f, 0.35f, 0.35f));
}

Vector3 RenderObjGadgetClass::Unknown_A0()
{
	return(Vector3(1.0f, 1.0f, 1.0f));
}



/*
**	Reconstruction notes (GAD4, 2026-11-01). Client 0x66BDF0-0x66C8A1 (table 0xAFAAA0, 41 slots; __FILE__ 0xB8D374,
**	G_ASSERT 'RObj' on the client's line 250 in 0x66C7D0). gd_resize.cpp's FAIL_IF (0x66BB10, line 64) is the code
**	just before; gd_selct.cpp's 'GD_SELECT_FONT' is first read at 0x66CC00. Between them the run 0x66C8F0-0x66CBF0
**	(gd_scut_proxy.cpp: a 640x480 gadget, table 0xAFAB64, and the shortcut bar's proxy button, table 0xAFAC78).
**
**	Slot +0x08's one-line inlines and slots +0x7C-+0x88 (0x51AD20-0x51ADA0) are emitted beside smouse.cpp's, as
**	gadget.h's. The highlight (0x66C2D0 / 0x66C360) takes slot +0x9C / +0xA0's colour into a local and passes it
**	member by member to 0x66C220 (inlined), which is what the client's fld / fstp pushes show.
**
**	NOT EXACT: the constructor 0x66BDF0 (the table store is scheduled after the flags byte in the client, before
**	it here; the twin 0x66BEC0 is exact with the same source).
*/
