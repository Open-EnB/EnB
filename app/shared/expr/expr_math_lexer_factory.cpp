// Earth & Beyond client (reconstruction): app\shared\expr\expr_math_lexer_factory.cpp. Notes at the end of the file.
#include "expr_math_lexer_factory.h"
#include "expr_lexer_impl.h"
#include "expr_lexer_match_list.h"
#include "expr_lexer_matchers.h"
#include "..\g_assert.h"


// @0x4D0230
void ExprMathLexerFactoryClass::Add_Operators(unsigned int flags, ExprLexerImpl *lexer)
{
	FAIL_IF(!lexer) return;

	ExprLexerMatchList *ops = new ExprLexerMatchList;	// NAME 3 [ops]
	if (flags & 8) {
		ops->Add_Tokens("! || &&");
	}
	if (flags & 2) {
		ops->Add_Tokens("< > <= >= == !=");
	}
	if (flags & 0x10) {
		ops->Add_Tokens("min max abs sqrt");
	}
	if (flags & 4) {
		ops->Add_Tokens("| ^ & ~ >> <<");
	}
	if (flags & 1) {
		ops->Add_Tokens("+ - * / % div");
	}
	lexer->Add_Match(ExprLexerToken::TYPE_OPERATOR, ops);
}


// @0x4D0360
ExprLexer *ExprMathLexerFactoryClass::Create(unsigned int flags, int number_flags, int name_flags)
{
	ExprLexerImpl *lexer = new ExprLexerImpl;
	Add_Operators(flags, lexer);
	lexer->Add_Match(ExprLexerToken::TYPE_PARENTHESIS, new ExprLexerMatchList("( )"));
	lexer->Add_Match(ExprLexerToken::TYPE_NAME, new ExprLexerMatchName(name_flags));
	lexer->Add_Match(ExprLexerToken::TYPE_NUMBER, new ExprLexerMatchNumber(number_flags));
	lexer->Add_Match(ExprLexerToken::TYPE_SPACE, new ExprLexerMatchSpace);
	return lexer;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4D0230-0x4D052F by the FAIL_IF (line 12) and the vtable 0xAEC0D4: Add_Operators 0x4D0230,
**	Create 0x4D0360, and the white-space matcher's COMDAT destructors 0x4D04E0 / 0x4D0510. Callers: 0x4C7BE0
**	(expr_math_float.cpp: flags, 2, 0) and 0x4CBB30.
*/
