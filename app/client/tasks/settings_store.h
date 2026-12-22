// Earth & Beyond client (reconstruction): ATL game dispatch COM object and settings store.
// Extracted from tsk_game.h so ATL and MIDL headers stay scoped to settings_store callers.
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SETTINGS_STORE_H	// NAME 2 builder: header guard for settings_store.cpp
#define SETTINGS_STORE_H

#include <windows.h>
#include <ole2.h>
#include <atlbase.h>
extern CComModule _Module;								// 0xBE87E8  // NAME 2 builder: ATL module instance
#include <atlcom.h>
#include "gamedispatch.h"
#include <string>
#include <map>
// (tsk_game.h: included by the .cpp; the client's object of 0x7C96F0 has no __stl_prime_list copy)

class RenderObjClass;
class AABoxClass;

// One browser the store can open (0x2C bytes; the constructor 0x7C97B0 adds eight, ids 0-7; 8 is "none")
struct BrowserInfoStruct								// NAME 3 agree qwen+sonnet; was Unknown_7C9F00Struct: neutral (D10)
{
	BrowserInfoStruct();								// 0x7CAB30 (inline, in settings_store.cpp)  // NAME 3 agree qwen+sonnet: constructor
	BrowserInfoStruct(int id, const char *name, const char *url, int options, int update_ticks);	// 0x7C9F00 (inline)  // NAME 1 [id, name, url, options, update_ticks]: the fields they set
	~BrowserInfoStruct();								// 0x7CA0D0 (inline, in settings_store.cpp: the client emits it after 0x7C9F00, before ??_G SettingsStoreClass, as a user-declared one; the implicit one comes after the maps' destructors)  // NAME 2 builder: destructor

	int Id;												// +0x00 (the map's key)  // NAME 3 agree qwen+sonnet: what it is
	std::string Name;									// +0x04 ('SUPPORT', 'PRIVACY', ...: DX8WebBrowser's browser name)  // NAME 3 agree qwen+sonnet: what it is
	int UpdateTicks;									// +0x14 (CreateBrowser's updateticks)  // NAME 3 agree qwen+sonnet: the argument it is passed as
	int Options;										// +0x18 (CreateBrowser's options)  // NAME 3 agree qwen+sonnet: the argument it is passed as
	std::string Url;									// +0x1C  // NAME 3 agree qwen+sonnet: what it holds
};

// The object the browsers get as their game dispatch (window.external): ATL's CComObject<GameDispatch>
// aggregating CreateStdDispatch over the embedded type library (table 0xB07350; base 0xB07368).
template <class T> class GameDispatchBaseClass :							// NAME 2 builder: base owning Dispatch/TypeInfo (vtable 0xB07368; was Unknown_7C9CD0Class); a class template over its derived class (ATL style): the client emits its deleting destructor 0x7CD730 in the template pass  // PLACEMENT: provisional (D137): a class template for 0x7C9CD0 / 0x7CD730 by the ??_G in the template pass; the client's ATL base would place it
	public CComObjectRootEx<CComSingleThreadModel>,
	public IGameDispatch
{
public:
	GameDispatchBaseClass();							// 0x7C9CD0 (inline, in settings_store.cpp; inlined into GameDispatch's constructor)  // NAME 2 builder: constructor
	virtual ~GameDispatchBaseClass()	// NAME 2 builder: destructor
	{
		if (TypeInfo != NULL) {
			TypeInfo->Release();
		}
		if (Dispatch != NULL) {
			Dispatch->Release();
		}
	}					// +0x10: 0x7CD730 (the deleting destructor, among CComObject<GameDispatch>'s template instances)  // NAME 2 builder: destructor

	IUnknown *Dispatch;									// +0x08 (CreateStdDispatch's)  // NAME 3 agree qwen+sonnet: what it holds
	ITypeInfo *TypeInfo;								// +0x0C (the client's own type library's, IID_IGameDispatch)  // NAME 3 agree qwen+sonnet: what it holds
};

