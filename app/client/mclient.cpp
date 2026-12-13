// Earth & Beyond client (reconstruction): app\client\mclient.cpp, the movie client (ScriptedMovieClientClass, 0x7EC3E0-0x7ED140):
// the ClientClass tsk_smovie.cpp's task plays a movie script with. The assert sits on the client's line. Notes at the
// end of the file.
#include <windows.h>
#include "eff_o.h"							// before client.h, which declares EffectObjectClass only as far as the lists need it
#include "scriptedmovie.h"
#include "mclient.h"
#include "argv.h"
#include "nstrdup.h"
#include "thread.h"
#include "textureloader.h"
#include "dx8wrapper.h"
#include "sortingrenderer.h"
#include "camera.h"
#include "ww3d.h"
#include "WWAudio.h"
#include "sound_manager.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\input\input.h"

#include "shared/auxdata/unknown_root_time.h"	// Get_Milliseconds alone: the client's mclient.obj has no _PermStringInit initialiser (auxdata.h's permstr.h); PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown

// The scripted movie view's link back to the movie client (vtable 0xB078D4, 8 bytes; Load_Movie makes it), as SpaceClientClass's
// SClientMovieCallbackClass (sclient.h) is for SpaceClientClass
class MovieClientCallbackClass : public ScriptedMovieInterfaceClass	// NAME 3 agree qwen+sonnet: after SClientMovieCallbackClass
{
public:
	MovieClientCallbackClass(ScriptedMovieClientClass *client) { Client = client; }  // NAME 2 builder [client 2]
	virtual ClientClass *Unknown_00() { return(Client); }			// +0x00 0x7ECD60
	virtual void Unknown_04(CameraClass *camera) { Client->Set_Camera(camera); }	// +0x04 0x7ECD80

	ScriptedMovieClientClass *Client;									// +0x04  // NAME 2: what it holds
};
































// 0x7EC3E0
ScriptedMovieClientClass::ScriptedMovieClientClass(ScriptedMovieTaskClass *task, KernelClass *kernel) :
	View(NULL),
	Task(task),
	Unknown1158(0),
	ListenerCamera(NULL),
	Synced(false),
	Paused(false),
	PauseStart(0),
	PausedTime(0),
	CreateMovie(false),
	MovieFrame(0),
	MovieName(NULL)
{
	Kernel = kernel;
	G_ASSERT(RSLRegistry);
	RSLRegistry->Unknown_763E70("rs.ini");
	ArgvClass args;
	if (args.Find("-CREATEMOVIE")) {
		const char *name = args.Find_Value("-CREATEMOVIE");
		if (name) {
			MovieName = nstrdup(name);
		} else {
			MovieName = nstrdup("Frames");
		}
		CreateMovie = true;
	}
}

// 0x7EC570
ScriptedMovieClientClass::~ScriptedMovieClientClass()  // NAME 2 builder
{
	if (View) {
		View->Shutdown();
		delete View;
		View = NULL;
	}

	// the effects left: out of the list, then eff_o.cpp's 0x6E6A90 for each
	HashNodeClass<EffectClass *> *node = EffectList.First_Valid();
	while (node) {
		HashNodeClass<EffectClass *> *next = node->Next_Valid();
		EffectList.Remove(node);
		Unknown_6E6A90(node->Get_Record());		// (the client reads the record after Remove, which may have deleted the node)

		node = next;
	}

	RSLRegistry->Shutdown();
	if (MovieName) {
		delete MovieName;
		MovieName = NULL;
	}
}

// 0x7EC780
void ScriptedMovieClientClass::Init()  // NAME 2 builder
{
}

// 0x7EC7A0
void ScriptedMovieClientClass::Shutdown()  // NAME 2 builder
{
}

// The effect loop tests Next() and breaks before reading it: next then wins ebx over the constant 1 (attempts.py show 0x7EC7C0)
// 0x7EC7C0
void ScriptedMovieClientClass::Unknown_08()  // NAME 1 neutral
{
	// every object's per-frame update (co.cpp's slot +0x20 0x6F3C60)
	HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();
	while (node && node->Next()) {
		node->Get_Record()->Unknown_20();
		node = node->Next();
	}

	// the effects that are done: out of the list, then eff_o.cpp's 0x6E6A90
	HashNodeClass<EffectClass *> *enode = EffectList.First_Valid();
	while (enode) {
		if (!enode->Next()) break; HashNodeClass<EffectClass *> *next = enode->Next(); EffectClass *effect = enode->Get_Record();

		if (!effect->Unknown_6E6AD0()) {
			EffectList.Remove(enode);
			Unknown_6E6A90(effect);
		}
		enode = next;
	}
}

// 0x7EC970
void ScriptedMovieClientClass::Process_Packets()  // NAME 2 builder
{
}

// 0x7EC990
void ScriptedMovieClientClass::Process_Messages()
{
	MSG msg;
	while (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE)) {
		if (GetMessage(&msg, NULL, 0, 0)) {
			TranslateMessage(&msg);
			if (msg.message == WM_PAINT) {
				RedrawWindow(Main_Window, NULL, NULL, RDW_INVALIDATE | RDW_ERASE);
			}
			DispatchMessage(&msg);
		}
	}
}

