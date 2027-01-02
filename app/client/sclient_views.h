// Earth & Beyond client (reconstruction)
/*
**	sclient_views.h: the views, interfaces and dialogs SpaceClientClass holds (ViewClass, UIViewClass, the main and loading
**	views, the trade window), out of sclient.h: the client's sbaseview.cpp sees StarbaseViewClass before SpaceClientClass
**	(it emits ~RefCountPtr<TalkTreeInterface> 0x6A28E0 between ManufacturingInterface's 0x6A2870 and JobsInterface's 0x6A2920,
**	StarbaseViewClass's member order), so sbaseview.h cannot include SpaceClientClass. One header until evidence splits
**	it by view file. PLACEMENT: provisional (D137): a view file's own object (its __FILE__ or emission order) would split it.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef SCLIENT_VIEWS_H  // NAME 1 [sclient_views]: provisional (D137)
#define SCLIENT_VIEWS_H

#include "client.h"
#include "soptions.h"
#include "tasks\tsk_game.h"
#include "vector.h"
#include "vector2.h"
#include "vector3.h"
#include "intersec.h"
#include "intrface.h"
#include "w3derr.h"
#include <queue>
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

#include "..\shared\referral.h"	// the referral rewards SClient 0x751460 sums (ReferralRewardsClass, BuddyRewardStruct)














class MainViewClass; class ScriptedMovieViewClass;	// (scriptedmovie.h)
class CameraClass;

class LandClass;
class SimpleSceneClass;
class DazzleLayerClass;
class LightClass;
class StarFieldClass;
class OrbitalManagerClass;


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
class AuxDataClass;	// the elements of SpaceClientClass +0x12C4 (auxdata.h)
class DecalLibraryClass;	// NAME 1: neutral (D10): 0xB8 bytes, destructor 0x618A50; decal.cpp's 0x75BE00 loads the decal INIs into it
class EnvironmentMapManagerClass;	// NAME 5 thunk confirmed; was EnvMapManagerClass
class SClientUnknown12BCClass;	// NAME 1: neutral (D10): what SpaceClientClass +0x12BC points to (a virtual destructor)

class SectorSoundClass;		// audio\sectorsound.h: what SpaceClientClass +0x1330 points to (0x58 bytes, destructor 0x43C560)
class ProjDecalManagerClass;		// NAME 2 d24: class-from-file (D24) for proj_decal_manager.cpp (0x763050 loads 'proj_dec.ini' into it; 0x10 bytes, one vector)
class AvatarClass;	// avatar.h: the values of SpaceClientClass +0x1394 (0x77B870's 0x384 bytes)




class AvatarDescriptionClass;				// avatar_desc.h
struct RankNamesStruct;			// pkguild.h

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
	bool Is_Over_Option(float x, float y);				// 0x5898F0 (gd_text_editor.cpp's 0x6735A0: the point on one of its gadgets)  // NAME 2 builder [Is_Over_Option 2, x 1, y 1]: true when the point is over one of the options' gadgets; was Unknown_5898F0
	void Update_Browser();								// 0x588870 (UIViewClass's +0x14 0x65B470: the HTML box's browser)	// NAME 3 agree qwen+sonnet; was Unknown_588870
	void Show_Message(const char *type, bool follow_mouse, const char *text, int width, bool hide_on_key, bool flush);	// 0x588A70 (102 callers; GROUP 30, DIALOG 98: "GROUP_INVITE", "OK", "YES_NO", "OK_CANCEL", "server_message")  // NAME 2 builder [Show_Message 2, type 1, follow_mouse 1, text 1, width 1, hide_on_key 1, flush 1]: shows (or queues) the box of that type; its callers' strings are the types; was Unknown_588A70
	bool Is_HTML() { return stricmp(Type, "HTML") == 0; }	// (LoginTaskClass::Run: inline, the client computes the name in eax)  // NAME 1: what it tests

	void Close_Message(const char *type);				// 0x5896C0 (ui_trade.cpp: the 'BUY_CONFIRMATION' box closed)  // NAME 2 builder [Close_Message 2, type 1]: deactivates the box when the shown type matches; was Unknown_5896C0

	int Get_Button(const char *button);				// 0x5890B0 (SpaceClientClass::Do_Frame passes NULL after 'Lost connection to server.'; tsk_login.h: the button pressed)  // NAME 2 builder [Get_Button 2, button 2]: returns and clears the pressed button of a box of that type; was Unknown_5890B0
	// (+0x04..+0x50: gclass.h's GClass slots)
	virtual void Activate();							// +0x58 0x588480 (shown, when it has options)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x588640 (SpaceClientClass::Do_Frame: the main view's, once the lost-connection box is answered; the next queued box)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x588A20 (an option's key: kept for 0x5890B0)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	void Load_Section();								// 0x587D50 (dialogbox.ini's section Type: the headers and the options)  // NAME 2 builder [Load_Section 2]: reads dialogbox.ini's section of the type: headers and options; was Unknown_587D50
	void Remove_Options();								// 0x588340 (the options and the headers removed)  // NAME 2 builder [Remove_Options 2]: removes the options and the headers; was Unknown_588340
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
	std::queue<ViewUnknown34MessageStruct *> Queue;		// +0x1AC  // NAME 1: what it holds
	bool HTML;											// +0x1DC (the type "HTML")  // NAME 1: Is_HTML's
	std::string URL;									// +0x1E0 ('about:<html>...' and the text)  // NAME 1: what 0x7CAD00 gets
	int BrowserDelay;									// +0x1F0 (3 frames from 0x588480 to the browser's open, 0x588870)  // NAME 1: what it counts
	int MaxLines;										// +0x1F4 (10; 16 with FONT_SMALL)  // NAME 1: the headers' count
};

#include "view.h"
































class GadgetListManager;
class ToolTipClass;
class CameraEffectsClass;

// uiview.cpp's view (0x4C bytes): the base of the six views at SpaceClientClass +0x1354..+0x1368 (the slots every one of
// them gets: the deleting destructor, +0x04 after construction, +0x10 in Shutdown)
class UIViewClass : public ViewClass	// NAME 5: the client's profile label 'UIViewClass::Render' (0x65B330, uiview.cpp's __FILE__)
{
public:
	UIViewClass(ClientTaskClass *task, int arg);			// 0x65A6C0 (table 0xAF97E4; the task to +0x14, arg to +0x18; 0x514CC0's view passes 1, 0x65B810 inlines it with 0)  // NAME 1 [task, arg]: what the callers pass
	virtual ~UIViewClass();								// +0x00 0x65A760 (Shutdown deletes through it; the main view's destructor calls it)
	virtual void Init();							// +0x04 0x65A820 (Init calls it after construction: the scenes, the cameras, the interface)  // NAME 5 thunk confirmed
	virtual void Init_Interface() {}						// +0x08 0x65A710 (Init: the main view's, +0x1358's)  // NAME 5 thunk confirmed
	virtual int Render(bool on);					// +0x0C 0x65B330 (the base's: UIViewClass::Render) Process_Packets passes true to the loading view (the main view's renders and returns a WW3DErrorType)  // NAME 5 thunk confirmed [on 1]
	virtual void Shutdown();							// +0x10 0x65B4A0 Shutdown (the main view's 0x50C2F0 calls this one, past 0x65B810's 0x65B8B0)  // NAME 5 thunk confirmed
	virtual void Process();							// +0x14 0x65B470 SpaceClientClass::Do_Frame: the current view's, after Process_AI  // NAME 5 thunk confirmed
	virtual UIViewClass *Unknown_1C() { return(this); }	// +0x1C 0x50B720  // NAME 1 neutral: slot of view.h, not this unit: a cast to UIViewClass
	virtual void Set_Up_Cameras();							// +0x40 0x65AB10 (the cameras by the view's kind +0x18, then the view plane 0x65B570)  // NAME 2 builder [Set_Up_Cameras 2]: sets both cameras by the view's kind; was Unknown_40
	virtual LoginUnknown18Class *Unknown_44() { return(NULL); }	// +0x44 0x514D50 (UIClientViewClass's 0x65B8D0: the client's software mouse)  // NAME 1 neutral: the client's software mouse, 0 here
	virtual SimpleSceneClass *Unknown_48() { return(WorldScene); }	// +0x48 0x50B740 (CLIENT_DAMAGE 100 hands its result to Add_Effect's scene)  // NAME 1 neutral: the +0x24 scene, as +0x3C
	virtual CameraClass *Unknown_4C() { return(WorldCamera); }	// +0x4C 0x50B760  // NAME 1 neutral: the +0x28 camera
	virtual SimpleSceneClass *Unknown_50() { return(InterfaceScene); }	// +0x50 0x50B780 (the main view's 0x50BA60 holds its result in a RefCountPtr)  // NAME 1 neutral: the +0x1C scene
	virtual CameraClass *Unknown_54() { return(InterfaceCamera.Peek()); }	// +0x54 0x50B7A0  // NAME 1 neutral: the +0x20 camera
	virtual SimpleSceneClass *Unknown_3C() { return(WorldScene); }	// +0x3C 0x50B7C0  // NAME 1 neutral: the +0x24 scene; mainview.obj emits it after +0x54
	virtual CameraClass *Get_Main_Camera() { return(NULL); }	// +0x58 0x514D70  // NAME 2 builder [Get_Main_Camera 2]: 0 here; the main view returns its camera; was Unknown_58

	bool Update_View_Plane();								// 0x65B570 (the view plane from the +0x54 camera, scaled by its z; inlined in 0x65AB10)  // NAME 2 builder [Update_View_Plane 2]: recomputes the view plane from the camera; was Unknown_65B570
	void Get_View_Plane(Vector2 &min, Vector2 &max);	// 0x65B610 (the view plane)  // NAME 2 builder [Get_View_Plane 2, min 1, max 1]: copies the view plane out, as CameraClass::Get_View_Plane; was Unknown_65B610
	void Normalized_To_View_Plane(const Vector2 &norm, Vector2 *coords);	// 0x65B650 (FAIL_IF '!coords': 0..1 to the view plane)  // NAME 2 builder [Normalized_To_View_Plane 2, norm 1, coords 2]: 0..1 to the view plane; coords is the FAIL_IF's; was Unknown_65B650
	void View_Plane_To_Normalized(const Vector2 &coords, Vector2 *norm);	// 0x65B6C0 (FAIL_IF '!norm', 'width == 0.0f', 'height == 0.0f': the view plane to 0..1)  // NAME 2 builder [View_Plane_To_Normalized 2, coords 1, norm 2]: the inverse; norm is the FAIL_IF's; was Unknown_65B6C0
	bool Add_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level);	// 0x65B7A0 (+0x1C's Add_PIP_Scene 0x6DA6F0)	// NAME 5 thunk probable [scene 1, camera 1, poly_budget 1, sort_level 1]; was Unknown_65B7A0
	bool Remove_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene);	// 0x65B7E0 (+0x1C's Remove_PIP_Scene 0x6DA730)	// NAME 5 thunk probable [scene 1]; was Unknown_65B7E0
	DialogBoxInterface *Get_Dialog() { return(Unknown34); }	// inline (GROUP 30 and DIALOG 98 read it into eax first)  // NAME 2 builder [Get_Dialog 2]: returns the view's message box; was Get_Unknown34
	ClientTaskClass *Get_Task() { return(Task); }	// inline (the constructors 0x5EF0B0, 0x574710 and 0x622180 read it into eax first)  // NAME 2 builder [Get_Task 2]: returns the view's task; was Get_Unknown14

	ClientTaskClass *Task;							// +0x14 (the constructor's task)  // NAME 2 builder [Task 2]: the constructor's task argument; was Unknown14
	int ViewKind;										// +0x18 (the constructor's arg: the view's kind, 0..6, that 0x65AB10 sets the cameras by)  // NAME 2 builder [ViewKind 2]: 0..6, what Set_Up_Cameras switches on; was Unknown18
	SimpleSceneClass *InterfaceScene;						// +0x1C (slot +0x50; the main view's 0x50CC10 checks its visibility with +0x20)  // NAME 2 builder [InterfaceScene 2]: the 2-D scene: the interface layers are made over it; was Unknown1C
	RefCountPtr<CameraClass> InterfaceCamera;					// +0x20 (slot +0x54; 0x65A820 assigns it through RefCountPtr, 0x65A760 releases it as a member: a RefCountPtr, as 0x514E70's Peek shows)  // NAME 2 builder [InterfaceCamera 2]: the 2-D camera of the interface scene; was Unknown20
	SimpleSceneClass *WorldScene;						// +0x24 (slots +0x3C, +0x48; checked with +0x28)  // NAME 2 builder [WorldScene 2]: the scene the 3-D camera renders; was Unknown24
	CameraClass *WorldCamera;								// +0x28 (slot +0x4C)  // NAME 2 builder [WorldCamera 2]: the 3-D camera of WorldScene; was Unknown28
	GadgetListManager *Gadgets;					// +0x2C (Init 0x65A820 makes it, 0x4C bytes; the destructor deletes it)  // NAME 2 builder [Gadgets 2]: the view's gadget list manager; was Unknown2C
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
class UIClientViewClass : public UIViewClass  // NAME 5 thunk confirmed; was Unknown65B810ViewClass
{
public:
	UIClientViewClass(ClientTaskClass *task, int arg);	// 0x65B810 (the base with 0; the task's Client (+0x78) to +0x4C; arg unused)  // NAME 1 [task, arg, UIClientViewClass 2]: what the main view passes
	virtual void Shutdown();							// +0x10 0x65B8B0 (+0x4C cleared, then the base's 0x65B4A0)
	virtual UIClientViewClass *Unknown_20() { return(this); }	// +0x20 0x50B7E0  // NAME 1 neutral: the view as an UIClientViewClass, or 0 (a cast slot; its class unnamed)
	virtual LoginUnknown18Class *Unknown_44();			// +0x44 0x65B8D0 (+0x4C's +0x1274, the software mouse; 0 without one)  // NAME 1 neutral: the client's software mouse

	SpaceClientClass *Get_Client() { return(Client); }			// (inline: the main view's 0x514010 G_ASSERT 'Get_Client()->Get_Mode() == newmode')  // NAME 2 builder: the assert's
	SpaceClientClass *Client;									// +0x4C 0x65B810 copies the task's Client (+0x78); the main view's 0x5137F0 asks its slot +0x18 for the SpaceClientClass  // NAME 2: what it holds
};

#include "unknown_5b7ab0.h"	// MenuInterfaceClass, the interface object of the view at SClient +0x1358 (0x5B7AB0)








// The 0x50-byte view at SpaceClientClass +0x1358 (SpaceClientClass::Init; constructor 0x514CC0, table 0xAED114): its functions follow
// mainview.cpp's, with no static initializer of their own before them, so they are kept at mainview.cpp's end
class MenuViewClass : public UIViewClass  // NAME 5 thunk confirmed
{
public:
	MenuViewClass(ClientTaskClass *task);		// 0x514CC0 (the base with 1)  // NAME 1 [task]: what SpaceClientClass::Init passes
	virtual ~MenuViewClass();					// +0x00 0x514DE0 (deleting 0x514DB0)
	virtual void Init_Interface();							// +0x08 0x514E70 (its interface object, on through +0x54, to 0x6B4940)  // NAME 5 thunk confirmed
	virtual UIViewClass *Unknown_2C() { return(this); }	// +0x2C 0x514D90  // NAME 1 neutral: slot of view.h, not this unit: a cast to MenuViewClass

	MenuInterfaceClass *MenuInterface;						// +0x4C (0x514E70 makes it; the destructor releases it)  // NAME 2 builder [MenuInterface 2]: the MenuInterfaceClass the view makes; was Unknown4C
};

class RadarSystem;


// ui_scan.cpp's scanner (the cockpit's +0xD4): ui_scan.h
class ScannerInterface;


class UIMeshClass;
// The interface base of the mesh windows (MeshInterfaceClass, 0xAC bytes; constructors 0x5BB320 / 0x5BB250): moved to its own
// header (interim placement, D137), included here where its view stood, for ui_cpit.h and ui_talkt.h below
#include "ui_mesh_interface.h"

















#include "ui_cpit.h"		// ui_cpit.cpp's cockpit interface (the main view's +0x1D0)
class CockpitInterface;		// (for ui_cpit.h included first: its own include of sclient.h reaches this before the class)
// ui_talkt.h is not included here: its RefCountPtr<AudibleSoundClass> member came before sbaseview.h's channels



// what the main view's +0x13C points to, as far as SERVER_PARAMETERS 66 reads it
class MainViewUnknown13CClass	// NAME 1: neutral (D10)
{
public:
	HeightMapClass *Get_Field() { return(Field); }		// (inline: SERVER_PARAMETERS 66 reads it through eax)  // NAME 2 builder [Get_Field 2]: returns Field; was Get_Unknown90

	char Unknown00[0x90];								// +0x00  // NAME 1 neutral: padding up to Field
	HeightMapClass *Field;						// +0x90: LandClass::Field  // NAME 2 builder [Field 2]: LandClass::Field, by the layout; was Unknown90
};




#include "..\shared\orbitalmanager.h"	// orbitalmanager.cpp's manager (the main view's +0x140, 0x1D4 bytes; WE4, 2026-11-07)









// what the main view's +0x48 points to (0x28 bytes, constructor 0x6E2BD0; slot +0x14 calls its +0x34): the camera
// effects, an SList of them (its table 0xAFFDDC: SList's slots 0x6E4000-0x6E46C0, then +0x34; the implicit
// destructor's deleting copy 0x6E2C10 calls SList's 0x6E2C40)
class CameraEffectsBase;
class CameraEffectsClass : public SList<CameraEffectsBase>	// NAME 2 d24: class-from-file (D24) for cameraeffects.cpp (0x6E32E0's; the member's name CameraEffects)
{
public:
	CameraEffectsClass(MainViewClass *view, SpaceClientClass *client);	// 0x6E2BD0  // NAME 1 [view, client]: what the main view passes
	virtual void Process();							// +0x34 0x6E2CC0 (the main view's slot +0x14): the ship's shake fields read, the effects run, the camera moved  // NAME 2 builder [Process 2]: runs the effects and moves the camera, every frame; was Unknown_34
	void Add_Effect(int type, float amount, float time);	// 0x6E32E0 (the scripted movie's Shake_Camera passes 3)  // NAME 3 agree qwen+sonnet [type 1 neutral, amount 1 neutral, time 1 neutral]; was Unknown_6E32E0: what Shake_Camera passes

	MainViewClass *View;								// +0x0C (the constructor's view; 0x6E2CC0 calls its +0x40 and +0x54)  // NAME 2: what it holds
	SpaceClientClass *Client;									// +0x10 (the constructor's client; 0x6E37F0 reads its ship's shield)  // NAME 2: what it holds
	bool CameraMoved;										// +0x14 (set when 0x6E2CC0 moved the camera: the next frame first resets the view's cameras)  // NAME 2 builder [CameraMoved 2]: set when the camera was moved; the next frame resets the cameras; was Unknown14
	bool Unknown15;										// +0x15 (the constructor sets it; the timed shake clears it)  // NAME 1 neutral: set true, cleared by the timed shake, never read
	Vector3 ShakeOffset;									// +0x18 (cameraeffects.cpp's effects add to it: 0x6E3710, 0x6E3B60)  // NAME 2 builder [ShakeOffset 2]: the offset the shake effects add up; was Unknown18
	bool HasShake;										// +0x24 (the same set it when they add; the constructor 0x6E2BD0 clears it)  // NAME 2 builder [HasShake 2]: set by an effect that added to the offset; was Unknown24
};























// what the main view's +0x1D4 points to (0x50C690 makes it with a layer of the base's +0x1C scene and +0x20 camera):
// ui_buff.cpp's buff display (ui_buff.h; 0xEC bytes, constructor 0x5608D0)
class BuffInterface;





// ui_ptrade.cpp's player trade interface: the main view's +0x1E4 (0x50C690 makes it, then its slot +0x7C with the view) and the starbase view's +0x1A4 (TRADE 31; 0x69B5E0)
// (over the base 0x5BB320 with a 'TRADE00A' mesh, 'fa_trade00a.ini'; tables 0xAF64CC / 0xAF64C0 / 0xAF64B4; destructor 0x5E1D80;
// laid out from the constructor and the set-up 0x5E1FA0, PT1 2026-11-05; interim placement in sclient.h, D137)
class RObjInventoryInterface;	// ui_inv.h's strip of slots (+0xAC, +0xB0)
class AvatarPIPClass;		// avatar_pip.cpp's (+0xCC, +0xD0: 0x3C bytes each)

// The credits entry the trade window holds at +0xB4: ui_stringentry.cpp's text entry (0xD0 bytes, constructor 0x649890, 'TRADE01A')
#include "ui_stringentry.h"

class PlayerTradeInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed
{
public:
	PlayerTradeInterface(SpaceClientClass *client);			// 0x5E1BE0 (0xE8 bytes; the main view's 0x50C690 and the starbase view's 0x69B5E0)  // NAME 1 [client]: what both pass
	virtual ~PlayerTradeInterface();							// 0x5E1D80 (slot 0x5E1D50; G_ASSERT 'State == UI_CLOSED', line 82)
	void Set_Awaiting_Confirmation(bool on); void Set_Trade_Confirmed(bool on); void Show_Trade_Completed();	// 0x5E2F70 (TRADE 31 types 3 / 4), 0x5E3050 (types 5 / 6), 0x5E3130 (type 2)  // NAME 2 builder [Set_Awaiting_Confirmation 2, on 1, Set_Trade_Confirmed 2, Show_Trade_Completed 2, Set_Trade_Confirmed on 1]: the texts each writes; was Unknown_5E2F70, Unknown_5E3050, Unknown_5E3130
	virtual void One_Time();							// +0x54 0x5E1FA0 (the set-up: the buttons, the inventories, the credits entry, the pips)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5E26F0 (activated)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5E2B30 (deactivated, when +0xD4 is 2)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x5E2BF0 (every frame: the texts, the credits entry, the pips; +0xD8 counts down)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5E2CE0 (the buttons: request 'Roll_Select02b.wav')  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5E2F00 (0x50C690: the view, 0; passed on to the inventories and, with false, the credits entry)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	protected: void Set_Text(const char *name, bool visible, const char *text); public:	// 0x5E3210 (FAIL_IF '!font', line 392: the style of that name on the mesh, its text, shown or hidden; inlined into 0x5E3340)  // NAME 5 thunk probable [name 1, visible 1, text 1]: tryname HIT, protected; sets a text style of the mesh; was Unknown_5E3210
	void Update_Credits_Text();								// 0x5E3340 (the credits texts: 'CREDITS_TRADE00', 'CRED1_TRADE00', 'CRED2_TRADE00')  // NAME 2 builder [Update_Credits_Text 2]: writes the three credit texts; was Unknown_5E3340
	protected: void Enable_Buttons(bool on); public:						// 0x5E3750: the four buttons' slot +0x40, the two inventories activated or deactivated	// NAME 5 thunk probable [on 1]; was Unknown_5E3750
	void Update_Offer();								// 0x5E37F0 (request 0x17 when the avatar's 'Inventory.PlayerTrade' or 'TradeMoney' is above 1, else 0x5E3340 once the other's 'TradeMoney' is)  // NAME 2 builder [Update_Offer 2]: sends or shows a changed offer; was Unknown_5E37F0
	void Process_Credits_Entry();								// 0x5E39F0 (the credits entry closed: request 0x18 with the amount, or 'Insufficient credits.')  // NAME 2 builder [Process_Credits_Entry 2]: handles the closed credits entry; was Unknown_5E39F0
	void Update_Recipient_Name();								// 0x5E3C90 ('RECIPIENT_NAME_TRADE00' empty: the other's full name)  // NAME 2 builder [Update_Recipient_Name 2]: fills the empty recipient name text; was Unknown_5E3C90

	RefCountPtr<RObjInventoryInterface> Unknown0AC;  // NAME 1 neutral: +0xAC 'TRADE00A.C%02d' 15, the player's items (the destructor releases it twice over: NULL, then as a member)
	RefCountPtr<RObjInventoryInterface> Unknown0B0;  // NAME 1 neutral: +0xB0 'TRADE00A.X%02d' 16, the other's items
	RefCountPtr<StringEntryInterface> CreditsEntry;		// +0xB4 the credits entry	// NAME 3 agree qwen+sonnet; was Unknown0B4
	int Unknown0B8;										// +0xB8 (the constructor clears it with +0xBC..+0xC8)  // NAME 1 neutral: only cleared (a memset with Buttons)
	GadgetClass *Buttons[4];							// +0xBC the buttons ('UI_PTRADE' 'CANCEL', 'CANCEL', 'CONFIRM', 'CREDITS')	// NAME 3 agree qwen+sonnet; was Unknown0BC
	AvatarPIPClass *PlayerPIP;							// +0xCC  // NAME 2 builder: the asserts' (line 145)
	AvatarPIPClass *OtherPIP;							// +0xD0  // NAME 2 builder: the asserts' (line 146)
	int State;											// +0xD4: UI_OPEN (2) or UI_CLOSED (0): slot +0x5C acts when it is UI_OPEN  // NAME 2 builder: the destructor's G_ASSERT 'State == UI_CLOSED' (line 82)
	float CloseTimer;									// +0xD8 (slot +0x60 counts it down in seconds; at 0 slot +0x5C)	// NAME 3 agree qwen+sonnet; was Unknown0D8
	bool PDAWasOpen;									// +0xDC	// NAME 3 agree qwen+sonnet; was Unknown0DC
	bool AwaitingConfirmation;									// +0xDD	// NAME 3 agree qwen+sonnet; was Unknown0DD
	bool TradeConfirmed;									// +0xDE	// NAME 3 agree qwen+sonnet; was Unknown0DE
	MoneyType OfferedCredits;								// +0xE0 the credits offered (0x5E39F0 adds it to the avatar's Money; the destructor's EH states count it)  // NAME 2 builder [OfferedCredits 2]: the credits this side offers; was Unknown0E0
};

// what 0x50C690 makes, registers and releases at once (0x90 bytes, over the base's +0x24 scene): frameint.cpp's FrameTimerInt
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
class MainViewClass : public UIClientViewClass	// NAME 2 d24: class-from-file (D24) for mainview.cpp
{
public:
	MainViewClass(ClientTaskClass *ctask);				// 0x50B360 (G_ASSERT 'ctask', l.176)  // NAME 2 [ctask]: the assert's
	virtual ~MainViewClass();							// +0x00 0x50B950 (deleting 0x50B900)
	virtual void Init();							// +0x04 0x50BA60 (the scenes, the dazzle layers, the radar, the orbitals, the lights, the stars)  // NAME 5 thunk confirmed
	virtual void Init_Interface();							// +0x08 0x50C690 (settings.ini, the interface)  // NAME 5 thunk confirmed
	virtual int Render(bool on);					// +0x0C 0x50CAE0 (the per-frame render: Render_Initializing / Gas_Giant / IsPlanet / Space_Mode)  // NAME 5 thunk confirmed [on 1]
	virtual void Shutdown();							// +0x10 0x50C2F0 (Shutdown: the counterpart of +0x04)  // NAME 5 thunk confirmed
	virtual void Process();							// +0x14 0x5129D0 (0x512400, then the base's 0x65B470)  // NAME 5 thunk confirmed
	virtual void On_Focus(bool arg);					// +0x18 0x514930 (hands it to the radar)  // NAME 5 thunk confirmed [arg 1] ; was Unknown_18
	virtual UIViewClass *As_Main_View() { return(this); }	// +0x24 0x50B800  // NAME 2 builder: ui_cpit.cpp's G_ASSERT
	virtual ClientObjectClass *Get_Target_Object();			// +0x5C 0x5136D0 (the scanner's +0x88; SpaceClientClass 0x744E70's FAIL_IF '!target' on its result)	// NAME 5 thunk probable; was Unknown_5C
	virtual ClientObjectClass *Get_Object_At(float x, float y, bool skip_avatar, int arg4);	// +0x60 0x512BB0 (the object under a screen point; arg4 unused) (asserts 'cam_dist_idx < InfoCount', 'cos_occluder_size > 0.0f')  // NAME 2 builder [Get_Object_At 2, x 1, y 1, skip_avatar 1, arg4 1]: the object under a screen point; was Unknown_60
	virtual SimpleSceneClass *Get_Scene();			// +0x64 0x514430 (Scene; SpaceClientClass 0x7456B0 calls its slot +0x24, SceneClass::Set_Fog_Enable)  // NAME 2 builder [Get_Scene 2]: returns Scene; was Unknown_64
	virtual SimpleSceneClass *Get_Backdrop_Scene() { return(BackdropScene); }	// +0x68 0x50B820  // NAME 2 builder [Get_Backdrop_Scene 2]: returns the scene Render_Backdrop renders; was Unknown_68
	private: virtual SimpleSceneClass *Get_Stars() { return(StarScene); } public:	// +0x6C 0x50B840  // NAME 5 thunk probable; was Unknown_6C
	virtual SimpleSceneClass *Unknown_70() { return(Unknown118); }	// +0x70 0x50B860  // NAME 1 neutral: returns the scene at +0x118, which has no shown use
	virtual SimpleSceneClass *Get_Orbital_Scene() { return(OrbitalScene); }	// +0x74 0x50B880  // NAME 2 builder [Get_Orbital_Scene 2]: the orbital callback's Get_Orbital_Scene calls it; was Unknown_74
	virtual SimpleSceneClass *Get_Bridge_Scene() { return(BridgeScene); }	// +0x78 0x50B8A0  // NAME 2 builder [Get_Bridge_Scene 2]: returns BridgeScene; was Unknown_78
	virtual CameraClass *Get_Main_Camera() { return(Camera); }	// +0x58 0x50B8C0 (mainview.obj emits it after +0x78)  // NAME 2 builder [Get_Main_Camera 2]: the slot is UIViewClass's: returns Camera; was Unknown_58
	virtual CameraClass *Unknown_7C() { return(Camera); }	// +0x7C 0x50B8E0 (OBJECT_EFFECT 9 hands its result to Add_Effect's camera)  // NAME 1 neutral: the +0x12C camera, as +0x58
	virtual void Add_Object(ClientObjectClass *object);		// +0x80 0x514270 SpaceClientClass::Add_Object  // NAME 2: its caller's
	virtual void Remove_Object(ClientObjectClass *object);	// +0x84 0x514390 SpaceClientClass::Remove_Object  // NAME 2: its caller's

	float Check_Visibility();								// 0x50CC10 (the visibility checks; returns PredictiveLODOptimizerClass's total cost)  // NAME 2 builder [Check_Visibility 2]: visibility checks of all scenes; returns the LOD cost; was Unknown_50CC10
	protected: void Get_Orbital_Clip_Planes(float *znear, float *zfar); public:	// 0x50CCF0 (FAIL_IF '!znear' l.447, '!zfar' l.448: the clip planes from the FOV and the orbitals)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_50CCF0
	protected: void Render_Orbitals(float znear, float zfar); public:		// 0x50CE00 (renders +0x11C)  // NAME 5 thunk probable [znear 2, zfar 2]: tryname HIT, protected; renders the orbital scene; was Unknown_50CE00
	void Render_Tint();								// 0x50CF70 (0x510D40 with +0x16C)  // NAME 2 builder [Render_Tint 2]: renders the sea tint in SkyColor; was Unknown_50CF70
	void Render_Backdrop();								// 0x50D060 (renders +0x110)	// NAME 3 agree qwen+sonnet; was Unknown_50D060
	protected: void Render_Stars(); public:								// 0x50D1E0 (renders +0x114 when +0x130 is set)	// NAME 5 thunk probable; was Unknown_50D1E0
	protected: void Render_Main_Scene(float znear, float zfar); public:		// 0x50D310 (renders the +0x10C scene)	// NAME 5 thunk probable [znear 2, zfar 2]; was Unknown_50D310
	protected: void Render_Dazzles(float znear, float zfar); public:		// 0x50D430 (renders the dazzle layer)  // NAME 5 thunk probable [znear 2, zfar 2]: Set_Clip_Planes's
	void Render_Overlays();								// 0x50D520 (the 2-D overlays, 'PB=%d SB=%d LB=%d LOD=%d')	// NAME 3 agree qwen+sonnet; was Unknown_50D520
	void Draw_Profile_Results();						// 0x510440 (0x50D520 with the options' +0x05: the profile text)  // NAME 2 builder; was Unknown_510440: order-fit (D319); draws WWProfile's results, refreshed every 1/4 s; about 66,000 names' keys computed (1 in 39 fits), the thunk slot does not confirm it
	void Profile_Child(int index);						// 0x5103F0 (the profile iterator into child index unless it is -1; no caller found)  // NAME 5 thunk probable [index 2] ; was Unknown_5103F0
	void Profile_Enter_Parent();								// 0x510420 (the profile iterator to its parent; no caller found)	// NAME 3 agree qwen+sonnet; was Unknown_510420
	WW3DErrorType Render_Initializing();				// 0x50DA00  // NAME 2: its profile label 'MainView::Render_Initializing'
	WW3DErrorType Render_Gas_Giant_Mode(float znear, float zfar);	// 0x50DB20  // NAME 2: its profile label
	WW3DErrorType Render_Space_Mode(float znear, float zfar);	// 0x50E090  // NAME 2: its profile label
	WW3DErrorType Render_Planet_Mode(float znear, float zfar);	// 0x50E6E0  // NAME 2: its profile label
	void Update(CameraClass *camera, bool under);		// 0x50F1B0 (the render modes: Render_Planet_Mode passes the camera under the sea level)  // NAME 2: its profile label 'MainView::Update'; NAME 1 [camera, under]: what the callers pass
	void Render_Sea_Tint(Vector3 &arg);					// 0x510D40 (0x50CF70 passes +0x16C; dynamic vertex and index buffers)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_510D40: neutral
	void Set_Camera(CameraClass *camera);				// 0x5123C0: Init's camera  // NAME 2: what Init hands it
	void Activate_Interfaces();								// 0x5141A0 (Init, Unknown137C clear)  // NAME 2 builder [Activate_Interfaces 2]: activates cockpit, buffs and group; was Unknown_5141A0
	void Deactivate_Interfaces();								// 0x5141E0  // NAME 2 builder [Deactivate_Interfaces 2]: deactivates them; was Unknown_5141E0
	void Close_Interfaces();								// 0x514220 (Init, Unknown137C set)  // NAME 2 builder [Close_Interfaces 2]: deactivates them and the player trade; was Unknown_514220
	void Update_Target();								// 0x512400 (slot +0x14: TargetGameID / TargetThreat...)  // NAME 2 builder [Update_Target 2]: follows the avatar's TargetGameID; was Unknown_512400
	void Update_Radar();								// 0x512A00 (SpaceClientClass::Do_Frame, when the main view is the current view)	// NAME 5 thunk probable; was Unknown_512A00
	MainViewUnknown13CClass *Get_Unknown13C() { return((MainViewUnknown13CClass *)Land); }	// (inline: SERVER_PARAMETERS 66)  // NAME 1: neutral (D10): the member it returns
	void Set_Backdrop(int base_asset);				// 0x513540 (SpaceClientClass 0x745000)  // NAME 2 builder [Set_Backdrop 2, base_asset 1]: sets the backdrop model; was Unknown_513540
	void Set_Skybox(RenderObjClass *skybox);		// 0x513600 (SpaceClientClass 0x7456B0 passes 0; influence.cpp its SkyBox, which 0x513600 hands the backdrop's +0x8C)  // NAME 2 builder [Set_Skybox 2, skybox 2]: what influence.cpp passes; was Unknown_513600
	void Set_Target(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level);	// 0x513630 (the radar's 0x7BD6E0, the scanner's 0x60E540)  // NAME 2 builder [Set_Target 2, target 1, assessment 1, sound 1, level 1]: sets the radar's and scanner's target; was Unknown_513630
	ScannerInterface *Scanner();								// 0x5136A0 (the cockpit's scanner, NULL without a cockpit)  // NAME 5 thunk probable; was Unknown_5136A0
	void Load_Sector_Sky(unsigned sector);				// 0x513700 (cpacket.cpp: SERVER_PARAMETERS 66)  // NAME 2 builder [Load_Sector_Sky 2, sector 1]: the sector's stars and orbital ini; was Unknown_513700
	void Load_Land(unsigned sector);				// 0x5137F0 (cpacket.cpp: SERVER_PARAMETERS 66, view mode 1)  // NAME 2 builder [Load_Land 2, sector 1]: creates the sector's land; was Unknown_5137F0
	void Load_Wind(unsigned sector);				// 0x513B90 (cpacket.cpp: SERVER_PARAMETERS 66, view mode 5)  // NAME 2 builder [Load_Wind 2, sector 1]: reads the sector's wind; was Unknown_513B90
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
	void Set_Debris_Max_Dist(float arg);						// 0x513F30  // NAME 2 builder [Set_Debris_Max_Dist 2, arg 1]: as its sibling setters; was Unknown_513F30
	void Dump(FileClass *file, int indent);	// 0x513F60 (SpaceClientClass 0x745EC0's dump, two deeper; empty)  // NAME 2 builder [Dump 2, file 1, indent 1]: the empty dump SpaceClientClass::Dump calls; was Unknown_513F60
	void Unknown_513F80(int arg);						// 0x513F80 (empty)  // NAME 1 neutral [arg 1]: empty, no caller
	void Unknown_513FA0();								// 0x513FA0 (empty)  // NAME 1 neutral: empty, no caller
	void Remove_Land();								// 0x513FC0 (cpacket.cpp: SERVER_HANDOFF 58: the land out of the scene)  // NAME 2 builder [Remove_Land 2]: takes the land out of the scene; was Unknown_513FC0
	void On_View_Mode_Changed(int oldmode, int newmode);		// 0x514010 (SpaceClientClass 0x745F30: the view mode before and after)  // NAME 3 agree qwen+sonnet [newmode 2 builder, oldmode 2 builder]; was Unknown_514010: its G_ASSERT's / newmode's counterpart
	void Screen_To_Normalized(int x, int y, float *fx, float *fy);	// 0x512B10 (a screen point clamped to the device and divided by its size; inlined in 0x512BB0)  // NAME 2 builder [Screen_To_Normalized 2, x 1, y 1, fx 1, fy 1]: clamped screen point over device size; was Unknown_512B10
	void Load_Graphics_Options(); void Reload_Graphics_Options();			// 0x514480 (the Graphics_* options into +0x50..+0x64, the flags +0x68 / +0x69; Doppler_Enabled); 0x5146A0 (calls 0x514480, sets flags, calls 0x5146D0)  // NAME 2 builder [Load_Graphics_Options 2, Reload_Graphics_Options 3]: reads the Graphics_* options; was Unknown_514480
	void Update_Settings();								// 0x5146D0 (Gamma and the budgets from the options or the defaults; WW3D::Set_Gamma, Set_Texture_Reduction)  // NAME 5 thunk probable
	int Get_Shortcut_Interface();								// 0x514400 (the cockpit's +0xDC)  // NAME 2 builder [Get_Shortcut_Interface 2]: the cockpit's ShortcutInterface; was Unknown_514400
	void Set_Land_Dirty();								// 0x514450 (sets the land's +0x136)  // NAME 2 builder; was Unknown_514450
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
	RadarSystem *Radar;							// +0x80 (cpacket.cpp: WARP_INDEX 156's FAIL_IF '!radar'; 0x50BA60 makes it, 0x7BC770)  // NAME 2 builder: the FAIL_IF's name
	GutterRadarClass *GutterRadar;					// +0x84 (0x50BA60 makes it: 0x24 bytes, 0x7B6BD0, with the base's +0x1C scene)	// NAME 3 agree qwen+sonnet; was Unknown84
	IntersectionClass Intersection;						// +0x88 (vtable 0xAEA8A0 and its statics in the constructor)  // NAME 2: what it is
	SimpleSceneClass *Scene;							// +0x10C (0x5137F0 adds the land to it through slot +0x0C, Add_Render_Object; 0x50BA60 makes it, 0xF4 bytes, 0x75ECF0)  // NAME 2: what it is
	SimpleSceneClass *BackdropScene;						// +0x110 (slot +0x68)  // NAME 2 builder [BackdropScene 2]: the scene of the backdrop; was Unknown110
	SimpleSceneClass *StarScene;						// +0x114 (slot +0x6C; the stars are added to it)	// NAME 3 agree qwen+sonnet; was Unknown114
	SimpleSceneClass *Unknown118;						// +0x118 (slot +0x70)  // NAME 1 neutral: fog off, nothing added to it
	SimpleSceneClass *OrbitalScene;						// +0x11C (slot +0x74)  // NAME 2 builder [OrbitalScene 2]: the scene Render_Orbitals renders; was Unknown11C
	SimpleSceneClass *BridgeScene;						// +0x120 (slot +0x78; the lights are added to it)	// NAME 3 agree qwen+sonnet; was Unknown120
	DazzleLayerClass *DazzleLayer;						// +0x124  // NAME 2: what it is
	MainViewDazzleHandlerClass *DazzleHandler;				// +0x128 (enbdazzle.cpp's 0x75DD00, 8 bytes: the dazzle visibility handler)	// NAME 3 agree qwen+sonnet; was Unknown128
	CameraClass *Camera;								// +0x12C (Set_Camera; slots +0x58 / +0x7C)  // NAME 2: what Set_Camera stores
	bool RenderStars;									// +0x130 (SpaceClientClass 0x7456B0 sets it; the constructor: true)	// NAME 3 agree qwen+sonnet; was Unknown130
	RefCountPtr<StarFieldClass> StarField;				// +0x134 (0x50BA60: a StarFieldClass)  // NAME 2: what it holds
	DebrisInt *Debris;					// +0x138	// NAME 3 agree qwen+sonnet; was Unknown138
	LandClass *Land;									// +0x13C 0x5137F0's FAIL_IF 'Land!=NULL' / 'NULL==Land' (SERVER_PARAMETERS 66 copies its +0x90 to the client's +0x1144 in view mode 1)  // NAME 2 builder: the FAIL_IF's name
	OrbitalManagerClass *Orbitals;							// +0x140 (0x50BA60 makes it, 0x1D4 bytes, 0x4F3250)  // NAME 2: its class's (OrbitalManager::Update)
	RefCountPtr<LightClass> OrbitalLights[4];				// +0x144 (0x50BA60: four lights)  // NAME 2 builder [OrbitalLights 2]: aimed and coloured from the orbitals; was Unknown144
	RefCountPtr<LightClass> BridgeLights[4];				// +0x154 (0x50BA60: four lights, added to +0x120)	// NAME 3 agree qwen+sonnet; was Unknown154
	RefCountPtr<LightClass> BackdropLight;					// +0x164 (0x50BA60: one light)  // NAME 2 builder [BackdropLight 2]: added to the backdrop scene; was Unknown164
	bool OrbitalsFrozen;									// +0x168  // NAME 2 builder [OrbitalsFrozen 2]: when set the orbitals are not updated; was Unknown168
	Vector3 SkyColor;									// +0x16C (0x50CF70 hands it to 0x510D40)  // NAME 2 builder [SkyColor 2]: the sky colour of the planet mode; was Unknown16C
	LandLightingStruct Lighting;						// +0x178..+0x1A4 (the constructor 0x50B360 stores its defaults; Update 0x50F1B0 fills it for LandClass::Update_Lightmap_*)  // NAME 2: what it holds
	Vector2 SeaFogRange;							// +0x1A8, +0x1AC  // NAME 2 builder: 0x5137F0 reads SEAFOGNEAR and SEAFOGFAR into X and Y for Set_Fog_Range

	Vector3 SeaColor;									// +0x1B0 SEACOLORR / G / B (1, 1, 1)  // NAME 2: its ini keys
	Vector3 Wind;										// +0x1BC 0x513B90: gas%04d.ini [GENERAL] WINDX / Y / Z (0) times 3600  // NAME 2: its ini keys
	unsigned Sector;								// +0x1C8 (0x513700 keeps its sector here; 0x50C2D0 returns it)	// NAME 3 agree qwen+sonnet; was Unknown1C8
	bool Unknown1CC;									// +0x1CC  // NAME 1 neutral: only cleared
	CockpitInterface *Cpit;									// +0x1D0 (cpacket.cpp: LOOT_HULK_PERMISSION 140, OPEN_INTERFACE 102)  // NAME 2 d24: its file's (ui_cpit.cpp)
	BuffInterface *Buffs;							// +0x1D4 (slots +0x58 / +0x5C with the cockpit's; 0x50C690 makes it)  // NAME 2 builder [Buffs 2]: the BuffInterface; was Unknown1D4
	GroupInterface *Group;								// +0x1D8 (cpacket.cpp: CLIENT_CHAT_EVENT 165's group messages)  // NAME 2 d24: its file's (ui_group.cpp)
	BackgroundInt *BackInterface;						// +0x1DC: the backdrop (0x513540 its model, 0x513600 the override)	// NAME 3 agree qwen+sonnet; was Unknown1DC
	MainViewUnknown1E0Class *Unknown1E0;				// +0x1E0 (Shutdown 0x50C2F0 releases it first)  // NAME 1 neutral: only released
	PlayerTradeInterface *PlayerTrade;				// +0x1E4 (0x514220 calls its +0x5C; 0x50C690 makes it)  // NAME 2 builder [PlayerTrade 2]: the PlayerTradeInterface; was Unknown1E4
	WWProfileIterator *ProfileIterator;					// +0x1E8 (0x50BA60: WWProfileManager::Get_Iterator)  // NAME 2: what it holds
};

// loadingview.cpp's view (constructor 0x691570, 0x6C bytes)
class GalaxyMapLineRObj;	// the 0xFC-byte render object of the loading view's +0x64 (constructor 0x7B3E30; galaxy_map_robj.h)
class LoadingViewClass : public UIClientViewClass	// NAME 2 d24: class-from-file (D24) for loadingview.cpp
{
public:
	LoadingViewClass(ClientTaskClass *ctask);			// 0x691570 (G_ASSERT 'ctask', l.52; table 0xAFCF7C)  // NAME 2 [ctask]: the assert's
	virtual ~LoadingViewClass();						// +0x00 0x691680 (deleting 0x691650)
	virtual void Init();							// +0x04 0x691770 (the base's, then both scenes' fog off)  // NAME 5 thunk confirmed
	virtual int Render(bool on);					// +0x0C 0x692420 (the loading screen, 'Loading_Text_map_load00')  // NAME 5 thunk confirmed [on 1]
	virtual void Shutdown();							// +0x10 0x6917A0 (UIViewClass's 0x65B4A0, then +0x58..+0x64 released)  // NAME 5 thunk confirmed
	virtual LoadingViewClass *As_Loading_View() { return(this); }	// +0x5C 0x691630  // NAME 2 builder [As_Loading_View 2]: returns this, as the sibling cast slots; was Unknown_5C
	void Show_Map(const std::string &source_sector, const std::string &source_system, const std::string &name, const std::string &system);	// 0x691830 (cpacket.cpp: SERVER_HANDOFF 58)  // NAME 2 builder [Show_Map 2, source_sector 1, source_system 1, name 1, system 1]: builds the loading map screen; was Unknown_691830
	void Stop_Loading();								// 0x692330 (cpacket.cpp: START 5)  // NAME 5 thunk probable
	void Start_Loading();								// 0x692160 (SpaceClientClass 0x74BA30, 0x7992F0: 0x691830 with four empty strings)  // NAME 5 thunk probable; was Unknown_692160

	int Unknown50;										// +0x50  // NAME 1 neutral: only cleared
	int Unknown54;										// +0x54  // NAME 1 neutral: only cleared
	RefCountPtr<RenderObjClass> Map;				// +0x58 (0x691830: the asset manager's 'map_load00'; START 0x692330 removes it and its fonts, FontManager::Remove_Fonts)  // NAME 2 builder [Map 2]: the map_load00 model; was Unknown58
	RefCountPtr<RenderObjClass> SelectMarker;				// +0x5C (0x691830: 'map_select')  // NAME 2 builder [SelectMarker 2]: the map_select model; was Unknown5C
	RefCountPtr<RenderObjClass> FromMarker;				// +0x60 (0x691830: 'map_from')  // NAME 2 builder [FromMarker 2]: the map_from model; was Unknown60
	RefCountPtr<GalaxyMapLineRObj> SectorLine;		// +0x64 (0x691830 news it, 0xFC bytes; START removes it when set)  // NAME 2 builder [SectorLine 2]: the SectorLoadLine; was Unknown64
	bool IsLoading;										// +0x68 ClientTaskClass::Render renders when it is set	// NAME 3 agree qwen+sonnet; was Unknown68
	bool IsBlank;										// +0x69	// NAME 3 agree qwen+sonnet; was Unknown69
};












#include "ui_mesh.h"		// ui_mesh.cpp's mesh (the scripted movie's objects): UIMeshClass, moved out (UM1, 2026-11-07)

#endif
