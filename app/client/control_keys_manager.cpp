// Earth & Beyond client (reconstruction): app\Client\control_keys_manager.cpp. Notes at the end of the file.
#include "control_keys_manager.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\inisup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "..\shared\auth_product.h"
#include "..\shared\unknown_8b4560.h"	// 0x8B44E0: _i64toa(value, buffer, 10)
#include "..\input\inpdsp.h"	// 0x42A1A0 / 0x42A410: a key event read from and written to an ini entry

#include "..\input\inpkeys.h"	// 0x42B7E0, the key's text: it takes the kernel's event (its mangled name)

struct ContextEqualStruct  // NAME 2: describes what it does (the SGI documentation's eqstr; strcmp inlined in 0x71ECD0)
{
	bool operator()(const char *a, const char *b) const { return strcmp(a, b) == 0; }
}; struct ContextMapStruct : public std::hash_map<const char *, int, std::hash<const char *>, ContextEqualStruct> {};  // NAME 2: what it holds; an inline layer over the hash_map (implicit constructor): Load_Key_Definitions calls hash_map() 0x71DCE0 out of line only through one
namespace std { template<> inline void vector<__hashtable_node<pair<unsigned int const, ControlKeysManager > > *, _Bucket_allocator<__hashtable_node<pair<unsigned int const, ControlKeysManager > > * > >::reserve(size_type _N) { if (capacity() < _N) { iterator _S = allocator.allocate(_N, (void *)0); _Ucopy(_First, _Last, _S); _Destroy(_First, _Last); allocator.deallocate(_First, _End - _First); _End = _S + _N; _Last = _S + (_First == 0 ? 0 : _Last - _First); _First = _S; } } }  /* Not the client's source: VC6's reserve with size() written out, which _Instances' implicit constructor 0x71D2F0 inlines one level deeper */ namespace std { template<> inline hashtable<pair<unsigned int const, ControlKeysManager >, unsigned int, hash<unsigned int >, select1st<pair<unsigned int const, ControlKeysManager > >, equal_to<unsigned int >, allocator<ControlKeysManager > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<unsigned int const, ControlKeysManager > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } template<> inline hashtable<pair<std::string const, auto_ptr<ControlKeyDefStruct> >, std::string, hash<std::string >, select1st<pair<std::string const, auto_ptr<ControlKeyDefStruct> > >, equal_to<std::string >, allocator<auto_ptr<ControlKeyDefStruct> > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, auto_ptr<ControlKeyDefStruct> > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } template<> inline hashtable<pair<std::string const, KeyIdStruct >, std::string, hash<std::string >, select1st<pair<std::string const, KeyIdStruct > >, equal_to<std::string >, allocator<KeyIdStruct > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, KeyIdStruct > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } template<> inline hashtable<pair<const char * const, int >, const char *, hash<const char *>, select1st<pair<const char * const, int > >, ::ContextEqualStruct, allocator<int > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<const char * const, int > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } }  // device (D302): inline-helper, holds 0x71D0E0, 0x71D2F0, 0x71D8F0, 0x71DCE0, 0x720230; Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): the hashtable constructor flat gives the client's out-of-line hash_map() 0x71D0E0 / 0x71D2F0 / 0x71D8F0 / 0x71DCE0 (reserve's size() inlined: the B form)  // NAME 2 builder [reserve, _S, hashtable, __n_buckets]: the SGI STL hashtable constructor's own names (libs/sgistl)
static std::string _Empty;  // NAME 2: 0xBE7B80, what the accessors return without a definition
class ControlKeysInstancesClass : public std::hash_map<unsigned int, ControlKeysManager> {}; ControlKeysInstancesClass ControlKeysManager::_Instances;  // 0xBE7BE0: its implicit constructor 0x71D2F0 and destructor 0x7198B0 out of line, the guarded atexit stub 0x719880 (a class static member)
unsigned int ControlKeysManager::_NumKeyDefs;
std::vector<KeyMappingStruct> ControlKeysManager::_DefaultPSW;
std::vector<KeyMappingStruct> ControlKeysManager::_DefaultSIM;
std::vector<KeyMappingStruct> ControlKeysManager::DefaultUserKeys;
std::hash_map<std::string, std::auto_ptr<ControlKeyDefStruct> > ControlKeysManager::_KeyDefinitions;
std::hash_map<std::string, KeyIdStruct> ControlKeysManager::_KeyIds;	// NAME 3 agree qwen+sonnet
#include "sclient.h"	// Init reads the ticket's character id (SClient +0x12E8)

































