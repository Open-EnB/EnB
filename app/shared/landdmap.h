// Earth & Beyond client (reconstruction): app\shared\ the land's displacement-mapped companion (file name unknown).
#ifndef __LANDDMAP_H
#define __LANDDMAP_H

#include "dx8wrapper.h"
#include "aabox.h"
#include <d3dx8.h>

class HeightMapClass;
class CameraClass;
class Matrix4x4;
class RenderInfoClass;

void Unknown_466E70(HeightMapClass *field, float detail_u, float detail_v);	// NAME 1: unknown; news the global object (0x90 bytes, 0xBDC0D8) Unknown_466F10 deletes; called by Load_Assets only
void Unknown_466F10(void);
// NAME 1: unknown; a cell of the base mesh: its bounds (0x468BE0) and its four corner vertices (0x468920)
struct LandUnknown466BE0CellStruct
{
	AABoxClass					Box;			// +0x00
	unsigned int				Corner[4];	// +0x18, vertex indices (y-1, x-1), (y, x-1), (y-1, x), (y, x)
};

// NAME 1: unknown; the object Unknown_466E70 makes (0x90 bytes, vtable 0xAE8974, ctor 0x466BE0): the land's displacement-mapped
// variant, on only for a Matrox adapter (vendor 0x102B) with pixel shader 1.3 and the registry's DisplacementMappingEnabled
// (Software\Westwood Studios\Earth and Beyond\Render\DMap, 0x468120); Update_Patches and Render use it while its +0x11 is set
class DisplacementMapLandClass  // NAME 5 thunk confirmed
{
public:
	protected: friend void Unknown_466E70(HeightMapClass *field, float detail_u, float detail_v); friend void Unknown_466F10(void); DisplacementMapLandClass(HeightMapClass *field, float detail_u, float detail_v);  // NAME 5 thunk confirmed [field 2, detail_u 2, detail_v 2]
	virtual ~DisplacementMapLandClass(void); public:  // NAME 5 thunk confirmed
	void							Unknown_466F40(CameraClass &camera, int lod, const Matrix4x4 &scale);	// NAME 1 neutral [camera 2, lod 2, scale 2]: empty body, use not shown
	void							Render(RenderInfoClass &rinfo);	// NAME 3 agree qwen+sonnet; was Unknown_466F60: unknown; called first by Render 0x474B30
	private: void							Create_DMap(void); public:  // NAME 5 thunk probable; was Create_Displacement_Map
	void							Create_Height_Texture(void);	// NAME 3 agree qwen+sonnet: D3DXCreateTexture into +0x34 (0x467710; inlined in the ctor)
	void							Release_Displacement_Map(void);	// NAME 2: (0x467750; inlined in the dtor)
	void							Release_Height_Texture(void);	// NAME 2: (0x467780; inlined in the dtor)
	void							Read_Registry(void);	// NAME 2: reads the DMap key's four values (0x468120)
	void							Unknown_4677B0(HeightMapClass *field);	// NAME 1: unknown; the height field into the L8 texture (+0x34)
	void							Unknown_467910(void);	// NAME 1: unknown; the L8 texture's levels into the displacement map (+0x30)
	void							Unknown_467A50(float detail_u, float detail_v);	// NAME 1: unknown; the base mesh's index and vertex buffers
	void							Unknown_467E00(void);	// NAME 1: unknown; empty, no caller (0x467E00: a bare ret)
	void							Unknown_467E20(void);	// NAME 1: unknown; empty, no caller (0x467E20: a bare ret)
	void							Unknown_467E40(void);	// NAME 1: unknown; the vertex shader (+0x2C)
	void							Release_Vertex_Shader(void);	// NAME 3 agree qwen+sonnet: DeleteVertexShader of +0x2C (0x467FD0; inlined in the dtor)
	DWORD							Create_Vertex_Shader(const char *source, DWORD *declaration);	// NAME 3 agree qwen+sonnet: assembles a shader into +0x2C (0x468010; never called)
	void							Check_Hardware(void);	// NAME 2: keeps Enabled only on a Matrox (0x102B) with pixel shader 1.3 (0x4680D0; inlined in the ctor)
	void							Unknown_468240(CameraClass &camera, const D3DXMATRIX &scale);	// NAME 1: unknown; the planes (+0x40) from scale * view * proj
	int							Unknown_468760(const Vector3 &center, const Vector3 &extent);	// NAME 1: unknown; 0 outside a plane, 1 crossing, 2 inside
	void							Release_Cells(void);	// NAME 3 agree qwen+sonnet: deletes the cells (+0x04) (0x4688F0; inlined in the dtor, 0x467A50 and 0x468920)
	void							Build_Cells(void);	// NAME 3 agree qwen+sonnet; was Unknown_468920: unknown; the cells (+0x04) and their bounds
	void							Unknown_468BE0(AABoxClass &box, const D3DXVECTOR3 *points);	// NAME 1 neutral [box 2, points 2]: unknown; the box around eight points
	void							Unknown_468D50(void);	// NAME 1: unknown; marks the vertices of the cells inside the planes

