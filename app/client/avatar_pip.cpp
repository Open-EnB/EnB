// Earth & Beyond client (reconstruction): the avatar picture-in-picture (notes at the end)
#include <math.h>
#include "avatar_pip.h"
#include "sclient.h"
#include "option.h"
#include "avatar.h"
#include "co.h"
#include "..\shared\g_assert.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_template.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"
#include "..\..\ww3d2\light.h"
#include "matrix3d.h"
#include "sphere.h"
#include "aabox.h"
#include "wwmath.h"
#include "shared/auxdata/aux_player.h"	// the player's constructors (0x7E49C0 / 0x7E4A30 number them)
#include "..\shared\ro_funcs.h"
// (the set-field find by an AuxDataName: auxdata.h's Find_Valid; BD3, was this file's copy Unknown_Find_Valid)
#include "..\shared\auth_product.h"
// 0x7E3A20's avatar set-up (as 0x7E43E0, through a named conversion; expanded only there)
static inline void Unknown_Set_Avatar(AvatarPIPClass *pip, const RefCountPtr<AvatarClass> &avatar)	// NAME 1 neutral [avatar 3 agree, pip 2]: neutral (D10)
{
	pip->Remove_Avatar();
	pip->Avatar = avatar;
	RefCountPtr<RenderObjClass> model(avatar);	// NAME 3 agree qwen+sonnet
	pip->Set_Model(model);
}

// @0x7E31B0
AvatarPIPClass::AvatarPIPClass() :
	Client(NULL),
	CloseUp(false)
{
	Carrier = Create_NEW(new ProxyRenderObjClass(false));
	Light = Create_NEW(new LightClass(LightClass::POINT));
	Light->Set_Intensity(1.0f);
	Light->Set_Force_Visible(true);
	Light->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
	Light->Set_Ambient(Vector3(0.5f, 0.5f, 0.5f));
	Light->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
	Light->Set_Diffuse(Vector3(1.0f, 1.0f, 1.0f));
	Light->Set_Transform(Matrix3D::Identity);
}

// @0x7E3410
AvatarPIPClass::~AvatarPIPClass()  // NAME 2 builder
{
	Remove_Avatar();
}

// @0x7E35D0
void AvatarPIPClass::Clear()
{
	Remove_Avatar();
	Client = NULL;
	Viewport = NULL;
	Scene = NULL;
	Camera = NULL;
	Unknown014.X = 0.0f;
	Unknown014.Y = 0.0f;
}





















































































// @0x7E36B0
bool AvatarPIPClass::Init(SpaceClientClass *sclient, const RefCountPtr<RenderObjClass> &vp, bool arg)
{
	Clear();
	FAIL_IF(!vp) return(false);
	FAIL_IF(!sclient) return(false);
	Client = sclient;



	FAIL_IF(!Client->CurrentView) return(false);
	PIPView = Client->CurrentView->Unknown_20();
	FAIL_IF(!PIPView) return(false);
	Scene = Create_NEW(new SimpleSceneClass);
	Scene->Set_Fog_Enable(false);
	Scene->Set_Ambient_Light(Vector3(0.0f, 0.0f, 0.0f));
	Viewport = vp;
	Camera = Create_NEW(new CameraClass);
	Update_Camera(true);
	CloseUp = arg;
	return(true);
}
























// @0x7E3A20
// 0x7E3A20 (exact: the camera position by const reference, the delta from it; the clip distance's sum carries a (float)
// cast, one more instruction before VC6's scheduler, which then pushes &lm before the last translation store as the client)
bool AvatarPIPClass::Update_Avatar(const char *name, int id, AvatarClass *avatar)
{
	bool changed = false;
	if (!Viewport) return(false);
	if (!Avatar) {
		if (avatar) {
			Unknown_Set_Avatar(this, Create_Peek(avatar));
		} else {
			FAIL_IF(!Client) return(false);
			PlayerAuxDataClass *aux = Client->AuxData;  // NAME 2 builder

			FAIL_IF(!aux) return(false);
			unsigned avatar_id;
			if (id) {
				avatar_id = id;
			} else {
				const DeltaTemplate<int> *npc_id = Find_Valid<DeltaTemplate<int> >((AuxDataClass *)aux, "PIPAvatarID");	// NAME 2 builder: the 'PIPAvatarID' field




				FAIL_IF(!npc_id) return(false);
				avatar_id = npc_id->Value;
			}
			RefCountPtr<AvatarClass> object = Create_Get((AvatarClass *)Client->Get_Avatar_Object(avatar_id));	// NAME 2 builder: holds Get_Avatar_Object's avatar
			if (object) {
				Unknown_Set_Avatar(this, object);
				changed = true;
			} else if (!Model) {
				ClientObjectClass *co = Client->Find_Object(avatar_id);
				if (co) {
					RenderObjClass *robj = co->RenderObject; Set_Model(Create_Peek(robj));	// NAME 1 neutral: the type's name
				}
			}
		}
	}
	if (Avatar) {
		if (!Avatar->UpdateMode) Avatar->Set_Update_Mode(1);
		if (name) Avatar->Play_Chat_Command(name, true, false);
		Avatar->Unknown_1C4();
	}
	if (Avatar || Model) {
		Update_Camera(false);
		Matrix3D cam(true);
		Matrix3D tm(true);
		Vector3 target(0.0f, 0.0f, 0.0f);
		if (Avatar) {
			tm = Matrix3D(Avatar->Unknown330);
			target = tm.Get_Translation();
			Carrier->Set_Transform(tm);
			Avatar->Set_Transform(tm);
			Avatar->Get_Head_Camera(&cam, CloseUp);
		} else if (Model) {
			Carrier->Set_Transform(tm);
			float radius = Model->Get_Bounding_Sphere().Radius;
			cam = tm;
			float angle = DEG_TO_RADF(90.0f); cam.Rotate_X(angle);
			cam.Rotate_Y(angle);
			cam.Translate_Z(radius * 1.8f);
		}
		Camera->Set_Transform(cam);
		const Vector3 &pos = cam.Get_Translation();	// NAME 2 builder: the camera's position
		Vector3 delta = pos - target; float dist = delta.Length();	// NAME 2 builder [delta 2, dist 2]: from the target to the camera, its length
		Camera->Set_Clip_Planes(0.1f, (float)(dist + dist));
		Matrix3D lm(target);
		lm.Translate(0.0f, dist * 1.5f, dist * 1.5f);

		Light->Set_Transform(lm);
	}
	return(changed);
}

