// Earth & Beyond client (reconstruction): app\Client\gd_robj.cpp (__FILE__ 0xB8D374). Notes at the end of the file.
#include "gd_robj.h"
#include "rendobj.h"
#include "scene.h"
#include "fontmanager.h"
#include "aabox.h"
#include "..\shared\g_assert.h"

// ro_funcs.cpp (app\shared, cdecl), as far as this file calls it
#include "..\shared\ro_funcs.h"






RenderObjGadgetClass::RenderObjGadgetClass(RenderObjClass *robj, LayerClass &layer, unsigned int mask) :
	GadgetClass(mask),
	RObj(NULL),
	FontStyle(NULL),
	Layer(layer),
	Highlighted(false),
	InScene(false),
	Hidden(false),
	Unknown5C_03(true)
{
	Change_Render_Obj(robj);
}

RenderObjGadgetClass::RenderObjGadgetClass(RenderObjClass *robj, unsigned int mask) :
	GadgetClass(mask),
	RObj(NULL),
	FontStyle(NULL),
	Highlighted(false),
	InScene(false),
	Hidden(false),
	Unknown5C_03(true)
{
	Change_Render_Obj(robj);
}

RenderObjGadgetClass::~RenderObjGadgetClass()
{
	Change_Render_Obj(NULL);
	if (FontStyle) {
		FontStyle->Release_Ref();
	}
	FontStyle = NULL;
}

void RenderObjGadgetClass::Change_Render_Obj(RenderObjClass *robj)  // NAME 5 thunk confirmed [robj 2]; was Set_Render_Obj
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
			Remove_Layer();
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
			Add_Layer();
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
	if (FontStyle) {
		FontStyle->Release_Ref();
	}
	FontStyle = style;
}

void RenderObjGadgetClass::Set_Emissive(float r, float g, float b)
{
	if (!(bool)HighlightDisabled) {
		Unknown_496110(RObj, r, g, b);
	}
}

void RenderObjGadgetClass::Set_Emissive(const Vector3 &color)
{
	if (!(bool)HighlightDisabled) {
		Unknown_496110(RObj, color.X, color.Y, color.Z);
	}
}

void RenderObjGadgetClass::Set_Opacity(float opacity)
{
	Unknown_496240(RObj, opacity);
}

void RenderObjGadgetClass::Unknown_66C2D0()
{
	if (!(bool)HighlightDisabled && !Highlighted) {
		Vector3 color = Unknown_9C();	// NAME 3 agree qwen+sonnet
		Set_Emissive(color.X, color.Y, color.Z);	// channels, not Set_Emissive(color): that form loses 0x66C000, 0x66C2D0 and 0x66C360
		if (FontStyle) {
			FontStyle->Set_Has_Focus(true);
		}
		Highlighted = true;
	}
}

void RenderObjGadgetClass::Unknown_66C360()
{
	if (!(bool)HighlightDisabled && Highlighted) {
		Vector3 color = Unknown_A0();	// NAME 3 agree qwen+sonnet
		Set_Emissive(color.X, color.Y, color.Z);
		if (FontStyle) {
			FontStyle->Set_Has_Focus(false);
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
		if (FontStyle) {
			FontStyle->Set_Hidden(hidden);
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

RenderObjClass *RenderObjGadgetClass::Get_Flash_Model(Vector3 *position, float *frame, bool indicator)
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

void RenderObjGadgetClass::Set_Layer(LayerClass *layer)
{
	bool inscene = InScene;
	if (inscene) {
		Remove_Layer();
	}
	Layer.Set(*layer);
	if (inscene) {
		Add_Layer();
	}
}

void RenderObjGadgetClass::Add_Layer()
{
	if (RObj) {
		InScene = true;
		RObj->Add(Layer.Peek_Scene());
	}
}

void RenderObjGadgetClass::Remove_Layer()
{
	Stop_Flashing();
	if (RObj) {
		InScene = false;
		RObj->Remove();
	}
}

void RenderObjGadgetClass::Add_To_Manager(GadgetListManager *manager, InterfaceMemberClass *iface)
{
	Add_Layer();
	GadgetClass::Add_To_Manager(manager, iface);
}

void RenderObjGadgetClass::Remove(GadgetListManager *manager)
{
	Remove_Layer();
	GadgetClass::Remove(manager);
}

const Matrix3D &RenderObjGadgetClass::Get_Transform() const
{
	if (RObj) {
		return(RObj->Get_Transform());
	}
	static Matrix3D identity_matrix(true);  // NAME 2 builder; was identity: order-fit (bssorder: the client puts its guard before it, 2 variables; a weak tiebreak)
	return(identity_matrix);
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
**	The constructors 0x66BDF0 / 0x66BEC0 name the four flags in their initialiser lists (FX6, 2026-12-01): VC6
**	stores the table after the member initialisers and before the body, and the client stores the flags byte
**	before the table (0x66BE45 / 0x66BE48); as body statements the table store came first in 0x66BDF0.
*/
