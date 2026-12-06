// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Packets\gameedit\pkgeobj.h (the .cpp named by its asserts)
**
**	The packet classes of client 0x85F870-0x860D00 (opcode 30016, 30014, 30015, 30009, 30010, 30012; 30011 and 30013, not in the switch).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGEOBJ_H  // NAME 2 d24 [pkgeobj.h]: the header of the client's gameedit\pkgeobj.cpp
#define PKGEOBJ_H

#include "..\pk.h"
#include "matrix3d.h"

// opcode 30016 (0x7540, ?): vtable 0xB09008, constructor 0x85F8F0, 0x18 bytes
class GameEditorCreateFinalPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorCreateFinalPacketClass(char *data, int size);	// 0x85F870 (Data is the caller's, not copied)
	GameEditorCreateFinalPacketClass(PacketClass *raw);	// 0x85F8F0
	virtual ~GameEditorCreateFinalPacketClass();	// +0x00 0x85F9D0 / 0x85F8C0
	virtual PacketClass *Encode();	// +0x04 0x85FA10  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8681C0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x85FAE0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85FB00  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Size;	// +0x0C (4 bytes as they are)  // NAME 2: what it holds
	char *Data;	// +0x10 (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data'
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30014 (0x753E, ?): vtable 0xB09038, constructor 0x85FBB0, 0x18 bytes
class GameEditorCreateEmptyPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorCreateEmptyPacketClass(char *data, int size);	// 0x85FB30 (Data is the caller's, not copied)
	GameEditorCreateEmptyPacketClass(PacketClass *raw);	// 0x85FBB0
	virtual ~GameEditorCreateEmptyPacketClass();	// +0x00 0x85FC90 / 0x85FB80
	virtual PacketClass *Encode();	// +0x04 0x85FCD0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8681F0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x85FDA0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85FDC0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Size;	// +0x0C (4 bytes as they are)  // NAME 2: what it holds
	char *Data;	// +0x10 (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data'
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30015 (0x753F, ?): vtable 0xB09068, constructor 0x85FE60, 0xC bytes
class GameEditorCreateCancelPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorCreateCancelPacketClass();	// 0x85FDF0
	GameEditorCreateCancelPacketClass(PacketClass *raw);	// 0x85FE60
	virtual ~GameEditorCreateCancelPacketClass();	// 0x85FEA0 (pkgeobj.obj emits it after the packet constructor)  // NAME 5 thunk A: the class's name
	virtual PacketClass *Encode();	// +0x04 0x85FEC0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868220 (clientstub.cpp l.134)
	virtual int Get_Data_Size();	// +0x0C 0x85FF50
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x85FF70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

};

// opcode 30009 (0x7539, ?): vtable 0xB09098, constructor 0x860030, 0x10 bytes
class GameEditorDeletePacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorDeletePacketClass(int game_id);	// 0x85FFA0
	GameEditorDeletePacketClass(PacketClass *raw);	// 0x860030
	virtual PacketClass *Encode();	// +0x04 0x8600C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868250 (clientstub.cpp l.137)
	virtual int Get_Data_Size();	// +0x0C 0x860180
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8601A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
};

// opcode 30010 (0x753A, ?): vtable 0xB090C8, constructor 0x8602C0, 0x40 bytes
class GameEditorMovePacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorMovePacketClass(int game_id, const Matrix3D &transform);	// 0x8601D0  // NAME 3 agree qwen+sonnet [transform]: what it is
	GameEditorMovePacketClass(PacketClass *raw);	// 0x8602C0
	virtual PacketClass *Encode();	// +0x04 0x860360  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868280 (clientstub.cpp l.140)
	virtual int Get_Data_Size();	// +0x0C 0x860430
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x860450  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	Matrix3D Transform;	// +0x10 (sent as its 48 bytes; the value constructor copies it through Matrix3D's copy constructor)  // NAME 3 agree qwen+sonnet: GameEditorMove's new transform
};

// 0x753B (30011, not in the packet switch: sent only): vtable 0xB090F8, constructor 0x860500, 0x18 bytes
class GameEditorTemplateCategoriesPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorTemplateCategoriesPacketClass(char *data, int size);	// 0x860480 (Data is the caller's, not copied)
	GameEditorTemplateCategoriesPacketClass(PacketClass *raw);	// 0x860500
	virtual ~GameEditorTemplateCategoriesPacketClass();	// +0x00 0x8605E0 / 0x8604D0
	virtual PacketClass *Encode();	// +0x04 0x860620  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x860740
	virtual int Get_Data_Size();	// +0x0C 0x8606F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x860710  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	char *Data;	// +0x0C (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data'
	int Size;	// +0x10 (4 bytes as they are)  // NAME 2: what it holds
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30012 (0x753C, ?): vtable 0xB09128, constructor 0x8607E0, 0x18 bytes
class GameEditorRequestTemplateListPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorRequestTemplateListPacketClass(char *data, int size);	// 0x860760 (Data is the caller's, not copied)
	GameEditorRequestTemplateListPacketClass(PacketClass *raw);	// 0x8607E0
	virtual ~GameEditorRequestTemplateListPacketClass();	// +0x00 0x8608C0 / 0x8607B0
	virtual PacketClass *Encode();	// +0x04 0x860900  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8682B0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8609D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8609F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Size;	// +0x0C (4 bytes as they are)  // NAME 2: what it holds
	char *Data;	// +0x10 (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data'
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// 0x753D (30013, not in the packet switch: sent only): vtable 0xB09158, constructor 0x860AA0, 0x18 bytes
class GameEditorTemplateListPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorTemplateListPacketClass(char *data, int size);	// 0x860A20 (Data is the caller's, not copied)
	GameEditorTemplateListPacketClass(PacketClass *raw);	// 0x860AA0
	virtual ~GameEditorTemplateListPacketClass();	// +0x00 0x860B80 / 0x860A70
	virtual PacketClass *Encode();	// +0x04 0x860BC0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x860CE0
	virtual int Get_Data_Size();	// +0x0C 0x860C90
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x860CB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	char *Data;	// +0x0C (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data'
	int Size;	// +0x10 (4 bytes as they are)  // NAME 2: what it holds
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

#endif
