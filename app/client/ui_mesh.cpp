// Earth & Beyond client (reconstruction): app\client\ui_mesh.cpp, the animated mesh (UIMeshClass, 0x5B8120-0x5BB240). Notes at the end.
#include "ui_proc.h"
#include <stdlib.h>
#include <string.h>
#include "sclient.h"
#include "client.h"
#include "gadget.h"
#include "..\shared\rs_track.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\hanim.h"
#include "..\..\ww3d2\matinfo.h"
#include "..\..\ww3d2\vertmaterial.h"
#include "..\..\ww3d2\scene.h"

#include "..\shared\ro_funcs.h"

UIMeshClass::UIMeshClass(const char *name, int count) : ObserverSubjectClass(2), InterfaceMesh(NULL), AnimCombo(NULL), ChannelCount(0), Unknown70(0)
{
	Load_Model(name, count);
}










// 0x5B8330 (the hsv zeros are a Vector3 temporary inside the new expression: the client stores them after the allocation's null test)
UIMeshClass::UIMeshClass(const char *name, ClientClass *client) : ObserverSubjectClass(2), ChannelCount(1), Unknown70(0)
{
	G_ASSERT(client);
	RenderStateListClass *list = client->RSLRegistry->Unknown_764060(name);
	G_ASSERT(list);
	RenderStateTrackerClass *track = new RenderStateTrackerClass(*list, 1.0f, Vector3(0.0f, 0.0f, 0.0f));	// NAME 2 builder: the track model made of the render-state list

	track->Activate_Render_State(0);
	InterfaceMesh = track;


	G_ASSERT((InterfaceMesh != 0) && "Can't find mesh");
	AnimCombo = new HAnimComboClass;
	ChannelQueues.Resize(ChannelCount);
	Unknown5C.Resize(ChannelCount);
	for (int i = 0; i < ChannelCount; i++) {
		ChannelQueues[i] = new UIProcListClass;
		Unknown5C[i] = false;
	}
}





UIMeshClass::~UIMeshClass() { Load_Model(NULL, 0); }	// NAME 2 builder: the destructor (the model released through Load_Model)
// @0x5B8850: exact with the destructor (0x5B8640) defined before it, the order the client emits them (IM4)
void UIMeshClass::Load_Model(const char *name, int count)
{
	if (InterfaceMesh != NULL) {
		InterfaceMesh->Remove();
		InterfaceMesh->Release_Ref();
		InterfaceMesh = NULL;
		delete AnimCombo;
		AnimCombo = NULL;
		for (int i = 0; i < ChannelCount; i++) {
			for (DataNode<UIProcessClass *> *node = ChannelQueues[i]->First_Valid(); node != NULL; node = ChannelQueues[i]->First_Valid()) {
				delete node->Get();
			}
			delete ChannelQueues[i];
			ChannelQueues[i] = NULL;
			Unknown5C[i] = false;
		}
		for (DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid(); node != NULL; node = RunningProcesses.First_Valid()) {
			delete node->Get();
		}
		ChannelCount = 0;
		Unknown70 = 0;
	}
	if (name != NULL) {
		InterfaceMesh = WW3DAssetManager::Get_Instance()->Create_Render_Obj(name);














		FAIL_IF(!InterfaceMesh) {
		} else {
			AnimCombo = new HAnimComboClass;
			ChannelCount = count;
			ChannelQueues.Resize(count);
			Unknown5C.Resize(count);
			for (int i = 0; i < ChannelCount; i++) {
				ChannelQueues[i] = new UIProcListClass;
				Unknown5C[i] = false;
			}
		}
	}
}

RenderObjClass *UIMeshClass::Peek_Object()
{
	return(InterfaceMesh);
}

RenderObjClass *UIMeshClass::Get_Object()
{
	InterfaceMesh->Add_Ref();
	return(InterfaceMesh);
}

RenderObjClass *UIMeshClass::Get_Sub_Object(const char *name)
{
	RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(name);
	if (robj == NULL) {
		char *copy = strdup(name);
		char *dot = strchr(copy, '.');
		if (dot != NULL && dot[1] != '\0') {
			*dot = '\0';
			robj = InterfaceMesh->Get_Sub_Object_By_Name(copy);
			if (robj != NULL) {
				RenderObjClass *mesh = InterfaceMesh;
				InterfaceMesh = robj;
				robj = Get_Sub_Object(dot + 1);
				InterfaceMesh->Release_Ref();
				InterfaceMesh = mesh;
			}
		}
		free(copy);
	}
	return(robj);
}

