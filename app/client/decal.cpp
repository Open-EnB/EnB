// Earth & Beyond client (reconstruction): decal.cpp, the decal library (notes at the end)
#include <stdio.h>
#include <math.h>
#include "decal.h"
#include "unknown_82ecb0.h"
#include "..\shared\g_assert.h"
#include "..\shared\message.h"
#include "..\shared\enbassetmgr.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwmath\vector4.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\mesh.h"
#include "..\..\ww3d2\meshmdl.h"
#include "..\..\ww3d2\texture.h"
#include "..\..\ww3d2\vertmaterial.h"
// From the pseudocode; the client's frame 0x39C (section[256]), top-tested section loops (for (;true;)), the pass loop's bound read from swatch.Unknown00
// @0x75BE00
void SClientUnknown1334Class::Load(const char *decal_texture_ini_filename, const char *decal_swatch_ini_filename, const char *secret_texture_ini_filename)
{
	Unknown30.Unknown00 = 1;
	Unknown30.Unknown04[0][0] = NULL;
	Unknown30.Unknown04[0][1] = NULL;
	Unknown30.Unknown24[0] = ShaderClass::_PresetAlphaShader;
	Unknown30.Unknown24[0].Set_Fog_Func(ShaderClass::FOG_ENABLE);
	Unknown30.Unknown34[0] = Create_NEW(new VertexMaterialClass);
	Unknown30.Unknown34[0]->Set_Lighting(true);
	DefaultMaterial.Unknown00 = 1;
	DefaultMaterial.Unknown04[0][0] = NULL;
	DefaultMaterial.Unknown04[0][1] = NULL;
	DefaultMaterial.Unknown24[0] = ShaderClass::_PresetOpaqueShader;
	DefaultMaterial.Unknown24[0].Set_Color_Mask(ShaderClass::COLOR_WRITE_DISABLE);
	DefaultMaterial.Unknown24[0].Set_Depth_Mask(ShaderClass::DEPTH_WRITE_DISABLE);
	DefaultMaterial.Unknown24[0].Set_Texturing(ShaderClass::TEXTURING_DISABLE);
	DefaultMaterial.Unknown34[0] = Create_NEW(new VertexMaterialClass);

	FAIL_IF(!decal_texture_ini_filename) return;
	FAIL_IF(!decal_swatch_ini_filename) return;
	FAIL_IF(!secret_texture_ini_filename) return;
	INIClass texture_ini(decal_texture_ini_filename);
	INIClass swatch_ini(decal_swatch_ini_filename);
	INIClass secret_ini(secret_texture_ini_filename);
	char section[256];
	int i;

	TextureArray.clear();
	TextureArray.reserve(texture_ini.Section_Count());
	for (i = 0; true; i++) {
		sprintf(section, "Decal%04d", i);
		if (!texture_ini.Find_Section(section)) {
			break;
		}
		RefCountPtr<TextureClass> texture = Create_Get(Unknown_82EF70(texture_ini, section));
		texture->Set_U_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		texture->Set_V_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		TextureArray.push_back(texture);
	}

	SecretTextureArray.clear();
	SecretTextureArray.reserve(secret_ini.Section_Count());
	for (i = 0; true; i++) {
		sprintf(section, "Decal%04d", i);
		if (!secret_ini.Find_Section(section)) {
			break;
		}
		RefCountPtr<TextureClass> texture = Create_Get(Unknown_82EF70(secret_ini, section));
		texture->Set_U_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		texture->Set_V_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		SecretTextureArray.push_back(texture);
	}

	SwatchArray.clear();
	SwatchArray.reserve(swatch_ini.Section_Count());
	for (i = 0; true; i++) {
		sprintf(section, "Decal%02d", i);
		if (!swatch_ini.Find_Section(section)) {
			break;
		}
		Unknown619280Class swatch = Unknown30;
		char name[252];
		char filename[256];
		swatch_ini.Get_String(section, "Swatch", "", name, 0xFB);
		if (name[0] != '\0') {
			sprintf(filename, "%s.w3d", name);
			RenderObjClass *robj = AssetManager->Create_Render_Obj(name);
			if (robj == NULL) {
				AssetManager->Load_3D_Assets(filename);
				robj = AssetManager->Create_Render_Obj(name);
			}
			if (robj != NULL) {
				if (robj->Class_ID() == RenderObjClass::CLASSID_MESH) {
					MeshModelClass *model = ((MeshClass *)robj)->Peek_Model();

					swatch.Unknown00 = model->Get_Pass_Count();
					for (unsigned int pass = 0; pass < swatch.Unknown00; pass++) {
						for (int stage = 0; stage < 2; stage++) {
							swatch.Unknown04[pass][stage] = Create_Peek(model->Peek_Single_Texture(pass, stage));
						}
						swatch.Unknown24[pass] = model->Get_Single_Shader(pass);
						swatch.Unknown34[pass] = Create_Peek(model->Peek_Single_Material(pass));
					}






























				} else {
					G_ASSERT(0);
					Message_Error("Decals", "", __FILE__, __LINE__, "Swatch %s for swatch decal %d is not a mesh!", name, i);
				}
				robj->Release_Ref();


			} else {
				G_ASSERT(0);
				Message_Error("Decals", "", __FILE__, __LINE__, "Could not create swatch %s from file %s for swatch decal %d", name, filename, i);
			}

		} else {
			G_ASSERT(0);
			Message_Error("Decals", "", __FILE__, __LINE__, "No Swatch specified in decal_swatches.ini for swatch decal %d", i);
		}
		SwatchArray.push_back(swatch);
	}
}

