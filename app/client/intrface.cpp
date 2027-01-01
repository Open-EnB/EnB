// Earth & Beyond client (reconstruction): app\client\intrface.cpp. Notes at the end of the file.

#include "intrface.h"
#include "sclient.h"
#include "gadget.h"
#include "control_keys_manager.h"
#include "..\shared\unknown_signalbase.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "interface_static_sort_list.h"	// the view's scene's +0x9C (the asserts' 'ssl')








#include "interface_scene.h"	// the views' scene (slot +0x50), its +0x9C the static sort list







#include "local_interface_sort.h"	// local_interface_sort.cpp's sort scope (8 bytes; 0x6E0E80 / 0x6E18B0), and the windows' 0x541980









// The SignalMap (0x4F9740 / 0x4F98D0), as far as the interfaces connect to it
// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)
SignalMap &InterfaceMemberClass::Get_Signal_Map()	// 0x540A20: the interfaces' own signal map, the function-local static 0xBE5AF0 (ui_chat_panel.cpp, ui_chat_window.cpp, ui_option_font.cpp)
{
	static SignalMap signal_map;  // NAME 2 builder; was _map: order-fit (bssorder: the client puts its guard before it, 2 variables; a weak tiebreak)
	return(signal_map);
}























InterfaceMemberClass::InterfaceMemberClass(UIViewClass *view, SceneClass *scene) :
	Client(NULL),
	Scene(scene),
	View(view),
	Unknown70(NULL),
	SortMode(0),
	Unknown78(this),
	Active(false),
	PartialDeactivatedGadget(NULL)
{
	if (Scene) {
		Scene->Add_Ref();
	}
	Unknown70 = new InterfaceKeyHandlerClass(this);
	if (View) {
		InterfaceSceneClass *scene = (InterfaceSceneClass *)View->Unknown_50();	// NAME 3 agree qwen+sonnet
		InterfaceStaticSortListClass *ssl = scene ? scene->SSL : NULL;
		G_ASSERT(ssl);
		if (ssl) {
			ssl->Add_Interface(this);
		}
	}
	if (view && view->Unknown_20()) {
		Client = (ClientClass *)view->Unknown_20()->Get_Client();
	} else {
		Client = NULL;
	}
	GadgetClass::Get_Gadget_Signals().Add((void *)this, this, &InterfaceMemberClass::On_Gadget_Group_To_Front);
}





InterfaceMemberClass::InterfaceMemberClass(ClientClass *client) :
	Client(client),
	Scene(0),
	View(NULL),
	Unknown70(NULL),
	SortMode(0),
	Unknown78(this),
	Active(false),
	PartialDeactivatedGadget(NULL)
{
	Unknown70 = new InterfaceKeyHandlerClass(this);
	GadgetClass::Get_Gadget_Signals().Add((void *)this, this, &InterfaceMemberClass::On_Gadget_Group_To_Front);
}

























InterfaceMemberClass::~InterfaceMemberClass()
{
	G_ASSERT(!View);
	if (Active) {
		Deactivate();
	}
	Unknown70->Release_Ref();
	if (Scene) {
		Scene->Release_Ref();
		Scene = 0;
	}
	void *sender = this;	// NAME 2 builder: the signal map's sender; a local: the client's unwind funclet 0xAAE0D8 has one frame slot more than with a cast
	GadgetClass::Get_Gadget_Signals().Remove(sender, this, &InterfaceMemberClass::On_Gadget_Group_To_Front, GadgetGroupToFrontEvent(NULL));
}






















void InterfaceMemberClass::Activate()
{
	G_ASSERT(!PartialDeactivatedGadget);
	if (!Active && View && Scene) {
		InterfaceSortScopeClass sort(this);
		InterfaceSceneClass *scene = View ? (InterfaceSceneClass *)View->Unknown_50() : NULL;	// NAME 3 agree qwen+sonnet
		InterfaceStaticSortListClass *issl = scene ? scene->SSL : NULL;









		FAIL_IF(!issl) {
			return;
		}
		issl->Interface_To_Front(this);
		Unknown58.Activate();
		Unknown64.Activate(View->Get_Unknown04(), Unknown70, Unknown78);
		ControlKeysManager *manager = ControlKeysRegistry::Get(Client ? Client->As_Space_Client() : 0);	// NAME 2 builder
		Install_Control_Keys(manager);
		if (manager) {
			ControlKeysManager::Get_Control_Keys_Signal_Map().Add(manager, this, &InterfaceMemberClass::On_Keys_Saved);
		}
		KeyList.Activate(View->Get_Unknown04(), Unknown70, this);
		Active = true;
	}
}


















