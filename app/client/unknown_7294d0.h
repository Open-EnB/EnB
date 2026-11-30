// Earth & Beyond client (reconstruction): app\client\unknown_7294d0.h, the base-asset lego functions of
// unknown_7294d0.cpp (client 0x7294D0-0x7299C8; the .cpp's name is PROVISIONAL, D137) and the struct 0x729770
// returns. One declaration of each (audit 2026-11-29, item #2: client_lego_root.cpp and co.cpp declared their own).
#ifndef UNKNOWN_7294D0_H  // NAME 1 [unknown_7294d0.h]: named after unknown_7294d0.cpp, whose name is provisional
#define UNKNOWN_7294D0_H

#include "..\..\wwlib\ref_ptr.h"
#include "rendobj.h"

class ClientClass;
class LegoClass;
class LegoIdentifierClass;

// A base asset's model as 0x729770 returns it (8 bytes; constructors 0x729990 / 0x7299B0, destructor 0x729740)
struct LegoModelInfoStruct					// NAME 3 agree qwen+sonnet; was Unknown729990Struct: neutral (D10)
{
	LegoModelInfoStruct(void) : AssetId(-1), Model(NULL) {}
	LegoModelInfoStruct(int asset_id, const RefCountPtr<RenderObjClass> &model) : AssetId(asset_id), Model(model) {}	// NAME 1 [asset_id 2 builder, model 2 builder]: its members

	int AssetId;							// +0x00  // NAME 3 agree qwen+sonnet: what 0x7294D0 passes to Create as the asset id
	RefCountPtr<RenderObjClass> Model;		// +0x04  // NAME 3 agree qwen+sonnet: what it holds
};

RefCountPtr<LegoClass> Unknown_7294D0(const LegoIdentifierClass &id, int kind, int value, ClientClass *client, float scale);	// 0x7294D0 (cdecl): a lego for a base asset; kind 3 is kind 2's  // NAME 1 [Unknown_7294D0, id, kind, value, client, scale]: what 0x6FEF70 passes
LegoModelInfoStruct Unknown_729770(ClientClass *client, int base_asset, float scale);	// 0x729770 (cdecl): the base asset's model, or a static {-1, NULL}  // NAME 1 [Unknown_729770, client, base_asset, scale]: what 0x7294D0 passes

#endif // UNKNOWN_7294D0_H