bool ControlKeysManager::Create(SpaceClientClass *client)
{
	FAIL_IF(!client) return false;

	std::hash_map<unsigned int, ControlKeysManager>::iterator manager_it = _Instances.find((unsigned int)client);
	FAIL_IF(manager_it != _Instances.end()) return false;
	ControlKeysManager &manager = _Instances[(unsigned int)client]; manager.Init(client);
	return true;
}





bool ControlKeysManager::Destroy(SpaceClientClass *client)
{
	std::hash_map<unsigned int, ControlKeysManager>::iterator manager_it = _Instances.find((unsigned int)client);
	FAIL_IF(manager_it == _Instances.end()) return false;
	return true;
}

ControlKeysManager *ControlKeysManager::Get(SpaceClientClass *client)
{
	std::hash_map<unsigned int, ControlKeysManager>::iterator manager_it = _Instances.find((unsigned int)client);
	if (manager_it == _Instances.end()) return NULL;
	return &manager_it->second;
}










bool ControlKeysManager::Register_Key(const std::string &module_name, const std::string &key_name, int key_id)
{
	FAIL_IF(!ControlKeysManager::_Does_Key_Exist(key_name)) return false;
	FAIL_IF(key_id == -1) return false;

	KeyIdStruct &key_id_ref = _KeyIds[key_name];



	FAIL_IF(!key_id_ref.ModuleName.empty()) return false;
	key_id_ref.Id = key_id;
	key_id_ref.ModuleName = module_name;
	return true;
}


// 0x71A100: exact once 0x71A190 calls find out of line (it is then called, not inlined)
int ControlKeysManager::Get_Key_Id(SpaceClientClass *client, const std::string &module_name, const ControlKeyValueStruct &key)
{
	ControlKeysManager *keys_manager = Get(client); FAIL_IF(!keys_manager) return -1;
	return Get_Key_Id(keys_manager, module_name, key);
}
// 0x71A190: exact with a const_iterator for find (called out of line, H12's lever) and the module test returning -1
int ControlKeysManager::Get_Key_Id(ControlKeysManager *manager, const std::string &module_name, const ControlKeyValueStruct &key)
{
	FAIL_IF(!manager) return -1;
	ControlKeyValueStruct k(key);
	const std::string &name = manager->Get_Key_Name(k);
	if (name.empty()) return -1;

	std::hash_map<std::string, KeyIdStruct>::const_iterator it = _KeyIds.find(name);
	if (it == _KeyIds.end()) return -1;

	if (it->second.ModuleName != module_name) return -1;
	return it->second.Id;
}





ControlKeysManager::ControlKeysManager() :
	Client(0),
	UserKeysMap(100)
{
}










void ControlKeysManager::Init(SpaceClientClass *sclient)
{
	if (!_NumKeyDefs) {
		G_ASSERT(_DefaultPSW.empty());
		G_ASSERT(_DefaultSIM.empty());
		Load_Key_Definitions();
	} else {
		G_ASSERT(!_DefaultSIM.empty());
		G_ASSERT(!_DefaultPSW.empty());
	}

	FAIL_IF(!sclient) return;
	Client = sclient;
	Unknown_8B44E0(sclient->Ticket.Character_ID, PlayerIdString);
	Load_Keys(&UserKeys, PlayerIdString);
	Build_User_Keys_Map();
	Copy_Keys(&RestoreKeys, UserKeys);
}











void ControlKeysManager::Find_Mappings(std::vector<KeyMappingStruct *> *vector, int context)
{
	FAIL_IF(!vector) return;
	vector->clear();
	for (std::vector<KeyMappingStruct>::iterator it = UserKeys.begin(); it != UserKeys.end(); ++it) {
		if (it->Get_Context() == context) vector->push_back(&*it);
	}
}





