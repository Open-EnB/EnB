// Earth & Beyond client (reconstruction): the call-count build's hook (tools/vc6/callcount.py). Not client code.
/*
** VC6's /Gh makes every function of a file compiled with it call _penter first, before its prologue; the return
** address on the stack is then the function's start + 5 (the call is the first instruction). _penter saves the
** registers and the flags and counts that address in an open-addressed table (lock-free: lock cmpxchg claims a
** slot, lock inc counts), so a hot function costs a few dozen cycles a call. A thread writes the table every
** second, and once more at exit, to callcount-<pid>.tsv beside the exe (written to a .tmp, then renamed over),
** so a client the harness kills loses at most the last second. callcount.py report names the addresses with
** the link map. This file is compiled without /Gh. The file calls are the wide ones (CreateFileW, MoveFileExW):
** EnB-TestBench/tools/harness/d3d8shot.c logs the client's CreateFileA, and a write every second would keep e2e's `wait-quiet
** proxy` from ever seeing quiet.
*/
#include <windows.h>

#define CC_SLOTS 32768                     // a power of two; ~10x the functions of the files counted
static volatile LONG cc_keys[CC_SLOTS];   // return address (function start + 5), 0 = free
static volatile LONG cc_counts[CC_SLOTS];
static volatile LONG cc_full;              // calls not counted: the table was full
static volatile LONG cc_writing;

static __inline LONG cc_cas(volatile LONG *p, LONG xchg, LONG cmp)
{
	LONG r;
	__asm {
		mov ecx, p
		mov edx, xchg
		mov eax, cmp
		lock cmpxchg [ecx], edx
		mov r, eax
	}
	return r;
}

extern "C" void __fastcall cc_count(unsigned long ret)
{
	unsigned long h = (ret * 2654435761u) >> 17 & (CC_SLOTS - 1);
	for (int n = 0; n < CC_SLOTS; ++n, h = (h + 1) & (CC_SLOTS - 1)) {
		LONG k = cc_keys[h];
		if (k == 0) {
			k = cc_cas(&cc_keys[h], (LONG)ret, 0);
			if (k == 0)
				k = (LONG)ret;              // claimed
		}
		if (k == (LONG)ret) {
			InterlockedIncrement((LPLONG)&cc_counts[h]);
			return;
		}
	}
	InterlockedIncrement((LPLONG)&cc_full);
}

// C: _penter() { cc_count(return address); } with every register and the flags kept
extern "C" __declspec(naked) void __cdecl _penter(void)
{
	__asm {
		push eax
		push ecx
		push edx
		pushfd
		mov ecx, [esp + 16]
		call cc_count
		popfd
		pop edx
		pop ecx
		pop eax
		ret
	}
}

static WCHAR cc_path[MAX_PATH + 32];
static WCHAR cc_tmp[MAX_PATH + 40];

static void cc_write(void)
{
	if (InterlockedExchange((LPLONG)&cc_writing, 1))
		return;
	HANDLE f = CreateFileW(cc_tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (f != INVALID_HANDLE_VALUE) {
		static char buf[65536];
		int len = wsprintfA(buf, "# callcount pid %lu base 0x%08lX full %ld ticks %lu\r\n", GetCurrentProcessId(),
							(unsigned long)GetModuleHandleA(NULL), cc_full, GetTickCount());
		DWORD w;
		for (int i = 0; i < CC_SLOTS; ++i) {
			LONG k = cc_keys[i];
			if (k == 0)
				continue;
			len += wsprintfA(buf + len, "%08lX\t%lu\r\n", (unsigned long)k, (unsigned long)cc_counts[i]);
			if (len > (int)sizeof(buf) - 64) {
				WriteFile(f, buf, len, &w, NULL);
				len = 0;
			}
		}
		WriteFile(f, buf, len, &w, NULL);
		CloseHandle(f);
		MoveFileExW(cc_tmp, cc_path, MOVEFILE_REPLACE_EXISTING);
	}
	InterlockedExchange((LPLONG)&cc_writing, 0);
}

static DWORD WINAPI cc_thread(LPVOID)
{
	for (;;) {
		Sleep(1000);
		cc_write();
	}
	return 0;
}

static struct CallCountStart {
	CallCountStart()
	{
		WCHAR exe[MAX_PATH];
		DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
		while (n > 0 && exe[n - 1] != L'\\')
			--n;
		exe[n] = 0;
		wsprintfW(cc_path, L"%scallcount-%lu.tsv", exe, GetCurrentProcessId());
		wsprintfW(cc_tmp, L"%s.tmp", cc_path);
		DWORD id;
		CloseHandle(CreateThread(NULL, 0, cc_thread, NULL, 0, &id));
	}
	~CallCountStart() { cc_write(); }
} cc_start;
