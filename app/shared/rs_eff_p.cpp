#include "rs_track.h"
#include "matpass.h"
#include "vertmaterial.h"
#include "assetmgr.h"
#include "texture.h"
#include "shader.h"
#include "rinfo.h"
#include <math.h>
#include "wwmath.h"
#include "..\shared\g_assert.h"


// @0x458C10
RenderStateEffectPassClass::RenderStateEffectPassClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, bool two_sided, bool hidden, char *texture, bool a, bool b, ShaderClass shader) :
	RenderStateClass(list, id, link_id, flags),
	MaterialPass(new MaterialPassClass()),
	TwoSided(two_sided),
	Hidden(hidden)
{
	VertexMaterialClass *vmat = new VertexMaterialClass();
	MaterialPass->Set_Material(vmat);
	vmat->Release_Ref();

	TextureClass *tex = WW3DAssetManager::Get_Instance()->Get_Texture(texture);
	tex->Set_U_Addr_Mode((TextureClass::TxtAddrMode)(a != 0));
	tex->Set_V_Addr_Mode((TextureClass::TxtAddrMode)(b != 0));
	MaterialPass->Set_Texture(tex);
	if (tex != NULL) {
		tex->Release_Ref();
	}
	MaterialPass->Set_Shader(shader);
}

// @0x458DD0
RenderStateEffectPassClass::RenderStateEffectPassClass(const RenderStateListClass *list, const RenderStateEffectPassClass &source) :
	RenderStateClass(list, source),
	MaterialPass(new MaterialPassClass()),
	TwoSided(source.TwoSided),
	Hidden(source.Hidden)
{
	VertexMaterialClass *vmat = new VertexMaterialClass(*source.MaterialPass->Peek_Material());
	MaterialPass->Set_Material(vmat);
	vmat->Release_Ref();

	MaterialPass->Set_Texture(source.MaterialPass->Peek_Texture(), 0);
	MaterialPass->Set_Shader(source.MaterialPass->Peek_Shader());
}

// @0x458F10
RenderStateEffectPassClass::~RenderStateEffectPassClass()
{
	if (MaterialPass != NULL) {
		MaterialPass->Release_Ref();
	}
	MaterialPass = NULL;
}

// @0x458FA0
RenderStateClass *RenderStateEffectPassClass::Clone(const RenderStateListClass *list) const
{
	return new RenderStateEffectPassClass(list, *this);
}

// @0x459030
void RenderStateEffectPassClass::Set_Render_State(RenderStateTrackerClass *owner)
{
	Unknown_457E10();
	Flags &= ~0x80;
}

// @0x459060
void RenderStateEffectPassClass::Reset_Render_State(RenderStateTrackerClass *owner)
{
	Delete_Render_State();
}

// @0x459080
void RenderStateEffectPassClass::Pre_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo)	// NAME 1 neutral [owner 2, rinfo 2]: the header's
{

	rinfo.Push_Material_Pass(MaterialPass);
	int two_sided = TwoSided ? 1 : 0;
	int hidden = Hidden ? 6 : 0;
	rinfo.Push_Override_Flags((RenderInfoClass::RINFO_OVERRIDE_FLAGS)(rinfo.Current_Override_Flags() | hidden | two_sided));
}

// @0x4590F0
void RenderStateEffectPassClass::Post_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo)	// NAME 1 neutral [owner 2, rinfo 2]: the header's
{

	rinfo.Pop_Override_Flags();
	rinfo.Pop_Material_Pass();
}

// @0x459120
void RenderStateEffectPassClass::Set_Mapper(TextureMapperClass *mapper)
{
	MaterialPass->Peek_Material()->Set_Mapper(mapper);
}

// @0x459170
TextureMapperClass *RenderStateEffectPassClass::Get_Mapper()
{
	return MaterialPass->Peek_Material()->Get_Mapper();
}

// @0x4591A0
RenderStateScrollingEffectPassClass::RenderStateScrollingEffectPassClass(RenderStateListClass *list, int id, int link_id, unsigned int flags, int next_id, bool two_sided, bool hidden, char *texture, int a, int b, ShaderClass shader, float cycle_time, float start_v, float end_v) :
	RenderStateEffectPassClass(list, id, link_id, flags, two_sided, hidden, texture, 1, 1, shader),
	CurrentTime(0.0f),
	NextID(next_id),
	NextRenderState(NULL)
{
	if (cycle_time > 0.0f) {
		if (cycle_time < 0.001f) {
			cycle_time = 1.0f;
		}
		TimeRate = 1.0f / cycle_time;
	} else {
		TimeRate = 0.0f;
	}

	start_v = WWMath::Clamp(start_v, 0.0f, 0.9999f);
	end_v = WWMath::Clamp(end_v, 0.0f, 0.9999f);

	StartV = start_v;
	DeltaV = end_v - start_v;
}

// @0x459340
RenderStateScrollingEffectPassClass::~RenderStateScrollingEffectPassClass()
{
}

// @0x4593D0
RenderStateScrollingEffectPassClass::RenderStateScrollingEffectPassClass(RenderStateListClass *list, const RenderStateScrollingEffectPassClass &source) :
	RenderStateEffectPassClass(list, source),
	CurrentTime(source.CurrentTime),
	TimeRate(source.TimeRate),
	StartV(source.StartV),
	DeltaV(source.DeltaV),
	NextID(source.NextID),
	NextRenderState(NULL)
{
}

// @0x459440
void RenderStateScrollingEffectPassClass::Reset_Render_State(RenderStateTrackerClass *owner)
{
	Delete_Render_State();
	CurrentTime = 0.0f;
}


// @0x459470
void RenderStateScrollingEffectPassClass::Unknown_30(RenderStateTrackerClass *owner, float seconds)
{
	float new_time = CurrentTime + seconds * TimeRate;	// NAME 2 builder
	if (new_time >= 1.0f) {
		float remaining = seconds - (1.0f - CurrentTime) / TimeRate;	// NAME 2 builder
		Unknown_4584B0(owner, remaining, Get_Next_Render_State());
		if (Flags & 0x10) {
			if (!(Flags & 0x44)) {
				new_time = (float)(new_time - floor(new_time));
			} else {
				new_time = 1.0f;
			}
		} else {
			new_time = 0.0f;
		}
	}
	CurrentTime = new_time;
	Unknown_4C(StartV + CurrentTime * DeltaV);
}

// @0x459590
void RenderStateScrollingEffectPassClass::Unknown_34(float seconds)	// NAME 1 neutral [seconds 2]
{
	CurrentTime = seconds * TimeRate;
}

// @0x4595B0
void RenderStateScrollingEffectPassClass::Unknown_3C()	// NAME 1 neutral
{
	if (Flags & 1) {
		RenderStateClass *next = Get_Next_Render_State();	// NAME 2 builder
		if (next != NULL) {
			next->Unknown_3C();
		}
	} else {
		Flags |= 0x20;
	}
}



















































// @0x459630
RenderStateClass *RenderStateScrollingEffectPassClass::Get_Next_Render_State()
{
	if (NextID == -1) {
		return NULL;
	}
	if (NextRenderState == NULL) {
		NextRenderState = (RenderStateClass *)Get_Render_State_List()->Get_Render_State(NextID);
		G_ASSERT(NextRenderState);
	}
	return NextRenderState;
}

// EFFECT_PASS_TYPE's names (rs_track.h; .data 0xB70E40, their strings after them, then this file's
// 'NextRenderState' and __FILE__): rs_list.cpp's 0x45B550 reads them
char *EffectPassTypeNames[] = { "Axial", "Silhouette", "Environment", "Screen", NULL };