// 0x7ECA50
void ScriptedMovieClientClass::Handle_Input(KernelEventClass event)  // NAME 3 agree qwen+sonnet [event 2]
{
	if (View) {
		View->Unknown_802960(event);
	}
}

// 0x7ECAA0
int ScriptedMovieClientClass::Do_Frame(bool focused)  // NAME 2 builder
{
	if (View == NULL) {
		return(0);
	}
	if (!focused) {
		return(0);
	}
	SoundManagerClass::Get_Instance()->Unknown_75B320();
	if (!View->Unknown172) {
		View->Process();
		return(0);
	}
	unsigned int time = Get_Milliseconds();
	if (!Synced) {
		CurrentTime = time;
		WW3D::Sync(time);
		Synced = true;
	}

	if (View->Unknown168 && !Paused) {
		PauseStart = time;
		Paused = true;
	} else if (!View->Unknown168 && Paused) {
		Paused = false;
		PausedTime += time - PauseStart;
	}
	if (Paused) {
		WW3D::Sync(CurrentTime);
	} else if (CreateMovie) {
		if (++MovieFrame == 3) {
			CurrentTime += 34;
			MovieFrame = 0;
		} else {
			CurrentTime += 33;
		}
		WW3D::Sync(CurrentTime);
		WW3D::Make_Screen_Shot(MovieName, 1.3f, 0);
	} else {
		CurrentTime = View->Unknown164 - PausedTime + time;
		WW3D::Sync(CurrentTime);
	}
	View->Process();
	Unknown_08();
	return(0);
}

// 0x7ECC80
void ScriptedMovieClientClass::Load_Movie(const char *filename)  // NAME 3 agree qwen+sonnet [filename 2]
{
	View = new ScriptedMovieViewClass((ClientTaskClass *)Task, filename, (SClientMovieCallbackClass *)new MovieClientCallbackClass(this));
	View->On_Focus(true);
	Unknown1158 = 0;
	WWAudioClass::Get_Instance()->Set_Sound_Effects_Volume(1.0f);
}

// 0x7ECDC0
void ScriptedMovieClientClass::Render()
{
	ThreadClass::Switch_Thread();
	if (View->Unknown172) {
		bool draw_triangles = true;		// NAME 2 builder; was on: what View->Render is told (false while Unknown1158 counts frames)
		bool triangles = DX8Wrapper::_Is_Triangle_Draw_Enabled();
		bool sorted_triangles = SortingRendererClass::_Is_Triangle_Draw_Enabled();
		if (Unknown1158) {
			DX8Wrapper::_Enable_Triangle_Draw(false);
			SortingRendererClass::_Enable_Triangle_Draw(false);
			draw_triangles = false;
		}
		View->Render(draw_triangles);
		if (Unknown1158) {
			Unknown1158--;
			DX8Wrapper::_Enable_Triangle_Draw(triangles);
			SortingRendererClass::_Enable_Triangle_Draw(sorted_triangles);
			TextureLoader::Flush_Pending_Load_Tasks();
		}
		RenderObjClass *camera = (ListenerCamera != NULL) ? ListenerCamera : View->Unknown_54();		// NAME 2 builder
		if (camera != NULL) {
			Matrix3D tm = camera->Get_Transform();
			if (camera->Class_ID() == RenderObjClass::CLASSID_CAMERA) {
				tm.Rotate_X(-1.5707964f);
				tm.Rotate_Z(1.5707964f);
			}
			SoundLibrary::Set_Listener_Transform(tm);
			WWAudioClass::Get_Instance()->On_Frame_Update(0);
		}
	}
}

// 0x7ED090
bool ScriptedMovieClientClass::Is_Done()
{
	if (View == NULL) {
		return(false);
	}
	return(View->Unknown_802930() ? true : false);
}

// 0x7ED0C0
void ScriptedMovieClientClass::Set_Camera(CameraClass *camera)  // NAME 3 agree qwen+sonnet [camera 2]
{
	if (ListenerCamera) {
		ListenerCamera->Release_Ref();
	}
	ListenerCamera = camera;
	if (ListenerCamera) {
		ListenerCamera->Add_Ref();
	}
}

// 0x7ED100
void ScriptedMovieClientClass::End_Movie()
{
	if (View) {
		View->End_Movie();
	}
}

/*
**	Notes (M1, run 2026-11-11b)
**
**	The object runs 0x7EC3E0-0x7ED140 (meshsnd.cpp's starts at 0x7ED150). MovieClientCallbackClass's two slots are its
**	inline members' copies (0x7ECD60 / 0x7ECD80, after Load_Movie, which makes the vtable); 0x7EC550 is the inline
**	+0x1C's copy after the constructor. Render saves and clears DX8Wrapper's and SortingRendererClass's
**	_EnableTriangleDraw (0xBB9C40 / 0xBBB5D0) for the frames Unknown1158 counts, as SpaceClientClass::Render does.
*/
