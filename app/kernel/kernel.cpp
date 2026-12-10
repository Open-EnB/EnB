// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\kernel\kernel.cpp (client 0x443020-0x444150)
**
**	The task kernel (docs/kernel-map.md 1-3). The asserts sit on the client's lines (74, 157, 196,
**	225, 474: D25).
*/
#include "..\shared\auth_product.h"


#define ENABLE_WWPROFILE
#include "kernel.h"
#include "..\shared\g_assert.h"
#include "wwprofile.h"
#include <windows.h>
#include <malloc.h>
#include "ww3d.h"			// WW3D::Unknown_Restore_Device (0x9179D0): the device check
#include <string>	// the client object ends with <string>'s guard 0x4441B0 (CRT entry 16)
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40
#include "..\input\input.h"	// Unknown_42EA80 / Unknown_42E8A0 (input.cpp): the input queue


KernelClass *KernelClass::Instance = NULL;

// ------------------------------------------------------------------------ KernelTaskClass

// 0x443020
bool KernelTaskClass::Has_Focus()
{
	if (Kernel != NULL) {
		return Kernel->Is_Focused_Task(this) ? true : false;
	}
	return false;
}

// 0x443050
KernelTaskClass::KernelTaskClass() :
	Last_Run(0)
{
}

// 0x4430A0
KernelTaskClass::~KernelTaskClass()
{
}

// 0x4430C0
void KernelTaskClass::Set_Kernel(KernelClass *kernel)
{
	Kernel = kernel;
}

// 0x4430E0
void KernelTaskClass::Describe(void *)
{
}











// ------------------------------------------------------------------------ KernelClass

// 0x443100: the one instance.
KernelClass::KernelClass()
{
	G_ASSERT(Instance == NULL);
	Instance = this;
	Current_Task = NULL;
	Pending_Delete = NULL;
	Quit = false;
	Render_Enabled = false;
	Device_Ok = false;
}

// 0x4431C0
KernelClass::~KernelClass()
{
	Instance = NULL;
}

#include "..\shared\enbassetmgr.h"	// ENBAssetManager: its +0x4074 is the base's WW3D_Load_On_Demand (WW3DAssetManager's constructor 0x91C2C0 clears it)





ENBAssetManager *AssetManager;	// NAME 2 builder [AssetManager]: 0xBDADC0 (.bss between display.cpp's 0xBDADB8 and main.cpp's 0xBDADC8), scriptedmovie.cpp's G_ASSERT 'AssetManager' (0x802D30)

#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)










// 0x443250
KernelClass *KernelClass::Get_Instance()
{
	return Instance;
}

// 0x443270
bool KernelClass::Cycle_Focus()
{
	Change_Focus();
	AssetManager->Set_WW3D_Load_On_Demand(true); return true;
}

// 0x4432A0: unless the focused task keeps the focus, every task shuts down (and is deleted when
// it asks to be); then a heap check.
bool KernelClass::Shutdown()
{
	if (Current_Task != NULL && !Current_Task->Yield_Focus()) {
		return false;
	}
	Current_Task = NULL;
	for (std::list<KernelTaskClass *>::iterator it = Tasks.begin(); it != Tasks.end(); ++it) {
		KernelTaskClass *task = *it;
		task->Shutdown();
		if (task->Should_Delete()) {
			delete task;
		}
	}
	Tasks.clear();
	WW3DAssetManager::Get_Instance()->Release_Unused_Assets();
	if (_heapchk() != _HEAPOK) {
		DebugBreak();
	}
	return true;
}









// 0x443380: the task joins the list; it gets the focus if nothing has it and it accepts it.
bool KernelClass::Add_Task(KernelTaskClass *task)
{
	for (std::list<KernelTaskClass *>::iterator it = Tasks.begin(); it != Tasks.end(); ++it) {
		if (*it == task) {
			G_ASSERT(false);
			return false;
		}
	}
	Tasks.push_back(task);
	task->Set_Kernel(this);
	if (Current_Task == NULL && task->Accept_Focus()) {
		Current_Task = task;
	}
	return true;
}

// 0x443450
bool KernelClass::Contains_Task(KernelTaskClass *task)
{
	for (std::list<KernelTaskClass *>::iterator it = Tasks.begin(); it != Tasks.end(); ++it) {
		if (*it == task) {
			return true;
		}
	}
	return false;
}












