// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\sclient.h (name assumed from SpaceClientClass::Process_Packets)
**
**	SpaceClientClass, the game's client object (0x14F8 bytes, constructor 0x7405E0, destructor 0x740BB0, vtable
**	0xB03240: the base's 23 slots and three): the client base ClientClass (client.h, client.cpp) at +0x00,
**	the client's options SpaceClientOptionsClass (soptions.h, vtable 0xB0323C) at +0x1150. The layout is the
**	constructor's, the destructor's and Init's (docs/kernel-map-step9.md 2.2, D90 9d); the members'
**	classes are named after the file of their constructor where it is known (D24), declared as far as
**	sclient.cpp uses them. cpacket.cpp's handlers are the packets' Process_Packet(SpaceClientClass *) (VirtualPacketClass
**	slot +0x08), called by Process_Packets.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SCLIENT_H  // NAME 2 d24 [sclient.h]: header name assumed from the class
#define SCLIENT_H

#include "client.h"
#include "soptions.h"
#include "tasks\tsk_game.h"
#include "vector.h"
#include "vector2.h"
#include "vector3.h"
#include "intersec.h"
#include "intrface.h"
#include "w3derr.h"
#include <deque>
#include <vector>
#include <hash_map.h>
#include "refcount.h"
#include "slist.h"
#include "..\shared\land_lighting.h"
#include "..\shared\money.h"		// MoneyType (UIPTradeClass +0xE0)

struct KernelEventClass;			// kernel.h: an input event (16 bytes)
class InputDispatcherClass;		// tsk_login.h: inpdsp.cpp's input dispatcher (0x18 bytes)
class LoginUnknown18Class;		// tsk_login.h: the software mouse (0x30 bytes, 0x514FE0)
class Font3DInstanceClass;
class FileClass;
class RefCountClass;
class LayerClass;
class StarmapPIPClass;	// starmap_pip.h: what the PDA's +0xA8 object's 0x7C8DB0 returns (its +0xA0)
#include "..\shared\referral.h"	// the referral rewards SClient 0x751460 sums (ReferralRewardsClass, BuddyRewardStruct)














class MainViewClass;
class CameraClass;
class SceneClass;
class LandClass;
class SimpleSceneClass;
class DazzleLayerClass;
class ScriptedMovieLineClass;			// one line of the script (scriptedmovieline.h)
// (the scripted movie's effects are eff_o.cpp's EffectClass: scriptedmovie.cpp includes eff_o.h first)
// a timed effect of the scripted movie (8 bytes, in a vector at +0x148)
struct ScriptedMovieEffectStruct	// NAME 1: neutral (D10)
{
	int ID;												// +0x00: the effect's id  // NAME 2: what Unknown_50 gets
	unsigned int EndTime;								// +0x04  // NAME 2: what 0x807520 compares
};
class LightClass;
class StarFieldClass;
class OrbitalManagerClass;
class Vector4;
class MainViewOrbitalCallbackClass;
class GutterRadarClass;
class MainViewDazzleHandlerClass;
class WWProfileIterator;
class Render2DTextClass;
class MusicManagerClass;		// audio\musicmanager.h (constructor 0x439E40, 0x1FC bytes)
class CameraManagerClass;		// NAME 2 d24: class-from-file (D24) for camera_manager.cpp (constructor 0x798D20, 0x4C bytes)
class ChatPanelInterface;			// NAME 5: the client's RTTI (the receiver in MemberCallback<OptionFontInterface, ChatPanelInterface, ...> 0xB7D308 and MemberCallback<ChatWindowInterface, ChatPanelInterface, ...> 0xB7D408); ui_chat_panel.cpp's (constructor 0x561DD0, 0x268 bytes)
class GroupInterface;			// NAME 2 d24: class-from-file (D24) for ui_group.cpp (the main view's +0x1D8; cpacket.cpp: CLIENT_CHAT_EVENT 165)
class LineDisplayInterface;		// NAME 2 d24: class-from-file (D24) for ui_line_display.cpp (constructor 0x5A5410, 0x100 bytes)
class PDAInterface;		// NAME 2 d24: class-from-file (D24) for pdaint.cpp (constructor 0x693140, 0xC0 bytes)
class BridgeInterface;			// NAME 5: the client's RTTI (bridge_int.h; constructor 0x53B040, 0xC4 bytes)
class HotKeysInterface;			// NAME 2 d24: class-from-file (D24) for ui_hot_keys.cpp (constructor 0x59C6F0, 0x84 bytes)
class SpaceTalkTreeInterface;		// NAME 2 d24: class-from-file (D24) for ui_talkt_space.cpp (constructor 0x64F310, 0x184 bytes)
class GalaxyMapClient;		// NAME 2 d24: class-from-file (D24) for galaxy_map_client.cpp (constructor 0x7A4830, 0xCC bytes)
class TargetSelectClass;			// NAME 2: the asserts' 'targeting' (mainview.cpp, ui_mfd.cpp, ui_group.cpp); constructor 0x7C6120, 0x14 bytes
class PlayerAuxDataClass;
class SClientUnknown12C4Class;	// NAME 1: neutral (D10): the elements of SpaceClientClass +0x12C4
class DecalLibraryClass;	// NAME 1: neutral (D10): 0xB8 bytes, destructor 0x618A50; decal.cpp's 0x75BE00 loads the decal INIs into it
class EnvMapManagerClass;	// NAME 2 d24: by convention (D24) from the client's env_map_manager.cpp: 0x24 bytes, an INIClass at +0x14; env_map_manager.cpp's 0x760360 loads 'envmaps.ini' into it
class SClientUnknown12BCClass;	// NAME 1: neutral (D10): what SpaceClientClass +0x12BC points to (a virtual destructor)
class FontSys;					// fontmanager.h: the text objects (CLIENT_DAMAGE 100 makes them, cpacket.cpp; constructor 0x6D47C0)
class SectorSoundClass;		// audio\sectorsound.h: what SpaceClientClass +0x1330 points to (0x58 bytes, destructor 0x43C560)
class ProjDecalManagerClass;		// NAME 2 d24: class-from-file (D24) for proj_decal_manager.cpp (0x763050 loads 'proj_dec.ini' into it; 0x10 bytes, one vector)
class AvatarClass;	// avatar.h: the values of SpaceClientClass +0x1394 (0x77B870's 0x384 bytes)




class AvatarDescriptionClass;				// avatar_desc.h
struct GuildRankNameStruct;			// pkguildranknamesrequestclient.h

// verbmanager.h's verb manager (0x14 bytes): SpaceClientClass::Init creates it, the verb packets update it
// (blank lines: the class moved to verbmanager.h, the lines below keep their numbers)
class VerbManagerClass;









// the interface objects: intrface.h's InterfaceMemberClass (P-LD4-1); view.cpp's list holds them
class UIViewClass;

// ui_talkt.cpp's talk tree: ui_talkt.h, included below after its base MeshInterfaceClass

class TalkTreeInterface;














// what every view holds at +0x34 (0x1F8 bytes, constructor 0x5875C0, table 0xAF1180): the message box (dialogbox.ini's
// sections by type: Header%d lines, Option%d buttons with Key%d keys; the "HTML" type opens the settings store's browser 7).
// Its functions: unknown_msgbox.cpp (interim placement, D137)
class DynamicWindowClass;
class DynamicWindowElement;
class GadgetClass;
class INIClass;
#include "..\kernel\kernel.h"
struct ViewUnknown34MessageStruct	// NAME 1: neutral (D10): a box queued while one is shown (0x10 bytes, 0x589140)
{
	ViewUnknown34MessageStruct();						// 0x587540 (out of line, no caller: inlined in 0x589140)  // NAME 1 neutral: the class's constructor (its class name is neutral)
	~ViewUnknown34MessageStruct();						// 0x587570
	char *Type;											// +0x00 (nstrdup)  // NAME 1: 0x588A70's argument
	char *Text;											// +0x04 (nstrdup)  // NAME 1: 0x588A70's argument
	bool FollowMouse;									// +0x08  // NAME 1: 0x588480 centres the box on the pointer
	bool HideOnKey;										// +0x09  // NAME 1: 0x588A20 hides the box instead of keeping the key
	int Width;											// +0x0C  // NAME 1: the text's split width (0x588DC0)
};
class DialogBoxInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was ViewUnknown34Class: 7 of 12 slots land, chance 3.9e-14 over 1.29M (NS 2026-12-04)
{
public:
	DialogBoxInterface(UIViewClass *view, LayerClass &layer);	// 0x5875C0 (0x1F8 bytes; UIViewClass's Init 0x65A820 makes it over a layer of its +0x1C scene and +0x20 camera)  // NAME 5 thunk confirmed [view 2, layer 2]  // NAME 5 thunk probable (sigpass 2026-12-05): ptrcv AB>AA: non-const LayerClass &, with the other interface constructors
	virtual ~DialogBoxInterface();						// 0x587A10 (deleting 0x587900)  // NAME 5 thunk confirmed
	bool Unknown_5898F0(float x, float y);				// 0x5898F0 (gd_text_editor.cpp's 0x6735A0: the point on one of its gadgets)  // NAME 1 [x, y]: slot +0x30's
	void Update_Browser();								// 0x588870 (UIViewClass's +0x14 0x65B470: the HTML box's browser)	// NAME 3 agree qwen+sonnet; was Unknown_588870
	void Unknown_588A70(const char *type, bool follow_mouse, const char *text, int width, bool hide_on_key, bool flush);	// 0x588A70 (102 callers; GROUP 30, DIALOG 98: "GROUP_INVITE", "OK", "YES_NO", "OK_CANCEL", "server_message")  // NAME 1 [type, follow_mouse, text, width, hide_on_key, flush]: what the function does with them
	bool Is_HTML() { return stricmp(Type, "HTML") == 0; }	// (LoginTaskClass::Run: inline, the client computes the name in eax)  // NAME 1: what it tests

	void Unknown_5896C0(const char *type);				// 0x5896C0 (ui_trade.cpp: the 'BUY_CONFIRMATION' box closed)  // NAME 1 [type]: 0x588A70's

	int Unknown_5890B0(const char *button);				// 0x5890B0 (SpaceClientClass::Do_Frame passes NULL after 'Lost connection to server.'; tsk_login.h: the button pressed)  // NAME 2 [button]: tsk_login.h's
	// (+0x04..+0x50: gclass.h's GClass slots)
	virtual void Activate();							// +0x58 0x588480 (shown, when it has options)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x588640 (SpaceClientClass::Do_Frame: the main view's, once the lost-connection box is answered; the next queued box)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x588A20 (an option's key: kept for 0x5890B0)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	void Unknown_587D50();								// 0x587D50 (dialogbox.ini's section Type: the headers and the options)
	void Unknown_588340();								// 0x588340 (the options and the headers removed)
	void Set_Message_Text(const char *text, int width);	// 0x588DC0 (the text split into the header lines)  // NAME 3 agree qwen+sonnet [text 1 neutral, width 1 neutral]; was Unknown_588DC0: 0x588A70's
	void Queue_Message(const char *type, bool follow_mouse, const char *text, int width, bool hide_on_key);	// 0x589140 (queued)  // NAME 3 agree qwen+sonnet; was Unknown_589140: 0x588A70's
	const char *Get_Font_Name(INIClass &ini);			// 0x589740 (the font: FontSize FONT_SMALL makes 16 lines of DIALOG_INFO_SMALL)  // NAME 3 agree qwen+sonnet [ini 1 neutral]; was Unknown_589740: neutral
	ViewUnknown34MessageStruct *Pop_Message();		// 0x5893F0 (the queue's front, popped; NULL when empty; no caller in the client)	// NAME 3 agree qwen+sonnet; was Unknown_5893F0
	private: void Flush_Queue(); public:									// 0x589530 (inlined in the destructor and 0x588A70)	// NAME 5 thunk probable: Flush_Queue NS: one slot of the 7 of 12 class hits, ?Flush_Queue@DialogBoxInterface@@AAEXXZ, own callers only (NS 2026-12-04)

	bool HasOptions;									// +0x84  // NAME 1: set when Option0 was found
	bool FollowMouse;									// +0x85  // NAME 1: as the message's
	bool HideOnKey;										// +0x86  // NAME 1: as the message's
	LayerClass Layer;									// +0x88 (copied in the constructor)  // NAME 2: what it is
	int OptionCount;									// +0xAC  // NAME 1: Option%d's count
	int Button;											// +0xB0 (0x5890B0 returns and clears it)  // NAME 1: tsk_login.h's 'button'
	DynamicWindowClass *Window;							// +0xB4 'DIALOG_BOX_WINDOW'  // NAME 1: the section's
	DynamicWindowClass *Info;							// +0xB8 'DIALOG_BOX_INFO'  // NAME 1: the section's
	GadgetClass *Gadget;								// +0xBC (0x6689C0 over the window)  // NAME 1: neutral
	DynamicWindowElement *Headers[16];				// +0xC0 (0x51C800 elements of FontSys texts)  // NAME 1: dialogbox.ini's 'Header%d'
	DynamicWindowClass *Options[5];						// +0x100 'DIALOG_BOX_OPTION'  // NAME 1: dialogbox.ini's 'Option%d'
	DynamicWindowElement *OptionTexts[5];			// +0x114 ('OPTION_INFO_%d')  // NAME 1: neutral
	GadgetClass *OptionGadgets[5];						// +0x128 (0x6689C0 over the option; its id the option's number)  // NAME 1: neutral
	KernelEventClass Keys[5];							// +0x13C dialogbox.ini's 'Key%d'  // NAME 1: the entries'
	char Type[0x20];									// +0x18C the dialog's type, the section (0x74F5C0 compares it; 0x1AC the queue)  // NAME 2: what 0x74F5C0 compares
	std::deque<ViewUnknown34MessageStruct *> Queue;		// +0x1AC  // NAME 1: what it holds
	bool HTML;											// +0x1DC (the type "HTML")  // NAME 1: Is_HTML's
	std::string URL;									// +0x1E0 ('about:<html>...' and the text)  // NAME 1: what 0x7CAD00 gets
	int BrowserDelay;									// +0x1F0 (3 frames from 0x588480 to the browser's open, 0x588870)  // NAME 1: what it counts
	int MaxLines;										// +0x1F4 (10; 16 with FONT_SMALL)  // NAME 1: the headers' count
};

