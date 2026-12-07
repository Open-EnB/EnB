// Earth & Beyond client (reconstruction): app\shared\attrib_dir_collective.cpp. Notes at the end of the file.
#include <algorithm>
#include "..\shared\g_assert.h"
#include "attrib_dir_collective.h"
#include "unknown_4dfbf0.h"
#include "unknown_4e0700.h"
namespace std { template<> inline void vector<__hashtable_node<pair<std::string const, float > > *, _Bucket_allocator<__hashtable_node<pair<std::string const, float > > * > >::reserve(size_type _N) { if (capacity() < _N) { iterator _S = allocator.allocate(_N, (void *)0); _Ucopy(_First, _Last, _S); _Destroy(_First, _Last); allocator.deallocate(_First, _End - _First); _End = _S + _N; _Last = _S + (_First == 0 ? 0 : _Last - _First); _First = _S; } } }  // Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): VC6's reserve with size() written out, which MemberStruct's constructor 0x4DD240 inlines one level deeper (the B form; control_keys_manager.cpp's device)  // NAME 2 builder [_N 2, _S 2]: VC6 <vector>'s own names
AttribValueFunctionClass::~AttribValueFunctionClass()
{
}






RefCountPtr<AttribValueFunctionClass> AverageValueFunctionClass::Create()
{
	return Create_NEW(new AverageValueFunctionClass);
}












AverageValueFunctionClass::AverageValueFunctionClass() : Dirty(false), Unknown1C(0)
{
}









void AverageValueFunctionClass::Add(float value)
{
	Values.push_back(value);
	Dirty = true;
}

void AverageValueFunctionClass::Remove(float value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), value);
	FAIL_IF(find == Values.end()) return;
	Values.erase(find);
	Dirty = true;
}


void AverageValueFunctionClass::Replace(float old_value, float new_value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), old_value);
	FAIL_IF(find == Values.end()) return;
	*find = new_value;
	Dirty = true;
}











float AverageValueFunctionClass::Calculate()
{
	if (Values.size() == 0) {
		return 0;
	}
	float sum = 0;
	for (std::vector<float>::iterator it = Values.begin(); it != Values.end(); ++it) {
		sum += *it;
	}
	return sum / Values.size();
}

RefCountPtr<AttribValueFunctionClass> MinValueFunctionClass::Create()
{
	return Create_NEW(new MinValueFunctionClass);
}

MinValueFunctionClass::MinValueFunctionClass() : Sorted(true) {}  // NAME 2 builder
MinValueFunctionClass::~MinValueFunctionClass() {}  // NAME 2 builder


void MinValueFunctionClass::Add(float value)
{
	Values.push_back(value);
	Sorted = false;
}

void MinValueFunctionClass::Remove(float value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), value);
	FAIL_IF(find == Values.end()) return;
	Values.erase(find);
}


void MinValueFunctionClass::Replace(float old_value, float new_value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), old_value);
	FAIL_IF(find == Values.end()) return;
	*find = new_value;
	Sorted = false;
}










float MinValueFunctionClass::Calculate()
{
	if (Values.size() == 0) {
		return 0;
	}
	if (!Sorted) {
		std::sort(Values.begin(), Values.end());
	}
	return Values.front();
}

RefCountPtr<AttribValueFunctionClass> MaxValueFunctionClass::Create()
{
	return Create_NEW(new MaxValueFunctionClass);
}

MaxValueFunctionClass::MaxValueFunctionClass() : Sorted(true) {}  // NAME 2 builder
MaxValueFunctionClass::~MaxValueFunctionClass() {}  // NAME 2 builder


void MaxValueFunctionClass::Add(float value)
{
	Values.push_back(value);
	Sorted = false;
}

void MaxValueFunctionClass::Remove(float value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), value);
	FAIL_IF(find == Values.end()) return;
	Values.erase(find);
}