void InterfaceMemberClass::Deactivate()
{
	G_ASSERT(!PartialDeactivatedGadget);
	if (Active) {
		ControlKeysManager *manager = ControlKeysRegistry::Get(Client ? Client->As_Space_Client() : 0);	// NAME 2 builder
		KeyList.Deactivate(View->Get_Unknown04(), this);
		if (manager) {
			ControlKeysManager::Get_Control_Keys_Signal_Map().Remove(manager, this, &InterfaceMemberClass::On_Keys_Saved, KeysSavedEvent());
		}
		Remove_Control_Keys(manager);
		Unknown64.Unknown_6872A0(View->Get_Unknown04(), Unknown78);
		Unknown58.Deactivate();
		Active = false;
	}
}



























// (arg is a bool: the client tests it as a byte; intrface.h and its eight overriders say so, P-UI-3)
void InterfaceMemberClass::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	if (view == View) {
		if (View && arg) {
			Activate();
		}
		return;
	}
	if (Active) {
		Deactivate();
	}
	RefCountPtr<InterfaceMemberClass> keep = Create_Peek(this);  // NAME 2 builder
	if (View) {
		InterfaceSceneClass *scene = (InterfaceSceneClass *)View->Unknown_50();	// NAME 3 agree qwen+sonnet
		InterfaceStaticSortListClass *ssl = scene ? scene->SSL : NULL;
		G_ASSERT(ssl);
		if (ssl) ssl->Remove_Interface(this);
		View->Unknown_6B4990(this);
	}
	View = view;
	if (View) {
		InterfaceSceneClass *scene = (InterfaceSceneClass *)View->Unknown_50();	// NAME 3 agree qwen+sonnet
		InterfaceStaticSortListClass *ssl = scene ? scene->SSL : NULL;

		G_ASSERT(ssl);
		if (ssl) {
			ssl->Add_Interface(this);
		}
		if (!Client && View->Unknown_20()) {
			Client = (ClientClass *)View->Unknown_20()->Get_Client();
		}
		REF_PTR_SET(Scene, ((SceneClass *)View->Unknown_50()));
		Unknown64.Unknown_687360(View);
		Unknown58.Unknown_686F10(View->Unknown_50());
		View->Unknown_6B4940(this);
		if (arg) {
			Activate();
		}
	} else {
		REF_PTR_RELEASE(Scene);
	}
}









void InterfaceMemberClass::Partial_Deactivate()
{
	FAIL_IF(PartialDeactivatedGadget) return;
	FAIL_IF(!Active) return;
	PartialDeactivatedGadget = new Gadget2DClass(0, 0, 0, 0, 0);
	PartialDeactivatedGadget->Add_To_Manager(View->Unknown2C, Unknown78);
	Unknown64.Unknown_6872A0(View->Get_Unknown04(), Unknown78);
	Unknown58.Deactivate();
}


// 0x541690
void InterfaceMemberClass::Unknown_84()
{
	FAIL_IF(!PartialDeactivatedGadget) return;
	FAIL_IF(!Active) return;
	InterfaceSortScopeClass sort(this);
	Unknown58.Activate();
	Unknown64.Activate(View->Get_Unknown04(), Unknown70, Unknown78);
	UIViewClass *view = View;
	PartialDeactivatedGadget->Remove(view->Unknown2C);
	GadgetClass *gadget = PartialDeactivatedGadget;
	GadgetClass::Destroy(gadget);
	PartialDeactivatedGadget = NULL;
}

void InterfaceMemberClass::Set_Parent(InterfaceMemberClass *parent)
{
	if (parent) {
		Unknown78 = parent->Unknown78;
		return;
	}
	Unknown78 = this;
}