// view.cpp's view (0x14 bytes; constructor 0x6B4480, destructor 0x6B45D0): UIViewClass's base, as far as uiview.cpp
// calls it
class UIViewClass; class CharacterViewClass; class StarbaseViewClass; class Movie3DViewClass; class Unknown65B810ViewClass;	// what slots +0x20 / +0x28 / +0x30 / +0x34 return
class ViewClass			// NAME 2 d24: class-from-file (D24) for view.cpp
{
public:
	ViewClass();										// 0x6B4480 (table 0xAFDFA4)
	virtual ~ViewClass();								// +0x00 0x6B45D0 (G_ASSERT '!InterfaceObjects.Head()'; deleting 0x6B45A0)
	virtual void Init() = 0;						// +0x04  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Init_Interface() {}						// +0x08 0x6B4540  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Render(bool on) = 0;				// +0x0C
	virtual void Shutdown();							// +0x10 0x6B46F0 (every interface object's +0x7C with 0, 0; G_ASSERT '!node')  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Process();							// +0x14 0x6B4860 (every interface object's +0x64, or +0x60 under a sort object when its +0x7C is set)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Unknown_18(bool arg) {}					// +0x18 0x514CF0 (bool: the overrides 0x67A210 / 0x69C5A0 read a byte)  // NAME 1 [arg]: neutral
	virtual UIViewClass *Unknown_1C() { return(NULL); }	// +0x1C 0x6B4560 (UIViewClass's 0x50B720 returns the view)
	virtual Unknown65B810ViewClass *Unknown_20() { return(NULL); }	// +0x20 0x514D10 (Unknown65B810ViewClass's 0x50B7E0 returns the view)  // NAME 1 neutral: the view as an Unknown65B810ViewClass, or 0 (a cast slot; its class unnamed)
	virtual UIViewClass *As_Main_View() { return(NULL); }	// +0x24 0x514D30 (the main view's 0x50B800 returns the view)  // NAME 2 builder: ui_cpit.cpp's G_ASSERT 'View->As_Main_View()'
	virtual CharacterViewClass *Unknown_28() { return(NULL); }	// +0x28 0x50B680 (charview.h's 0x6787E0 returns the character view)  // NAME 1 neutral: the character view or 0
	virtual UIViewClass *Unknown_2C() { return(NULL); }	// +0x2C 0x50B6A0 (MenuViewClass's 0x514D90 returns the view)
	virtual StarbaseViewClass *Unknown_30() { return(NULL); }	// +0x30 0x50B6C0 (sbaseview.h's 0x69B050 returns the starbase view)  // NAME 1 neutral: the starbase view or 0
	virtual Movie3DViewClass *Unknown_34() { return(NULL); }	// +0x34 0x50B6E0 (mv3dview.h's 0x7EF170 returns the 3-D movie view)  // NAME 1 neutral: the 3-D movie view or 0
	virtual int Unknown_38() { return(0); }				// +0x38 0x50B700
	virtual SimpleSceneClass *Unknown_3C() { return(NULL); }	// +0x3C 0x6B4580 (UIViewClass's 0x50B7C0: its +0x24 scene; the software mouse's Set_Scene gets it)  // NAME 1 neutral: a scene, 0 here
	void Unknown_6B4900(INIClass &ini);					// 0x6B4900 (every interface object's +0x6C; SpaceClientClass 0x745080 passes settings.ini)  // NAME 1 [ini]: what 0x745080 passes
	void Unknown_6B4940(InterfaceMemberClass *inter);	// 0x6B4940 (FAIL_IF '!inter': onto InterfaceObjects, referenced)  // NAME 2 builder [inter 2]: the FAIL_IF's
	bool Unknown_6B4990(InterfaceMemberClass *inter);	// 0x6B4990 (FAIL_IF '!inter': off InterfaceObjects, released)  // NAME 2 builder [inter 2]: the FAIL_IF's

	InputDispatcherClass *Get_Unknown04() { return(Unknown04); }	// inline (Do_Frame reads it into eax first)  // NAME 1: neutral (D10): the member it returns

	InputDispatcherClass *Unknown04;						// +0x04 (SpaceClientClass::Do_Frame: the current view's input dispatcher gets the event the client's +0x1270 didn't take, 0x429A20)
	SList<InterfaceMemberClass> InterfaceObjects;		// +0x08 (the destructor's G_ASSERT '!InterfaceObjects.Head()')  // NAME 2 builder: the assert's
};

class GadgetListManagerClass;
class ToolTipClass;
class CameraEffectsClass;

// uiview.cpp's view (0x4C bytes): the base of the six views at SpaceClientClass +0x1354..+0x1368 (the slots every one of
// them gets: the deleting destructor, +0x04 after construction, +0x10 in Shutdown)
class UIViewClass : public ViewClass	// NAME 5: the client's profile label 'UIViewClass::Render' (0x65B330, uiview.cpp's __FILE__)
{
public:
	UIViewClass(ClientTaskClass *task, int arg);			// 0x65A6C0 (table 0xAF97E4; the task to +0x14, arg to +0x18; 0x514CC0's view passes 1, 0x65B810 inlines it with 0)  // NAME 1 [task, arg]: what the callers pass
	virtual ~UIViewClass();								// +0x00 0x65A760 (Shutdown deletes through it; the main view's destructor calls it)
	virtual void Init();							// +0x04 0x65A820 (Init calls it after construction: the scenes, the cameras, the interface)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Init_Interface() {}						// +0x08 0x65A710 (Init: the main view's, +0x1358's)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Render(bool on);					// +0x0C 0x65B330 (the base's: UIViewClass::Render) Process_Packets passes true to the loading view (the main view's renders and returns a WW3DErrorType)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Shutdown();							// +0x10 0x65B4A0 Shutdown (the main view's 0x50C2F0 calls this one, past 0x65B810's 0x65B8B0)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Process();							// +0x14 0x65B470 SpaceClientClass::Do_Frame: the current view's, after Process_AI  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual UIViewClass *Unknown_1C() { return(this); }	// +0x1C 0x50B720
	virtual SimpleSceneClass *Unknown_3C() { return(Unknown24); }	// +0x3C 0x50B7C0  // NAME 1 neutral: the +0x24 scene
	virtual void Unknown_40();							// +0x40 0x65AB10 (the cameras by the view's kind +0x18, then the view plane 0x65B570)
	virtual LoginUnknown18Class *Unknown_44() { return(NULL); }	// +0x44 0x514D50 (Unknown65B810ViewClass's 0x65B8D0: the client's software mouse)  // NAME 1 neutral: the client's software mouse, 0 here
	virtual SimpleSceneClass *Unknown_48() { return(Unknown24); }	// +0x48 0x50B740 (CLIENT_DAMAGE 100 hands its result to Add_Effect's scene)  // NAME 1 neutral: the +0x24 scene, as +0x3C
	virtual CameraClass *Unknown_4C() { return(Unknown28); }	// +0x4C 0x50B760  // NAME 1 neutral: the +0x28 camera
	virtual SimpleSceneClass *Unknown_50() { return(Unknown1C); }	// +0x50 0x50B780 (the main view's 0x50BA60 holds its result in a RefCountPtr)  // NAME 1 neutral: the +0x1C scene
	virtual CameraClass *Unknown_54() { return(Unknown20.Peek()); }	// +0x54 0x50B7A0  // NAME 1 neutral: the +0x20 camera
	virtual CameraClass *Unknown_58() { return(NULL); }	// +0x58 0x514D70

	bool Unknown_65B570();								// 0x65B570 (the view plane from the +0x54 camera, scaled by its z; inlined in 0x65AB10)
	void Unknown_65B610(Vector2 &min, Vector2 &max);	// 0x65B610 (the view plane)  // NAME 1 [min, max]: CameraClass::Get_View_Plane's
	void Unknown_65B650(const Vector2 &norm, Vector2 *coords);	// 0x65B650 (FAIL_IF '!coords': 0..1 to the view plane)  // NAME 2 [coords]: the FAIL_IF's; NAME 1 [norm]: its counterpart in 0x65B6C0
	void Unknown_65B6C0(const Vector2 &coords, Vector2 *norm);	// 0x65B6C0 (FAIL_IF '!norm', 'width == 0.0f', 'height == 0.0f': the view plane to 0..1)  // NAME 2 [norm]: the FAIL_IF's; NAME 1 [coords]: its counterpart in 0x65B650
	bool Add_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level);	// 0x65B7A0 (+0x1C's Add_PIP_Scene 0x6DA6F0)	// NAME 5 thunk probable [scene 1, camera 1, poly_budget 1, sort_level 1]; was Unknown_65B7A0
	bool Remove_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene);	// 0x65B7E0 (+0x1C's Remove_PIP_Scene 0x6DA730)	// NAME 5 thunk probable [scene 1]; was Unknown_65B7E0
	DialogBoxInterface *Get_Unknown34() { return(Unknown34); }	// inline (GROUP 30 and DIALOG 98 read it into eax first)  // NAME 1: neutral (D10): the member it returns

	ClientTaskClass *Unknown14;							// +0x14 (the constructor's task)
	int Unknown18;										// +0x18 (the constructor's arg: the view's kind, 0..6, that 0x65AB10 sets the cameras by)
	SimpleSceneClass *Unknown1C;						// +0x1C (slot +0x50; the main view's 0x50CC10 checks its visibility with +0x20)
	RefCountPtr<CameraClass> Unknown20;					// +0x20 (slot +0x54; 0x65A820 assigns it through RefCountPtr, 0x65A760 releases it as a member: a RefCountPtr, as 0x514E70's Peek shows)
	SimpleSceneClass *Unknown24;						// +0x24 (slots +0x3C, +0x48; checked with +0x28)
	CameraClass *Unknown28;								// +0x28 (slot +0x4C)
	GadgetListManagerClass *Unknown2C;					// +0x2C (Init 0x65A820 makes it, 0x4C bytes; the destructor deletes it)
	ToolTipClass *ToolTip;					// +0x30 (Init makes it, 0x70 bytes; Shutdown deletes it)	// NAME 3 agree qwen+sonnet; was Unknown30
	DialogBoxInterface *Unknown34;						// +0x34 (uiview.cpp's constructors 0x65A6C0 / 0x65B810 set it; cpacket.cpp's GROUP 30 and DIALOG 98 call it)  // NAME 2 builder [Unknown34 1]
	Vector2 ViewPlaneMin;									// +0x38 the view plane's min (0x65B570: the camera's, scaled by its z)	// NAME 3 agree qwen+sonnet; was Unknown38
	Vector2 ViewPlaneMax;									// +0x40 the view plane's max	// NAME 3 agree qwen+sonnet; was Unknown40
	CameraEffectsClass *CameraEffects;					// +0x48 (the constructors clear it; the main view's constructor makes it)  // NAME 2 builder: the scripted movie's G_ASSERT 'CameraEffects' (0x808220)
};

// uiview.cpp's second view (constructor 0x65B810, table 0xAF9854): the base of the main, loading and 3-D movie views
// (0x50B360, 0x691570, 0x7EEF90 and 0x69AD30 call 0x65B810); its destructor is implicit: the main view's object holds
// its out-of-line copy 0x50B930 (jmp 0x65A760, called by 0x50B360's unwind and by 0x65B880, this class's deleting
// destructor), and the main view's destructor 0x50B950 inlines it
class Unknown65B810ViewClass : public UIViewClass	// NAME 1: neutral (D10)
{
public:
	Unknown65B810ViewClass(ClientTaskClass *task, int arg);	// 0x65B810 (the base with 0; the task's Client (+0x78) to +0x4C; arg unused)  // NAME 1 [task, arg]: what the main view passes
	virtual void Shutdown();							// +0x10 0x65B8B0 (+0x4C cleared, then the base's 0x65B4A0)
	virtual Unknown65B810ViewClass *Unknown_20() { return(this); }	// +0x20 0x50B7E0  // NAME 1 neutral: the view as an Unknown65B810ViewClass, or 0 (a cast slot; its class unnamed)
	virtual LoginUnknown18Class *Unknown_44();			// +0x44 0x65B8D0 (+0x4C's +0x1274, the software mouse; 0 without one)  // NAME 1 neutral: the client's software mouse

	SpaceClientClass *Get_Client() { return(Client); }			// (inline: the main view's 0x514010 G_ASSERT 'Get_Client()->Get_Mode() == newmode')  // NAME 2 builder: the assert's
	SpaceClientClass *Client;									// +0x4C 0x65B810 copies the task's Client (+0x78); the main view's 0x5137F0 asks its slot +0x18 for the SpaceClientClass  // NAME 2: what it holds
};

#include "unknown_5b7ab0.h"	// MenuInterfaceClass, the interface object of the view at SClient +0x1358 (0x5B7AB0)








// The 0x50-byte view at SpaceClientClass +0x1358 (SpaceClientClass::Init; constructor 0x514CC0, table 0xAED114): its functions follow
// mainview.cpp's, with no static initializer of their own before them, so they are kept at mainview.cpp's end
class MenuViewClass : public UIViewClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	MenuViewClass(ClientTaskClass *task);		// 0x514CC0 (the base with 1)  // NAME 1 [task]: what SpaceClientClass::Init passes
	virtual ~MenuViewClass();					// +0x00 0x514DE0 (deleting 0x514DB0)
	virtual void Init_Interface();							// +0x08 0x514E70 (its interface object, on through +0x54, to 0x6B4940)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual UIViewClass *Unknown_2C() { return(this); }	// +0x2C 0x514D90

	MenuInterfaceClass *Unknown4C;						// +0x4C (0x514E70 makes it; the destructor releases it)
};

class RadarSystemClass;

class PDAInterface;	// pdaint.h (included at the end)
// ui_scan.cpp's scanner (the cockpit's +0xD4): ui_scan.h
class ScannerInterface;

class IncapacitanceDetailsPacket;
class UIMeshClass;
// The interface base of the mesh windows (MeshInterfaceClass, 0xAC bytes; constructors 0x5BB320 / 0x5BB250): moved to its own
// header (interim placement, D137), included here where its view stood, for ui_cpit.h and ui_talkt.h below
#include "ui_mesh_interface.h"

















#include "ui_cpit.h"		// ui_cpit.cpp's cockpit interface (the main view's +0x1D0)
class CockpitInterface;		// (for ui_cpit.h included first: its own include of sclient.h reaches this before the class)
#include "ui_talkt.h"		// ui_talkt.cpp's talk tree (needs MeshInterfaceClass)



// what the main view's +0x13C points to, as far as SERVER_PARAMETERS 66 reads it
class MainViewUnknown13CClass	// NAME 1: neutral (D10)
{
public:
	HeightMapClass *Get_Unknown90() { return(Unknown90); }		// (inline: SERVER_PARAMETERS 66 reads it through eax)  // NAME 1: neutral (D10): the member it returns

