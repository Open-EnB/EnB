// Earth & Beyond client (reconstruction): app\Client\client_lego_impl.cpp. Notes at the end of the file.
#include "client_lego_impl.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\wwstring.h"
#include "shared/auxdata/aux_lego.h"	// the lego constructors (0x731490 numbers them); <stdio.h> through aux_roots.h

static const char *_Attach_Bone = "ATTACH";  // NAME 3 agree qwen+sonnet: neutral (D10), 0xB95070
static std::hash_map<int, RefCountPtr<LegoBoneMapClass> > _Global_Bone_Maps;  // 0xBE7D28: the client's assert (a file static: the asserts name it unqualified in the bone map's constructor too)
static INIClass *_CBASSET_INI = NULL;  // 0xBE7D44: the client's asserts




















































// 0x729BD0
ClientLegoInterface::~ClientLegoInterface(void)  // NAME 5 rtti: a destructor, its class ClientLegoInterface
{
}

void ClientLegoImplClass::Initialize(const std::string &filename)  // NAME 5 thunk probable [filename 2]
{
	FAIL_IF(_CBASSET_INI) {
		delete _CBASSET_INI;
	}
	_CBASSET_INI = new INIClass(filename.c_str());


	FAIL_IF(!_Global_Bone_Maps.empty()) {
		_Global_Bone_Maps.clear();
	}
}

void ClientLegoImplClass::Shutdown_Bone_Maps(void)
{
	_Global_Bone_Maps.clear();
	delete _CBASSET_INI;
	_CBASSET_INI = NULL;
}

RefCountPtr<ClientLegoInterface> ClientLegoImplClass::Create(const LegoBoneNameClass &id, int unknown, int asset_id, const RefCountPtr<RenderObjClass> &render_object)  // NAME 3 agree qwen+sonnet [id 1, unknown 1, asset_id 2, render_object 2]
{
	FAIL_IF(asset_id < 0) return NULL;

	RefCountPtr<ClientLegoInterface> lego = Create_NEW((ClientLegoInterface *)new ClientLegoImplClass(id, unknown));  // NAME 2 builder [lego 2]
	FAIL_IF(!lego) {
		return NULL;
	}
	lego->Set_Render_Object(asset_id, render_object);
	return lego;
}

ClientLegoImplClass::ClientLegoImplClass(const LegoBoneNameClass &id, int unknown) :  // NAME 2 builder [id 1]
	Identifier(id),
	Unknown50(unknown),
	AssetId(-1),
	Scale(1.0f),
	Radius(0.0f),
	Unknown64(true),
	Unknown65(true),
	Transform(true),
	Parent(NULL)
{
}









ClientLegoImplClass::~ClientLegoImplClass(void)
{
	G_ASSERT(Children.empty() && Orphans.empty());
	std::vector<RefCountPtr<ClientLegoInterface> > legos;  // NAME 2 builder [legos 2]
	Detach_All(legos);
	Parent = NULL;
}

const LegoBoneNameClass &ClientLegoImplClass::Get_Bone_Name(void) const  // NAME 5 thunk probable; was Get_Identifier
{
	return Identifier;
}

float ClientLegoImplClass::Get_Scale(void) const
{
	return Scale;
}

void ClientLegoImplClass::Set_Scale(float scale)
{
	if (scale != Scale) {
		for (std::hash_map<std::string, ChildData>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: iterates the children
			(*it).second.Child->Set_Scale(scale);
		}
		Update_Radius();
	}
}

float ClientLegoImplClass::Get_Radius(void) const
{
	return Radius;
}

void ClientLegoImplClass::Unknown_18(bool)
{
}

void ClientLegoImplClass::Process(void)
{
	for (std::hash_map<std::string, ChildData>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: iterates the children
		(*it).second.Child->Process();
	}
}