InterfaceStaticSortListClass *InterfaceMemberClass::Find_Static_Sort_List()
{
	if (!View) {
		return(NULL);
	}
	InterfaceSceneClass *scene = (InterfaceSceneClass *)View->Unknown_50();	// NAME 3 agree qwen+sonnet
	if (!scene) {
		return(NULL);
	}
	return(scene->SSL);
}



































void InterfaceMemberClass::On_Keys_Saved(KeysSavedEvent *event, ControlKeysManager *key_manager)
{
	FAIL_IF(!key_manager) return;
	KeyList.Deactivate(View->Get_Unknown04(), this);
	Remove_Control_Keys(key_manager);
	Install_Control_Keys(key_manager);
	KeyList.Activate(View->Get_Unknown04(), Unknown70, this);
}












void InterfaceMemberClass::On_Gadget_Group_To_Front(GadgetGroupToFrontEvent *event, void *sender)
{
	if (sender != this) {
		return;
	}
	InterfaceSceneClass *scene = View ? (InterfaceSceneClass *)View->Unknown_50() : NULL;	// NAME 3 agree qwen+sonnet
	InterfaceStaticSortListClass *ssl = scene ? scene->SSL : NULL;
	FAIL_IF(!ssl) return;
	ssl->Interface_To_Front(this);
}














void InterfaceMemberClass::Bring_To_Front()
{
	InterfaceSceneClass *scene = View ? (InterfaceSceneClass *)View->Unknown_50() : NULL;	// NAME 3 agree qwen+sonnet
	InterfaceStaticSortListClass *ssl = scene ? scene->SSL : NULL;
	FAIL_IF(!ssl) return;
	ssl->Interface_To_Front(this);
}


// 0x541980
InterfaceSortScopeClass::InterfaceSortScopeClass(InterfaceMemberClass *ui) :  // NAME 2 builder
	LocalInterfaceSort(ui)
{
}

// 0x5419B0
InterfaceSortScopeClass::InterfaceSortScopeClass(const RefCountPtr<InterfaceMemberClass> &ui) :  // NAME 2 builder
	LocalInterfaceSort(ui.Peek())
{
}

/*
**	Reconstruction notes
**
**	The client's window (app-functions.json): the constructors 0x540A90 (the view and its scene; the asserts'
**	line 84) and 0x540D30 (a client, no view), the destructor 0x540E90 (line 141), the slots +0x58 activate
**	(0x541010, lines 177 / 191), +0x5C deactivate (0x541210, 226), +0x60 (0x540C70, empty), +0x7C onto a view
**	(0x5412F0, 282 / 291), +0x80 / +0x84 the partial deactivation (0x541550 / 0x541690, 320-333), then 0x5417D0,
**	0x541800, the callbacks 0x541830 (KeysSavedEvent, 401) and 0x5418C0 (GadgetGroupToFrontEvent, 426), 0x541930
**	(447). Compiled with them: the key handler's slot 0x540C90 and its destructors 0x540CB0 / 0x540CE0, the
**	deleting destructor 0x540D00, the two MemberCallback instances 0x541AD0-0x541D90, Create_Peek 0x5419E0, the
**	RefCountPtr destructor 0x541A10, the template disconnect 0x541A50 and the adjustor thunks 0x541DC0 / 0x541DD0.
**	0x541980 / 0x5419B0 (local_interface_sort.h's InterfaceSortScopeClass: LocalInterfaceSort's constructor over an
**	interface or a RefCountPtr, the windows' sort scope) end the file. 0x5411F0 (a jmp to 0x6E18B0) is the scope's
**	implicit destructor, emitted out of line after 0x541010 for the unwind funclets of 0x541010 / 0x541690 (their
**	`sort` locals are InterfaceSortScopeClass: the constructor 0x541980 inlines there, the funclets call 0x5411F0);
**	every other file's funclets call this copy too.
**
**	The class: the callbacks' RTTI names it InterfaceMemberClass (SignalBaseClass::MemberCallback<void,
**	InterfaceMemberClass, ..., GadgetGroupToFrontEvent> and <ControlKeysManager, InterfaceMemberClass, ...,
**	KeysSavedEvent>, both over `this`): kept as InterfaceMemberClass here (intrface.h's, used by every window) until the
**	rename is decided.
*/
