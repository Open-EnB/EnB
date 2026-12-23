// Earth & Beyond client (reconstruction): app\client\slot_data_render.cpp, what draws a slot's item
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\slot_data_render.cpp' at 0xB91684). Notes at the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "..\shared\g_assert.h"
#include "slot_data.h"	// SlotDataClass (0x6A7420): its RefCountClass sits at +0x18 (0x6A7C00: `inc [edi+0x1C]`, `lea ecx,[eax+0x18]`)
#include "slot_data_render.h"
#include "skill_render.h"
#include "assetmgr.h"
#include "rendobj.h"
#include "texture.h"
#include "vector3.h"
#include "..\shared\auth_product.h"
class SceneClass;



// 0x6A90A0's callers (0x62DF90, 0x62EF80, 0x631000, 0x631270) pass their SlotDataInterface: slots +0x90 (the inventory
// window, InventoryInterface: +0xBC its Kind) and +0x94 (the skills tab), +0x98 its SlotData
#include "ui_inv.h"
#include "inv_trade_render.h"


#include "inv_manu_render.h"




#include "..\shared\ro_funcs.h"	// ro_funcs.cpp's




// 0x6A7B60
SlotDataRenderClass::SlotDataRenderClass() :
	SlotData(0),
	Mesh(0),
	Container(0),
	BoneIndex(0),
	Unknown20(-1),
	Unknown24(0)
{
	AddedToScene = false;
	IsSubIcon = false;
}

// 0x6A7C00
bool SlotDataRenderClass::Init(SlotDataClass *sd, RenderObjClass *robj)
{
	REF_PTR_SET(SlotData, sd);




































	FAIL_IF(!SlotData) return(false);

	RenderObjClass *loaded = NULL;
	if (!robj) {
		loaded = WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown_48());
		if (loaded) {
			robj = loaded->Get_Sub_Object(0);
			if (robj) Unknown_496AE0(robj, 0);
		}
	} else {
		robj->Add_Ref();
	}
	REF_PTR_SET(Mesh, robj);








	FAIL_IF(!Mesh) {
		if (loaded) loaded->Release_Ref();
		return(false);
	}

	Unknown24 = Unknown_4960C0(Mesh, 0);
	if (Unknown24) {
		Unknown24->Add_Ref();
	} else {
		Unknown24 = WW3DAssetManager::Get_Instance()->Get_Texture("BLANK4.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	}

	Container = Mesh->Get_Container();
	if (Container) {

		G_ASSERT(!loaded || (Container == loaded));
		Container->Add_Ref();
		BoneIndex = Container->Get_Sub_Object_Bone_Index(Mesh);
	} else {


		G_ASSERT(false);
		BoneIndex = 0;
	}

	Unknown10 = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("inv_blank01"));
	if (Unknown10) Unknown_496AE0(Unknown10.Peek(), 0);
	Mask = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("inv_blank01"));
	if (Mask) {
		Unknown_496AE0(Mask.Peek(), 0);
		RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("icon_mask.tga", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));	// NAME 3 agree qwen+sonnet
		if (texture) Unknown_495FD0(Mask.Peek(), texture.Peek(), 0);
	}

	if (Mesh) Mesh->Set_Sort_Level(Mesh->Get_Sort_Level() - 1);
	if (Unknown10) Unknown10->Set_Sort_Level(Mesh->Get_Sort_Level() + 1);
	if (Mask) Mask->Set_Sort_Level(Mesh->Get_Sort_Level() - 2);

	if (loaded) loaded->Release_Ref();
	robj->Release_Ref();
	return(Container != NULL);
}

// 0x6A80D0
SlotDataRenderClass::~SlotDataRenderClass()
{








	FAIL_IF(AddedToScene) {
		Remove_From_Scene();
	}
	Unknown_495FD0(Mesh, Unknown24, 0);
	Delete_Texture(0);
	if (Unknown10) Container->Remove_Sub_Object(Unknown10.Peek());
	Unknown10 = NULL;
	Mask = NULL;
	REF_PTR_RELEASE(Unknown24);
	REF_PTR_RELEASE(Mesh);
	REF_PTR_RELEASE(Container);
	REF_PTR_RELEASE(SlotData);
	BoneIndex = 0;
}

// 0x6A82F0
void SlotDataRenderClass::Unknown_0C(std::string &string)
{
	string.erase();
	char buffer[12];
	sprintf(buffer, "%d", Unknown20);
	Unknown_6A93E0(buffer, string);
}

// 0x6A8430
const char *SlotDataRenderClass::Unknown_10(const char *state)
{





	FAIL_IF(!state) return(0);
	std::string string;
	state = Unknown_6A9660(state, string);
	Set_Slot(atoi(string.c_str()));
	return(state);
}
// 0x6A8610
const char *SlotDataRenderClass::Get_Tooltip_String(std::string *string)
{
	string->erase();
	return(0);
}
// 0x6A8730
void SlotDataRenderClass::Set_Slot(int slot)
{
	Unknown20 = slot;
	Update_Render(true);
}

