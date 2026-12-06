// Earth & Beyond client (reconstruction): frameint.cpp, the frame rate's interface (notes at the end)

#include "frameint.h"
#include "sclient.h"
#include "control_keys_manager.h"
#include "ww3d.h"
#include "render2d.h"
#include "fastallocator.h"
#include "wwmemlog.h"
#include "dx8wrapper.h"
#include "dx8vertexbuffer.h"
#include "dx8indexbuffer.h"
#include "wwstring.h"
#include "texture.h"
#include "..\shared\g_assert.h"
#include "..\shared\message.h"
#include "..\shared\auth_product.h"
// 0x94B910 (the textures' 'Frame: %d') is texture.h's TextureBaseClass::Unknown_Get_Textures_Applied_Last_Frame

// 0x53E970
FrameInterfaceClass::FrameInterfaceClass(UIViewClass *view, SimpleSceneClass *scene) :
	InterfaceMemberClass(view, (SceneClass *)scene),
	FrameRate(0.0f),
	MinFrameRate(99.4f),
	MaxFrameRate(0.0f)
{
	KeyList.Add(KernelEventClass(0x54, 0x400), NULL);
}

// 0x53EA70
FrameInterfaceClass::~FrameInterfaceClass()
{
}

// 0x53EAA0
void FrameInterfaceClass::One_Time()
{
}

// 0x53EAC0
void FrameInterfaceClass::Activate()
{
	InterfaceMemberClass::Activate();
}

// 0x53EAE0
void FrameInterfaceClass::Deactivate()
{
	InterfaceMemberClass::Deactivate();
}











































































































































// inlined into slot +0x60 (no copy of its own in the client): the memory statistics page's text
inline void FrameInterfaceClass::Build_Memory_Statistics(StringClass &text)
{
	unsigned frame_allocs = FastAllocatorGeneral::Get_Allocator()->UnknownE20[2];	// NAME 2 builder: 'Frame: %d (%d)' second
	unsigned frame_count = FastAllocatorGeneral::Get_Allocator()->UnknownE20[0];	// NAME 2 builder: 'Frame: %d (%d)' first
	unsigned malloc_size = FastAllocatorGeneral::Get_Allocator()->AllocatedWithMalloc;	// NAME 2 builder: 'Mallocs' megabytes
	unsigned malloc_count = FastAllocatorGeneral::Get_Allocator()->AllocatedWithMallocCount;	// NAME 2 builder: 'Mallocs: %d'
	text.Format(
		"Total: %3.3fMb\n\n"
		"Count: %d\n"
		"Size: %3.3fMb\n"
		"Heap: %3.3fMb\n\n"
		"Mallocs: %d (%3.3fMb)\n"
		"FastAllocs: %d (%3.3fMb)\n\n"
		"Frame: %d (%d)\n"
		"Bal. %d\n\n"
		"Textures: %d (%3.3fMb)\n"
		"Thumbs: %d (%3.3fMb)\n"
		"Frame: %d\n\n"
		"VBs: %d (%3.3fMb)\n"
		"IBs: %d (%3.3fMb)\n",
		(float)(FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocated_Size() + VertexBufferClass::Get_Total_Allocated_Memory() + IndexBufferClass::Get_Total_Allocated_Memory() + TextureClass::_Get_Total_Texture_Size()) / (1024.0f * 1024.0f),
		FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocation_Count(),
		(float)FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocated_Size() / (1024.0f * 1024.0f),
		(float)FastAllocatorGeneral::Get_Allocator()->Get_Total_Heap_Size() / (1024.0f * 1024.0f),
		malloc_count,
		(float)malloc_size / (1024.0f * 1024.0f),
		FastAllocatorGeneral::Get_Allocator()->Get_Fast_Allocation_Count(),
		(float)FastAllocatorGeneral::Get_Allocator()->Get_Fast_Allocated_Size() / (1024.0f * 1024.0f),
		frame_count,
		frame_allocs,
		WWMemoryLogClass::Get_Allocate_Count() - WWMemoryLogClass::Get_Free_Count(),
		TextureClass::_Get_Total_Texture_Count() - TextureClass::_Get_Total_Locked_Surface_Count(),
		(float)(TextureClass::_Get_Total_Texture_Size() - TextureClass::_Get_Total_Locked_Surface_Size()) / (1024.0f * 1024.0f),
		TextureClass::_Get_Total_Locked_Surface_Count(),
		(float)TextureClass::_Get_Total_Locked_Surface_Size() / (1024.0f * 1024.0f),
		TextureBaseClass::Unknown_Get_Textures_Applied_Last_Frame(),
		IndexBufferClass::Get_Total_Buffer_Count(),
		(float)IndexBufferClass::Get_Total_Allocated_Memory() / (1024.0f * 1024.0f),
		VertexBufferClass::Get_Total_Buffer_Count(),
		(float)VertexBufferClass::Get_Total_Allocated_Memory() / (1024.0f * 1024.0f));
	int count = WWMemoryLogClass::Get_Category_Count();	// NAME 2 builder: the categories
	for (int i = 0; i < count; i++) {	// NAME 2 builder [i]: the category
		unsigned memory = WWMemoryLogClass::Get_Current_Allocated_Memory(i);	// NAME 2 builder: the category's bytes
		if (memory != 0) {
			StringClass line;	// NAME 2 builder: the category's line
			line.Format("%s : %2.2fMb\n", WWMemoryLogClass::Get_Category_Name(i), (float)memory / (1024.0f * 1024.0f));
			text += line;
		}
	}
}

