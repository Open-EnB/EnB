// Earth & Beyond client (reconstruction): app\common\item_template.cpp, PROVISIONAL file name (D137; notes at the end)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "..\client\client.h"
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0x8312F0, CRT entry 754)
#include "ini.h"
#include "strtok_r.h"
#include "rendobj.h"
#include "bmp2d.h"
#include "matinfo.h"
#include "assetmgr.h"
#include "texture.h"
#include "matrix3d.h"
#include "vector4.h"
#include "..\packets\pkitemba.h"
#include "item_template.h"
// 0x831340
CItemTemplateClass::CItemTemplateClass(int a, int b, int c, const RefCountPtr<ItemInfoClass> &d, int e, int f, int g, int h, int i, int j, int k, int l,  // NAME 2 builder [a 2, b 2, c 2, d 2, e 2, f 2, g 2, h 2, i 1, j 2, k 2, l 2]
	const std::string &name, const std::string &m, const std::string &n) :
	ItemTemplateID(a),
	Category(b),
	Subcategory(c),
	ItemType(g),
	Icon(0),
	Name(name),
	Description(m),
	Manufacturer(n),
	GameBasset(e),
	TechLevel(h),
	Cost(i),
	MaxStack(j),
	EffectUsage(k),
	Flags(l),
	Info(d)
{
	if (!Info) {
		Info = Create_NEW(new ItemInfoClass);
	}
	if (f != -1) {
		static INIClass asset_ini("basset.ini");	// NAME 2 builder; was ini: an order fit (bssorder: the client's guard 0xBF3270, _PermStringInit 0xBF3271, then this 0xBF3278; 5 of 19 names fit, a weak tiebreak)
		char section[256];
		sprintf(section, "BASE-%d", f);
		char *file = asset_ini.Get_Alloc_String(section, "Icon", 0);	// NAME 2 builder
		if (file) {
			int width = asset_ini.Get_Int(section, "Width", -1);	// NAME 3 agree qwen+sonnet: the INI key
			int height = asset_ini.Get_Int(section, "Height", -1);	// NAME 3 agree qwen+sonnet: the INI key
			Icon = new Bitmap2DObjClass(file, 0, 0, false, false, false, width, height, false);
			free(file);
		}
	}
}

// 0x8316D0
CItemTemplateClass::~CItemTemplateClass()  // NAME 2 builder
{
	if (Icon) {
		Icon->Remove();
		Icon->Release_Ref();
		Icon = 0;
	}
	Info = NULL;
}

// 0x831840
TextureClass *CItemTemplateClass::Get_Icon_Texture()
{
	if (!Icon) {
		return(0);
	}
	MaterialInfoClass *material_info = Icon->Get_Material_Info();	// NAME 3 agree qwen+sonnet; was material: what it holds
	TextureClass *texture = material_info->Get_Texture(0);	// NAME 3 agree qwen+sonnet: what it holds
	if (!texture) {
		texture = WW3DAssetManager::Get_Instance()->Get_Texture("BLANK.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	}
	material_info->Release_Ref();
	return(texture);
}

// 0x8318B0: ClientClass's item template list's Find, inlined
CItemTemplateClass *Find_Item_Template(int item_template_id, ClientClass *client)	// NAME 3 agree qwen+sonnet [item_template_id 2 builder]; was Unknown_8318B0: neutral (D10) / ui_manu.cpp's FAIL_IF
{
	HashNodeClass<CItemTemplateClass *> *node = client->ItemTemplateList.Find(item_template_id);  // NAME 2 builder [node 2]
	if (node) {
		return(node->Get_Record());
	}
	return(0);
}

/*
** Notes (reconstruction)
**
** The object after circbuff.cpp (0x830B60-0x830FA0 area), client 0x831340-0x831A6F: ClientClass's item templates
** (client.h's CItemTemplateClass, the entries ITEM_BASE 37 adds to ClientClass +0xC94 and the 'Null Item' client.cpp
** adds), their lookup 0x8318B0 (0x831950, cbasset.ini's Mount transform, is unknown_831950.cpp's). No __FILE__ or RTTI in the window: the
** file name is PROVISIONAL (D137). 0x831920 (after Find_Item_Template) is <string>'s guarded ctype<unsigned short>::id
** destructor registration, the object's last code. 0x8316B0 is the compiler's atexit destructor of the constructor's static
** INIClass (0xBF3278, guard 0xBF3270).
*/
