// Earth & Beyond client (reconstruction): app\shared\expr\expr_math_int.cpp. Notes at the end of the file.
#include <stdlib.h>
#include "expr_math_int.h"
#include "expr_math_builder.h"
#include "expr_math_lexer_factory.h"
#include "expr_math_parser_factory.h"
#include "..\g_assert.h"

template void ExprMathBuildVisitorClass<int>::Visit_Binary(ExprMathTreeBinary *);  // 0x4CFB00  // NAME 2 builder: binary visitor
// @0x4CBAF0
RefCountPtr<ExprMathEval<int> > Expr_Math_Int(unsigned int flags, const char *s)  // NAME 2 builder
{
	return Expr_Math_Int(flags, s, NULL);
}




// @0x4CBB30
RefCountPtr<ExprMathEval<int> > Expr_Math_Int(unsigned int flags, const char *s, std::vector<std::string> *names)  // NAME 2 builder
{
	FAIL_IF(!s) return NULL;

	ExprLexer *lexer = ExprMathLexerFactoryClass::Create(flags, 1, 0);
	ExprMathParser *parser = ExprMathParserFactoryClass::Create(flags);
	ExprMathIntFactoryClass factory(flags);
	ExprMathBuilderClass<int> builder(lexer, parser, &factory);
	RefCountPtr<ExprMathEval<int> > result = builder.Build(s, names);  // NAME 2 builder
	delete lexer;
	delete parser;
	return result;
}


// x % y, the remainder. A class template: the client compiles its functions among the templates'
// (Evaluate 0x4CC6E0, deleting dtor 0x4CD980, dtor 0x4CDA60), not after the factory as float's
// ^ and % nodes are, and int's EvalBinary constructor (0x4CDB20) after the groups.
template <class T>
class ExprMathIntModuloClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathIntModuloClass]
{
public:
	ExprMathIntModuloClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) % m_right->Evaluate(context); }
};


// @0x4CBCA0
ExprMathIntFactoryClass::ExprMathIntFactoryClass(unsigned int flags) :
	m_flags(flags)
{
}



// @0x4CBCD0
ExprMathIntFactoryClass::PtrType ExprMathIntFactoryClass::Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
{
	if (name == "%") {
		return Create_NEW((ExprMathEval<int> *)new ExprMathIntModuloClass<int>(left, right));
	}
	PtrType result;
	if ((m_flags & 1) && (result = ExprMathArithmeticOpsClass<int>::Create_Binary(name, left, right))) {
		return result;
	}



	if ((m_flags & 4) && (result = ExprMathBitwiseOpsClass<int>::Create_Binary(name, left, right))) {
		return result;
	}



	if ((m_flags & 0x10) && (result = ExprMathFunctionOpsClass<int>::Create_Binary(name, left, right))) {
		return result;
	}



	if ((m_flags & 2) && (result = ExprMathCompareOpsClass<int>::Create_Binary(name, left, right))) {
		return result;
	}



	if ((m_flags & 8) && (result = ExprMathLogicOpsClass<int>::Create_Binary(name, left, right))) {
		return result;
	}



	return NULL;
}



// @0x4CC120
ExprMathIntFactoryClass::PtrType ExprMathIntFactoryClass::Create_Unary(const std::string &name, const PtrType &child)
{
	PtrType result;
	if ((m_flags & 1) && (result = ExprMathArithmeticOpsClass<int>::Create_Unary(name, child)))
		return result;
	if ((m_flags & 4) && (result = ExprMathBitwiseOpsClass<int>::Create_Unary(name, child)))
		return result;
	if ((m_flags & 0x10) && (result = ExprMathFunctionOpsClass<int>::Create_Unary(name, child)))
		return result;
	if ((m_flags & 2) && (result = ExprMathCompareOpsClass<int>::Create_Unary(name, child)))
		return result;
	if ((m_flags & 8) && (result = ExprMathLogicOpsClass<int>::Create_Unary(name, child)))
		return result;
	return NULL;
}






















// @0x4CC500
ExprMathIntFactoryClass::PtrType ExprMathIntFactoryClass::Create_Constant(const std::string &text)
{
	return Create_NEW((ExprMathEval<int> *)new ExprMathConstantClass<int>((int)atol(text.c_str())));
}


// @0x4CC580
ExprMathIntFactoryClass::PtrType ExprMathIntFactoryClass::Create_Variable(const std::string &name)
{
	return Create_NEW((ExprMathEval<int> *)new ExprMathVariableClass<int>(name.c_str()));
}


/*
**	Reconstruction notes
**
**	client.exe 0x4CBAF0-0x4D022F: the FAIL_IF '!s' (line 22) and the int factory's vtable 0xAEBDE4; the
**	templates of expr_math_eval_impl.h and expr_math_builder.h instantiated for int follow (Abs 0x4D0180,
**	Sqrt 0x4D01A0 and the building visitor's destructor 0x4D01D0 last). % is int's own operator, before
**	the groups; ^ is the bitwise group's. The float counterpart is expr_math_float.cpp.
*/