	LandUnknown466BE0CellStruct *	Cells;			// NAME 3 agree qwen+sonnet; was Unknown04: +0x04, the cells (0x468920), deleted by the dtor and 0x467A50
	int							CellCount;							// NAME 3 agree qwen+sonnet; was Unknown08: +0x08, the cell count, (size - 1) squared (0x468920)
	int							Unknown0C;							// NAME 1: +0x0C, 1 after the ctor
	bool							Enabled;									// NAME 5: +0x10, DisplacementMappingEnabled (registry), cleared without the hardware
	bool							Unknown11;							// NAME 1: +0x11, the land uses the object (cleared when not Enabled)
	bool							Wireframe;	// NAME 3 agree qwen+sonnet; was UnaryNextLinkToTarget
	int							BaseTessellationSize;				// NAME 5: +0x14, BaseTessellationSize (registry, 16)
	int							DisplacementMapSize;					// NAME 5: +0x18, DisplacementMapSize (registry, 256)
	HeightMapClass *		HeightMap;									// NAME 3 agree qwen+sonnet; was Field: +0x1C, the ctor's argument
	float							TessellationRate;						// NAME 5: +0x20, TessellationRate (registry, 80000)
	IDirect3DVertexBuffer8 *	VertexBuffer;						// NAME 3 agree qwen+sonnet: +0x24, CreateVertexBuffer (0x467A50)
	IDirect3DIndexBuffer8 *	IndexBuffer;							// NAME 3 agree qwen+sonnet: +0x28, CreateIndexBuffer (0x467A50)
	DWORD							VertexShader;							// NAME 3 agree qwen+sonnet: +0x2C, DeleteVertexShader in the dtor
	IDirect3DTexture8 *		DisplacementTexture;						// NAME 3 agree qwen+sonnet; was DisplacementMap: +0x30, format 0x102B0001 (CreateTexture in the ctor)
	IDirect3DTexture8 *		HeightTexture;							// NAME 3 agree qwen+sonnet: +0x34, D3DFMT_L8, managed (D3DXCreateTexture in the ctor)
	int							IndexCount;								// NAME 3 agree qwen+sonnet: +0x38, (6 size - 6)(size - 1) (0x467A50)
	int							VertexCount;							// NAME 3 agree qwen+sonnet: +0x3C, size squared (0x467A50)
	D3DXVECTOR4					FrustumPlanes[4];							// NAME 3 agree qwen+sonnet; was Planes: +0x40, the side planes of scale * view * proj (0x468240: D3DXVECTOR4 differences, its ctor 0x468730 out of line)
	float							FogStart;								// NAME 3 agree qwen+sonnet: +0x80, D3DRS_FOGSTART read back by 0x466F60
	float							FogEnd;								// NAME 3 agree qwen+sonnet: +0x84
	float							FogRange;								// NAME 3 agree qwen+sonnet: +0x88, FogEnd - FogStart
	float							Unknown8C;							// NAME 1: +0x8C, never written
};

extern DisplacementMapLandClass *DisplacementMapLand;	// 0xBDC0D8 (landdmap.cpp)  // NAME 2 builder: provisional (C27), order-fit (bssorder): landdmap.obj's client .bss order ($S216 0xBDC0C0, consts 0xBDC0C8, it 0xBDC0D8; slot 40), a $S guard-number cause not ruled out; was TheDisplacementMapLand, Unknown_BDC0D8

#endif //__LANDDMAP_H
