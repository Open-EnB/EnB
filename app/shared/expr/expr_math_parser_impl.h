// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\expr\expr_math_parser_impl.h (name assumed from
**	expr_math_parser_impl.cpp, whose __FILE__ is 'e:\build\beta\G\app\shared\expr\expr_math_parser_impl.cpp')
**
**	A precedence-climbing parser: m_groups holds one operator group per precedence level (Type 0
**	prefix operators, otherwise left-associative binary operators), lowest first; the level past
**	the last group parses a parenthesised expression or a primary. The asserts name m_groups and
**	the arguments ops, similar, lex and level; the rest are D10 / D24 names.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __EXPR_MATH_PARSER_IMPL_H	// NAME 2 d24 [expr_math_parser_impl.h]: header name assumed from the client's expr_math_parser_impl.cpp
#define __EXPR_MATH_PARSER_IMPL_H

#include <string>
#include <vector>
#include "expr_math_parser.h"
#include "expr_math_lexer.h"

class ExprMathParserImplClass : public ExprMathParser	// NAME 3 agree qwen+sonnet: from the file name
{
public:
	enum GroupType	// NAME 2 builder [GroupType]: the values of OperatorGroupStruct::Type; the enum is ours
	{
		GROUP_PREFIX = 0,	// NAME 2 builder: Parse_Level (0x4D10E0) hands the level to Parse_Unary
		GROUP_BINARY = 1	// NAME 2 builder: to Parse_Binary; the factory (0x4D0560) adds no other value
	};

	typedef std::vector<std::string> OperatorVector;	// NAME 2 builder: operators at one precedence level (0x4D0DF0, 0x4D19E0)

	struct OperatorGroupStruct	// NAME 3 agree qwen+sonnet; was GroupStruct: 0x14 bytes, one precedence level
	{
		int Type;							// NAME 2 builder [Type]: a GroupType
		OperatorVector Ops;				// NAME 2 builder [Ops]: from the argument 'ops'
	};

	typedef std::vector<OperatorGroupStruct> OperatorGroupVector;	// NAME 2 builder: the groups walked by 0x4D0DF0

	void Add_Group(int type, const char *ops);							// 0x4D0AC0  // NAME 3 [Add_Group]
	void Add_Similar(int type, const char *ops, const char *similar);	// 0x4D0DF0  // NAME 3 [Add_Similar]

	virtual ExprMathTreeNode *Parse(ExprLexer *lex);			// 0x4D10A0
	virtual ExprMathTreeNode *Parse_Primary(ExprLexer *lex);	// 0x4D18A0  // NAME 3 [Parse_Primary]

protected:
	ExprMathTreeNode *Parse_Level(ExprLexer *lex, int level);	// 0x4D10E0  // NAME 3 [Parse_Level]
	ExprMathTreeNode *Parse_Unary(ExprLexer *lex, int level);	// 0x4D13E0  // NAME 3 [Parse_Unary]
	ExprMathTreeNode *Parse_Binary(ExprLexer *lex, int level);	// 0x4D1600  // NAME 3 [Parse_Binary]
	bool Is_Operator(const ExprLexerToken &token, int level);		// 0x4D19E0  // NAME 3 [Is_Operator]
	ExprLexerToken Peek(ExprLexer *lex);					// 0x4D1AC0  // NAME 2 builder [Peek]: skips type-0 tokens

	OperatorGroupVector m_groups;	// NAME 2 builder: the operator groups in precedence order
};

#endif
