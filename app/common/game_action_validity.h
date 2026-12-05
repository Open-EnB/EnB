// Earth & Beyond client (reconstruction): the object at client 0x83C870 (INTERIM file name, see game_action_validity.cpp's notes).
#ifndef __GAME_ACTION_VALIDITY_H
#define __GAME_ACTION_VALIDITY_H

#include <string>

// NAME 5: the client's Get_Type_Name string 'GameActionValidityBitFlag' (KVPair vtable 0xB019BC, 0x707E80, Type_Name 0x83D270), leaf vtable 0xB018F4
// (one declaration of the type and its converters, game_action_validity.cpp's; aux_roots_types.h held a copy)
enum GameActionValidityBitFlag { UNKNOWN_B018F4_0 };	// vtable 0xB018F4, 4 bytes  // NAME 5 string [UNKNOWN_B018F4_0 1 neutral]: the client's Get_Type_Name string; the constant is a filler (no value name in the client)
const char *Type_Name(GameActionValidityBitFlag value);	// 0x83D270 ('GameActionValidityBitFlag')  // NAME 2 builder [value 1 neutral]: as strconv_lib.h's overloads
bool String_To_Value(const char *text, GameActionValidityBitFlag *value);	// 0x83D290  // NAME 2 builder [text 2 builder, value 1 neutral]: as strconv_lib.h's overloads
char *Value_To_String(char *buf, int size, GameActionValidityBitFlag value);	// 0x83D490  // NAME 2 builder [buf 2 builder, size 2 builder, value 1 neutral]: as strconv_lib.h's overloads

// A game action's validity: the GameActionValidityBitFlag bits that stop it (0 when it is valid) and the
// first reason given (0x14 bytes; its members are out of line and the client calls none of them)
class GameActionValidity  // NAME 5 thunk probable; was GameActionValidityClass: 2 of 3 slots land, chance 9.9e-05 (FS 2026-12-04)
{
public:
	GameActionValidity();	// 0x83C870	// NAME 3 agree qwen+sonnet
	GameActionValidity(unsigned int flags, const std::string &reason);	// 0x83C8A0  // NAME 1 [flags, reason]: what they hold
	~GameActionValidity();	// 0x83CE30  // NAME 5 thunk probable

	bool Is_Valid() const { return(Flags == 0); }	// NAME 1: what it tests

	GameActionValidity &operator|=(const GameActionValidity &other);	// 0x83CA30  // NAME 2 builder [other 2]

	unsigned int Flags;		// +0x00 (GameActionValidityBitFlag bits)  // NAME 1: what it holds
	std::string Reason;		// +0x04  // NAME 1: what it holds
};

GameActionValidity operator|(const GameActionValidity &a, const GameActionValidity &b);	// 0x83CC00  // NAME 2 builder

#endif
