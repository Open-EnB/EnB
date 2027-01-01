// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\control_keys_manager.h (name assumed from
**	control_keys_manager.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\control_keys_manager.cpp')
**
**	The control keys: control_keys.ini's key definitions (a static table keyed by the key name,
**	'_KeyDefinitions' in the client's asserts) and keymap.ini's user and default mappings, one
**	ControlKeysManager (RTTI) per SpaceClientClass ('_Instances'). Declared as far as the rebuilt functions need.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __CONTROL_KEYS_MANAGER_H  // NAME 2 d24 [control_keys_manager.h]: header name assumed from the client's control_keys_manager.cpp
#define __CONTROL_KEYS_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include <hash_map.h>
#include <typeinfo.h>
#include "..\shared\unknown_signalbase.h"	// SignalMap
#include "..\kernel\kernel.h"	// KernelEventClass: the 16-byte key event 0x42A1A0 reads, 0x42A410 writes and 0x42B7E0 turns into text
#include "control_key_list.h"	// ControlKeyListClass: the screen's key list Add_Keys_To_List / Remove_Keys_From_List fill

#define NUM_MAPPING_SETS	2	// the client's asserts compare '(unsigned int)set > NUM_MAPPING_SETS' with 2

struct ControlKeyStruct  // NAME 1: neutral (D10): one key of a mapping (4 bytes)
{
	ControlKeyStruct(unsigned short key = 0, unsigned short modifiers = 0) : Key(key), Modifiers(modifiers) {}	// default arguments: an array's ??_H gets the default constructor closure 0x71BD70 (no return value)
	ControlKeyStruct &operator=(const KernelEventClass &event) { Key = event.Key; Modifiers = event.Flags; return *this; }	// Load_Keys' ini read

	operator KernelEventClass() const { return KernelEventClass(Key, Modifiers); }
	unsigned short Key;																	// +0x00  // NAME 2: the key's code
	unsigned short Modifiers;															// +0x02  // NAME 2: the modifier bits
};

struct ControlKeyValueStruct  // NAME 1: neutral (D10): the 4-byte key value 0x5CB000's options screen copies
{
	ControlKeyValueStruct(const ControlKeyValueStruct &src);					// 0x71C9C0
	ControlKeyValueStruct(unsigned int value);										// 0x71CA80 (no caller)
	ControlKeyValueStruct &operator=(const ControlKeyValueStruct &src);	// 0x71C9F0 (no caller)
	operator KernelEventClass() const;										// 0x71CA20
	operator unsigned int() const;													// 0x71CA50 (no caller)

	unsigned short Key;																	// +0x00  // NAME 2: the key's code
	unsigned short Modifiers;															// +0x02  // NAME 2: the modifier bits
};


struct KeyIdStruct  // NAME 1: neutral (D10): the value of _RegisteredKeyNameMap (0x14 bytes)
{
	int Id;																	// +0x00: the client's 'key_id'  // NAME 2: what it holds
	std::string ModuleName;												// +0x04: the client's 'key_id_ref.ModuleName'
};

class SpaceClientClass;
class ControlKeysRegistry;  // NAME 2 builder: the managers of every client and the registered key ids (below)























class KeysSavedEvent  // NAME 5: the client's RTTI .?AVKeysSavedEvent@@ (Save's signal)
{
};

class ControlKeysManager  // NAME 5: the client's RTTI .?AVControlKeysManager@@
{
public:
	class KeyMappingClass;

	class KeyDefinitionClass  // NAME 5 thunk confirmed; was ControlKeyDefStruct: 0x71DFF0, 0x71E100 and _KeyDefinitions specializations
	{
	public:
		std::string Name;  // +0x00  // NAME 2 builder: the INI section name used as the key
		std::string Text;  // +0x10  // NAME 2 builder; was Unknown10: the Text value displayed by the key list
		std::string HardCodedKey;  // +0x20  // NAME 2 builder; was Unknown20: the KEY value that prevents remapping

		KeyDefinitionClass(const std::string &name, const std::string &text, const std::string &key, int context, int index) :  // NAME 5 thunk confirmed [name 2, text 2, key 2, context 2, index 2]: class name, constructor inlined
			Name(name),
			Text(text),
			HardCodedKey(key),
			Context(context),
			Index(index)
		{}
		int Get_Index() const { return Index; }  // NAME 5 assert: def->Get_Index()

		int Context;								// +0x30  // NAME 5 assert; was Unknown30: control_keys_manager.cpp l.428
		int Index;  // +0x34  // NAME 2 builder: def->Get_Index() selects the mapping in each set
	};

	private: ControlKeysManager(); public:												// 0x71A300  // NAME 5 thunk probable

