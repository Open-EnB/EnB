// Earth & Beyond client (reconstruction): app\shared\ the land's displacement-mapped companion, client 0x466BE0-0x468E70
// (file name unknown: NAME 1). Notes at the end.
#include <d3dx8.h>
#include "landdmap.h"
#include "heightfield.h"
#include "registry.h"
#include "camera.h"
#include "rinfo.h"
#include "matrix3d.h"

DisplacementMapLandClass *DisplacementMapLand;

// NAME 1: unknown; a vertex shader constant with an empty destructor (the client's function-local static registers 0x4676B0
// through atexit)
struct LandDMapConstantStruct
{
	LandDMapConstantStruct(float x, float y, float z, float w)	{ V[0] = x; V[1] = y; V[2] = z; V[3] = w; }
	~LandDMapConstantStruct(void)	{ }
	float V[4];
};	// NAME 1: unknown

// The displacement vertex shader (0xB71650) in the output form of Westwood's shader pre-processor (shdpp.exe; as
// wwshade's *.vsh_code.h): the pre-processed source text (326 characters and its NUL, zero padded to a DWORD) packed
// little-endian into DWORDs and followed by shdpp's 0x00000000 terminator: 332 bytes of .data, as the client's. It reads:
//
//
//
//
//	vs.1.1
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//	mov r0, v0
//
//	mov r2, v3
//	dp3 r2.w,r2,r2
//	rsq r2.w,r2.w
//	mul r2,r2, r2.w
//
//	mul r1, r2, c5.x
//	mov r3.x,v3.w
//
//	mul r1.xyz, r1.xyz, r3.x
//	add r0.xyz, r0.xyz, r1.xyz
//
//	m4x4 r1, r0, c6
//	mov oPos, r1
//
//	mov oT0.xy, v7.xy
//	mov oT1.xy, v8.xy
//
//	add r1, r1, -c10.x	
//	rcp r1.y, c10.z	
//
//
//	mad oFog.x, -r1.z, r1.y, c11.y
DWORD Unknown_B71650[]={	// NAME 1 neutral: the shader file's name is not in the client (shdpp names the array <file>_vsh_code)
0x760a0a0a,	0x2e312e73,	0x0a0a0a31,	0x0a0a0a0a,	0x0a0a0a0a,	0x0a0a0a0a,	0x0a0a0a0a,	0x0a0a0a0a,
0x6d0a0a0a,	0x7220766f,	0x76202c30,	0x6d0a0a30,	0x7220766f,	0x76202c32,	0x70640a33,	0x32722033,
0x722c772e,	0x32722c32,	0x7173720a,	0x2e327220,	0x32722c77,	0x6d0a772e,	0x72206c75,	0x32722c32,
0x3272202c,	0x0a0a772e,	0x206c756d,	0x202c3172,	0x202c3272,	0x782e3563,	0x766f6d0a,	0x2e337220,
0x33762c78,	0x0a0a772e,	0x206c756d,	0x782e3172,	0x202c7a79,	0x782e3172,	0x202c7a79,	0x782e3372,
0x6464610a,	0x2e307220,	0x2c7a7978,	0x2e307220,	0x2c7a7978,	0x2e317220,	0x0a7a7978,	0x78346d0a,
0x31722034,	0x3072202c,	0x3663202c,	0x766f6d0a,	0x6f506f20,	0x72202c73,	0x6d0a0a31,	0x6f20766f,
0x782e3054,	0x76202c79,	0x79782e37,	0x766f6d0a,	0x31546f20,	0x2c79782e,	0x2e387620,	0x0a0a7978,
0x20646461,	0x202c3172,	0x202c3172,	0x3031632d,	0x0a09782e,	0x20706372,	0x792e3172,	0x3163202c,
0x097a2e30,	0x6d0a0a0a,	0x6f206461,	0x2e676f46,	0x2d202c78,	0x7a2e3172,	0x3172202c,	0x202c792e,
0x2e313163,	0x00000a79,
0x00000000};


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
	DisplacementMapLand = new DisplacementMapLandClass(field, detail_u, detail_v);
}

void Unknown_466F10(void)
{
	if (DisplacementMapLand != NULL) {
		delete DisplacementMapLand;
	}
	DisplacementMapLand = NULL;
}

void DisplacementMapLandClass::Unknown_466F40(CameraClass &camera, int lod, const Matrix4x4 &scale)
{
}

// 0x466F60: the scale factors are by-value Vector3 copies of the field's spacing (Get_Scale() returns by value: the client's integer-move temporaries, frame
// 0x220); the DWORD one read as constant 4's float bits gives the client's second store of 1 (+0x4C)

