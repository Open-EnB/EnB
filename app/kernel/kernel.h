// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\kernel\kernel.h (name assumed from kernel.cpp)
**
**	The task kernel (docs/kernel-map.md 2, 3): KernelClass (one instance, 0xBDADBC) runs a list
**	of tasks; the focused one (Current_Task) gets Process_Input, Run and Render, the others Run, each
**	every Get_Interval() ms (kernel.cpp). The members are in the client's layout, the virtuals in
**	its slot order (the task base's vtable 0xAE7614, 18 slots; the kernel's 0xAE766C, 6).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef KERNEL_H  // NAME 2 d24 [kernel.h]: header name assumed from the client's kernel.cpp
#define KERNEL_H


class KernelClass;

// An input event as the kernel sees it (16 bytes: the input queue 0x42EA80 fills it).
struct KernelEventClass		// NAME 1: describes what it holds; the input code's name not found
{
	KernelEventClass(unsigned short key, unsigned short flags = 0) : Key(key), Flags(flags), Unknown04(0.0f), Unknown08(0.0f), Unknown0C(0) {}	// inpdsp.cpp's ini reader 0x42A1A0 and writer 0x42A410  // NAME 2 builder [key 2, flags 2]: the members they set
	KernelEventClass() : Key(0), Flags(0), Unknown04(0.0f), Unknown08(0.0f), Unknown0C(0) {}
	unsigned short Key;		// NAME 2: +0x00 Handle_Key: 0x1B Esc, 0x6A
	union {
		unsigned short Flags;	// NAME 1: +0x02 0x1000: Handle_Key ignores the event
		struct {			// the same bits as read through bit-fields (textgadg.cpp 0x6AA200, stredit.cpp 0x84AAD0: shr / test 1)
			unsigned short Unknown02_00 : 8;	// bits 0-7
			unsigned short Shift : 1;			// bit 8 (0x100: stredit.cpp types with it, not with bits 9 / 10)  // NAME 3 agree qwen+sonnet: what Process_Key does with it
			unsigned short Ctrl : 1;			// bit 9 (0x200: stredit.cpp moves the cursor by words with it)  // NAME 2: what Process_Key does with it
			unsigned short Alt : 1;				// bit 10 (0x400)  // NAME 3 agree qwen+sonnet: the third of stredit.cpp's 0x700 bits
			unsigned short Unknown02_0B : 1;	// bit 11
			unsigned short Up : 1;				// bit 12 (0x1000: the key released; the handlers ignore it)  // NAME 2: what the handlers do with it
			unsigned short Unknown02_0D : 3;	// bits 13-15
		};
	};
	bool Is_Up() const { return(Up); }		// (inline: textgadg.cpp 0x6AA200, stredit.cpp 0x84AAD0)  // NAME 2: what it returns
	bool Is_Shift() const { return(Shift); }	// (inline: stredit.cpp 0x84AAD0)  // NAME 3 agree qwen+sonnet: what it returns
	bool Is_Ctrl() const { return(Ctrl); }		// (inline: stredit.cpp 0x84AAD0)  // NAME 3 agree qwen+sonnet: what it returns
	float Unknown04;		// +0x04 (floats: the constructor stores 0.0f as immediates)
	float Unknown08;		// +0x08
	int Unknown0C;			// +0x0C
};

#include <list>	// below KernelEventClass: input.cpp's .pch has its constructor 0x42ED50 ahead of any STL body (emitorder.py)