	KeyMappingClass *Set_Key(KeyMappingClass *entry, int set, const ControlKeyStruct &key, bool force);	// 0x71A860: returns the mapping already using key unless force  // NAME 3 agree qwen+sonnet [entry 2, set 2, key 2, force 2]: describes what it does
	ControlKeyStruct &Get_Key(KeyMappingClass *entry, int set);	// 0x71A940: the key of a mapping's set (no caller: inlined)  // NAME 3 agree qwen+sonnet [entry 2, set 2]: describes what it does
	int Add_Keys_To_List(ControlKeyListClass *keylist, const std::string &name, void *handler, int modifiers);	// 0x71A960  // NAME 3 agree qwen+sonnet; was Add_Keys: describes what it does
	int Remove_Keys_From_List(ControlKeyListClass *keylist, const std::string &name, int modifiers);	// 0x71AB40  // NAME 3 agree qwen+sonnet; was Remove_Keys: describes what it does
	void Save_User_Keys();														// 0x71AD20: keymap.ini, then KeysSavedEvent  // NAME 5 thunk probable; was Save
	static SignalMap &Get_Control_Keys_Signal_Map();								// 0x71B0F0: the function-local static 0xBE7C08  // NAME 2 builder: order-fit, provisional, was Get_Signal_Map. Carries KeysSavedEvent to the interface.
	void Restore_User_Keys();												// 0x71ADC0: RestoreKeys back into UserKeys  // NAME 5 thunk probable; was Restore_Keys
	void Set_Default_PSW();											// 0x71ADF0  // NAME 2: describes what it does
	void Set_Default_SIM();											// 0x71AE20  // NAME 2: describes what it does
	const std::string &Get_Key_Name(const ControlKeyValueStruct &key);	// 0x71AE50: the definition's name for a key  // NAME 3 agree qwen+sonnet: describes what it does
	private: void Build_User_Keys_Map(); public:											// 0x71AEF0: UserKeysMap from UserKeys	// NAME 5 thunk probable; was Build_Keys_Map
	private: void Initialize(SpaceClientClass *sclient); public:					// 0x719D50's, 0x71A3F0  // NAME 5 thunk probable [sclient 2] ; was Init
	static void Load_Key_Definitions();									// 0x71B1F0: control_keys.ini's sections  // NAME 3 agree qwen+sonnet; was Load_Definitions: describes what it does
	static void Load_Keys(std::vector<KeyMappingClass> *keys, const char *section);	// 0x71BD90: keymap.ini's section (the player's id), else _DefaultUSR  // NAME 2 builder [keys 2, section 2]: describes what it does
	static void Save_Keys_To_Ini(std::vector<KeyMappingClass> *keys, const char *section);	// 0x71C170: keymap.ini's section, and [Default] User  // NAME 3 agree qwen+sonnet [keys 2, section 2]; was Save_Keys: describes what it does
	void Find_Mappings(std::vector<KeyMappingClass *> *vector, int context);	// 0x71A5B0: the user mappings whose definition's +0x30 matches  // NAME 2 builder [context 3 agree, vector 2]: describes what it does
	static bool _Does_Key_Exist(const std::string &key_name);	// 0x71B160 (no caller; inlined at 0x719ED0): the client's assert
	static void Reset_Keys(std::vector<KeyMappingClass> *keys);			// 0x71C710: one cleared mapping per definition  // NAME 2 builder [keys 2]: describes what it does
	static void Copy_Keys(std::vector<KeyMappingClass> *to, const std::vector<KeyMappingClass> &from);	// 0x71C4C0  // NAME 3 agree qwen+sonnet [to 2, from 2]: describes what it does

	SpaceClientClass *Client;									// +0x00: Init's sclient (the constructor zeroes it)  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<unsigned int, const KeyDefinitionClass *> UserKeysMap;  // +0x04  // NAME 5 assert: UserKeysMap.find(event) == UserKeysMap.end()
	static std::vector<KeyMappingClass> _DefaultPSW;					// 0xBE7BB8: the client's asserts  // NAME 5 assert
	static std::vector<KeyMappingClass> _DefaultSIM;					// 0xBE7C30: the client's asserts  // NAME 5 assert
	static std::vector<KeyMappingClass> _DefaultUSR;					// 0xBE7BF8: keymap.ini's [Default] User section (Load_Key_Definitions), _DefaultPSW's copy without one  // NAME 2 builder: order-fit, provisional, was DefaultUserKeys. The user set beside _DefaultPSW and _DefaultSIM.
	static std::hash_map<std::string, std::auto_ptr<KeyDefinitionClass> > _KeyDefinitions;	// 0xBE7BC8: the client's asserts  // NAME 5 assert
	static unsigned int _NumKeyDefs;								// 0xBE7C44: the client's asserts