KeyMappingStruct *ControlKeysManager::Set_Key(KeyMappingStruct *entry, int set, const ControlKeyStruct &key, bool force)
{
	FAIL_IF((unsigned int)set > NUM_MAPPING_SETS) return NULL;
	if (!key.Key) {
		entry->Keys[set].Key = 0;
		entry->Keys[set].Modifiers = 0;
		return NULL;
	}
	for (std::vector<KeyMappingStruct>::iterator it = UserKeys.begin(); it != UserKeys.end(); ++it) {
		for (int i = 0; i < NUM_MAPPING_SETS; i++) {
			ControlKeyStruct &k = it->Keys[i];
			if (k.Key == key.Key && k.Modifiers == key.Modifiers) {
				if (!force && it != entry) return it;
				k.Key = 0;
				k.Modifiers = 0;
			}
		}
	}
	entry->Keys[set] = key;
	return NULL;
}

// 0x71A940 (no caller in the client: Add_Keys_To_List / Remove_Keys_From_List inline it)
ControlKeyStruct &ControlKeysManager::Get_Key(KeyMappingStruct *entry, int set)
{
	return entry->Keys[set];
}












// 0x71A960 (modifiers is an int: the client loads the whole argument into ebx)
int ControlKeysManager::Add_Keys_To_List(ControlKeyListClass *keylist, const std::string &name, void *handler, int modifiers)
{
	FAIL_IF(!keylist) return -1;

	std::hash_map<std::string, std::auto_ptr<ControlKeyDefStruct> >::const_iterator def_it = _KeyDefinitions.find(name);
	FAIL_IF(def_it == _KeyDefinitions.end()) return -1;

	ControlKeyDefStruct *def = def_it->second.get();
	FAIL_IF(!def) return -1;

	FAIL_IF(def->Get_Index() >= UserKeys.size()) return -1;

	int count = 0;
	KeyMappingStruct &mapping = UserKeys[def->Get_Index()];
	for (int set = 0; set < NUM_MAPPING_SETS; set++) {
		KernelEventClass combo = Get_Key(&mapping, set);

		combo.Flags |= modifiers;
		if (combo.Key) {
			keylist->Add(combo, handler);
			count++;
		}
	}
	return count;
}

// 0x71AB40 (modifiers is an int, as Add_Keys_To_List')
int ControlKeysManager::Remove_Keys_From_List(ControlKeyListClass *keylist, const std::string &name, int modifiers)
{
	FAIL_IF(!keylist) return -1;

	std::hash_map<std::string, std::auto_ptr<ControlKeyDefStruct> >::const_iterator def_it = _KeyDefinitions.find(name);
	FAIL_IF(def_it == _KeyDefinitions.end()) return -1;

	ControlKeyDefStruct *def = def_it->second.get();
	FAIL_IF(!def) return -1;



	FAIL_IF(def->Get_Index() >= RestoreKeys.size()) return -1;

	int count = 0;
	KeyMappingStruct &mapping = RestoreKeys[def->Get_Index()];
	for (int set = 0; set < NUM_MAPPING_SETS; set++) {
		KernelEventClass combo = Get_Key(&mapping, set);

		combo.Flags |= modifiers;
		if (combo.Key) {
			keylist->Remove(combo);
			count++;
		}
	}
	return count;
}

void ControlKeysManager::Save()
{
	Save_Keys_To_Ini(&UserKeys, PlayerIdString);
	Build_User_Keys_Map();
	Get_Signal_Map().emit(this, KeysSavedEvent());
	Copy_Keys(&RestoreKeys, UserKeys);
}









void ControlKeysManager::Restore_Keys()
{
	Copy_Keys(&UserKeys, RestoreKeys);
}

void ControlKeysManager::Set_Default_PSW()
{
	Copy_Keys(&UserKeys, _DefaultPSW);
	Build_User_Keys_Map();
}

void ControlKeysManager::Set_Default_SIM()
{
	Copy_Keys(&UserKeys, _DefaultSIM);
	Build_User_Keys_Map();
}







const std::string &ControlKeysManager::Get_Key_Name(const ControlKeyValueStruct &key)
{
	std::hash_map<unsigned int, ControlKeyDefStruct *>::iterator it = UserKeysMap.find(key);
	if (it == UserKeysMap.end()) return _Empty;
	FAIL_IF(!it->second) return _Empty;
	return it->second->Name;
}








