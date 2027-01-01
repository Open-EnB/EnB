// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_robj.h (name assumed from gd_robj.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\gd_robj.cpp'; the client holds no string of this header)
**
**	gd_robj.cpp's gadget over a model: GadgetClass with the model (+0x30, G_ASSERT 'RObj'), a font style
**	shown with it (+0x34), its own layer (+0x38) and four flags (+0x5C). Table 0xAFAAA0 (41 slots),
**	constructors 0x66BDF0 (with a layer) / 0x66BEC0, destructor 0x66BF60, 0x60 bytes. gd_resize.cpp's
**	gadget derives from it ('!Peek_Render_Obj()' l.64); GadgetClass's slot +0x08 (As_RObjGadget)
**	answers with it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_ROBJ_H  // NAME 2 d24 [gd_robj.h]: header name assumed from the client's gd_robj.cpp
#define GD_ROBJ_H

#include "always.h"
#include "layer.h"
#include "matrix3d.h"
#include "gadget.h"

class RenderObjClass;
class FontSys;

class RenderObjGadgetClass : public GadgetClass  // NAME 5 thunk confirmed: class-from-file (D24) for app\Client\gd_robj.cpp
{
public:
	RenderObjGadgetClass(RenderObjClass *robj, LayerClass &layer, unsigned int mask);	// 0x66BDF0  // NAME 5 thunk probable [robj 1, layer 1, mask 1]: non-const LayerClass & on order
	RenderObjGadgetClass(RenderObjClass *robj, unsigned int mask);			// 0x66BEC0 (an empty layer)  // NAME 1 [robj, mask]: what it does with them
	protected: virtual ~RenderObjGadgetClass(); public:											// +0x00 0x66BF60 (deleting 0x66BE90)  // NAME 5 thunk confirmed
	virtual RenderObjGadgetClass *As_RObjGadget() { return(this); }	// +0x08 0x51AD20 (itself)
	virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator);	// +0x24 0x66C530 (the model and its position, while bit 3)  // NAME 2 builder [position 2, frame 2, indicator 2]: GadgetClass's; was Unknown_24
	virtual void Set_Layer(LayerClass *layer);							// +0x28 0x66C5B0 (the layer replaced, the model moved with it)  // NAME 2 builder [layer 2]: GadgetClass's; was Unknown_28
	virtual bool Is_Over(float x, float y);							// +0x30 0x66C4C0 (the pointer on the model: ro_funcs.cpp's pick)  // NAME 5 thunk confirmed [x 1, y 1]
	virtual void Add_To_Manager(GadgetListManager *manager, InterfaceMemberClass *iface);	// +0x54 0x66C660 (slot +0x74, then the base's)  // NAME 2 builder [manager 2, iface 2]: GadgetClass's; was Unknown_54
	virtual void Remove(GadgetListManager *manager);			// +0x58 0x66C690 (slot +0x78, then the base's)  // NAME 5 thunk confirmed [manager 2]; was Unknown_58
	virtual void Get_Bounding_Box(AABoxClass &box) const;							// +0x64 0x66C7D0 (G_ASSERT 'RObj' l.250: the model's bounding box)  // NAME 5 thunk probable [box 2]
	virtual void Add_Layer();											// +0x74 0x66C5F0 (the model into the layer's scene)  // NAME 5 thunk probable; was Unknown_74: 4 of 4 hierarchy slots land, chance 5.4e-5 (FS 2026-12-04)
	virtual void Remove_Layer();											// +0x78 0x66C630 (the flash stopped, the model out of its scene)  // NAME 5 thunk probable; was Unknown_78: 3 of 3 hierarchy slots land, ~4e-9 as Add_Layer's pair (FS 2026-12-04)
	virtual void Unknown_7C(int arg) {}									// +0x7C 0x51AD40 (ui_scut.cpp's 0x611BD0 passes the shortcut bar the gadget goes onto)  // NAME 1 [arg]: neutral
	virtual void Unknown_80(int arg) {}									// +0x80 0x51AD60 (0x611BD0: the bar it comes off)  // NAME 1 [arg]: neutral
	virtual void Unknown_84(GadgetClass *scut_gadg) {}						// +0x84 0x51AD80 (the shortcut bar's proxy button showing the gadget passes itself, every frame: 0x66CB50)  // NAME 1 neutral [scut_gadg 5 assert]: 0x671150's FAIL_IF '!scut_gadg' (was int arg)
	virtual bool Is_On_Shortcut_Bar() { return(false); }						// +0x88 0x51ADA0	// NAME 5 thunk confirmed; was Unknown_88
	virtual void Unknown_8C(bool hidden);									// +0x8C 0x66C3F0 (the model and the style hidden)  // NAME 3 agree qwen+sonnet [hidden]; was on: neutral
	virtual void Set_Texture(class TextureClass *texture);									// +0x90 0x66C470 (ro_funcs.cpp's 0x495FD0 on the model, index 0)  // NAME 5 thunk [texture 3 agree]: ro_funcs.cpp's parameter (ui_chat_panel.cpp passes a texture) / thunk order confirmed, binary.md 5.11
	virtual void Change_Render_Obj(RenderObjClass *robj);					// +0x94 0x66C000 (the flags carried over to the new model)  // NAME 5 thunk confirmed [robj 2]; was Set_Render_Obj: NS2 2026-12-04: +0x94 family RenderObjGadgetClass / GaugeGadget / TextEditorGadget, 3 of 3 members land, chance 3.9e-10
	virtual void Set_Font_Style(FontSys *style);						// +0x98 0x66C1E0 (+0x34, referenced)  // NAME 3 agree qwen+sonnet [style 1 neutral]; was Unknown_98: its type
	virtual Vector3 Unknown_9C();										// +0x9C 0x66C860 (0.35 grey: the highlight's colour)
	virtual Vector3 Unknown_A0();										// +0xA0 0x66C890 (white: the colour without it)

	RenderObjClass *Peek_Render_Obj() { return(RObj); }					// (inline: gd_resize.cpp's FAIL_IF '!Peek_Render_Obj()')  // NAME 2 builder: the FAIL_IF's
	FontSys *Peek_Font_Style() { return(FontStyle); }					// (inline: ui_avatar_dialog.cpp's 0x552980 reads +0x34 through it)  // NAME 2 builder: Set_Font_Style's pair
	void Set_Emissive(float r, float g, float b);						// 0x66C220 (ro_funcs.cpp's 0x496110 on the model, unless bit 10; floats, not Vector3: the thunk name is ?Set_Emissive@RenderObjGadgetClass@@QAEXMMM@Z and the caller 0x6762B0 pushes each channel)  // NAME 5 thunk probable [r 2 builder, g 2 builder, b 2 builder]; was Unknown_66C220: ?Set_Emissive@RenderObjGadgetClass@@QAEXMMM@Z, chance 0.00037; with its Vector3 overload 0x66C260, VertexMaterialClass::Set_Emissive's pair
	void Set_Emissive(const Vector3 &color);							// 0x66C260 (the same from a vector)  // NAME 5 thunk probable [color 3 agree]; was Unknown_66C260: ?Set_Emissive@RenderObjGadgetClass@@QAEXABVVector3@@@Z, chance 0.0015
	void Set_Opacity(float opacity);									// 0x66C2A0 (ro_funcs.cpp's 0x496240 on the model; gd_buffgadg.cpp passes 0..1)	// NAME 5 thunk probable [opacity 3 agree]; was Unknown_66C2A0
	void Unknown_66C2D0();												// 0x66C2D0 (the highlight on: slot +0x9C, the style's 0x6CE910)
	void Unknown_66C360();												// 0x66C360 (the highlight off: slot +0xA0)
	TextureClass *Peek_Texture();												// 0x66C4A0 (ro_funcs.cpp's 0x4960C0 on the model, index 0)  // NAME 5 thunk probable
	const Matrix3D &Get_Transform() const;									// 0x66C6C0 (the model's transform, or a static identity)  // NAME 5 thunk probable

	RenderObjClass *RObj;												// +0x30 (G_ASSERT 'RObj' l.250)  // NAME 2 builder: the assert's
	FontSys *FontStyle;											// +0x34 (slot +0x98; hidden and highlighted with the model)  // NAME 2 builder; was Unknown34: the style Set_Font_Style (+0x98) stores
	LayerClass Layer;													// +0x38 (0x24 bytes; slot +0x28 sets it)  // NAME 1: its type
	unsigned char Highlighted : 1;										// +0x5C bit 0: highlighted (0x66C2D0 / 0x66C360)	// NAME 3 agree qwen+sonnet; was Unknown5C_00
	unsigned char InScene : 1;										// +0x5C bit 1: in the layer's scene (slots +0x74 / +0x78)	// NAME 3 agree qwen+sonnet; was Unknown5C_01
	unsigned char Hidden : 1;										// +0x5C bit 2: hidden (slot +0x8C)	// NAME 3 agree qwen+sonnet; was Unknown5C_02
	unsigned char Unknown5C_03 : 1;										// +0x5C bit 3 (the constructors set it; slot +0x24 answers only with it)
};

#endif
