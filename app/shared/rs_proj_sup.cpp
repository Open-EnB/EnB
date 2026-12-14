// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\rs_proj_sup.cpp (its assert, line 58); client
**	0x45D9E0-0x45E0B6 and the inline copies after it. Notes at the end.
**
**	The projector support of the render-state tracks (RenderStateTrackerClass): a projector caster that casts
**	its track's current model as a shadow, and a projector receiver the projectors land on, which
**	pushes their material passes around the track's render. Both are declared in rs_proj_sup.h
**	(PROVISIONAL name, D137); their bases are proj_man.h's ProjectionSourceClass / ProjectionTargetClass.
*/
#include "colmath.h"
#include "rs_track.h"
#include "rinfo.h"
#include "..\shared\g_assert.h"

// @0x45D9E0
ProjectionCasterClass::ProjectionCasterClass(RenderStateTrackerClass *owner, ProjectionDefClass *def, ProjectionManagerClass *manager) :
	ProjectionSourceClass((owner->Flags & 0x80) != 0, def, manager),
	Owner(owner)
{
	Create_Projection();
}

// @0x45DBB0
RenderObjClass *ProjectionCasterClass::Peek_Render_Obj(void)
{
	return(Owner->Peek_Render_Object());
}

// @0x45DBE0
Matrix3D ProjectionCasterClass::Get_Transform(void)
{
	return(Owner->Get_Transform());
}

// @0x45DC60
uint32 ProjectionCasterClass::Get_Type_ID(void)
{
	return((uint32)Owner);
}

// @0x45DC80
Unknown45DC80Class::Unknown45DC80Class(RenderStateTrackerClass *owner, CullableClass *cull, int a) :
	ProjectionTargetClass(cull, a),
	Owner(owner)
{
}

// @0x45DDF0
Unknown45DC80Class::~Unknown45DC80Class()
{
}

// @0x45DF20
void Unknown45DC80Class::Add_Projector(TexProjectClass *texProject)
{
	G_ASSERT(texProject != NULL);
	Projectors.Add(texProject);
}

// @0x45DF90
bool Unknown45DC80Class::Intersects(const OBBoxClass &box)
{
	return(CollisionMath::Intersection_Test(Owner->Get_Bounding_Box(), box));
}

// @0x45DFC0
void Unknown45DC80Class::Unknown_45DFC0(RenderInfoClass &rinfo)
{
	if (!Projectors.Is_Empty()) {
		TexProjListIterator it(&Projectors);
		for (it.First(); !it.Is_Done(); it.Next()) {
			rinfo.Push_Material_Pass(it.Peek_Obj()->Peek_Material_Pass());
		}
	}
}

// @0x45E030
void Unknown45DC80Class::Unknown_45E030(RenderInfoClass &rinfo)
{
	while (!Projectors.Is_Empty()) {
		Projectors.Release_Head();
		rinfo.Pop_Material_Pass();
	}
}

// @0x45E0B0
void *Unknown45DC80Class::Get_Projection_Object_ID(void)
{
	return(Owner);
}
/*
**	Reconstruction notes
**
**	client.exe 0x45D9E0-0x45E0B6, appfile.py match 11 of 11 exact, with the compiler's copies after it:
**	the deleting destructors 0x45DAB0 / 0x45DD90, the caster's implicit destructor 0x45DAE0 (the same
**	bytes as ProjectionSourceClass's 0x45E200), RefMultiListClass<TexProjectClass>'s 0x45DDC0 / 0x45E0D0,
**	the bases' destructors 0x45E200 / 0x45E300 (deleting 0x45E2D0 / 0x45E3A0) and the MultiListObjectClass
**	adjustor thunks 0x45E190 / 0x45E1A0 / 0x45E3D0 / 0x45E3E0.
**	The bases' inline constructors live in proj_man.h; the receiver's asserts there at line 207 (the client's
**	push 0xCF). The caster's base constructor releases ProjectionDef before taking def: the client's
**	optimizer drops that release (the member is NULL) but keeps the unwind states it adds (state 2 before
**	Create_Projection). The receiver's destructor is declared (the client stores its vtables first).
**	UseBlob is bit 7 of RenderStateTrackerClass::Flags ((x & 0x80) != 0 gives the client's shr al, 7).
**	colmath.h comes before rs_track.h (IM4, run 2026-12-13): the /YX creator's lag then puts ~RefCountClass
**	0x45E1B0 behind the ??_E thunks 0x45E190 / 0x45E1A0 and ProjectionSourceClass's ??_E in place, as the client.
*/