void ClientLegoImplClass::Set_Render_Object(int asset_id, const RefCountPtr<RenderObjClass> &render_object)  // NAME 5 thunk probable [asset_id 2, render_object 2]
{
	BoneMap = Get_Bone_Map(asset_id);
	AssetId = asset_id;
	Radius = BoneMap ? BoneMap->Radius : 0.0f;
	for (std::hash_map<std::string, ChildData>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: iterates the children
		ChildData &child = (*it).second;  // NAME 2 builder: the child record
		const std::string &bone_name = (*it).first;
		if (0 != child.Knob) {
			Detach_Child(child.Child, RenderObject, child.Knob);
		}
		child.Knob = BoneMap->Find_Knob(bone_name);
		if (child.Knob) {
			Attach_Child(child.Child, render_object, child.Knob);
		}
	}
	RenderObject = render_object;
	if (RenderObject) {
		Matrix3D attach = RenderObject->Get_Bone_Transform(_Attach_Bone);
		attach.Get_Inverse(Transform);
	} else {
		Transform = Matrix3D::Identity;
	}
	Update_Radius();
	if (Parent) {
		Parent->On_Child_Transform_Changed(Get_Bone_Name());
	}
}

RefCountPtr<RenderObjClass> ClientLegoImplClass::Peek_Render_Object(void) const
{
	return RenderObject;
}























































RefCountPtr<ClientLegoInterface> ClientLegoImplClass::Find(const LegoBoneNameClass &id) const  // NAME 2 builder [id 1]
{
	if (id.Is_Empty()) {
		return NULL;
	}
	LegoSplitStruct split(Identifier, id);
	FAIL_IF(split.Is_Invalid()) return NULL;
	std::hash_map<std::string, ChildData>::const_iterator child_find = Children.find(split.Name);  // NAME 2 builder: the child's map entry
	if (split.State == 0) {
		if (child_find == Children.end()) {
			return NULL;
		}
		return (*child_find).second.Child;
	}
	if (child_find != Children.end()) {
		return (*child_find).second.Child->Find(id);
	}
	std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::const_iterator orphan_find = Orphans.find(split.Name);  // NAME 2 builder: the orphans' map entry
	if (orphan_find == Orphans.end()) {
		return NULL;
	}
	const std::vector<RefCountPtr<ClientLegoInterface> > &legos = (*orphan_find).second->Legos;  // NAME 2 builder [legos 2]
	for (std::vector<RefCountPtr<ClientLegoInterface> >::const_iterator lego = legos.begin(); lego != legos.end(); ++lego) {  // NAME 2 builder [lego 2]
		const LegoBoneNameClass &lego_id = (*lego)->Get_Bone_Name();  // NAME 2 builder
		if (lego_id == id) {
			return *lego;
		}
	}
	return NULL;
}




























// Exact with the knob's bone index through Get_Bone_Index() (the inline call after the last Get_Transform return keeps its Matrix3D's ??_H call): the test is two named bools and their || in a third (the client's sete pair); attempts.py show 0x72B000
Matrix3D ClientLegoImplClass::Get_Lego_Transform(const LegoBoneNameClass &id) const  // NAME 2 builder [id 1]
{
	if (id.Is_Empty()) {
		FAIL_IF(!RenderObject) return Matrix3D::Identity;
		return RenderObject->Get_Transform();
	}
	LegoSplitStruct split(Identifier, id);



	FAIL_IF(split.Is_Invalid()) {
		FAIL_IF(!RenderObject) return Matrix3D::Identity;
		return RenderObject->Get_Transform();
	}
	std::hash_map<std::string, ChildData>::const_iterator child_find = Children.find(split.Name);  // NAME 2 builder: the child's map entry
	bool is_self = split.State == 0; bool no_child = child_find == Children.end(); bool here = is_self || no_child; if (here) {












		FAIL_IF(!RenderObject) return Matrix3D::Identity;
		if (!BoneMap) {
			return RenderObject->Get_Transform();
		}
		RefCountPtr<LegoKnobClass> knob = BoneMap->Find_Knob(split.Name);	// NAME 2 builder
		if (!knob) {
			return RenderObject->Get_Bone_Transform(split.Name.c_str());
		}
		return RenderObject->Get_Bone_Transform(knob->Get_Bone_Index());
	}
	return (*child_find).second.Child->Get_Lego_Transform(id);
}