// 0x53EB00
void FrameInterfaceClass::Update_Render()
{
	unsigned frame_time = WW3D::Get_Frame_Time();
	if (frame_time <= 1) {
		frame_time = 1;
	}
	float rate = 1.0f / ((float)frame_time * 0.001f); FrameRate = FrameRate * 0.9f + rate * 0.1f;

	if (((SpaceClientClass *)Client)->Unknown14EC == 4) {
		StringClass text;	// NAME 2 builder: the page
		Build_Memory_Statistics(text);
		((SpaceClientClass *)Client)->Text->Draw_Text(text);
		WWMemoryLogClass::Reset_Counters();
		FastAllocatorGeneral::Get_Allocator()->Unknown_Reset_Statistics();
	}

	if (((SpaceClientClass *)Client)->Unknown14EC == 1) {
		StringClass line(255, true);
		StringClass text(1024, true);
		line.Format("FPS = %4.0f\n", FrameRate); text += line;

		line.Format("%d bytes free (AGP + Video)\n", DX8Wrapper::Get_Free_Texture_RAM()); text += line;

		((SpaceClientClass *)Client)->Text->Draw_Text(text);
	}

	Message_Stat("Render", "", __FILE__, __LINE__, 0, 0, "Frame Rate = %4.0f", FrameRate);
	if (FrameRate < MinFrameRate) {
		MinFrameRate = FrameRate;
	}
	if (FrameRate > MaxFrameRate) {
		MaxFrameRate = FrameRate;
	}
}


// 0x53F200
unsigned FastAllocatorGeneral::Get_Fast_Allocated_Size()
{
	int size=0; for (int i=0;i<MAX_ALLOC_SIZE/ALLOC_STEP;++i) { FastCriticalSectionClass::LockClass lock(CriticalSections[i]); size+=allocators[i].Get_Allocated_Size(); } return size;
}

// 0x53F250
unsigned FastAllocatorGeneral::Get_Fast_Allocation_Count()
{	int count=0; for (int i=0;i<MAX_ALLOC_SIZE/ALLOC_STEP;++i) { FastCriticalSectionClass::LockClass lock(CriticalSections[i]); count+=allocators[i].Get_Allocation_Count(); } return count; }


// 0x53F2A0
bool FrameInterfaceClass::Process_Input(int key)
{
	switch (key) {
		case 0:
			MinFrameRate = 99.4f;
			MaxFrameRate = 0.0f;
			break;
		default:
			G_ASSERT(0);
			return(false);
	}
	return(true);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\frameint.cpp (its __FILE__ 0xB790A4: Message_Stat 'Render' on line 269,
**	G_ASSERT '0' on line 299). Client 0x53E970-0x53F338: the constructor (its key 0x54 with modifier 0x400 reaches slot
**	+0x68 as key 0), the deleting destructor 0x53EA40 and the destructor, slots +0x54 (empty) / +0x58 / +0x5C / +0x60 /
**	+0x68, StringClass(int, bool)'s out-of-line copy 0x53F1C0, FastAllocatorGeneral's two sums 0x53F200 / 0x53F250
**	(defined here after slot +0x60, not inlined into it without a pragma), <string>'s guarded initialiser 0x53F2F0 and the closing thunks 0x53F320 / 0x53F330. The class name follows the file (D24).
**	The client's display mode (SpaceClientClass +0x14EC) picks what slot +0x60 draws with the client's text (+0x13C4): 4 the
**	memory statistics, 1 the frame rate and the free texture memory.
**	The memory statistics page (display mode 4): slot +0x60 owns its text, draws it and resets the counters; an inline member,
**	Build_Memory_Statistics, builds the text (the totals' Format and the category loop) (N32, 2026-12-05). The client's
**	nesting shows the member whole, not one site: the two sums 0x53F200 / 0x53F250 and the category loop's StringClass(int,
**	bool) 0x53F1C0 and += 0x510BE0 are out of line in it while the FPS block after it inlines the same helpers; written out in
**	slot +0x60 VC6 inlines all four (no budget form short of 16 dead reads sends the sums out). With the whole page in the
**	member (text, draw, resets) the FPS block's Draw_Text spends the first FPS += nested Store_Length (out of line) and the
**	two texture differences call their left operand first; with the text, draw and resets in the slot both are the client's.
**	This replaced the category-line layers Frame_Memory_Line / Frame_Display_Memory_Line (D302 devices). The client calls
**	Store_Length out of line only in the second FPS += (the FPS lines written out, D20 2026-12-03). The reciprocal is a named
**	float local (the client computes it before loading FrameRate). The Bal. difference's operand order (the client calls
**	Get_Free_Count first) follows the unit's key parity (NX1, 2026-11-30): fastallocator.h and wwmemlog.h included before the
**	dx8 headers give it (after them, one key short; measured through verify's compile path, N32 probe.py).
*/
