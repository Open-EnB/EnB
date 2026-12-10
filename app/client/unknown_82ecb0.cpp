// Earth & Beyond client (reconstruction): app\client\unknown_82ecb0.cpp (PROVISIONAL name, D137; 0x82ECB0-0x82F141). Notes at the end.
#include <string.h>
#include "unknown_82ecb0.h"
#include "..\..\wwmath\matrix3d.h"
#include "..\..\wwmath\vector3.h"
#include "..\..\wwlib\ini.h"
#include "..\..\ww3d2\texture.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\intersec.h"
#include "..\shared\enbassetmgr.h"

// WW3DLightAttenuationType is unknown_82ecb0.h's: the client's unknown_82ecb0 object has no _PermStringInit / <string> initialiser

// 0x82ECB0
Matrix3D Unknown_82ECB0(const Vector3 &direction, const Vector3 &position)
{
	const Vector3 up(0.0f, 0.0f, 1.0f);
	Vector3 x = direction;
	x.Normalize();
	Vector3 y = Vector3::Cross_Product(up, x);
	y.Normalize();
	Vector3 z = Vector3::Cross_Product(x, y);
	Matrix3D tm(x, y, z, position);
	return tm;
}

// 0x82EF50
void Unknown_82EF50()
{
}

// 0x82EF70
TextureClass *Unknown_82EF70(INIClass &ini, const char *section)
{
	char name[50];
	ini.Get_String(section, "File", "default.tga", name, sizeof(name));
	bool wrap = ini.Get_Bool(section, "TextureWrap", true);
	TextureClass *texture = AssetManager->Get_Texture(name);
	if (!wrap) {
		texture->Set_U_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		texture->Set_V_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
	}
	return texture;
}

// 0x82F000
TextureClass *Load_Recolored_Texture_From_INI(INIClass &ini, const char *section, const Vector3 &hsv)	// NAME 3 agree qwen+sonnet [ini 2, section 2, hsv 2]: the score of the header line
{
	char name[50];
	ini.Get_String(section, "File", "default.tga", name, sizeof(name));
	bool wrap = ini.Get_Bool(section, "TextureWrap", true);
	TextureClass *texture = AssetManager->Recolor_Texture(name, hsv, MIP_LEVELS_ALL);
	if (!wrap) {
		texture->Set_U_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
		texture->Set_V_Addr_Mode(TextureClass::TEXTURE_ADDRESS_CLAMP);
	}
	return texture;
}

// 0x82F090
RenderObjClass *Unknown_82F090(IntersectionClass *inter, float screen_x, float screen_y, const LayerClass &layer, RenderObjClass *robj, IntersectionResultClass *final_result)
{
	if (robj->Get_Num_Sub_Objects() != 0) {
		for (int i = 0; i < robj->Get_Num_Sub_Objects(); i++) {
			RenderObjClass *sub = robj->Get_Sub_Object(i);
			RenderObjClass *hit = Unknown_82F090(inter, screen_x, screen_y, layer, sub, final_result);
			sub->Release_Ref();
			if (hit != NULL) {
				return hit;
			}
		}
	}
	if (inter->Intersect_Screen_Point_RenderObject(screen_x, screen_y, layer, robj, final_result)) {
		if (robj->Get_User_Data() != NULL) {
			return robj;
		}
	}
	return NULL;
}

/*
**	Reconstruction notes (app\client\unknown_82ecb0.cpp, PROVISIONAL name, D137; 0x82ECB0-0x82F141):
**
**	Object boundaries: follows app\common\udpconn.cpp (which ends with its guarded <string> initialiser at
**	0x82EC80) and precedes unknown_82f180.cpp (0x82F180; chartemplate.cpp's initialiser follows at 0x82F210). No __FILE__, assert or RTTI names this object. 0x82EF70 (Unknown_82EF70, moved from app\client\decal.cpp
**	under D66) sits inside this range and shares the strings "File", "default.tga" and "TextureWrap"
**	(0xBA89A0..0xBA89B8) with 0x82F000.
**
**	All five functions in the range are byte-exact:
**	- 0x82ECB0 (514 bytes): builds an orthonormal right-handed Matrix3D at position with X along direction
**	  and Y horizontal (Cross(up, x)); a local const Vector3 up(0,0,1) gives the client's Normalize() order.
**	- 0x82EF50 (1 byte): empty ret stub (D99).
**	- 0x82EF70 (103 bytes): loads an INI texture ("File", default "default.tga"; clamped unless "TextureWrap")
**	  via ENBAssetManager.
**	- 0x82F000 (104 bytes): loads and recolours an INI texture ("File", "TextureWrap") via ENBAssetManager.
**	- 0x82F090 (178 bytes): recursively picks the first sub-object / object with non-null User_Data under
**	  IntersectionClass::Intersect_Screen_Point_RenderObject.
*/