// 0x71AEF0: exact with the key read as two words (the client's (Modifiers << 16) | Key, not one dword load)
void ControlKeysManager::Build_User_Keys_Map()
{
	UserKeysMap.clear();
	for (std::vector<KeyMappingStruct>::iterator it = UserKeys.begin(); it != UserKeys.end(); ++it) {
		for (int set = 0; set < NUM_MAPPING_SETS; set++) {
			unsigned int event = (it->Keys[set].Modifiers << 16) | it->Keys[set].Key;
			if (event) {

				G_ASSERT(UserKeysMap.find(event) == UserKeysMap.end());
				UserKeysMap[event] = it->DefPtr;
			}
		}
	}
}

SignalMap &ControlKeysManager::Get_Signal_Map()
{
	static SignalMap signal_map; return signal_map;
}


bool ControlKeysManager::_Does_Key_Exist(const std::string &key_name)
{
	return _KeyDefinitions.find(key_name) != _KeyDefinitions.end();
}



// 0x71B1F0: exact with the context if / else without braces, one loop variable (section stepped right after its name is read) and the two DefPtr stores through &*def_ptr (operator*, not get()): together they make the client's inline decisions (both First_Valid 0x71BCC0 out of line, the last resize called), no dead read
void ControlKeysManager::Load_Key_Definitions()
{
	FAIL_IF(_NumKeyDefs) return;

	ContextMapStruct contexts;
	contexts["Targeting"] = 0;
	contexts["Navigation"] = 1;
	contexts["Camera"] = 2;
	contexts["Activation"] = 3;
	contexts["Chat"] = 4;
	contexts["General"] = 5;

	INIClass ini("control_keys.ini");
	List<INISection *> &list = ini.Get_Section_List();
	INISection *section = list.First_Valid();	// NAME 2 builder
	int count = list.Get_Valid_Count();		// through the same reference: the client keeps the list in esi across both First_Valid calls  // NAME 2 builder
	_DefaultPSW.resize(count);
	_DefaultSIM.resize(count);

	while (section) {





		FAIL_IF(_NumKeyDefs >= _DefaultPSW.size()) break;
		FAIL_IF(_NumKeyDefs >= _DefaultSIM.size()) break;

		const char *section_name = section->Section;
		section = section->Next_Valid();



		FAIL_IF(!section_name) break;
		if (*section_name == '-') continue;

		char text_str[256];
		ini.Get_String(section_name, "Text", "", text_str, sizeof(text_str));



		FAIL_IF(!text_str[0]) continue;

		char context_str[256];
		ini.Get_String(section_name, "Context", "", context_str, sizeof(context_str));
		int context = 5;
		std::hash_map<const char *, int, std::hash<const char *>, ContextEqualStruct>::iterator it = contexts.find(context_str);
		if (it != contexts.end())
			context = it->second;
		else


			G_ASSERT(false && "Context is not valid");


		char key_str[256];
		ini.Get_String(section_name, "KEY", "", key_str, sizeof(key_str));
		std::auto_ptr<ControlKeyDefStruct> def_ptr(new ControlKeyDefStruct(section_name, text_str, key_str, context, _NumKeyDefs));
		_KeyDefinitions[def_ptr->Name] = def_ptr;
		KeyMappingStruct &psw = _DefaultPSW[_NumKeyDefs]; KeyMappingStruct &sim = _DefaultSIM[_NumKeyDefs];	// NAME 2 builder [psw, sim]
		sim.DefPtr = &*def_ptr; psw.DefPtr = &*def_ptr;
		if (!key_str[0]) {
			psw.Keys[0] = Unknown_42A1A0(ini, section_name, "PSW_1");
			psw.Keys[1] = Unknown_42A1A0(ini, section_name, "PSW_2");
			sim.Keys[0] = Unknown_42A1A0(ini, section_name, "SIM_1");
			sim.Keys[1] = Unknown_42A1A0(ini, section_name, "SIM_2");
		}
		_NumKeyDefs++;
	}

	_DefaultPSW.resize(_NumKeyDefs);
	_DefaultSIM.resize(_NumKeyDefs);
	Load_Keys(&DefaultUserKeys, NULL);
}















