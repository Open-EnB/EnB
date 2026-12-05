// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tasks\tsk_login.h (name assumed from tsk_login.cpp)
**
**	LoginTaskClass (the client's name: tsk_login.cpp's asserts): login, galaxy list, character
**	select and creation, then a ClientTaskClass. Vtable 0xB040D4 (29 slots), 0x1148 bytes
**	(docs/kernel-map.md 3). The members are traced only as far as the rebuilt functions use them.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TSK_LOGIN_H  // NAME 2 d24 [tsk_login.h]: header name assumed from the client's tsk_login.cpp
#define TSK_LOGIN_H

#include "..\..\kernel\kernel.h"
#include "tsk_game.h"
#include "..\..\shared\unknown_login_data.h"		// CharacterInfoClass, the data interfaces
#include "..\..\common\unknown_galaxy.h"			// LoginGalaxyClass
#include "..\..\shared\avatar_desc.h"				// AvatarDescClass
#include "..\..\shared\shipcust_desc.h"				// ShipCustomizationDesc
#include "..\avatar_file.h"						// CharacterCreatorClass, LoginNameDataClass
#include "..\..\packets\pkgloballogin.h"			// GlobalLoginPacketClass, LoginTicketInfoClass
#include <string>
#include <list>
#include "vector3.h"
#include "vector2.h"
#include "wwstring.h"

class ConnectionClass;
class GlobalSetReferrerResponsePacketClass;
class GlobalErrorPacketClass;
class LinearBuffer;
class InputDispatcherClass;
class LoginTaskClass;

// The character view (charview.cpp: constructor 0x678450, 0x514 bytes), declared only as far as
// LoginTaskClass uses it.
class MessageBoxClass	// NAME 3 agree qwen+sonnet; was CharacterViewUnknown34Class: neutral (D10): what CharacterViewClass +0x34 points to
{
public:
	virtual void Unknown_00();
	virtual void Unknown_04();
	virtual void Unknown_08();
	virtual void Unknown_0C();
	virtual void Unknown_10();
	virtual void Unknown_14();
	virtual void Unknown_18();
	virtual void Unknown_1C();
	virtual void Unknown_20();
	virtual void Unknown_24();
	virtual void Unknown_28();
	virtual void Unknown_2C();
	virtual void Unknown_30();
	virtual void Unknown_34();
	virtual void Unknown_38();
	virtual void Unknown_3C();
	virtual void Unknown_40();
	virtual void Unknown_44();
	virtual void Unknown_48();
	virtual void Unknown_4C();
	virtual void Unknown_50();
	virtual void Unknown_54();
	virtual void Unknown_58();
	virtual void Unknown_5C();							// +0x5C: before each message box
	void Unknown_588A70(const char *button, int a, const char *text, int width, int b, int c);	// 0x588A70: a message box  // NAME 1 [button, text, width]: 'OK', the message, 320
	bool Is_HTML() { return stricmp(Type, "HTML") == 0; }	// (LoginTaskClass::Run: inline, the client computes the name in eax)  // NAME 3 agree qwen+sonnet: what it tests
	int Unknown_5890B0(const char *button);				// 0x5890B0: the button pressed ('OK', 'OK_SMALL', 'CANCEL', 'HTML')

	char Unknown004[0x7C - 0x04];						// +0x04
	bool Unknown07C;									// +0x7C: LoginTaskClass::Run looks at the buttons when set
	char Unknown07D[0x18C - 0x7D];						// +0x7D
	char Type[4];									// +0x18C: a name, compared with 'HTML'	// NAME 3 agree qwen+sonnet; was Unknown18C
};

// The character view: charview.cpp's CharacterViewClass (charview.h; its +0x1B4 is the mode's screen, an
// intrface.cpp InterfaceMemberClass)
#include "..\charview.h"



// What LoginTaskClass +0x0C points to: inpdsp.cpp's input dispatcher (P-H18-1)
#include "..\..\input\inpdsp.h"

#include "..\smouse.h"	// LoginUnknown18Class, the software mouse

