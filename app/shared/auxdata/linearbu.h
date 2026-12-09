// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\linearbu.h (name assumed from linearbu.cpp)
**
**	The buffer the aux-data fields read from and write to: Size bytes of data in a Capacity-byte
**	Buffer, read and written at Pos, growing by GrowBy. Members from linearbu.cpp's asserts (Buffer,
**	Capacity) and its parameters (size, pos). The client doesn't name the class (D24: "linear
**	buffer", after the file name).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __LINEARBU_H  // NAME 2 d24 [linearbu.h]: header name assumed from the client's linearbu.cpp
#define __LINEARBU_H

class LinearBuffer  // NAME 5 thunk confirmed
{
public:
	LinearBuffer(int capacity, int grow_by);								// 0x4AAB60
	LinearBuffer(const void *data, int size, int grow_by, bool copy);	// 0x4AABE0 (copy: own a copy)
	~LinearBuffer();																// 0x4AACB0

	int Read(void *buf, int len);						// 0x4AACE0, returns the bytes read  // NAME 2: describes what it does
	int Read_At(int pos, void *buf, int len);			// 0x4AADA0  // NAME 5 thunk probable [pos 2, buf 1, len 2] ; was Read
	char *Read_String();									// 0x4AAE90 (new[]'d, 0-terminated)  // NAME 3 agree qwen+sonnet: describes what it does
	int Write(const void *buf, int len);			// 0x4AAFC0, returns the bytes written  // NAME 3 agree qwen+sonnet: describes what it does
	int Write_At(int pos, const void *buf, int len);	// 0x4AB0D0  // NAME 5 thunk probable [pos 2, buf 1, len 2] ; was Write
	int Write_Str(const char *string);			// 0x4AB140 (with its 0)  // NAME 5 thunk probable [string 1] ; was Write_String
	int Append(const void *buf, int len);			// 0x4AB180 (at Size)  // NAME 3 agree qwen+sonnet: describes what it does
	int Seek_Relative(int offset);					// 0x4AB1F0 (-1 below 0)  // NAME 2: describes what it does
	int Trim(int len);								// 0x4AB230 (drops len bytes from the end)  // NAME 5 thunk probable [len 2] ; was Truncate
	int Get_Position() const;									// 0x4AB280  // NAME 5 thunk probable; was Get_Pos
	int Set_Position(int pos);									// 0x4AB2A0  // NAME 5 thunk probable [pos 2] ; was Seek
	int Advance(int offset);								// 0x4AB2E0 (Pos unchanged below 0)  // NAME 5 thunk probable [offset 2] ; was Skip
	private: int Grow(int len); public:									// 0x4AB330 (by GrowBy steps to at least len)  // NAME 5 thunk probable [len 2 builder]: private on order
	int Get_Size() const;								// 0x4AB3A0  // NAME 3 agree qwen+sonnet: describes what it does
	int Set_Size(int size);								// 0x4AB3C0  // NAME 3 agree qwen+sonnet: describes what it does
	int Get_Capacity() const;							// 0x4AB410  // NAME 3 agree qwen+sonnet: describes what it does
	int Unknown_Set_Size(int size);					// 0x4AB430 (Capacity and Size; Pos below them)
	int Set_Capacity(int capacity);					// 0x4AB460 (reallocates)  // NAME 5 thunk confirmed [capacity 1 neutral]; was Reallocate
	int Get_Free() const;								// 0x4AB580 (Capacity - Size; no caller in the client)  // NAME 2 builder: what it returns

	char *Get_Buffer() const { return(Buffer); }	// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional, at its readers; 0x78D8A0 needs it)  // NAME 2 builder: what it returns

	char *Buffer;					// +0x00  // NAME 3 agree qwen+sonnet: describes what it does
	int Unknown04;				// +0x04 not set by the constructors
	int Size;						// +0x08 the bytes of data  // NAME 2 builder: after the assert's parameter size (linearbu.cpp)
	int Capacity;					// +0x0C the bytes allocated  // NAME 5 assert: linearbu.cpp l.242
	int GrowBy;						// +0x10  // NAME 3 agree qwen+sonnet: describes what it does
	int Pos;							// +0x14  // NAME 2 builder: after the assert's parameter pos (linearbu.cpp)
	bool OwnsBuffer;				// +0x18 Buffer is deleted with the buffer  // NAME 2: describes what it does
};

#endif //__LINEARBU_H
