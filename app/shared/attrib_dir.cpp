// Earth & Beyond client (reconstruction): app\shared\attrib_dir.cpp. Notes at the end of the file.
#define ENABLE_WWPROFILE
#include <ctype.h>
#include <algorithm>
#include "..\shared\g_assert.h"
#include "attrib_dir.h"
#include "wwprofile.h"































































AttributeDirectory::AttributeDirectory()
{
}








































// The map's iterator declared before the loop and assigned from begin() (registers and frame as the client, as 0x677410)
AttributeDirectory::~AttributeDirectory()
{
	AttributeMap::iterator it;
	for (it = Attributes.begin(); it != Attributes.end(); ++it) {
		delete (*it).second;
	}
	Attributes.clear();
}









































































// DEAD in retail: no linked caller reaches this function (callcount, 2026-12-05).
bool AttributeDirectory::Attach_Mod(const char *name, AttributeDirectory::Mod *mod)
{
	WWPROFILE("AttribDir::Attach_Mod");
	FAIL_IF(!name || !mod) return false;
	AttributeInfo *info = Get_Info(name);
	return info->Attach_Mod(mod);
}






bool AttributeDirectory::Detach_Mod(const char *name, AttributeDirectory::Mod *mod)
{
	WWPROFILE("AttribDir::Detach_Mod");
	FAIL_IF(!name || !mod) return false;
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return false;
	}
	return info->Detach_Mod(mod);
}







// Exact with AttributeInfo::Detach_Mod inlined (its find, Advance, erase and Recalculate called) and the handle's Lock_Next (the inline budget: the FAIL_IF's copy calls operator=; TK2)
AttributeDirectory::ModIterator AttributeDirectory::Detach_Mod(AttributeDirectory::ModIterator &iter)
{
	WWPROFILE("AttribDir::Detach_Mod");
	FAIL_IF(iter.Is_Done()) return iter;
	AttributeInfo *info = Find_Info(iter.Get_Name());
	if (info == 0) {
		return iter;
	}
	AttributeDirectory::Mod *mod = iter.Get_Mod();  // NAME 2 builder
	AttributeDirectory::ModIterator next(iter);  // NAME 2 builder
	next.Lock_Next();
	info->Detach_Mod(mod);
	next.Iterator->Unlock();
	return next;
}




















bool AttributeDirectory::Attach_Callback(const char *name, AttributeDirectory::Callback *cb)
{
	WWPROFILE("AttribDir::Attach_Callback");
	FAIL_IF(!name || !cb) return false;
	return Get_Info(name)->Attach_Callback(cb);
}




// The inlined Advance is the client's with its loop written as a while (active_iterators.h; HL1, 2026-10-29)
bool AttributeDirectory::Detach_Callback(const char *name, AttributeDirectory::Callback *cb)
{
	WWPROFILE("AttribDir::Detach_Callback");
	FAIL_IF(!name || !cb) return false;
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return false;
	}
	return info->Detach_Callback(cb);
}





bool AttributeDirectory::Attach_Update(const char *src, const char *dst)
{
	WWPROFILE("AttribDir::Attach_Update");
	FAIL_IF(!src|| !dst) return false;
	AttributeInfo *src_info = Get_Info(src);
	AttributeInfo *dst_info = Get_Info(dst);
	return src_info->Attach_Update(dst_info);
}







bool AttributeDirectory::Detach_Update(const char *src, const char *dst)
{
	WWPROFILE("AttribDir::Detach_Update");
	FAIL_IF(!src || !dst) return false;
	AttributeInfo *src_info = Find_Info(src);
	AttributeInfo *dst_info = Find_Info(dst);
	if (src_info == 0 || dst_info == 0) {
		return false;
	}
	return src_info->Detach_Update(dst_info);
}







// The result set in each branch: the client's bl (a returned int converted, or a flag set false first, tests eax or clears bl early; TK2)
bool AttributeDirectory::Recalculate(const char *name)
{
	WWPROFILE("AttribDir::Recalculate");
	FAIL_IF(!name) return false;
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return false;
	}
	bool result;
	if (info->Recalculate()) {
		result = true;
	} else {
		result = false;
	}
	return result;
}