class ATL_NO_VTABLE GameDispatch :					// NAME 5 thunk confirmed: 7 of its 10 off slots land near (ctor 0x7C9CD0, get_AudioInfo, the CComObject members; IM8 subchk.py); was GameDispatchClass, Unknown_7CD500Class
	public GameDispatchBaseClass<GameDispatch>
{
public:
	GameDispatch() {}								// 0x7C9CD0 (out of line, called by 0x7C97B0: the client emits it right after its caller, with ~_bstr_t, as a user-declared inline; the implicit one comes among the template instances)  // NAME 2 builder: constructor
BEGIN_COM_MAP(GameDispatch)	// NAME 2 builder: ATL COM map
	COM_INTERFACE_ENTRY(IGameDispatch)
	COM_INTERFACE_ENTRY_AGGREGATE(IID_IDispatch, Dispatch)
END_COM_MAP()

	STDMETHOD(get_AudioInfo)(BSTR *pVal);				// 0x7C96F0 (unknown_7c96f0.cpp)  // NAME 5 string [pVal 5 string]: client TYPELIB 1 (was Unknown_0C)
};

class SettingsStoreClass								// NAME 3 agree qwen+sonnet; was Unknown_7CA2D0Class: the settings store 0x7CA2D0 returns; table 0xB0734C, 0x70 bytes
{
public:
	SettingsStoreClass();								// 0x7C97B0 (the constructor; the accessor 0x7CA2D0 runs it once)  // NAME 3 agree qwen+sonnet: constructor
	virtual ~SettingsStoreClass();						// 0x7CA340 (0x7CA160)  // NAME 3 agree qwen+sonnet: destructor
	void Set_String(const char *key, const char *value);	// 0x7CCB30  // NAME 3 agree qwen+sonnet [key 1 neutral, value 1 neutral]: what it does
	void Set_Int(const char *key, int value);			// 0x7CCE80 ('%d')  // NAME 3 agree qwen+sonnet [key 1 neutral, value 1 neutral]: what it does
	void Set_Int64(const char *key, __int64 value);		// 0x7CCED0  // NAME 3 agree qwen+sonnet [key 1 neutral, value 1 neutral]: what it does
	void Set_LKey_URL(const char *url);					// 0x7CB610 (LoginTaskClass::Fetch_EA_Ticket: auth.ini's LKeyUrl)  // NAME 3 agree qwen+sonnet [url 1 neutral]; was Unknown_7CB610
	void Unknown_7CB6F0(int force);						// 0x7CB6F0 (the tasks' per-frame poll: the lkey check thread started when a deadline passed, its result collected)  // NAME 3 agree qwen+sonnet [Unknown_7CB6F0 1 neutral, force]: lets the +0x38 / +0x3C deadlines start it (the game task's 1)
	bool Start_Check_Thread(int which);					// 0x7CB8A0 (starts the check thread unless one runs)  // NAME 3 agree qwen+sonnet [which 1 neutral]; was Unknown_7CB8A0: neutral (D10)
	bool Open_Browser(int id, RenderObjClass *object, const char *url);	// 0x7CA5C0 (ui_registration.cpp 0x5FB030: 4, its 'LABEL_TEXT', NULL): opens browser 'id' over the object's box  // NAME 3 agree qwen+sonnet [id 1 neutral, object 1 neutral, url 1 neutral]; was Unknown_7CA5C0: neutral (D10)
	bool Unknown_7CAD00(int id, const AABoxClass &box, const char *url);	// 0x7CAD00: as 0x7CA5C0, over a box  // NAME 1 [Unknown_7CAD00, id, box, url]: neutral (D10)
	bool Unknown_7CA570(int id);						// 0x7CA570 (DX8WebBrowser::Is_Browser_Open)  // NAME 1 [Unknown_7CA570, id]: neutral (D10)
	void Unknown_7CB240(int id);						// 0x7CB240 (DX8WebBrowser::DestroyBrowser)  // NAME 1 [Unknown_7CB240, id]: neutral (D10)
	void Navigate_Browser(int id, const char *url);		// 0x7CB290 (DX8WebBrowser::Navigate)  // NAME 3 agree qwen+sonnet [id 1 neutral, url 1 neutral]; was Unknown_7CB290: neutral (D10)
	void Unknown_7CB2E0(const char *url, bool force);	// 0x7CB2E0 (sets the exit URL, when none is set or forced)  // NAME 3 agree qwen+sonnet [force, Unknown_7CB2E0 1 neutral, url 1 neutral]: neutral (D10)
	void Unknown_7CBC60(const BrowserInfoStruct &browser);	// 0x7CBC60 (adds or replaces a browser)  // NAME 1 [Unknown_7CBC60, browser]: neutral (D10)
	BrowserInfoStruct Get_Browser(int id);				// 0x7CC1B0 (a copy of browser 'id')  // NAME 3 agree qwen+sonnet [id 1 neutral]; was Unknown_7CC1B0: neutral (D10)
	void Set_Browser_URL(int id, const char *url);		// 0x7CC630 (sets browser 'id's URL)  // NAME 3 agree qwen+sonnet [id 1 neutral, url 1 neutral]; was Unknown_7CC630: neutral (D10)
	std::string Get_Settings_Query();					// 0x7CC890 (the settings as 'key=value&key=value': CreateBrowser's query data)  // NAME 3 agree qwen+sonnet; was Unknown_7CC890: neutral (D10)
	std::string Get_String(const char *key);			// 0x7CCF20 (0x7CB8F0: 'lkey')  // NAME 3 agree qwen+sonnet [key 1 neutral]: what it returns
	static unsigned long __stdcall Check_Thread_Proc(void *store);	// 0x7CB8F0: the check thread (WinInet, 'ENBCLIENT'; the reply starting 'Success': 1)  // NAME 3 agree qwen+sonnet [store 3 agree]; was Unknown_7CB8F0: CreateThread's parameter
	void Unknown_7CB3D0();								// 0x7CB3D0 (WinMain's shut-down: ShellExecuteEx, 'Earth & Beyond will now exit to allow you to check your E-Mail')  // NAME 1 [Unknown_7CB3D0]: neutral (D10)
	const char *Get_Dispatch_Text();					// 0x7CB4E0 (the text the browsers' pages read through the dispatch object)  // NAME 3 agree qwen+sonnet; was Unknown_7CB4E0: neutral (D10)

