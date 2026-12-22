// Earth & Beyond client (reconstruction): app\Client\interface_static_sort_list.cpp. Notes at the end of the file.
#include "interface_static_sort_list.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\predlod.h"
#include "..\..\wwmath\wwmath.h"
#include "..\shared\g_assert.h"

static bool Unknown_BE67E0;  // 0xBE67E0 (.bss, never written: every render object to the front list)  // NAME 1: neutral

#include "..\shared\ro_proxy.h"	// ProxyRenderObjClass (Class_ID 0x10002): InterfaceStaticSortListClass::PIPSceneClass::Render restores its proxied object's transform
// (the class's lines are kept blank: the asserts below sit on the client's lines)



















































































































































































InterfaceStaticSortListClass::InterfaceStaticSortListClass() :	// NAME 5 thunk confirmed
	LastRenderObj(NULL),
	PIPPolyBudget(0)
{
	FrontInterface = Create_NEW(new InterfaceRenderClass(NULL, 0));
	BackInterface = Create_NEW(new InterfaceRenderClass(NULL, 0));
	InterfaceVector.push_back(BackInterface);
	InterfaceVector.push_back(FrontInterface);
}

InterfaceStaticSortListClass::~InterfaceStaticSortListClass()
{
	G_ASSERT(InterfaceVector.size() == 2);



	G_ASSERT(InterfaceMap.empty());
	G_ASSERT(RenderObjMap.empty());
	G_ASSERT(PIPScenes.empty());

	G_ASSERT(PIPPolyBudget <= WWMATH_EPSILON);
}


















void InterfaceStaticSortListClass::Add_To_List(RenderObjClass *robj, unsigned int sort_level)
{
	Find_Interface(robj);
	FAIL_IF(!LastInterface) return;
	LastInterface->Add_To_List(robj, sort_level);
}

void InterfaceStaticSortListClass::Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera)
{
	for (std::vector<RefCountPtr<InterfaceRenderClass> >::iterator it = InterfaceVector.begin(); it != InterfaceVector.end(); ++it) {
		(*it)->Render(scene, camera);
	}
}



































// 0x6DB380
void InterfaceStaticSortListClass::Add_Interface(InterfaceMemberClass *ui)  // NAME 2 builder [ui 2]
{
	FAIL_IF(!ui) return;


	G_ASSERT((*InterfaceVector.rbegin()) == FrontInterface);
	InterfaceVector.pop_back();


	FAIL_IF(InterfaceMap.find(ui) != InterfaceMap.end()) return;

	RefCountPtr<InterfaceRenderClass> ui_render = Create_NEW(new InterfaceRenderClass(ui, InterfaceVector.size()));
	std::back_insert_iterator<std::vector<RefCountPtr<InterfaceRenderClass> > > out(InterfaceVector);	// NAME 2 builder [out 2]: appends ui_render and FrontInterface at 0x6DB510 and 0x6DB539
	out = ui_render;
	FrontInterface->Index = InterfaceVector.size();
	out = FrontInterface;
	InterfaceMap[ui] = ui_render;
}
















// 0x6DB6D0
void InterfaceStaticSortListClass::Remove_Interface(InterfaceMemberClass *ui)  // NAME 2 builder [ui 2]
{
	FAIL_IF(!ui) return;

	if (LastInterface && LastInterface->Interface == ui) {
		LastInterface = NULL;
		LastRenderObj = NULL;
	}



	InterfaceMapType::iterator imt_it = InterfaceMap.find(ui);
	FAIL_IF(imt_it == InterfaceMap.end()) return;

	RefCountPtr<InterfaceRenderClass> ui_render = (*imt_it).second;
	FAIL_IF(!ui_render) return;
	int i = ui_render->Index;
	int count = InterfaceVector.size() - 1;
	for (; i < count; i++) {
		InterfaceVector[i] = InterfaceVector[i + 1];
		InterfaceVector[i]->Index = i;
	}
	InterfaceVector.pop_back();
	InterfaceMap.erase(imt_it);
	ui_render = NULL;  // the client releases it here, outside the EH state (no -1 store before the release)
}
































// 0x6DB950
void InterfaceStaticSortListClass::Interface_To_Front(InterfaceMemberClass *ui)  // NAME 2 builder [ui 2]
{
	FAIL_IF(!ui) return;
	int i;
	int last;
	InterfaceMapType::iterator imt_it = InterfaceMap.find(ui);
	FAIL_IF(imt_it == InterfaceMap.end()) return;

	RefCountPtr<InterfaceRenderClass> ui_render = (*imt_it).second;
	FAIL_IF(!ui_render) return;


	G_ASSERT((*InterfaceVector.rbegin()) == FrontInterface);
	InterfaceVector.pop_back();

	for (i = ui_render->Index, last = InterfaceVector.size() - 1; i < last; i++) {
		InterfaceVector[i] = InterfaceVector[i + 1];
		InterfaceVector[i]->Index = i;
	}
	InterfaceVector[i] = ui_render;
	ui_render->Index = i;
	FrontInterface->Index = InterfaceVector.size();
	InterfaceVector.push_back(FrontInterface);
}






