// 0x6A8760
void SlotDataRenderClass::Unknown_44(SlotDataRenderClass *render)
{

	FAIL_IF(!render) return;
	Set_Slot(render->Unknown20);
}

// 0x6A87A0
void SlotDataRenderClass::Update_Render(bool force)
{
	if (!force) return;

	int slot = Get_Slot();	// NAME 3 agree qwen+sonnet
	RefCountPtr<TextureClass> texture;	// NAME 3 agree qwen+sonnet
	if (slot == -1) {
		const char *name = Unknown_4C();
		if (name && *name) texture = Create_NEW(WW3DAssetManager::Get_Instance()->Get_Texture(name, MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
	} else {
		texture = Create_NEW(Unknown_34());
		Vector3 color;	// NAME 3 agree qwen+sonnet
		if (Unknown_38(color)) Unknown_496110(Mesh, color.X, color.Y, color.Z);
	}
	if (texture) {
		Unknown_495FD0(Mesh, texture.Peek(), 0);
	} else {
		Unknown_495FD0(Mesh, Unknown24, 0);
		if (Unknown10) Container->Remove_Sub_Object(Unknown10.Peek());
	}
}

// 0x6A8980
const char *SlotDataRenderClass::Unknown_4C()
{
	return("item_dark.TGA");
}

// 0x6A89A0
int SlotDataRenderClass::Set_Sort_Level(int level)
{
	Unknown_496730(Mesh, level - 1, false);
	return(level);
}

// 0x6A89D0
void SlotDataRenderClass::Set_Texture(TextureClass *texture)
{
	if (texture) {
		Unknown_495FD0(Mesh, texture, 0);
	} else {
		Unknown_495FD0(Mesh, Unknown24, 0);
		if (Unknown10) Container->Remove_Sub_Object(Unknown10.Peek());
	}
}

// 0x6A8A40
void SlotDataRenderClass::Delete_Texture(TextureClass *texture)  // NAME 5 thunk confirmed [texture 2]
{
	const bool has_icon = Unknown10.Peek() != NULL; if (!has_icon) return;	// NAME 2 builder: 0x6A8A43 tests +0x10
	RenderObjClass *container = Container; RenderObjClass *icon = Unknown10.Peek();	// NAME 2 builder [container, icon]: 0x6A8A4A and 0x6A8A4D
	container->Remove_Sub_Object(icon);
	const bool has_texture = texture != NULL; if (!has_texture) return;	// NAME 2 builder: 0x6A8A53 tests the argument
	const bool has_mesh = Mesh != NULL; if (!has_mesh) return;	// NAME 2 builder: 0x6A8A5B tests +0x0C
	icon = Unknown10.Peek(); Unknown_495FD0(icon, texture, 0);
	container = Container; int bone = BoneIndex;	// NAME 2 builder: 0x6A8A6E reloads the bone at +0x1C
	icon = Unknown10.Peek(); container->Add_Sub_Object_To_Bone(icon, bone);
}

// 0x6A8AB0
void SlotDataRenderClass::Set_Mask(bool on)
{
	if (Mask) {
		if (on) {



			FAIL_IF(Mask->Get_Container() != 0) return;
			Container->Add_Sub_Object_To_Bone(Mask.Peek(), BoneIndex);
		} else {
			Container->Remove_Sub_Object(Mask.Peek());
		}
	}
}

// 0x6A8B30
int SlotDataRenderClass::Unknown_6A8B30()
{
	if (Mesh) return(Mesh->Get_Sort_Level());
	return(8);
}
// 0x6A8B60
void SlotDataRenderClass::Add_To_Scene(SceneClass *scene)
{
	FAIL_IF(!scene) return;

	RenderObjClass *robj = Container;
	FAIL_IF(!robj) return;

	G_ASSERT(!AddedToScene);
	G_ASSERT(!robj->Peek_Scene());
	robj->Add(scene);
	AddedToScene = true;
	Update_Render(true);
}
// 0x6A8C40
void SlotDataRenderClass::Remove_From_Scene()
{
	if (AddedToScene) {
		RenderObjClass *robj = Container;

		FAIL_IF(!robj) return;

		G_ASSERT(robj->Peek_Scene());
		robj->Remove();
		AddedToScene = false;
	}
}

// 0x6A8CC0
void SlotDataRenderClass::Set_Position(const Vector3 &position)
{
	RenderObjClass *robj = Container;	// NAME 5 assert: FAIL_IF(!robj)
	FAIL_IF(!robj) return;
	robj->Set_Position(position);
}

// 0x6A8D00
void SlotDataRenderClass::Unknown_6A8D00(SlotDataRenderClass *icon)
{
	FAIL_IF(!icon) return;

	G_ASSERT(!icon->IsSubIcon);

	RenderObjClass *mine = Container;
	FAIL_IF(!mine) return;

	RenderObjClass *his = icon->Container;
	FAIL_IF(!his) return;

	mine->Add_Sub_Object_To_Bone(his, BoneIndex);
	icon->Set_Sort_Level(Mesh->Get_Sort_Level() - 1);
	icon->IsSubIcon = true;
}

// 0x6A8DF0
void SlotDataRenderClass::Unknown_6A8DF0(SlotDataRenderClass *icon)
{
	FAIL_IF(!icon) return;

	FAIL_IF(!icon->IsSubIcon) return;

	RenderObjClass *mine = Container;
	FAIL_IF(!mine) return;

	RenderObjClass *his = icon->Container;
	FAIL_IF(!his) return;

	mine->Remove_Sub_Object(his);
	icon->IsSubIcon = false;
}

// 0x6A8EC0
void SlotDataRenderClass::Unknown_6A8EC0()
{
	if (Unknown10) {
		Unknown10->Remove();
		Unknown10 = NULL;
	}
}

// 0x6A8F00
void SlotDataRenderClass::Add_Sub_Object(RenderObjClass *robj)
{














	FAIL_IF(!robj) return;

	RenderObjClass *container = Container;
	FAIL_IF(!container) return;

	if (!robj->Get_Container()) {
		container->Add_Sub_Object_To_Bone(robj, BoneIndex);
		robj->Set_Sort_Level(Mesh->Get_Sort_Level() - 1);
	} else {
		G_ASSERT(robj->Get_Container() == container);
	}
}

// 0x6A8FE0
void SlotDataRenderClass::Remove_Sub_Object(RenderObjClass *robj)
{











	FAIL_IF(!robj) return;

	RenderObjClass *his = robj->Get_Container();
	if (his) {
		RenderObjClass *mine = Container;


		FAIL_IF(!mine) return;

		FAIL_IF(his != mine) return;

		mine->Remove_Sub_Object(robj);
	}
}

// 0x6A90A0
SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj)	// NAME 1 neutral [kind 2, iface 2, robj 1]: the slot windows' render factory (kind 0 / 1 / 2: the caller's view)
{

	FAIL_IF(!iface) return(0);

	InventoryInterface *item = (InventoryInterface *)iface->Unknown_90();	// NAME 2 builder: the inventory window (slot +0x90)
	InterfaceMemberClass *skill = iface->Unknown_94();	// NAME 2 builder: the skills tab (slot +0x94)
	SlotDataRenderClass *render = NULL;

	switch (kind) {
		case 1:
			if (item) {
				switch (item->Kind) {
					case 0:
					case 10:
						render = new InvItemRenderClass;
						break;
					case 1:
					case 11:
						render = new InvEquipRenderClass;
						break;
				}
			} else if (skill) {
				render = new SkillRenderClass;
			}
			break;

		case 0:
		case 2:
			if (item) {
				switch (item->Kind) {
					case 12:
					case 13:
						render = new InventoryManuRenderClass;
						break;
					case 7:
						if (kind == 0) {
							render = new InvTradeRenderClass;
						} else {
							render = new InventoryRenderClass(true);
						}
						break;
					default:
						render = new InventoryRenderClass(true);
						break;
				}
			} else if (skill) {
				render = new SkillRenderClass;
			}
			break;
	}












	FAIL_IF(!render) return(0);

	if (!render->Init(iface->Get_Slot_Data(), robj)) {
		render->Release_Ref();
		render = NULL;
	}
	return(render);
}
// 0x6A93E0
void Unknown_6A93E0(const char *value, std::string &string)
{
	if (value && *value) {
		string += std::string("<") + value + "/>";
	} else {
		string += "</>";
	}
}

// 0x6A9660
const char *Unknown_6A9660(const char *serial_string, std::string &string)
{
	string.erase();
	FAIL_IF(!serial_string) return(0);
	FAIL_IF(*serial_string != '<') return(0);

	serial_string++;
	const char *end = strstr(serial_string, "/>");
	string = serial_string;
	if (!end) return(0);
	string.resize(end - serial_string);
	return(end + 2);
}
/*
**	Reconstruction notes.
**
**	Object 0x6A7B60-0x6A9B50: <string>'s initialisers 0x6A7B20 and 0x6A9B30 bound it; asserts on lines 89-531 push the
**	__FILE__ 0xB91684. 0x6A7BB0 (+0x34), 0x6A7BD0 (the deleting destructor) follow the constructor, which references the
**	table; 0x6A9920 is std::string::resize, called from the inlined 0x6A9660 in 0x6A8430.
**	0x6A8185 calls Delete_Texture(0) out of line before removing the icon again at 0x6A8197. In Delete_Texture
**	the three guards share the return at 0x6A8A84. The virtual removal and 0x495FD0 can each change the icon,
**	so its +0x10 pointer is read again at 0x6A8A65 and 0x6A8A7A. 0x6A8A71 also reloads the container.
**	0x6A7C00 reloads robj into edi, then loaded into ebx at 0x6A7CD3. VC6 can reverse those loads when
**	the included declarations change. Like skill_render.cpp, include the slot headers before assetmgr.h.
**	The mask texture uses Create_Get (0x6A7EE0 calls 0x40DF3A, the thunk to 0x47D010).
**	0x6A7420-0x6A7B20 before it is a separate object.
*/
