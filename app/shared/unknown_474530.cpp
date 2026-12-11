// Earth & Beyond client (reconstruction): app\shared\ terrain, LandPatchClass, Render and the decorations (file name unknown, interim: D137). Notes at the end.
#define ENABLE_WWPROFILE
#include "land.h"
#include "heightfield.h"
#include "texture.h"
#include "vertmaterial.h"
#include "dx8wrapper.h"
#include "dx8indexbuffer.h"
#include "vector2.h"
#include "surfaceclass.h"
#include "dx8vertexbuffer.h"
#include <windows.h>
#include "wwprofile.h"
#include "wwmath.h"
#include <math.h>
#include <queue>
#include "ini.h"
#include "targa.h"
#include "ffactory.h"
#include "wwfile.h"
#include "assetmgr.h"
#include "textureloader.h"
#include "mesh.h"
#include "meshmdl.h"
#include "ww3d.h"
#include "pot.h"
#include "camera.h"
#include "matrix4.h"
#include "aabox.h"
#include "matrix3d.h"
#include "matpass.h"
#include "obbox.h"
#include "rinfo.h"
#include "dx8fvf.h"
#include "vector.h"
#include "landdmap.h"
#include "texproject.h"
#include "quat.h"
#include "random.h"
#include "matinfo.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


	// NAME 1: unknown; deletes a global object (0xBDC0D8) and clears it; called by the land's dtor only


// 0x477E20: the projected triangles as a dynamic FVF 0x252 list (at most 30000 vertices), raised 3 units where the device
// has no z bias, drawn with z bias 1. File-static: Render calls 0x477E20 with no incremental thunk (0x4771BA); defined
// before Render, it is emitted right after it, ahead of Render's atexit stubs 0x4781B0 / 0x4781E0, as in the client
static void Unknown_477E20(std::vector<Vector3> verts)	// NAME 1 neutral [verts 2]: unknown; draws triangles of the land under a projector (its vector by value)
{
	int vertex_count = (int)WWMath::Min((float)verts.size(), 30000.0f);	// NAME 2 builder: vertices drawn (at most 30000)
	int polygon_count = vertex_count / 3;	// NAME 2 builder: triangles drawn
	float z_offset = 0.0f;	// NAME 2 builder: the lift where the device has no z bias
	if (!DX8Wrapper::Get_Current_Caps()->Support_ZBias()) {
		z_offset = 3.0f;
	}
	DynamicIBAccessClass ib(BUFFER_TYPE_DYNAMIC_DX8, vertex_count);	// NAME 2 builder: the index buffer
	{
		DynamicIBAccessClass::WriteLockClass lock(&ib);	// NAME 2 builder: the index lock
		unsigned short *indices = lock.Get_Index_Array();	// NAME 2 builder: the locked indices
		for (int i = 0; i < vertex_count; i++) {	// NAME 2 builder: index
			*indices++ = (unsigned short)i;
		}
	}
	DynamicVBAccessClass vb(BUFFER_TYPE_DYNAMIC_DX8, 0x252, vertex_count);	// NAME 2 builder: the vertex buffer
	{
		DynamicVBAccessClass::WriteLockClass lock(&vb);	// NAME 2 builder: the vertex lock
		unsigned char *vertices = (unsigned char *)lock.Get_Formatted_Vertex_Array();	// NAME 2 builder: the locked vertices
		const FVFInfoClass &fi = vb.FVF_Info();	// NAME 2 builder: the buffer's FVF layout
		int n = 0;	// NAME 2 builder: vertices written
		for (std::vector<Vector3>::iterator it = verts.begin(); it != verts.end(); it++) {	// NAME 2 builder: the projected corner
			*(Vector3 *)(vertices + fi.Get_Location_Offset()) = Vector3((*it).X, (*it).Y, (*it).Z + z_offset);
			vertices += fi.Get_FVF_Size();
			if (++n >= vertex_count) break;
		}
	}
	DX8Wrapper::Set_Index_Buffer(ib, 0);
	DX8Wrapper::Set_Vertex_Buffer(vb);
	DX8Wrapper::Set_DX8_Render_State(D3DRS_ZBIAS, 1);
	DX8Wrapper::Draw_Triangles(0, (unsigned short)polygon_count, 0, (unsigned short)vertex_count);
	DX8Wrapper::Set_DX8_Render_State(D3DRS_ZBIAS, 0);
}


// NAME 2: a quad's four corners at a height into the sea's vertex list. A macro: Render 0x474B30 inlines all 36 Adds and
// calls the DX8 setters at its end out of line; through an inline function the extra level leaves the Adds out of line
// The corner is the caller's one Vector3 q_ (Render keeps every quad's corner in one frame slot)
#define Add_Sea_Quad(quads, x, y, dx, dy, z) do { \
	q_.Set((x), (y), (z)); \
	(quads).Add(q_); \
	(quads).Add(Vector3(q_.X + (dx), q_.Y, q_.Z)); \
	(quads).Add(Vector3(q_.X + (dx), q_.Y + (dy), q_.Z)); \
	(quads).Add(Vector3(q_.X, q_.Y + (dy), q_.Z)); \
} while (0)

LandPatchClass::LandPatchClass(LandClass *land) :	// NAME 2 builder [land 2]
	VertexBuffer(NULL),
	Land(land),
	Level(0),
	Quarters(0),
	X(0),
	Y(0),
	Z(0)
{
}

// The client calls it out of line from the land's destructor (0x46A656), as ours does without a pragma
// (BD1, 2026-11-30; it once took auto_inline(off))

LandPatchClass::~LandPatchClass(void)	// NAME 2 builder
{
	REF_PTR_RELEASE(VertexBuffer);
}

void LandPatchClass::Draw_Base(void)
{
	DX8Wrapper::Set_Vertex_Buffer(VertexBuffer);
	DX8Wrapper::Draw_Strip(0, (unsigned short)Land->StripCounts[Level], 0, (unsigned short)VertexCount);
}

void LandPatchClass::Draw(void)
{
	int quarter = Land->EdgeCounts[Level] >> 2;  // NAME 2 builder
	if (Quarters & 1) DX8Wrapper::Draw_Triangles(0, quarter / 3, 0, VertexCount);
	if (Quarters & 2) DX8Wrapper::Draw_Triangles(quarter, quarter / 3, 0, VertexCount);
	if (Quarters & 4) DX8Wrapper::Draw_Triangles(quarter * 2, quarter / 3, 0, VertexCount);
	if (Quarters & 8) DX8Wrapper::Draw_Triangles(quarter * 3, quarter / 3, 0, VertexCount);
}


