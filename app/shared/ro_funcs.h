// Earth & Beyond client (reconstruction): app\shared\ro_funcs.h, the render-object helpers of ro_funcs.cpp
// (__FILE__ 0xB724F0). The client holds no string of this header: its name follows the .cpp's (NAME 2). One
// declaration of each helper that other files call (audit 2026-11-29, item #2: they were declared in each caller).
#ifndef RO_FUNCS_H  // NAME 2 builder [ro_funcs.h]: named after ro_funcs.cpp, the file that defines these
#define RO_FUNCS_H

#include "..\..\wwlib\ref_ptr.h"

class RenderObjClass;
class TextureClass;
class LayerClass;
class SphereClass;
class Vector3;

bool Unknown_495FD0(RenderObjClass *robj, TextureClass *tex, int stage);	// 0x495FD0 (cdecl): the texture onto the mesh's stage index  // NAME 3 agree qwen+sonnet [robj, Unknown_495FD0 1 neutral, tex 1 neutral, stage 1 neutral]: neutral (D10)
TextureClass *Unknown_4960C0(RenderObjClass *robj, int index);	// 0x4960C0: the mesh's texture out of the material's table at index  // NAME 3 agree qwen+sonnet [robj, Unknown_4960C0 1 neutral, index 1 neutral]: neutral (D10)
bool Unknown_496110(RenderObjClass *robj, float r, float g, float b);	// 0x496110 (cdecl): a model's highlight (1, 0.6, 0; 1, 1, 1 to reset), through the sub-objects; floats, not Vector3: every caller and the recursion push each channel (0x4961BF; a Vector3 by value copies with sub esp, a reference pushes one pointer: both lose 0x496110 and RenderObjGadgetClass's five)  // NAME 3 agree qwen+sonnet [robj, Unknown_496110 1 neutral, r 2 builder, g 2 builder, b 2 builder]: neutral (D10); Set_Emissive / Set_Model_Emissive miss the thunk order
bool Unknown_496240(RenderObjClass *robj, float opacity);	// 0x496240 (over the sub-objects)  // NAME 3 agree qwen+sonnet [opacity, Unknown_496240 1 neutral, robj 1 neutral]: neutral (D10)
bool Unknown_496490(RenderObjClass *robj, bool half);	// 0x496490 (cdecl: 0x55E070 highlights the avatar under the pointer)  // NAME 1 [Unknown_496490, robj, half]: neutral (D10)
bool Unknown_496620(RenderObjClass *robj);	// 0x496620  // NAME 3 agree qwen+sonnet [robj, Unknown_496620 1 neutral]: neutral (D10)
void Unknown_496730(RenderObjClass *robj, int sort_level, bool dec_if_match);	// 0x496730 (cdecl)  // NAME 3 agree qwen+sonnet [robj, Unknown_496730 1 neutral, sort_level 1 neutral, dec_if_match 1 neutral]: neutral (D10)
bool Adjust_Sort_Level(RenderObjClass *robj, int delta, RenderObjClass *base_robj);	// 0x4967F0  // NAME 3 agree qwen+sonnet [robj 3 agree, delta 1 neutral, base_robj 1 neutral]; was Unknown_4967F0: neutral
bool Unknown_496960(RenderObjClass *robj, float x, float y, const LayerClass &layer);	// 0x496960 (FAIL_IFs on the layer's scene and camera: a pick)  // NAME 1 [Unknown_496960, robj, x, y, layer]: neutral (D10)
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (cdecl: effect.ini's ResetMappers)  // NAME 3 agree qwen+sonnet [robj, Unknown_496AE0 1 neutral, make_geometry_unique 1 neutral]: neutral (D10)
void Unknown_496C00(RenderObjClass *robj, float u, float v, Vector3 *color);	// 0x496C00 (cdecl): the model's texture colour at (u, v)  // NAME 3 agree qwen+sonnet [robj, color, Unknown_496C00 1 neutral, u 1 neutral, v 1 neutral]: neutral (D10)
void Unknown_496DB0(RenderObjClass *robj);	// 0x496DB0 (0x577B80 calls it on each shown sub-object)  // NAME 1 [Unknown_496DB0, robj]: neutral (D10)
int Unknown_496E90(SphereClass *sphere, RenderObjClass *robj);	// 0x496E90 (the bounding sphere grown by each particle emitter's)  // NAME 1 [Unknown_496E90, sphere, robj]: neutral (D10)
void Unknown_497240(RenderObjClass *robj, bool on);	// 0x497240 (cdecl: MeshGeometryClass::ALLOW_NPATCHES on every mesh's model, through the sub-objects)  // NAME 1 [Unknown_497240, robj, on]: neutral (D10)
RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300 (cdecl: a RefCountPtr over a peek, Add_Ref)  // NAME 3 agree qwen+sonnet [robj, Unknown_497300 1 neutral]: neutral

#endif // RO_FUNCS_H
