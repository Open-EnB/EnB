// Earth & Beyond client (reconstruction): app\shared\ the land's displacement-mapped companion, client 0x466BE0-0x468E70
// (file name unknown: NAME 1). Notes at the end.
#include <d3dx8.h>
#include "landdmap.h"
#include "heightfield.h"
#include "registry.h"
#include "camera.h"
#include "rinfo.h"
#include "matrix3d.h"

DisplacementMapLandClass *TheDisplacementMapLand;

// NAME 1: unknown; a vertex shader constant with an empty destructor (the client's function-local static registers 0x4676B0
// through atexit)
struct LandDMapConstantStruct
{
	LandDMapConstantStruct(float x, float y, float z, float w)	{ V[0] = x; V[1] = y; V[2] = z; V[3] = w; }
	~LandDMapConstantStruct(void)	{ }
	float V[4];
};	// NAME 1: unknown

// NAME 1: unknown; the displacement vertex shader (0xB71650)
static char Unknown_B71650[] =
	"\n"
	"\n"
	"\n"
	"vs.1.1\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"\n"
	"mov r0, v0\n"
	"\n"
	"mov r2, v3\n"
	"dp3 r2.w,r2,r2\n"
	"rsq r2.w,r2.w\n"
	"mul r2,r2, r2.w\n"
	"\n"
	"mul r1, r2, c5.x\n"
	"mov r3.x,v3.w\n"
	"\n"
	"mul r1.xyz, r1.xyz, r3.x\n"
	"add r0.xyz, r0.xyz, r1.xyz\n"
	"\n"
	"m4x4 r1, r0, c6\n"
	"mov oPos, r1\n"
	"\n"
	"mov oT0.xy, v7.xy\n"
	"mov oT1.xy, v8.xy\n"
	"\n"
	"add r1, r1, -c10.x\t\n"
	"rcp r1.y, c10.z\t\n"
	"\n"
	"\n"
	"mad oFog.x, -r1.z, r1.y, c11.y\n"
	"";


DisplacementMapLandClass::DisplacementMapLandClass(HeightMapClass *field, float detail_u, float detail_v) :
	Cells(NULL),
	Enabled(false),
	Unknown11(true),
	Wireframe(false),
	HeightMap(field),
	TessellationRate(80000.0f),
	DisplacementTexture(NULL),
	HeightTexture(NULL)
{
	Read_Registry();
	Check_Hardware();
	Unknown0C = 1;
	if (Enabled) {
		Create_DMap();
		Create_Height_Texture();
		Unknown_4677B0(HeightMap);
		Unknown_467910();
		Unknown_467A50(detail_u, detail_v);
		Unknown_467E40();
		return;
	}
	Unknown11 = false;
}

DisplacementMapLandClass::~DisplacementMapLandClass(void)
{
	if (Enabled) {
		Release_Displacement_Map();
		Release_Height_Texture();
		Release_Vertex_Shader();
		Release_Cells();
	}
}

void Unknown_466E70(HeightMapClass *field, float detail_u, float detail_v)
{
	TheDisplacementMapLand = new DisplacementMapLandClass(field, detail_u, detail_v);
}

void Unknown_466F10(void)
{
	if (TheDisplacementMapLand != NULL) {
		delete TheDisplacementMapLand;
	}
	TheDisplacementMapLand = NULL;
}

void DisplacementMapLandClass::Unknown_466F40(CameraClass &camera, int lod, const Matrix4 &scale)
{
}

// 0x466F60: the scale factors are by-value Vector3 copies of the field's spacing (Get_Scale() returns by value: the client's integer-move temporaries, frame
// 0x220); the DWORD one read as constant 4's float bits gives the client's second store of 1 (+0x4C)