void UIMeshClass::Set_Emissive(RenderObjClass *robj, float r, float g, float b)
{
	MaterialInfoClass *info = robj->Get_Material_Info();
	for (int i = 0; i < info->Vertex_Material_Count(); i++) {
		VertexMaterialClass *vmat = info->Get_Vertex_Material(i);
		if (vmat != NULL) {
			vmat->Set_Emissive(r, g, b);
			vmat->Release_Ref();
		}
	}
	info->Release_Ref();
}

void UIMeshClass::Unknown_5B8CB0(RenderObjClass *robj)
{
	MaterialInfoClass *info = robj->Get_Material_Info();
	for (int i = 0; i < info->Vertex_Material_Count(); i++) {
		VertexMaterialClass *vmat = info->Get_Vertex_Material(i);
		if (vmat != NULL) {
			vmat->Set_Emissive(0.35f, 0.35f, 0.35f);
			vmat->Release_Ref();
		}
	}
	info->Release_Ref();
}

void UIMeshClass::Unknown_5B8D50(RenderObjClass *robj)
{
	MaterialInfoClass *info = robj->Get_Material_Info();
	for (int i = 0; i < info->Vertex_Material_Count(); i++) {
		VertexMaterialClass *vmat = info->Get_Vertex_Material(i);
		if (vmat != NULL) {
			vmat->Set_Emissive(1.0f, 1.0f, 1.0f);
			vmat->Release_Ref();
		}
	}
	info->Release_Ref();
}

void UIMeshClass::Unknown_5B8DF0(int id, const char *anim_name, bool loop, bool a, bool b, int c, int d)
{
	UIProcessClass *proc = new UIAnimProcessClass(this, anim_name, loop, a, b, c, d);
	proc->Id = id;
	RunningProcesses.Add_Head(&proc->Node);
}

// 0x5B8EE0: returns the process (the client keeps proc in eax to the ret; its callers drop it)
UIProcessClass *UIMeshClass::Queue_Animation(int slot, int id, const char *anim_name, bool loop, bool delete_self, bool reverse, int start_frame, int end_frame)
{
	UIProcessClass *proc = new UIAnimProcessClass(this, anim_name, loop, delete_self, reverse, start_frame, end_frame);	// NAME 2 builder
	proc->Slot = slot;
	proc->Id = id;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
	return(proc);
}
// 0x5B8FF0: as 0x5B8EE0, returns the process
UIProcessClass *UIMeshClass::Queue_Morph_Animation(int slot, int id, const char *morph_anim, bool loop, bool a, bool b, int c, int d)
{
	UIProcessClass *proc = new UIAnimProcessClass(this, (HAnimClass *)morph_anim, loop, a, b, c, d);
	proc->Slot = slot;
	proc->Id = id;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
	return(proc);
}
void UIMeshClass::Attach_Object(const char *bone_name, RenderObjClass *object)
{
	InterfaceMesh->Add_Sub_Object_To_Bone(object, bone_name);
}

void UIMeshClass::Unknown_5B9130(const char *bone_name, UIMeshClass *child)
{
	InterfaceMesh->Add_Sub_Object_To_Bone(child->InterfaceMesh, bone_name);
}

int UIMeshClass::Get_Bone_Index(const char *bone_name)
{
	return(InterfaceMesh->Get_Bone_Index(bone_name));
}

Matrix3D UIMeshClass::Get_Bone_Transform(int bone)
{
	return(InterfaceMesh->Get_Bone_Transform(bone));
}

Matrix3D UIMeshClass::Get_Bone_Transform(const char *bone_name)
{
	return(InterfaceMesh->Get_Bone_Transform(bone_name));
}

void UIMeshClass::Unknown_5B9290(SimpleSceneClass *scene)
{
	InterfaceMesh->Add(scene);
}

void UIMeshClass::Remove()
{
	InterfaceMesh->Remove();
}