// NAME 2: the patch vertex, FVF 0x202 (0x4746C0)
struct LandVertexStruct
{
	float	X;	// NAME 2 builder
	float	Y;	// NAME 2 builder
	float	Z;	// NAME 2 builder
	float	U1;	// NAME 2 builder
	float	V1;	// NAME 2 builder
	float	U2;	// NAME 2 builder
	float	V2;	// NAME 2 builder
};

void LandPatchClass::Init(int size, int x, int y, float detail_u, float detail_v)	// NAME 2 builder [size 2, x 1, y 1, detail_u 2, detail_v 2]
{
	Size = size;
	VertexCount = size * size;
	VertexBuffer = new DX8VertexBufferClass(0x202, VertexCount);
	Build_Vertices(x, y, detail_u, detail_v);
}

// NOT EXACT 0x474790: order-only (4 masked rows: the client sets xi = x after the inner loop's Size test, ours before;
// i and xi stepped together in the for (i++, xi++: 7 -> 4 rows, SR6); attempts.csv 0x474790)
void LandPatchClass::Build_Vertices(int x, int y, float detail_u, float detail_v)	// NAME 2 builder [x 1, y 1, detail_u 2, detail_v 2]
{
	float lowest = 2.0f;	// NAME 2 builder
	float highest = -1.0f;	// NAME 2 builder
	float inv_size = 1.0f / (float)(unsigned int)Land->Field->Get_Size();	// NAME 2 builder
	float vscale = Land->Field->Get_VScale();	// NAME 2 builder
	float height_scale = 1.0f / vscale;	// NAME 2 builder
	{
		VertexBufferClass::WriteLockClass lock(VertexBuffer);	// NAME 2 builder
		LandVertexStruct *vertex = (LandVertexStruct *)lock.Get_Vertex_Array();	// NAME 2 builder
		for (int j = 0; j < Size; j++) {	// NAME 1 neutral
			int xi = x;	// NAME 1 neutral
			for (int i = 0; i < Size; i++, xi++) {	// NAME 1 neutral
				vertex->X = (float)i;
				vertex->Y = (float)j;
				float height = Land->Field->Get_Height_2(xi, j + y) * height_scale;	// NAME 2 builder
				if (lowest >= height) lowest = height;
				if (highest <= height) highest = height;
				vertex->Z = height;
				float v = (float)(j + y) * inv_size;	// NAME 1 neutral
				vertex->V1 = v;
				vertex->V2 = v * detail_v;
				float u = (float)xi * inv_size;	// NAME 1 neutral
				vertex->U1 = u;
				vertex->U2 = u * detail_u;
				vertex++;
			}
		}
	}
	MidHeight = (highest + lowest) * 0.5f;
}

LandPatchRecordClass::LandPatchRecordClass(void) :	// NAME 2 builder
	TreeVertexCount(0),
	TreeIndexCount(0),
	ShadowVertexCount(0),
	Unknown1C(0),
	Visible(false),
	Level(0)
{
}

// The client releases the four pointers in the body, then again as members (0x4749D0); the land's destructor keeps
// the client's EH states without an auto_inline pragma here (BD1, 2026-11-30; nor does the patch's above)

LandPatchRecordClass::~LandPatchRecordClass(void)
{
	TreeVertexBuffer = NULL;
	TreeIndexBuffer = NULL;
	ShadowVertexBuffer = NULL;
	ShadowIndexBuffer = NULL;
}