void MaxValueFunctionClass::Replace(float old_value, float new_value)
{
	std::vector<float>::iterator find = std::find(Values.begin(), Values.end(), old_value);
	FAIL_IF(find == Values.end()) return;
	*find = new_value;
	Sorted = false;
}







float MaxValueFunctionClass::Calculate()
{
	if (Values.size() == 0) {
		return 0;
	}
	if (!Sorted) {
		std::sort(Values.begin(), Values.end());
	}
	return Values.back();
}

AttribFunctionModClass::AttribFunctionModClass(const RefCountPtr<AttribValueFunctionClass> &function, int type, void *owner) : ValueFunction(function), Type(type), Owner(owner)
{
	G_ASSERT(ValueFunction);
}






AttribFunctionModClass::~AttribFunctionModClass()
{
	ValueFunction = 0;
}
int AttribFunctionModClass::Get_Type() { return Type; }	// 0x4DBB40  // NAME 2 builder: the base's
float AttribFunctionModClass::Get_Value()
{
	FAIL_IF(!ValueFunction) return 0;
	return ValueFunction->Calculate();
}

void *AttribFunctionModClass::Get_Owner() { return Owner; }	// 0x4DBBA0  // NAME 2 builder: the base's







AttribDirCollective::AttribDirCollective()
{
}


AttribDirCollective::~AttribDirCollective()
{
	FAIL_IF(!Members.empty()) {
		while (!Members.empty()) {
			AttributeDirectory *member = (AttributeDirectory *)(*Members.begin()).first;
			Remove_Member(member);
		}
	}
	for (DestinationMap::iterator it = DestinationAttributes.begin(); it != DestinationAttributes.end(); ++it) {
		DestinationStruct *&destination = (*it).second;
		Detach_Owner_Mods(&Dir, Dir.Get_All_Mods(), this, false);
		delete destination;
	}
	DestinationAttributes.clear();
}











void AttribDirCollective::Add_Destination(const std::string &source, const std::string &destination, const RefCountPtr<AttribValueFunctionClass> &function)
{
	{ DestinationMap::iterator find = DestinationAttributes.find(source);
	FAIL_IF(find != DestinationAttributes.end()) return; }
	DestinationAttributes[source] = new DestinationStruct(destination, function);
	Dir.Attach_Mod(destination.c_str(), new AttribFunctionModClass(function, 0, this));
	MemberMap::iterator it = Members.begin();
	for (; it != Members.end(); ++it) {
		AttributeDirectory *dir = (AttributeDirectory *)(*it).first; MemberStruct *member = (*it).second;
		float value = dir->Get_Value(source.c_str());
		function->Add(value);
		member->Values[source] = value;
		dir->Attach_Callback(source.c_str(), member->Callback);
	}
	for (it = Members.begin(); it != Members.end(); ++it) {
		Link((AttributeDirectory *)(*it).first, destination);
	}
}





























void AttribDirCollective::Add_Member(AttributeDirectory *member)
{
	{ MemberMap::iterator find = Members.find((unsigned int)member);
	FAIL_IF(find != Members.end()) return; }
	MemberCallbackClass *callback = new MemberCallbackClass(*this, member);
	MemberStruct *info = new MemberStruct; Members.size(); Members.size();
	info->Callback = callback;
	Members[(unsigned int)member] = info;
	for (DestinationMap::iterator it = DestinationAttributes.begin(); it != DestinationAttributes.end(); ++it) {
		const std::string &attribute = (*it).first;
		DestinationStruct *destination = (*it).second;
		float value = member->Get_Value(attribute.c_str());
		info->Values[attribute] = value;
		destination->Function->Add(value);
		Dir.Recalculate(destination->Name.c_str());
		member->Attach_Callback(attribute.c_str(), info->Callback);
		Link(member, destination->Name);
	}
}














