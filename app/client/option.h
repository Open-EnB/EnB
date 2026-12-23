// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\option.h (name assumed from option.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\option.cpp')
**
**	The player's options ('Client Options' in its reports): five SGI hash_maps (libs/sgistl, D87)
**	keyed by the option's name, one per value type (bool, int, float, Vector3, std::string), each
**	value a new'd option holding its name, its value and its default. SavedShortcuts per character as
**	player<id>_options.ini, sections BOOL-000, INT-000, FLOAT-000, VECTOR3-000, STRING-000 with
**	OptionName / OptionValue. The object is WinMain's 'options manager' at 0xBE8B38
**	(docs/kernel-map-step9.md); tsk_game.h (for sclient.cpp, mainview.cpp, tsk_game.cpp),
**	fontdatabase.cpp and soundlib.cpp include this header for it (D107).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __OPTION_H  // NAME 2 d24 [option.h]: header name assumed from the client's option.cpp
#define __OPTION_H

#include "vector3.h"	// ahead of the STL headers: unknown_431e30.cpp's .pch has 15,315 or more bytes of IL ahead of std::__stl_next_prime 0x4334D0 (emitorder.py)
#include <string>
#include <hash_map.h>

class SpaceClientClass;

class OptionBoolClass  // NAME 5 thunk confirmed: a class (the key flip lands 10 of 16 of the four classes' contained slots); was BoolOptionStruct
{ public:
	OptionBoolClass(const char *name, bool value) : Name(name), Value(value), Default(value) {}  // NAME 2 builder [name 2, value 1]: 0x7F7E10
	const char *Get_Option_Name() const { return(Name.c_str()); }		// 0x7F7F30  // NAME 5 thunk probable; was Get_Name
	bool Get_Value() { return(Value); }		// inlined into Save  // NAME 2: what it does
	void Set_Value(bool value) { Value = value; }		// inlined into Load  // NAME 2: what it does

	std::string Name;										// +0x00  // NAME 2: the ini's OptionName
	bool Value;												// +0x10  // NAME 2: the ini's OptionValue
	bool Default;											// +0x11  // NAME 2: what it holds
};

class OptionIntClass  // NAME 5 thunk confirmed: a class (the key flip lands 10 of 16 of the four classes' contained slots); was IntOptionStruct
{ public:
	OptionIntClass(const char *name, int value) : Name(name), Value(value), Default(value) {}  // NAME 2 builder [name 2, value 1]: 0x7F7F50
	const char *Get_Option_Name() const { return(Name.c_str()); }		// 0x7F8070  // NAME 5 thunk probable; was Get_Name
	int Get_Value() { return(Value); }		// inlined into Save  // NAME 2: what it does
	void Set_Value(int value) { Value = value; }		// inlined into Load  // NAME 2: what it does

	std::string Name;										// +0x00  // NAME 2: the ini's OptionName
	int Value;												// +0x10  // NAME 2: the ini's OptionValue
	int Default;											// +0x14  // NAME 2: what it holds
};

class OptionFloatClass  // NAME 5 thunk confirmed: a class (the key flip lands 10 of 16 of the four classes' contained slots); was FloatOptionStruct
{ public:
	OptionFloatClass(const char *name, float value) : Name(name), Value(value), Default(value) {}  // NAME 2 builder [name 2, value 1]: 0x7F8090
	const char *Get_Option_Name() const { return(Name.c_str()); }		// 0x7F8180  // NAME 5 thunk probable; was Get_Name
	float Get_Value() { return(Value); }		// inline: ui_option_slider.cpp copies it through the FPU (fld / fstp)  // NAME 2: what it does
	void Set_Value(float value) { Value = value; }		// inlined into Load  // NAME 2: what it does

	std::string Name;										// +0x00  // NAME 2: the ini's OptionName
	float Value;											// +0x10  // NAME 2: the ini's OptionValue
	float Default;											// +0x14  // NAME 2: what it holds
};

class OptionVec3Class  // NAME 5 thunk confirmed: 13 of its 23 contained slots land near as a class (IM8 ccs.py / ccheck.py, its siblings' Option<Type>Class); was Vector3OptionStruct (0x28 bytes)
{ public:
	OptionVec3Class(const char *name, Vector3 value) : Name(name), Value(value), Default(value) {}	// 0x7F81A0  // NAME 2 builder [name 2, value 2]
	const char *Get_Option_Name() { return(Name.c_str()); }		// 0x7F8240  // NAME 5 thunk probable; was Get_Name
	Vector3 Get_Value() { return(Value); }		// inlined into Save  // NAME 2: what it does
	void Set_Value(Vector3 value) { Value = value; }		// 0x765BB0 (the linker's one copy)  // NAME 2: what it does

	std::string Name;										// +0x00  // NAME 2: the ini's OptionName
	Vector3 Value;											// +0x10  // NAME 2: the ini's OptionValue
	Vector3 Default;										// +0x1C  // NAME 2: what it holds
};