// NOT EXACT: written from the pseudocode (0x474B30); VIDTEST's land scene runs it (D101). The world transforms are the
// client's Set_Transform(D3DTS_WORLD, identity) (its ??_H arrays and the flags' and ~WORLD_IDENTITY | WORLD_CHANGED), not
// Set_World_Identity. From the client's bytes (PT5, 2026-11-20; masked residue 2279 -> 261, frame 0x33C as the client):
// the static sea list default-constructed (VectorClass(0, 0), GrowthStep 10) and emptied with Reset_Active (one store,
// no Clear / Resize calls); the patch loop through a patch pointer, its strip and edge buffers by p->Level; each quad's
// corner a Vector3 copied into the list (the macro); the sea index count from Count() / 2 and the vertex buffer written
// through its FVF offsets (0x252, the corner copied, the normal (0, 0, 1), the grid uv a Vector2 local scaled with *=
// and the two detail scales by Vector2's operator *); both records passes read PatchRecords[i] at each use (the
// client reloads +0x18C; with the dead reads below, LND 2026-11-20: 257 -> 223; YSpacing a local, its fstp st(0): 221; B10: the level loop a do-while, the client's mov / inc / cmp 4 / jne tail, with the patch site's corner in x / y / z locals and 7 reads: 139; SZ1 2026-12-09: one q_ for the nine sea quads: 115; AG6 / MG1 2026-12-09: the scale locals vertical_scale / y_spacing / x_spacing loaded in the client's order before tm: 97, 10432 bytes
// (a named Matrix3D id(true) before the projectors: 141, +32 bytes, and DX8Wrapper::Set_Shader 0x47F4E0 no longer out of line); FN2 2026-12-09: the patch loop's body one nested if, no continue: 53 (the projectors' identity copy and pass 2 exact). Left:
// the patch transform by Matrix3D's twelve-float constructor, its scales Get_Spacing_Vector().X / .Y / .Z (a by-value Vector3 per component: the client's three 16-byte slots with xs / ys / vs at +0 / +4 / +8): 22, pass 1's Set_Shader called, frame 0x2F0 -> 0x2FC; the sea's identity a named Matrix4 of the sea block, the patch sea site's x its one local with the sea height through Get_Sea_Level(): frame 0x33C = the client's (44 of 49 slots at its offsets), the unwind funclets equal, raw rows 869 -> 98, masked 24. Left: patch sea site (r14, 14: the client's instructions in other registers, it copies this to edx and loads x into ecx), r18 6 (the rings' half reads the spacing before the size), r42 / r46 (4); five scalar cells (the sea pass counter in the rings' column counter's cell, this, companion, extent_x)
void LandClass::Render(RenderInfoClass &rinfo)
{
	Vector3 q_;  // NAME 2 builder: sea quad corner (one slot for all 9 Add_Sea_Quad sites, client frame)
	DX8Wrapper::Set_Texture(0, LightmapTextures[FrontLightmap]);
	DX8Wrapper::Set_Texture(1, DetailTexture);
	DX8Wrapper::Set_Shader(Shader);
	DX8Wrapper::Set_Material(Material);
	static DynamicVectorClass<Vector3> sea_quads;
	sea_quads.Reset_Active();
	float extent_x = Field->Get_Spacing() * (float)(unsigned int)PatchSize;
	float ys = Field->Get_YSpacing(); float extent_y = (float)(unsigned int)PatchSize * ys;
	bool companion = TheDisplacementMapLand->Unknown11;
	TheDisplacementMapLand->Render(rinfo);
	int level, i;
	level = 0; do {
		LandPatchClass **patch = Patches;
		for (i = PatchCount; i--; patch++) {
			LandPatchClass *p = *patch;
			if (p->Visible && p->Level == level) {
				if (!companion) {
					// the scales through the by-value accessor, one Vector3 temporary per component (the client keeps xs / ys / vs
					// at +0 / +4 / +8 of three slots and loads them Z, Y, X: the twelve arguments evaluated right to left)
					Matrix3D tm(Field->Get_Spacing_Vector().X, 0.0f, 0.0f, p->X,	// NAME 2 builder
						0.0f, Field->Get_Spacing_Vector().Y, 0.0f, p->Y,
						0.0f, 0.0f, Field->Get_Spacing_Vector().Z, p->Z);
					DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
					Set_Strip_Buffer(p->Level);
					p->Draw_Base();
					if (p->Level != 0 && p->Quarters != 0) {
						Set_Edge_Buffer(p->Level);
						p->Draw();
					}
				}
				if (HasSea) {
					{ float x = p->X; Add_Sea_Quad(sea_quads, x, p->Y, extent_x, extent_y, Get_Sea_Level()); }	// NAME 2 builder: the corner's x, the one local of the site (the client keeps it in a cell and reads it for the first Add)
				}
			}

		}
	} while (level++ != MAX_LOD_LEVELS - 1);

	if (HasSea) {
		// ten rings of sea quads around the field, and the corners
		float half = (float)((unsigned int)Field->Get_Size() >> 1) * Field->Get_Spacing();
		int ring, c;
		for (ring = 0; ring < 10; ring++) {
			for (c = 0; c < GridWidth; c++) {
				Add_Sea_Quad(sea_quads, c * extent_x - half, ring * extent_y + half, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, ring * extent_x + half, c * extent_y - half, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, c * extent_x - half, -half - (ring + 1) * extent_y, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, -half - (ring + 1) * extent_x, c * extent_y - half, extent_x, extent_y, SeaLevel);
			}
			for (c = 0; c < 10; c++) {
				Add_Sea_Quad(sea_quads, (c - 10) * extent_x - half, ring * extent_y + half, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, ring * extent_x + half, c * extent_y + half, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, c * extent_x + half, -half - (ring + 1) * extent_y, extent_x, extent_y, SeaLevel);
				Add_Sea_Quad(sea_quads, -half - (ring + 1) * extent_x, -half - (c + 1) * extent_y, extent_x, extent_y, SeaLevel);
			}
		}
		int triangles = sea_quads.Count() / 2;
		DynamicIBAccessClass ib(BUFFER_TYPE_DYNAMIC_DX8, triangles * 3);
		{
			DynamicIBAccessClass::WriteLockClass lock(&ib);
			unsigned short *index = lock.Get_Index_Array();
			for (i = 0; i < triangles / 2; i++) {
				unsigned short base = (unsigned short)(i * 4);
				*index++ = base;
				*index++ = base + 1;
				*index++ = base + 2;
				*index++ = base;
				*index++ = base + 2;
				*index++ = base + 3;
			}
		}
		DX8Wrapper::Set_Index_Buffer(ib, 0);
		Matrix4 identity(true); DX8Wrapper::Set_Transform(D3DTS_WORLD, identity);	// NAME 2 builder: a named local (the client keeps it in a slot of its own, apart from the patch transform's Transpose result)
		for (int sea = 0; sea < SeaCount; sea++) {
			DynamicVBAccessClass vb(BUFFER_TYPE_DYNAMIC_DX8, 0x252, (unsigned short)sea_quads.Count());
			{
				DynamicVBAccessClass::WriteLockClass lock(&vb);
				unsigned char *vertex = (unsigned char *)lock.Get_Formatted_Vertex_Array();
				const FVFInfoClass &fi = vb.FVF_Info();
				float scale = 1.0f / (float)(unsigned int)Field->Get_Size();
				for (i = 0; i < sea_quads.Count(); i++) {
					*(Vector3 *)(vertex + fi.Get_Location_Offset()) = sea_quads[i];
					*(Vector3 *)(vertex + fi.Get_Normal_Offset()) = Vector3(0.0f, 0.0f, 1.0f);
					Vector2 uv;
					Field->World_To_Grid((const Vector2 &)sea_quads[i], &uv.X, &uv.Y);
					uv *= scale;
					*(Vector2 *)(vertex + fi.Get_Tex_Offset(0)) = uv * SeaDetailScales[sea][0];
					*(Vector2 *)(vertex + fi.Get_Tex_Offset(1)) = SeaDetailScales[sea][1] * uv;
					vertex += fi.Get_FVF_Size();
				}
			}
			DX8Wrapper::Set_Vertex_Buffer(vb);
			DX8Wrapper::Set_Texture(0, SeaTextures[sea][0]);
			DX8Wrapper::Set_Texture(1, SeaTextures[sea][1]);
			DX8Wrapper::Set_Shader(SeaShaders[sea]);
			DX8Wrapper::Set_Material(SeaMaterials[sea]);
			DX8Wrapper::Draw_Triangles(0, (unsigned short)triangles, 0, (unsigned short)sea_quads.Count());
		}
	}

	// the projectors on the land (+0x1218): their boxes' triangles drawn with their material passes
	static std::vector<Vector3> projected;
	DX8Wrapper::Set_Transform(D3DTS_WORLD, Matrix3D(true));
	for (std::vector< RefCountPtr<TexProjectClass> >::iterator it = Projectors.begin(); it != Projectors.end(); it++) {
		TexProjectClass *projector = (*it).Peek();
		projected.clear();
		Field->Get_Triangles(projector->Get_Bounding_Volume(), projected);
		projector->Peek_Material_Pass()->Install_Materials();
		Unknown_477E20(projected);
	}

	// the patch records' extra buffers (+0x00 / +0x04 and +0x08 / +0x0C), up to level 2; the dead size() reads spend the
	// inline budget (D272: the count swept again with the do-while: 7): the first pass's Set_Shader / Set_Material called as the client's
	Projectors.size(); Projectors.size(); Projectors.size(); Projectors.size(); Projectors.size(); Projectors.size(); Projectors.size(); if (DecorationsEnabled) {	// device (D302): dead-read x7, holds 0x47F4E0 (removing loses 0x47F4E0 outright)
		if (HasTrees) {
			DX8Wrapper::Set_Texture(0, TreeTexture.Peek());
			DX8Wrapper::Set_Texture(1, NULL);
			DX8Wrapper::Set_Shader(TreeShader);
			DX8Wrapper::Set_Material(TreeMaterial.Peek());
			for (i = 0; i < PatchCount; i++) {
				if (PatchRecords[i].Visible && PatchRecords[i].TreeVertexCount > 0 && (unsigned int)PatchRecords[i].Level < 3) {
					DX8Wrapper::Set_Vertex_Buffer((VertexBufferClass *)PatchRecords[i].TreeVertexBuffer.Peek());
					DX8Wrapper::Set_Index_Buffer((IndexBufferClass *)PatchRecords[i].TreeIndexBuffer.Peek(), 0);
					DX8Wrapper::Draw_Triangles(0, (unsigned short)(PatchRecords[i].TreeIndexCount / 3), 0, (unsigned short)PatchRecords[i].TreeVertexCount);
				}

			}
		}
		if (HasShadows) {
			DX8Wrapper::Set_Texture(0, TreeTexture.Peek());
			DX8Wrapper::Set_Texture(1, NULL);
			DX8Wrapper::Set_Shader(ShadowShader);
			DX8Wrapper::Set_Material(ShadowMaterial.Peek());
			DX8Wrapper::Set_DX8_Render_State(D3DRS_ZBIAS, 1);
			for (i = 0; i < PatchCount; i++) {
				if (PatchRecords[i].Visible && PatchRecords[i].ShadowVertexCount > 0 && (unsigned int)PatchRecords[i].Level < 3) {
					DX8Wrapper::Set_Vertex_Buffer((VertexBufferClass *)PatchRecords[i].ShadowVertexBuffer.Peek());
					DX8Wrapper::Set_Index_Buffer((IndexBufferClass *)PatchRecords[i].ShadowIndexBuffer.Peek(), 0);
					DX8Wrapper::Draw_Triangles(0, (unsigned short)(PatchRecords[i].Unknown1C / 3), 0, (unsigned short)PatchRecords[i].ShadowVertexCount);
				}
			}
			DX8Wrapper::Set_DX8_Render_State(D3DRS_ZBIAS, 0);
		}
	}
}