// 0x6DBC00
InterfaceMemberClass *InterfaceStaticSortListClass::Set_Current_Interface(InterfaceMemberClass *ui)  // NAME 2 builder [ui 2]
{
	InterfaceMemberClass *old = CurrentInterface ? CurrentInterface->Interface : NULL;  // NAME 2 builder
	if (old == ui) return old; {
		CurrentInterface = NULL;
		if (ui != NULL) {
			InterfaceMapType::iterator imt_it = InterfaceMap.find(ui);
			FAIL_IF(imt_it == InterfaceMap.end()) return old;
			CurrentInterface = (*imt_it).second;
		} else {
			CurrentInterface = NULL;
		}
	}
	return old;
}

InterfaceMemberClass *InterfaceStaticSortListClass::Set_Current_Front()
{
	InterfaceMemberClass *old = CurrentInterface ? CurrentInterface->Interface : NULL;  // NAME 2 builder
	CurrentInterface = FrontInterface;
	return old;
}

InterfaceMemberClass *InterfaceStaticSortListClass::Set_Current_Back()
{
	InterfaceMemberClass *old = CurrentInterface ? CurrentInterface->Interface : NULL;  // NAME 2 builder
	CurrentInterface = BackInterface;
	return old;
}








































void InterfaceStaticSortListClass::Add_Render_Object(RenderObjClass *robj)
{
	G_ASSERT(CurrentInterface);
	FAIL_IF(!robj) return;
	FAIL_IF(robj->Get_Container()) return;
	RenderObjMap[robj] = CurrentInterface ? CurrentInterface : FrontInterface;
}














void InterfaceStaticSortListClass::Remove_Render_Object(RenderObjClass *robj)
{
	FAIL_IF(!robj) return;
	FAIL_IF(robj->Get_Container()) return;

	RenderObjMapType::iterator robj_it = RenderObjMap.find(robj);
	FAIL_IF(robj_it == RenderObjMap.end()) return;
	RenderObjMap.erase(robj_it);
}














// 0x6DC0A0
bool InterfaceStaticSortListClass::Add_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level)
{
	FAIL_IF(!CurrentInterface) return false;
	InterfaceStaticSortListClass::PIPSceneClass *ps = new InterfaceStaticSortListClass::PIPSceneClass(CurrentInterface, scene, camera, poly_budget, sort_level);  // NAME 2 builder
	PIPScenes[scene.Peek()] = ps;
	CurrentInterface->Add_PIP(ps);
	PIPPolyBudget += poly_budget;
	return true;
}




















// 0x6DC380
bool InterfaceStaticSortListClass::Remove_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene)
{
	PIPSceneMapType::iterator pip_it = PIPScenes.find(scene.Peek());
	FAIL_IF(pip_it == PIPScenes.end()) return false;

	InterfaceStaticSortListClass::PIPSceneClass *pip_scene = (*pip_it).second;  // NAME 2 builder
	PIPScenes.erase(pip_it);


	FAIL_IF(!pip_scene) return false;

	RefCountPtr<InterfaceRenderClass> ui_render = pip_scene->Owner;
	float poly_budget = pip_scene->PolyBudget;
	PIPPolyBudget -= poly_budget;




	FAIL_IF(!ui_render) return false;
	ui_render->Remove_PIP(pip_scene);
	delete pip_scene;
	return true;
}





















// 0x6DC5F0
InterfaceMemberClass *InterfaceStaticSortListClass::Find_Interface(RenderObjClass *robj)  // NAME 2 builder [robj 2]
{
	if (Unknown_BE67E0) {
		LastInterface = FrontInterface;
		return LastInterface->Interface;
	}

	FAIL_IF(!robj) return LastInterface->Interface;

	RenderObjClass *top = robj;
	RenderObjClass *container = top->Get_Container();
	while (container != NULL) {
		top = container;
		container = top->Get_Container();
	}

	if (top == LastRenderObj) return LastInterface->Interface;
	RenderObjClass * const &key = top;
	RenderObjMapType::iterator robj_it = RenderObjMap.find(key);
	if (robj_it != RenderObjMap.end()) {
		LastRenderObj = top;
		LastInterface = (*robj_it).second;
		return LastInterface->Interface;
	}
	G_ASSERT(false);
	LastInterface = FrontInterface;
	return LastInterface->Interface;
}



void InterfaceStaticSortListClass::PIPSceneClass::Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera)	// NAME 1 neutral [scene 2, camera 2] (interface_static_sort_list.h)
{
	PredictiveLODOptimizerClass::Clear();
	Scene->Visibility_Check(Camera.Peek());
	PredictiveLODOptimizerClass::Optimize_LODs(PolyBudget);
	WW3D::Render(Scene.Peek(), Camera.Peek(), false, true);

	SceneIterator *it = Scene->Create_Iterator();
	for (; !it->Is_Done(); it->Next()) {
		RenderObjClass *robj = it->Current_Item();
		if (robj->Class_ID() == 0x10002) {
			ProxyRenderObjClass *proxy = (ProxyRenderObjClass *)robj;  // NAME 2 builder: Class_ID 0x10002 is ProxyRenderObjClass's
			if (proxy->Proxied != NULL) {
				proxy->Proxied->Set_Transform(proxy->SavedTransform);
			}
		}
	}
	Scene->Destroy_Iterator(it);
}