void ControlKeysManager::Load_Keys(std::vector<KeyMappingStruct> *keys, const char *section)
{
	FAIL_IF(!keys) return;

	INIClass ini("keymap.ini");
	char user[0x18];
	if (!section) {
		ini.Get_String("Default", "User", "", user, sizeof(user));
		section = user;
	}

	if (!ini.Is_Present(section)) {
		if (keys == &DefaultUserKeys) {
			Copy_Keys(keys, _DefaultPSW);
		} else {
			Copy_Keys(keys, DefaultUserKeys);
		}
		return;
	}

	Reset_Keys(keys);
	int count = ini.Entry_Count(section);
	for (int index = 0; index < count; index++) {
		const char *entry = ini.Get_Entry(section, index);





		FAIL_IF(!entry) continue;

		const char *key_ptr = entry;
		while (*key_ptr != '_') {

			FAIL_IF(!*key_ptr) break;
			key_ptr++;
		}


		FAIL_IF(!*key_ptr) continue;
		key_ptr++;
		FAIL_IF(!*key_ptr) continue;

		std::hash_map<std::string, std::auto_ptr<ControlKeyDefStruct> >::const_iterator it = _KeyDefinitions.find(key_ptr);
		if (it == _KeyDefinitions.end()) continue;

		ControlKeyDefStruct *def = it->second.get();

		FAIL_IF(!def) continue;

		FAIL_IF(def->Get_Index() >= keys->size()) continue;

		int set = atoi(entry) - 1;

		FAIL_IF(set < 0) continue;
		(*keys)[def->Get_Index()].Keys[set] = Unknown_42A1A0(ini, section, entry);
	}
}


void ControlKeysManager::Save_Keys_To_Ini(std::vector<KeyMappingStruct> *keys, const char *section)
{
	FAIL_IF(!keys) return;
	FAIL_IF(!section) return;

	INIClass ini("keymap.ini");
	ini.Clear(section);
	ini.Put_String("Default", "User", section);
	for (std::vector<KeyMappingStruct>::iterator it = keys->begin(); it != keys->end(); ++it) {
		for (int set = 0; set < NUM_MAPPING_SETS; set++) {
			char buffer[32];
			sprintf(buffer, "%d_", set + 1);
			std::string entry(buffer);
			entry += it->Get_Name();
			Unknown_42A410(ini, section, entry.c_str(), it->Keys[set]);
		}
	}
	ini.Save("keymap.ini");
}








void ControlKeysManager::Copy_Keys(std::vector<KeyMappingStruct> *to, const std::vector<KeyMappingStruct> &from)
{
	FAIL_IF(!to) return;
	FAIL_IF(from.size() != _NumKeyDefs) return;

	if (to->size() != _NumKeyDefs) {
		G_ASSERT(to->empty());
		to->resize(_NumKeyDefs);
	}
	std::vector<KeyMappingStruct>::iterator d = to->begin();
	std::vector<KeyMappingStruct>::const_iterator s = from.begin();
	for (unsigned int i = 0; i < _NumKeyDefs; i++) *d++ = *s++;
}





// 0x71C710: exact with the definitions loop inside the resize branch, clear() (its erase 0x71E850 out of line) and the keys cleared per set from an empty key
void ControlKeysManager::Reset_Keys(std::vector<KeyMappingStruct> *keys)
{
	FAIL_IF(!_NumKeyDefs) return;



	if (keys->size() != _NumKeyDefs) {
		FAIL_IF(!keys->empty()) keys->clear();
		keys->resize(_NumKeyDefs);



		for (std::hash_map<std::string, std::auto_ptr<ControlKeyDefStruct> >::iterator it = _KeyDefinitions.begin(); it != _KeyDefinitions.end(); ++it) { ControlKeyDefStruct *def_ptr = it->second.get();
			FAIL_IF(!def_ptr) continue;
			FAIL_IF(def_ptr->Get_Index() >= _NumKeyDefs) continue;
			(*keys)[def_ptr->Get_Index()].DefPtr = def_ptr;
		}
	} else {
		ControlKeyStruct empty;
		for (std::vector<KeyMappingStruct>::iterator it = keys->begin(); it != keys->end(); ++it) { for (int set = 0; set < NUM_MAPPING_SETS; set++) it->Keys[set] = empty; }
	}
}