float AttributeDirectory::Get_Value(const char *name) const
{
	WWPROFILE("AttribDir::Get_Value");
	FAIL_IF(!name) return 0;
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return 0;
	}
	return info->Value;
}




float AttributeDirectory::Get_Base(const char *name) const
{
	WWPROFILE("AttribDir::Get_Base");
	FAIL_IF(!name) return 0;
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return 0;
	}
	return info->Get_Base();
}




AttribShadowClass AttributeDirectory::Get_Shadow(const char *name)
{
	WWPROFILE("AttribDir::Get_Shadow");
	FAIL_IF(!name) return AttribShadowClass();
	return AttribShadowClass(Get_Info(name));
}

AttribIterator AttributeDirectory::Get_Attributes()
{
	return AttribIterator(Attributes.begin(), Attributes.end());
}



































AttributeInfo *AttributeDirectory::Get_Info(const char *name)
{
	std::string key = Make_Key(name);
	AttributeMap::iterator find = Attributes.find(key);
	if (find == Attributes.end()) {
		AttributeInfo *info = new AttributeInfo(name);
		find = Attributes.insert(std::make_pair(std::string(key), info)).first;
	}
	return (*find).second;
}








































AttributeInfo *AttributeDirectory::Find_Info(const char *name)
{
	std::string key = Make_Key(name);
	AttributeMap::iterator find = Attributes.find(key);
	if (find == Attributes.end()) {
		return 0;
	}
	return (*find).second;
}




AttributeInfo *AttributeDirectory::Find_Info(const char *name) const
{
	std::string key = Make_Key(name);
	AttributeMap::const_iterator find = Attributes.find(key);
	if (find == Attributes.end()) {
		return 0;
	}
	return (*find).second;
}

std::string AttributeDirectory::Make_Key(const char *name) const
{
	std::string key(name);
	for (std::string::iterator it = key.begin(); it != key.end(); ++it) {
		*it = toupper(*it);
	}
	return key;
}

AttributeInfo::AttributeInfo(const char *name) : Name(name), Updates(100), Value(0)
{
}

// Exact with Invalidate's loop written as a while (active_iterators.h; HL1, 2026-10-29)
AttributeInfo::~AttributeInfo()
{
	ActiveModIterators.Invalidate();
	ActiveCallbackIterators.Invalidate();
}

// 0x4D6820 and its inline copy in 0x4D4810 select the upper limit by reference before copying the result.
bool AttributeInfo::Attach_Mod(AttributeDirectory::Mod *mod)  // NAME 2 builder [mod 2]
{
	Mods.push_front(mod);
	Apply_Mod(mod);
	const float old_value = Value;  // NAME 2 builder [old_value, value, adjustment]: as in Recalculate and Compute_Value
	float value = Get_Base();
	const float adjustment = value * Sums.Percent / 100.0f + Sums.Add;
	value += adjustment;
	value = std::_cpp_max(Sums.Min, value);
	const float &bound = value < Sums.Max ? value : Sums.Max;  // NAME 2 builder [bound]: the selected upper bound
	value = bound;
	if (old_value != value) {
		Value = value;
		Notify();
	}
	return true;
}

bool AttributeInfo::Detach_Mod(AttributeDirectory::Mod *mod)  // NAME 2 builder [mod 2]
{
	ModList::iterator it = std::find(Mods.begin(), Mods.end(), mod);
	if (it == Mods.end()) {
		return false;
	}
	ActiveModIterators.Erasing(it);
	Mods.erase(it);
	Recalculate();
	return true;
}

bool AttributeInfo::Attach_Callback(AttributeDirectory::Callback *cb)  // NAME 2 builder [cb 2]
{
	Callbacks.push_front(cb);
	return true;
}

bool AttributeInfo::Detach_Callback(AttributeDirectory::Callback *cb)  // NAME 2 builder [cb 2]
{
	CallbackList::iterator it = std::find(Callbacks.begin(), Callbacks.end(), cb);
	if (it == Callbacks.end()) {
		return false;
	}
	ActiveCallbackIterators.Erasing(it);
	Callbacks.erase(it);
	return true;
}

bool AttributeInfo::Attach_Update(AttributeInfo *dst)
{
	Updates[dst]++;
	return true;
}

