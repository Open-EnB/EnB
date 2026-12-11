// Earth & Beyond client (reconstruction): the message server's client filter (message.h). Notes at the end of the file.
#include "message.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "..\..\libs\wwonline\wlib\configfile.h"
#include <ctype.h>

// PLACEMENT: provisional (D137): see message.h; its own object because the server
// (message_server.cpp) calls its constructor 0x4BDFE0 and destructor 0x4BE060 instead of inlining them

// 0x4BDFE0
Subscription::Subscription() :  // NAME 2 builder
	Type(0)
{
}

// 0x4BE060
Subscription::~Subscription()  // NAME 2 builder
{
}

// 0x4BE0F0
bit8 Subscription::Write(FILE *out, char *section)  // NAME 3 agree qwen+sonnet [out 2, section 2]
{
	fprintf(out, "[%s]%s", section, "\r\n");
	fprintf(out, "Name = %s%s", Name.get(), "\r\n");
	fprintf(out, "Type = %d%s", Type, "\r\n");
	fprintf(out, "Modules = %s%s", Modules.get(), "\r\n");
	fprintf(out, "Files = %s%s", Files.get(), "\r\n");
	fprintf(out, "Prefix = %s%s", Prefix.get(), "\r\n");
	fprintf(out, "%s", "\r\n");
	return TRUE;
}

// 0x4BE1E0
bit8 Subscription::Read(ConfigFile &config, char *section)  // NAME 3 agree qwen+sonnet [config 2, section 2]
{
	if (!config.getString("Name", Name, section)) {
		return FALSE;
	}
	sint32 type;
	if (!config.getInt("Type", type, section)) {
		return FALSE;
	}
	Type = type;
	if (!config.getString("Modules", Modules, section)) {
		return FALSE;
	}
	if (!config.getString("Files", Files, section)) {
		return FALSE;
	}
	Prefix.set("");
	config.getString("Prefix", Prefix, section);
	return TRUE;
}

// 0x4BE2C0



bit8 Subscription::Passes(MessageRecordClass *message)  // NAME 3 agree qwen+sonnet [message 2]
{
	bit8 pass = TRUE;

	if ((message->Level & Type) == 0) {
		pass = FALSE;
	} else {
		if (Modules.length() != 0) {
			Wstring module;
			Wstring sender;
			for (int offset = Modules.getToken(0, ",;", module); offset != -1; offset = Modules.getToken(offset, ",;", module)) {
				module.removeSpaces();
				if (module.length() == 0) {
					continue;
				}
				sender.set("");
				for (int pos = message->Sender.getToken(0, ",;", sender); pos != -1; pos = message->Sender.getToken(pos, ",;", sender)) {
					sender.removeSpaces();
					if (sender.length() != 0 && module == sender) {
						break;
					}
				}
				if (module == sender) {
					break;
				}
			}
			if (module.length() != 0 && module != sender) {
				pass = FALSE;
			}
		}

		if (pass && Files.length() != 0) {
			Wstring file;
			for (int pos = Files.getToken(0, ",;", file); pos != -1; pos = Files.getToken(pos, ",;", file)) {
				file.removeSpaces();
				if (file.length() != 0 && file == message->File) {
					break;
				}
			}
			if (file.length() != 0 && file != message->File) {
				pass = FALSE;
			}
		}

		if (pass && Prefix.length() != 0) {
			while (Prefix.length() != 0) {
				if (Prefix.get()[Prefix.length() - 1] != ' ') {
					break;
				}
				Prefix.truncate(Prefix.length() - 1);
			}
			if (strncmp(Prefix.get(), message->Text.get(), Prefix.length()) != 0) {
				pass = FALSE;
			}
		}
	}

	return pass;
}

// 0x4BE6C0
void Subscription::Format_Text(Wstring &text)
{
	char buffer[128]; // NAME 2 builder
	sprintf(buffer, "S%s`%d`%s`%s`%s", Name.get(), Type,
		Modules.length() ? Modules.get() : " ",
		Files.length() ? Files.get() : " ",
		Prefix.length() ? Prefix.get() : " ");
	text.set(buffer);
}

// 0x4BE7A0
bit8 Subscription::Parse(Wstring &text)  // NAME 3 agree qwen+sonnet [text 2]
{
	Wstring type;

	if (text.get(0) != 'S') {
		return FALSE;
	}
	int pos = text.getToken(1, "`", Name);
	if (pos == -1) {
		return FALSE;
	}
	pos = text.getToken(pos, "`", type);
	if (pos == -1) {
		return FALSE;
	}
	pos = text.getToken(pos, "`", Modules);
	if (pos == -1) {
		return FALSE;
	}
	pos = text.getToken(pos, "`", Files);
	if (pos == -1) {
		return FALSE;
	}
	pos = text.getToken(pos, "`", Prefix);
	if (pos == -1) {
		return FALSE;
	}
	Type = atol(type.get());
	return TRUE;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4BDFE0-0x4BE91F (0x4BE9D0 is avatar_desc.cpp's, after that object's initialisers). The client's text ('S' then '`'-separated name, type, modules,
**	files, prefix: 0x4BE7A0) and the ini form (0x4BE0F0 / 0x4BE1E0, no callers) give the fields'
**	keys: Name, Type, Modules, Files, Prefix.
*/
