// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\ini_manager.h (name assumed from ini_manager.cpp,
**	whose __FILE__ is 'e:\build\beta\G\app\shared\ini_manager.cpp')
**
**	The ini files as shared definitions (definition_manager.h): one INIClass per file name, loaded on
**	first use and kept while it is used. Names are 'file:section'.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INI_MANAGER_H  // NAME 2 d24 [ini_manager.h]: header name assumed from the client's ini_manager.cpp
#define __INI_MANAGER_H

#include "..\..\wwlib\ini.h"
#include "definition_manager.h"
#include "definition_auto_ptr.h"

// vtable 0xAEC6CC (0x24 bytes)
class INIManager : public DefinitionManagerClass<INIClass>  // NAME 5 thunk confirmed
{
public:
	INIManager();															// 0x4EA080, in ini_manager.cpp: Get_INI calls it
	// 0x4EA2B0 (exact once Free_Unused reads the count through a drc local, as Remove and Release do)
	virtual ~INIManager()
	{
		Free_Unused();
	}

	private: virtual INIClass *Create_Definition(const std::string &name); public:			// 0x4E9D40	// NAME 5 thunk probable; was Create
	private: virtual void Delete_Definition(INIClass *ini); public:								// 0x4E9DD0  // NAME 5 thunk probable; was Destroy

	static DefinitionAutoPtr<INIClass> Get_INI(const std::string &name);	// 0x4E9E00  // NAME 2: what it does
	static bool Split_Name(const std::string &name, std::string *ini_name, std::string *ini_section);	// 0x4EA5A0  // NAME 2: what it does
};

#endif //__INI_MANAGER_H