// 0x72B7F0
void ClientLegoImplClass::Add(const RefCountPtr<ClientLegoInterface> &lego)  // NAME 2 builder [lego 2]
{
	LegoSplitStruct split(Identifier, lego->Get_Bone_Name());  // NAME 2 builder
	FAIL_IF(split.Is_Invalid()) return;
	std::hash_map<std::string, ChildData>::iterator child_find = Children.find(split.Name);  // NAME 2 builder: the child's map entry
	if (split.State == 0) {
		if (child_find != Children.end()) {
			ChildData &record = (*child_find).second;  // NAME 2 builder: the child record found
			std::vector<RefCountPtr<ClientLegoInterface> > legos;  // NAME 2 builder [legos 2]
			record.Child->Detach_All(legos);
			if (record.Knob) {
				Detach_Child(record.Child, RenderObject, record.Knob);
			}
			record.Child = lego;
			if (record.Knob) {
				Attach_Child(lego, RenderObject, record.Knob);
				Update_Radius();
			}
			std::vector<RefCountPtr<ClientLegoInterface> >::iterator it = legos.begin();  // NAME 2 builder: the detached entries stepped at 0x72B950
			if (it != legos.end()) do {
				lego->Add(*it);
			} while (++it != legos.end());
			return;
		}
		ChildData child;  // NAME 2 builder: the child record
		child.Child = lego;
		if (BoneMap) {
			child.Knob = BoneMap->Find_Knob(split.Name);
		}
		Children[split.Name] = child;
		if (child.Knob) {
			Attach_Child(lego, RenderObject, child.Knob);
			Update_Radius();
		}
		const std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator &orphan_find = Orphans.find(split.Name);  // NAME 2 builder: the orphans' map entry
		const std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator &last = Orphans.end();  // NAME 2 builder: the end test after find at 0x72BB0A
		if (orphan_find == last) {
			return;
		}
		RefCountPtr<ChildOrphanData> child_orphan_data = (*orphan_find).second;  // NAME 5 assert: the client's '!child_orphan_data'




























		FAIL_IF(!child_orphan_data) return;
		Orphans.erase(orphan_find);
		std::vector<RefCountPtr<ClientLegoInterface> >::iterator it = child_orphan_data->Legos.begin();  // NAME 2 builder: the orphan entries stepped at 0x72BC03
		if (it != child_orphan_data->Legos.end()) do {
			lego->Add(*it);
		} while (++it != child_orphan_data->Legos.end());
		return;
	}
	if (child_find != Children.end()) {
		RefCountPtr<ClientLegoInterface> child = (*child_find).second.Child;  // NAME 2 builder [child 2]
		child->Add(lego);
		return;
	}
	const std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator &orphan_find = Orphans.find(split.Name);  // NAME 2 builder: the orphans' map entry
	RefCountPtr<ChildOrphanData> data;  // NAME 2 builder: the knob's orphan data
	const std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator &last = Orphans.end();  // NAME 2 builder: the end test at 0x72BD13
	if (orphan_find != last) {
		data = (*orphan_find).second;
	} else {
		data = Create_NEW(new ChildOrphanData);
		Orphans[split.Name] = data;
	}
	data->Legos.push_back(lego);
}






