bool AttributeInfo::Detach_Update(AttributeInfo *dst)
{
	std::hash_map<AttributeInfo *, int, AttributeInfoHash>::iterator it = Updates.find(dst);
	if (it == Updates.end()) {
		return false;
	}
	(*it).second--;
	if ((*it).second == 0) {
		Updates.erase(it);
	}
	return true;
}








void AttributeInfo::Apply_Mod(AttributeDirectory::Mod *mod)
{
	switch (mod->Get_Type()) {
		case 0:
			Sums.BaseMin = std::_cpp_max(Sums.BaseMin, mod->Get_Value());
			break;
		case 1:
			Sums.BaseMax = std::_cpp_min(Sums.BaseMax, mod->Get_Value());
			break;
		case 2:
			Sums.Add += mod->Get_Value();
			break;
		case 3:
			Sums.Percent += mod->Get_Value();
			break;
		case 4:
			Sums.Min = std::_cpp_max(Sums.Min, mod->Get_Value());
			break;
		case 5:
			Sums.Max = std::_cpp_min(Sums.Max, mod->Get_Value());
			break;
		default:
			G_ASSERT(!"AttributeInfo::Apply_Mod - Bad mod type!");
			break;
	}
}
































float AttributeInfo::Get_Base()
{
	float base = 0.0f;  // NAME 2 builder: attribute base before modifiers
	base = std::_cpp_max(Sums.BaseMin, base);
	base = std::_cpp_min(Sums.BaseMax, base);
	return base;
}













float AttributeInfo::Compute_Value()
{
	float value = Get_Base();  // NAME 2 builder: clamped attribute value
	const float adjustment = value * Sums.Percent / 100.0f + Sums.Add;  // NAME 2 builder: percentage and flat modifiers
	value += adjustment;
	value = std::_cpp_max(Sums.Min, value);
	value = std::_cpp_min(Sums.Max, value);
	return value;
}

int AttributeInfo::Recalculate()
{
	Sums = AttribModValuesStruct();
	for (ModList::iterator it = Mods.begin(); it != Mods.end(); ++it) {
		Apply_Mod(*it);
	}
	float old_value = Value;  // NAME 2 builder: value before recomputing
	float value = Compute_Value();  // NAME 2 builder: value after all modifiers
	if (old_value != value) {
		Value = value;
		Notify();
		return 1;
	}
	return false;
}






// 0x4D71D0 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it (its one apparent reference is a call operand whose bytes equal Value_Changed's thunk).
void AttributeInfo::Notify()
{
	float value = Value;
	for (CallbackList::iterator it = Callbacks.begin(); it != Callbacks.end(); ) {
		AttributeDirectory::Callback *cb = *it;  // NAME 2 builder
		++it;
		ActiveCallbackIterators.Push(&it);
		cb->Value_Changed(Name.c_str(), value);
		bool ok = ActiveCallbackIterators.Pop();
		G_ASSERT(ok);
	}
	for (std::hash_map<AttributeInfo *, int, AttributeInfoHash>::iterator u = Updates.begin(); u != Updates.end(); ++u) {  // NAME 2 builder
		(*u).first->Recalculate();
	}
}



































AttribModValuesStruct::AttribModValuesStruct() : BaseMin(MIN_FLOAT), BaseMax(MAX_FLOAT), Add(0), Percent(0), Min(MIN_FLOAT), Max(MAX_FLOAT)
{
}

AttribShadowClass::AttribShadowClass() : Info(0)
{
}

AttribShadowClass::AttribShadowClass(AttributeInfo *info) : Info(info)
{
}

float AttribShadowClass::Get_Value()
{
	FAIL_IF(!Info) return 0;
	return Info->Value;
}

float AttribShadowClass::Get_Base()
{
	FAIL_IF(!Info) return 0;
	return Info->Get_Base();
}






















AttribModValueClass::AttribModValueClass(int type, float value, void *owner) : Type(type), Value(value), Owner(owner)
{
}

int AttribModValueClass::Get_Type() { return Type; }  // NAME 2 builder
float AttribModValueClass::Get_Value() { return Value; }  // NAME 2 builder
void *AttribModValueClass::Get_Owner() { return Owner; }  // NAME 2 builder

AttribIterator::AttribIterator(AttributeDirectory::AttributeMap::iterator cur, AttributeDirectory::AttributeMap::iterator end) : Cur(cur), End(end)
{
}

