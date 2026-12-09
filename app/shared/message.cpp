// Earth & Beyond client (reconstruction): E&B's message reporters (message.h). Notes at the end of the file.
#include "message.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "..\..\wwdebug\wwprofile.h"

// PLACEMENT: provisional (D137): see message.h

// what they all hand the text to: file-static (retail's thunk table has no slot for 0x4BC5A0, which only this file calls)
static void Message_Common(const char *sender, const char *category, const char *file, int line, int level, int x, int y, const char *text);	// 0x4BC5A0  // NAME 5 string [sender 2 builder, category 2 builder, file 2 builder, line 2 builder, level 2 builder, x 2 builder, y 2 builder, text 2 builder]: the client's WWPROFILE("Message_Common") label (D198)

static MessageServerProtocolClass *The_Internal_Server_Protocol;	// 0xBE55D0 the server  // NAME 3 agree qwen+sonnet; was Unknown_BE55D0: neutral (D10)

// 0x4BBE90
MessageServerProtocolClass *Get_Internal_Server_Protocol()
{
	return The_Internal_Server_Protocol;
}

// 0x4BBEB0
void Set_Internal_Server_Protocol(MessageServerProtocolClass *server)
{
	The_Internal_Server_Protocol = server;
}

// 0x4BBED0
void Message_Debug(const char *sender, const char *category, const char *file, int line, const char *format, ...)
{
	WWPROFILE("Message_Debug");
	if (The_Internal_Server_Protocol == NULL || !The_Internal_Server_Protocol->Get_Client_Count()) {
		return;
	}
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	Message_Common(sender, category, file, line, 1, 0, 0, buffer);
}

// 0x4BC000
void Message_Info(const char *sender, const char *category, const char *file, int line, const char *format, ...)
{
	WWPROFILE("Message_Info");
	if (The_Internal_Server_Protocol == NULL || !The_Internal_Server_Protocol->Get_Client_Count()) {
		return;
	}
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	Message_Common(sender, category, file, line, 2, 0, 0, buffer);
}

// 0x4BC130
void Message_Warn(const char *sender, const char *category, const char *file, int line, const char *format, ...)
{
	WWPROFILE("Message_Warn");
	if (The_Internal_Server_Protocol == NULL || !The_Internal_Server_Protocol->Get_Client_Count()) {
		return;
	}
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	Message_Common(sender, category, file, line, 4, 0, 0, buffer);
}

// 0x4BC260
void Message_Error(const char *sender, const char *category, const char *file, int line, const char *format, ...)
{
	WWPROFILE("Message_Error");
	if (The_Internal_Server_Protocol == NULL || !The_Internal_Server_Protocol->Get_Client_Count()) {
		return;
	}
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	Message_Common(sender, category, file, line, 8, 0, 0, buffer);
	The_Internal_Server_Protocol->Unknown_4BCD30();
}

// 0x4BC3A0
void Message_Critical(const char *sender, const char *category, const char *file, int line, const char *format, ...)
{
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	if (The_Internal_Server_Protocol != NULL && The_Internal_Server_Protocol->Get_Client_Count()) {
		Message_Common(sender, category, file, line, 0x20, 0, 0, buffer);
		The_Internal_Server_Protocol->Unknown_4BCD30();
	}
}

// 0x4BC460
void Message_Stat(const char *sender, const char *category, const char *file, int line, int x, int y, const char *format, ...)
{
	WWPROFILE("Message_Stat");
	if (The_Internal_Server_Protocol == NULL || !The_Internal_Server_Protocol->Get_Client_Count()) {
		return;
	}
	char buffer[2048 + 1];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, 2048, format, args);
	buffer[2048] = 0;
	Message_Common(sender, category, file, line, 0x10, x, y, buffer);
}

// 0x4BC5A0
static void Message_Common(const char *sender, const char *category, const char *file, int line, int level, int x, int y, const char *text)	// NAME 5 string [sender 2 builder, category 2 builder, file 2 builder, line 2 builder, level 2 builder, x 2 builder, y 2 builder, text 2 builder]: WWPROFILE("Message_Common")
{
	WWPROFILE("Message_Common");
	if (The_Internal_Server_Protocol == NULL) {
		return;
	}
	MessageRecordClass message;
	message.Level = level;
	message.Sender.set((char *)sender);
	if (message.Sender.length() != 0) {
		message.Sender += ",";
	}
	message.Sender += (char *)category;
	const char *name;
	while ((name = strchr(file, '\\')) != NULL) {
		file = name + 1;
	}
	while ((name = strchr(file, '/')) != NULL) {
		file = name + 1;
	}
	message.File.set((char *)file);
	message.Line = line;
	message.Text.set((char *)text);
	message.Time.Update();
	message.X = x;
	message.Y = y;
	The_Internal_Server_Protocol->Messages.addTail(message);
	The_Internal_Server_Protocol->Unknown_4BCD30();
}

/*
**	Reconstruction notes
**
**	client.exe 0x4BBE90-0x4BC9B0: the server's accessors, the reporters (the profiled ones return early,
**	which puts the sample's destructor on both paths as the client has it) and their common path
**	0x4BC5A0, which appends a record to the server's ArrayList (its copy 0x4BC8F0 and growVector 0x4BC9B0
**	are this object's instances). The record's own functions and the server's 0x4BCD10 are called, not
**	inlined: they are other objects' (message_record.cpp, message_server.cpp).
*/