RefCountPtr<ClientLegoInterface> ClientLegoImplClass::Remove(const LegoBoneNameClass &id)  // NAME 2 builder [id 1]
{
	LegoSplitStruct split(Identifier, id);
	FAIL_IF(split.Is_Invalid()) return NULL;
	std::hash_map<std::string, ChildData>::iterator child_find = Children.find(split.Name);  // NAME 2 builder: the child's map entry
	if (split.State == 0) {
		if (child_find == Children.end()) {
			return NULL;
		}
		ChildData &record = (*child_find).second;  // NAME 2 builder: the child record found
		RefCountPtr<ClientLegoInterface> child = record.Child;  // NAME 2 builder [child 2]
		RefCountPtr<LegoKnobClass> knob = record.Knob;
		RefCountPtr<ChildOrphanData> orphan_data = Create_NEW(new ChildOrphanData);  // NAME 2 builder: the new orphan data
		std::vector<RefCountPtr<ClientLegoInterface> > &legos = orphan_data->Legos;  // NAME 2 builder [legos 2]
		child->Detach_All(legos);
		if (!legos.empty()) {
			Orphans[split.Name] = orphan_data;
		}
		if (knob) {
			Detach_Child(child, RenderObject, knob);
			Update_Radius();
		}
		Children.erase(child_find);
		return child;
	}
	if (child_find != Children.end()) {
		return (*child_find).second.Child->Remove(id);
	}
	std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator orphan_find = Orphans.find(split.Name);  // NAME 2 builder: the orphans' map entry
	if (orphan_find == Orphans.end()) {
		return NULL;
	}
	RefCountPtr<ChildOrphanData> data = (*orphan_find).second;  // NAME 2 builder: the knob's orphan data
	std::vector<RefCountPtr<ClientLegoInterface> > &legos = data->Legos;  // NAME 2 builder [legos 2]
	for (std::vector<RefCountPtr<ClientLegoInterface> >::iterator it = legos.begin(); it != legos.end(); ++it) {  // NAME 2 builder [it 1]
		RefCountPtr<ClientLegoInterface> lego = *it; const LegoBoneNameClass &lego_id = lego->Get_Bone_Name();  // NAME 2 builder [lego 2, lego_id 2]
		if (lego_id == id) {
			legos.erase(it);
			if (legos.empty()) Orphans.erase(orphan_find);
			return lego;
		}
	}
	return NULL;
}
void ClientLegoImplClass::Detach_All(std::vector<RefCountPtr<ClientLegoInterface> > &legos)  // NAME 2 builder [legos 2]
{
	for (std::hash_map<std::string, ChildData>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: iterates the children
		ChildData &child = (*it).second;  // NAME 2 builder: the child record
		child.Child->Detach_All(legos);
		if (child.Knob) {
			Detach_Child(child.Child, RenderObject, child.Knob);
		}
		legos.push_back(child.Child);
	}
	Children.clear();
	for (std::hash_map<std::string, RefCountPtr<ChildOrphanData> >::iterator orphan = Orphans.begin(); orphan != Orphans.end(); ++orphan) {  // NAME 2 builder: iterates the orphans
		std::vector<RefCountPtr<ClientLegoInterface> > &orphan_legos = (*orphan).second->Legos;  // NAME 2 builder [orphan_legos 2]
		for (std::vector<RefCountPtr<ClientLegoInterface> >::iterator lego = orphan_legos.begin(); lego != orphan_legos.end(); ++lego) {  // NAME 2 builder [lego 2]
			legos.push_back(*lego);
		}
	}
	Orphans.clear();
	Update_Radius();
}























































void ClientLegoImplClass::Set_Parent(LegoParentClass *parent)
{
	G_ASSERT(parent);


	G_ASSERT(!Parent);
	Parent = parent;
}



void ClientLegoImplClass::Clear_Parent(void)
{
	G_ASSERT(Parent);
	Parent = NULL;
}

void ClientLegoImplClass::On_Radius_Changed(void)
{
	if (Parent) {
		Parent->On_Child_Radius_Changed(Get_Bone_Name());
	}
}

const Matrix3D &ClientLegoImplClass::Get_Transform(void) const
{
	return Transform;
}

void ClientLegoImplClass::Unknown_3C(const std::string &data)
{
}




void ClientLegoImplClass::Update_Radius(void)
{
	FAIL_IF(!BoneMap) {
		if (Radius != 0.0f) {
			Radius = 0.0f;
			On_Radius_Changed();
		}
		return;
	}
	float min_radius = BoneMap->Radius;
	float radius = 0.0f;
	if (!RenderObject) {
		Radius = min_radius;
		On_Radius_Changed();
		return;
	}
	for (std::hash_map<std::string, ChildData>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: iterates the children
		ChildData &child = (*it).second;  // NAME 2 builder: the child record
		if (child.Knob) {
			Matrix3D bone_tm = RenderObject->Get_Bone_Transform((*it).first.c_str());
			Vector3 bone = bone_tm.Get_Translation();
			float dist = (RenderObject->Get_Position() - bone).Length();
			float reach = child.Child->Get_Radius() + dist;
			if (reach > radius) {
				radius = reach;
			}
		}
	}
	Radius = min_radius > radius ? min_radius : radius;
	On_Radius_Changed();
}