#define SECRET_DECALS 1000	// NAME 2 builder: the FAIL_IF's 'i - SECRET_DECALS'
// The decal index's material, tinted (the tint's copy through VertexMaterialClass::Clone, as the client's slots show)
// @0x75CB10
void SClientUnknown1334Class::Get_Decal_Material(int i, const Vector4 &color, Unknown619280Class *mat_desc)
{
	if (i < SECRET_DECALS) {
		FAIL_IF(i >= (int)TextureArray.size() || i < -(int)SwatchArray.size()) return;
	} else {
		FAIL_IF(i - SECRET_DECALS > (int) SecretTextureArray.size()) return;
	}
	FAIL_IF(!mat_desc) return;
	if (i >= 0) {
		*mat_desc = Unknown30;
		if (i >= SECRET_DECALS) {
			mat_desc->Unknown04[0][0] = SecretTextureArray[i - SECRET_DECALS];
		} else {
			mat_desc->Unknown04[0][0] = TextureArray[i];
		}
		static const float epsilon = 0.00390625f;	// NAME 3 agree qwen+sonnet: neutral; a float variable, not a literal: the client compares with fld / fcompp
		Vector4 diff = Vector4(1.0f, 1.0f, 1.0f, 1.0f) - color;
		if (fabs(diff.X) > epsilon || fabs(diff.Y) > epsilon || fabs(diff.Z) > epsilon || fabs(diff.W) > epsilon) {
			VertexMaterialClass *source = mat_desc->Unknown34[0].Peek();
			mat_desc->Unknown34[0] = Create_Get(source->Clone());
			mat_desc->Unknown34[0]->Set_Ambient(color.X, color.Y, color.Z);
			mat_desc->Unknown34[0]->Set_Diffuse(color.X, color.Y, color.Z);
			mat_desc->Unknown34[0]->Set_Opacity(color.W);
		}
	} else {
		*mat_desc = SwatchArray[-(i + 1)];
		// (budget-device audit 2026-11-19: a dead TextureArray.size() here is no longer needed (the file is exact without it))
	}
}
















/*
**	Reconstruction notes (decal.cpp, 'e:\build\beta\G\app\Client\decal.cpp'): the decal library, the ship's insignias
**	(decal_textures.ini), the secret ones (secret_decal_textures.ini, indices from 1000) and the swatches
**	(decal_swatches.ini, each a mesh whose passes are copied), and the material of one decal index for shiputils.cpp's
**	0x80EAF0. The character creator's ship screen (ui_shipcust.cpp), the game (sclient.cpp) and the scripted movies
**	load it with the same three INI names. The asserts sit on the client's lines (Load: FAIL_IFs 36-38, G_ASSERTs
**	132 / 139 / 144 with __LINE__ on the next line; 0x75CB10: 157 / 159 / 161): blank lines pad Load to them.
**
**	Placement: the class's destructor 0x618A50, its 0x61DF40 and the material's constructor / destructor 0x619280 /
**	0x618C10 are decal.h's inlines: the client's Load inlines the material's destructor (two ??_M, no call to
**	0x618C10) and shiputils' 0x80EAF0 inlines both (??_L / ??_M), and their out-of-line copies sit in the client's
**	ui_ship_cust.cpp object (its window 0x619320-0x61E8xx: 0x61DF40 between its asserts' functions), which every
**	caller's copy folds to. That file is not in the tree yet: ui_shipcust.cpp (which calls all four out of line,
**	0x622180 / 0x622B90 / 0x6280E0) emits them for now (interim, D137). 0x82EF70 (Unknown_82EF70) moved to
**	app\client\unknown_82ecb0.cpp (D66).
**
**	Load: the parameters are the FAIL_IFs' names; clear() (the first one's erase out of line, 0x75D0B0, the other two's
**	copy, 0x75DAE0 / 0x75DB50, as in the client) and push_back (its insert(end(), 1, x) out of line, 0x75D280 /
**	0x75D5F0, as in the client, where insert(end(), 1, x) written out inlines the texture ones); the swatch's
**	not-a-mesh / not-created / no-name branches nest in the asserts' line order. The two base materials take
**	Create_NEW: the client calls 0x75CFA0 there, a GET-form wrapper other than 0x75CB10's Create_Get 0x47D040 (same
**	body; the name is a guess among ref_ptr.h's two GET forms). Left (0.46): the client keeps &Unknown30 in a slot
**	and has 8 more bytes of frame.
**	0x619280: 0x8441B in each shader is ShaderClass's default. 0x618C10: the members' destructors. 0x618A50: the
**	vectors' elements released. Load: an insignia's base is one pass, alpha blended and fogged, lit; an empty slot's
**	draws nothing.
**
**	0x75CB10: the client's FAIL_IF names (i, TextureArray, SwatchArray, SecretTextureArray, mat_desc); the base
**	material first (the swatch, a negative index, after: 'jl'); the secret texture before the plain one; the tint
**	test on a Vector4 difference (evaluated W, Z, Y, X) against a float variable (fld / fcompp; a literal gives
**	fcomp qword); the tint's Set_* calls through the RefCountPtr (mov ecx, [edi]), not the new material's pointer.
**	The copy is vertmaterial.h's inline Clone() (new, then operator=) inside Create_Get's argument: written out as
**	new plus operator= it put operator new's temporary in Create_Get's slot ([esp + 0x28], the client's 0x30).
*/