UIProcessClass *UIMeshClass::Unknown_5B92D0(int slot)
{
	if (slot == -1 || Unknown5C[slot]) {
		return(NULL);
	}
	DataNode<UIProcessClass *> *node;
	while ((node = ChannelQueues[slot]->First_Valid()) != NULL) {
		UIProcessClass *proc = node->Get();
		if (proc->Unknown_04()) {
			Unknown5C[slot] = true;
			node->Unlink();
			RunningProcesses.Add_Head(node);
			return(proc);
		}
		delete proc;
	}
	return(NULL);
}

void UIMeshClass::Unknown_00()
{
	Process();
}

void UIMeshClass::Process()
{
	for (int i = 0; i < ChannelCount; i++) {
		Unknown_5B92D0(i);
	}
	float time = WW3D::Get_Frame_Time() * 0.001f;
	if (AnimCombo->Get_Num_Anims() != 0) {
		AnimCombo->Reset();
	}
	DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid();
	while (node != NULL) {
		DataNode<UIProcessClass *> *next = node->Next_Valid();
		UIProcessClass *proc = node->Get();
		bool running = true;
		while (running) {
			int slot = proc->Slot;
			if (proc->Unknown_08(time)) {
				running = false;
			} else {
				proc->Unknown_0C();
				delete proc;
				proc = Unknown_5B92D0(slot); running = (proc != NULL);
			}
		}
		node = next;
	}
	if (AnimCombo->Get_Num_Anims() != 0) {
		AnimCombo->Normalize_Weights();
		InterfaceMesh->Set_Animation(AnimCombo);
	} else {
		InterfaceMesh->Set_Animation();
	}
}

void UIMeshClass::Unknown_5B9550(int id)
{
	DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid();
	while (node != NULL) {
		DataNode<UIProcessClass *> *next = node->Next_Valid();
		UIProcessClass *proc = node->Get();
		if (proc->Id == id) {
			if (proc->Slot != -1) {
				Unknown5C[proc->Slot] = false;
			}
			proc->Unknown_0C();
			delete proc;
		}
		node = next;
	}
}

void UIMeshClass::Unknown_5B95E0(int slot, int arg)
{
	UIProcessClass *proc = new UIProc5DD7E0Class(this, arg);
	proc->Slot = slot;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
}

void UIMeshClass::Unknown_5B9830()
{
	DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid();
	while (node != NULL) {
		DataNode<UIProcessClass *> *next = node->Next_Valid();
		UIProcessClass *proc = node->Get();
		if (proc->Slot != -1) {
			Unknown5C[proc->Slot] = false;
		}
		proc->Unknown_0C();
		delete proc;
		node = next;
	}
}

void UIMeshClass::Unknown_5B98B0(int slot, int id)
{
	DataNode<UIProcessClass *> *node = ChannelQueues[slot]->First_Valid();
	while (node != NULL) {
		DataNode<UIProcessClass *> *next = node->Next_Valid();
		UIProcessClass *proc = node->Get();
		if (id == -1 || proc->Id == id) {
			delete proc;
		}
		node = next;
	}
}

void UIMeshClass::Unknown_5B9930(int id)
{
	for (int i = 0; i < ChannelCount; i++) {
		Unknown_5B98B0(i, id);
	}
}

void UIMeshClass::Add_Gadget(GadgetClass *gadget)
{
	Gadgets.Add_Head(gadget);
}

void UIMeshClass::Remove_Gadget(GadgetClass *gadget)
{
	Gadgets.Remove(gadget);
}

void UIMeshClass::Unknown_5B9A20(int id, bool on)
{
	for (SLNode<GadgetClass> *n = Gadgets.Head(); n != NULL; n = n->Next()) {
		if (n->Data()->Get_ID() == id) {
			n->Data()->Enable(!on);
		}
	}
}

void UIMeshClass::Unknown_5B9A70(int slot, int arg, bool on)
{
	UIProcessClass *proc = new UIProc5DD770Class(this, arg, on);
	proc->Slot = slot;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
}

void UIMeshClass::Unknown_5B9BC0(int slot, const char *name, int arg)
{
	UIProcessClass *proc = new UIProc5DD830Class(this, name, arg);
	proc->Slot = slot;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
}















