// 0x72CE40
void ClientLegoImplClass::On_Child_Transform_Changed(const LegoBoneNameClass &id)  // NAME 5 thunk probable [id 1]; was Child_Moved
{
	LegoSplitStruct split(Identifier, id);
	FAIL_IF(split.Is_Invalid()) return;
	std::hash_map<std::string, ChildData>::iterator child_find = Children.find(split.Name);  // NAME 5 assert: the client's 'child_find == Children.end()'

	FAIL_IF(child_find == Children.end()) return;

	ChildData &entry = (*child_find).second;  // NAME 2 builder: the child record found
	const RefCountPtr<ClientLegoInterface> &child = entry.Child;  // NAME 2 builder [child 2]

	FAIL_IF(!child) return;

	const RefCountPtr<LegoKnobClass> &knob = entry.Knob;
	FAIL_IF(!knob) return;
	int bone = knob->Get_Bone_Index();	// NAME 2 builder
	RenderObject->Release_Bone(bone);
	RenderObject->Capture_Bone(bone);
	RenderObject->Control_Bone(bone, child->Get_Transform());
}

void ClientLegoImplClass::On_Child_Radius_Changed(const LegoBoneNameClass &)  // NAME 5 thunk probable; was Child_Changed
{
	Update_Radius();
}





// 0x72D0E0
void ClientLegoImplClass::Attach_Child(const RefCountPtr<ClientLegoInterface> &child, const RefCountPtr<RenderObjClass> &render_object, const RefCountPtr<LegoKnobClass> &knob)  // NAME 2 builder [child 2, render_object 2, knob 2]
{
	FAIL_IF(!child) return;
	FAIL_IF(!knob) return;
	child->Unknown_18(Unknown65);
	if (!render_object) return;
	int bone = knob->Get_Bone_Index();	// NAME 2 builder
	render_object->Capture_Bone(bone);
	render_object->Control_Bone(bone, child->Get_Transform());
	RefCountPtr<RenderObjClass> child_object = child->Peek_Render_Object();  // NAME 2 builder
	if (child_object) {
		render_object->Add_Sub_Object_To_Bone(child_object.Peek(), knob->BoneName.c_str());
		child->Set_Parent(this);
	}
}
















// 0x72D2A0
void ClientLegoImplClass::Detach_Child(const RefCountPtr<ClientLegoInterface> &child, const RefCountPtr<RenderObjClass> &render_object, const RefCountPtr<LegoKnobClass> &knob)  // NAME 2 builder [child 2, render_object 2, knob 2]
{
	FAIL_IF(!child) return;
	FAIL_IF(!knob) return;
	if (render_object) {
		int bone_index = knob->Get_Bone_Index();	// NAME 2 builder
		render_object->Release_Bone(bone_index);
		render_object->Remove_Sub_Object(child.Peek()->Peek_Render_Object().Peek());
		child->Clear_Parent();
	}
}

RefCountPtr<LegoBoneMapClass> ClientLegoImplClass::Get_Bone_Map(int asset_id)
{
	std::hash_map<int, RefCountPtr<LegoBoneMapClass> >::const_iterator it = _Global_Bone_Maps.find(asset_id);
	if (it != _Global_Bone_Maps.end()) {
		return (*it).second;
	}
	RefCountPtr<LegoBoneMapClass> bone_map = Create_NEW(new LegoBoneMapClass(asset_id));
	_Global_Bone_Maps[asset_id] = bone_map;
	return bone_map;
}















