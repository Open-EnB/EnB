// Earth & Beyond client (reconstruction): E&B's message server (message.h). Notes at the end of the file.
#include "message.h"
#include <string.h>
#include <time.h>
#include "..\..\libs\wwonline\wnet\tcpmgr.h"
#include "..\..\libs\wwonline\wnet\tcpcon.h"
#include <string>
// PLACEMENT: provisional (D137): see message.h; its own object because the reporters
// (message.cpp) call 0x4BCD10 instead of inlining it

// 0x4BCA80
MessageServerProtocolClass::MessageServerProtocolClass() :
	TCPManager(NULL),
	Unknown1C(0),
	UseLock(false)
{
	TCPManager = new TCPMgr;
}

// 0x4BCB50
MessageServerProtocolClass::~MessageServerProtocolClass()
{
	delete TCPManager;
}

// 0x4BCCB0
void MessageServerProtocolClass::Unknown_4BCCB0()
{
	for (uint16 port = 9999; port <= 10009; port++) {
		if (TCPManager->addListener(0, port, FALSE) == TRUE) {
			return;
		}
	}
}

// 0x4BCCF0
void MessageServerProtocolClass::Set_Thread_Safe(bool value)
{
	UseLock = value;
}

// 0x4BCD10
int MessageServerProtocolClass::Get_Client_Count()
{
	return Clients.length();
}



// 0x4BCD30
void MessageServerProtocolClass::Unknown_4BCD30()
{
	TCPCon *con = NULL;
	MessageServerProtocolEntryStruct *client;
	MessageRecordClass *message;
	char buffer[256];
	int clients;
	int count;
	int i;
	int j;
	int n;
	time_t now = time(NULL);
	if (UseLock) {
		Lock.lock();
	}
	clients = Clients.length();
	if (now != Unknown1C) {
		Unknown1C = now;
		while (TCPManager->getIncomingConnection(&con, 0, 0)) {
			TCPManager->setBufferedWrites(con, TRUE);
			MessageServerProtocolEntryStruct entry;
			entry.Connection = con;
			Clients.addTail(entry);
		}
		clients = Clients.length();
		j = 0;
		for (i = 0; i < clients; i++) {
			if (!Clients.getPointer(&client, j)) {
				break;
			}
			for (n = client->Connection->read((uint8 *)buffer, 255, 0); n > 0; n = client->Connection->read((uint8 *)buffer, 255, 0)) {
				Subscription filter;  // NAME 2 builder
				buffer[n] = 0;
				if ((int)strlen(buffer) >= n) {
					client->Connection->unread((uint8 *)buffer, n);
					break;
				}
				Wstring text;
				text.set(buffer);
				if (filter.Parse(text)) {
					ArrayList<Subscription> &filters = client->Filters;  // NAME 2 builder
					if (filter.Type == 0xFFFFFF) {
						filters.clear();
						client->Mask = 0;
					} else {
						filters.addTail(filter);
						client->Mask |= filter.Type;
					}
				}
				client->Connection->unread((uint8 *)buffer + strlen(buffer) + 1, n - strlen(buffer) - 1);
			}
			if (n == 0) {
				TCPManager->setBufferedWrites(client->Connection, FALSE);
				client->Connection->close(TRUE);
				delete client->Connection;
				Clients.remove(j);
			} else {
				j++;
			}
		}
	}
	count = Messages.length();
	for (i = 0; i < count; i++) {
		Messages.getPointer(&message, i);
		Wstring text;
		message->To_String(text);
		for (j = 0; j < clients; j++) {
			Clients.getPointer(&client, j);
			if (Unknown_4BD3F0(client, message)) {
				client->Connection->write((uint8 *)text.get(), text.length() + 1, 0);
			}
		}
	}
	Messages.clear();
	TCPManager->pumpWriters();
	if (UseLock) {
		Lock.unlock();
	}
}

// 0x4BD3F0
bit8 MessageServerProtocolClass::Unknown_4BD3F0(MessageServerProtocolEntryStruct *client, MessageRecordClass *message)
{
	if (client != NULL && message != NULL) {
		int count = client->Filters.length();
		for (int i = 0; i < count; i++) {
			Subscription *filter;  // NAME 2 builder
			client->Filters.getPointer(&filter, i);
			if ((client->Mask & message->Level) != 0 && filter->Passes(message) == TRUE) {
				return(TRUE);
			}
		}
	}
	return(FALSE);
}

// 0x4BD470
void MessageServerProtocolClass::Add_Message(int level, Wstring &sender, Wstring &file, int line, int x, int y, Wstring &text)
{
	char *name = file.get();
	char *next;
	while ((next = strchr(name, '\\')) != NULL) {
		name = next + 1;
	}
	while ((next = strchr(name, '/')) != NULL) {
		name = next + 1;
	}
	MessageRecordClass message;
	message.Level = level;
	message.Sender = sender;
	message.File.set(name);
	message.Line = line;
	message.Text = text;
	message.Time = time(NULL);
	message.X = x;
	message.Y = y;
	if (UseLock) {
		Lock.lock();
	}
	Messages.addTail(message);
	if (UseLock) {
		Lock.unlock();
	}
}

/*
**	Reconstruction notes
**
**	client.exe 0x4BCA80-0x4BD470: the server's constructor, destructor, listener, 0x4BCD30 (once a second:
**	accept clients, read their filter lines (0xFFFFFF clears a client's filters), drop closed ones; then
**	send every queued message's text to the clients whose filters take it, and empty the queue) and two
**	unreferenced methods (0x4BD3F0 a client's filters against a message, 0x4BCD30 inlines it; 0x4BD470
**	another way in for a message, under the lock), with the ArrayList instances they use (0x4BD3A0-0x4BDEF0).
**
**	<string>: its guard initialiser 0x4BDFB0 ends the object (the client's .CRT$XCU table gives it to this
**	object, not message_filter's). It costs the destructor 0x4BCB50 no EH state now that ~TCPMgr is declared as
**	in EA's tcpmgr.h (no throw()): with <new>'s throw() operator delete and a throw() ~TCPMgr the whole
**	delete-expression is nothrow and VC6 drops the state 2 store around it (run 2026-12-02, N24).
*/
