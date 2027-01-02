// Earth & Beyond client (reconstruction): app\client\unknown_725050.cpp, PROVISIONAL file name (D137). Notes at the end of the file.
#include "client.h"
#include "..\shared\auth_product.h"
// 0x725050
ClientLegoClass::ClientLegoClass(ClientObjectClass *owner) :
	Owner(owner), Root(owner), RootTransform(true)
{
}

// 0x7250F0
ClientLegoClass::~ClientLegoClass()  // NAME 2 builder
{
}

#include "ini.h"
#include "strtok_r.h"
#include <stdio.h>
#include "..\common\item_template.h"	// Parse_Matrix
#include <string.h>
#include <new.h>
#include "rendobj.h"

// 0x725120
void ClientLegoClass::Detach_All_Children()  // NAME 2 builder
{
	for (int i = 0; i < Buffer.Count; i++) {
		BufferStruct::ElementStruct *e = Buffer.Get(i);
		ClientLegoClass *child = e->Child;  // NAME 2 builder
		if (child) {
			child->Detach_All_Children();
			Detach_Child(child, i, 0);
			Owner->Client->Remove_Object(child->Owner->Get_Game_ID());
			delete child;
		} else if (e->Parent) {
			e->Parent->Detach_Child(this, -1, -1);
		}
	}
}

// 0x7251C0 (the fallback element's fields set again after its constructor, the matrix last: the client's store order)
void ClientLegoClass::Read_Mount_Points(int base_asset)  // NAME 2 builder
{
	static INIClass the_ini;  // NAME 2 builder; was ini: order-fit (bssorder: the client puts its guard before it, 2 variables; a weak tiebreak)
	if (!the_ini.Is_Loaded()) {
		the_ini.Load("cbasset.ini");
	}
	char *lasts = NULL;
	Matrix3D transform(true);
	if (base_asset != -1) {
		Buffer.Radius = Owner->Get_Radius();
		char section[256];
		char entry[256];
		char value[256];
		sprintf(section, "BASE-%d", base_asset);
		int mount = 0;
		sprintf(entry, "Mount%d", mount);
		while (the_ini.Get_String(section, entry, "", value, sizeof(value))) {
			int field = 0;
			char *text = value;
			BufferStruct::ElementStruct element;
			char *token;
			do {
				token = strtok_r(text, " \t", &lasts);
				text = NULL;
				if (token != NULL) switch (field++) {
					case 0:
						element.Bone = atol(token);
						break;
					case 1:
						Parse_Matrix(transform, token);
						break;
					case 2:
						element.Unknown34 = (atol(token) != 0);
						break;
					case 3:
						element.Unknown38 = atol(token);
						break;
				}
			} while (token != NULL);
			element.Transform = transform;
			Buffer.Add(element);
			mount++;
			sprintf(entry, "Mount%d", mount);
		}
		if (Buffer.Count == 0) {
			BufferStruct::ElementStruct element;
			element.Parent = NULL; element.Child = NULL; element.Bone = 0; element.Unknown34 = false; element.Unknown38 = 0; element.Transform.Make_Identity();
			Buffer.Add(element);
		}
	}
}

// 0x725610
bool ClientLegoClass::Attach_Child(ClientLegoClass *child, int slot, int child_slot)  // NAME 5 thunk probable; was Unknown_0C
{
	if (child) {
		BufferStruct::ElementStruct *e = Buffer.Get(slot);
		BufferStruct::ElementStruct *ce = child->Buffer.Get(child_slot);
		if (e && ce) {
			e->Child = child;
			ce->Parent = this;
			child->Root = Root;
			RenderObjClass *model = Owner->RenderObject;	// NAME 2 builder
			RenderObjClass *child_model = child->Owner->RenderObject;	// NAME 2 builder
			if (model && child_model) {
				BufferStruct::ElementStruct *b = Buffer.Get(slot);
				model->Add_Sub_Object_To_Bone(child_model, (b == NULL) ? -1 : b->Bone);
			}
			Matrix3D::Multiply(e->Transform, RootTransform, &child->RootTransform);
			child->On_Attach(this, slot, child_slot);
			if (child->Owner->Type != 29) {
				float radius = child->Get_Attached_Radius(Vector3(0, 0, 0), child->Buffer.Radius);	// NAME 2 builder
				child->Owner->Set_Radius(radius);
			}
			if (Owner->Type != 29) {
				float radius = Get_Attached_Radius(Vector3(0, 0, 0), Buffer.Radius);	// NAME 2 builder
				Owner->Set_Radius(radius);
			}
			return(true);
		}
	}
	return(false);
}