const char *AttribIterator::Get_Name()
{
	return (*Cur).first.c_str();
}

float AttribIterator::Get_Value()
{
	return (*Cur).second->Value;
}











AttributeDirectory::ModIterator AttributeDirectory::Get_All_Mods()
{
	return AttributeDirectory::ModIterator(new AttribDirModIteratorClass(this));
}


























































AttributeDirectory::ModIterator AttributeDirectory::Get_Mods(const char *name)
{
	FAIL_IF(!name) return AttributeDirectory::ModIterator();
	AttributeInfo *info = Find_Info(name);
	if (info == 0) {
		return AttributeDirectory::ModIterator();
	}
	return AttributeDirectory::ModIterator(new AttribInfoModIteratorClass(info));
}























AttributeDirectory::ModIterator::ModIterator() : Iterator(0)
{
}


















AttributeDirectory::ModIterator::ModIterator(AttribModIteratorClass *iterator) : Iterator(iterator)
{
}

AttributeDirectory::ModIterator::ModIterator(const AttributeDirectory::ModIterator &src) : Iterator(0)
{
	*this = src;
}

AttributeDirectory::ModIterator::~ModIterator()
{
	delete Iterator;
	Iterator = 0;
}

AttributeDirectory::ModIterator &AttributeDirectory::ModIterator::operator=(const AttributeDirectory::ModIterator &src)	// 0x4D7D50 (the client's own, out of line)  // NAME 2 builder [src 2]
{
	if (&src != this) {
		delete Iterator;
		Iterator = src.Iterator ? src.Iterator->Clone() : 0;
	}
	return *this;
}

AttributeDirectory::Mod *AttributeDirectory::ModIterator::Get_Mod()
{
	return Iterator ? Iterator->Get_Mod() : 0;
}

const char *AttributeDirectory::ModIterator::Get_Name()
{
	return Iterator ? Iterator->Get_Name() : 0;
}

bool AttributeDirectory::ModIterator::Is_Done()  // NAME 2 builder
{
	return Iterator ? Iterator->Is_Done() : true;
}

void AttributeDirectory::ModIterator::Next()
{
	if (Iterator) {
		Iterator->Next();
	}
}

AttribInfoModIteratorClass::AttribInfoModIteratorClass(AttributeInfo *info) : Cur(info->Mods.begin()), End(info->Mods.end()), Info(info) {}

void AttribInfoModIteratorClass::Lock_Next()
{
	++Cur;
	Info->ActiveModIterators.Push(&Cur);
}

void AttribInfoModIteratorClass::Unlock()
{
	bool ok = Info->ActiveModIterators.Pop();  // NAME 2 builder
	G_ASSERT(ok);
}






















AttribDirModIteratorClass::AttribDirModIteratorClass(AttributeDirectory *dir) : MapCur(dir->Attributes.begin()), MapEnd(dir->Attributes.end())
{
	Skip_Empty();
}

void AttribDirModIteratorClass::Next()  // NAME 2 builder
{
	if (++ModCur == ModEnd) {
		if (++MapCur != MapEnd) {
			Skip_Empty();
		}
	}
}


void AttribDirModIteratorClass::Skip_Empty()
{
	while (MapCur != MapEnd) {
		ModCur = (*MapCur).second->Mods.begin();
		ModEnd = (*MapCur).second->Mods.end();
		if (ModCur != ModEnd) {
			return;
		}
		++MapCur;
	}
}


void AttribDirModIteratorClass::Lock_Next()
{
	FAIL_IF(MapCur == MapEnd) return;
	++ModCur;
	(*MapCur).second->ActiveModIterators.Push(&ModCur);
}











void AttribDirModIteratorClass::Unlock()
{
	FAIL_IF(MapCur == MapEnd) return;


	bool ok = (*MapCur).second->ActiveModIterators.Pop();

	G_ASSERT(ok);
	if (ModCur == ModEnd) {
		if (++MapCur != MapEnd) {
			Skip_Empty();
		}
	}
}

#include <string.h>