void UIMeshClass::Set_Texture(const char *name, TextureClass *texture)
{
	RenderObjClass *robj = Get_Sub_Object(name);  // NAME 2 builder
	G_ASSERT(robj);
	Unknown_495FD0(robj, texture, 0);
	robj->Release_Ref();
}

void UIMeshClass::Queue_Set_Hidden(int slot, const char *name, bool on)
{
	UIProcessClass *proc = new UIProc5DD8A0Class(this, name, on);
	proc->Slot = slot;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
}

void UIMeshClass::Unknown_5B9FB0(const char *name, bool hide)
{
	RenderObjClass *robj = Get_Sub_Object(name);  // NAME 2 builder
	G_ASSERT(robj);
	if (robj != NULL) {
		robj->Set_Hidden(hide);
		robj->Release_Ref();
	}
}


bool UIMeshClass::Unknown_5BA030(const char *name)
{
	RenderObjClass *robj = Get_Sub_Object(name);  // NAME 2 builder
	G_ASSERT(robj);
	if (robj == NULL) {
		return(true);
	}
	bool hidden = (robj->Is_Hidden() != 0);
	robj->Release_Ref();
	return(hidden);
}

void UIMeshClass::Queue_Play_Sound(int slot, const char *name)
{
	UIProcessClass *proc = new UIProc5DD910Class(this, name);
	proc->Slot = slot;
	ChannelQueues[slot]->Add_Tail(&proc->Node);
}

void UIMeshClass::Play_Sound(const char *name)
{
	SoundLibrary::Play_2D_Sound(name, 2);
}

bool UIMeshClass::Unknown_5BA2A0(int slot)
{
	if (Unknown5C[slot]) {
		return(false);
	}
	if (ChannelQueues[slot]->First_Valid() != NULL) {
		return(false);
	}
	for (DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid(); node != NULL; node = node->Next_Valid()) {
		if (node->Get()->Slot == slot) {
			return(false);
		}
	}
	return(true);
}

bool UIMeshClass::Unknown_5BA320(int index, bool reverse)
{
	HAnimComboDataClass *data = AnimCombo->Peek_Anim_Combo_Data(index);
	if (data == NULL) {
		return(true);
	}
	if (reverse) {
		if (data->Get_Frame() <= 0.0f) {
			return(true);
		}
	} else {
		if (data->Get_Frame() >= (float)(data->Peek_HAnim()->Get_Num_Frames() - 1)) {
			return(true);
		}
	}
	return(false);
}
















int UIMeshClass::Unknown_5BA3B0(int slot)
{
	if (Unknown5C[slot]) {
		for (DataNode<UIProcessClass *> *node = RunningProcesses.First_Valid(); node != NULL; node = node->Next_Valid()) {
			UIProcessClass *proc = node->Get();
			if (proc->Slot == slot) {
				return(proc->Id);
			}
		}
		G_ASSERT(false);
	}
	return(-1);
}

void UIMeshClass::Unknown_5BA430(float scale)
{
	InterfaceMesh->Scale(scale);
}

void UIMeshClass::Unknown_5BA460(int arg)
{
}

// Reconstruction notes (UM1, 2026-11-07)
// - The object: after ui_manu_util.cpp's <string> initialiser 0x5B80D0 and the two adjustor thunks 0x5B8100 / 0x5B8110 (into
//   0x5B7B70, ui_manu_util's), up to its own initialiser 0x5BB220; MeshInterfaceClass 0x5BB250 follows.
// - UIMeshClass derives from observer.cpp's ObserverSubjectClass at +0x04: the destructor calls ~ObserverSubjectClass 0x49E950 through a
//   null-checked this + 4 (a member gave a plain call and a different frame).
// - 0x5BA480-0x5BB1B0 are the wwlib templates this file instantiates (SList<GadgetClass>, DataNode / List of UIProcessClass,
//   VectorClass<UIProcListClass *> and VectorClass<bool>), emitted with the tables 0xAF31E0-0xAF3274.
// - UIProcessClass's constructor sets Node's value in its body: in the initialiser list the store moved ahead of UIMesh's.
// - 0x5B92D0 is exact only with the node assigned in the while condition (a for loop gave this and slot swapped registers).
