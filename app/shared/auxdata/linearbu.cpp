// Earth & Beyond client (reconstruction): app\shared\auxdata\linearbu.cpp. Notes at the end of the file.
#include <string.h>
#include "linearbu.h"
#include "..\g_assert.h"







LinearBuffer::LinearBuffer(int capacity, int grow_by) :
	Buffer(0),
	Size(0),
	Capacity(0),
	Pos(0),
	OwnsBuffer(false)
{
	GrowBy = grow_by;
	if (capacity != 0) {
		Buffer = new char[capacity];
		G_ASSERT(Buffer);
		if (Buffer == 0) {
			return;
		}
		OwnsBuffer = true;
	}
	Capacity = capacity;
}




LinearBuffer::LinearBuffer(const void *data, int size, int grow_by, bool copy) :
	Buffer(0),
	Size(0),
	Capacity(0),
	Pos(0),
	OwnsBuffer(false)
{
	GrowBy = grow_by;
	G_ASSERT(data != 0 && size > 0);
	if (data != 0 && size > 0) {
		if (!copy) {
			Buffer = (char *)data;
			Capacity = size;
			Size = size;
		} else {
			Buffer = new char[size];
			Capacity = size;
			Size = size;
			OwnsBuffer = true;
			memcpy(Buffer, data, size);
		}
	}
}

LinearBuffer::~LinearBuffer()
{
	if (OwnsBuffer) {
		delete [] Buffer;
	}
}









int LinearBuffer::Read(void *buf, int len)
{
	G_ASSERT(buf != 0 && len >= 0);
	if (buf == 0 || len < 0) {
		return -1;
	}
	if (Pos > Size) {
		return 0;
	}
	if (len == 0) {
		return 0;
	}
	int count = Size - Pos;
	if (len < count) {
		count = len;
	}
	memcpy(buf, Buffer + Pos, count);
	Pos += count;
	return count;
}

int LinearBuffer::Read_At(int pos, void *buf, int len)  // NAME 5 thunk probable [pos 2, buf 1, len 2]
{
	if (Set_Position(pos) == -1) {
		return -1;
	}
	return Read(buf, len);
}










char *LinearBuffer::Read_String()
{
	int end = Pos;
	if (end <= Size) {
		while (Buffer[end] != 0) {
			end++;
			if (end == Size) {
				G_ASSERT(false);
				end = Size - 1;
				break;
			}
		}
		int size = end - Pos + 1;
		if (size > 0) {
			char *buf = new char[size + 1];
			int read = Read(buf, size);



			G_ASSERT(read == size);
			buf[size] = 0;
			return buf;
		}
	}
	return 0;
}



int LinearBuffer::Write(const void *buf, int len)
{
	G_ASSERT(buf != 0 && len >= 0);
	if (buf == 0 || len < 0) {
		return -1;
	}
	if (Pos + len > Capacity) {
		if (Grow(Pos + len) == -1) {
			return -1;
		}
	}
	if (len == 0) {
		return 0;
	}
	memcpy(Buffer + Pos, buf, len);
	int end = Pos + len;
	Size = (Size > end) ? Size : end;
	Pos = end;
	return len;
}

int LinearBuffer::Write_At(int pos, const void *buf, int len)  // NAME 5 thunk probable [pos 2, buf 1, len 2]
{
	if (Set_Position(pos) == -1) {
		return -1;
	}
	return Write(buf, len);
}

int LinearBuffer::Write_Str(const char *string)  // NAME 5 thunk probable [string 1]
{
	return Write(string, strlen(string) + 1);
}

int LinearBuffer::Append(const void *buf, int len)
{
	if (Set_Position(Size) == -1) {
		return -1;
	}
	return Write(buf, len);
}

int LinearBuffer::Seek_Relative(int offset)
{
	return Set_Position(Pos + offset);
}











int LinearBuffer::Trim(int len)  // NAME 5 thunk probable [len 2]
{
	if (len < 0) {
		G_ASSERT(len >= 0);
		return -1;
	}
	Size -= len;
	if (Pos > Size) {
		Pos = Size;
	}
	return Pos;
}

int LinearBuffer::Get_Position() const
{
	return Pos;
}






int LinearBuffer::Set_Position(int pos)  // NAME 5 thunk probable [pos 2]
{
	if (pos < 0) {
		G_ASSERT(pos >= 0);
		return -1;
	}
	Pos = pos;
	return pos;
}

int LinearBuffer::Advance(int offset)  // NAME 5 thunk probable [offset 2]
{
	Set_Position(Pos + offset);
	return Pos;
}





int LinearBuffer::Grow(int len)
{
	G_ASSERT(len > Capacity);
	if (len <= Capacity) {
		return -1;
	}
	int capacity = Capacity;
	while (capacity < len) {
		capacity += GrowBy;
	}
	return Set_Capacity(capacity);
}

int LinearBuffer::Get_Size() const
{
	return Size;
}




int LinearBuffer::Set_Size(int size)
{
	if (size < 0) {
		G_ASSERT(size >= 0);
		return -1;
	}
	Size = size;
	if (Pos > size) {
		Pos = size;
	}
	return size;
}

int LinearBuffer::Get_Capacity() const
{
	return Capacity;
}

int LinearBuffer::Unknown_Set_Size(int size)
{
	Capacity = size;
	Size = size;
	if (Pos >= size) {
		Pos = size - 1;
	}
	return size;
}








int LinearBuffer::Set_Capacity(int capacity)
{
	if (capacity < 0) {
		G_ASSERT(capacity >= 0);
		return -1;
	}
	bool owns = false;
	char *buf = 0;
	if (capacity != 0) {
		buf = new char[capacity];



		if (buf == 0) {
			G_ASSERT(buf);
			return -1;
		}
		owns = true;
	}
	if (Size > capacity) {
		Size = capacity;
		if (Pos > capacity) {
			Pos = capacity;
		}
	}
	if (buf != 0 && Buffer != 0) {
		memcpy(buf, Buffer, Size);
	}
	if (OwnsBuffer) {
		delete [] Buffer;
	}
	Buffer = buf;
	Capacity = capacity;
	OwnsBuffer = owns;
	return capacity;
}

int LinearBuffer::Get_Free() const
{
	return Capacity - Size;
}

/*
**	Reconstruction notes
**
**	client.exe 0x4AAB60-0x4AB588: LinearBuffer (D24), 22 functions, asserts on the client's
**	lines 22-310 (D25). Set_Position (line 223) and Read (line 75) are inlined where the client inlines them,
**	Grow (line 242) in Write, although each is defined after its callers. The forms the bytes
**	decide: GrowBy is assigned in the constructors' bodies (stored after the members set to 0), the
**	uncopied case first in the second constructor, Read_String's work inside `if (end <= Size)`,
**	Write's `Size = (Size > end) ? Size : end` before `Pos = end`, `Pos > size` with Pos first in
**	the comparisons, and Unknown_Set_Size returning its argument. Get_Free 0x4AB580 (no caller in the
**	client) is the object's last function: LinearBuffer's +0x0C less +0x08, and the next object opens
**	with permstr.h's PermStringInit initialiser 0x4AB5A0.
*/
