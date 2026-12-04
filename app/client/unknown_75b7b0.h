// Earth & Beyond client (reconstruction): unknown_75b7b0.h, PROVISIONAL header name (D137) beside unknown_75b7b0.cpp
#ifndef UNKNOWN_75B7B0_H
#define UNKNOWN_75B7B0_H

class RenderObjClass;
class Vector3;

void Unknown_75B7B0(RenderObjClass *obj, float phase);	// 0x75B7B0 (OrbitalManagerClass 0x4F45A0)  // NAME 1 neutral [obj 1, phase 1]: neutral (D10); what 0x75BB50 does with it
void Update_Planet_Phase_From_Sun(RenderObjClass *obj, const Vector3 &sun, const Vector3 &camera);	// 0x75B8F0 (OrbitalManagerClass 0x4F45A0, enbscene.cpp 0x75F690)  // NAME 3 agree qwen+sonnet [obj 1 neutral, sun 1 neutral, camera 1 neutral]; was Unknown_75B8F0: neutral (D10); what 0x75F690 passes
void Unknown_75BB50(RenderObjClass *obj, float phase);	// 0x75BB50  // NAME 1 [obj, phase]: neutral (D10); the 'plt_dn' textures' U offset

#endif