class LoginTaskClass : public KernelTaskClass
{
public:
	LoginTaskClass();									// 0x767240 (no caller: Step 14)
	LoginTaskClass(int mode);							// 0x7675D0  // NAME 3 agree qwen+sonnet [mode]: MenuTask passes 1, or 9 (0x5FAE70 and not 0x5FAD50)
	virtual ~LoginTaskClass();							// +0x04 0x7675A0 / 0x767A20
	virtual LoginTaskClass *As_Login_Task() { return this; }		// +0x08 0x767560 (the base's returns 0)  // NAME 5 thunk confirmed; was Unknown_08: returns this
	virtual bool Accept_Focus();						// +0x28 0x767CE0 ('LoginTask: accepting focus.')
	virtual bool Yield_Focus();							// +0x2C 0x767D30 ('LoginTask: yielding focus.')
	virtual void Run();									// +0x30 0x767F50 ('LoginTask::Run')
	virtual int Get_Run_Interval();							// +0x34 0x767D70	// NAME 3 agree qwen+sonnet; was Get_Interval
	virtual void Pre_Run();								// +0x38 0x767DA0
	virtual void Render();								// +0x3C 0x767EE0
	virtual bool Should_Delete() { return true; }	// +0x44 0x767580	// NAME 5 thunk confirmed; was Delete_On_Remove
	virtual void Unknown_48(AvatarDescriptionClass *a, ShipCustomizationDesc *b, int galaxy, bool c);	// +0x48 0x7689E0 (the FAIL_IF 'Galaxies.empty()'): sends the character creation	// NAME 1 neutral [a 1, b 1, galaxy 2, c 1]
	virtual bool Unknown_4C();							// +0x4C 0x768B00: the ticket step
	virtual void Unknown_50();							// +0x50 0x7683F0
	virtual void Go_Next_Step();						// +0x54 0x769500 (S)
	virtual void Go_Back_Step();						// +0x58 0x769680 (S)
	virtual void Unknown_5C();							// +0x5C 0x769400
	virtual void Set_Step(int step, bool force);		// +0x60 0x7694D0: not past step 16 unless forced  // NAME 3 agree qwen+sonnet: what it does
	virtual bool Unknown_64();							// +0x64 0x7698E0
	virtual void Process_Packets();						// +0x68 0x7683A0: the global connection's  // NAME 3 agree qwen+sonnet: what it does
	virtual void Quit();							// +0x6C 0x769360	// NAME 5 thunk probable; was Unknown_6C
	virtual void Create_Character_View();				// +0x70 0x769D60  // NAME 3 agree qwen+sonnet: what it does

	int Get_Selected() { return(Selected); }			// 0x55D860 (out of line in ui_avsel.cpp's window, called by its 0x55D060)  // NAME 3 agree qwen+sonnet: what it returns
	AvatarDescriptionClass *Get_Avatar_Descs() { return(AvatarDescs); }	// 0x55D880 (likewise)  // NAME 3 agree qwen+sonnet: what it returns
	bool Is_Registered_Character() { CharacterInfoClass *c = &Characters[Selected]; return c->ID != 0 && c->Galaxy_ID >= 0; }	// (through the slot's address: 0x769500 / 0x7683F0 re-read the ID as the client) (the assert '!Is_Registered_Character()')  // NAME 2 builder [Galaxy_ID 1, c 1]: 0x769400 looks it up in the galaxies
	void Unknown_7692A0();								// 0x7692A0 ('Avatar %d selected.  Ticket request sent.')
	void Unknown_7693E0();								// 0x7693E0: Step 17
	void Set_Username(const char *name);				// 0x7697A0 (ClientTaskClass hands it back)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Password(const char *password);			// 0x7697E0  // NAME 3 agree qwen+sonnet [password 3 agree]: what it does
	void Show_Message(const char *text);				// 0x769820: an 'OK' box, then step 15  // NAME 3 agree qwen+sonnet: what it does
	void Show_Message(const char *text, const char *button);	// 0x769870  // NAME 3 agree qwen+sonnet: what it does
	void Close_Global_Connection();						// 0x769CE0  // NAME 3 agree qwen+sonnet: what it does
	void Delete_Character_View();						// 0x769D20  // NAME 3 agree qwen+sonnet: what it does
	bool Fetch_EA_Ticket();								// 0x76A7B0 ('AuthLogin': kcom's authFactory / iauth)  // NAME 3 agree qwen+sonnet: what it does
	void Start_Game();									// 0x769E70 (step 16: 'LoginTask: removing self.', the ClientTaskClass)  // NAME 3 agree qwen+sonnet: what it does
	void Unknown_76A370();								// 0x76A370 (step 18: the fast start, Unknown108C's states 1-3: 'LoginTask: Request Character List.')
	void Save_Login_Name();								// 0x76AD30: login.ini's LOGIN_DATA Name  // NAME 3 agree qwen+sonnet: what it does
	void Load_Login();									// 0x76ADD0: login.ini, -LOGIN, -PASSWORD  // NAME 3 agree qwen+sonnet: what it does
	void Unknown_768CB0(CharacterInfoClass *characters, AvatarDescriptionClass *unknown);	// 0x768CB0: the avatar list's five characters (0x90 bytes each) and five 0x10C entries	// NAME 1 neutral [characters 2, unknown 1]
	void Set_Galaxies(const std::list<LoginGalaxyClass> &galaxies);	// 0x769110 (inlined in the avatar list's handler)  // NAME 3 agree qwen+sonnet: what it does
	void Handle_Global_Error(GlobalErrorPacketClass *packet);	// 0x76B000 (GlobalErrorPacketClass's handler)  // NAME 3 agree qwen+sonnet: what it does
	void Handle_Global_Login(GlobalLoginPacketClass *packet);	// 0x76B170 (inlined in the packet's Process_Packet: 'GlobalLoginPacketClass recv')  // NAME 3 agree qwen+sonnet: what it does
	void Send_Referrer(const char *name);				// 0x76B330: opcode 119 (called by 0x55D060: 'Sorry, you cannot refer yourself.')  // NAME 3 agree qwen+sonnet: what it does
	void Handle_Referrer_Response(GlobalSetReferrerResponsePacketClass *packet);	// 0x76B2F0 (inlined in the packet's Process_Packet)  // NAME 3 agree qwen+sonnet: what it does
	void Kill_Kernel();									// 0x769E40 ('LoginTask: killing kernel and exiting the game')  // NAME 3 agree qwen+sonnet: what it does