void InterfaceStaticSortListClass::InterfaceRenderClass::Add_To_List(RenderObjClass *robj, unsigned int sort_level)
{
	if (sort_level < MinSortLevel) {
		MinSortLevel = sort_level;
	}
	if (sort_level > MaxSortLevel) {
		MaxSortLevel = sort_level;
	}
	DefaultStaticSortListClass::Add_To_List(robj, sort_level);
}

// 0x6DC8F0
void InterfaceStaticSortListClass::InterfaceRenderClass::Render(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera)	// NAME 1 neutral [scene 2, camera 2] (interface_static_sort_list.h)
{
	if (!PIPScenes.empty()) {
		int max_sort = MaxSortLevel;
		std::vector<InterfaceStaticSortListClass::PIPSceneClass *>::iterator it = PIPScenes.begin();  // NAME 2 builder
		InterfaceStaticSortListClass::PIPSceneClass *ps = *it;  // NAME 2 builder
		int min_sort = ps->SortLevel;
		for (;;) {
			if (max_sort > min_sort) {
				WW3D::Override_Current_Static_Sort_Lists(this);
				Set_Max_Sort(max_sort);
				Set_Min_Sort(min_sort);
				WW3D::Render(scene.Peek(), camera.Peek());
			}
			if (ps == NULL) {
				break;
			}
			max_sort = min_sort - 1;
			WW3D::Reset_Current_Static_Sort_Lists_To_Default();
			ps->Render(scene, camera);
			++it;
			if (it != PIPScenes.end()) {
				ps = *it;
				min_sort = ps->SortLevel;
			} else {
				ps = NULL;
				min_sort = MinSortLevel;
			}
		}
	} else {
		if (MinSortLevel > MaxSortLevel) {
			return;
		}
		WW3D::Override_Current_Static_Sort_Lists(this);
		Set_Min_Sort(MinSortLevel);
		Set_Max_Sort(MaxSortLevel);
		WW3D::Render(scene.Peek(), camera.Peek());
	}
	MinSortLevel = MAX_SORT_LEVEL;
	MaxSortLevel = 0;
}






























































// 0x6DCAD0
void InterfaceStaticSortListClass::InterfaceRenderClass::Add_PIP(InterfaceStaticSortListClass::PIPSceneClass *ps)
{
	FAIL_IF(!ps) return;
	for (std::vector<InterfaceStaticSortListClass::PIPSceneClass *>::iterator it = PIPScenes.begin(); it != PIPScenes.end(); ++it) {  // NAME 2 builder
		if (ps->SortLevel >= (*it)->SortLevel) {
			PIPScenes.insert(it, ps);
			return;
		}
	}
	PIPScenes.push_back(ps);
}



void InterfaceStaticSortListClass::InterfaceRenderClass::Remove_PIP(InterfaceStaticSortListClass::PIPSceneClass *ps)
{
	FAIL_IF(!ps) return;
	std::vector<InterfaceStaticSortListClass::PIPSceneClass *>::iterator find = std::find(PIPScenes.begin(), PIPScenes.end(), ps);  // NAME 2 builder

	FAIL_IF(find == PIPScenes.end()) return;
	PIPScenes.erase(find);
}

/*
**	Reconstruction notes
**
**	The client's interface_static_sort_list.obj runs 0x6DADE0-0x6DCE80 (and its template instances to about
**	0x6DF880); the asserts sit on the client's lines (D25): the destructor 206-214, Add_To_List 237,
**	Add_Interface 285-292, Remove_Interface 320-333, Interface_To_Front 379-389, Set_Current_Interface 439,
**	Add_Render_Object 503-505, Remove_Render_Object 524-528, Add_PIP_Scene 548, Remove_PIP_Scene 579-594,
**	Find_Interface 628-645, InterfaceRenderClass::Add_PIP 790 and Remove_PIP 804-807 (both inlined into
**	Add_PIP_Scene / Remove_PIP_Scene, /Ob2).
**	The constructor 0x6DA930 opens the object (interface_scene.obj closes with <string>'s guarded static 0x6DA900).
**	InterfaceRenderClass's destructors 0x6DAD10 / 0x6DAD40 are inline (header). The three hash_map destructors
**	0x6DADE0 / 0x6DAEB0 / 0x6DAF80 after the list's scalar deleting destructor are reached by the constructor's
**	unwinding: byte-identical to other instances, they are named in tools/re/symbols_named.json from the unwind
**	funclets (+0x20 / +0x38 / +0x58).
**	Unknown_BE67E0 is a zero .bss byte the client reads once (0x6DC5F1) and never writes: a debug switch.
*/
