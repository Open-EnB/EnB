// Earth & Beyond client (reconstruction): app\Client\local_interface_sort.cpp. Notes at the end of the file.

#include "intrface.h"
#include "local_interface_sort.h"
#include "interface_static_sort_list.h"
#include "..\shared\g_assert.h"
#include "sclient.h"	// UIViewClass (slot +0x50: its scene)
#include "interface_scene.h"	// InterfaceSceneClass (+0x9C the static sort list)
#include "rendobj.h"

enum { SCENE_ID_INTERFACE = SceneClass::SCENE_ID_LAST + 1 };	// InterfaceSceneClass's Get_Scene_ID (0x10000)  // NAME 2: the FAIL_IFs'













































// 0x6E0E80
LocalInterfaceSort::LocalInterfaceSort(InterfaceMemberClass *ui) :
	SortList(NULL)
{
	FAIL_IF(!ui) return;
	ui = ui->Unknown78;
	FAIL_IF(!ui) return;
	SortList = ui->Find_Static_Sort_List();
	if (!SortList) return;
	switch (ui->SortMode) {
		default:




			G_ASSERT(false);
		case 0:
			Previous = Create_Peek(SortList->Set_Current_Interface(ui));
			break;
		case 1:
			Change_Current_Position(true);
			break;
		case 2:
			Change_Current_Position(false);
			break;
	}
}



// 0x6E1090
LocalInterfaceSort::LocalInterfaceSort(InterfaceStaticSortListClass *sort_list, bool front) :
	SortList(sort_list)
{
	FAIL_IF(!SortList) return;
	Change_Current_Position(front);
}


// 0x6E1200
LocalInterfaceSort::LocalInterfaceSort(InterfaceSceneClass *ui_scene, bool front) :
	SortList(NULL)
{
	FAIL_IF(!ui_scene) return;
	SortList = ui_scene->SSL;

	FAIL_IF(!SortList) return;
	Change_Current_Position(front);
}


// 0x6E1390
LocalInterfaceSort::LocalInterfaceSort(SceneClass *castable_ui_scene, bool front) :
	SortList(NULL)
{

	FAIL_IF(!castable_ui_scene) return;
	FAIL_IF(castable_ui_scene->Get_Scene_ID() != SCENE_ID_INTERFACE) return;
	InterfaceSceneClass *ui_scene = (InterfaceSceneClass *)castable_ui_scene;

	SortList = ui_scene->SSL;

	FAIL_IF(!SortList) return;
	Change_Current_Position(front);
}


// 0x6E1560
LocalInterfaceSort::LocalInterfaceSort(UIViewClass *uiview, bool front) :
	SortList(NULL)
{


	FAIL_IF(!uiview) return;
	InterfaceSceneClass *ui_scene = (InterfaceSceneClass *)uiview->Unknown_50();

	FAIL_IF(!ui_scene) return;
	SortList = ui_scene->SSL;

	FAIL_IF(!SortList) return;
	Change_Current_Position(front);
}


// 0x6E1730
LocalInterfaceSort::LocalInterfaceSort(RefCountPtr<RenderObjClass> &robj) :
	SortList(NULL)
{
	SceneClass *scene = robj->Peek_Scene();

	FAIL_IF(!scene) return;
	FAIL_IF(scene->Get_Scene_ID() != SCENE_ID_INTERFACE) return;
	InterfaceSceneClass *ui_scene = (InterfaceSceneClass *)scene;

	SortList = ui_scene->SSL;

	FAIL_IF(!SortList) return;
	Previous = Create_Peek(SortList->Set_Current_Interface(SortList->Find_Interface(robj.Peek())));
}

// 0x6E18B0
LocalInterfaceSort::~LocalInterfaceSort()
{
	if (SortList) {
		SortList->Set_Current_Interface(Previous.Peek());
		SortList = NULL;
	}
}

// 0x6E1940 (exact in verify; appfile match says PREFIX: the client's size 0x160 counts the int3 padding to 0x6E1AA0)
void LocalInterfaceSort::Change_Current_Position(bool front)
{
	if (front) {
		Previous = Create_Peek(SortList->Set_Current_Front());
	} else {
		Previous = Create_Peek(SortList->Set_Current_Back());
	}
}

/*
**	Reconstruction notes
**
**	The client's window 0x6E0E80-0x6E2280 (the asserts' lines 61-153): the constructors over an interface
**	(0x6E0E80: its top interface's (+0x78) sort mode +0x74 picks the current interface, the front or the back
**	list), 0x6E1090 ('!SortList' 91), 0x6E1200 ('!ui_scene' 100), 0x6E1390 ('!castable_ui_scene' 113),
**	0x6E1560 ('!uiview' 130) and over a render object 0x6E1730 ('!scene' 147), the destructor 0x6E18B0 and
**	0x6E1940-0x6E2280. Rebuilt here: the six constructors, 0x6E18B0 and Change_Current_Position (0x6E1940).
**	The windows' scope, 0x541980, is in intrface.cpp. SCENE_ID_INTERFACE is InterfaceSceneClass's scene id
**	(0x10000, SceneClass::SCENE_ID_LAST + 1), named from the FAIL_IFs' text.
**
**	0x6E0E80: with Change_Current_Position inlined in cases 1 and 2, case 2 calls the RefCountPtr assignment
**	and destructor at 0x6E0FA8 and 0x6E0FB5. Cases 0 and 1 inline both.
*/
