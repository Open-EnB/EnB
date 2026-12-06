// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Interim placement (D137): the token, the lexer interface (vtable 0xAEBB00) and the interface of the
**	lexer's matchers (vtable 0xAEBB30). The client names no header for them; the lexer's files are
**	expr_lexer_impl.cpp (ExprLexerImpl), expr_lexer_match_list.cpp and expr_math_lexer_factory.cpp.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __EXPR_MATH_LEXER_H	// NAME 2 builder [expr_math_lexer.h]: interim header, named after expr_math_lexer_factory.cpp
#define __EXPR_MATH_LEXER_H

#include <string>

class ExprLexerToken  // NAME 5: thunk order A, binary.md 5.11; NAME 2 builder [ExprLexerToken]: 0x14 bytes, a type and its text
{
public:
	// The math lexer's and parser's token types: the values are the client's (stored and tested in its code), the enum and its grouping ours.
	enum TokenType	// NAME 2 builder [TokenType]: the values of Type
	{
		TYPE_INVALID = -1,			// NAME 2 builder: the default token's (0x4C7620), tested by Is_Valid
		TYPE_SPACE = 0,				// NAME 2 builder: ExprLexerMatchSpace's, skipped by the parser's Peek
		TYPE_NAME = 1,				// NAME 2 builder: ExprLexerMatchName's, a variable
		TYPE_NUMBER = 2,			// NAME 2 builder: ExprLexerMatchNumber's, a constant
		TYPE_PARENTHESIS = 3,		// NAME 2 builder: the matcher list "( )"
		TYPE_OPERATOR = 4,			// NAME 2 builder: the operators' matcher list
		TYPE_DELIMITED_NAME = 5		// NAME 2 builder: a variable whose first and last characters are dropped (0x4D07E0, the builder's Visit_Leaf); no lexer in the client makes one
	};

	ExprLexerToken();										// 0x4C7620: type -1, the text from a global
	ExprLexerToken(int type, const char *text);				// 0x4C7740
	ExprLexerToken(int type, const std::string &text);		// 0x4C7850

	bool Is_Valid() const;		// 0x4C79E0  // NAME 3 agree qwen+sonnet: type != -1 and the text differs from EmptyString
	bool operator==(const ExprLexerToken &other) const;	// 0x4C7A60
	bool operator!=(const ExprLexerToken &other) const;	// 0x4C7AE0

	static const char *EmptyString;	// 0xB7459C ("")  // NAME 3 agree qwen+sonnet; was Invalid_Text: the default token's text

	int Type;					// NAME 2 builder [Type]: a TokenType in the math lexer
	std::string Text;			// NAME 3 [Text]
};

// The lexer's interface: 4 bytes, vtable 0xAEBB00 (destructor 0x4C4AE0, six pure slots).
class ExprLexer  // NAME 5: thunk order A, binary.md 5.11; NAME 3 [ExprLexer]
{
public:
	virtual ~ExprLexer() {}
	virtual ExprLexerToken Get_Token() const = 0;	// +4  // NAME 3 [Get_Token]
	virtual bool Has_Token() const = 0;					// +8  // NAME 2 builder [Has_Token]: the current token is valid
	virtual bool Is_Error() = 0;					// +0xC	// NAME 5 thunk probable; was Has_Error: override of the slot the rows name (0x412553); no valid token, text left
	virtual void Next() = 0;						// +0x10  // NAME 3 [Next]
	virtual void Set_Source(const char *source) = 0;	// +0x14  // NAME 3 agree qwen+sonnet: 'source' from the assert
	virtual void Reset() = 0;						// +0x18  // NAME 2 builder [Reset]: back to the source's start
};

#include "expr_lexer_match.h"	// ExprLexerMatchClass

#endif
