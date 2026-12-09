// Earth & Beyond client (reconstruction): app\client\rect3d.cpp. Notes at the end of the file.
#include "rect3d.h"
#include "..\..\ww3d2\vertmaterial.h"
#include "..\..\ww3d2\shader.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\wwmath\matrix3d.h"
#include "..\shared\g_assert.h"

Rectangle3DClass::Rectangle3DClass(const Vector4 &color, const Vector4 &rect) :
	DynamicMeshClass(2, 4)
{
	Set_Force_Visible(true);

	VertexMaterialClass *material = new VertexMaterialClass;
	material->Set_Diffuse(0, 0, 0);
	material->Set_Specular(0, 0, 0);
	material->Set_Ambient(0, 0, 0);
	material->Set_Emissive(1, 1, 1);
	Set_Vertex_Material(material, true);
	material->Release_Ref();

	ShaderClass shader = ShaderClass::_PresetAlphaSolidShader;
	shader.Set_Depth_Compare(ShaderClass::PASS_ALWAYS);
	shader.Set_Depth_Mask(ShaderClass::DEPTH_WRITE_DISABLE);
	shader.Set_Cull_Mode(ShaderClass::CULL_MODE_DISABLE);
	Set_Shader(shader);
	Enable_Sort();

	Begin_Tri_Strip();
	Set_Vertex_Color(color);
	Vertex(rect.X, rect.Y, 0, 0, 0);
	Vertex(rect.Z + rect.X, rect.Y, 0, 0, 0);
	Vertex(rect.X, rect.Y - rect.W, 0, 0, 0);
	Vertex(rect.Z + rect.X, rect.Y - rect.W, 0, 0, 0);









	End_Tri_Strip();

	Set_Transform(Matrix3D(true));
	Set_Dirty();
}








































Rectangle3DClass::Rectangle3DClass(const Rectangle3DClass &src) :
	DynamicMeshClass(src)
{
	G_ASSERT(0);
}


Rectangle3DClass &Rectangle3DClass::operator=(const Rectangle3DClass &that)	// 0x6E2740	// NAME 2 builder [that 2]: the copy (asserts)
{
	if (this != &that) {
		DynamicMeshClass::operator=(that);
		G_ASSERT(0);
	}
	return *this;
}

Rectangle3DClass::~Rectangle3DClass()
{
}

RenderObjClass *Rectangle3DClass::Clone() const
{
	return new Rectangle3DClass(*this);
}

void Rectangle3DClass::Notify_Added(SceneClass *scene)
{
	RenderObjClass::Notify_Added(scene);
	scene->Register(this, SceneClass::ON_FRAME_UPDATE);
}

void Rectangle3DClass::Notify_Removed(SceneClass *scene)
{
	scene->Unregister(this, SceneClass::ON_FRAME_UPDATE);
	RenderObjClass::Notify_Removed(scene);
}

void Rectangle3DClass::Set_Color(const Vector4 &color)
{
	Change_Vertex_Color(0, color, 0);
	Change_Vertex_Color(1, color, 0);
	Change_Vertex_Color(2, color, 0);
	Change_Vertex_Color(3, color, 0);
}

void Rectangle3DClass::Set_Rect(const Vector4 &rect)
{
	Move_Vertex(0, rect.X, rect.Y, 0);
	Move_Vertex(1, rect.Z + rect.X, rect.Y, 0);
	Move_Vertex(2, rect.X, rect.Y - rect.W, 0);
	Move_Vertex(3, rect.Z + rect.X, rect.Y - rect.W, 0);
}

/*
**	Reconstruction notes (rect3d.cpp, client 0x6E2290-0x6E2B40; __FILE__ 0xB92CE8, G_ASSERT(0) on the
**	client's lines 92 (the copy constructor, inlined in Clone) and 100 (operator=); D25: blank lines keep
**	them there).
**
**	Rectangle3DClass: DynamicMeshClass(2, 4) with one vertex material (black, emissive white), the alpha solid
**	shader without depth test, depth writes or culling, sorted, one tri strip of four vertices in one
**	color (x, y), (x + w, y), (x, y - h), (x + w, y - h), an identity transform. Copying asserts.
**	Class_ID (0x1000A) is inline: the linker kept fontsys_cursor.obj's copy (0x685840), which the
**	cursor's table shares. 0x6E2B30 / 0x6E2B40 are the compiler's adjustor thunks for the second and
**	third tables.
**
**	The constructor's Set_Force_Visible(true) (RenderObjClass's inline virtual, called directly and folded to
**	`Bits |= IS_FORCE_VISIBLE`) is the client's form: its inline cost leaves Switch_To_Multi_Vertex_Color out of
**	line (0x6B7230) and all four Vertex calls' UV inline, as the client has them; the bare `Bits |=` inlined
**	Switch and called the last UV.
*/