// 0x443490: unless it keeps the focus, the task leaves the list (its Shutdown and delete wait for
// the end of its Run when it is the one running).
bool KernelClass::Remove_Task(KernelTaskClass *task)
{
	if (task == NULL || !Contains_Task(task)) {
		G_ASSERT(false);
		return true;
	}
	if (Current_Task == task) {
		if (!task->Yield_Focus()) {
			return false;
		}
		Current_Task = NULL;
	}
	if (task == *Iterator) {
		Iterator = Tasks.erase(Iterator);
	} else {
		Tasks.remove(task);
	}
	task->Set_Kernel(NULL);
	if (task->Should_Delete()) {
		if (task == Running_Task) {












			G_ASSERT(!Pending_Delete);
			Pending_Delete = task;
		} else {
			task->Shutdown();
			delete task;
		}
	}
	if (task == Running_Task) {
		Running_Task = NULL;
	}
	if (Current_Task == NULL) {
		Change_Focus();
	}
	return true;
}

// 0x443640
KernelTaskClass *KernelClass::Get_Task(int index)
{
	int i = 0;
	for (std::list<KernelTaskClass *>::iterator it = Tasks.begin(); it != Tasks.end(); ++it) {
		if (i == index) {
			return *it;
		}
		i++;
	}
	return NULL;
}

// 0x443680
void KernelClass::Remove_Running(KernelTaskClass *)
{
	Iterator = Tasks.erase(Iterator);
}

// 0x4436C0: WinMain's loop.
int KernelClass::Run()
{
	while (Process_Messages_And_Input() && Run_One_Cycle() && Is_Running()) {
	}
	return 0;
}

// 0x443710: the window messages (WM_QUIT sets Quit), then one input event: the kernel's keys
// first; the event goes on unless a task has the focus and Handle_Key didn't take it.
bool KernelClass::Process_Messages_And_Input()
{
	Process_Messages();
	Process_Input();
	return true;
}

// 0x443820: sleeps until the first task is due, then runs every task that is: the focused one's
// Process_Input, Run and (when rendering and the device is fine) Render, the others' Run; a task removed
// while running is shut down and deleted after its Run.
bool KernelClass::Run_One_Cycle()
{
	WWPROFILE("KernelClass::Run_One_Cycle");
	WWProfileManager::Increment_Frame_Counter();
	if (Tasks.size() == 0) {
		return true;
	}
	Iterator = Tasks.begin();
	unsigned int now = Get_Milliseconds();
	int sleep = 0x7FFFFFFF;
	for (; Iterator != Tasks.end(); ++Iterator) {
		Running_Task = *Iterator;
		unsigned int last = Running_Task->Last_Run;
		int wait = Running_Task->Get_Interval() + (int)(last - now);  // NAME 2 builder
		if (sleep >= wait) {
			sleep = wait;
		}
	}
	if (sleep > 0) {
		WWPROFILE("Kernel::Sleep");
		Sleep(sleep);
		now = Get_Milliseconds();
	}
	for (Iterator = Tasks.begin(); Iterator != Tasks.end();) {
		Running_Task = *Iterator;
		unsigned int last = Running_Task->Last_Run;
		if ((int)(Running_Task->Get_Interval() + last) <= (int)now) {
			KernelTaskClass *task = Running_Task;
			task->Last_Run = now;
			if (Running_Task == Current_Task) {
				Running_Task->Process_Input();
				if (Running_Task != NULL) {
					{
						WWPROFILE("Current_Task->Run()");
						Running_Task->Run();
					}
					if (Running_Task != NULL && Render_Enabled) {
						Device_Ok = WW3D::Unknown_Restore_Device() == WW3D_ERROR_OK;
						if (Device_Ok) {
							WWPROFILE("Current_Task->Render()");
							Running_Task->Render();
						}
					}
				}
			} else {
				WWPROFILE("Background_Task->Run()");
				Running_Task->Run();
			}
			if (Pending_Delete != NULL) {
				WWPROFILE("Pending_Delete->Shutdown()");
				Pending_Delete->Shutdown();
				delete Pending_Delete;
				Pending_Delete = NULL;
			}
			now = Get_Milliseconds();
		}
		if (Running_Task != NULL) {
			++Iterator;
		}
	}
	Running_Task = NULL;
	return true;
}