// The strips run forward and back on alternate rows (an int flag); the edge buffers' fans per side
void LandClass::Generate_Index_Buffers(int size)	// NAME 2 builder [size 2]
{
	int level = MAX_LOD_LEVELS - 1;	// NAME 2 builder
	do {
		int step = 1 << level;	// NAME 2 builder
		int quads = (size - 1) / step;	// NAME 2 builder
		StripCounts[level] = (quads + 2) * quads * 2 - 2;
		IndexBuffers[level] = new DX8IndexBufferClass(StripCounts[level] + 2);
		{
			IndexBufferClass::WriteLockClass lock(IndexBuffers[level]);	// NAME 2 builder
			unsigned short *index = lock.Get_Index_Array();	// NAME 2 builder
			int forward = 1;	// NAME 2 builder
			for (int row = step; row < size; row += step) {	// NAME 2 builder
				if (forward) {
					for (int col = 0; col < size - step; col += step) {	// NAME 2 builder
						*index++ = row * size + col;
						*index++ = col + (row - step) * size;
					}
					*index++ = (row + 1) * size - 1;
					*index++ = (row - step + 1) * size - 1;
					*index++ = (row + 1) * size - 1;
					*index++ = (row + 1) * size - 1;
				} else {
					*index++ = (row - step + 1) * size - 1;
					*index++ = (row + 1) * size - 1;
					unsigned short corner = 0;	// NAME 2 builder
					for (int col = size - 1; col > 0; col -= step) {	// NAME 2 builder
						*index++ = (row - step) * size - step + col;
						corner = col + (row * size - step);
						*index++ = corner;
					}
					*index++ = corner;
					*index++ = corner;
				}
				forward = !forward;
			}
		}
		if (level != 0) {
			EdgeCounts[level] = quads * 12;
			EdgeIndexBuffers[level] = new DX8IndexBufferClass(EdgeCounts[level]);
			IndexBufferClass::WriteLockClass lock(EdgeIndexBuffers[level]);	// NAME 2 builder
			unsigned short *index = lock.Get_Index_Array();	// NAME 2 builder
			int i;	// NAME 1 neutral
			for (i = step; i <= size; i += step) {
				*index++ = (i - step) * size;
				*index++ = i * size;
				*index++ = (i - (step >> 1)) * size;
			}
			for (i = step; i < size; i += step) {
				*index++ = (i - step + 1) * size - 1;
				*index++ = (i - (step >> 1) + 1) * size - 1;
				*index++ = (i + 1) * size - 1;
			}
			for (i = step; i < size; i += step) {
				*index++ = i - step;
				*index++ = i - (step >> 1);
				*index++ = i;
			}
			for (i = step; i < size; i += step) {
				*index++ = (size - 1) * size - step + i;
				*index++ = i + (size - 1) * size;
				*index++ = i + ((size - 1) * size - (step >> 1));
			}
		}
	} while (level-- != 0);
}

void LandClass::Set_Strip_Buffer(int level)
{
	DX8Wrapper::Set_Index_Buffer(IndexBuffers[level], 0);
}

void LandClass::Set_Edge_Buffer(int level)
{
	DX8Wrapper::Set_Index_Buffer(EdgeIndexBuffers[level], 0);
}

void LandClass::Add_Projector(const RefCountPtr<TexProjectClass> &object)
{
	Projectors.push_back(object);
}

void LandClass::Clear_Projectors(void)
{
	Projectors.clear();
}

#include "unknown_4a1590.h"

// NAME 2: the .dcb's first word (0x4795D0, 0x479A50)
#define LAND_DECORATION_ID			0xDEC0DEC0

