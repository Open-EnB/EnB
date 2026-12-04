// Earth & Beyond client (reconstruction): app\client\unknown_58b680.h, the hull mount points window: ui_mount.cpp's
// window over a model of its own, the player's ship rendered into its 'ship' part. No string names the file:
// unknown_58b680.cpp and this header are interim names (D137), the object 0x58B630-0x58BF8F (its PermStringInit
// static 0x58B630 opens it after ui_dynamicwindow.cpp's thunks; its guarded <string> id 0x58BF40 and the two
// deleting-destructor thunks 0x58BF70 / 0x58BF80 close it, before the next object's PermStringInit static).
#ifndef UNKNOWN_58B680_H  // NAME 1 [unknown_58b680.h]: interim header name (D137)
#define UNKNOWN_58B680_H

#include "ui_mount.h"
#include "layer.h"

class ProxyRenderObjClass;			// ro_proxy.h's

// The hull mount points window (0x430 bytes; constructor 0x58B680 over ui_mount.cpp's 0x5C73B0, tables 0xAF1438 /
// 0xAF142C / 0xAF1420; no caller of the constructor in the client). The mount points window's buttons over Model,
// whose bones 'vp_tl' / 'vp_br' give the camera's viewport; shown, the ship's model (through Proxy) is rendered into
// a texture on Model's 'ship'; the window is rebuilt when the ship's Inventory.Hull changes.
class UIMountHullClass : public MountEquipInterface	// NAME 1: neutral, after its base and the field 'Inventory.Hull' it watches
{
public:
	UIMountHullClass(SpaceClientClass *client, const LayerClass &layer, RenderObjClass *model, int kind);	// 0x58B680 (deleting 0x58B7F0; the base gets the layer's camera and 0 last)  // NAME 1 [client, layer, model, kind]: what it does with them
	virtual ~UIMountHullClass();						// 0x58B9B0
	virtual void One_Time();							// +0x54 0x58B820 (the viewport, then the base's)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x58BB10 (the base's under a sort scope; the ship's model into Proxy)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x58BBB0 (the base's; Proxy out of its scene)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x58BA70 (Inventory.Hull changed: hidden, cleared, built again; then the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Toggle();								// +0xE0 0x58BBF0 (the base's; shown: the ship rendered onto Model's 'ship')
	void Unknown_58B850();								// 0x58B850 (the camera's viewport and view plane from Model's 'vp_tl' / 'vp_br')

	LayerClass Layer;									// +0x404 (the constructor's, copied)  // NAME 1: its type
	RenderObjClass *Model;								// +0x428 (the constructor's; not referenced)  // NAME 1: neutral
	ProxyRenderObjClass *Proxy;									// +0x42C (0xC4 bytes, ProxyRenderObjClass(false); released by the destructor)  // NAME 1: its type
};

#endif // UNKNOWN_58B680_H