void AttribDirCollective::Remove_Member(AttributeDirectory *member)
{
	MemberMap::iterator find = Members.find((unsigned int)member);
	FAIL_IF(find == Members.end()) return;
	MemberStruct *info = (*find).second;
	Members.erase(find);
	Detach_Owned_Mods(member);
	for (DestinationMap::iterator it = DestinationAttributes.begin(); it != DestinationAttributes.end(); ++it) {
		const std::string &attribute = (*it).first;
		DestinationStruct *&destination = (*it).second;
		member->Detach_Callback(attribute.c_str(), info->Callback);
		float value = info->Values[attribute];
		destination->Function->Remove(value);
		Dir.Recalculate(destination->Name.c_str());
	}
	delete info->Callback;
	delete info;
}





















void AttribDirCollective::Link(AttributeDirectory *member, const std::string &destination)
{
	Link_Attribute(&Dir, destination, member, destination, 4, this);
	Link_Attribute(&Dir, destination, member, destination, 5, this);
}

void AttribDirCollective::Detach_Owned_Mods(AttributeDirectory *dir)
{
	Detach_Owner_Mods(dir, dir->Get_All_Mods(), this, false);
}

AttribDirCollective::MemberStruct::MemberStruct()
{
}

AttribDirCollective::MemberCallbackClass::MemberCallbackClass(AttribDirCollective &parent, AttributeDirectory *member) : Parent(parent), Member(member)
{
}

void AttribDirCollective::MemberCallbackClass::Value_Changed(const char *name, float value)
{
	DestinationMap::iterator attribute_find = Parent.DestinationAttributes.find(name);
	FAIL_IF(attribute_find == Parent.DestinationAttributes.end()) {
	} else {
		const std::string &attribute = (*attribute_find).first;
		DestinationStruct *&destination = (*attribute_find).second;
		MemberMap::iterator member_find = Parent.Members.find((unsigned int)Member);

		FAIL_IF(member_find == Parent.Members.end()) {
		} else {
			MemberStruct *&info = (*member_find).second;
			float old_member_value = info->Values[attribute];

			FAIL_IF(value == old_member_value) {
			} else {
				info->Values[attribute] = value;
				destination->Function->Replace(old_member_value, value);
				Parent.Dir.Recalculate(destination->Name.c_str());
			}
		}
	}
}

AttribDirCollective::DestinationStruct::DestinationStruct(const std::string &name, const RefCountPtr<AttribValueFunctionClass> &function) : Name(name), Function(function)
{
}

AttribDirCollective::DestinationStruct::~DestinationStruct()
{
}


/*
**	Reconstruction notes
**
**	client.exe 0x4DA7F0-0x4DBBA0 rebuilt here: the three value functions (average 0xAEC2DC, smallest
**	0xAEC2F8, largest 0xAEC314: Create, the out-of-line constructor, Add, Remove and Replace with their
**	FAIL_IFs on the client's lines 54 / 63, 108 / 116, 159 / 167, Calculate) and the function mod
**	(0xAEC330: G_ASSERT(ValueFunction) on 191, Get_Value's FAIL_IF on 206), with the vector, sort and
**	RefCountPtr instances. Calculate sorts without setting Sorted (as the client does). Then the
**	collective, 0x4DBBC0-0x4DCFF0: constructor, destructor (225), Add_Destination (252), Add_Member
**	(299), Remove_Member (332), Link, Detach_Owned_Mods, the member callback (0xAEC344, 390-401) and
**	the tables' instances. Members are keyed by the member AttributeDirectory's address as an unsigned int (the
**	client converts it into a temporary for every find); the loops keep references to the key and the
**	destination (Add_Member: the destination pointer by value; its two dead Members.size() reads send
**	MemberStruct's constructor 0x4DD240 out of line, a D272 device). Link_Attribute 0x4DFBF0 (links a member's bound to Dir) and Detach_Owner_Mods 0x4E0700 are the
**	next two objects': unknown_4dfbf0.cpp and unknown_4e0700.cpp. DestinationStruct's constructor and
**	destructor are defined here, last (0x4DCFF0 / 0x4DD110, after the member callback): the client emits
**	them out of line with no caller, so they are the file's own functions, not inline ones.
*/