// The task base class (constructor 0x443050, destructor 0x4430A0). No string names it; the tasks
// call themselves ClientTask, LoginTask, MenuTask and LoginTaskClass.
class LoginTaskClass; class ClientTaskClass; class ScriptedMovieTaskClass;	// the app's tasks (what slots +0x08 / +0x0C / +0x18 return)
class KernelTaskClass  // NAME 5 thunk confirmed
{
public:
	KernelTaskClass();										// 0x443050
	virtual void Describe(void *table);					// +0x00 0x4430E0 (the message server writes 'TaskType')  // NAME 3 agree qwen+sonnet: what the message server's does
	virtual ~KernelTaskClass();								// +0x04 0x443070 / 0x4430A0
	virtual LoginTaskClass *As_Login_Task() { return 0; }				// +0x08 .. +0x24: all 0 (0x443FA0 ...); +0x08 LoginTaskClass's 0x767560 returns itself  // NAME 5 thunk confirmed; was Unknown_08: 0 here; LoginTaskClass returns itself
	virtual ClientTaskClass *As_Client_Task() { return 0; }				// +0x0C ClientTaskClass's 0x766150 returns itself  // NAME 5 thunk confirmed; was Unknown_0C: 0 here; ClientTaskClass returns itself
	virtual int Unknown_10() { return 0; }	// NAME 1 neutral: returns 0 here as the As_ casts around it do; no override rebuilt says which task it answers for
	virtual int Unknown_14() { return 0; }	// NAME 1 neutral: returns 0 here as the As_ casts around it do; no override rebuilt says which task it answers for
	virtual ScriptedMovieTaskClass *As_Scripted_Movie_Task() { return 0; }		// +0x18 ScriptedMovieTaskClass's 0x76C760 returns itself  // NAME 5 thunk confirmed; was Unknown_18: 0 here; ScriptedMovieTaskClass returns itself
	virtual int Unknown_1C() { return 0; }	// NAME 1 neutral: returns 0 here as the As_ casts around it do; no override rebuilt says which task it answers for
	virtual int Unknown_20() { return 0; }	// NAME 1 neutral: returns 0 here as the As_ casts around it do; no override rebuilt says which task it answers for
	virtual int Unknown_24() { return 0; }	// NAME 1 neutral: returns 0 here as the As_ casts around it do; no override rebuilt says which task it answers for
	virtual bool Accept_Focus() { return false; }						// +0x28 0x4440A0  // NAME 3 agree qwen+sonnet: 'LoginTask: accepting focus.'
	virtual bool Yield_Focus() { return true; }							// +0x2C 0x4440C0  // NAME 2: 'LoginTask: yielding focus.'
	virtual void Run() {}									// +0x30 0x4440E0 ('Current_Task->Run()', 'ClientTask::Run')  // NAME 5 string: 'Current_Task->Run()'
	virtual int Get_Interval() = 0;						// +0x34: ms between runs  // NAME 5 thunk confirmed; was Get_Run_Interval: Run_One_Cycle's use
	virtual void Process_Input() {}								// +0x38 0x444100: the focused task, before Run  // NAME 5 thunk confirmed; was Pre_Run
	virtual void Render() {}								// +0x3C 0x444120 ('Current_Task->Render()')  // NAME 5 string: 'Current_Task->Render()'
	virtual bool Shutdown() { return true; }							// +0x40 0x444140 ('Pending_Delete->Shutdown()')  // NAME 5 string: 'Pending_Delete->Shutdown()'
	virtual bool Should_Delete() = 0;				// +0x44: the kernel deletes the task	// NAME 5 thunk confirmed; was Delete_On_Remove: override of the slot the rows name (0x40132F, 0x406BCC, 0x4099E4); Remove_Task's use

	bool Has_Focus();									// 0x443020	// NAME 5 thunk probable; was Is_Focused
	void Set_Kernel(KernelClass *kernel);				// 0x4430C0  // NAME 3 agree qwen+sonnet: what it does
	KernelClass *Get_Kernel() { return(Kernel); }		// (inline: LoginTaskClass::Start_Game 0x769E70 re-reads the kernel through it for Remove_Task)  // NAME 3 agree qwen+sonnet: what it returns

	KernelClass *Kernel;								// +0x04 NAME 2: Add_Task sets it
	unsigned int Last_Run;								// +0x08 NAME 2: Run_One_Cycle's ms clock at the last run
};

class KernelClass
{
public:
	KernelClass();										// 0x443100
	~KernelClass();										// 0x4431C0