	std::map<int, BrowserInfoStruct> Unknown04;			// +0x04: the browsers by id  // NAME 1: neutral (D10)
	CComObject<GameDispatch> Unknown14;			// +0x14: the browsers' game dispatch  // NAME 1: neutral (D10)
	std::string Unknown24;								// +0x24: the URL 0x7CB3D0 opens at exit (its length at +0x2C: LoginTaskClass::Quit tests it)  // NAME 1: neutral (D10)
	bool Unknown34;										// +0x34 (the chat panel's slot +0x68 0x563280: set, no Online Manual): a browser is open  // NAME 1: neutral (D10)
	bool Get_Unknown34() { return(Unknown34); }			// the chat panel's tests read it through an inline getter (0x563280, 0x569A00: the flag in al)  // NAME 1 [Get_Unknown34]: neutral (D10)
	unsigned int NextLKeyCheckTime;						// +0x38: a GetTickCount deadline (mode 1)	// NAME 3 agree qwen+sonnet; was Unknown38
	unsigned int Unknown3C;								// +0x3C: a deadline (mode 3; zero: none)  // NAME 1: neutral (D10)
	unsigned int Unknown40;								// +0x40: a deadline (mode 2)  // NAME 1: neutral (D10)
	unsigned int Unknown44;								// +0x44: a deadline (mode 4; zero: none)  // NAME 1: neutral (D10)
	void *Unknown48;									// +0x48: the check thread's handle  // NAME 1: neutral (D10)
	int Unknown4C;										// +0x4C: which deadline started it (1-4)  // NAME 1: neutral (D10)
	std::string Unknown50;								// +0x50: the lkey URL's format (0x7CB610's; empty: no checks)  // NAME 1: neutral (D10)
	std::map<std::string, std::string> Settings;		// +0x60: the settings (Set_String / Get_String's canonicalised keys and values)  // NAME 3 agree qwen+sonnet; was Unknown60: neutral (D10)
};

SettingsStoreClass *Settings_Accessor();					// NAME 2 builder: order-fit, provisional: returns the function-static instance; was Unknown_7CA2D0 (bsskey: its guard $S88, key 109, must sort after ExitParams and below $S90: 614..828; about 40 names x 11 variable names tried, 6 fit, no Get_ one: the budget scan reads Get_* calls as dead reads; the class name SettingsStoreClass is itself open (bounty))

#endif