// NAME 2: a decoration as the .dcb keeps it, 0x20 bytes (0x479A50): no height, the reader puts it on the ground
struct LandDecorationRecordStruct
{
	unsigned char				Proto;
	Quaternion					Rotation;
	float							X;
	float							Y;
	float							Scale;
};

void LandClass::Load_Prototypes(std::vector<std::string> &names, INIClass &ini, const char *section)  // NAME 5 thunk probable [names 2, ini 2, section 2]
{
	int count = ini.Get_Int(section, "NUM_PROTOS", 0);
	for (int i = 0; i < count; i++) {
		char entry[256];
		char name[1024];
		sprintf(entry, "PROTO%d", i);
		ini.Get_String(section, entry, "TDTREE01A", name, sizeof(name));
		names.push_back(name);
	}
}

// 0x478B50: Load_Prototypes 0x478970, which nothing calls in the client, is inlined here (the level that
// leaves the string's assign and the names' insert out of line); the two early returns give the client's frame
// (the ini below the section counter, D252)
void LandClass::Load_Decorations_Ini(std::vector<std::string> &names, std::vector<LandDecorationStruct> &decorations, const char *filename)
{
	INIClass ini;
	char section[256];
	ini.Load(filename);
	if (!ini.Is_Loaded()) return;
	Load_Prototypes(names, ini, "Prototypes");
	unsigned int proto_count = names.size();
	if (proto_count == 0) return;
	int n = 0;
	sprintf(section, "DECO%d", n);
	while (ini.Find_Section(section) != NULL) {
		LandDecorationStruct decoration;
		decoration.Proto = ini.Get_Int(section, "DecID", 0);
		if ((unsigned int)decoration.Proto >= proto_count) {
			decoration.Proto = 0;
		}
		Matrix3D tm(true);
		char buffer[256];
		ini.Get_String(section, "M", "", buffer, sizeof(buffer));
		char *token = strtok(buffer, ",");
		for (int column = 0; column < 4; column++) {
			for (int row = 0; row < 3; row++) {
				if (token != NULL) {
					tm[row][column] = (float)atof(token);
					token = strtok(NULL, ",");
				}
			}
		}
		decoration.Transform = tm;
		decoration.Scale = ini.Get_Float(section, "Scale", 1.0f);
		decorations.push_back(decoration);
		n++;
		sprintf(section, "DECO%d", n);
	}
}

// 0x4791D0: the prototypes and decorations as an ini (Load_Decorations_Ini's layout; M is the matrix column by column,
// "%f" then ",%f"); nothing when either list is empty
void LandClass::Save_Decorations_Ini(std::vector<std::string> &names, std::vector<LandDecorationStruct> &decorations, const char *filename)
{
	INIClass ini;
	unsigned int proto_count = names.size();
	unsigned int count = decorations.size();
	if (proto_count == 0 || count == 0) {
		return;
	}
	ini.Put_Int("Prototypes", "NUM_PROTOS", proto_count);
	char section[256];
	unsigned int i;
	for (i = 0; i < proto_count; i++) {
		sprintf(section, "PROTO%d", i);
		ini.Put_String("Prototypes", section, names[i].c_str());
	}
	for (i = 0; i < count; i++) {
		sprintf(section, "DECO%d", i);
		LandDecorationStruct &decoration = decorations[i];
		ini.Put_Int(section, "DecID", decoration.Proto);
		const Matrix3D &tm = decoration.Transform;
		std::string m;
		bool first = true;
		for (int column = 0; column < 4; column++) {
			for (int row = 0; row < 3; row++) {
				char buffer[512];
				if (first) {
					first = false;
					sprintf(buffer, "%f", tm[row][column]);
				} else {
					sprintf(buffer, ",%f", tm[row][column]);
				}
				m += buffer;
			}
		}
		ini.Put_String(section, "M", m.c_str());
		ini.Put_Float(section, "Scale", decoration.Scale);
	}
	ini.Save(filename);
}

void LandClass::Load_Decorations(std::vector<std::string> &names, std::vector<LandDecorationStruct> &decorations, const char *filename)
{
	if (Field == NULL) {
		return;
	}
	file_auto_ptr file(_TheFileFactory, filename);
	if (!file->Is_Available()) {
		return;
	}
	file->Open(FileClass::READ);
	unsigned int id;
	if (file->Read(&id, 4) != 4 || id != LAND_DECORATION_ID) {
		return;
	}
	unsigned int count;
	if (file->Read(&count, 4) != 4) {
		return;
	}
	for (id = 0; id < count; id++) {
		char name[32];
		memset(name, 0, sizeof(name));
		std::string string;
		if (file->Read(name, sizeof(name)) != sizeof(name)) {
			return;
		}
		string = name;
		names.push_back(string);
	}
	unsigned int decoration_count;
	if (file->Read(&decoration_count, 4) != 4) {
		return;
	}
	for (id = 0; id < decoration_count; id++) {
		LandDecorationRecordStruct record;
		if (file->Read(&record, sizeof(record)) != sizeof(record)) {
			return;
		}
		Quaternion rotation(record.Rotation.X, record.Rotation.Y, record.Rotation.Z, record.Rotation.W);
		Matrix3D tm = Build_Matrix3D(rotation);
		Vector3 pos;
		pos.X = record.X;
		pos.Y = record.Y;
		pos.Z = Field->Get_Height(pos);
		tm.Set_Translation(pos);
		LandDecorationStruct decoration;
		decoration.Proto = record.Proto;
		if ((unsigned int)decoration.Proto > count) {
			decoration.Proto = 0;
		}
		decoration.Transform = tm;
		decoration.Scale = record.Scale;
		decorations.push_back(decoration);
	}
	file->Close();
}