	virtual bool Cycle_Focus();							// +0x00 0x443270  // NAME 3 agree qwen+sonnet: what it does
	virtual bool Shutdown();							// +0x04 0x4432A0  // NAME 2: the tasks' Shutdown, all
	virtual bool Process_Messages_And_Input();		// +0x08 0x443710: Process_Messages, then Process_Input  // NAME 2 builder; was Process_Messages: that name is the message loop's (0x443E90) by the thunk order; this one's missed 557 candidates
	protected: virtual bool Run_One_Cycle(); public:	// +0x0C 0x443820 ('KernelClass::Run_One_Cycle'; protected: retail's ?Run_One_Cycle@KernelClass@@MAE_NXZ by the thunk order; kerneltest reaches it through a derived class)
	virtual bool Is_Running();							// +0x10 0x443B90  // NAME 2: what it does
	virtual bool Handle_Key(KernelEventClass *event);	// +0x14 0x443E20  // NAME 2: what it does

	static KernelClass *Get_Instance();					// 0x443250  // NAME 2: returns the instance (assert 'Instance == NULL')
	bool Add_Task(KernelTaskClass *task);						// 0x443380  // NAME 3 agree qwen+sonnet: what it does
	bool Contains_Task(KernelTaskClass *task);				// 0x443450 (the assert 'Contains_Task(task)')
	bool Remove_Task(KernelTaskClass *task);					// 0x443490  // NAME 3 agree qwen+sonnet: what it does
	KernelTaskClass *Get_Task(int index);						// 0x443640  // NAME 3 agree qwen+sonnet: what it does
	void Remove_Running(KernelTaskClass *task);				// 0x443680: erases Iterator's task (task unused)  // NAME 3 agree qwen+sonnet: what it does
	int Run();											// 0x4436C0: the loop  // NAME 2: what it does
	int Is_Focused_Task(KernelTaskClass *task);				// 0x443BC0 (an int: xor eax, eax before the sete; Has_Focus converts it)  // NAME 5 thunk probable [task 2 builder]; was Is_Focus
	KernelTaskClass *Get_Focus_Task() const;					// 0x443BF0 (const: retail's ?Get_Focus_Task@KernelClass@@QBEPAVKernelTaskClass@@XZ)  // NAME 5 thunk probable; was Get_Focus
	protected: void Change_Focus(); public:				// 0x443C10: the focus to the next task that takes it (protected: retail's ?Change_Focus@KernelClass@@IAEXXZ; its four callers are KernelClass's)  // NAME 5 thunk probable; was Next_Focus
	bool Set_Focus(KernelTaskClass *task);					// 0x443CD0  // NAME 3 agree qwen+sonnet: what it does
	int Unknown_443D70();								// 0x443D70: returns 0; an int or a pointer (xor eax, eax), no caller  // NAME 1 neutral: no caller shows what it answers; a KernelClass member only by its place between Set_Focus and Process_Input  // PLACEMENT: provisional (D137): a KernelClass member by its position alone
	protected: bool Process_Input(); public:			// 0x443D90: Process_Messages_And_Input's input step alone (protected: retail's ?Process_Input@KernelClass@@IAE_NXZ by the thunk order)  // NAME 2: what it does
	protected: void Process_Messages(); public:		// 0x443E90: the window message loop alone (protected: retail's ?Process_Messages@KernelClass@@IAEXXZ)  // NAME 5 thunk probable; was Pump_Messages

	static KernelClass *Instance;						// 0xBDADBC (the assert 'Instance == NULL')

	KernelTaskClass *Current_Task;							// +0x04 (the profile label 'Current_Task->Run()')
	KernelTaskClass *Pending_Delete;							// +0x08 (the assert '!Pending_Delete')
	bool Quit;											// +0x0C NAME 2: WM_QUIT seen
	bool Render_Enabled;								// +0x0D NAME 2: Run_One_Cycle renders the focused task
	bool Device_Ok;										// +0x0E NAME 2: the last WW3D device check passed
	std::list<KernelTaskClass *> Tasks;						// +0x10 NAME 2: (allocator +0x10, head +0x14, size +0x18)
	KernelTaskClass *Running_Task;							// +0x1C NAME 2: the task Run_One_Cycle is at
	std::list<KernelTaskClass *>::iterator Iterator;			// +0x20 NAME 2: Run_One_Cycle's place in Tasks
};

#endif