	char Unknown00[0x90];								// +0x00
	HeightMapClass *Unknown90;						// +0x90: LandClass::Field
};

class MainViewClass;
class INIClass;

#include "..\shared\orbitalmanager.h"	// orbitalmanager.cpp's manager (the main view's +0x140, 0x1D4 bytes; WE4, 2026-11-07)

// what the main view's scene (0x75ECF0) holds at +0x98, as far as Update calls it
class MainViewSceneUnknown98Class	// NAME 1: neutral (D10)
{
public:
	void Unknown_493D00(const Vector3 &dir);			// 0x493D00 (Update: minus the sun's direction)  // NAME 1 [dir]: what Update passes
};


// what the main view's +0x48 points to (0x28 bytes, constructor 0x6E2BD0; slot +0x14 calls its +0x34): the camera
// effects, an SList of them (its table 0xAFFDDC: SList's slots 0x6E4000-0x6E46C0, then +0x34; the implicit
// destructor's deleting copy 0x6E2C10 calls SList's 0x6E2C40)
class CameraEffectClass;
class CameraEffectsClass : public SList<CameraEffectClass>	// NAME 2 d24: class-from-file (D24) for cameraeffects.cpp (0x6E32E0's; the member's name CameraEffects)
{
public:
	CameraEffectsClass(MainViewClass *view, SpaceClientClass *client);	// 0x6E2BD0  // NAME 1 [view, client]: what the main view passes
	virtual void Unknown_34();							// +0x34 0x6E2CC0 (the main view's slot +0x14): the ship's shake fields read, the effects run, the camera moved
	void Add_Effect(int type, float amount, float time);	// 0x6E32E0 (the scripted movie's Shake_Camera passes 3)  // NAME 3 agree qwen+sonnet [type 1 neutral, amount 1 neutral, time 1 neutral]; was Unknown_6E32E0: what Shake_Camera passes

	MainViewClass *View;								// +0x0C (the constructor's view; 0x6E2CC0 calls its +0x40 and +0x54)  // NAME 2: what it holds
	SpaceClientClass *Client;									// +0x10 (the constructor's client; 0x6E37F0 reads its ship's shield)  // NAME 2: what it holds
	bool Unknown14;										// +0x14 (set when 0x6E2CC0 moved the camera: the next frame first resets the view's cameras)
	bool Unknown15;										// +0x15 (the constructor sets it; the timed shake clears it)
	Vector3 Unknown18;									// +0x18 (cameraeffects.cpp's effects add to it: 0x6E3710, 0x6E3B60)
	bool Unknown24;										// +0x24 (the same set it when they add; the constructor 0x6E2BD0 clears it)
};























// what the main view's +0x1D4 points to (0x50C690 makes it with a layer of the base's +0x1C scene and +0x20 camera):
// ui_buff.cpp's buff display (ui_buff.h; 0xEC bytes, constructor 0x5608D0)
class BuffInterface;





// ui_ptrade.cpp's player trade interface: the main view's +0x1E4 (0x50C690 makes it, then its slot +0x7C with the view) and the starbase view's +0x1A4 (TRADE 31; 0x69B5E0)
// (over the base 0x5BB320 with a 'TRADE00A' mesh, 'fa_trade00a.ini'; tables 0xAF64CC / 0xAF64C0 / 0xAF64B4; destructor 0x5E1D80;
// laid out from the constructor and the set-up 0x5E1FA0, PT1 2026-11-05; interim placement in sclient.h, D137)
template<class MODEL> class UIInvStripOfClass;
typedef UIInvStripOfClass<RenderObjClass> UIInvRobjStripClass;	// ui_inv.h's strip of slots (+0xAC, +0xB0)
class AvatarPipClass;		// avatar_pip.cpp's (+0xCC, +0xD0: 0x3C bytes each)

// The credits entry the trade window holds at +0xB4: ui_stringentry.cpp's text entry (0xD0 bytes, constructor 0x649890, 'TRADE01A')
#include "ui_stringentry.h"

class PlayerTradeInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	PlayerTradeInterface(SpaceClientClass *client);			// 0x5E1BE0 (0xE8 bytes; the main view's 0x50C690 and the starbase view's 0x69B5E0)  // NAME 1 [client]: what both pass
	virtual ~PlayerTradeInterface();							// 0x5E1D80 (slot 0x5E1D50; G_ASSERT 'State == UI_CLOSED', line 82)
	void Unknown_5E2F70(bool on); void Unknown_5E3050(bool on); void Unknown_5E3130();	// 0x5E2F70 (TRADE 31 types 3 / 4), 0x5E3050 (types 5 / 6), 0x5E3130 (type 2)  // NAME 1 [on]: what the handler passes
	virtual void One_Time();							// +0x54 0x5E1FA0 (the set-up: the buttons, the inventories, the credits entry, the pips)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E26F0 (activated)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E2B30 (deactivated, when +0xD4 is 2)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x5E2BF0 (every frame: the texts, the credits entry, the pips; +0xD8 counts down)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5E2CE0 (the buttons: request 'Roll_Select02b.wav')  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5E2F00 (0x50C690: the view, 0; passed on to the inventories and, with false, the credits entry)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5E3210(const char *name, bool visible, const char *text);	// 0x5E3210 (FAIL_IF '!font', line 392: the style of that name on the mesh, its text, shown or hidden; inlined into 0x5E3340)  // NAME 1 [name, visible, text]: neutral
	void Unknown_5E3340();								// 0x5E3340 (the credits texts: 'CREDITS_TRADE00', 'CRED1_TRADE00', 'CRED2_TRADE00')
	void Enable_Buttons(bool on);						// 0x5E3750: the four buttons' slot +0x40, the two inventories activated or deactivated	// NAME 5 thunk probable [on 1]; was Unknown_5E3750
	void Unknown_5E37F0();								// 0x5E37F0 (request 0x17 when the avatar's 'Inventory.PlayerTrade' or 'TradeMoney' is above 1, else 0x5E3340 once the other's 'TradeMoney' is)
	void Unknown_5E39F0();								// 0x5E39F0 (the credits entry closed: request 0x18 with the amount, or 'Insufficient credits.')
	void Unknown_5E3C90();								// 0x5E3C90 ('RECIPIENT_NAME_TRADE00' empty: the other's full name)

	RefCountPtr<UIInvRobjStripClass> Unknown0AC;				// +0xAC 'TRADE00A.C%02d' 15, the player's items (the destructor releases it twice over: NULL, then as a member)
	RefCountPtr<UIInvRobjStripClass> Unknown0B0;				// +0xB0 'TRADE00A.X%02d' 16, the other's items
	RefCountPtr<StringEntryInterface> CreditsEntry;		// +0xB4 the credits entry	// NAME 3 agree qwen+sonnet; was Unknown0B4
	int Unknown0B8;										// +0xB8 (the constructor clears it with +0xBC..+0xC8)
	GadgetClass *Buttons[4];							// +0xBC the buttons ('UI_PTRADE' 'CANCEL', 'CANCEL', 'CONFIRM', 'CREDITS')	// NAME 3 agree qwen+sonnet; was Unknown0BC
	AvatarPipClass *PlayerPIP;							// +0xCC  // NAME 2 builder: the asserts' (line 145)
	AvatarPipClass *OtherPIP;							// +0xD0  // NAME 2 builder: the asserts' (line 146)
	int State;											// +0xD4: UI_OPEN (2) or UI_CLOSED (0): slot +0x5C acts when it is UI_OPEN  // NAME 2 builder: the destructor's G_ASSERT 'State == UI_CLOSED' (line 82)
	float CloseTimer;									// +0xD8 (slot +0x60 counts it down in seconds; at 0 slot +0x5C)	// NAME 3 agree qwen+sonnet; was Unknown0D8
	bool PDAWasOpen;									// +0xDC	// NAME 3 agree qwen+sonnet; was Unknown0DC
	bool AwaitingConfirmation;									// +0xDD	// NAME 3 agree qwen+sonnet; was Unknown0DD
	bool TradeConfirmed;									// +0xDE	// NAME 3 agree qwen+sonnet; was Unknown0DE
	MoneyType Unknown0E0;								// +0xE0 the credits offered (0x5E39F0 adds it to the avatar's Money; the destructor's EH states count it)	// NAME 1 neutral
};

// what 0x50C690 makes, registers and releases at once (0x90 bytes, over the base's +0x24 scene): frameint.cpp's FrameInterfaceClass
#include "frameint.h"









// what the main view's +0x1E0 points to (Shutdown 0x50C2F0 releases it)
class MainViewUnknown1E0Class : public InterfaceMemberClass	// NAME 1: neutral (D10)
{
};

// what the main view's +0x1DC points to: backint.cpp's BackgroundInt (the backdrop, over the +0x110 scene)
#include "backint.h"

// what the main view's +0x138 points to (0x513CD0-0x513F30 forward to it): debrsint.cpp's DebrisInt
#include "debrsint.h"






























// mainview.cpp's view (constructor 0x50B360, 0x1EC bytes): SpaceClientClass's Add_Object / Remove_Object tell it
class MainViewClass : public Unknown65B810ViewClass	// NAME 2 d24: class-from-file (D24) for mainview.cpp
{
public:
	MainViewClass(ClientTaskClass *ctask);				// 0x50B360 (G_ASSERT 'ctask', l.176)  // NAME 2 [ctask]: the assert's
	virtual ~MainViewClass();							// +0x00 0x50B950 (deleting 0x50B900)
	virtual void Init();							// +0x04 0x50BA60 (the scenes, the dazzle layers, the radar, the orbitals, the lights, the stars)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Init_Interface();							// +0x08 0x50C690 (settings.ini, the interface)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Render(bool on);					// +0x0C 0x50CAE0 (the per-frame render: Render_Initializing / Gas_Giant / IsPlanet / Space_Mode)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Shutdown();							// +0x10 0x50C2F0 (Shutdown: the counterpart of +0x04)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Process();							// +0x14 0x5129D0 (0x512400, then the base's 0x65B470)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Unknown_18(bool arg);					// +0x18 0x514930 (hands it to the radar)  // NAME 1 [arg]: neutral
	virtual UIViewClass *As_Main_View() { return(this); }	// +0x24 0x50B800  // NAME 2 builder: ui_cpit.cpp's G_ASSERT
	virtual CameraClass *Unknown_58() { return(Camera); }	// +0x58 0x50B8C0
	virtual ClientObjectClass *Get_Target_Object();			// +0x5C 0x5136D0 (the scanner's +0x88; SpaceClientClass 0x744E70's FAIL_IF '!target' on its result)	// NAME 5 thunk probable; was Unknown_5C
	virtual ClientObjectClass *Unknown_60(float x, float y, bool skip_avatar, int arg4);	// +0x60 0x512BB0 (the object under a screen point; arg4 unused) (asserts 'cam_dist_idx < InfoCount', 'cos_occluder_size > 0.0f')  // NAME 1 [x, y, skip_avatar, arg4]: what the body does with them
	virtual SimpleSceneClass *Unknown_64();			// +0x64 0x514430 (Scene; SpaceClientClass 0x7456B0 calls its slot +0x24, SceneClass::Set_Fog_Enable)
	virtual SimpleSceneClass *Unknown_68() { return(Unknown110); }	// +0x68 0x50B820
	virtual SimpleSceneClass *Unknown_6C() { return(StarScene); }	// +0x6C 0x50B840
	virtual SimpleSceneClass *Unknown_70() { return(Unknown118); }	// +0x70 0x50B860
	virtual SimpleSceneClass *Unknown_74() { return(Unknown11C); }	// +0x74 0x50B880
	virtual SimpleSceneClass *Unknown_78() { return(BridgeScene); }	// +0x78 0x50B8A0
	virtual CameraClass *Unknown_7C() { return(Camera); }	// +0x7C 0x50B8E0 (OBJECT_EFFECT 9 hands its result to Add_Effect's camera)  // NAME 1 neutral: the +0x12C camera, as +0x58
	virtual void Add_Object(ClientObjectClass *object);		// +0x80 0x514270 SpaceClientClass::Add_Object  // NAME 2: its caller's
	virtual void Remove_Object(ClientObjectClass *object);	// +0x84 0x514390 SpaceClientClass::Remove_Object  // NAME 2: its caller's