// 0x7257F0
bool ClientLegoClass::Detach_Child(ClientLegoClass *child, int slot, int child_slot)  // NAME 5 thunk probable; was Unknown_10
{
	if (child) {
		if (slot == -1) {
			for (int i = 0; i < Buffer.Count; i++) {
				if (Buffer.Get(i)->Child == child) slot = i;
			}
		}
		if (child_slot == -1) {
			for (int i = 0; i < child->Buffer.Count; i++) {
				if (child->Buffer.Get(i)->Parent == this) child_slot = i;
			}
		}
		BufferStruct::ElementStruct *e = Buffer.Get(slot);
		BufferStruct::ElementStruct *ce = child->Buffer.Get(child_slot);
		if (e && ce && e->Child == child && ce->Parent == this) {
			RenderObjClass *model = Owner->RenderObject;	// NAME 2 builder
			RenderObjClass *child_model = child->Owner->RenderObject;	// NAME 2 builder
			if (model && child_model) {
				model->Remove_Sub_Object(child_model);
			}
			e->Child = NULL;
			ce->Parent = NULL;
			child->Root = child->Owner;
			child->RootTransform.Make_Identity();
			child->On_Detach(this, slot, child_slot);
			if (child->Owner->Type != 29) {
				float radius = child->Get_Attached_Radius(Vector3(0, 0, 0), child->Buffer.Radius);	// NAME 2 builder
				child->Owner->Set_Radius(radius);
			}
			if (Owner->Type != 29) {
				float radius = Get_Attached_Radius(Vector3(0, 0, 0), Buffer.Radius);	// NAME 2 builder
				Owner->Set_Radius(radius);
			}
			return(true);
		}
	}
	return(false);
}

// 0x725A90
int ClientLegoClass::Get_Bone(int slot)
{
	BufferStruct::ElementStruct *e = Buffer.Get(slot);
	if (e == NULL) {
		return(-1);
	}
	return(e->Bone);
}

// 0x725AD0
Matrix3D ClientLegoClass::Get_World_Transform()
{
	Matrix3D result(true);
	Matrix3D::Multiply(Root->Unknown_28(true), RootTransform, &result);
	return(result);
}

// 0x725BF0
void ClientLegoClass::Update_Attached_Radius()  // NAME 2 builder
{
	if (Owner->Type != 29) {
		float radius = Get_Attached_Radius(Vector3(0, 0, 0), Buffer.Radius);	// NAME 2 builder
		Owner->Set_Radius(radius);
	}
}

// 0x725C60
float ClientLegoClass::Get_Attached_Radius(const Vector3 &center, float radius)  // NAME 2 builder
{
	for (int i = 0; i < Buffer.Count; i++) {
		BufferStruct::ElementStruct *e = Buffer.Get(i);
		if (e->Child && e->Child->Owner->Type == 29) {
			Vector3 pos; e->Child->RootTransform.Get_Translation(&pos);	// NAME 2 builder
			Vector3 dir = pos + center;
			dir.Normalize();
			dir *= e->Child->Buffer.Radius;

			Vector3 d = (dir + pos) - center;
			float dist = d.Length();
			if (dist > radius) radius = dist;
			radius = e->Child->Get_Attached_Radius(pos, radius);
		}
	}
	return(radius);
}

// (inline in 0x725E70, twice: room for one more element)
static inline void Unknown_Grow(ClientLegoClass::BufferStruct *buffer)	// NAME 3 agree qwen+sonnet [buffer, Unknown_Grow 3]: what 0x725E70 passes
{
	int count = buffer->Count + 1;
	if (count >= buffer->Capacity) {
		int size = count * 2;
		if (size < 10) {
			size = 10;
		}
		ClientLegoClass::BufferStruct::ElementStruct *data = (ClientLegoClass::BufferStruct::ElementStruct *)new char[size * sizeof(ClientLegoClass::BufferStruct::ElementStruct)];  // NAME 1 neutral
		memset(data, 0, size * sizeof(ClientLegoClass::BufferStruct::ElementStruct));
		if (buffer->Data) {
			memcpy(data, buffer->Data, buffer->Count * sizeof(ClientLegoClass::BufferStruct::ElementStruct));
		}
		delete buffer->Data;
		buffer->Data = data;
		buffer->Capacity = size;
	}
}

// 0x725E70
bool ClientLegoClass::BufferStruct::Insert(const ElementStruct &element, int index)  // NAME 2 builder
{
	if (index > Count) {
		index = Count;
	}
	if (index >= Capacity) {
		Unknown_Grow(this);
	}
	if (Count >= Capacity) {
		Unknown_Grow(this);
	}
	if (index < Count) {
		memmove(&Data[index + 1], &Data[index], (Count - index) * sizeof(ElementStruct));
	}
	new (&Data[index]) ElementStruct(element);
	Count++;
	return(true);
}




/*
**	Notes
**
**	Client 0x725050-0x7260F0, an object of its own by the CRT initialiser table (SG, run 2026-11-18): ClientLegoClass's
**	members (co.h; the attachment slots of a client object: constructor 0x725050, destructor 0x7250F0, 0x725120,
**	0x7251C0 with its function-local INIClass and atexit stub 0x7255F0, 0x725610, 0x7257F0, 0x725A90, 0x725AD0, 0x725BF0, 0x725C60, 0x725E70), then <string>'s
**	guarded initialiser 0x7260D0 (entry 573), before client.cpp's object (ClientClass's constructor 0x726100, its own
**	guard 0x729450, entry 574). Moved out of client.cpp in the order client.cpp had them. No assert or string names
**	the file: PROVISIONAL (D137).
**	0x725A90, 0x725AD0, 0x725BF0 and the buffer's insert 0x725E70 (run 2026-11-21, WARP; the POC's hand stand-ins of
**	0x725AD0 / 0x725E70 retired): 0x725AD0 is what eff_o.cpp's 0x6E7AA0 / 0x6E82A0 place source-based effects with.
*/
