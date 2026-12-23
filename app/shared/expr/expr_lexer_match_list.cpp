// Earth & Beyond client (reconstruction): app\shared\expr\expr_lexer_match_list.cpp. Notes at the end of the file.
#include <string.h>
#include <stdlib.h>
#include <vector>
#include "expr_lexer_match_list.h"
#include "..\g_assert.h"

// @0x4C5930
ExprLexerMatchList::ExprLexerMatchList() :
	Begin(NULL)
{
	Begin = new ExprLexerMatchList::Node;
	G_ASSERT(Begin);
}


// @0x4C5C20
ExprLexerMatchList::ExprLexerMatchList(const char *tokens) :
	Begin(NULL)
{
	Begin = new ExprLexerMatchList::Node;
	G_ASSERT(Begin);
	Add_Tokens(tokens);
}


// @0x4C5EC0
ExprLexerMatchList::~ExprLexerMatchList()
{
	delete Begin;
	Begin = NULL;
}


// @0x4C6160
void ExprLexerMatchList::Add_Tokens(const char *tokens)  // NAME 5 thunk probable [tokens 2]
{
	FAIL_IF(!tokens) return;

	char *copy = strdup(tokens);
	std::vector<char *> list;
	char *token = strtok(copy, " ");
	while (token != NULL) {
		list.push_back(token);
		token = strtok(NULL, " ");
	}
	int count = list.size();
	for (int i = 0; i < count; i++) {
		Add_Token(list[i]);
	}
	free(copy);
}











// @0x4C62C0
void ExprLexerMatchList::Add_Token(const char *token)
{
	FAIL_IF(!token) return;

	ExprLexerMatchList::Node *node = Begin;  // NAME 2 builder
	for (char c = *token; c != '\0'; c = *++token) {
		if (node->Children[c] == NULL) {
			ExprLexerMatchList::Node *child = new ExprLexerMatchList::Node;  // NAME 2 builder
			node->Children[c] = child;
			node = child;
		} else {
			node = node->Children[c];
		}
	}
	node->Terminal = true;
}












// @0x4C6530
int ExprLexerMatchList::Match(const char *text) const
{
	int best = 0;
	int len = 0;
	ExprLexerMatchList::Node *node = Begin;  // NAME 2 builder
	for (;;) {
		if (node->Terminal) {
			best = len;
		}
		std::hash_map<char, ExprLexerMatchList::Node *>::iterator it = node->Children.find(*text);  // NAME 2 builder
		if (it == node->Children.end()) {
			return best;
		}
		node = (*it).second;
		FAIL_IF(!node) return best;
		text++;
		len++;
	}
}

ExprLexerMatchList::Node::~Node()  // NAME 3 [~Node, Node]: dtor order
{
	for (std::hash_map<char, ExprLexerMatchList::Node *>::iterator it = Children.begin(); it != Children.end(); ++it) {  // NAME 2 builder: map iterator
		delete (*it).second;
	}
	Children.clear();
}


/*
**	Reconstruction notes
**
**	client.exe 0x4C5930-0x4C761F by the asserts (G_ASSERT lines 13 22, FAIL_IF 38 67 108) and the vtable
**	0xAEBBD0: the two constructors 0x4C5930 / 0x4C5C20 (the node's hash_map of 100 buckets inlined), the
**	destructors 0x4C5BF0 / 0x4C5EC0, Add 0x4C6160, Add_Token 0x4C62C0, Match 0x4C6530; then the COMDATs this
**	object places: the node's destructors 0x4C6130 / 0x4C65D0 and the SGI hashtable and vector instances up to
**	0x4C75F0 (lower_bound's distance / advance). Add collects strtok's pieces with push_back (an explicit
**	insert(end(), 1, x) inlines the insert the client calls); Add_Token keys on a char local advanced in the
**	for header (`*token` re-read as the key caches 0 in ebx instead of the character in bl).
*/
