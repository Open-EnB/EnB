// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\expr\expr_math_builder.h (the client's __FILE__ of
**	the G_ASSERT 'factory', line 51).
**
**	Builds an evaluation tree (expr_math_eval_impl.h) from an expression: the lexer and parser make
**	the syntax tree, a visitor turns each node into an evaluation node through a factory (the
**	value type's operators), folding constant subtrees. Only 'factory' is the client's name.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __EXPR_MATH_BUILDER_H
#define __EXPR_MATH_BUILDER_H

#include <string>
#include <vector>
#include "expr_math_eval_impl.h"
#include "expr_math_lexer.h"
#include "expr_math_parser.h"
#include "expr_math_tree.h"

// Creates the evaluation nodes (vtable 0xAEBBE0 for float's factory).
template <class T>
class ExprMathEvalFactoryClass	// NAME 3 [ExprMathEvalFactoryClass]
{
public:
	typedef RefCountPtr<ExprMathEvalClass<T> > PtrType;
	virtual PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right) = 0;	// NAME 3 [Create_Binary]
	virtual PtrType Create_Unary(const std::string &name, const PtrType &child) = 0;						// NAME 3 [Create_Unary]
	virtual PtrType Create_Constant(const std::string &text) = 0;											// NAME 3 [Create_Constant]
	virtual PtrType Create_Variable(const std::string &name) = 0;											// NAME 3 [Create_Variable]
};

// Turns a syntax tree into an evaluation tree; vtable 0xAEBDD4 (float).
template <class T>
class ExprMathBuildVisitorClass : public ExprMathTreeVisitorClass	// NAME 3 [ExprMathBuildVisitorClass]
{
public:
	typedef RefCountPtr<ExprMathEvalClass<T> > PtrType;

	ExprMathBuildVisitorClass(ExprMathEvalFactoryClass<T> *factory) : m_factory(factory)
	{




		G_ASSERT(factory);
	}

	virtual void Visit_Unary(ExprMathTreeUnary *node);  // NAME 3 [Visit_Unary, node]: visitor method















	// NOT EXACT: 0x4CB260 (float), 0x4CFB00 (int): shape (residue 43 int / 46 float, child visits nested): the client keeps a failure-1 copy after the left test that the right test jumps to and that jumps into failure 3's tail (its own epilogue), and calls ExprMathEvalClass's ctor and left's ~RefCountPtr at the end; ours sends both child failures to the end and inlines those two. DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
	virtual void Visit_Binary(ExprMathTreeBinary *node);  // NAME 3 [Visit_Binary, node]: visitor method





















	virtual void Visit_Leaf(ExprMathTreeNode *node);  // NAME 3 [Visit_Leaf, node]: visitor method















	const PtrType &Get_Result() const { return m_result; }	// NAME 3 [Get_Result]

protected:
	ExprMathEvalFactoryClass<T> *m_factory;	// NAME 3 [m_factory]
	PtrType m_result;						// NAME 3 [m_result]
};

// The lexer, parser and factory an expression is built with.
template <class T>
class ExprMathBuilderClass	// NAME 3 [ExprMathBuilderClass]
{
public:
	typedef RefCountPtr<ExprMathEvalClass<T> > PtrType;

	ExprMathBuilderClass(ExprLexer *lexer, ExprMathParser *parser, ExprMathEvalFactoryClass<T> *factory) :
		m_lexer(lexer), m_parser(parser), m_factory(factory) {}

	PtrType Build(const char *source, std::vector<std::string> *names);  // NAME 3 [Build, source, names]: builder entry

























protected:
	ExprLexer *m_lexer;				// NAME 3 [m_lexer]
	ExprMathParser *m_parser;				// NAME 3 [m_parser]
	ExprMathEvalFactoryClass<T> *m_factory;		// NAME 3 [m_factory]
};

template <class T>
void ExprMathBuildVisitorClass<T>::Visit_Unary(ExprMathTreeUnary *node)  // NAME 3 [Visit_Unary, node]: out-of-class order
{
	PtrType child;  // NAME 2 builder: child eval
	node->Get_Child()->Accept(this);
	if (m_result == NULL) {
		return;
	}
	child = m_result;
	m_result = m_factory->Create_Unary(std::string(node->Get_Token().Text.c_str()), child);
	if (m_result == NULL) {
		return;
	}
	if (m_result->Is_Constant()) {
		m_result = Create_NEW((ExprMathEvalClass<T> *)new ExprMathConstantClass<T>(m_result->Evaluate(NULL)));
	}
}

template <class T>
void ExprMathBuildVisitorClass<T>::Visit_Binary(ExprMathTreeBinary *node)  // NAME 3 [Visit_Binary, node]: out-of-class order
{
	PtrType left;  // NAME 2 builder: left eval
	PtrType right;  // NAME 2 builder: right eval
	node->Get_Left()->Accept(this);
	if (m_result != NULL) {
		left = m_result;
		node->Get_Right()->Accept(this);
		if (m_result != NULL) {
			right = m_result;
			const ExprLexerToken &token = node->Get_Token();  // NAME 2 builder: operator token
			m_result = m_factory->Create_Binary(token.Text.c_str(), left, right);
			if (m_result == NULL) {
				return;
			}
			if (m_result->Is_Constant()) {
				m_result = Create_NEW((ExprMathEvalClass<T> *)new ExprMathConstantClass<T>(m_result->Evaluate(NULL)));
			}
		}
	}
}



template <class T>
void ExprMathBuildVisitorClass<T>::Visit_Leaf(ExprMathTreeNode *node)  // NAME 3 [Visit_Leaf, node]: out-of-class order
{
	const ExprLexerToken &token = node->Get_Token();  // NAME 2 builder: leaf token
	switch (token.Type) {
		case ExprLexerToken::TYPE_NUMBER:
			m_result = m_factory->Create_Constant(token.Text);
			break;
		case ExprLexerToken::TYPE_NAME:
			m_result = m_factory->Create_Variable(token.Text);
			break;
		case ExprLexerToken::TYPE_DELIMITED_NAME:
			m_result = m_factory->Create_Variable(token.Text.substr(1, token.Text.size() - 2));
			break;
	}
}

template <class T>
typename ExprMathBuilderClass<T>::PtrType ExprMathBuilderClass<T>::Build(const char *source, std::vector<std::string> *names)  // NAME 3 [Build, source, names]: out-of-class order
{
	m_lexer->Set_Source(source);
	ExprMathTreeNode *tree = m_parser->Parse(m_lexer);  // NAME 2 builder: parsed tree
	if (tree == NULL) {
		return NULL;
	}
	if (m_lexer->Is_Error() || m_lexer->Has_Token()) {
		delete tree;
		return NULL;
	}
	ExprMathBuildVisitorClass<T> visitor(m_factory);  // NAME 2 builder: tree visitor
	tree->Accept(&visitor);
	if (names != NULL) {
		ExprMathTokenCollectorClass collector(ExprLexerToken::TYPE_NAME);	// NAME 2 builder: the tree's variable names
		tree->Accept(&collector);
		int count = collector.m_tokens.size();  // NAME 2 builder: collected count
		for (int i = 0; i < count; i++) {  // NAME 2 builder: loop index
			names->push_back(collector.m_tokens[i].Text);
		}
	}
	delete tree;
	return visitor.Get_Result();
}

#endif
// NOT EXACT 0x4CFB00: ExprMathBuildVisitorClass<int>::Visit_Binary, the instance of the template above (as 0x4CB260)
