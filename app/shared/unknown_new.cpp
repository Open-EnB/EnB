// Earth & Beyond client (reconstruction): E&B's global operator new and delete. Notes at the end of the file.
#include <stddef.h>

// FastAllocator.h brings wwlib's vector.h, whose placement array new (new((void*)array) T[n]) VC6 looks up among
// the operator new[]s once this file declares one: C++'s placement form, which VC6's <new.h> lacks, declared
// first (inline, never emitted) keeps it compiling.
inline void *operator new[](size_t, void *p) { return p; }	// NAME 2 builder [p 2]: the standard placement form
#include "FastAllocator.h"	// FastAllocatorGeneral: Get_Allocator 0x9DAC10, Alloc 0x9DAE10, Free 0x9DAF60






void *operator new(size_t size)
{
	return FastAllocatorGeneral::Get_Allocator()->Alloc(size);
}

void *operator new[](size_t size)
{
	return FastAllocatorGeneral::Get_Allocator()->Alloc(size);
}

void operator delete(void *memory)
{
	if (memory) {
		FastAllocatorGeneral::Get_Allocator()->Free(memory);
	}
}


/*
**	Reconstruction notes
**
**	client.exe 0x4E9CB0 (new), 0x4E9CE0 (new[]) and 0x4E9D10 (delete): every allocation of the
**	client's own code and of the Westwood libraries linked with it goes through wwlib's
**	FastAllocatorGeneral (Get_Allocator 0x9DAC10, E&B's out-of-line Alloc 0x9DAE10 and Free
**	0x9DAF60). There is no operator delete[] in the object: delete[] falls back to the CRT's, which
**	calls this operator delete. The client has these in one object with the assert reporters
**	(g_assert.cpp, whose notes say why the tree keeps them apart). new and new[] are too short
**	for objmatch to search (fewer than 12 fixed bytes); delete is counted.
*/
