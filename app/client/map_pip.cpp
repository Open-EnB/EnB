// Earth & Beyond client (reconstruction): the map picture-in-picture views' base (notes at the end)
#include "map_pip.h"
#include "sclient.h"
#include "intrface.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"
#include "..\shared\auxdata\aux_group.h"	// the group constructors (0x6930C0 / 0x6930F0 number them)
#include "starmap_pip_support.h"
#include "..\shared\auth_product.h"










#include "..\shared\ro_funcs.h"


MapPIPClass::MapPIPClass(SpaceClientClass *client, bool arg) :
	PIPSceneClass(client),
	Client(client),
	ViewportGadget(NULL),
	Unknown40(false),
	SortLevel(0)
{
	Scene->Set_Ambient_Light(Vector3(1.0f, 1.0f, 1.0f));
	if (arg) {
		Unknown48 = Create_NEW(new StarmapPIPLineClass);
		Unknown4C = Create_NEW(new StarmapPIPLineClass);
	}
}

void MapPIPClass::Unknown_1C(bool modified)
{
}

void MapPIPClass::Unknown_20(bool modified)
{
}

void MapPIPClass::Unknown_24(bool modified)
{
}

MapPIPClass::~MapPIPClass()
{
}
















































bool MapPIPClass::Unknown_04(const RefCountPtr<InterfaceMemberClass> &iface, const RefCountPtr<RenderObjClass> &vp, int arg)  // NAME 1 neutral [arg 1]
{
	FAIL_IF(Interface) return(false);
	InterfaceMemberClass *iface_ptr = iface.Peek(); FAIL_IF(!iface_ptr) return(false);  // NAME 2 builder
	FAIL_IF(iface_ptr->Is_Active()) return(false);
	FAIL_IF(!vp) return(false);




	UIViewClass *view = iface_ptr->View;

	FAIL_IF(!view) return(false);




	ViewportGadget = (PIPSceneGadget *)Unknown_18();
	FAIL_IF(!ViewportGadget) return(false);
	Unknown_14();
	SortLevel = vp->Get_Sort_Level() - 1;
	if (!Update_Viewport(vp)) {
		return(false);
	}
	iface_ptr->Unknown64.Unknown_6870E0(ViewportGadget, arg, iface_ptr->View, true, true);
	ViewportGadget->Enable(false);
	Interface = iface;
	if (Unknown48) {
		Adjust_Sort_Level(Unknown48.Peek(), -1, vp->Get_Container());
		Unknown4C->Set_Sort_Level(Unknown48->Get_Sort_Level());
	}
	return(true);
}




























bool MapPIPClass::Unknown_08()
{
	if (!Interface) {
		FAIL_IF(ViewportGadget) {
			ViewportGadget = NULL;
		}
		return(false);
	}
	Unknown_0C(false);
	if (ViewportGadget) {
		Interface->Unknown64.Remove_Gadget(ViewportGadget);
		GadgetClass::Destroy(ViewportGadget);
		ViewportGadget = NULL;
	}
	Interface = NULL;
	return(true);
}






















bool MapPIPClass::Unknown_0C(bool on)
{
	FAIL_IF(!Interface) {
		return(false);
	}
	if (Unknown40 != on) {
		if (on) {
			if (!Add_To_View(Interface->Get_View(), 100, SortLevel)) {
				return(false);
			}
			if (Unknown48) {
				Unknown48->Add(Interface->Peek_Scene());
			}
			if (Unknown4C) {
				Unknown4C->Add(Interface->Peek_Scene());
			}
		} else {
			if (Unknown48) {
				Unknown4C->Remove();
			}
			if (Unknown4C) {
				Unknown48->Remove();
			}
			Hide();
		}
		Unknown40 = on;
		ViewportGadget->Enable(on);
		return(true);
	}
	return(false);
}

bool MapPIPClass::Update_Viewport(const RefCountPtr<RenderObjClass> &vp)
{
	if (!Unknown_7BACD0(Create_Peek(vp->Get_Container()), true)) {
		return(false);
	}
	if (Unknown48) {
		Unknown48->Unknown_7C3C60(Rect_Min(), ViewportSize.X);
	}
	if (Unknown4C) {
		Unknown4C->Unknown_7C3C60(Rect_Max(), ViewportSize.Y);
	}
	return(true);
}

void MapPIPClass::Unknown_14()
{
}

bool MapPIPClass::Is_Visible()
{
	return(ViewportGadget->PointerInside);
}

bool MapPIPClass::Is_Active()
{
	return(Unknown40);
}

/*
**	Reconstruction notes.
**
**	Placed by the client's __FILE__ 0xB909E0 (the FAIL_IFs of 0x692B30, 0x692D40, 0x692E00). The object runs 0x6927C0-0x693060+:
**	the object before it ends before 0x6927C0 (the triage's lead is loadingview, unchecked) and RefCountPtr<StarmapPIPLineClass>'s Create_NEW (0x693060) closes it.
**	0x692E00's off branch tests +0x48 and removes +0x4C, then tests +0x4C and removes +0x48: the client's, kept.
*/