// 0x71C9C0: the value's own members, out of line in the client (the options screen 0x5CB000 calls 0x71C9C0 / 0x71CA20); not ControlKeyStruct's: the mappings' keys copy as dwords (0x71F110, 0x720850)
ControlKeyValueStruct::ControlKeyValueStruct(const ControlKeyValueStruct &src)
{
	Key = src.Key;
	Modifiers = src.Modifiers;
}
// 0x71C9F0 (no caller)
ControlKeyValueStruct &ControlKeyValueStruct::operator=(const ControlKeyValueStruct &src)
{
	Key = src.Key;
	Modifiers = src.Modifiers;
	return *this;
}
// 0x71CA20
ControlKeyValueStruct::operator KernelEventClass() const
{
	return KernelEventClass(Key, Modifiers);
}
// 0x71CA50 (no caller)
ControlKeyValueStruct::operator unsigned int() const
{
	return (Modifiers << 16) | Key;
}
// 0x71CA80 (no caller)
ControlKeyValueStruct::ControlKeyValueStruct(unsigned int value)
{
	Key = (unsigned short)value;
	Modifiers = (unsigned short)(value >> 16);
}











// 0x71CAB0: exact once 0x42B7E0 takes inpkeys.h's KernelEventClass (FU1)
std::string &KeyMappingStruct::Get_Key_Text(int set, std::string &out)
{
	FAIL_IF((unsigned int)set > NUM_MAPPING_SETS) {
		out.erase();
		return out;
	}
	return Unknown_42B7E0(KernelEventClass(Keys[set].Key, Keys[set].Modifiers), out);
}

const std::string &ControlKeyDefClass::Get_Text() const
{
	FAIL_IF(!DefPtr) return _Empty;
	return DefPtr->Unknown10;
}

const std::string &ControlKeyDefClass::Get_Name() const
{
	FAIL_IF(!DefPtr) return _Empty;
	return DefPtr->Name;
}

const std::string &ControlKeyDefClass::Get_Unknown20() const
{
	FAIL_IF(!DefPtr) return _Empty;
	return DefPtr->Unknown20;
}


int ControlKeyDefClass::Get_Context() const
{
	FAIL_IF(!DefPtr) return -1;
	return DefPtr->Context;
}

int ControlKeyDefClass::Get_Index() const
{
	FAIL_IF(!DefPtr) return -1;
	return DefPtr->Index;
}
/*
**	Reconstruction notes
**
**	client.exe: the object opens with the static empty string 0xBE7B80 (initializer 0x7197A0,
**	destructor 0x7197E0), then _Instances (0xBE7BE0, ctor 0x71D2F0 out of line, guarded atexit stub 0x719880), three vectors
**	(0xBE7BB8, 0xBE7C30, 0xBE7BF8: _DefaultPSW / _DefaultSIM and a third) and _KeyDefinitions
**	(0xBE7BC8, ctor 0x71D0E0, destructor 0x719B50), the manager's functions 0x719D50-0x71CAB0
**	(asserts on lines 64-642) and the definition accessors 0x71CC20-0x71CD20 (lines 651-676), then
**	the containers' instances to 0x720F80. Rebuilt so far: the static string, Set_Key 0x71A860, the
**	key value's helpers 0x71C9C0-0x71CA80 (called from the options screen 0x5CB000), Get_Key_Text
**	0x71CAB0 and the definition accessors.
**
**	keymap.ini (Load_Keys 0x71BD90, Save_Keys_To_Ini 0x71C170): one section per player id ("1_Name" /
**	"2_Name" entries, 0x42A1A0 / 0x42A410 read and write a key), [Default] User names the section
**	Load_Key_Definitions loads into DefaultUserKeys (0xBE7BF8). control_keys.ini (Load_Key_Definitions
**	0x71B1F0): one section per key definition (Text, Context, KEY, PSW_1/2, SIM_1/2; a name starting
**	with '-' is skipped). Save 0x71AD20 emits KeysSavedEvent on the SignalMap 0x71B0F0 returns.
**	The key events are kernel.h's KernelEventClass (16 bytes: the float +4 / +8 members are the frame
**	slots Add_Keys_To_List / Remove_Keys_From_List store 0 in). A mapping's 4-byte key converts through ControlKeyStruct's
**	inline operator KernelEventClass (Save_Keys_To_Ini 0x71C170 is exact only with it; Add_Keys_To_List / Remove_Keys_From_List get
**	the client's two 16-byte objects per set from it), read through Get_Key 0x71A940, which the client
**	keeps out of line between Set_Key and Add_Keys_To_List with no caller.
**	P-H11-2: the private destructor (control_keys_manager.h) makes 0x71D4D0 / 0x71EE00 exact, 0x7198B0 identical (ambiguous); 0x71BCE0 unbuilt.
*/