void DisplacementMapLandClass::Render(RenderInfoClass &rinfo)
{
	if (!Unknown11) {
		return;
	}

	float size = (float)(unsigned int)HeightMap->Get_Size();
	D3DXMATRIX scale;
	D3DXMatrixScaling(&scale, HeightMap->Get_Spacing_Vector().X * size, HeightMap->Get_Spacing_Vector().Y * size, HeightMap->Get_Spacing_Vector().Z * size);



	D3DXMATRIX proj;
	D3DXMATRIX view;
	D3DXMATRIX world;
	DX8Wrapper::_Get_D3D_Device8()->GetTransform(D3DTS_PROJECTION, &proj);
	DX8Wrapper::_Get_D3D_Device8()->GetTransform(D3DTS_VIEW, &view);
	DX8Wrapper::_Get_D3D_Device8()->GetTransform(D3DTS_WORLD, &world);
	DX8Wrapper::Apply_Render_State_Changes();

	Matrix3D camview = rinfo.Camera.Get_View_Matrix();
	view._11 = camview[0][0];
	view._12 = camview[1][0];
	view._13 = camview[2][0];
	view._14 = 0.0f;
	view._21 = camview[0][1];
	view._22 = camview[1][1];
	view._23 = camview[2][1];
	view._24 = 0.0f;
	view._31 = camview[0][2];
	view._32 = camview[1][2];
	view._33 = camview[2][2];
	view._34 = 0.0f;
	view._41 = camview[0][3];
	view._42 = camview[1][3];
	view._43 = camview[2][3];
	view._44 = 1.0f;

	D3DXMATRIX flip(1.0f, 0.0f, 0.0f, 0.0f,
						0.0f, 1.0f, 0.0f, 0.0f,
						0.0f, 0.0f, -1.0f, 0.0f,
						0.0f, 0.0f, 0.0f, 1.0f);
	D3DXMATRIX wvp;
	D3DXMatrixMultiply(&wvp, &scale, &view);
	D3DXMatrixMultiply(&wvp, &wvp, &proj);
	D3DXMatrixTranspose(&wvp, &wvp);
	D3DXMATRIX d3dview;
	D3DXMatrixMultiply(&d3dview, &view, &flip);
	DX8Wrapper::_Get_D3D_Device8()->SetTransform(D3DTS_VIEW, &d3dview);
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(6, &wvp, 4);

	DWORD fog;
	DX8Wrapper::_Get_D3D_Device8()->GetRenderState(D3DRS_FOGENABLE, &fog);
	DX8Wrapper::_Get_D3D_Device8()->GetRenderState(D3DRS_FOGSTART, (DWORD *)&FogStart);
	DX8Wrapper::_Get_D3D_Device8()->GetRenderState(D3DRS_FOGEND, (DWORD *)&FogEnd);
	FogRange = FogEnd - FogStart;
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(10, &FogStart, 1);
	static LandDMapConstantStruct consts(0.0f, 1.0f, 0.5f, 2.0f);
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(11, &consts, 1);

	if (Unknown0C) {
		Unknown_468240(rinfo.Camera, scale);
	}
	Unknown_468D50();

	DWORD one = 1;
	float tess[4];
	tess[0] = TessellationRate; tess[1] = 0.0f; tess[2] = 32.0f;
	tess[3] = *(float *)&one;
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(4, tess, 1);

	D3DXVECTOR4 c5(1.0f, 0.0f, 0.0f, 0.0f);
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(5, &c5, 1);

	DX8Wrapper::_Get_D3D_Device8()->SetTextureStageState(4, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
	DX8Wrapper::_Get_D3D_Device8()->SetTextureStageState(4, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
	DX8Wrapper::_Get_D3D_Device8()->SetTextureStageState(4, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
	DX8Wrapper::_Get_D3D_Device8()->SetTextureStageState(4, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
	DX8Wrapper::_Get_D3D_Device8()->SetTextureStageState(4, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
	DX8Wrapper::_Get_D3D_Device8()->SetTexture(4, DisplacementTexture);
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShader(VertexShader);
	if (Wireframe) {
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
	}
	DX8Wrapper::_Get_D3D_Device8()->SetStreamSource(0, VertexBuffer, 0x34);
	DX8Wrapper::_Get_D3D_Device8()->SetIndices(IndexBuffer, 0);
	DX8Wrapper::_Get_D3D_Device8()->SetTransform(D3DTS_WORLD, &scale);
	DX8Wrapper::_Get_D3D_Device8()->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, VertexCount, 0, IndexCount / 3);
	if (Wireframe) {
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
	}
	DX8Wrapper::_Get_D3D_Device8()->SetTransform(D3DTS_VIEW, &view);
	DX8Wrapper::_Get_D3D_Device8()->SetTransform(D3DTS_WORLD, &world);
}

void DisplacementMapLandClass::Create_DMap(void)
{
	DX8CALL(CreateTexture(DisplacementMapSize, DisplacementMapSize, 0, 0, (D3DFORMAT)0x102B0001, D3DPOOL_DEFAULT, &DisplacementTexture));
}

void DisplacementMapLandClass::Create_Height_Texture(void)
{
	DX8_ErrorCode(D3DXCreateTexture(DX8Wrapper::_Get_D3D_Device8(), DisplacementMapSize, DisplacementMapSize, 0, 0, D3DFMT_L8, D3DPOOL_MANAGED, &HeightTexture));
}

void DisplacementMapLandClass::Release_Displacement_Map(void)
{
	if (DisplacementTexture != NULL) {
		DisplacementTexture->Release();
		DisplacementTexture = NULL;
	}
}

void DisplacementMapLandClass::Release_Height_Texture(void)
{
	if (HeightTexture != NULL) {
		HeightTexture->Release();
		HeightTexture = NULL;
	}
}

void DisplacementMapLandClass::Unknown_4677B0(HeightMapClass *field)
{
	int size = field->Get_Size();
	D3DSURFACE_DESC desc;
	DX8_ErrorCode(HeightTexture->GetLevelDesc(0, &desc));
	float step = (float)size;
	step /= desc.Width;
	D3DLOCKED_RECT rect;
	HeightTexture->LockRect(0, &rect, NULL, 0);
	unsigned char *bits = (unsigned char *)rect.pBits;
	for (unsigned int y = 0; y < desc.Height; y++) {
		for (unsigned int x = 0; x < desc.Width; x++) {
			bits[rect.Pitch * y + x] = field->Get_Height_Byte((int)(x * step), (int)(y * step));
		}
	}
	DX8_ErrorCode(HeightTexture->UnlockRect(0));
	DX8_ErrorCode(D3DXFilterTexture(HeightTexture, NULL, 0, D3DX_FILTER_BOX));
}

void DisplacementMapLandClass::Unknown_467910(void)
{
	int levels = HeightTexture->GetLevelCount();
	for (int level = 0; level < levels; level++) {
		D3DSURFACE_DESC desc;
		DX8_ErrorCode(HeightTexture->GetLevelDesc(level, &desc));
		D3DLOCKED_RECT src;
		D3DLOCKED_RECT dst;
		HeightTexture->LockRect(level, &src, NULL, 0);
		DisplacementTexture->LockRect(level, &dst, NULL, 0);
		unsigned char *from = (unsigned char *)src.pBits;
		unsigned char *to = (unsigned char *)dst.pBits;
		for (unsigned int y = 0; y < desc.Height; y++) {
			for (unsigned int x = 0; x < desc.Width; x++) {
				to[dst.Pitch * y + x] = from[src.Pitch * y + x];
			}
		}
		DX8_ErrorCode(DisplacementTexture->UnlockRect(level));
		DX8_ErrorCode(HeightTexture->UnlockRect(level));
	}
}

// NAME 1: unknown; the 0x34-byte vertex 0x467A50 fills (D3DX types: 0x468920 copies the position with integer moves)
struct LandDMapVertexStruct	// NAME 3 agree qwen+sonnet
{
	D3DXVECTOR3	Position;	// +0x00
	D3DXVECTOR4	Normal;		// NAME 3 agree qwen+sonnet: +0x0C, (0, 0, 1, 0)
	D3DXVECTOR4	UV;			// NAME 3 agree qwen+sonnet: +0x1C, (u, v, 1, 1)
	D3DXVECTOR2	Detail;		// NAME 3 agree qwen+sonnet: +0x2C, (u, v) times the detail scales
};

void DisplacementMapLandClass::Unknown_467A50(float detail_u, float detail_v)
{
	int size = BaseTessellationSize;
	IndexCount = (size * 6 - 6) * (size - 1);
	VertexCount = size * size;
	DX8Wrapper::_Get_D3D_Device8()->CreateIndexBuffer(IndexCount * 2, D3DUSAGE_WRITEONLY | D3DUSAGE_NPATCHES | D3DUSAGE_DYNAMIC,
		D3DFMT_INDEX16, D3DPOOL_DEFAULT, &IndexBuffer);
	{
	unsigned short *indices;
	IndexBuffer->Lock(0, IndexCount * 2, (BYTE **)&indices, 0);
	for (unsigned int y = 1; y < (unsigned int)BaseTessellationSize; y++) {
		for (unsigned int x = 1; x < (unsigned int)BaseTessellationSize; x++) {
			*indices++ = (unsigned short)((unsigned short)(y - 1) * (unsigned short)BaseTessellationSize + x);
			*indices++ = (unsigned short)((unsigned short)y * (unsigned short)BaseTessellationSize + x - 1);
			*indices++ = (unsigned short)((unsigned short)(y - 1) * (unsigned short)BaseTessellationSize + x - 1);
			*indices++ = (unsigned short)((unsigned short)y * (unsigned short)BaseTessellationSize + x);
			*indices++ = (unsigned short)((unsigned short)y * (unsigned short)BaseTessellationSize + x - 1);
			*indices++ = (unsigned short)((unsigned short)(y - 1) * (unsigned short)BaseTessellationSize + x);
		}
	}
	IndexBuffer->Unlock();
	}

	// 0x34-byte vertices, no FVF (the vertex shader's declaration: position, float4 at v3, float4 at v7, float2 at v8)
	DX8Wrapper::_Get_D3D_Device8()->CreateVertexBuffer(VertexCount * 0x34, D3DUSAGE_WRITEONLY | D3DUSAGE_NPATCHES | D3DUSAGE_DYNAMIC,
		0, D3DPOOL_DEFAULT, &VertexBuffer);
	{
	LandDMapVertexStruct *v;
	VertexBuffer->Lock(0, VertexCount * 0x34, (BYTE **)&v, 0);
	float last = (float)(unsigned int)BaseTessellationSize - 1.0f;
	for (unsigned int y = 0; y < (unsigned int)BaseTessellationSize; y++) {
		for (unsigned int x = 0; x < (unsigned int)BaseTessellationSize; x++) {
			float fu = (float)x / last;
			float fv = (float)y / last;
			v->Position = D3DXVECTOR3(fu - 0.5f, fv - 0.5f, 0.0f);
			v->Normal = D3DXVECTOR4(0.0f, 0.0f, 1.0f, 0.0f);
			v->UV = D3DXVECTOR4(fu, fv, 1.0f, 1.0f);
			v->Detail = D3DXVECTOR2(fu * detail_u, fv * detail_v);
			v++;
		}
	}
	VertexBuffer->Unlock();
	}
	Release_Cells();
	Build_Cells();
}

void DisplacementMapLandClass::Unknown_467E00(void)
{
}

void DisplacementMapLandClass::Unknown_467E20(void)
{
}

void DisplacementMapLandClass::Unknown_467E40(void)
{
	// .rdata 0xB71650: the vertex shader's source (read with strlen; the text itself is in the client, not copied here)
	DWORD decl[] = {
		0x88000000,	// D3DVSD_CONST(0, 4), then four constants as raw bits
		0x7FF4614D, 0x7FF86F72, 0x7FF47845, 0x7FD02E31,
		0x7FFF0001, 0x00000001, 0x00000011, 0x00000000,
		0x7FFF0002, 0x7FFE0001, 0x00000004, 0x00000000,
		0xFFF4614D, 0xFFF86F72, 0xFFF47845, 0xFFD02E31,
		D3DVSD_STREAM(0),
		D3DVSD_REG(0, D3DVSDT_FLOAT3),
		D3DVSD_REG(3, D3DVSDT_FLOAT4),
		D3DVSD_REG(7, D3DVSDT_FLOAT4),
		D3DVSD_REG(8, D3DVSDT_FLOAT2),
		D3DVSD_END()
	};
	LPD3DXBUFFER shader = NULL;
	LPD3DXBUFFER errors = NULL;
	if (D3DXAssembleShader(Unknown_B71650, strlen(Unknown_B71650), 0, NULL, &shader, &errors) != D3D_OK) {
		OutputDebugString((const char *)errors->GetBufferPointer());	// import 0xC43E54 (unnamed in client.py; assumed OutputDebugStringA)
	}
	DX8Wrapper::_Get_D3D_Device8()->CreateVertexShader(decl, (DWORD *)shader->GetBufferPointer(), &VertexShader, 0);
	if (shader != NULL) {
		shader->Release();
	}
}

void DisplacementMapLandClass::Release_Vertex_Shader(void)
{
	if (VertexShader != 0) {
		DX8CALL(DeleteVertexShader(VertexShader));
		VertexShader = 0;
	}
}

DWORD DisplacementMapLandClass::Create_Vertex_Shader(const char *source, DWORD *declaration)
{
	LPD3DXBUFFER shader = NULL;
	LPD3DXBUFFER errors = NULL;
	if (D3DXAssembleShader(source, strlen(source), 0, NULL, &shader, &errors) != D3D_OK) {
		OutputDebugString((const char *)errors->GetBufferPointer());
	}
	DX8Wrapper::_Get_D3D_Device8()->CreateVertexShader(declaration, (DWORD *)shader->GetBufferPointer(), &VertexShader, 0);
	if (shader != NULL) {
		shader->Release();
	}
	return VertexShader;
}

void DisplacementMapLandClass::Check_Hardware(void)
{
	if (Enabled && DX8Wrapper::Get_Current_Adapter_Identifier().VendorId == 0x102B
		&& DX8Wrapper::Get_Current_Caps()->Get_Pixel_Shader_Major_Version() == 1
		&& DX8Wrapper::Get_Current_Caps()->Get_Pixel_Shader_Minor_Version() == 3) {
		Enabled = true;
	} else {
		Enabled = false;
	}
}

void DisplacementMapLandClass::Read_Registry(void)
{
	RegistryClass registry("Software\\Westwood Studios\\Earth and Beyond\\Render\\DMap");	// NAME 2 builder
	if (registry.Is_Valid()) {
		Enabled = registry.Get_Int("DisplacementMappingEnabled", 1) != 0;
		BaseTessellationSize = registry.Get_Int("BaseTessellationSize", 16);
		DisplacementMapSize = registry.Get_Int("DisplacementMapSize", 256);
		TessellationRate = (float)registry.Get_Int("TessellationRate", 80000);
	} else {
		Enabled = true;
		BaseTessellationSize = 16;
		DisplacementMapSize = 256;
		TessellationRate = 80000.0f;
	}
}

// NOT EXACT 0x468240: inline budget (the client inlines the unary operator- at all four sites, ours sends its ctor 0x468730 out; attempts.py show 0x468240)
void DisplacementMapLandClass::Unknown_468240(CameraClass &camera, const D3DXMATRIX &scale)
{
	D3DXMATRIX proj;
	D3DXMATRIX view;
	DX8Wrapper::_Get_D3D_Device8()->GetTransform(D3DTS_PROJECTION, &proj);
	DX8Wrapper::_Get_D3D_Device8()->GetTransform(D3DTS_VIEW, &view);
	D3DXMATRIX flip(1.0f, 0.0f, 0.0f, 0.0f,
						0.0f, 1.0f, 0.0f, 0.0f,
						0.0f, 0.0f, -1.0f, 0.0f,
						0.0f, 0.0f, 0.0f, 1.0f);
	D3DXMatrixMultiply(&view, &view, &flip);
	D3DXMATRIX wv;
	D3DXMatrixMultiply(&wv, &scale, &view);
	D3DXMATRIX m;
	D3DXMatrixMultiply(&m, &wv, &proj);
	D3DXMatrixTranspose(&m, &m);
	FrustumPlanes[0] = -(D3DXVECTOR4(m._41, m._42, m._43, m._44) - D3DXVECTOR4(m._11, m._12, m._13, m._14));
	FrustumPlanes[1] = -(D3DXVECTOR4(m._41, m._42, m._43, m._44) + D3DXVECTOR4(m._11, m._12, m._13, m._14));
	FrustumPlanes[2] = -(D3DXVECTOR4(m._41, m._42, m._43, m._44) - D3DXVECTOR4(m._21, m._22, m._23, m._24));
	FrustumPlanes[3] = -(D3DXVECTOR4(m._41, m._42, m._43, m._44) + D3DXVECTOR4(m._21, m._22, m._23, m._24));
}

// 0x468760: the box against the four side planes: 0 outside one, 1 crossing one, 2 inside all (the client's form)
int DisplacementMapLandClass::Unknown_468760(const Vector3 &center, const Vector3 &extent)
{
	float lox = center.X - extent.X;
	float loy = center.Y - extent.Y;
	float loz = center.Z - extent.Z;
	float hix = center.X + extent.X;
	float hiy = extent.Y + center.Y;
	float hiz = extent.Z + center.Z;
	for (int i = 0; i < 4; i++) {
		const D3DXVECTOR4 &p = FrustumPlanes[i];
		// near: the corner with the smallest distance along the plane's normal (kept on the FPU); far: the largest
		float nx, ny, nz;
		D3DXVECTOR4 f;	// the far corner: a 4-vector (the client's frame 0x24 holds its unused w)
		if (p.x >= 0.0f) { nx = lox; f.x = hix; } else { nx = hix; f.x = lox; }
		if (p.y >= 0.0f) { ny = loy; f.y = hiy; } else { ny = hiy; f.y = loy; }
		if (p.z >= 0.0f) { nz = loz; f.z = hiz; } else { nz = hiz; f.z = loz; }
		float d = p.w;
		if (d + (ny * p.y + (nz * p.z + nx * p.x)) > 0.0f) { return 0; }
		if (d + (f.y * p.y + (f.z * p.z + f.x * p.x)) >= 0.0f) { return 1; }
	}
	return 2;
}

void DisplacementMapLandClass::Release_Cells(void)
{
	delete [] Cells;
	Cells = NULL;
}
// NAME 1: unknown; the client inlines it into 0x468920: a corner and the point one unit above it
static inline void Set_Pair(Vector3 &lo, Vector3 &hi, const Vector3 &v)
{
	float y = v.Y;	// NAME 2 builder
	lo = Vector3(v.X, y, v.Z);
	hi = Vector3(v.X, y, v.Z + 1.0f);
}
// NOT EXACT 0x468920: frame (0x8C, the client 0x90: the client keeps X on the FPU and Y in a spare slot for the upper point
// instead of reloading them, and holds the cell counter in memory; masked residue 138 -> 38 rows, 18 with registers
// masked). The corner indices are 16-bit products (imul bx, di); the position is copied as a POD (integer moves)
// and the corner picked through an if-chain on k (an inlined accessor, the client's own shape)
void DisplacementMapLandClass::Build_Cells(void)
{
	Release_Cells();
	CellCount = (BaseTessellationSize - 1) * (BaseTessellationSize - 1);
	Cells = new LandUnknown466BE0CellStruct[CellCount];
	int cell = 0;
	for (unsigned int y = 1; y < (unsigned int)BaseTessellationSize; y++) {
		for (unsigned int x = 1; x < (unsigned int)BaseTessellationSize; x++) {
			Cells[cell].Corner[0] = (unsigned short)((unsigned short)BaseTessellationSize * (unsigned short)(y - 1) + x - 1);
			Cells[cell].Corner[1] = (unsigned short)((unsigned short)BaseTessellationSize * (unsigned short)y + x - 1);
			Cells[cell].Corner[2] = (unsigned short)((unsigned short)BaseTessellationSize * (unsigned short)(y - 1) + x);
			Cells[cell].Corner[3] = (unsigned short)((unsigned short)BaseTessellationSize * (unsigned short)y + x);
			cell++;
		}
	}
	float *verts;
	VertexBuffer->Lock(0, VertexCount * 0x34, (BYTE **)&verts, 0);
	for (int i = 0; i < CellCount; i++) {
		// the four corners, then the four one unit up
		Vector3 points[8];
		for (int k = 0; k < 4; k++) {
			D3DVECTOR p;
			if (k == 0) p = *(const D3DVECTOR *)(verts + Cells[i].Corner[0] * 13);
			else if (k == 1) p = *(const D3DVECTOR *)(verts + Cells[i].Corner[1] * 13);
			else if (k == 2) p = *(const D3DVECTOR *)(verts + Cells[i].Corner[2] * 13);
			else if (k == 3) p = *(const D3DVECTOR *)(verts + Cells[i].Corner[3] * 13);
			Set_Pair(points[k], points[k + 4], Vector3(p.x, p.y, p.z));
		}
		Unknown_468BE0(Cells[i].Box, points);
	}
	VertexBuffer->Unlock();
}

void DisplacementMapLandClass::Unknown_468BE0(AABoxClass &box, const Vector3 *points)
{
	float minx = points[0].X;
	float maxx = points[0].X;
	float miny = points[0].Y;
	float maxy = points[0].Y;
	float minz = points[0].Z;
	float maxz = points[0].Z;
	for (int i = 1; i < 8; i++) {
		if (minx > points[i].X) minx = points[i].X;
		if (maxx < points[i].X) maxx = points[i].X;
		if (miny > points[i].Y) miny = points[i].Y;
		if (maxy < points[i].Y) maxy = points[i].Y;
		if (minz > points[i].Z) minz = points[i].Z;
		if (maxz < points[i].Z) maxz = points[i].Z;
	}
	float cx = (maxx - minx) * 0.5f + minx;
	box.Center.X = cx;
	float cy = (maxy - miny) * 0.5f + miny;
	box.Center.Y = cy;
	float cz = (maxz - minz) * 0.5f + minz;
	box.Center.Z = cz;
	box.Extent.X = (float)fabs(cx - minx);
	box.Extent.Y = (float)fabs(cy - miny);
	box.Extent.Z = (float)fabs(cz - minz);
}

void DisplacementMapLandClass::Unknown_468D50(void)
{
	float *verts;
	VertexBuffer->Lock(0, VertexCount * 0x34, (BYTE **)&verts, 0);
	for (int i = 0; i < VertexCount; i++) {
		verts[i * 13 + 10] = 0.0f;
	}
	for (int c = 0; c < CellCount; c++) {
		int result = Unknown_468760(Cells[c].Box.Center, Cells[c].Box.Extent);
		if (result >= 1) {
			verts[Cells[c].Corner[0] * 13 + 10] = 1.0f;
			verts[Cells[c].Corner[1] * 13 + 10] = 1.0f;
			verts[Cells[c].Corner[2] * 13 + 10] = 1.0f;
			verts[Cells[c].Corner[3] * 13 + 10] = 1.0f;
		}
	}
	VertexBuffer->Unlock();
}

/*
**	Notes
**
**	The object Load_Assets 0x4691D0 creates through 0x466E70 and the land's destructor deletes through 0x466F10: the
**	land drawn with displacement maps where the hardware has them (a Matrox adapter, pixel shader 1.3; the DMap
**	registry key, read only). Separate from land.cpp: the land's destructor calls 0x466F10 out of line. Rebuilt: the
**	constructor 0x466BE0, the destructor 0x466DE0 / 0x466D40, 0x466E70, 0x466F10, the empty 0x466F40 and the registry
**	reader 0x468120. Exact: 0x467910 (the L8 levels into the displacement map), the vertex shader 0x467E40 (its declaration
**	array declared before the two buffers: the client stores the array first), the shader's release 0x467FD0 (inlined in
**	the dtor), the unused generic shader maker 0x468010, the hardware check 0x4680D0 (inlined in the ctor), the cells' release
**	0x4688F0 (inlined in the dtor, 0x467A50 and 0x468920), two empty members 0x467E00 / 0x467E20 (D99 rows) and the box
**	around eight points 0x468BE0 (six float extremes, the centre through float locals, fabs), the buffers' builder
**	0x467A50 (16-bit index products, a D3DX vertex struct, each lock pointer in its own block), the box against the
**	side planes 0x468760 (one test per axis, the far corner a D3DXVECTOR4, the sums as the client adds them). Functional,
**	NOT EXACT (0x468240, Matrox only, never run): the draw's helpers 0x468240, 0x468920 (0x468D50 and the draw 0x466F60 are exact).
**	Compiled with /YX as the render stretch (libdefs.APP_YX_STRETCHES) and <d3dx8.h> first: the client emits D3DXVECTOR4's
**	constructor 0x468730 behind its first user 0x468240 and Vector4's 0x468E70 (Render's Matrix3D rows) behind the last
**	plain function; only a precompiled header holding d3dx8.h ahead of dx8wrapper.h's vector4.h gives both (plain: 0x468E70
**	behind Render; /YX with landdmap.h first: 0x468E70 behind 0x468240 and 0x468730 last).
*/