	float Unknown_50CC10();								// 0x50CC10 (the visibility checks; returns PredictiveLODOptimizerClass's total cost)
	void Get_Orbital_Clip_Planes(float *znear, float *zfar);	// 0x50CCF0 (FAIL_IF '!znear' l.447, '!zfar' l.448: the clip planes from the FOV and the orbitals)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_50CCF0
	void Unknown_50CE00(float znear, float zfar);		// 0x50CE00 (renders +0x11C)  // NAME 2 [znear, zfar]: Set_Clip_Planes's
	void Unknown_50CF70();								// 0x50CF70 (0x510D40 with +0x16C)
	void Render_Backdrop();								// 0x50D060 (renders +0x110)	// NAME 3 agree qwen+sonnet; was Unknown_50D060
	void Render_Stars();								// 0x50D1E0 (renders +0x114 when +0x130 is set)	// NAME 5 thunk probable; was Unknown_50D1E0
	void Render_Main_Scene(float znear, float zfar);		// 0x50D310 (renders the +0x10C scene)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_50D310
	protected: void Render_Dazzles(float znear, float zfar); public:		// 0x50D430 (renders the dazzle layer)  // NAME 2 [znear, zfar]: Set_Clip_Planes's  // NAME 5: thunk order probable, binary.md 5.11
	void Render_Overlays();								// 0x50D520 (the 2-D overlays, 'PB=%d SB=%d LB=%d LOD=%d')	// NAME 3 agree qwen+sonnet; was Unknown_50D520
	void Unknown_510440();								// 0x510440 (0x50D520 with the options' +0x05: the profile text)
	void Unknown_5103F0(int index);						// 0x5103F0 (the profile iterator into child index unless it is -1; no caller found)  // NAME 1 [index]: Enter_Child's
	void Profile_Enter_Parent();								// 0x510420 (the profile iterator to its parent; no caller found)	// NAME 3 agree qwen+sonnet; was Unknown_510420
	WW3DErrorType Render_Initializing();				// 0x50DA00  // NAME 2: its profile label 'MainView::Render_Initializing'
	WW3DErrorType Render_Gas_Giant_Mode(float znear, float zfar);	// 0x50DB20  // NAME 2: its profile label
	WW3DErrorType Render_Space_Mode(float znear, float zfar);	// 0x50E090  // NAME 2: its profile label
	WW3DErrorType Render_Planet_Mode(float znear, float zfar);	// 0x50E6E0  // NAME 2: its profile label
	void Update(CameraClass *camera, bool under);		// 0x50F1B0 (the render modes: Render_Planet_Mode passes the camera under the sea level)  // NAME 2: its profile label 'MainView::Update'; NAME 1 [camera, under]: what the callers pass
	void Render_Sea_Tint(Vector3 &arg);					// 0x510D40 (0x50CF70 passes +0x16C; dynamic vertex and index buffers)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_510D40: neutral
	void Set_Camera(CameraClass *camera);				// 0x5123C0: Init's camera  // NAME 2: what Init hands it
	void Unknown_5141A0();								// 0x5141A0 (Init, Unknown137C clear)
	void Unknown_5141E0();								// 0x5141E0
	void Unknown_514220();								// 0x514220 (Init, Unknown137C set)
	void Unknown_512400();								// 0x512400 (slot +0x14: TargetGameID / TargetThreat...)
	void Update_Radar();								// 0x512A00 (SpaceClientClass::Do_Frame, when the main view is the current view)	// NAME 5 thunk probable; was Unknown_512A00
	MainViewUnknown13CClass *Get_Unknown13C() { return((MainViewUnknown13CClass *)Land); }	// (inline: SERVER_PARAMETERS 66)  // NAME 1: neutral (D10): the member it returns
	void Unknown_513540(int base_asset);				// 0x513540 (SpaceClientClass 0x745000)  // NAME 1 [base_asset]: SERVER_PARAMETERS 66's BackdropBaseAsset
	void Unknown_513600(RenderObjClass *skybox);		// 0x513600 (SpaceClientClass 0x7456B0 passes 0; influence.cpp its SkyBox, which 0x513600 hands the backdrop's +0x8C)  // NAME 1 neutral [skybox 2]: what influence.cpp passes
	void Unknown_513630(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level);	// 0x513630 (the radar's 0x7BD6E0, the scanner's 0x60E540)  // NAME 1 [target, assessment, sound, level]: the scanner's
	ScannerInterface *Unknown_5136A0();						// 0x5136A0 (the cockpit's scanner)
	void Unknown_513700(unsigned sector);				// 0x513700 (cpacket.cpp: SERVER_PARAMETERS 66)  // NAME 1 [sector]: the packet's SectorNum
	void Unknown_5137F0(unsigned sector);				// 0x5137F0 (cpacket.cpp: SERVER_PARAMETERS 66, view mode 1)  // NAME 1 [sector]: the packet's SectorNum
	void Unknown_513B90(unsigned sector);				// 0x513B90 (cpacket.cpp: SERVER_PARAMETERS 66, view mode 5)  // NAME 1 [sector]: the packet's SectorNum
	void Set_Debris_Mode(unsigned int mode);						// 0x513CD0 (SpaceClientClass 0x7456B0 passes the base's DebrisMode, DebrisMode)  // NAME 5 thunk probable [mode 2 builder]; was Unknown_513CD0: 1 name tried, chance 0.0007 (AP2, run 2026-12-04; the bucket is the same with an int)
	unsigned int Get_Debris_Mode();								// 0x513D00 (+0x138's +0x9C)  // NAME 5 thunk probable; was Unknown_513D00: chance 0.004 (SL, run 2026-12-04); unsigned: the name hits only so (int, long miss by 14 buckets), and Mode is unsigned
	void Set_Debris_Density(float value);					// 0x513D20 (SpaceClientClass 0x7456B0 passes 1.0)  // NAME 3 agree qwen+sonnet [value 1 neutral]; was Unknown_513D20: neutral
	float Get_Debris_Density();								// 0x513D50	// NAME 3 agree qwen+sonnet; was Unknown_513D50
	float Get_Debris_Spacing();								// 0x513D70	// NAME 3 agree qwen+sonnet; was Unknown_513D70
	void Set_Debris_Spacing(float arg);						// 0x513D90  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513D90: neutral
	float Get_Debris_Size();								// 0x513DC0	// NAME 3 agree qwen+sonnet; was Unknown_513DC0
	void Set_Debris_Size(float arg);						// 0x513DE0  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513DE0: neutral
	void Get_Debris_Color(Vector3 &arg);						// 0x513E10  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513E10: neutral
	void Set_Debris_Color(const Vector3 &arg);						// 0x513E40  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513E40: neutral
	float Get_Debris_Alpha();								// 0x513E70	// NAME 3 agree qwen+sonnet; was Unknown_513E70
	void Set_Debris_Alpha(float arg);						// 0x513E90  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513E90: neutral
	float Get_Debris_Min_Dist();								// 0x513EC0	// NAME 3 agree qwen+sonnet; was Unknown_513EC0
	void Set_Debris_Min_Dist(float arg);						// 0x513EE0  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_513EE0: neutral
	float Get_Debris_Max_Dist();								// 0x513F10	// NAME 3 agree qwen+sonnet; was Unknown_513F10
	void Unknown_513F30(float arg);						// 0x513F30  // NAME 1 [arg]: neutral
	void Unknown_513F60(FileClass *file, int indent);	// 0x513F60 (SpaceClientClass 0x745EC0's dump, two deeper; empty)  // NAME 1 [file, indent]: Printf_Indented's
	void Unknown_513F80(int arg);						// 0x513F80 (empty)  // NAME 1 [arg]: neutral
	void Unknown_513FA0();								// 0x513FA0 (empty)
	void Unknown_513FC0();								// 0x513FC0 (cpacket.cpp: SERVER_HANDOFF 58: the land out of the scene)
	void On_View_Mode_Changed(int oldmode, int newmode);		// 0x514010 (SpaceClientClass 0x745F30: the view mode before and after)  // NAME 3 agree qwen+sonnet [newmode 2 builder, oldmode 2 builder]; was Unknown_514010: its G_ASSERT's / newmode's counterpart
	void Unknown_512B10(int x, int y, float *fx, float *fy);	// 0x512B10 (a screen point clamped to the device and divided by its size; inlined in 0x512BB0)  // NAME 1 [x, y, fx, fy]: neutral
	void Unknown_514480(); void Reload_Graphics_Options();			// 0x514480 (the Graphics_* options into +0x50..+0x64, the flags +0x68 / +0x69; Doppler_Enabled); 0x5146A0 (calls 0x514480, sets flags, calls 0x5146D0)	// NAME 3 agree qwen+sonnet; was Unknown_5146A0
	void Update_Settings();								// 0x5146D0 (Gamma and the budgets from the options or the defaults; WW3D::Set_Gamma, Set_Texture_Reduction)  // NAME 5: thunk order probable, binary.md 5.11
	int Unknown_514400();								// 0x514400 (the cockpit's +0xDC)
	void Unknown_514450();								// 0x514450 (sets the land's +0x136)
	void Set_Render_Stars(bool onoff) { RenderStars = onoff; }	// (inline, no client address: 0x7456B0 sets +0x130 through it; inlined into Process_AI 0x744260 it gives the client's eax / edx there)  // NAME 2 builder [onoff 2]
	bool GraphicsDefault;							// +0x50 (0x514480: the option 'Graphics_Default')  // NAME 2: its option's
	float GraphicsGamma;								// +0x54 ('Graphics_Gamma', percent)  // NAME 2: its option's
	float GraphicsLandPoly;							// +0x58 ('Graphics_Land_Poly')  // NAME 2: its option's
	float GraphicsLandDetail;						// +0x5C ('Graphics_Land_Detail')  // NAME 2: its option's
	float GraphicsSpacePoly;							// +0x60 ('Graphics_Space_Poly')  // NAME 2: its option's
	float GraphicsTextureSize;						// +0x64 ('Graphics_Texture_Size')  // NAME 2: its option's
	bool GraphicsChanged;							// +0x68 (0x514480: an option moved by more than 1; 0x50BA60 sets it)  // NAME 2: what 0x514480 records
	bool DefaultChanged;								// +0x69 (0x514480: 'Graphics_Default' changed; 0x5146D0 tests it)  // NAME 2: what 0x514480 records
	float Gamma;										// +0x6C (0x5146D0: 1.2 with the defaults, else from the option; 1..3, WW3D::Set_Gamma)  // NAME 2: what it is set to
	int LandPolyBudget;								// +0x70 (0x5146D0: the options' LandPolyBudget, 8000..40000; Render_Planet_Mode's budget)  // NAME 2 builder: the registry value's (soptions.h)
	int LandLOD;										// +0x74 (the options' LandLOD, 0..7)  // NAME 2 builder: the registry value's (soptions.h)
	int PolyBudget;									// +0x78 (the options' PolyBudget, 8000..40000; Render_Space_Mode's / Gas_Giant's budget)  // NAME 2 builder: the registry value's (soptions.h)
	int TextureReduction;							// +0x7C (the options' TextureReduction, 0..3; WW3D::Set_Texture_Reduction)  // NAME 2 builder: the registry value's (soptions.h)
	RadarSystemClass *Radar;							// +0x80 (cpacket.cpp: WARP_INDEX 156's FAIL_IF '!radar'; 0x50BA60 makes it, 0x7BC770)  // NAME 2 builder: the FAIL_IF's name
	GutterRadarClass *GutterRadar;					// +0x84 (0x50BA60 makes it: 0x24 bytes, 0x7B6BD0, with the base's +0x1C scene)	// NAME 3 agree qwen+sonnet; was Unknown84
	IntersectionClass Intersection;						// +0x88 (vtable 0xAEA8A0 and its statics in the constructor)  // NAME 2: what it is
	SimpleSceneClass *Scene;							// +0x10C (0x5137F0 adds the land to it through slot +0x0C, Add_Render_Object; 0x50BA60 makes it, 0xF4 bytes, 0x75ECF0)  // NAME 2: what it is
	SimpleSceneClass *Unknown110;						// +0x110 (slot +0x68)
	SimpleSceneClass *StarScene;						// +0x114 (slot +0x6C; the stars are added to it)	// NAME 3 agree qwen+sonnet; was Unknown114
	SimpleSceneClass *Unknown118;						// +0x118 (slot +0x70)
	SimpleSceneClass *Unknown11C;						// +0x11C (slot +0x74)
	SimpleSceneClass *BridgeScene;						// +0x120 (slot +0x78; the lights are added to it)	// NAME 3 agree qwen+sonnet; was Unknown120
	DazzleLayerClass *DazzleLayer;						// +0x124  // NAME 2: what it is
	MainViewDazzleHandlerClass *DazzleHandler;				// +0x128 (enbdazzle.cpp's 0x75DD00, 8 bytes: the dazzle visibility handler)	// NAME 3 agree qwen+sonnet; was Unknown128
	CameraClass *Camera;								// +0x12C (Set_Camera; slots +0x58 / +0x7C)  // NAME 2: what Set_Camera stores
	bool RenderStars;									// +0x130 (SpaceClientClass 0x7456B0 sets it; the constructor: true)	// NAME 3 agree qwen+sonnet; was Unknown130
	RefCountPtr<StarFieldClass> StarField;				// +0x134 (0x50BA60: a StarFieldClass)  // NAME 2: what it holds
	DebrisInt *Debris;					// +0x138	// NAME 3 agree qwen+sonnet; was Unknown138
	LandClass *Land;									// +0x13C 0x5137F0's FAIL_IF 'Land!=NULL' / 'NULL==Land' (SERVER_PARAMETERS 66 copies its +0x90 to the client's +0x1144 in view mode 1)  // NAME 2 builder: the FAIL_IF's name
	OrbitalManagerClass *Orbitals;							// +0x140 (0x50BA60 makes it, 0x1D4 bytes, 0x4F3250)  // NAME 2: its class's (OrbitalManager::Update)
	RefCountPtr<LightClass> Unknown144[4];				// +0x144 (0x50BA60: four lights)
	RefCountPtr<LightClass> BridgeLights[4];				// +0x154 (0x50BA60: four lights, added to +0x120)	// NAME 3 agree qwen+sonnet; was Unknown154
	RefCountPtr<LightClass> Unknown164;					// +0x164 (0x50BA60: one light)
	bool Unknown168;									// +0x168
	Vector3 Unknown16C;									// +0x16C (0x50CF70 hands it to 0x510D40)
	LandLightingStruct Lighting;						// +0x178..+0x1A4 (the constructor 0x50B360 stores its defaults; Update 0x50F1B0 fills it for LandClass::Update_Lightmap_*)  // NAME 2: what it holds
	float SeaFogNear;									// +0x1A8 0x5137F0: land%04d.ini [GENERAL] SEAFOGNEAR (100)  // NAME 2: its ini key
	float SeaFogFar;									// +0x1AC SEAFOGFAR (3000)  // NAME 2: its ini key
	Vector3 SeaColor;									// +0x1B0 SEACOLORR / G / B (1, 1, 1)  // NAME 2: its ini keys
	Vector3 Wind;										// +0x1BC 0x513B90: gas%04d.ini [GENERAL] WINDX / Y / Z (0) times 3600  // NAME 2: its ini keys
	unsigned Sector;								// +0x1C8 (0x513700 keeps its sector here; 0x50C2D0 returns it)	// NAME 3 agree qwen+sonnet; was Unknown1C8
	bool Unknown1CC;									// +0x1CC
	CockpitInterface *Cpit;									// +0x1D0 (cpacket.cpp: LOOT_HULK_PERMISSION 140, OPEN_INTERFACE 102)  // NAME 2 d24: its file's (ui_cpit.cpp)
	BuffInterface *Unknown1D4;							// +0x1D4 (slots +0x58 / +0x5C with the cockpit's; 0x50C690 makes it)
	GroupInterface *Group;								// +0x1D8 (cpacket.cpp: CLIENT_CHAT_EVENT 165's group messages)  // NAME 2 d24: its file's (ui_group.cpp)
	BackgroundInt *BackInterface;						// +0x1DC: the backdrop (0x513540 its model, 0x513600 the override)	// NAME 3 agree qwen+sonnet; was Unknown1DC
	MainViewUnknown1E0Class *Unknown1E0;				// +0x1E0 (Shutdown 0x50C2F0 releases it first)
	PlayerTradeInterface *Unknown1E4;				// +0x1E4 (0x514220 calls its +0x5C; 0x50C690 makes it)
	WWProfileIterator *ProfileIterator;					// +0x1E8 (0x50BA60: WWProfileManager::Get_Iterator)  // NAME 2: what it holds
};