void DisplacementMapLandClass::Render(RenderInfoClass &rinfo)
{
	if (!Unknown11)
		return;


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
	static LandDMapConstantStruct vs_consts(0.0f, 1.0f, 0.5f, 2.0f);	// NAME 2 builder: order-fit, provisional: vertex shader constant 11; with the unbraced return above (scope ?3?) the client's .bss order
	DX8Wrapper::_Get_D3D_Device8()->SetVertexShaderConstant(11, &vs_consts, 1);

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
	if (D3DXAssembleShader((const char *)Unknown_B71650, strlen((const char *)Unknown_B71650), 0, NULL, &shader, &errors) != D3D_OK) {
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

// 0x468240: side frustum planes via D3DXMATRIX::operator() and explicit D3DXVECTOR4 negation through a local (binary -/+ ctors out of line at sites 0-1, inlined at 2-3; no ??G/??H emitted)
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
	D3DXVECTOR4 v;	// NAME 2 builder
	v = D3DXVECTOR4(m(3,0), m(3,1), m(3,2), m(3,3)) - D3DXVECTOR4(m(0,0), m(0,1), m(0,2), m(0,3));
	FrustumPlanes[0] = D3DXVECTOR4(-v.x, -v.y, -v.z, -v.w);
	v = D3DXVECTOR4(m(3,0), m(3,1), m(3,2), m(3,3)) + D3DXVECTOR4(m(0,0), m(0,1), m(0,2), m(0,3));
	FrustumPlanes[1] = D3DXVECTOR4(-v.x, -v.y, -v.z, -v.w);
	v = D3DXVECTOR4(m(3,0), m(3,1), m(3,2), m(3,3)) - D3DXVECTOR4(m(1,0), m(1,1), m(1,2), m(1,3));
	FrustumPlanes[2] = D3DXVECTOR4(-v.x, -v.y, -v.z, -v.w);
	v = D3DXVECTOR4(m(3,0), m(3,1), m(3,2), m(3,3)) + D3DXVECTOR4(m(1,0), m(1,1), m(1,2), m(1,3));
	FrustumPlanes[3] = D3DXVECTOR4(-v.x, -v.y, -v.z, -v.w);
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
// 0x468920: the corner indices are 16-bit products (imul bx, di); the position is copied as a D3DXVECTOR3 (integer moves),
// picked through an if-chain on k, and the upper/lower points built with D3DXVECTOR3::operator+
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
	LandDMapVertexStruct *verts;	// NAME 2 builder
	VertexBuffer->Lock(0, VertexCount * sizeof(LandDMapVertexStruct), (BYTE **)&verts, 0);
	for (int i = 0; i < CellCount; i++) {
		// the four corners, then the four one unit up
		D3DXVECTOR3 points[8];	// NAME 2 builder
		for (int k = 0; k < 4; k++) {
			D3DXVECTOR3 p;	// NAME 2 builder
			if (k == 0) p = verts[Cells[i].Corner[0]].Position;
			else if (k == 1) p = verts[Cells[i].Corner[1]].Position;
			else if (k == 2) p = verts[Cells[i].Corner[2]].Position;
			else if (k == 3) p = verts[Cells[i].Corner[3]].Position;
			points[k] = p + D3DXVECTOR3(0.0f, 0.0f, 0.0f);
			points[k + 4] = p + D3DXVECTOR3(0.0f, 0.0f, 1.0f);
		}
		Unknown_468BE0(Cells[i].Box, points);
	}
	VertexBuffer->Unlock();
}

void DisplacementMapLandClass::Unknown_468BE0(AABoxClass &box, const D3DXVECTOR3 *points)	// NAME 1 neutral [box 2, points 2]: unknown
{
	float minx = points[0].x;	// NAME 2 builder
	float maxx = points[0].x;	// NAME 2 builder
	float miny = points[0].y;	// NAME 2 builder
	float maxy = points[0].y;	// NAME 2 builder
	float minz = points[0].z;	// NAME 2 builder
	float maxz = points[0].z;	// NAME 2 builder
	for (int i = 1; i < 8; i++) {
		if (minx > points[i].x) minx = points[i].x;
		if (maxx < points[i].x) maxx = points[i].x;
		if (miny > points[i].y) miny = points[i].y;
		if (maxy < points[i].y) maxy = points[i].y;
		if (minz > points[i].z) minz = points[i].z;
		if (maxz < points[i].z) maxz = points[i].z;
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
**	side planes 0x468760 (one test per axis, the far corner a D3DXVECTOR4, the sums as the client adds them) and
**	Build_Cells 0x468920 (D3DXVECTOR3 points[8] built with p + D3DXVECTOR3(0,0,0) and p + D3DXVECTOR3(0,0,1)),
**	and 0x468240 (all functions in landdmap.cpp are now byte-exact).
**	Compiled with /YX as the render stretch (libdefs.APP_YX_STRETCHES) and <d3dx8.h> first: the client emits D3DXVECTOR4's
**	constructor 0x468730 behind its first user 0x468240 and Vector4's 0x468E70 (Render's Matrix3D rows) behind the last
**	plain function; only a precompiled header holding d3dx8.h ahead of dx8wrapper.h's vector4.h gives both (plain: 0x468E70
**	behind Render; /YX with landdmap.h first: 0x468E70 behind 0x468240 and 0x468730 last).
**	IMB (run 2026-12-09): the shader text is a DWORD array in shdpp.exe's form, with its 0x00000000 terminator: the client's
**	.data section of this object is 332 bytes (the next contribution, the string "TessellationRate", is at 0xB717E0 = 0xB71650 +
**	400, and the update's first guest in the pad, ui_registration.cpp's __FILE__ string 0xB7179C, starts at + 332), and every
**	shader text of the client (wwshade's ten, 0xBCB8FC ..) ends the same way. A char array gave 327 bytes and put every later
**	.data contribution 8 bytes low; a zero scalar behind it goes to .bss.
*/