// The decorations as the .dec file: the prototype names (32 bytes each), then per decoration its record (the translation through
// Get_Translation's out-parameter form, as the client's frame shows)
void LandClass::Save_Decorations(std::vector<std::string> &names, std::vector<LandDecorationStruct> &decorations, const char *filename)	// NAME 2 builder [names 2, decorations 2, filename 2]
{
	unsigned int count = names.size();	// NAME 2 builder
	unsigned int decoration_count = decorations.size();	// NAME 2 builder
	if (count == 0 || decoration_count == 0 || count > 255) {
		return;
	}
	file_auto_ptr file(_TheWritingFileFactory, filename);	// NAME 2 builder
	file->Open(FileClass::WRITE);
	unsigned int id = LAND_DECORATION_ID;	// NAME 2 builder
	file->Write(&id, 4);
	file->Write(&count, 4);
	for (id = 0; id < count; id++) {
		char name[32];	// NAME 2 builder
		memset(name, 0, sizeof(name));
		Safe_Strncpy(name, sizeof(name), names[id].c_str());
		file->Write(name, sizeof(name));
	}
	file->Write(&decoration_count, 4);
	for (id = 0; id < decoration_count; id++) {
		LandDecorationRecordStruct record;	// NAME 2 builder
		record.Proto = (unsigned char)decorations[id].Proto;
		Quaternion rotation = Build_Quaternion(decorations[id].Transform);	// NAME 2 builder
		Vector3 pos;	// NAME 2 builder
		decorations[id].Transform.Get_Translation(&pos);
		record.Rotation = rotation;
		record.X = pos.X;
		record.Y = pos.Y;
		record.Scale = decorations[id].Scale;
		file->Write(&record, sizeof(record));
	}
	file->Close();
}

// NAME 2: a decoration vertex, FVF 0x112 (0x47C6A0; the patch records' buffers, 0x47A2F0); plain floats: 0x47DE10 copies it as one block
struct DecorationVertexStruct	// NAME 3 agree qwen+sonnet; was LandDecorationVertexStruct
{
	float						Position[3];
	float						Normal[3];
	float						UV[2];
};

// 0x479D00. The names pushed as names.push_back(name) (the string built by the implicit conversion: the client re-leas
// the temporary for insert) and the decoration added as insert(end(), 1, x), the insert 0x47D930 the client calls (one
// layer less: the decorations' destructor inlines its _Destroy as the client's). Read from the client: Load_Prototypes 0x478970 inlined, the prototype count in a local, a counted loop, the
// transform as an identity Matrix3D turned by Rotate_Z (c + 0, 0 - s, s + 0, c - 0 sign for sign) and copied, the sea
// test through the accessors (docs/attempts/479D00/l20_decode.txt, attempts.csv 0x479D00)
void LandClass::Generate_Decorations(int set)
{
	INIClass ini;
	ini.Load("decoration.ini");
	char section[256];
	sprintf(section, "%d", set);
	int count = ini.Get_Int(section, "NUM_DECOS", 0);
	if (count <= 0) {
		return;
	}
	float min_scale = ini.Get_Float(section, "MIN_SCALE", 1.0f);
	float max_scale = ini.Get_Float(section, "MAX_SCALE", 2.0f);
	std::vector<std::string> names;
	Load_Prototypes(names, ini, section);
	int proto_count = names.size();
	if (proto_count <= 0) {
		return;
	}
	std::vector<LandDecorationStruct> decorations;
	Random4Class random(0x1105);
	for (int i = 0; i < count; i++) {
		LandDecorationStruct decoration;
		decoration.Proto = Pick_Random_Number(random, 0, proto_count - 1);
		decoration.Scale = random.Get_Float() * (max_scale - min_scale) + min_scale;
		Vector3 pos;
		do {
			Vector2 uv(random.Get_Float(), random.Get_Float());
			pos = Field->Sample(uv);
		} while (Has_Sea() && pos.Z <= Get_Sea_Level());
		float angle = random.Get_Float() * (2.0f * WWMATH_PI);
		Matrix3D tm(true);
		tm.Rotate_Z(angle);
		tm.Set_Translation(pos);
		decoration.Transform = tm;
		decorations.insert(decorations.end(), 1, decoration);
	}
	Build_Decorations(names, decorations);
}

// 0x47C580 (VIDTEST 0x418400): the first mesh under robj, depth first, whose name holds ".d" or ".D" (a tree) or ".s" or
// ".S" (its shadow); add-reffed
static RenderObjClass *Find_Decoration_Mesh(RenderObjClass *robj, bool tree)	// NAME 3 agree qwen+sonnet; was Land_Find_Decoration_Mesh: after what it does
{
	RenderObjClass *found = NULL;
	if (robj->Class_ID() == RenderObjClass::CLASSID_MESH) {
		const char *name = robj->Get_Name();
		if (tree) {
			if (name != NULL && (strstr(name, ".d") != NULL || strstr(name, ".D") != NULL)) {
				found = robj;
				robj->Add_Ref();
			}
		} else {
			if (name != NULL && (strstr(name, ".s") != NULL || strstr(name, ".S") != NULL)) {
				found = robj;
				robj->Add_Ref();
			}
		}
	} else {
		int count = robj->Get_Num_Sub_Objects();
		for (int i = 0; i < count; i++) {
			RenderObjClass *sub = robj->Get_Sub_Object(i);
			found = Find_Decoration_Mesh(sub, tree);
			REF_PTR_RELEASE(sub);
			if (found != NULL) {
				break;
			}
		}
	}
	return found;
}

// 0x47C6A0: a mesh's vertices (scaled, then through tm; normals rotated, not normalised; no normals or uvs give zeros) and its
// triangles' indices plus base, appended; returns the largest index the triangles use
// Each index read into its own unsigned short before its maximum (the client loads tri.J / tri.K into di before the previous
// maximum's ftol); the triangle through a reference, the two returns, `polys && points`, the plain normals / uv tests and the
// uncast pushed sums give the client's inlining of the third push_back (attempts.csv 0x47C6A0)
static unsigned short Land_Append_Decoration_Mesh(MeshClass *mesh, std::vector<DecorationVertexStruct> &vertices,
	std::vector<unsigned short> &indices, unsigned short base, const Matrix3D &tm, float scale)	// NAME 2: after what it does
{
	unsigned short largest = 0;
	MeshModelClass *model = mesh->Peek_Model();
	const Vector2 *uv = model->Get_UV_Array(0, 0);
	const TriIndex *polys = model->Get_Polygon_Array();
	const Vector3 *points = model->Get_Vertex_Array();
	const Vector3 *normals = model->Get_Vertex_Normal_Array();
	if (polys && points) {
		int i;
		int vertex_count = model->Get_Vertex_Count();
		int poly_count = model->Get_Polygon_Count();
		for (i = 0; i < vertex_count; i++) {
			Vector3 pos = tm * (scale * points[i]);
			DecorationVertexStruct vertex;
			vertex.Position[0] = pos.X;
			vertex.Position[1] = pos.Y;
			vertex.Position[2] = pos.Z;
			Vector3 normal(0.0f, 0.0f, 0.0f);
			if (normals) {
				normal = tm.Rotate_Vector(normals[i]);
			}
			vertex.Normal[0] = normal.X;
			vertex.Normal[1] = normal.Y;
			vertex.Normal[2] = normal.Z;
			Vector2 tex(0.0f, 0.0f);
			if (uv) {
				tex = uv[i];
			}
			vertex.UV[0] = tex.X;
			vertex.UV[1] = tex.Y;
			vertices.push_back(vertex);
		}
		for (i = 0; i < poly_count; i++) {
			const TriIndex &tri = polys[i];
			unsigned short a = tri.I;
			largest = (unsigned short)WWMath::Max((float)a, (float)largest);
			indices.push_back(base + a);
			unsigned short b = tri.J;
			largest = (unsigned short)WWMath::Max((float)b, (float)largest);
			indices.push_back(base + b);
			unsigned short c = tri.K;
			largest = (unsigned short)WWMath::Max((float)c, (float)largest);
			indices.push_back(base + c);
		}
		return largest;
	}
	return 0;
}

