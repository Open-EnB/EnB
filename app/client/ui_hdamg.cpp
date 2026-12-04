// Earth & Beyond client (reconstruction): app\client\ui_hdamg.cpp. Notes at the end of the file.

#include "ui_hdamg.h"
#include "co.h"
#include "rendobj.h"
#include "matinfo.h"
#include "vertmaterial.h"
#include "mapper.h"
#include "vector2.h"
#include "wwmath.h"
#include "ww3d.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_array.h"
#include "..\shared\message.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\delta_numbering.h"
// 0x59BF30
HullDamageDisplayClass::HullDamageDisplayClass(RenderObjClass *model) :
	Object(NULL)
{
	Quadrants[0].Init(model, "rt", "rb");
	Quadrants[1].Init(model, "br", "bl");
	Quadrants[2].Init(model, "lb", "lt");
	Quadrants[3].Init(model, "tl", "tr");
	for (int i = 0; i < 4; i++) {
		Quadrants[i].Set(0.0f, true);
	}
}

// 0x59C0B0
HullDamageDisplayClass::~HullDamageDisplayClass()
{
	Set_Object(NULL);
}

// 0x59C150
void HullDamageDisplayClass::Set_Object(ClientObjectClass *object)
{
	if (object != Object) {
		Object = object;
		for (int i = 0; i < 4; i++) {
			Quadrants[i].Set(0.0f, true);
		}
	}
}



















































// 0x59C190
void HullDamageDisplayClass::Update()
{
	static int frame = 0;	// 0xBE5C00  // NAME 3 agree qwen+sonnet: neutral (D10)

	frame++;
	if (Object) {
		// (the root is read before the name is built, as the client: +0x88 first, then the AuxDataName call)
		DeltaContainer *aux = (DeltaContainer *)Object->AuxData;
		DeltaArray<float> *damage = Unknown_Find_Set_Field<DeltaArray<float> >(aux, "VisibleQuadrantDamagePercent");	// NAME 2 builder: the quadrants' damage
		if (damage) {
			for (int i = 0; i < 4; i++) {
				float value = WWMath::Clamp(damage->Get_Value(i), 0.0f, 1.0f);
				Set_Quadrant_Damage(i, value);
				Message_Stat("", "HullDamage", __FILE__, __LINE__, (frame & 1) ? 0 : 30, i, "%2.2f -- %2.2f", value, damage->Get_Value(i));
			}
		}
	}
}

// 0x59C3B0
void UIHullDamageQuadrantClass::Init(RenderObjClass *model, const char *name0, const char *name1)
{
	Mapper0 = Find_Mapper(model, name0);
	Mapper1 = Find_Mapper(model, name1);
}

// 0x59C3F0
UIHullDamageQuadrantClass::~UIHullDamageQuadrantClass()
{
	if (Mapper0) Mapper0->Release_Ref();
	if (Mapper1) Mapper1->Release_Ref();
}













// 0x59C430
LinearOffsetTextureMapperClass *UIHullDamageQuadrantClass::Find_Mapper(RenderObjClass *model, const char *name)
{
	RenderObjClass *robj = model->Get_Sub_Object_By_Name(name);
	MaterialInfoClass *info = robj->Get_Material_Info();
	robj->Release_Ref();
	VertexMaterialClass *vmat = info->Get_Vertex_Material(0);
	info->Release_Ref();
	TextureMapperClass *mapper0 = vmat->Get_Mapper(0);
	TextureMapperClass *mapper1 = vmat->Get_Mapper(1);
	vmat->Release_Ref();

	LinearOffsetTextureMapperClass *mapper;
	if (mapper0 && mapper0->Mapper_ID() == TextureMapperClass::MAPPER_ID_LINEAR_OFFSET) {
		mapper = (LinearOffsetTextureMapperClass *)mapper0;
	} else if (mapper1 && mapper1->Mapper_ID() == TextureMapperClass::MAPPER_ID_LINEAR_OFFSET) {
		mapper = (LinearOffsetTextureMapperClass *)mapper1;
	} else {
		G_ASSERT(false);
		return(NULL);
	}
	mapper->Set_UV_Offset_Delta(Vector2(0.0f, 0.0f));
	return(mapper);
}

// 0x59C560
void UIHullDamageQuadrantClass::Set(float damage, bool immediate)
{
	damage = damage * 0.4f - 0.55f;
	if (immediate) {
		Offset.Set_Value(damage, true);
	} else {
		if (Last != damage) {
			Offset.Set_Target(damage, 0.0001f);
		}
	}
	Last = damage;
	Offset.Update_Changed(WW3D::Get_Frame_Time());
	Vector2 uv;
	float current = Offset.Current;	// NAME 2 builder: the offset now
	uv.Set(current, 0.0f);
	Mapper0->Set_Current_UV_Offset(uv);
	Mapper1->Set_Current_UV_Offset(uv);
}

/*
**	Reconstruction notes (ui_hdamg.cpp, client 0x59BF30-0x59C660; __FILE__ 0xB80034, Message_Stat 'HullDamage' on the
**	client's line 111 in 0x59C190, G_ASSERT 'false' on line 161 in 0x59C430).
**
**	- The object: the constructor 0x59BF30 opens it (0x59BF20 is int3 padding after the previous object), the out-of-line
**	  UnknownRTTIClass<DeltaArray<float> >::Cast 0x59C670 (rtti.h's COMDAT) and the guarded ctype initialiser
**	  0x59C640 close it; 0x59C6F0 (an InterfaceClass constructor's caller, tables 0xAF20B8..0xAF20D0) is the next object.
**	- No client function calls the constructor, the destructor, Set_Object or the table 0xAF2028 (one slot, 0x59C190):
**	  the class is compiled but unused in the retail client. The names are from what the code does (NAME 2).
**	- Each quadrant finds two sub objects of the model by name ('rt' / 'rb', 'br' / 'bl', 'lb' / 'lt', 'tl' / 'tr'), the
**	  linear-offset mapper (MAPPER_ID_LINEAR_OFFSET, Mapper_ID 1) on stage 0 or 1 of each one's first vertex material,
**	  stops its scroll (Set_UV_Offset_Delta(0, 0)), and Set slides both mappers' U offset to damage * 0.4 - 0.55 through
**	  an AccelClass (target accel 0.0001, WW3D::Get_Frame_Time()).
**	- The client calls Find_Mapper and Set from every site: Set's nested else-if and its current-offset local (its own
**	  code unchanged) keep both out of line in their callers;
**	  Init has no caller and is inlined into the constructor.
**	- Update's 'VisibleQuadrantDamagePercent' lookup is auxdata.h's Unknown_Find_Set_Field in one statement. The client's Cast is
**	  out of line (0x59C670): its budget holds exactly one more inline call after the find than the bare lookup (measured:
**	  1..6 extra reads exact, 0 and 8 not). That call is the quadrant's setter reached through an inline of the display
**	  (Set_Quadrant_Damage; an inline one-argument Set of the quadrant gives the same bytes: which of the two the client has
**	  its code does not tell). Not it: the array's element access (operator[], an item accessor, Get_Value()'s body),
**	  the root through an accessor, the clamp as Min / Max (other code), the plain find with Is_Valid().
*/