LegoBoneMapClass::LegoBoneMapClass(int asset_id) :
	Radius(0.0f)
{
	char base[16];
	sprintf(base, "BASE-%d", asset_id);
	FAIL_IF(!_CBASSET_INI) {
	} else {
		INIClass *ini = _CBASSET_INI;
		Radius = ini->Get_Float(base, "Radius", 1.0f);
		Radius += ini->Get_Float(base, "RadiusAdjust", 0.0f);
		int mount = 0;
		char section[32];
		_snprintf(section, sizeof(section), "%s/Mount%02d", base, mount);
		while (ini->Section_Present(section)) {
			StringClass bone_name_string;
			ini->Get_String(bone_name_string, section, "BoneName");






			FAIL_IF(!bone_name_string.Peek_Buffer()) break;
			std::string bone_name = bone_name_string.Peek_Buffer();
			int bone_index = ini->Get_Int(section, "BoneIndex", -1);




			FAIL_IF(bone_index <= 0) return;
			RefCountPtr<LegoKnobClass> knob = Create_NEW(new LegoKnobClass(bone_name, bone_index));
			Knobs[bone_name] = knob;
			_snprintf(section, sizeof(section), "%s/Mount%02d", base, ++mount);
		}
	}
}

LegoBoneMapClass::~LegoBoneMapClass(void)
{
	Knobs.clear();
}

RefCountPtr<LegoKnobClass> LegoBoneMapClass::Find_Knob(const std::string &bone_name)
{
	KnobMapType::iterator it = Knobs.find(bone_name);	// NAME 2 builder: entry for the given bone
	if (it == Knobs.end()) {
		return NULL;
	}
	return (*it).second;
}

LegoKnobClass::LegoKnobClass(std::string bone_name, int bone_index) :
	BoneName(bone_name),
	BoneIndex(bone_index)
{
}

LegoKnobClass::~LegoKnobClass(void)
{
}
/*
**	Reconstruction notes
**
**	client.exe: the window 0x729BF0-0x72DC10 (asserts on lines 69-809), then the containers'
**	instances (0x72E090-0x731F20). Every function of the window is written; exact: the bone maps'
**	Init / Shutdown, Create, the constructor and destructor, the small virtuals, Detach_All, the
**	parent links, Get_Bone_Map, the bone map's constructor, destructor and Find_Knob, the knob's
**	constructor, Init, Update_Radius. MessageCount but not byte-exact yet (attempts.csv):
**	Find, Get_Lego_Transform, Add, Remove, On_Child_Transform_Changed, Attach and Detach.
**	Get_Bone_Map is exact with a const_iterator for its find (H12's lever). The knob's constructor 0x72DE40 and the bone map's Find_Knob 0x72DDA0
**	follow the window, exact. Not here: lego_identifier.cpp's split 0x844ED0 / 0x8451A0.
**	* The bone map's constructor 0x72D5F0 is exact or 2 rows off (order) with the same source,
**	  depending on what else the file holds (the inline budget's file state): re-check it after
**	  any change here. Under D165's FAIL_IF (the && form) the bone-name FAIL_IF ends the loop with
**	  'break' (same effect: nothing follows the loop): with 'return' the loop's exit jumps to the later of
**	  the two merged 'mov eax, edi; jmp' tails, the client to the first (FI1, 2026-10-31).
**	* _Global_Bone_Maps and _CBASSET_INI are file statics: the bone map's constructor names
**	  _CBASSET_INI unqualified in its assert.
**	* New children go through the children table's operator[] (0x72C040 / 0x72EBA0 / 0x730C10):
**	  sgistl's insert_unique_noresize does not compile in VC6 (C2899).
**	* Init's first knob test is `0 != child.Knob` (ref_ptr.h's template operator!=: the client's
**	  setne / test); a plain `if (child.Knob)` leaves the loop's registers swapped.
**	* Update_Radius: the bone's matrix is copied into a Matrix3D local (the client's frame 0x60 and
**	  its int-move copies of the translation), the result a min_radius > radius ternary (FPU copy).
**	* MessageCount by builder H17 (2026-10-27).
**	* F6 (2026-10-27): E&B's ref_ptr.h has no G_ASSERT in RefCountPtr(DummyPtrType *) (importer.py's
**	  PATCHES, wwlib/ref_ptr.h): with it every `return NULL` spent the caller's inline budget on an
**	  expansion that folds away, and Find 0x72ABB0 called the split's string destructor at its last
**	  returns. Remove is Add's flat shape (the State==0 block returns, then a plain if, the orphan code
**	  at function scope: the client's frame 0x84 and slots), with the orphan data's vector through a
**	  reference in the State==0 branch and the ChildData through a reference (lea esi/add eax,0x14).
*/