// loadingview.cpp's view (constructor 0x691570, 0x6C bytes)
class GalaxyMapLineRObj;	// the 0xFC-byte render object of the loading view's +0x64 (constructor 0x7B3E30; galaxy_map_robj.h)
class LoadingViewClass : public Unknown65B810ViewClass	// NAME 2 d24: class-from-file (D24) for loadingview.cpp
{
public:
	LoadingViewClass(ClientTaskClass *ctask);			// 0x691570 (G_ASSERT 'ctask', l.52; table 0xAFCF7C)  // NAME 2 [ctask]: the assert's
	virtual ~LoadingViewClass();						// +0x00 0x691680 (deleting 0x691650)
	virtual void Init();							// +0x04 0x691770 (the base's, then both scenes' fog off)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Render(bool on);					// +0x0C 0x692420 (the loading screen, 'Loading_Text_map_load00')  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Shutdown();							// +0x10 0x6917A0 (UIViewClass's 0x65B4A0, then +0x58..+0x64 released)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual LoadingViewClass *Unknown_5C() { return(this); }	// +0x5C 0x691630
	void Unknown_691830(const std::string &source_sector, const std::string &source_system, const std::string &name, const std::string &system);	// 0x691830 (cpacket.cpp: SERVER_HANDOFF 58)  // NAME 1 [source_sector, source_system, name, system]: the packet's fields
	void Stop_Loading();								// 0x692330 (cpacket.cpp: START 5)  // NAME 5: thunk order probable, binary.md 5.11
	void Unknown_692160();								// 0x692160 (SpaceClientClass 0x74BA30, 0x7992F0: 0x691830 with four empty strings)

	int Unknown50;										// +0x50
	int Unknown54;										// +0x54
	RefCountPtr<RenderObjClass> Unknown58;				// +0x58 (0x691830: the asset manager's 'map_load00'; START 0x692330 removes it and its fonts, FontManagerClass::Remove_Fonts)
	RefCountPtr<RenderObjClass> Unknown5C;				// +0x5C (0x691830: 'map_select')
	RefCountPtr<RenderObjClass> Unknown60;				// +0x60 (0x691830: 'map_from')
	RefCountPtr<GalaxyMapLineRObj> Unknown64;		// +0x64 (0x691830 news it, 0xFC bytes; START removes it when set)
	bool IsLoading;										// +0x68 ClientTaskClass::Render renders when it is set	// NAME 3 agree qwen+sonnet; was Unknown68
	bool IsBlank;										// +0x69	// NAME 3 agree qwen+sonnet; was Unknown69
};

class Movie3DViewClass;	// mv3dview.h: the 3-D movie view (constructor 0x7EEF90, 0x2A8 bytes; SpaceClientClass 0x74BC20 makes it, 0x74BD10 deletes it)









class SClientMovieCallbackClass;

// The scripted movie view (constructor 0x8000C0, 0x178 bytes; SpaceClientClass 0x74BD90 makes it, 0x74BF00 deletes it)
// what the scripted movie view's +0x4C points to: ClientInterface (its +0x00 returns the client, ClientClass of client.h:
// Get_Client()'s Add_Effect +0x48 (the effect commands), Get_Effect +0x50 (0x807520), +0x1C (Skip_Frames))




class ScriptedMovieInterfaceClass	// NAME 1: neutral (D10)
{
public:
	virtual ClientClass *Unknown_00();					// +0x00: the client (Skip_Frames 0x8097D0 asks its +0x1C)
	virtual void Unknown_04(CameraClass *camera);		// +0x04 (0x8023A0: the view's camera or NULL)  // NAME 1 [camera]: what 0x8023A0 passes
};
// a Vector3 that fades to a target (0x24 bytes; the scripted movie view's +0x88 and +0xAC): 0x80A5A0 steps it
class ScriptedMovieFadeClass	// NAME 1: neutral (D10)
{
public:
	ScriptedMovieFadeClass();							// 0x80A570: all zero
	void Unknown_80A5A0(float time);					// 0x80A5A0: one step on (time times the rate, stopping at the target)  // NAME 1 [time]: neutral
	void Unknown_80A730(float time, Vector3 from, Vector3 to);	// 0x80A730: from to to over time  // NAME 1 [time, from, to]: neutral
	Vector3 Current;									// +0x00 (what the scene gets)  // NAME 2: what it holds
	Vector3 Target;										// +0x0C  // NAME 2: what it holds
	Vector3 Rate;										// +0x18: per unit of time  // NAME 2: what it holds
};
#include "ui_mesh.h"		// ui_mesh.cpp's mesh (the scripted movie's objects): UIMeshClass, moved out (UM1, 2026-11-07)