// 0x443B90
bool KernelClass::Is_Running()
{
	if (Quit) {
		return false;
	}
	return Tasks.size() ? true : false;	// a '!= 0' compare zeroes eax before the setne; the client has none
}

// 0x443BC0
int KernelClass::Is_Focused_Task(KernelTaskClass *task)
{
	return task == Current_Task;
}

// 0x443BF0
KernelTaskClass *KernelClass::Get_Focus_Task() const
{
	return Current_Task;
}

// 0x443C10: unless the focused task keeps it, the focus goes to the next task after it that
// accepts it, round the list; none: no task has it.
void KernelClass::Change_Focus()
{
	if (Current_Task != NULL && !Current_Task->Yield_Focus()) {
		return;
	}
	std::list<KernelTaskClass *>::iterator it = Tasks.begin();
	while (it != Tasks.end() && *it != Current_Task) {
		++it;
	}
	for (++it; it != Tasks.end(); ++it) {
		KernelTaskClass *task = *it;
		if (task->Accept_Focus()) {
			Current_Task = task;
			return;
		}
	}
	for (it = Tasks.begin(); it != Tasks.end(); ++it) {
		KernelTaskClass *task = *it;
		if (task->Accept_Focus()) {
			Current_Task = task;
			return;
		}
		if (task == Current_Task) {
			Current_Task = NULL;
			return;
		}
	}
}












































































// 0x443CD0
bool KernelClass::Set_Focus(KernelTaskClass *task)
{
	G_ASSERT(Contains_Task(task));
	if (Current_Task != NULL && !Current_Task->Yield_Focus()) {
		return false;
	}
	Current_Task = NULL;
	if (task->Accept_Focus()) {
		Current_Task = task;
		return true;
	}
	Change_Focus();
	return Current_Task == task;
}

// 0x443D70: returns 0. Nothing in the client calls it; its thunk 0x417094 is the only reference
int KernelClass::Unknown_443D70()
{
	return 0;
}

// 0x443D90
bool KernelClass::Process_Input()
{
	KernelEventClass event;
	if (Unknown_42EA80(&event) && (Handle_Key(&event) || Current_Task == NULL)) {
		Unknown_42E8A0(&event);
	}
	return true;
}

// 0x443E20: Esc with no task focused shuts the kernel down; 0x6A moves the focus on.
bool KernelClass::Handle_Key(KernelEventClass *event)
{
	if ((event->Flags & 0x1000) == 0) {
		switch (event->Key) {
			case 0x1B:
				if (Current_Task == NULL) {
					Shutdown();
					return true;
				}
				break;
			case 0x6A: {
				KernelTaskClass *task = Current_Task;
				Change_Focus();
				return task != Current_Task;
			}
		}
	}
	return false;
}

// 0x443E90
void KernelClass::Process_Messages()
{
	MSG msg;
	while (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE)) {
		if (GetMessage(&msg, NULL, 0, 0)) {
			TranslateMessage(&msg);
			if (msg.message == WM_QUIT) {
				Quit = true;
			}
			DispatchMessage(&msg);
		}
	}
}

// ------------------------------------------------------------------------ KernelTaskClass's defaults

LoginTaskClass *KernelTaskClass::As_Login_Task() { return 0; }		// 0x443FA0
ClientTaskClass *KernelTaskClass::As_Client_Task() { return 0; }		// 0x443FC0
int KernelTaskClass::Unknown_10() { return 0; }		// 0x443FE0
int KernelTaskClass::Unknown_14() { return 0; }		// 0x444000
ScriptedMovieTaskClass *KernelTaskClass::As_Scripted_Movie_Task() { return 0; }		// 0x444020
int KernelTaskClass::Unknown_1C() { return 0; }		// 0x444040
int KernelTaskClass::Unknown_20() { return 0; }		// 0x444060
int KernelTaskClass::Unknown_24() { return 0; }		// 0x444080
bool KernelTaskClass::Accept_Focus() { return false; }	// 0x4440A0
bool KernelTaskClass::Yield_Focus() { return true; }		// 0x4440C0
void KernelTaskClass::Run() {}						// 0x4440E0
void KernelTaskClass::Process_Input() {}					// 0x444100
void KernelTaskClass::Render() {}						// 0x444120
bool KernelTaskClass::Shutdown() { return true; }		// 0x444140