// @0x7E4350
void AvatarPIPClass::Remove_Avatar()
{
	if (Model) {
		Light->Remove();
		Carrier->Remove();
		Carrier->Set_Proxied_Object(NULL);
		PIPView->Remove_PIP_Scene(Scene);
		Avatar = NULL;
		Model = NULL;
	}
}

// @0x7E43E0
void AvatarPIPClass::Set_Avatar(const RefCountPtr<AvatarClass> &avatar)
{
	Remove_Avatar();
	Avatar = avatar;
	Set_Model(RefCountPtr<RenderObjClass>(avatar));
}

// @0x7E4520

void AvatarPIPClass::Set_Model(const RefCountPtr<RenderObjClass> &model) {
	Remove_Avatar(); if (model) { Model = model;
		Carrier->Set_Proxied_Object(Model.Peek());
		Carrier->Set_Transform(Matrix3D(true));
		Carrier->Add(Scene.Peek()); int polys;
		if (OptionManagerClass::Instance->Get_Bool("Graphics_Default")) {
			polys = (int)((float)Client->As_Space_Client()->PolyBudget * 0.1f);
		} else {
			int space = (int)(8000.0f + (OptionManagerClass::Instance->Get_Float("Graphics_Space_Poly") / 100.0f) * (40000.0f - 8000.0f));	// NAME 2 builder
			polys = (int)((float)space * 0.1f); }
		PIPView->Add_PIP_Scene(Scene, Camera, polys, Viewport->Get_Sort_Level() + 1);
		Light->Add(Scene.Peek()); }
}

// @0x7E4740
void AvatarPIPClass::Update_Camera(bool force)
{
	Vector3 pos = Viewport->Get_Position();
	const AABoxClass &box = Viewport->Get_Bounding_Box();
	Vector2 size(box.Extent.X * 2.0f, box.Extent.Y * 2.0f);
	if (!force && pos == Unknown01C && size == Unknown014) return;
	Unknown014 = size;
	Unknown01C = pos;
	Vector2 p(pos.X - Unknown014.X * 0.5f, pos.Y + Unknown014.Y * 0.5f);
	p.X = p.X + 320.0f;
	p.Y = 240.0f - p.Y;
	Camera->Set_Viewport(Vector2(p.X * (1.0f / 640.0f), p.Y * (1.0f / 480.0f)), Vector2((p.X + Unknown014.X) * (1.0f / 640.0f), (p.Y + Unknown014.Y) * (1.0f / 480.0f)));
	float a = 0.5 / Unknown014.Y * Unknown014.X;
	Camera->Set_View_Plane(Vector2(-a, -0.5f), Vector2(a, 0.5f));
}

/*
**	Reconstruction notes (AP1, 2026-11-06)
**
**	The window 0x7E31B0-0x7E4980: the constructor, the destructor, 0x7E35D0, 0x7E36B0, 0x7E3A20, 0x7E4350, 0x7E43E0,
**	0x7E4520, 0x7E4740, then RefCountPtr<SimpleSceneClass>'s operator =(DummyPtrType *) 0x7E4940 and
**	RefCountPtr<AvatarClass>'s operator =(const RefCountPtr &) 0x7E4980 out of line; cfaction_database.cpp
**	follows at 0x7E4AE0. The FAIL_IFs sit on the client's lines: '!vp' 155, '!sclient' 156, '!Client->CurrentView'
**	161, '!PIPView' 163 (0x7E36B0); '!Client' 208, '!aux' 211, '!npc_id' 221 (0x7E3A20).
**
**	0x7E4350 is defined after 0x7E3A20 as in the client and still expands into the constructor's neighbours
**	(VC6 inlines members defined later in the file): the destructor, 0x7E35D0, 0x7E43E0 and 0x7E4520 expand it,
**	0x7E36B0 expands 0x7E35D0 and calls 0x7E4350 and the RefCountPtr assignments of NULL out of line.
**	0x7E3A20 expands a set-up like 0x7E43E0's whose nested calls stay out of line (0x7E4350, operator = 0x7E4980,
**	the conversion 0x551D40, its destructor 0x4740B0); the client converts into a named RefCountPtr there (lea of
**	the slot after the constructor call) and into a temporary in 0x7E43E0, hence Unknown_Set_Avatar.
*/
