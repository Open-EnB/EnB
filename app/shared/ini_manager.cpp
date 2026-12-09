// Earth & Beyond client (reconstruction): app\shared\ini_manager.cpp. Notes at the end of the file.
#include "g_assert.h"
#include "ini_manager.h"



























INIClass *INIManager::Create_Definition(const std::string &name) { return new INIClass(name.c_str()); }  // NAME 5 thunk probable [name]: create def

void INIManager::Delete_Definition(INIClass *ini) { delete ini; }  // NAME 2 builder [Delete_Definition, ini]: destroy def







// The one INIManager, made at the first use (the stub 0x4EA9E0 and the destructor 0x4EAB00 stand among the template instances)
template <class T> class SingletonClass	// NAME 2 builder: what it is
{
public:
	SingletonClass() { Object = Create_NEW(new T); }  // NAME 2 builder
	// 0x4EAB00: the implicit destructor (created at its first use: Object's destructor 0x4EAB60 follows it)
	static T *Peek_Instance() { static SingletonClass<T> instance; return instance.Object.Peek(); }	// NAME 2 builder [instance 2]: what it returns
	RefCountPtr<T> Object;	// NAME 2 builder: what it holds
};
DefinitionAutoPtr<INIClass> INIManager::Get_INI(const std::string &name)
{
	DefinitionAutoPtr<INIClass> ini;	// NAME 2 builder
	ini.Set(SingletonClass<INIManager>::Peek_Instance(), name);
	return ini;
}
INIManager::INIManager() {}  // NAME 5 thunk confirmed: ctor order
bool INIManager::Split_Name(const std::string &name, std::string *ini_name, std::string *ini_section)
{
	FAIL_IF(!ini_name) return false;
	FAIL_IF(!ini_section) return false;
	std::string::size_type pos = name.find(":");
	if (pos == std::string::npos) {
		*ini_section = name;
		return false;
	}
	*ini_name = name.substr(0, pos - 1);
	*ini_name += ".ini";
	*ini_section = name.substr(pos + 1);
	return ini_name->size() != 0;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4E9D40-0x4EC260 (unknown_new.cpp's delete 0x4E9D10 before it, lookup_table.cpp's
**	_LookupTables initializer after it): INIManager's Create 0x4E9D40 and Destroy 0x4E9DD0 (its
**	vtable 0xAEC6CC; the base's 0xAEC6E0 has a pure Create and a Destroy asserting false, line 105 of
**	definition_manager.h), Get_INI 0x4E9E00 (the static 0xC416D8 of a class template's
**	inlined accessor, guard 0xC416CC, default-constructed and then assigned: the client's EH states,
**	and its atexit handler 0x4EA9E0 and the destructor 0x4EAB00 emitted among the template instances),
**	the constructor 0x4EA080 (defined here behind Get_INI, as the addresses say), the destructors 0x4EA2B0 / 0x4EAFB0, Split_Name 0x4EA5A0 (the FAIL_IFs on lines 59 /
**	60, D25; 'file:section', the name cut one character before the colon as the client does), then
**	the template instances of definition_manager.h (Acquire 0x4EB570, line 133; Remove 0x4EB730,
**	line 212; the table's find, erase, resize, insert_unique_noresize, iterator ++ and begin) and
**	definition_auto_ptr.h (the destructor 0x4EA850 and Release 0x4EB1B0, lines 119 / 120). Forms:
**	the auto pointer's erase(0, -1) (the client pushes -1, not npos from memory); Acquire's pair p
**	declared before the insert (the client's frame holds the returned pair and p).
**	SingletonClass declares no destructor: a user-declared one is emitted with its class, ahead of
**	~RefCountPtr<DefinitionManagerClass> 0x4EAB30, and leaves ~RefCountPtr<INIManager> to Create_NEW's wave behind
**	operator= 0x4EAC00; the implicit one, made at its first use, puts 0x4EAB00, 0x4EAB30, 0x4EAB60 in the client's order.
*/