// one of the scripted movie's objects (0x0C bytes, in a vector at +0x58)
struct ScriptedMovieObjectStruct	// NAME 1: neutral (D10)
{	ScriptedMovieObjectStruct() : Mesh(NULL), Slot(-1), Unknown08(0) {}	// (Create_Object 0x804290 stores all three first)
	UIMeshClass *Mesh;									// +0x00  // NAME 2 builder: the asserts' '(*itor).Mesh'
	int Slot;											// +0x04: the script's slot number  // NAME 2: the user errors' 'Need slot number'
	int Unknown08;										// +0x08
};
struct ScriptedMovieBoneObjectStruct { RenderObjClass *RenderObject; int Bone; int ClientID; };	// 0x0C bytes at +0x100 (0x802D80; the destructor releases RenderObject); then one of the cameras (0x10 bytes, in a vector at +0x110)  // NAME 1: neutral (D10); NAME 2 builder [RenderObject, ClientID]: the asserts'; NAME 2 [Bone]: what it holds
struct ScriptedMovieCameraStruct  // NAME 2 builder: camera attachment and field of view for scripted movies
{
	ScriptedMovieCameraStruct() : RenderObject(NULL), Bone(-1), HFov(0.0f), VFov(0.0f) {}  // NAME 2 builder: default camera attachment
	ScriptedMovieCameraStruct(const ScriptedMovieCameraStruct &source_camera) { *this = source_camera; }  // NAME 2 builder [source_camera 2]: copies camera fields without changing reference counts
	ScriptedMovieCameraStruct &operator = (const ScriptedMovieCameraStruct &source_camera) { RenderObject = source_camera.RenderObject; Bone = source_camera.Bone; HFov = source_camera.HFov; VFov = source_camera.VFov; return(*this); }  // NAME 2 builder [source_camera 2]: @0x80B100; copies camera fields without changing reference counts
	RenderObjClass *RenderObject;						// +0x00: the model whose bone carries the camera  // NAME 2 builder: the assert's 'CameraList[CurrentCameraIndex].RenderObject'
	int Bone;											// +0x04  // NAME 2: Add_Sub_Object_To_Bone's argument
	float HFov;											// +0x08 (0: the camera's own)  // NAME 2: Set_View_Plane's argument
	float VFov;											// +0x0C  // NAME 2: Set_View_Plane's argument
};
class MeshSoundClass;	// mv3dview.h: meshsnd.cpp's sound on a model's bone (0x50 bytes, constructor 0x7ED1D0)
class ScriptedMovieViewClass : public UIViewClass	// NAME 2: SpaceClientClass's member 'ScriptedMovieView' (G_ASSERT l.4127)
{
public:
	ScriptedMovieViewClass(ClientTaskClass *task, const char *filename, SClientMovieCallbackClass *callback); virtual ~ScriptedMovieViewClass();	// 0x8000C0, 0x8008B0  // NAME 2 builder [ScriptedMovieViewClass, ~ScriptedMovieViewClass, task 2, filename 2, callback 2]: what 0x74BD90 passes (filename: the constructor hands it to 0x8099B0 as a const char *; mclient.cpp passes its file name)
	bool Unknown_802930();								// 0x802930 (SpaceClientClass::Do_Frame in view mode 6: true ends the movie, 0x74BF00)
	void Unknown_802960(KernelEventClass event);		// 0x802960 (SpaceClientClass::Do_Frame: the input events while the scripted movie view is up)  // NAME 1 [event]: what it gets
	void Unknown_8027C0();								// 0x8027C0 (G_ASSERTs 'CurrentCameraIndex < size' l.972, 973; 0x802960's key 0x22): the camera onto the next one of CameraList
	void Unknown_801860();								// 0x801860 (G_ASSERT 'ScriptedCamera', l.548): the +0x120 scene's pass
	void Unknown_8019A0();								// 0x8019A0 (G_ASSERT 'ScriptedCamera', l.589): the stars' pass
	bool Unknown_804A70(ScriptedMovieLineClass *params);	// 0x804A70 (G_ASSERTs 'StarsScene == NULL' / 'Stars == NULL', l.1598 / 1599): the star field (its system, 800, and polygon budget, 1000)  // NAME 1 [params]: neutral
	void Unknown_801AE0(float znear, float zfar);		// 0x801AE0 (G_ASSERTs 'OrbitalScene' / 'ScriptedCamera', l.624 / 625; the render 0x8012C0): the orbital scene's pass  // NAME 2 [znear, zfar]: Set_Clip_Planes'
	void Unknown_801C40(float znear, float zfar);		// 0x801C40 (G_ASSERTs 'ScriptedCamera' / 'BackgroundDazzleLayer', l.661 / 662): the background dazzle's pass  // NAME 2 [znear, zfar]: Set_Clip_Planes'
	void Get_Orbital_Clip_Planes(float *znear, float *zfar);		// 0x801D70 (G_ASSERTs 'ScriptedCamera' / 'OrbitalManager', l.702 / 703): the orbitals' clip planes for the camera's FOV (as the main view's 0x50CCF0)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_801D70
	ClientClass *Get_Client() { return(ClientInterface->Unknown_00()); }	// (inline: 0x807520's G_ASSERT 'Get_Client()')  // NAME 2 builder: the assert's
	void Unknown_807520(unsigned int time);				// 0x807520 (G_ASSERT 'Get_Client()', l.2546): the effects whose time is up ended  // NAME 1 [time]: neutral
	bool Unknown_803310(ScriptedMovieLineClass *line);	// 0x803310: one line's command run (false: not a command)  // NAME 1 [line]: neutral
	void Unknown_802B20();								// 0x802B20 (G_ASSERTs '*itor' l.1142, '!"Invalid command.  Ending Movie"' 1149): the script run up to the movie's time
	void Unknown_8022C0(float time);					// 0x8022C0 (FAIL_IF 'ScriptedScene == NULL', l.832): the ambient light's fade one step on  // NAME 1 [time]: what the fade gets
	void Unknown_802330(float time);					// 0x802330 (FAIL_IF 'ScriptedScene == NULL', l.855): the fog colour's fade one step on  // NAME 1 [time]: what the fade gets
	virtual void Unknown_18(bool on);					// +0x18 0x8023A0 (the client's table 0xB07C84 holds it at ViewClass's +0x18; G_ASSERT 'ClientInterface', l.877)  // NAME 1 [on]: neutral
	void Unknown_802900();								// 0x802900: +0x6D set once +0x6C is
	void Unknown_802AD0(int arg);						// 0x802AD0: every sound of +0xF0 gets arg twice (0x7ED6C0)  // NAME 1 [arg]: neutral
	static void Unknown_802D30(); void Unknown_8099B0(const char *filename);	// 0x802D30 (G_ASSERT 'AssetManager', l.1178; the destructor inlines it): the unused assets released, the mesh renderer invalidated; 0x8099B0 (G_ASSERTs 'filename' l.3632, 'scriptfile' 3634; the constructor passes arg): the script loaded  // NAME 2 [filename]: the assert's
	bool End_Movie();								// 0x806AD0: +0x6E set	// NAME 3 agree qwen+sonnet; was Unknown_806AD0
	bool Unknown_809710();								// 0x809710: +0x7C cleared
	bool Unknown_809730();								// 0x809730: +0x7C set
	bool Attach_Camera(ScriptedMovieLineClass *params);		// 0x8052E0 (FAIL_IF lines 1780 / 1789, G_ASSERTs 1787 / 1791): the camera onto a bone of the slot's mesh  // NAME 2: the user error's 'Attach_Camera'; NAME 1 [params]: neutral
	bool Attach_To_Bone(ScriptedMovieLineClass *params);		// 0x805810 (FAIL_IF lines 1881 / 1885 / 1913, G_ASSERTs 1905 / 1906): an object onto a bone of the host's mesh  // NAME 2: the user error's 'Attach_To_Bone'; NAME 1 [params]: neutral
	bool Attach_Light_To_Bone(ScriptedMovieLineClass *params);	// 0x8059A0 (FAIL_IF lines 1923 / 1930 / 1954, G_ASSERTs 1926 / 1927 / 1947): a light onto a bone of the host's mesh  // NAME 2: the user error's 'Attach_Light_To_Bone'; NAME 1 [params]: neutral
	bool Set_Light_Intensity(ScriptedMovieLineClass *params);	// 0x806100 (FAIL_IF lines 2096-2104): Lights[slot]'s intensity  // NAME 2: the user error's 'Set_Light_Intensity'; NAME 1 [params]: neutral
	bool Set_Light_Far_Attenuation(ScriptedMovieLineClass *params);	// 0x806280 (FAIL_IF lines 2130-2138)  // NAME 2: the user error's 'Set_Light_Far_Attenuation'; NAME 1 [params]: neutral
	bool Set_Light_Ambient_Color(ScriptedMovieLineClass *params);	// 0x806440 (FAIL_IF lines 2170-2186)  // NAME 2: the user error's 'Set_Light_Ambient_Color'; NAME 1 [params]: neutral
	bool Set_Light_Specular_Color(ScriptedMovieLineClass *params);	// 0x806670 (FAIL_IF lines 2212-2228)  // NAME 2: the user error's 'Set_Light_Specular_Color'; NAME 1 [params]: neutral
	bool Set_Light_Diffuse_Color(ScriptedMovieLineClass *params);	// 0x8068A0 (FAIL_IF lines 2254-2270)  // NAME 2: the user error's 'Set_Light_Diffuse_Color'; NAME 1 [params]: neutral
	bool Set_Camera_View_Plane(ScriptedMovieLineClass *params);	// 0x806AF0 (FAIL_IF lines 2318 / 2323): the camera's view plane, in degrees  // NAME 2: the user error's 'Set_Camera_View_Plane'; NAME 1 [params]: neutral
	bool Shake_Camera(ScriptedMovieLineClass *params);		// 0x808220 (FAIL_IF lines 2905 / 2909, G_ASSERT 'CameraEffects' 2912)  // NAME 2: the user error's 'Shake_Camera'; NAME 1 [params]: neutral
	bool Set_Ambient_Light(ScriptedMovieLineClass *params);	// 0x808330 (FAIL_IF lines 2935-2946): the scene's ambient light, at once or faded over a time  // NAME 2: the user error's 'Set_Ambient_Light'; NAME 1 [params]: neutral
	bool Turn_Off_Fog();								// 0x808840 (FAIL_IF 'ScriptedScene == NULL', l.3045): the scene's fog off	// NAME 5 thunk probable; was Unknown_808840
	bool Set_Screen_Fade_Color(ScriptedMovieLineClass *params);	// 0x808880 (FAIL_IF lines 3069-3081): the screen fade's colour over a time (0x7FFA30)  // NAME 2: the user error's 'Set_Screen_Fade_Color'; NAME 1 [params]: neutral
	bool Set_Screen_Fade_Opacity(ScriptedMovieLineClass *params);	// 0x808A00 (FAIL_IF lines 3107 / 3111): its opacity over a time (0x7FFBE0)  // NAME 2: the user error's 'Set_Screen_Fade_Opacity'; NAME 1 [params]: neutral
	bool Enable_Letterbox(ScriptedMovieLineClass *params, bool on);	// 0x808BB0 (FAIL_IF line 3167): the letterbox in or out over a time (0x7FF830)  // NAME 2: the user error's 'Enable_Letterbox'; NAME 1 [params, on]: neutral
	bool Set_Clip_Plane(ScriptedMovieLineClass *params);		// 0x808AD0 (FAIL_IF lines 3137 / 3141): the camera's clip planes  // NAME 2: the user error's 'Set_Clip_Plane'; NAME 1 [params]: neutral
	bool Stop_Audio(ScriptedMovieLineClass *params);			// 0x807020 (FAIL_IF line 2435): the sound of that name stopped  // NAME 2: the user error's 'Stop_Audio'; NAME 1 [params]: neutral
	bool Play_Animation(ScriptedMovieLineClass *params);		// 0x805000 (FAIL_IF lines 1673 / 1682, G_ASSERT 1679): the slot's animation (loop, two numbers)  // NAME 2: the user error's 'Play_Animation'; NAME 1 [params]: neutral
	bool Unknown_8051B0(ScriptedMovieLineClass *params);		// 0x8051B0 (FAIL_IF lines 1731 / 1740, G_ASSERT 1737; its user errors say Play_Animation): the slot's animation, held  // NAME 1 [params]: neutral
	bool Destroy_Object(ScriptedMovieLineClass *params);		// 0x8046E0 (FAIL_IF line 1494, G_ASSERT 'mesh' 1501): the slot's object deleted  // NAME 2: the user error's 'Destroy_Object'; NAME 1 [params]: neutral
	bool Toggle_Engine_Trails(ScriptedMovieLineClass *params, bool on);	// 0x808F00 (FAIL_IF line 3252, G_ASSERT 3258): the slot's engine trails (shiputils.cpp's 0x810750)  // NAME 2: the user error's 'Toggle_Engine_Trails'; NAME 1 [params, on]: neutral
	bool Hide_Object(ScriptedMovieLineClass *params, bool hide);	// 0x809890 (FAIL_IF line 3595, G_ASSERTs 3601 / 3602): the slot's model hidden or shown, its trails the other way  // NAME 2: the user error's 'Hide_Object'; NAME 1 [params, hide]: neutral
	bool Skip_Frames(ScriptedMovieLineClass *params);			// 0x8097D0 (FAIL_IF line 3567): +0x164 on by the frames at 30 a second  // NAME 2: the user error's 'Skip_Frames'; NAME 1 [params]: neutral
	bool Turn_On_Damage_Particles(ScriptedMovieLineClass *params); bool Unknown_809600(ScriptedMovieLineClass *params, int metal); bool Unknown_809750(bool value, ScriptedMovieLineClass *params); bool Create_Special_Effect_On_Object(ScriptedMovieLineClass *params); EffectClass *Unknown_8070C0(ClientClass *client, ScriptedMovieLineClass *params); int Unknown_803180(RenderObjClass *robj, const char *bone_name); int Unknown_802D80(RenderObjClass *model, const char *bone_name); bool Create_Special_Effect_Between_Objects(ScriptedMovieLineClass *params); bool Create_Special_Effect_Between_Bones(ScriptedMovieLineClass *params); bool Create_Special_Effect_Between_Object_And_Bone(ScriptedMovieLineClass *params); bool Create_Special_Effect_On_Bone(ScriptedMovieLineClass *params); bool Set_Fog(ScriptedMovieLineClass *params); bool Add_Camera(ScriptedMovieLineClass *params); bool Create_Skybox(ScriptedMovieLineClass *params); bool Create_Orbital(ScriptedMovieLineClass *params); virtual int Render(bool on); virtual void Shutdown(); virtual void Process(); void Unknown_802420(); bool Play_Audio(ScriptedMovieLineClass *params); bool Create_Object(ScriptedMovieLineClass *params, bool ship); bool Create_Light(ScriptedMovieLineClass *params, int type, bool from_bone); virtual CameraClass *Unknown_54() { return(ScriptedCamera); } virtual CameraClass *Unknown_58() { return(ScriptedCamera); } virtual SimpleSceneClass *Unknown_5C() { return(ScriptedScene); } void Unknown_8020B0(RenderObjClass *model, Vector3 a, Vector3 b, int metal); bool Change_Ship_Color(ScriptedMovieLineClass *params); bool Add_Name_Decal(ScriptedMovieLineClass *params); bool Add_Decal_To_Ship(ScriptedMovieLineClass *params);	// 0x808FD0 (FAIL_IF lines 3286-3298), 0x809600 (FAIL_IF 3452: MAKE_SHIP_CHROME / BRONZE / COPPER), 0x809750 (G_ASSERT 3533), 0x8020B0 (the ship's metal colours, shiputils.cpp's 0x80EFF0)  names: the user errors' 'Turn_On_Damage_Particles', 'Change_Ship_Color' (0x808C30), 'Add_Name_Decal' (0x8091B0), 'Add_Decal_To_Ship' (0x8093D0), 'Create_Special_Effect_On_Object' (0x808090), '..._Between_Objects' (0x807600), '..._Between_Bones' (0x8078D0), '..._Between_Object_And_Bone' (0x807BE0), '..._On_Bone' (0x807EB0), 'Set_Fog' (0x808590), 'Add_Camera' (0x805420), 'Create_Skybox' (0x804800), 'Create_Orbital' (0x804CA0), the render +0x0C (0x8012C0), the shutdown +0x10 (0x8010A0), the frame +0x14 (0x801E60), 'Play_Audio' (0x806BD0), 'Create_Object' (0x804290: CREATE_OBJECT 0 / CREATE_SHIP_OBJECT 1), 'Create_Light' (0x805B60: point 0, directional 1, from a bone; 0x802D80 a bone's object id; 0x8070C0 makes its effect, 0x803180 its object's id, +0x5C 0x800820 is the scene); [params, metal, a, b, model]: neutral; [value]: the assert's  // NAME 5 thunk confirmed [Turn_On_Damage_Particles, Unknown_809600, Unknown_809750, Create_Special_Effect_On_Object, Unknown_8070C0, Unknown_803180, Unknown_802D80, Create_Special_Effect_Between_Objects, Create_Special_Effect_Between_Bones, Create_Special_Effect_Between_Object_And_Bone, Create_Special_Effect_On_Bone, Set_Fog, Add_Camera, Create_Skybox, Create_Orbital, Render, Shutdown, Process, Unknown_802420, Play_Audio, Create_Object, Create_Light, Unknown_54, Unknown_58, Unknown_5C, Unknown_8020B0, Change_Ship_Color, Add_Name_Decal, Add_Decal_To_Ship, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, params 1, metal 1, metal 1, a 1, b 1, model 1, model 1, bone_name 1, value 2, client 1, robj 1, bone_name 1, on 2, ship 2, type 2, from_bone 2]: binary.md 5.11
	ScriptedMovieInterfaceClass *ClientInterface;		// +0x4C (0x8023A0's G_ASSERT)  // NAME 2 builder: the assert's
	CameraClass *ScriptedCamera;						// +0x50: the camera (Set_Camera_View_Plane, Set_Clip_Plane; 0x8023A0 hands it to ClientInterface's +0x04)  // NAME 2 builder: the asserts' 'ScriptedCamera' (0x802420, Attach_Camera)
	SimpleSceneClass *ScriptedScene;					// +0x54 (its ambient light +0x1C, its fog colour +0x2C)  // NAME 2 builder: the FAIL_IF's
	std::vector<ScriptedMovieObjectStruct> Objects;		// +0x58: the script's objects by slot  // NAME 2: what it holds
	struct ScriptedMovieViewerSettingsStruct *ViewerSettings;	// +0x68 (scriptedmovie.cpp declares it; the shutdown 0x8010A0 calls its first member's slot +0x38)  // NAME 2 builder: the asserts' (0x8008B0, 0x8012C0)
	bool Unknown6C;										// +0x6C
	bool Unknown6D;										// +0x6D
	bool Unknown6E;										// +0x6E (0x802930: the movie ends once +0x6C..+0x6E are set)
	bool Unknown6F; float Unknown70; float Unknown74; float Unknown78;	// +0x6F, +0x78: an angle in radians (0x809750 sets both); +0x70 / +0x74: the pointer's last position (0x802420 turns the camera by it while +0x6F)
	bool Unknown7C;										// +0x7C
	char Unknown7D[0x80 - 0x7D];						// +0x7D
	unsigned int Unknown80;								// +0x80: the movie's time (0x802B20 adds the frame time)
	int CurrentCameraIndex;								// +0x84: CameraList's next  // NAME 2 builder: the asserts'
	ScriptedMovieFadeClass Unknown88;					// +0x88: the ambient light (0x8022C0)
	ScriptedMovieFadeClass UnknownAC;					// +0xAC: the fog colour (0x802330)
	enum { MAX_LIGHTS_PER_SCENE = 4 };					// NAME 2 builder: the FAIL_IFs' 'lightslot >= MAX_LIGHTS_PER_SCENE' ('Exceeding 4 lights per scene')
	LightClass *Lights[MAX_LIGHTS_PER_SCENE];			// +0xD0: the script's lights by slot  // NAME 2 builder: the FAIL_IFs' 'Lights[lightslot]'
	std::vector<ScriptedMovieLineClass *> Lines;		// +0xE0: the script's lines still to run, by frame  // NAME 2: what it holds
	std::vector<MeshSoundClass *> UnknownF0;	// +0xF0: meshsnd.cpp's sounds (0x802AD0)
	std::vector<ScriptedMovieBoneObjectStruct> BoneClientObjectList;	// +0x100: the bones' client objects (0x802D80)  // NAME 2 builder: the asserts' 'BoneClientObjectList[i]'
	std::vector<ScriptedMovieCameraStruct> CameraList;	// +0x110  // NAME 2 builder: the asserts' 'CameraList[CurrentCameraIndex]'
	SimpleSceneClass *BackgroundScene;					// +0x120: the skybox's scene, rendered at depth 1 between clip planes 20 and 100000 (0x801860)  // NAME 2 builder: the asserts' (0x804800)
	BackgroundInt *BackInterface;					// +0x124: the skybox's interface (backint.h)  // NAME 2 builder: the asserts' (0x804800)
	SimpleSceneClass *StarsScene;						// +0x128: the stars' scene, rendered between 50 and 150 (0x8019A0)  // NAME 2 builder: the asserts' 'StarsScene == NULL' (0x804A70)
	RefCountPtr<StarFieldClass> Stars;					// +0x12C (stars.h)  // NAME 2 builder: the asserts' 'Stars == NULL'
	class OrbitalManagerClass *OrbitalManager;				// +0x130: its near / far planes (0x801D70)  // NAME 2 builder: the assert's
	SimpleSceneClass *OrbitalScene;						// +0x134 (0x801AE0 renders it at depth 0.95..1)  // NAME 2 builder: the assert's
	unsigned Unknown138;								// +0x138: the orbital%04d.ini number (Create_Orbital; the orbital callback 0x804FE0 returns it)
	DazzleLayerClass *BackgroundDazzleLayer;			// +0x13C (0x801C40 renders it at depth 1)  // NAME 2 builder: the assert's
	EnvMapManagerClass *Unknown140; DecalLibraryClass *DecalMaterialManager;	// +0x140 (0x8020B0 hands it to shiputils.cpp's 0x80EFF0), +0x144 (Add_Decal_To_Ship hands it to 0x80E8C0)  // NAME 2 builder [DecalMaterialManager]: the assert's (0x8093D0)
	std::vector<ScriptedMovieEffectStruct> Effects;		// +0x148: the timed effects  // NAME 2: what it holds
	bool Unknown158; char Unknown159[3]; Render2DTextClass *Unknown15C; RefCountPtr<Font3DInstanceClass> Unknown160;	// +0x158: the stats shown (with +0x171), +0x15C: their text (the render 0x8012C0), +0x160: its font (the constructor: font12x16.tga)
	int Unknown164;										// +0x164 (Skip_Frames adds to it)
	bool Unknown168;									// +0x168 (0x802960: the space key toggles it)
	char Unknown169[0x16C - 0x169]; unsigned int Unknown16C; bool Unknown170;	// +0x169, +0x16C: the end time (0x801E60 fades out once Unknown80 reaches it), +0x170: faded
	bool Unknown171;									// +0x171 (Skip_Frames only while it is set)
	bool Unknown172; char Unknown173; char *Unknown174;	// +0x172 (0x8070C0: the effects are kept only while it is set; 0x801E60 sets it), +0x174: a sound's name (0x801E60 plays it once, then frees it)
};

// The 0x120 bytes at SpaceClientClass +0x13CC: 24 colours set to (1, 1, 1) by the out-of-line constructor 0x764FD0
// (between proj_decal_manager.cpp and tsk_game.cpp; file unknown)
class Unknown764FD0Class	// NAME 1: neutral (D10)
{
public:
	Unknown764FD0Class();								// 0x764FD0
	void Load_From_Options();								// 0x765010 (SpaceClientClass::Init)	// NAME 3 agree qwen+sonnet; was Unknown_765010
	Vector3 Unknown_765DF0(int index);					// 0x765DF0: colour index (0..23), else (1, 1, 1) (SpaceClientClass 0x750F70: the chat channel)  // NAME 1 [index]: neutral

