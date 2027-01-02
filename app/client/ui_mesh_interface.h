// Earth & Beyond client (reconstruction): app\client\ui_mesh_interface.h, the interface base over a mesh and a layer (the
// object 0x5BB250-0x5BB6D0 between ui_mesh.cpp and ui_mfd.cpp; it has no assert, so the client names neither the file
// nor the class: interim placement, D137, NAME 1). Moved out of sclient.h (L3, run 2026-11-10b); sclient.h includes it.
#ifndef UI_MESH_INTERFACE_H  // NAME 2 builder [ui_mesh_interface.h]; was unknown_5bb250.h: by convention from its class MeshInterfaceClass (thunk order) and its place in retail's object order (between ui_mesh and ui_mfd)
#define UI_MESH_INTERFACE_H

#include "intrface.h"
#include "layer.h"

class UIMeshClass;		// ui_mesh.h
class UIViewClass;		// sclient.h (uiview.cpp's view)
class SpaceClientClass;
class GadgetClass;

// The base of every window drawn as an animated mesh (0xAC bytes; the cockpit, the group window, the PDA pages, the
// starbase windows: 30 constructors call 0x5BB250 / 0x5BB320): intrface.cpp's InterfaceMemberClass, a UIMeshClass it owns and
// the layer its gadgets are made over. Tables 0xAF3390 (36 slots: InterfaceMemberClass's 34 and +0x88 / +0x8C), 0xAF3384
// (GClass's second base at +0x04, the adjustor 0x5BB6B0) and 0xAF3378 (the RefCountClass at +0x38, the adjustor 0x5BB6C0).
// The slots it does not override are InterfaceMemberClass's (intrface.h). The layout and every slot are settled from the
// twelve functions and the 30 derived tables; a derived window only includes this header.
class MeshInterfaceClass : public InterfaceMemberClass  // NAME 5 thunk confirmed; was Unknown5BB320Class: 6 of 8 slots land, chance 4.4e-09 (FS 2026-12-04)
{
public:
	MeshInterfaceClass(UIMeshClass *mesh, SpaceClientClass *client);	// 0x5BB320 (the mesh at +0x84, the client to 0x540D30)  // NAME 5 thunk confirmed [mesh 2, client 2]
	MeshInterfaceClass(UIMeshClass *mesh, UIViewClass *view, LayerClass &layer);	// 0x5BB250 (the view and the layer's scene to 0x540A90, the layer copied)  // NAME 5 thunk confirmed [mesh 2, view 2, layer 2]  // NAME 5 thunk probable (sigpass 2026-12-05): ptrcv AB>AA: non-const LayerClass &; BuffInterface (0x5608D0) with it lands on order
	virtual ~MeshInterfaceClass();						// +0x00 0x5BB3B0 (deletes the mesh; the deleting destructor 0x5BB2F0)  // NAME 5 thunk confirmed
	virtual void Activate();							// +0x58 0x5BB550 (activates: the mesh's model into the layer's scene, then InterfaceMemberClass's, under a sort scope)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5BB5E0 (deactivates: the model out of its scene, then InterfaceMemberClass's; the group window's destructor calls it first)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5BB660 (every frame: the mesh's processes, 0x5B9410; InterfaceMemberClass's is not called)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5BB470 (the layer onto the view's scene and camera, or off them, then InterfaceMemberClass's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Suspend() {}						// +0x88 0x543750 (inline: emitted in ui_analyze.cpp, the first object that makes one; only the starbase window overrides it, 0x638CB0)	// NAME 2 builder: as the starbase window's override; was Unknown_88
	virtual void Resume() {}						// +0x8C 0x543770 (inline, as +0x88; the starbase window's 0x638DA0)	// NAME 2 builder: as the starbase window's override; was Unknown_8C
	UIMeshClass *Get_Interface_Mesh() { return(InterfaceMesh); }	// (inline: the starbase view's Process 0x69C8F0 loads it before the sound update's time)  // NAME 2 builder: what it returns
	void Unknown_5BB4F0(GadgetClass *gadget);			// 0x5BB4F0 (onto the mesh's gadgets, 0x5B99C0)  // NAME 3 agree qwen+sonnet [gadget]: what 0x594040 passes
	void Unknown_5BB520(GadgetClass *gadget);			// 0x5BB520 (the mesh's 0x5B99F0; nothing calls it)  // NAME 3 agree qwen+sonnet [gadget]: UIMeshClass's

	UIMeshClass *InterfaceMesh;							// +0x84 (the destructor deletes it)  // NAME 2 builder: the FAIL_IFs' '!InterfaceMesh' (ui_faction.cpp's 0x58D400 l.118; ui_attrb_skills.cpp's 0x549AA0 l.121 names its own +0xBC)
	LayerClass Layer;									// +0x88 (0x24 bytes, to +0xAC: LayerClass::LayerClass in the constructors; the gadgets are made over it)  // NAME 2: what it is
};

#endif // UI_MESH_INTERFACE_H