class OptionStringClass  // NAME 5 thunk confirmed: a class (the key flip lands 10 of 16 of the four classes' contained slots); was StringOptionStruct
{ public:
	OptionStringClass(const char *name, const char *value) : Name(name), Value(value), Default(value) {}  // NAME 2 builder [name 2, value 1]: 0x7F8260
	const char *Get_Option_Name() const { return(Name.c_str()); }		// 0x7F83F0  // NAME 5 thunk probable; was Get_Name
	const char * Get_Value() { return(Value.c_str()); }		// inlined into Save  // NAME 2: what it does
	void Set_Value(const char *value) { Value = value; }		// inlined into Load  // NAME 2: what it does

	std::string Name;										// +0x00  // NAME 2: the ini's OptionName
	std::string Value;										// +0x10  // NAME 2: the ini's OptionValue
	std::string Default;									// +0x20  // NAME 2: what it holds
};

class OptionManagerClass  // NAME 5 thunk confirmed
{
public:
	OptionManagerClass();											// 0x7F0F60
	~OptionManagerClass();											// 0x7F1470

	static void Set_Instance(OptionManagerClass *options);			// 0x7F1840 (0xBE8B38)  // NAME 3 agree qwen+sonnet: what it does
	static OptionManagerClass *Get_Instance() { return(Instance); }	// (inline: the inventory windows' constructors 0x5CF9B0 / 0x656FF0 spend one unit of the inline budget on it, the client's inline decisions without a dead read)  // NAME 2 builder: what it returns, the getter of Set_Instance
	void Free_Options();									// 0x7F1860 (inlined into the destructor and Set_Defaults)  // NAME 2: what it does
	void Set_Defaults(SpaceClientClass *client);						// 0x7F1AD0  // NAME 2: what it does
	void Load_Options(__int64 character_id, SpaceClientClass *client);		// 0x7F84F0 (ClientTaskClass's 0x766350)  // NAME 5 thunk probable [character_id 2, client 2] ; was Load
	void Save_Options();											// 0x7F8EF0  // NAME 5 thunk probable; was Save
	int Get_Character_ID() const { return(CharacterID); }	// +0x78 read (inline: ui_log.cpp's log file names, 'player%d_log-%d.ini')  // NAME 2 builder: what it returns

	OptionBoolClass *Find_Bool(const char *name);			// 0x7F9520  // NAME 2 [name 2] : what it does
	OptionIntClass *Find_Int(const char *name);			// 0x7F9550  // NAME 3 agree qwen+sonnet [name 2] : what it does
	OptionFloatClass *Find_Float(const char *name);		// 0x7F9580  // NAME 3 agree qwen+sonnet [name 2] : what it does
	OptionVec3Class *Find_Vector3(const char *name);	// 0x7F95B0  // NAME 3 agree qwen+sonnet [name 2]: what it does
	OptionStringClass *Find_String(const char *name);		// 0x7F95E0  // NAME 3 agree qwen+sonnet [name 2] : what it does

	bool Get_Bool(const char *name);						// 0x7F9610  // NAME 3 agree qwen+sonnet: what it does
	int Get_Int(const char *name);							// 0x7F9640  // NAME 3 agree qwen+sonnet: what it does
	float Get_Float(const char *name);						// 0x7F9670  // NAME 3 agree qwen+sonnet: what it does
	Vector3 Get_Vector3(const char *name);					// 0x7F96B0  // NAME 3 agree qwen+sonnet: what it does
	std::string Get_String(const char *name);				// 0x7F9700  // NAME 3 agree qwen+sonnet: what it does

	bool Get_Default_Bool(const char *name);				// 0x7F9880  // NAME 3 agree qwen+sonnet: what it does
	int Get_Default_Int(const char *name);					// 0x7F98B0  // NAME 3 agree qwen+sonnet: what it does
	float Get_Default_Float(const char *name);				// 0x7F98E0  // NAME 3 agree qwen+sonnet: what it does
	Vector3 Get_Default_Vector3(const char *name);			// 0x7F9920  // NAME 3 agree qwen+sonnet: what it does
	std::string Get_Default_String(const char *name);		// 0x7F9970  // NAME 3 agree qwen+sonnet: what it does

	static OptionManagerClass *Instance;							// 0xBE8B38  // NAME 2: what it holds

private:
	std::hash_map<std::string, OptionBoolClass *> Bools;			// +0x00  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<std::string, OptionIntClass *> Ints;				// +0x18  // NAME 2: what it holds
	std::hash_map<std::string, OptionFloatClass *> Floats;			// +0x30  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<std::string, OptionVec3Class *> Vectors;		// +0x48  // NAME 3 agree qwen+sonnet; was Vector3s: what it holds
	std::hash_map<std::string, OptionStringClass *> Strings;		// +0x60  // NAME 3 agree qwen+sonnet: what it holds
	int CharacterID;										// +0x78: the character's id modulo 1000000000 (the file name; ui_log.cpp's 0x5ABCC0 / 0x5AC0D0 read it inline, through Get_Character_ID)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif //__OPTION_H
