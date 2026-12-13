// Earth & Beyond client (reconstruction): app\shared\expr\expr_math_token.cpp Notes at the end of the file. PLACEMENT: provisional (D137): interim name; a __FILE__ or assert of the object would name it.
#include "expr_math_lexer.h"


const char *ExprLexerToken::EmptyString = "";


// @0x4C7620
ExprLexerToken::ExprLexerToken() :
	Type(TYPE_INVALID),
	Text(EmptyString)
{
}


// @0x4C7740
ExprLexerToken::ExprLexerToken(int type, const char *text) :
	Type(type),
	Text(text)
{
}


// @0x4C7850
ExprLexerToken::ExprLexerToken(int type, const std::string &text) :
	Type(type),
	Text(text)
{
}


// @0x4C79E0
bool ExprLexerToken::Is_Valid() const
{
	return Type != TYPE_INVALID && Text != EmptyString;
}


// @0x4C7A60
bool ExprLexerToken::operator==(const ExprLexerToken &other) const
{
	return Type == other.Type && Text == other.Text;
}


// @0x4C7AE0
bool ExprLexerToken::operator!=(const ExprLexerToken &other) const
{
	return !(*this == other);
}


/*
**	Reconstruction notes
**
**	client.exe 0x4C7620-0x4C7B4F: no __FILE__, no assert; after expr_lexer_match_list.cpp's COMDATs and before
**	expr_math_float.cpp (0x4C7BE0, line 25), its one global 0xB7459C (a pointer to "") just before that file's
**	strings. The file name is interim (D137). The token's three constructors, Is_Valid and the two compares.
*/