// The mod types' names (0xB74958: AttributeDirectory::Mod::Get_Type's 0-5, AttributeInfo::Apply_Mod)
static struct {
	int Type;																			// NAME 2: what it holds
	const char *Name;																	// NAME 2: what it holds
} AttribModTypeNames[] = {														// NAME 2: what it holds
	{ 0, "SetBaseMin" },
	{ 1, "SetBaseMax" },
	{ 2, "AddAbsolute" },
	{ 3, "AddPercent" },
	{ 4, "SetFinalMin" },
	{ 5, "SetFinalMax" },
};

// 0x4D8870 (no caller): the type's name, 'Unknown' when it has none
char *Attrib_Mod_Type_To_String(char *buf, int size, const int &type)	// NAME 2: what it does (the shape of aux_roots.h's Value_To_String)
{
	const char *name = "Unknown";
	for (int i = 0; i < (int)(sizeof(AttribModTypeNames) / sizeof(AttribModTypeNames[0])); i++) {
		if (AttribModTypeNames[i].Type == type) {
			name = AttribModTypeNames[i].Name;
			break;
		}
	}
	strncpy(buf, name, size);
	return buf;
}

// 0x4D88E0 (no caller): the named type, case ignored
bool Attrib_Mod_Type_From_String(const char *text, int *type)				// NAME 2: what it does (the shape of aux_roots.h's String_To_Value)
{
	for (int i = 0; i < (int)(sizeof(AttribModTypeNames) / sizeof(AttribModTypeNames[0])); i++) {
		if (stricmp(AttribModTypeNames[i].Name, text) == 0) {
			*type = AttribModTypeNames[i].Type;
			return true;
		}
	}
	return false;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4D42C0-0x4D7730 rebuilt here (the object runs to 0x4DAB40, attrib_dir_collective.cpp
**	follows): AttributeDirectory's constructor and destructor, its API on the client's lines 200-371 (D25; the
**	profile labels 'AttributeDirectory::Attach_Mod' ... are its WWPROFILEs), Get_Info / Find_Info (two copies,
**	0x4D5F10 and 0x4D6070) / Make_Key, AttributeInfo's constructor, destructor and methods (Apply_Mod
**	on line 603, Notify's G_ASSERT(ok) on 700), AttribShadowClass (755 / 761), and the list, vector and
**	hashtable instances; the out-of-line constructors 0x4D74D0 / 0x4D7510 / 0x4D7530 / 0x4D7620 (no
**	caller: defined in this file); the mod iterators: the interface (vtable 0xAEC20C, every slot pure),
**	one attribute's (0xAEC230, Unlock's G_ASSERT(ok) on 990), the directory's (0xAEC1E8, the FAIL_IFs
**	'MapCur == MapEnd' on 1044 / 1061 and G_ASSERT(ok) on 1066), the handle AttributeDirectory::ModIterator
**	(0x4D7C90-0x4D7E00), Get_All_Mods 0x4D77D0, Get_Mods 0x4D7A20 (882) and Detach_Mod by iterator
**	0x4D4BD0 (231); after Unlock, the mod types' name table 0xB74958 and its two lookups 0x4D8870 /
**	0x4D88E0 (no callers; the String_To_Value shape recurs at 0x835D10 and 0x84C560). Unlock pops with pop_back, Notify with erase(end() - 1) (the client's two forms).
**	Forms: -FLT_MAX / FLT_MAX are named consts (the client loads them from 0xAEC1A0 / 0xAEC1A4); min and
**	max use VC6's reference-returning std::_cpp_min / _cpp_max with the bound first (the upper test is
**	written out in AttributeInfo::Attach_Mod). The value is
**	value + (value * Percent * 0.01f + Add) (other spellings fold to value * (Percent * 0.01f + 1));
**	Recalculate saves the old value before calculating (the client loads it first); Make_Key is a
**	member (the client passes this) and Find_Info keeps the key in a named local; the iterator lists'
**	Pop erases end() - 1 (VC6's pop_back has no copy loop); Recalculate returns int.
**	libs/sgistl's insert_unique_noresize needs the explicit specialization at the top (C2899).
**	Uncalled out-of-line copies (defined here, the callers inline them): AttributeDirectory::Get_Attributes 0x4D5BE0, the
**	attribute walk AttribIterator 0x4D7750-0x4D77B0, AttribInfoModIteratorClass's constructor 0x4D7E20.
*/
