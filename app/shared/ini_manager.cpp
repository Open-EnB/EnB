// Earth & Beyond client (reconstruction): app\shared\ini_manager.cpp. Notes at the end of the file.
#include "g_assert.h"
#include "ini_manager.h"

// libs/sgistl's insert_unique_noresize as an explicit specialization (the definitions table's copy, SGI's body unchanged): the template's own instance compiles since P-H7-1
// but loses 2 pairs (0x4EB8E0, 0x4EBB30) here, an explicit instantiation the same (QT1, 2026-10-30)
typedef std::hashtable<std::pair<const std::string, DefinitionRefCount<INIClass> *>, std::string, std::hash<std::string>,
	std::select1st<std::pair<const std::string, DefinitionRefCount<INIClass> *> >, std::equal_to<std::string>,
	std::allocator<DefinitionRefCount<INIClass> *> > INIDefinitionTable;

template <>
std::pair<INIDefinitionTable::iterator, bool> INIDefinitionTable::insert_unique_noresize(const value_type& __obj)
{
  const size_type __n = bkt_num(__obj);
  _Node* __first = _M_buckets[__n];

  for (_Node* __cur = __first; __cur; __cur = __cur->_M_next) 
    if (_M_equals(_M_get_key(__cur->_M_val), _M_get_key(__obj)))
      return pair<iterator, bool>(iterator(__cur, this), false);

  _Node* __tmp = new_node(__obj);
  __tmp->_M_next = __first;
  _M_buckets[__n] = __tmp;
  ++_M_num_elements;
  return pair<iterator, bool>(iterator(__tmp, this), true);
}

INIManager::INIManager()
{
}

INIClass *INIManager::Create_Definition(const std::string &name)
{
	return new INIClass(name.c_str());
}

void INIManager::Destroy(INIClass *ini)
{
	delete ini;
}

struct INIManagerHolder
{
	INIManagerHolder() { Manager = Create_NEW(new INIManager); }
	~INIManagerHolder() {}
	RefCountPtr<INIManager> Manager;
};

// NOT EXACT 0x4E9E00: frame (14 masked rows), the new INIManager and Create_Peek temporaries share the client's slot, ours Create_Peek and Create_NEW; objmatch would also reject the atexit handler's name $E18 (symbols.json gives it to other objects). The static is a RefCountPtr<INIManager> (the client's two operator= copies, 0x4EAC00 here and 0x4EB4C0 in Set); the dead size() / max_size() reads keep the copy constructor's Set inline and both operator= calls out of line, as the client. DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
DefinitionAutoPtr<INIClass> INIManager::Get_INI(const std::string &name)
{
	DefinitionAutoPtr<INIClass> ini;
	static INIManagerHolder holder;
	ini.Set(Create_Peek((DefinitionManagerClass<INIClass> *)holder.Manager.Peek()), name); name.size(); name.size(); name.size(); name.size(); name.size(); name.size(); name.max_size(); name.max_size();
	return ini;
}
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
**	definition_manager.h), Get_INI 0x4E9E00 (a function-static holder 0xC416D8, guard 0xC416CC,
**	default-constructed and then assigned: the client's EH states and its atexit handler 0x4EA9E0
**	calling the destructor 0x4EAB00 out of line), the constructor 0x4EA080 (defined here: the client
**	calls it), the destructors 0x4EA2B0 / 0x4EAFB0, Split_Name 0x4EA5A0 (the FAIL_IFs on lines 59 /
**	60, D25; 'file:section', the name cut one character before the colon as the client does), then
**	the template instances of definition_manager.h (Acquire 0x4EB570, line 133; Remove 0x4EB730,
**	line 212; the table's find, erase, resize, insert_unique_noresize, iterator ++ and begin) and
**	definition_auto_ptr.h (the destructor 0x4EA850 and Release 0x4EB1B0, lines 119 / 120). Forms:
**	the auto pointer's erase(0, -1) (the client pushes -1, not npos from memory); Acquire's pair p
**	declared before the insert (the client's frame holds the returned pair and p).
*/
// NOT EXACT 0x4EA9E0: the atexit destructor of Get_INI's function-static holder 0xC416D8 (compiler-generated `_$E`). DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
// NOT EXACT 0x4EAB00: ~INIManagerHolder, out of line (its RefCountPtr member's release; called by 0x4EA9E0). DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