	std::vector<KeyMappingClass> UserKeys;				// +0x1C: the client's asserts  // NAME 2 builder
	std::vector<KeyMappingClass> RestoreKeys;				// +0x2C: the client's asserts  // NAME 2 builder
	char PlayerIdString[0x18];												// +0x3C: the player's 64-bit id in decimal (0x8B44E0)  // NAME 3 agree qwen+sonnet; was PlayerID: what it holds
private:
	~ControlKeysManager() {}									// P-H11-2: private, the map its friend: the client's _Instances destructor 0x7198B0 frees nodes without the values' destructors and operator[] 0x71D4D0 never destroys its pair temporary (VC6 gives pair<const unsigned int, ControlKeysManager> no destructor), while operator[] destroys its ControlKeysManager() temporary
	friend class std::hash_map<unsigned int, ControlKeysManager>; friend class ControlKeysRegistry;	// ControlKeysRegistry::Create calls the private Initialize
};

class ControlKeyDefClass  // NAME 2 builder: holds a definition pointer for the mapping accessors
{
public:
	const std::string &Get_Text() const;										// 0x71CC20  // NAME 3 agree qwen+sonnet; was Get_Unknown10: neutral (D10)
	const std::string &Get_Name() const;											// 0x71CC60  // NAME 3 agree qwen+sonnet: returns the definition's first string
	const std::string &Get_Unknown20() const;										// 0x71CCA0  // NAME 1 neutral: the original accessor spelling is unresolved
	int Get_Context() const;						// 0x71CCE0  // NAME 3 agree qwen+sonnet; was Get_Unknown30: neutral (D10)
	int Get_Index() const;  // 0x71CD20  // NAME 2 builder: returns the definition index

	ControlKeysManager::KeyDefinitionClass *DefPtr;  // +0x00  // NAME 5 assert: !DefPtr
};

class ControlKeysManager::KeyMappingClass : public ControlKeyDefClass	// NAME 5 thunk confirmed; was KeyMappingStruct: one key definition's mapping (0xC bytes): its DefPtr and keys
{ public:
	std::string &Get_Key_Text(int set, std::string &out);					// 0x71CAB0  // NAME 3 agree qwen+sonnet [set 2, out 2]; was Get_Key_String: describes what it does


	ControlKeyStruct Keys[NUM_MAPPING_SETS];										// +0x04: the client's 'set'  // NAME 2 builder
};

class ControlKeysRegistry  // NAME 2 builder: not ControlKeysManager's own members: Register_Key's assert says 'ControlKeysManager::_Does_Key_Exist', and 0x71D2F0 is the plain hash_map()'s code, a type ControlKeysManager cannot hold as a static (C2079)
{
public:
	static bool Create(SpaceClientClass *client);				// 0x719D50 (sclient.cpp's Init): the client's manager, initialised  // NAME 2 builder [client 5 assert]: describes what it does
	static bool Destroy(SpaceClientClass *client);				// 0x719E10 (sclient.cpp's destructor): only checks that one exists  // NAME 2 builder [client 2]: what its caller uses it for
	static ControlKeysManager *Get(SpaceClientClass *client);		// 0x719E80  // NAME 2 builder [client 2]: describes what it does
	static int Get_Key_Id(SpaceClientClass *client, const std::string &module_name, const ControlKeyValueStruct &key);	// 0x71A100  // NAME 3 agree qwen+sonnet [client 2, module_name 2, key 2]: describes what it does
	static int Get_Key_Id(ControlKeysManager *manager, const std::string &module_name, const ControlKeyValueStruct &key);	// 0x71A190: the id Register_Key gave the key's definition, or -1  // NAME 3 agree qwen+sonnet [manager 5 assert, module_name 2, key 2]: describes what it does
	static bool Register_Key(const std::string &module_name, const std::string &key_name, int key_id);	// 0x719ED0  // NAME 2 builder [module_name 2, key_name 5 assert, key_id 5 assert]: describes what it does

	static std::hash_map<unsigned int, ControlKeysManager> _Instances;	// 0xBE7BE0: the client's asserts, one manager per SpaceClientClass (ctor 0x71D2F0, dtor 0x7198B0, guarded atexit stub 0x719880: a class static)  // NAME 5 assert
	static std::hash_map<std::string, KeyIdStruct> _RegisteredKeyNameMap;				// 0xBE7B98 (ctor 0x71D8F0, dtor 0x719C80)  // NAME 2 builder: order-fit, provisional, was _KeyIds. Register_Key maps a key name to its module and ID.
};

#endif //__CONTROL_KEYS_MANAGER_H