	Vector3 Unknown00[24];	void Unknown_765540(); void Unknown_765BE0(); void Set_Color(int index, const Vector3 &color);	// +0x00  // NAME 3 agree qwen+sonnet [index 1 neutral, color 1 neutral]; was Unknown_765E40: what the constructor writes; 0x765540: the colours back into the options' 'Color_*' entries ('/setcolor', '/resetcolor' 0x747FA0); 0x765BE0: the default colours ('/resetcolor'); 0x765E40: colour 'index' (0..23) set, each part clamped to 0..1 ('/setcolor', 22 calls) / what it does with them
};

#pragma pack(push, 4)		// as ClientClass (client.h)
class CameraModuleClass; class CameraModuleSignal;	// the client's RTTI (the camera manager's callback, 0xB9AC18)
class SpaceClientClass : public ClientClass, public SpaceClientOptionsClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	SpaceClientClass(ClientTaskClass *task);						// 0x7405E0  // NAME 1 [task]: ClientTaskClass::Init passes this
	~SpaceClientClass();											// 0x740BB0
	virtual void Init();								// +0x00 0x741180: ClientTaskClass::Init calls it once Kernel is set
	virtual void Shutdown();							// +0x04 0x741BB0: ClientTaskClass::Shutdown
	virtual void Unknown_08();							// +0x08 0x7427A0 (empty)
	virtual void Process_Packets();						// +0x0C 0x7427C0 (S: 'SpaceClientClass::Process_Packets')
	virtual void Process_Messages();							// +0x10 0x7428F0: pumps the window's message queue (the base's name kept)  // NAME 5: thunk order probable, binary.md 5.11
	virtual int Do_Frame(bool focused);					// +0x14 0x742B60: ClientTaskClass::Sector, 0 .. 5
	virtual SpaceClientClass *As_Space_Client() { return(this); }		// +0x18 0x740AC0 (the base's returns 0)  // NAME 5: the FAIL_IF '!client->As_Space_Client()' (0xBA78A0)
	virtual unsigned Set_Avatar_ID(unsigned id);		// +0x24 0x745730: the base's
	virtual bool Handle_Command(const char *text);			// +0x34 0x74ABC0: the chat line's '/' commands ('/group', 'Unable to camp - insufficient marshmallows.'); true when it was one  // NAME 1 [text]: the chat line  // NAME 5: thunk order probable, binary.md 5.11
	bool Unknown_747510(const char *text);				// 0x747510 (0x74ABC0: '/group ...')  // NAME 1 [text]: the chat line
	bool Unknown_745FF0(const char *text);				// 0x745FF0 (0x74ABC0: '/chat ...')  // NAME 1 [text]: the chat line
	bool Unknown_747C70(const char *text);				// 0x747C70 (0x74ABC0: before the logoff commands)  // NAME 1 [text]: the chat line
	bool Unknown_747FA0(const char *text);				// 0x747FA0 (0x74ABC0: the first of five command groups after '/self tag')  // NAME 1 [text]: the chat line
	bool Unknown_749020(const char *text);				// 0x749020 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749590(const char *text);				// 0x749590 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749A70(const char *text);				// 0x749A70 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749ED0(const char *text);				// 0x749ED0 (0x74ABC0)  // NAME 1 [text]: the chat line
	virtual void Set_Debug_Mode(bool on);				// +0x3C 0x743330: the base's, then 'Debug mode turned %s.'
	virtual void Add_Object(ClientObjectClass *object);	// +0x40 0x744B90: the base's, then the main view's
	virtual ClientObjectClass *Remove_Object(unsigned id);	// +0x44 0x744BD0: the base's, then the main view's
	virtual void Load_INIs();							// +0x5C 0x740F60: action.ini, cskill_*.ini, testeffects.ini, gutter_color.ini, cbasset.ini  // NAME 2: what it does
	virtual void Unload_INIs();							// +0x60 0x741B70: Load_INIs undone by its last user  // NAME 2: what it does
	virtual void Render();							// +0x64 0x744690: ClientTaskClass::Render, Wait_For_Redirect	// NAME 5 thunk probable; was Unknown_64

	void Print(int channel, const char *format, ...);	// 0x74DF70 (cdecl): a line in the chat panel  // NAME 2: what it does
	UIViewClass *Unknown_742530(UIViewClass *view);		// 0x742530 (Shutdown passes 0; 0x745F30 the view of the new view mode): CurrentView becomes it, the old one is returned  // NAME 1 [view]: what it gets
	void Unknown_7429B0(); void Unknown_743440(); bool Unknown_7472A0(const char *text); bool Unknown_747AF0(const std::string &reason, bool quit); void Unknown_745080();	// 0x7429B0 (Do_Frame, after the lost-dialog check; FAIL_IF '!CurrentView', l.749); no caller in the client, each: 0x743440 (the input queue's events to the dispatcher, the scripted movie view or 0x7436A0); 0x7472A0 ('/latency get|set ...' on the connection's slot +0x30); 0x747AF0 (LOGOFF_REQUEST sent with Unknown138C = 1, then 0x743290's switch when set_state); 0x745080 (settings.ini's Lights / GlobalZ and the two views' 0x6B4900 saved)  // NAME 1 [text, reason, quit]: the chat line; what 0x74ABC0 passes
	void Unknown_743380(KernelEventClass *event);		// 0x743380 (Do_Frame: the input queue's event without the +0x1278 source)  // NAME 1 [event]: what it gets
	bool Unknown_7436A0(KernelEventClass event);		// 0x7436A0 (Do_Frame: an event no dispatcher took; false: 0x744240)  // NAME 1 [event]: what it gets
	void Unknown_744240(KernelEventClass event);		// 0x744240 (Do_Frame: an event 0x7436A0 refused)  // NAME 1 [event]: what it gets
	void Unknown_74EDB0();								// 0x74EDB0 (Do_Frame, after 0x7429B0)
	void Unknown_751660();								// 0x751660 (Do_Frame, after 0x74EDB0)
	void Unknown_74F5C0();								// 0x74F5C0 (Do_Frame, after 0x751660)
	void Unknown_7451D0();								// 0x7451D0 (Init)
	void Unknown_745350();								// 0x745350 (Init)
	void Unknown_744C10();								// 0x744C10 (Init, after the camera mode)
	void Select_Self();								// 0x744D80 (Init's camera block as a function; 0x6B58A0 calls it)	// NAME 3 agree qwen+sonnet; was Unknown_744D80
	void Unknown_744E50(CameraModuleSignal *signal, CameraModuleClass *camera);	// 0x744E50: the camera manager's callback (Init registers it, Shutdown removes it; it calls 0x744C10)  // NAME 1 [signal, camera]: the callback's types (the client's RTTI 0xB9AC18)
	void Unknown_7518A0();								// 0x7518A0 (Init)
	void Unknown_7511A0(); void Unknown_750C20(int index);	// 0x7511A0 (the main view's 0x514010, on every view-mode change); 0x750C20 (no caller: plays testeffects.ini's record)  // NAME 1 [index]: the record's
	void Unknown_7555B0();								// 0x7555B0 (Shutdown)
	void Unknown_755600();								// 0x755600 (0x745750, before the +0x1394 values go)
	void Unknown_743290();								// 0x743290 (cpacket.cpp: LOGOFF_CONFIRMATION 186)
	void Unknown_74CA70();								// 0x74CA70 (0x69F8F0): +0x1374 = 3
	bool Unknown_74D730();								// 0x74D730 (camera_manager.cpp 0x799E40): an object's Relationship.IsAttacking is set
	void Unknown_74D950();								// 0x74D950 (CHANGE_BASE_ASSET 38, after 0x744B60, for the objects 0x6F5A40 picks)
	bool Is_In_Space();								// 0x744B60 (cpacket.cpp: REMOVE 7, GROUP 30)	// NAME 3 agree qwen+sonnet; was Unknown_744B60
	void Unknown_74C530(unsigned id);					// 0x74C530 (cpacket.cpp: REMOVE 7 passes its GameID)  // NAME 1 [id]: the packet's GameID
	bool Unknown_74B5E0();								// 0x74B5E0 (0x639630, 0x63A100): the task's Is_Focused
	void Unknown_74B600();								// 0x74B600 (cpacket.cpp: mode change 76, mode 0)
	void Unknown_74B640();								// 0x74B640 (cpacket.cpp: mode change 76, mode 1)
	void Unknown_74C3B0(int game_id, AvatarDescriptionClass &desc);	// 0x74C3B0 (cpacket.cpp: AVATAR_DESCRIPTION 97 passes its GameID and Desc)  // NAME 1 [game_id, desc]: the packet's fields
	void Unknown_745750();								// 0x745750 (cpacket.cpp: SERVER_HANDOFF 58)
	void Unknown_745AA0(float *turn, float *tilt, int *move_direction, bool fixed_speed);	// 0x745AA0 (no caller): postate's 0x717430 on the avatar's type-4 state  // NAME 2 [turn, tilt, move_direction, fixed_speed]: 0x717430's
	void Unknown_745B20(bool level, bool auto_level);	// 0x745B20: postate's 0x7179A0  // NAME 2 [level, auto_level]: 0x7179A0's
	void Unknown_745B90(float turn);					// 0x745B90 (ui_cpit.cpp 0x5806E0): turn, or level out below 0.0001  // NAME 2 [turn]: 0x717430's
	void Unknown_745C70(float tilt);					// 0x745C70 (0x5806E0): tilt, or auto-level below 0.0001  // NAME 2 [tilt]: 0x717430's
	void Unknown_745D50(float turn, float tilt);		// 0x745D50 (0x6B58A0)  // NAME 2 [turn, tilt]: 0x717430's
	void Unknown_745DD0();								// 0x745DD0 (no caller): level and auto-level
	void Unknown_745E40(int move_direction, bool fixed_speed);	// 0x745E40 (0x5806E0, 19 calls)  // NAME 2 [move_direction, fixed_speed]: 0x717430's
	void Unknown_745000(int base_asset);				// 0x745000 (cpacket.cpp: SERVER_PARAMETERS 66 passes its BackdropBaseAsset)  // NAME 1 [base_asset]: the packet's field
	void Unknown_750A70(unsigned sector);				// 0x750A70 (cpacket.cpp: SERVER_PARAMETERS 66 passes its SectorNum)  // NAME 1 [sector]: the packet's field
	void Unknown_74BB50(int type);						// 0x74BB50: 'Logging off to desktop.' (1), '... login screen.' (2), '... character selection.' (3) when Unknown138C is set, then LOGOFF_REQUEST on the connection  // NAME 1 [type]: what it selects
	void Unknown_74C690();								// 0x74C690: every Unknown1394 value's slot +0x38 and release, then the table cleared (as the destructor)
	bool Unknown_745490();								// 0x745490: the current camera mode saved into 'cam<character id>.ini' (angles in degrees)
	bool Is_In_Group();								// 0x74D570 (0x65CCD0, 0x7C44B0, 0x7C4940): the player is in a group (a GroupInfo member with a name)	// NAME 5 thunk probable; was Unknown_74D570
	bool Is_Group_Leader();								// 0x74D690 (CTA_RESPONSE's handler 0x73DAA0, 0x645510): the player leads its group (GroupInfo.IsGroupLeader)	// NAME 5 thunk probable; was Unknown_74D690
	bool Is_PVP_Attackable(ClientObjectClass *co);			// 0x74D780: co is another avatar, not skipped by 0x70BAC0, and both are in PvP (FAIL_IFs '!co', '!avatar', ll.4521 / 4524)	// NAME 5 thunk probable [co 1]; was Unknown_74D780
	bool Unknown_74D8B0(ClientObjectClass *co);			// 0x74D8B0: the debug object's or co's 0x6F5F60 (FAIL_IFs '!player_co', '!co', ll.4552 / 4553)  // NAME 1 [co]: the FAIL_IF's name
	bool Is_In_PVP() const;								// 0x74D870: the debug object's 0x6F5ED0 ('IsInPVP'; FAIL_IF '!co', l.4545)  // NAME 5: thunk order probable, binary.md 5.11
	void Unknown_74BC20(int arg);						// 0x74BC20: the 3-D movie view made and shown, view mode 3 (G_ASSERT '!Movie3DView', l.4090)  // NAME 1 [arg]: neutral
	void Unknown_74BD10();								// 0x74BD10: the 3-D movie view ended, the view mode before it back (l.4104)
	void Unknown_74BD90(const char *filename);			// 0x74BD90: the scripted movie view made, view mode 6 (G_ASSERT '!ScriptedMovieView', l.4117)  // NAME 1 neutral [filename 2]: what the scripted movie view's constructor gets
	void Unknown_74BF00(int mode);						// 0x74BF00: the scripted movie view ended into view mode 'mode' (l.4127)  // NAME 1 [mode]: what it is
	void Unknown_744E70(bool arg);						// 0x744E70: the main view's target (FAIL_IF '!target', l.2110) as an ACTION 44 packet, else the chat panel's +0x138  // NAME 1 [arg]: neutral
	AvatarClass *Get_Avatar_Object(unsigned id);	// 0x74C7B0: Unknown1394's value of id, its 0x77E3F0 given EnvironmentMapManager  // NAME 5 thunk probable [id 2 builder]; was Unknown_74C7B0: chance 0.0024 (SL, run 2026-12-04; the name hits with an int id too); id: the table's key
	AvatarClass *Unknown_74C840(unsigned id);	// 0x74C840: as 0x74C7B0 through 0x77E610  // NAME 1 [id]: the table's key
	AvatarClass *Unknown_74C8D0(const char *name);	// 0x74C8D0: as 0x74C840 for the named object's GameID  // NAME 1 [name]: Find_Object's
	int *Unknown_74C960(unsigned id);					// 0x74C960: Unknown1394's value's +0xF8  // NAME 1 [id]: the table's key
	void Set_Current_Talk_Tree(const RefCountPtr<TalkTreeInterface> &tree);	// 0x74C9D0: Unknown1298 set, or reset to Unknown129C  // NAME 1 [tree]: what it holds  // NAME 5: thunk order probable, binary.md 5.11
	void Unknown_745F30(int type);						// 0x745F30 (cpacket.cpp: CLIENT_TYPE 60 passes 0, 1 or 5 for the packet's Type 0, 1 or 2)  // NAME 1 [type]: what the handler passes
	void Unknown_74B680(bool request, int starbase_id);	// 0x74B680 (cpacket.cpp: starbase tow 80 passes 0 and StarbaseID1; true sends STARBASE_REQUEST action 0, false enters the starbase view)  // NAME 1 [request, starbase_id]: what the flag does; what the handler passes
	void Unknown_74BA30(bool request, int starbase_id, int mode);	// 0x74BA30 (cpacket.cpp: STARBASE_SET 79 passes 0, StarbaseID and 0 / 1 / 5 by its exit mode; sbaseview.cpp passes true: STARBASE_REQUEST action 1)  // NAME 1 [request, starbase_id, mode]: what the flag does; what the handler passes
	void Unknown_750F70(const char *name, int channel);	// 0x750F70 (cpacket.cpp: CLIENT_CHAT_EVENT 165, the sender and 2..15 by the channel)  // NAME 1 [name, channel]: what the handler passes
	void Unknown_74D990(int color, char *text, int a);	// 0x74D990 (cpacket.cpp: MESSAGE_STRING 29 passes 0 last)  // NAME 1 [color, text, a]: what the handler passes
	void Unknown_74E710(const std::string &message, int id, int type);	// 0x74E710 (cpacket.cpp: CONFIRMED_ACTION_OFFER 190)  // NAME 1 [message, id, type]: the packet's fields
	void Unknown_74EB00(int type, int id);				// 0x74EB00 (cpacket.cpp: the confirmed action's timeout 191)  // NAME 1 [type, id]: the packet's fields
	void Unknown_751460(int points_total, int points_spent);	// 0x751460 (cpacket.cpp: the referral points 233)  // NAME 1 [points_total, points_spent]: the packet's fields
	void Unknown_750800();								// 0x750800 (the chat panel's 0x563280, its message button): yes to the oldest type 1 offer
	void Unknown_7517E0(int a, int b, int c, int d);		// 0x7517E0 (cpacket.cpp: GUILD_PLAYER_PERMISSIONS 210 passes its four fields)  // NAME 1 [a, b, c, d]: neutral
	void Unknown_751850(std::vector<GuildRankNameStruct> &ranks);	// 0x751850 (cpacket.cpp: GUILD_RANK_NAMES_SECTOR 211)  // NAME 1 [ranks]: the packet's field
	void Unknown_745160(); void Unknown_744560(int arg);	// 0x745160: the cockpit's 0x584A60 after clearing IsInitializing; 0x744560 (ui_cpit.cpp passes 11 when the hulk is let in, 12 when it goes)  // NAME 1 [arg]: neutral
	void Unknown_745050();								// 0x745050: 0x745000 again with the kept base asset (scriptedmovie.cpp's neighbourhood 0x8010A0)
	void Unknown_7456B0();								// 0x7456B0: the main view's debris mode and four resets
	void Unknown_74BFB0(); void Process_AI();			// 0x74BFB0 (0x744690, after the listener); 0x744260 (Do_Frame, after Process_Packets): every object's slot +0x20, the camera, the finished effects, the third list's records (S: 'SpaceClientClass::Process_AI')
	void Unknown_745EC0(FileClass *file, int indent);	// 0x745EC0: 'Client %x' and the main view's dump  // NAME 1 [file, indent]: Printf_Indented's
	ClientObjectClass *Unknown_74BF80();				// 0x74BF80: the object of Unknown1328, else NULL
	void Unknown_74C370(RefCountClass *object);			// 0x74C370: Unknown12B8's reference-counted setter (0x7EFA40 calls it)  // NAME 1 [object]: neutral
	void Unknown_74FA30();								// 0x74FA30 (0x750210)
	void Unknown_74FEC0();								// 0x74FEC0 (0x750210)
	void Unknown_750210();								// 0x750210: 0x74FA30, 0x74FEC0, then the chat panel's +0xE0
	void Unknown_750260(bool reset);					// 0x750260 (the main view's 0x50D520 passes 0 with the options' +0x05): the audio debug page  // NAME 2 [reset]: true sets every sample name to NONE
	void Unknown_750B30(float elevation);				// 0x750B30: SectorSound's Update 0x43C660  // NAME 2 [elevation]: what SectorSoundClass::Update compares with the ini's MaxElevation
	void Unknown_74E580(const char *text, const char *type, const char *value);	// 0x74E580 (the guild confirmations 0x73E720 / 0x73EEF0)  // NAME 1 [text, type, value]: what it does with them
	void Unknown_74DFF0(int color, const char *text, int message_type, int arg);	// 0x74DFF0 (cpacket.cpp: GUILD_MESSAGE 208 passes 8, the substituted text, MessageType, 0)  // NAME 1 [color, text, message_type, arg]: what the handler passes
	bool Is_Incapacitated();								// 0x750B60 (camera_manager.cpp 0x7992F0 / 0x7993E0): the avatar is incapacitated (its aux data IsIncapacitated)  // NAME 5 thunk probable; was Unknown_750B60: chance 0.0033 (SL, run 2026-12-04)
	AvatarDescriptionClass *Get_Avatar_Description();		// (inline: the avatar's description from Unknown1394, else NULL; 0x74BFB0 its music race)  // NAME 2 builder: what it returns
	bool IsInitializing;									// +0x1198 (true)	// NAME 3 agree qwen+sonnet; was Unknown1198
	std::string Unknown119C;							// +0x119C
	std::deque<int> Unknown11AC[2];						// +0x11AC (0x30 bytes each: the elements' constructor 0x740AE0, destructor 0x755A10)
	std::deque<int> Unknown120C[2];						// +0x120C
	int Unknown126C;									// +0x126C (-1)
	InputDispatcherClass *Unknown1270;					// +0x1270 Init: the input dispatcher (inpdsp.cpp)
	LoginUnknown18Class *Mouse;					// +0x1274 Init: the software mouse (0x514FE0)
	GadgetListManagerClass *GadgetList;					// +0x1278 (0x742530: the current view's +0x2C; GadgetClass::Process_Input gets it)  // NAME 2 builder: the current view's gadget list manager (gadget_list_manager.cpp's class); was Unknown1278
	RefCountPtr<ChatPanelInterface> ChatPanel;			// +0x127C Init (the reference count at +0x3C)  // NAME 2 d24: its file's
	LineDisplayInterface *LineDisplay;					// +0x1280 Init  // NAME 2 d24: its file's
	PDAInterface *PDAWindow;					// +0x1284 Init  // NAME 2: what it is (the class took the name PDAInterface: thunk order)
	int Unknown1288;									// +0x1288
	BridgeInterface *Bridge;							// +0x128C Init  // NAME 1: what it is
	HotKeysInterface *HotKeys;							// +0x1290 Init  // NAME 2 d24: its file's
	VerbManagerClass *VerbManager;						// +0x1294 Init  // NAME 2 d24: its file's
	RefCountPtr<TalkTreeInterface> Unknown1298;		// +0x1298 Init: Unknown129C's object (the starbase view's 0x69F8F0: its +0x190)
	RefCountPtr<SpaceTalkTreeInterface> Unknown129C;		// +0x129C Init
	GalaxyMapClient *GalaxyMap;	GalaxyMapClient *Get_Galaxy_Map() { return(GalaxyMap); }	// +0x12A0 Init; the getter: galaxy_map_pip.cpp's 0x53F390 reads it through it  // NAME 2 builder [GalaxyMap 2 d24: its file's, Get_Galaxy_Map 2 builder: what it returns]
	ClientObjectClass *Get_Target();	TargetSelectClass *Targeting;	// 0x744FE0: the main view's slot +0x5C (targeting.cpp)  // NAME 2: what it returns; +0x12A4 Init  // NAME 2: the asserts'
	CameraManagerClass *CameraManager;					// +0x12A8 Init  // NAME 2 d24: its file's
	int Unknown12AC;									// +0x12AC (the constructor leaves it)
	DurationClass Unknown12B0;							// +0x12B0 Init: the base's CurrentTime, zero-extended: every client write stores the pair (the clock, then 0: 0x741771, 0x744D8A, 0x50AC98; the constructor's 0x7406D7 two zeros), nothing reads it
	// +0x12B4: Unknown12B0's high half
	RefCountClass *Unknown12B8;							// +0x12B8 (0x74C370: released, set, referenced)
	SClientUnknown12BCClass *Unknown12BC;				// +0x12BC (Shutdown deletes it)
	PlayerAuxDataClass *AuxData;							// +0x12C0 (0x7518A0's G_ASSERT '!AuxData' before its new; AUX_DATA 27 decodes into it)  // NAME 2 builder: the assert's name
	VectorClass<SClientUnknown12C4Class *> PlayerVarAuxData;	// +0x12C4 vtable 0xB032BC, one entry (NULL; 0x7518A0 sets it to a new HullPreviewAuxDataClass)  // NAME 2 builder: 0x7518A0's assert '!PlayerVarAuxData[lp]'
	int Unknown12D4;									// +0x12D4
	CharacterTicketClass Ticket;									// +0x12D8 NAME 1: ClientTaskClass::Init copies the ticket here  // NAME 2 builder
	bool Unknown1320;	bool Get_Unknown1320() { return(Unknown1320); }	// +0x1320 (true); the getter: 0x6F5140's three inline copies in 0x6FCB70 and mainview 0x5137F0's argument slot read the flag through it  // NAME 1 neutral [Unknown1320 1 neutral, Get_Unknown1320 1 neutral]: placeholders kept: the flag turns WW3D's overbright modify on at a model's load (0x6F5140) and goes to Create_Land and the environment maps
	int Unknown1324;									// +0x1324
	int Unknown1328;									// +0x1328 (the constructor leaves it)
	MusicManagerClass *MusicManager;					// +0x132C Init  // NAME 2 d24: its file's
	SectorSoundClass *SectorSound;						// +0x1330: the sector's ambient sounds (0x750A70 makes it for SERVER_PARAMETERS' sector; Shutdown deletes it)  // NAME 2: what it holds
	DecalLibraryClass *Unknown1334;	EnvMapManagerClass *Peek_Environment_Map_Manager() { return(EnvironmentMapManager); }	// +0x1334; the getter reads +0x1338 below (ui_avatar_cust.cpp's 0x54E690 / 0x54E7F0)  // NAME 1 [Peek_Environment_Map_Manager]: neutral (D10)
	EnvMapManagerClass *EnvironmentMapManager;	// +0x1338  // NAME 2 builder: option.cpp's and scriptedmovie.cpp's asserts 'sclient->EnvironmentMapManager'
	ProjDecalManagerClass *ProjDecalManager;			// +0x133C  // NAME 2 d24: its file's
	VectorClass<Vector3> Unknown1340;					// +0x1340 vtable 0xAE9B0C
	UIViewClass *CurrentView;								// +0x1350 (0x7429B0's FAIL_IF '!CurrentView')
	MainViewClass *MainView;							// +0x1354 Init  // NAME 2 d24: its file's
	UIViewClass *Unknown1358;								// +0x1358 Init (0x514CC0, 0x50 bytes)
	StarbaseViewClass *StarbaseView;						// +0x135C (0x744690 reads its camera +0x6C, 0x742530 its PTrade +0x1A4)	// NAME 3 agree qwen+sonnet; was Unknown135C
	Movie3DViewClass *Movie3DView;						// +0x1360 view mode 3 (the client's G_ASSERT names, ll.4090 / 4104)
	ScriptedMovieViewClass *ScriptedMovieView;			// +0x1364 view mode 6 (the client's G_ASSERT names, ll.4117 / 4127)
	LoadingViewClass *LoadingView;						// +0x1368 Init  // NAME 2 d24: its file's
	int Get_Mode() { return(ViewMode); }				// (inline: the main view's 0x514010 G_ASSERT 'Get_Client()->Get_Mode() == newmode')  // NAME 2 builder: the assert's
	int ViewMode;										// +0x136C (2; 3: the 3-D movie view, 6: the scripted movie view)  // NAME 2: what Do_Frame's asserts show
	int Unknown1370;									// +0x1370 (3)
	int Unknown1374;									// +0x1374 (3)
	int Unknown1378;									// +0x1378
	bool Unknown137C;									// +0x137C
	int Unknown1380;									// +0x1380
	ClientTaskClass *Task;								// +0x1384 the constructor's argument  // NAME 2: what it holds
	bool Unknown1388;									// +0x1388
	int Unknown138C;									// +0x138C (1 after '/camp')
	float Unknown1390;									// +0x1390 (the main view's Update adds it to the hours in debug mode)
	std::hash_map<unsigned, AvatarClass *> Unknown1394;	// +0x1394 keyed by game id (0x756820: the debug object's)
	int DockTargetID;									// +0x13AC	// NAME 3 agree qwen+sonnet; was Unknown13AC
	int Unknown13B0;									// +0x13B0
	int TractorTargetID;	int Get_Tractor_Target_ID() { return(TractorTargetID); }	// +0x13B4; the getter: one inline layer at camera_manager.cpp's 0x799E40 bit 15 lookup (its Get_Avatar / Unknown_24 vtable registers)	// device (D302): inline-layer, holds 0x799E40 (Client->TractorTargetID read directly loses it; no client name, no out-of-line copy)	// NAME 3 agree qwen+sonnet [TractorTargetID 3 agree, Get_Tractor_Target_ID 2 builder]; was Unknown13B4
	int LandTargetID;									// +0x13B8	// NAME 3 agree qwen+sonnet; was Unknown13B8
	int Unknown13BC;									// +0x13BC
	bool Unknown13C0;									// +0x13C0
	bool Unknown13C1;									// +0x13C1
	Render2DTextClass *Text;							// +0x13C4 Init: font_med10.tga's text  // NAME 2: what it holds
	RefCountPtr<Font3DInstanceClass> Font;				// +0x13C8 Init: font_med10.tga  // NAME 2: what it holds
	Unknown764FD0Class Unknown13CC;						// +0x13CC
	int Unknown14EC;									// +0x14EC
	bool Unknown14F0;									// +0x14F0
	int Unknown14F4;									// +0x14F4
};
#pragma pack(pop)

// The scripted movie view's link back to SpaceClientClass (vtable 0xB032F8, 8 bytes; 0x74BD90 makes it)
class SClientMovieCallbackClass	// NAME 1: neutral (D10)
{
public:
	SClientMovieCallbackClass(SpaceClientClass *client) { Client = client; }
	virtual SpaceClientClass *Get_Client() { return(Client); }	// +0x00 0x74BEA0  // NAME 2: what it returns
	virtual void Unknown_04(RefCountClass *object) { Client->Unknown_74C370(object); }	// +0x04 0x74BEC0: SpaceClientClass's 0x74C370  // NAME 1 [object]: neutral

	SpaceClientClass *Client;									// +0x04  // NAME 2: what it holds
};


#include "radar_system.h"	// RadarSystemClass (the main view's +0x80)
#include "pdaint.h"	// PDAInterface (SpaceClientClass +0x1284)

#endif