	InputDispatcherClass *InputDispatcher;					// +0x0C	// NAME 3 agree qwen+sonnet; was Unknown000C
	CharacterViewClass *CharacterView;					// +0x10 (the FAIL_IFs '!CharacterView')
	bool Unknown0014;									// +0x14: Set_Step sets it
	LoginUnknown18Class *Mouse;					// +0x18	// NAME 3 agree qwen+sonnet; was Unknown0018
	bool Done;											// +0x1C NAME 2: Yield_Focus yields only when it is set
	bool Unknown001D;									// +0x1D: Run's step 8 goes on to step 2 when it is set
	int Unknown0020;									// +0x20
	int Step;											// +0x24 NAME 1: Set_Step's (Go_Next_Step, Go_Back_Step)
	int Previous_Step;									// +0x28 NAME 1: Go_Next_Step / Go_Back_Step keep the step they leave
	ConnectionClass *GlobalConnection;					// +0x2C (the asserts 'GlobalConnection')
	bool Connected;									// +0x30	// NAME 3 agree qwen+sonnet; was Unknown0030
	int Unknown0034;									// +0x34
	CharacterTicketClass Ticket;									// +0x38 NAME 1: handed to ClientTaskClass::Init (step 16)  // NAME 2 builder
	CharacterInfoClass Characters[5];					// +0x80 NAME 1: the character list's slots (Selected indexes them)	// NAME 2 builder
	AvatarDescriptionClass AvatarDescs[5];				// +0x350	// NAME 3 agree qwen+sonnet; was Unknown0350
	ShipCustomizationDesc ShipDescs[5];				// +0x88C	// NAME 3 agree qwen+sonnet; was Unknown088C
	std::list<LoginGalaxyClass> Galaxies;				// +0xF6C (the FAIL_IF 'Galaxies.empty()')	// NAME 3 agree qwen+sonnet
	unsigned long Galaxy_Address;						// +0xF78 NAME 1: the selected character's galaxy's (0x769400)
	char EATicket[0x101];								// +0xF7C (the assert 'sizeof(EATicket) > strlen(response.Get_Ticket()) + 1': 0x101)
	char Unknown107D[0x1080 - 0x107D];					// +0x107D
	int Selected;										// +0x1080 NAME 1: the selected character's slot
	char *Username;										// +0x1084 NAME 1: Set_Username's (nstrdup)
	char *Password;										// +0x1088 NAME 1: Set_Password's (nstrdup)
	int Unknown108C;									// +0x108C: the fast start's state (0x76A370)
	int Error;											// +0x1090 NAME 1: the global error packet's code (0x76B000)
	char Unknown1094[0x1098 - 0x1094];					// +0x1094
	LoginTicketInfoClass Ticket_Info;					// +0x1098 NAME 1: what the ticket packet's handler 0x76B170 fills
	// +0x1134: Ticket_Info's tail padding (LoginTicketInfoClass is 0xA0 bytes)
	bool ReferralAvailable;									// +0x1138: cleared by referrer results 1 and 2	// NAME 3 agree qwen+sonnet; was PlayerID
	char Unknown1139[0x113C - 0x1139];					// +0x1139
	int ReferralPoints;									// +0x113C: the login packet's +0xB4 less its +0xB8 (0x76B170)	// NAME 3 agree qwen+sonnet; was LocalIDCounter
	int Referrer_Result;								// +0x1140 NAME 1: the referrer response's 'Result='
	char Unknown1144[0x1148 - 0x1144];					// +0x1144
};

#endif
