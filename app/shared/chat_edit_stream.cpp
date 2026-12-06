// Earth & Beyond client (reconstruction): app\shared\chat_edit_stream.cpp. Notes at the end of the file.
#include "g_assert.h"
#include "chat_edit_stream.h"
#include <stdlib.h>
#include <string.h>

// 0x4C4360

ChatEditStream::ChatEditStream(const void *data, int size)  // NAME 5 thunk probable [data 2]
{
	Unknown04 = NULL;
	Size = 0;
	Unknown_4C44E0(data, size);
}

// 0x4C43D0
char *ChatEditStream::Unknown_00()
{
	return((char *)Unknown04);
}

// 0x4C43F0
int ChatEditStream::Get_Size() const
{
	return(Size);
}

// 0x4C4410
void *ChatEditStream::Unknown_4C4410()
{
	return(Add_Block(8, 0, NULL, 0));
}

// 0x4C4430
ChatEditStream::ChatEditStream()  // NAME 5 thunk probable
{
	Unknown04 = NULL;
	Size = 0;
}

// 0x4C4460
ChatEditStream::~ChatEditStream()  // NAME 5 thunk probable
{
	if (Unknown04) {
		free(Unknown04);
		Unknown04 = NULL;
		Size = 0;
	}
}

// 0x4C44A0
void ChatEditStream::Unknown_4C44A0()
{
	if (Unknown04) {
		free(Unknown04);
		Unknown04 = NULL;
		Size = 0;
	}
}

// 0x4C44E0
void ChatEditStream::Unknown_4C44E0(const void *data, int size)  // NAME 1 neutral
{
	Unknown_4C44A0();
	Unknown04 = malloc(size);
	memcpy(Unknown04, data, size);
	Size = size;
}

// 0x4C4530
void *ChatEditStream::Unknown_4C4530(int size)  // NAME 1 neutral
{
	int old = Get_Size();
	if (Unknown04 == NULL) {
		Unknown04 = malloc(size);
		Size = size;
	} else {
		Unknown04 = realloc(Unknown04, old + size);
		Size = old + size;
	}
	memset((char *)Unknown04 + old, 0, size);
	return(Unknown04);
}







// 0x4C45B0
void *ChatEditStream::Add_Block(char type, unsigned char value, const char *text, short len)  // NAME 2 builder [type 2]
{
	G_ASSERT(type <= HIGHWATER);
	int offset = Get_Size();
	int length = len;
	int size = length;	// NAME 3 agree qwen+sonnet
	if (size) {
		size++;
	}
	Unknown_ChatBlockStruct head;
	head.Value = value;
	head.Type = type;
	head.Length = (short)size;
	Unknown_4C4530(size + sizeof(Unknown_ChatBlockStruct));
	Unknown_ChatBlockStruct *block = (Unknown_ChatBlockStruct *)((char *)Unknown04 + offset);
	*block = head;
	if (text && len > 0) {
		memcpy(block + 1, text, length);
	}
	return(Unknown04);
}

// 0x4C46E0
void *ChatEditStream::Unknown_4C46E0(const void *block)  // NAME 1 neutral
{
	if (block == NULL) {
		return(Unknown04);
	}
	int size = ((const Unknown_ChatBlockStruct *)block)->Length + sizeof(Unknown_ChatBlockStruct);	// NAME 3 agree qwen+sonnet
	int offset = Get_Size();
	Unknown_4C4530(size);
	memcpy((char *)Unknown04 + offset, block, size);
	return(Unknown04);
}

// 0x4C47B0
void *ChatEditStream::Unknown_4C47B0(ChatEditStream *stream, bool skip_end)  // NAME 1 neutral
{
	if (stream == NULL) {
		return(Unknown04);
	}
	const Unknown_ChatBlockStruct *block = (const Unknown_ChatBlockStruct *)stream->Unknown_00();
	if (block == NULL) {
		return(Unknown04);
	}
	bool end = false;
	do {
		if (block->Type == 8) {
			end = true;
			if (skip_end) {
				break;
			}
		}
		Unknown_4C46E0(block);
		block = (const Unknown_ChatBlockStruct *)((const char *)block + block->Length + sizeof(Unknown_ChatBlockStruct));
	} while (!end);
	return(Unknown04);
}

// 0x4C4830
void ChatEditStream::Unknown_4C4830()
{
}

// 0x4C4850
void *ChatEditStream::Unknown_4C4850(const void *blocks, bool skip_end)  // NAME 1 neutral
{
	if (blocks == NULL) {
		return(Unknown04);
	}
	Unknown_4C44A0();
	const Unknown_ChatBlockStruct *block = (const Unknown_ChatBlockStruct *)blocks;
	bool end = false;
	do {
		if (block->Type == 8) {
			end = true;
			if (skip_end) {
				break;
			}
		}
		Unknown_4C46E0(block);
		block = (const Unknown_ChatBlockStruct *)((const char *)block + block->Length + sizeof(Unknown_ChatBlockStruct));
	} while (!end);
	return(Unknown04);
}

// 0x4C48C0
void ChatEditStream::Get_Text(char *text)  // NAME 2 builder [text 2]
{
	const Unknown_ChatBlockStruct *block = (const Unknown_ChatBlockStruct *)Unknown_00();
	if (block == NULL) {
		return;
	}
	for (;;) {
		switch (block->Type) {
			case 1:
				strcat(text, (const char *)(block + 1));
				break;
			case 8:
				return;
		}
		block = (const Unknown_ChatBlockStruct *)((const char *)block + block->Length + sizeof(Unknown_ChatBlockStruct));
	}
}

// 0x4C4940
bool ChatEditStream::Has_Text()
{
	const Unknown_ChatBlockStruct *block = (const Unknown_ChatBlockStruct *)Unknown_00();
	if (block == NULL) {
		return(false);
	}
	for (;;) {
		switch (block->Type) {
			case 1:
				return(true);
			case 8:
				return(false);
		}
		block = (const Unknown_ChatBlockStruct *)((const char *)block + block->Length + sizeof(Unknown_ChatBlockStruct));
	}
}

/*
**	Reconstruction notes (chat_edit_stream.cpp)
**
**	* Client 0x4C4360-0x4C4962 (0x4C4980 starts the next object): the file from 0x4C45B0's assert
**	  ('type <= HIGHWATER', line 94; e:\build\beta\G\app\shared\chat_edit_stream.cpp), rebuilt by
**	  builder CHAT (2026-11-03) from the client's code. The class name is neutral (D10): the file's
**	  name suggests ChatEditStreamClass, unconfirmed. 0x4C4530 has no caller: 0x4C45B0 and 0x4C46E0
**	  inline it.
*/
