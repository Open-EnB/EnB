// Earth & Beyond client (reconstruction): app\shared\expr\expr_math_parser_impl.cpp. Notes at the end of the file.
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include "expr_math_parser_impl.h"
#include "expr_math_tree.h"
#include "..\g_assert.h"



// @0x4D0AC0
// Appends a precedence level holding the space-separated operators ops.
void ExprMathParserImplClass::Add_Group(int type, const char *ops)
{
	FAIL_IF(!ops) return;

	m_groups.resize(m_groups.size() + 1);
	OperatorGroupStruct &group = m_groups.back();
	group.Type = type;

	char *buf = strdup(ops);
	char *token = strtok(buf, " ");
	while (token) {
		group.Ops.push_back(std::string(token));
		token = strtok(NULL, " ");
	}
	free(buf);
}


// @0x4D0DF0
// Adds the operators ops to the first group of the given type that holds similar.
// Byte-exact per the app ledger (was not exact while the loop latch reloaded it / &it->Ops in the other order)

// DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
void ExprMathParserImplClass::Add_Similar(int type, const char *ops, const char *similar)
{
	FAIL_IF(!ops) return;
	FAIL_IF(!similar) return;

	for (OperatorGroupVector::iterator it = m_groups.begin(); it != m_groups.end(); ++it) {	// NAME 2 builder [it]: group at this precedence level
		if (it->Type == type) {
			OperatorVector &list = it->Ops;	// NAME 2 builder: operators in this group
			OperatorVector::iterator op = std::find(list.begin(), list.end(), similar);	// NAME 2 builder [op]: position of similar
			if (op != list.end()) {
				char *buf = strdup(ops);
				char *token = strtok(buf, " ");
				while (token) {
					list.push_back(std::string(token));
					token = strtok(NULL, " ");
				}
				free(buf);
				return;
			}
		}
	}
}













// @0x4D10A0
ExprMathTreeNode *ExprMathParserImplClass::Parse(ExprLexer *lex)
{
	FAIL_IF(!lex) return NULL;
	return Parse_Level(lex, 0);
}


// @0x4D10E0
// Parses one level; the level past the last group: a parenthesised expression or a primary.
// The token's NULL exits share one return written first (client: _Tidy called there, inline at ")" and Primary); the guard's return after the token block.
ExprMathTreeNode *ExprMathParserImplClass::Parse_Level(ExprLexer *lex, int level)
{
	G_ASSERT(level <= (int)m_groups.size());
	if (level > (int)m_groups.size()) {
		goto null_out;
	}
	if (level == (int)m_groups.size()) {
		ExprLexerToken token = Peek(lex);
		if (!token.Is_Valid()) {
fail:
			return NULL;
		}
		if (token.Text == "(") {
			lex->Next();
			ExprMathTreeNode *tree = Parse_Level(lex, 0);	// NAME 2 builder: the parenthesised subtree
			if (!tree) {
				goto fail;
			}
			token = Peek(lex);
			if (token.Is_Valid() && token.Text == ")") {
				lex->Next();
				return tree;
			}
			delete tree;
			goto fail;
		}
		return Parse_Primary(lex);
	}
	if (0) {
null_out:
		return NULL;
	}
	if (m_groups[level].Type == GROUP_PREFIX) {
		return Parse_Unary(lex, level);
	}
	return Parse_Binary(lex, level);
}


// @0x4D13E0
ExprMathTreeNode *ExprMathParserImplClass::Parse_Unary(ExprLexer *lex, int level)
{
	if (Is_Operator(Peek(lex), level)) {
		ExprLexerToken op = lex->Get_Token();
		lex->Next();
		ExprMathTreeNode *operand = Parse_Level(lex, level);
		if (!operand) {
			return NULL;
		}
		return new ExprMathTreeUnary(op, operand);
	}
	return Parse_Level(lex, level + 1);
}


// @0x4D1600
ExprMathTreeNode *ExprMathParserImplClass::Parse_Binary(ExprLexer *lex, int level)
{
	ExprMathTreeNode *left = Parse_Level(lex, level + 1);
	if (!left) {
		return NULL;
	}
	while (Is_Operator(Peek(lex), level)) {
		ExprLexerToken op = lex->Get_Token();
		lex->Next();
		ExprMathTreeNode *right = Parse_Level(lex, level + 1);
		if (!right) {
			delete left;
			return NULL;
		}
		left = new ExprMathTreeBinary(op, left, right);
	}
	return left;
}


// @0x4D18A0
ExprMathTreeNode *ExprMathParserImplClass::Parse_Primary(ExprLexer *lex)
{
	ExprLexerToken token = Peek(lex);
	if (token.Type == ExprLexerToken::TYPE_NUMBER || token.Type == ExprLexerToken::TYPE_NAME) {
		ExprMathTreeNode *leaf = new ExprMathTreeNode(token);
		lex->Next();
		return leaf;
	}
	return NULL;
}


// @0x4D19E0
bool ExprMathParserImplClass::Is_Operator(const ExprLexerToken &token, int level)
{
	if (!token.Is_Valid()) {
		return false;
	}
	if (token.Type != ExprLexerToken::TYPE_OPERATOR) {
		return false;
	}
	OperatorVector &ops = m_groups[level].Ops;	// NAME 2 builder: operators at this level
	return std::find(ops.begin(), ops.end(), token.Text) != ops.end();
}


// @0x4D1AC0
ExprLexerToken ExprMathParserImplClass::Peek(ExprLexer *lex)
{
	while (lex->Get_Token().Type == ExprLexerToken::TYPE_SPACE) {
		lex->Next();
	}
	return lex->Get_Token();
}



/*
**	Reconstruction notes
**
**	client.exe 0x4D0A20-0x4D2050 by the asserts (FAIL_IF lines 15, 38, 39, 74; G_ASSERT line 84) and
**	the calls: Add_Group 0x4D0AC0, Add_Similar 0x4D0DF0, Parse 0x4D10A0 (vtable slot 1), Parse_Level
**	0x4D10E0, Parse_Unary 0x4D13E0, Parse_Binary 0x4D1600, Parse_Primary 0x4D18A0, Is_Operator
**	0x4D19E0 (uncalled: inlined into Parse_Unary / Parse_Binary), Peek 0x4D1AC0; then this object's
**	template instances (vector<OperatorGroupStruct>::size 0x4D1B60, insert 0x4D1BA0, erase 0x4D1F90, the
**	OperatorGroupStruct _Construct 0x4D2050 and the vector<string> helpers after it). The parser built by
**	expr_math_parser_factory.cpp (0x4D0790) is a class of its own (vtable 0xAEC0E0: its destructor
**	0x4D0920, Parse, a Parse_Primary 0x4D07E0 that also takes token type 5), so ExprMathParserImplClass's
**	own vtable and Parse_Primary are unreferenced. The leaf node's constructor 0x4D2580 is called, not
**	inlined, so it is taken to open expr_math_tree.cpp's window.
*/
