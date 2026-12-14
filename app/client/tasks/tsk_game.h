// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tasks\tsk_game.h (name assumed from tsk_game.cpp)
**
**	ClientTaskClass (its strings: 'ClientTask::Run'; tsk_game.cpp's asserts name its members): the
**	game's task. It joins the master server (MODE_JOIN), waits for the redirect to a sector server
**	(MODE_WAIT_FOR_REDIRECT), runs the sector through SpaceClientClass (MODE_SECTOR) and, when that ends,
**	hands the kernel back to a new LoginTaskClass. Vtable 0xB03FF4, 0xA8 bytes (docs/kernel-map.md 3).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TSK_GAME_H  // NAME 2 d24 [tsk_game.h]: header name assumed from the client's tsk_game.cpp
#define TSK_GAME_H

#include "..\..\kernel\kernel.h"
#include <string>
#include <map>
#include "..\..\shared\unknown_login_data.h"		// CharacterTicketClass

class ConnectionClass;
class SpaceClientClass;

class ClientTaskClass : public KernelTaskClass		// NAME 2 d24: the client's 'ClientTask' (its profile label) in LoginTaskClass's form (D24)
{
public:
	enum {
		MODE_JOIN,										// the asserts' names
		MODE_WAIT_FOR_REDIRECT,
		MODE_SECTOR,
		MODE_LEAVING									// NAME 3 agree qwen+sonnet: Run waits for the UDP manager or 5 s, then a LoginTaskClass
	};

	ClientTaskClass(const std::string &username, const std::string &password);	// 0x765F80  // NAME 2 [username, password]: LoginTaskClass's 0x7697A0 / 0x7697E0 get them back
	virtual ~ClientTaskClass();							// +0x04 0x766190 / 0x7661C0
	virtual ClientTaskClass *As_Client_Task() { return this; }		// +0x0C 0x766150 (the base's returns 0)  // NAME 5 thunk confirmed; was Unknown_0C: returns this
	virtual bool Accept_Focus();						// +0x28 0x7665A0
	virtual bool Yield_Focus();							// +0x2C 0x7665F0
	virtual void Run();									// +0x30 0x766630 ('ClientTask::Run')
	virtual int Get_Interval();							// +0x34 0x7671E0	// NAME 5 thunk confirmed; was Get_Run_Interval
	virtual void Render();								// +0x3C 0x766F10
	virtual bool Shutdown();							// +0x40 0x766F80
	virtual bool Should_Delete() { return true; }	// +0x44 0x766170	// NAME 5 thunk confirmed; was Delete_On_Remove
	bool Init(KernelClass *kernel, CharacterTicketClass *ticket, const std::string &login_key, unsigned long address);	// 0x766350 (the assert 'kernel && ticket')  // NAME 1 neutral [Init 1, login_key 1, address 1, kernel 2, ticket 2]: what they are
	inline SpaceClientClass *Get_Client();						// NAME 2 builder: the task's Client at +0x78 (0x50B5B6, 0x65B842, 0x766F47)
	void Join();										// 0x7667F0 (MODE_JOIN)  // NAME 3 agree qwen+sonnet: what it does
	private: void Connect_To_Master(); public:								// 0x7668E0 ('Connecting to master server....')  // NAME 5 thunk probable; was Connect_Master
	void Wait_For_Redirect();							// 0x7669F0 (MODE_WAIT_FOR_REDIRECT)  // NAME 3 agree qwen+sonnet: what it does
	private: friend class ClientRedirectPacketClass; void Redirect_To(unsigned long ip, unsigned short port); public:	// 0x766AB0 (the redirect packet's handler calls it)  // NAME 5 thunk probable [ip 1, port 2] ; was Redirect
	private: void Process_Sector(); public:										// 0x766BD0 (MODE_SECTOR)  // NAME 5 thunk probable; was Sector
	void Leave_Sector();								// 0x767030 (inlined in Sector)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Mode(int mode);							// 0x7670A0 (the assert 'RedirectCount <= 50')  // NAME 3 agree qwen+sonnet: what it does

	int Unknown0C;										// +0x0C
	CharacterTicketClass Ticket;									// +0x10 NAME 1: Init's 'ticket'  // NAME 2 builder
	std::string Login_Key;								// +0x58 NAME 1: stored as 'lkey' (Accept_Focus)
	int Mode;											// +0x68 (the asserts 'Mode == MODE_JOIN' ...)
	int RedirectCount;									// +0x6C (the assert 'RedirectCount <= 50')
	ConnectionClass *Master_Connection;					// +0x70 (the asserts)
	unsigned long Address;								// +0x74 NAME 1: the master server's, or 0 for network.ini's
	SpaceClientClass *Client;									// +0x78 (the asserts 'Client')
	int Unknown7C;										// +0x7C
	std::string Username;								// +0x80 NAME 1: handed back to the next LoginTaskClass
	std::string Password;								// +0x90 NAME 1: as Username
	long Timeout;										// +0xA0 NAME 1: MODE_LEAVING's deadline (time() + 5)
	int UnknownA4;										// +0xA4
};

// (tsk_game.cpp's callees: unknown_log.h, udpconn.h, ui_registration.h, network_ini.h)

class RenderObjClass;





// The store's browsers (0x7C97B0 adds them in this order, under these DX8WebBrowser names; 8 is "none"). Trap: without a declaration here ui_radio_main.cpp loses 0x5E9410 (this header's declaration count; verify's path only)
enum BrowserType {										// NAME 1 [BrowserType and its values]: after the browsers' names in 0x7C97B0
	BROWSER_RNW = 0,
	BROWSER_SUPPORT,
	BROWSER_BUG,
	BROWSER_PIT,
	BROWSER_PRIVACY,									// ui_registration.cpp opens it (4)
	BROWSER_CREDITS,
	BROWSER_HELP,
	BROWSER_HTMLDIALOG,									// the message box's (7)
	BROWSER_COUNT
};

class SettingsStoreClass;								// settings_store.h  // NAME 3 agree qwen+sonnet
#include "..\option.h"								// OptionClass, option.cpp's object at 0xBE8B38 (D107)
// fontDatabase (0xBE67B8, FontDatabaseClass *): fontdatabase.h declares it (one declaration since run 2026-11-29)

#endif