// 0x47A2F0 (VIDTEST 0x416170).
// The prototypes' tree and shadow meshes; the first tree's texture, shader and vertex material (+0x178 / +0x17C / +0x180)
// and the first shadow's shader and material (+0x184 / +0x188), every other prototype's must be the same (else no
// decorations); each decoration appended to its patch's lists (the patch from World_To_Grid over the grid width), the
// shadow turned onto the ground's normal (the quaternion from z to the normal, its half angle not normalised) and lifted 3
// units along it; then the patch records' vertex and index buffers. Nothing when the height field wraps. Overbright
// modify-on-load is on while the prototypes load when the land's +0x135 is set.
void LandClass::Build_Decorations(std::vector<std::string> &names, std::vector<LandDecorationStruct> &decorations)
{
	int count = decorations.size();
	if (count < 1) {
		return;
	}
	int proto_count = names.size();
	std::vector< RefCountPtr<MeshClass> > trees;
	std::vector< RefCountPtr<MeshClass> > shadows;
	HasTrees = false;
	HasShadows = false;
	if (Field->Is_Wrapping()) {
		return;
	}
	if (Flag) {
		WW3D::Enable_Overbright_Modify_On_Load(true);
	}
	int i;
	for (i = 0; i < proto_count; i++) {
		RefCountPtr<RenderObjClass> robj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(names[i].c_str()));
		if (robj == NULL) {
			return;
		}
		MeshClass *mesh = (MeshClass *)Find_Decoration_Mesh(robj.Peek(), true);
		RefCountPtr<MeshClass> tree;
		RefCountPtr<MeshClass> shadow;
		if (mesh != NULL) {
			tree = Create_Get(mesh);
		}
		trees.push_back(tree);
		mesh = (MeshClass *)Find_Decoration_Mesh(robj.Peek(), false);
		if (mesh != NULL) {
			shadow = Create_Get(mesh);
		}
		shadows.push_back(shadow);
	}
	if (Flag) {
		WW3D::Enable_Overbright_Modify_On_Load(false);
	}
	bool has_trees = false;
	bool has_shadows = false;
	for (int j = 0; j < proto_count; j++) {
		MeshClass *mesh = trees[j].Peek();
		if (mesh != NULL) {
			RefCountPtr<MaterialInfoClass> info = Create_Get(mesh->Get_Material_Info());
			TreeTexture = Create_Get(info->Get_Texture(0));
			TreeShader = mesh->Peek_Model()->Get_Shader(0, 0);
			TreeMaterial = Create_Get(info->Get_Vertex_Material(0));
			has_trees = true;
			break;
		}
	}
	for (j = 0; j < proto_count; j++) {
		MeshClass *mesh = shadows[j].Peek();
		if (mesh != NULL) {
			RefCountPtr<MaterialInfoClass> info = Create_Get(mesh->Get_Material_Info());
			ShadowShader = mesh->Peek_Model()->Get_Shader(0, 0);
			ShadowMaterial = Create_Get(info->Get_Vertex_Material(0));
			has_shadows = true;
			break;
		}
	}
	if (!has_trees && !has_shadows) {
		return;
	}
	{
		for (i = 0; i < proto_count; i++) {
			bool same;
			RefCountPtr<MaterialInfoClass> info;
			RefCountPtr<TextureClass> texture;
			ShaderClass shader;
			RefCountPtr<VertexMaterialClass> material;
			MeshClass *tree;
			if (has_trees && (tree = trees[i].Peek()) != NULL) {
				info = Create_Get(tree->Get_Material_Info());
				texture = Create_Get(info->Get_Texture(0));
				shader = tree->Peek_Model()->Get_Shader(0, 0);
				material = Create_Get(info->Get_Vertex_Material(0));
				same = texture == TreeTexture && shader == TreeShader && material->Get_CRC() == TreeMaterial->Get_CRC();
				if (!same) {
					return;
				}
			}
			MeshClass *shadow;
			if (has_shadows && (shadow = shadows[i].Peek()) != NULL) {
				info = Create_Get(shadow->Get_Material_Info());
				texture = Create_Get(info->Get_Texture(0));
				shader = shadow->Peek_Model()->Get_Shader(0, 0);
				material = Create_Get(info->Get_Vertex_Material(0));
				same = texture == TreeTexture && shader == ShadowShader && material->Get_CRC() == ShadowMaterial->Get_CRC();
				if (!same) {
					return;
				}
			}
		}
		HasTrees = has_trees;
		HasShadows = has_shadows;
		std::vector<DecorationVertexStruct> *tree_vertices = new std::vector<DecorationVertexStruct>[PatchCount];
		std::vector<unsigned short> *tree_indices = new std::vector<unsigned short>[PatchCount];
		std::vector<DecorationVertexStruct> *shadow_vertices = new std::vector<DecorationVertexStruct>[PatchCount];
		std::vector<unsigned short> *shadow_indices = new std::vector<unsigned short>[PatchCount];
		unsigned short *tree_counts = new unsigned short[PatchCount];
		unsigned short *shadow_counts = new unsigned short[PatchCount];
		memset(tree_counts, 0, PatchCount * sizeof(unsigned short));
		memset(shadow_counts, 0, PatchCount * sizeof(unsigned short));
		for (int d = 0; d < count; d++) {
			LandDecorationStruct decoration;
			float gi, gj;
			MeshClass *mesh;
			if (HasTrees) {
				decoration = decorations[d];
				mesh = trees[decoration.Proto].Peek();
				if (mesh != NULL) {
					Vector3 pos = decoration.Transform.Get_Translation();
					Field->World_To_Grid((const Vector2 &)pos, &gi, &gj);
					int x = (int)WWMath::Floor(gi / (float)(unsigned int)GridWidth) & GridMask;	// NAME 2 builder: wrapped patch x coordinate
					int y = (int)WWMath::Floor(gj / (float)(unsigned int)GridWidth) & GridMask;	// NAME 2 builder: wrapped patch y coordinate
					int patch = GridWidth * y + x;
					tree_counts[patch] += Land_Append_Decoration_Mesh(mesh, tree_vertices[patch], tree_indices[patch], tree_counts[patch],
						decoration.Transform, decoration.Scale) + 1;
				}
			}
			if (HasShadows) {
				mesh = shadows[decoration.Proto].Peek();
				if (mesh != NULL) {
					const Matrix3D &geometry = decoration.Transform;	// NAME 2 builder: source transform for this decoration
					Matrix3D shadow(geometry);	// NAME 2 builder: transform aligned to the terrain normal
					Field->World_To_Grid((const Vector2 &)decoration.Transform.Get_Translation(), &gi, &gj);
					int x = (int)WWMath::Floor(gi / (float)(unsigned int)GridWidth) & GridMask;	// NAME 2 builder: wrapped patch x coordinate
					int y = (int)WWMath::Floor(gj / (float)(unsigned int)GridWidth) & GridMask;	// NAME 2 builder: wrapped patch y coordinate
					int patch = GridWidth * y + x;
					Vector3 normal;
					Field->Get_Normal(&normal, (const Vector2 &)shadow.Get_Translation());
					shadow.Set_Translation(shadow.Get_Translation() + normal * 3.0f);
					Vector3 z = shadow.Get_Z_Vector();
					Vector3 axis;
					Vector3::Cross_Product(z, normal, &axis);
					if (axis.Length2() > 0.0001f) {
						float cosine = Vector3::Dot_Product(z, normal);
						float angle = (float)acos(cosine);
						Quaternion q;
						float s = WWMath::Sin(angle / 2);
						float c = WWMath::Cos(angle / 2);
						q.X = axis.X * s;
						q.Y = axis.Y * s;
						q.Z = axis.Z * s;
						q[3] = c;
						Vector3 xv = shadow.Get_X_Vector();	// NAME 2 builder
						Vector3 yv = shadow.Get_Y_Vector();	// NAME 2 builder
						Vector3 zv = shadow.Get_Z_Vector();	// NAME 2 builder
						q.Rotate_Vector(xv, &xv);
						q.Rotate_Vector(yv, &yv);
						q.Rotate_Vector(zv, &zv);
						Vector3 translation = shadow.Get_Translation();
						shadow.Set(xv, yv, zv, translation);
					}
					shadow_counts[patch] += Land_Append_Decoration_Mesh(mesh, shadow_vertices[patch], shadow_indices[patch], shadow_counts[patch],
						shadow, decoration.Scale) + 1;
				}
			}
		}
		for (i = 0; i < PatchCount; i++) {
			int nv = tree_vertices[i].size();	// NAME 2 builder: vertex count for this patch
			int ni = tree_indices[i].size();	// NAME 2 builder: index count for this patch
			LandPatchRecordClass *&records = PatchRecords;	// NAME 2 builder: patch records receiving the mesh buffers
			if (nv > 0) {
				records[i].TreeVertexCount = nv;
				records[i].TreeIndexCount = ni;
				records[i].TreeVertexBuffer = Create_NEW(new DX8VertexBufferClass(0x112, (unsigned short)nv));
				records[i].TreeIndexBuffer = Create_NEW(new DX8IndexBufferClass((unsigned short)ni));
				{
					VertexBufferClass::WriteLockClass lock(records[i].TreeVertexBuffer.Peek());	// NAME 2 builder: locks the tree vertex buffer for writing
					DecorationVertexStruct *out = (DecorationVertexStruct *)lock.Get_Vertex_Array();
					for (int v = 0; v < nv; v++) {
						out[v] = tree_vertices[i][v];
					}
				}
				{
					IndexBufferClass::WriteLockClass lock(records[i].TreeIndexBuffer.Peek());	// NAME 2 builder: locks the tree index buffer for writing
					unsigned short *out = lock.Get_Index_Array();
					for (int n = 0; n < ni; n++) {
						out[n] = tree_indices[i][n];
					}
				}
			} else {
				records[i].TreeVertexCount = 0;
				records[i].TreeIndexCount = 0;
				records[i].TreeVertexBuffer = NULL;
				records[i].TreeIndexBuffer = NULL;
			}
			nv = shadow_vertices[i].size();
			ni = shadow_indices[i].size();
			if (nv > 0) {
				records[i].ShadowVertexCount = nv;
				records[i].Unknown1C = ni;
				records[i].ShadowVertexBuffer = Create_NEW(new DX8VertexBufferClass(0x112, (unsigned short)nv));
				records[i].ShadowIndexBuffer = Create_NEW(new DX8IndexBufferClass((unsigned short)ni));
				{
					VertexBufferClass::WriteLockClass lock(records[i].ShadowVertexBuffer.Peek());	// NAME 2 builder: locks the shadow vertex buffer for writing
					DecorationVertexStruct *out = (DecorationVertexStruct *)lock.Get_Vertex_Array();
					for (int v = 0; v < nv; v++) {
						out[v] = shadow_vertices[i][v];
					}
				}
				{
					IndexBufferClass::WriteLockClass lock(records[i].ShadowIndexBuffer.Peek());	// NAME 2 builder: locks the shadow index buffer for writing
					unsigned short *out = lock.Get_Index_Array();
					for (int n = 0; n < ni; n++) {
						out[n] = shadow_indices[i][n];
					}
				}
			} else {
				records[i].ShadowVertexCount = 0;
				records[i].Unknown1C = 0;
				records[i].ShadowVertexBuffer = NULL;
				records[i].ShadowIndexBuffer = NULL;
			}
		}
		delete [] tree_vertices;
		delete [] tree_indices;
		delete [] shadow_vertices;
		delete [] shadow_indices;
		delete [] tree_counts;
		delete [] shadow_counts;
	}
}

/*
**	RECONSTRUCTED: LandPatchClass, Render and the decorations (client 0x474530-0x47F520), the third object of the terrain's code:
**	land.cpp's end-of-file notes describe the three and the evidence for the split.
*/
