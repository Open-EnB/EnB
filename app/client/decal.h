// Earth & Beyond client (reconstruction): app\client\decal.h, the decal library of decal.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\decal.cpp'; this header's name is provisional, NAME 1). sclient.cpp and scriptedmovie.cpp
// include it too (their local copies of the class went); their calls of the inlines below link to the out-of-line
// copies that ui_ship_cust.cpp, ui_shipcust.cpp and decal.cpp emit.
#ifndef DECAL_H  // NAME 1 [decal.h]: provisional header name for decal.cpp
#define DECAL_H

#include <vector>
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\shader.h"

class TextureClass;
class VertexMaterialClass;
class Vector4;

// One decal's material (0x44 bytes, constructor 0x619280, destructor 0x618C10, assignment 0x75DA20): the passes of
// a mesh, two texture stages, a shader and a vertex material each (0x80EAF0 puts them on a 'decalNN' mesh)
class Unknown619280Class		// NAME 1: neutral (D10): 0x44 bytes, constructor 0x619280
{
public:
	Unknown619280Class() : Unknown00(0) {}				// 0x619280 (inline: shiputils' 0x80EAF0 inlines it)
	~Unknown619280Class() {}							// 0x618C10 (inline: Load and 0x80EAF0 inline it)

	int Unknown00;										// +0x00 the pass count
	RefCountPtr<TextureClass> Unknown04[4][2];			// +0x04 [pass][stage]
	ShaderClass Unknown24[4];							// +0x24 [pass]
	RefCountPtr<VertexMaterialClass> Unknown34[4];		// +0x34 [pass]
};

// The decal library (0xB8 bytes): the insignia textures (decal_textures.ini), the secret ones (secret_decal_textures.ini,
// indices from 1000) and the swatch meshes (decal_swatches.ini, negative indices)
class DecalLibraryClass	// NAME 3 agree qwen+sonnet; was SClientUnknown1334Class: neutral (D10): 0xB8 bytes, destructor 0x618A50
{
public:
	~DecalLibraryClass() {}						// 0x618A50 (inline, emitted out of line by its users)
	void Load(const char *decal_texture_ini_filename, const char *decal_swatch_ini_filename, const char *secret_texture_ini_filename);	// 0x75BE00  // NAME 2: what it does
	RefCountPtr<TextureClass> Get_Texture(int index) { return TextureArray[index]; }	// 0x61DF40 (the insignia's texture; inline, emitted out of line by ui_ship_cust.cpp, the client's copy, and ui_shipcust.cpp)  // NAME 3 agree qwen+sonnet [index 3 agree]; was Unknown_61DF40: neutral
	void Get_Default_Material(Unknown619280Class *mat_desc) { *mat_desc = DefaultMaterial; }	// (inline: shiputils' 0x80EAF0 inlines it and calls operator= 0x75DA20 out of line; an empty slot's material, Get_Decal_Material's companion)  // NAME 2 builder [mat_desc 2 builder]: what it does
	void Get_Decal_Material(int i, const Vector4 &color, Unknown619280Class *mat_desc);	// 0x75CB10 (decal index's material, tinted)  // NAME 3 agree qwen+sonnet [i 2 builder, mat_desc 2 builder, color 1 neutral]; was Unknown_75CB10: the FAIL_IFs' / neutral

	std::vector<RefCountPtr<TextureClass> > TextureArray;	// +0x00 (the FAIL_IF's name)
	std::vector<RefCountPtr<TextureClass> > SecretTextureArray;	// +0x10 (the FAIL_IF's name)
	std::vector<Unknown619280Class> SwatchArray;		// +0x20 (the FAIL_IF's name)
	Unknown619280Class Unknown30;						// +0x30 the base of an insignia's material (alpha, fogged, lit)
	Unknown619280Class DefaultMaterial;						// +0x74 an empty slot's material (opaque, no colour / depth write, untextured)	// NAME 3 agree qwen+sonnet; was Unknown74
};

#endif
