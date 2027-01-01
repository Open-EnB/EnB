// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\expr\expr_math_eval_impl.h (the client's __FILE__ of
**	the FAIL_IFs 'right == 0', lines 175 and 190).
**
**	The evaluation tree, a template over the value type (float in expr_math_float.cpp, int in
**	expr_math_int.cpp): ref-counted nodes evaluated against a context that supplies the variables,
**	and the operator groups that create them by name (the groups as ExprMathParserFactoryClass's
**	flags). Only 'right' is the client's; the other names are D10 / D24 names.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __EXPR_MATH_EVAL_IMPL_H
#define __EXPR_MATH_EVAL_IMPL_H

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "..\..\..\wwlib\refcount.h"
#include "..\..\..\wwlib\ref_ptr.h"
#include "..\g_assert.h"

// Supplies a variable's value by name (slot +4).
template <class T>
class ExprMathContextClass	// NAME 3 [ExprMathContextClass]
{
public:
	virtual ~ExprMathContextClass() {}
	virtual bool Get_Value(const char *name, T &value) = 0;	// NAME 3 [Get_Value]
};

// A node: 8 bytes (RefCountClass), vtable 0xAEBC58 (float).
template <class T>
class ExprMathEval : public RefCountClass	// NAME 5 thunk confirmed; was ExprMathEvalClass
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;	// NAME 2 builder: a counted pointer to a node
	virtual ~ExprMathEval() {}								// NAME 3 [~ExprMathEval]: explicit dtor order
	virtual T Evaluate(ExprMathContextClass<T> *context) = 0;	// +8  // NAME 3 [Evaluate]
	virtual bool Is_Constant() = 0;								// +0xC  // NAME 3 [Is_Constant]
};

// A number; vtable 0xAEBC1C (float).
template <class T>
class ExprMathConstantClass : public ExprMathEval<T>	// NAME 2 builder [ExprMathConstantClass 2]
{
public:
	ExprMathConstantClass(T value) : m_value(value) {}
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_value; }
	virtual bool Is_Constant() { return true; }

protected:
	T m_value;	// NAME 3 [m_value]
};

// A variable, looked up in the context; 0 when the context has none. Vtable 0xAEBC30 (float).
template <class T>
class ExprMathVariableClass : public ExprMathEval<T>	// NAME 2 builder [ExprMathVariableClass 2]
{
public:
	ExprMathVariableClass(const char *name) : m_name(NULL) { m_name = strdup(name); }
	virtual ~ExprMathVariableClass() { free(m_name); }
	virtual T Evaluate(ExprMathContextClass<T> *context)
	{
		T value;
		const char *name = m_name;
		if (!context->Get_Value(name, value)) {
			return 0;
		}
		return value;
	}
	virtual bool Is_Constant() { return false; }

protected:
	char *m_name;	// NAME 3 [m_name]
};

// A binary operator's base: constant when both operands are. Vtable 0xAEBC44 (float).
template <class T>
class ExprMathEvalBinaryClass : public ExprMathEval<T>	// NAME 2 builder [ExprMathEvalBinaryClass 2]
{
public:
	ExprMathEvalBinaryClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : m_left(left), m_right(right) {}  // NAME 2 builder [left 2, right 2]
	virtual bool Is_Constant() { return m_left->Is_Constant() && m_right->Is_Constant(); }

protected:
	RefCountPtr<ExprMathEval<T> > m_left;		// NAME 2 builder [m_left 2]
	RefCountPtr<ExprMathEval<T> > m_right;		// NAME 2 builder [m_right 2]
};

// The constructor is an inline member: VC6 compiles it where it is first referenced. Float's
// factory references it (^, %) before the groups, so the float groups see a body that can't
// throw and their `new`s have no EH state (0x4C8920, 0x4C9010); int's first reference is from
// its groups (its % node is a template), so its body (0x4CDB20) follows them and int's `new`s
// keep theirs (0x4CC760, 0x4CD270). These lines also keep the FAIL_IFs below at the client's
// lines 175 and 190.

// A prefix operator's base: constant when its operand is (no vtable of its own in the client).
template <class T>
class ExprMathEvalUnaryClass : public ExprMathEval<T>	// NAME 2 builder [ExprMathEvalUnaryClass 2]
{
public:
	ExprMathEvalUnaryClass(const RefCountPtr<ExprMathEval<T> > &child) : m_child(child) {}  // NAME 2 builder [child 2]
	virtual bool Is_Constant() { return m_child->Is_Constant(); }

protected:
	RefCountPtr<ExprMathEval<T> > m_child;		// NAME 2 builder [m_child 2]
};

// The arithmetic operators (flag 1).



























template <class T>
class ExprMathEvalAddClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalAddClass]
{
public:
	ExprMathEvalAddClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) + m_right->Evaluate(context); }
};

template <class T>
class ExprMathEvalSubtractClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalSubtractClass]
{
public:
	ExprMathEvalSubtractClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) - m_right->Evaluate(context); }
};

template <class T>
class ExprMathEvalMultiplyClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalMultiplyClass]
{
public:
	ExprMathEvalMultiplyClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) * m_right->Evaluate(context); }
};

template <class T>
class ExprMathEvalDivideClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalDivideClass]
{
public:
	ExprMathEvalDivideClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context)
	{
		T right = m_right->Evaluate(context);
		FAIL_IF(right == 0) return 0;
		return m_left->Evaluate(context) / right;
	}
};


// div: the integer quotient.
template <class T>
class ExprMathEvalIntDivideClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalIntDivideClass]
{
public:
	ExprMathEvalIntDivideClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context)
	{
		T right = m_right->Evaluate(context);
		FAIL_IF(right == 0) return 0;
		return (T)((int)m_left->Evaluate(context) / (int)right);
	}
};

// A binary function (min, max) through a pointer.
template <class T>
class ExprMathEvalFunction2Class : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalFunction2Class]
{
public:
	typedef T (*FunctionType)(const T &, const T &);	// NAME 3 [FunctionType]
	ExprMathEvalFunction2Class(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right, FunctionType function) :  // NAME 2 builder [left 2, right 2, function 2]
		ExprMathEvalBinaryClass<T>(left, right), m_function(function) {}
	virtual T Evaluate(ExprMathContextClass<T> *context)
	{
		T right = m_right->Evaluate(context);
		T left = m_left->Evaluate(context);
		return m_function(left, right);
	}

protected:
	FunctionType m_function;	// NAME 3 [m_function]
};

// A function of one argument (abs, sqrt) through a pointer.
template <class T>
class ExprMathEvalFunction1Class : public ExprMathEvalUnaryClass<T>	// NAME 3 [ExprMathEvalFunction1Class]
{
public:
	typedef T (*FunctionType)(const T &);	// NAME 3 [FunctionType]
	ExprMathEvalFunction1Class(const RefCountPtr<ExprMathEval<T> > &child, FunctionType function) :  // NAME 2 builder [child 2, function 2]
		ExprMathEvalUnaryClass<T>(child), m_function(function) {}
	virtual T Evaluate(ExprMathContextClass<T> *context)
	{
		T value = m_child->Evaluate(context);
		return m_function(value);
	}

protected:
	FunctionType m_function;	// NAME 3 [m_function]
};

template <class T> T Expr_Math_Min(const T &a, const T &b) { return a < b ? a : b; }		// NAME 3 [Expr_Math_Min]
template <class T> T Expr_Math_Max(const T &a, const T &b) { return a > b ? a : b; }		// NAME 3 [Expr_Math_Max]
template <class T> T Expr_Math_Abs(const T &a) { return a < 0 ? -a : a; }				// NAME 3 [Expr_Math_Abs]
template <class T> T Expr_Math_Sqrt(const T &a) { return a <= 0 ? 0 : (T)sqrt((double)a); }		// NAME 3 [Expr_Math_Sqrt]

template <class T>
class ExprMathEvalNegateClass : public ExprMathEvalUnaryClass<T>	// NAME 3 [ExprMathEvalNegateClass]
{
public:
	ExprMathEvalNegateClass(const RefCountPtr<ExprMathEval<T> > &child) : ExprMathEvalUnaryClass<T>(child) {}  // NAME 2 builder [child 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return -m_child->Evaluate(context); }
};

template <class T>
class ExprMathEvalPlusClass : public ExprMathEvalUnaryClass<T>	// NAME 3 [ExprMathEvalPlusClass]
{
public:
	ExprMathEvalPlusClass(const RefCountPtr<ExprMathEval<T> > &child) : ExprMathEvalUnaryClass<T>(child) {}  // NAME 2 builder [child 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_child->Evaluate(context); }
};

// The comparisons (flag 2): 1 or 0.
#define EXPR_MATH_COMPARE_CLASS(NAME, OP) \
template <class T> \
class NAME : public ExprMathEvalBinaryClass<T> \
{ \
public: \
	NAME(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {} \
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) OP m_right->Evaluate(context); } \
};

EXPR_MATH_COMPARE_CLASS(ExprMathEvalLessEqualClass, <=)		// NAME 3 [ExprMathEvalLessEqualClass]
EXPR_MATH_COMPARE_CLASS(ExprMathEvalLessClass, <)			// NAME 3 [ExprMathEvalLessClass]
EXPR_MATH_COMPARE_CLASS(ExprMathEvalGreaterEqualClass, >=)	// NAME 3 [ExprMathEvalGreaterEqualClass]
EXPR_MATH_COMPARE_CLASS(ExprMathEvalGreaterClass, >)		// NAME 3 [ExprMathEvalGreaterClass]
EXPR_MATH_COMPARE_CLASS(ExprMathEvalEqualClass, ==)			// NAME 3 [ExprMathEvalEqualClass]
EXPR_MATH_COMPARE_CLASS(ExprMathEvalNotEqualClass, !=)		// NAME 3 [ExprMathEvalNotEqualClass]

// The logical operators (flag 8): 1 or 0.
template <class T>
class ExprMathEvalAndClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalAndClass]
{
public:
	ExprMathEvalAndClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) != 0 && m_right->Evaluate(context) != 0; }
};

template <class T>
class ExprMathEvalOrClass : public ExprMathEvalBinaryClass<T>	// NAME 3 [ExprMathEvalOrClass]
{
public:
	ExprMathEvalOrClass(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {}  // NAME 2 builder [left 2, right 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) != 0 || m_right->Evaluate(context) != 0; }
};

template <class T>
class ExprMathEvalNotClass : public ExprMathEvalUnaryClass<T>	// NAME 3 [ExprMathEvalNotClass]
{
public:
	ExprMathEvalNotClass(const RefCountPtr<ExprMathEval<T> > &child) : ExprMathEvalUnaryClass<T>(child) {}  // NAME 2 builder [child 2]
	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_child->Evaluate(context) == 0; }
};

// The operator groups: each creates a node by its operator's name, NULL for a name not in it.
template <class T>
class ExprMathArithmeticOpsClass	// NAME 2 builder [ExprMathArithmeticOpsClass]: flag 1
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;  // NAME 2 builder
	static PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
	{
		if (name == "/") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalDivideClass<T>(left, right));
		} else if (name == "*") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalMultiplyClass<T>(left, right));
		} else if (name == "+") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalAddClass<T>(left, right));
		} else if (name == "-") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalSubtractClass<T>(left, right));
		} else if (name == "div") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalIntDivideClass<T>(left, right));
		}
		return NULL;
	}
	static PtrType Create_Unary(const std::string &name, const PtrType &child)
	{
		if (name == "-") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalNegateClass<T>(child));
		} else if (name == "+") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalPlusClass<T>(child));
		}
		return NULL;
	}
};

template <class T>
class ExprMathFunctionOpsClass	// NAME 2 builder [ExprMathFunctionOpsClass]: flag 0x10
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;  // NAME 2 builder
	static PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
	{
		if (name == "min") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalFunction2Class<T>(left, right, Expr_Math_Min));
		} else if (name == "max") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalFunction2Class<T>(left, right, Expr_Math_Max));
		}
		return NULL;
	}
	static PtrType Create_Unary(const std::string &name, const PtrType &child)
	{
		if (name == "abs") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalFunction1Class<T>(child, Expr_Math_Abs));
		} else if (name == "sqrt") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalFunction1Class<T>(child, Expr_Math_Sqrt));
		}
		return NULL;
	}
};

template <class T>
class ExprMathCompareOpsClass	// NAME 2 builder [ExprMathCompareOpsClass]: flag 2
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;  // NAME 2 builder
	static PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
	{
		if (name == "<=") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalLessEqualClass<T>(left, right));
		} else if (name == "<") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalLessClass<T>(left, right));
		} else if (name == ">=") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalGreaterEqualClass<T>(left, right));
		} else if (name == ">") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalGreaterClass<T>(left, right));
		} else if (name == "==") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalEqualClass<T>(left, right));
		} else if (name == "!=") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalNotEqualClass<T>(left, right));
		}
		return NULL;
	}
	static PtrType Create_Unary(const std::string &name, const PtrType &child)
	{
		return NULL;
	}
};

template <class T>
class ExprMathLogicOpsClass	// NAME 2 builder [ExprMathLogicOpsClass]: flag 8
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;  // NAME 2 builder
	static PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
	{
		if (name == "&&") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalAndClass<T>(left, right));
		} else if (name == "||") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalOrClass<T>(left, right));
		}
		return NULL;
	}
	static PtrType Create_Unary(const std::string &name, const PtrType &child)
	{
		if (name == "!") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalNotClass<T>(child));
		}
		return NULL;
	}
};

// The bitwise operators (flag 4; int only).
#define EXPR_MATH_BITWISE_CLASS(NAME, OP) template <class T> class NAME : public ExprMathEvalBinaryClass<T> { public: 	NAME(const RefCountPtr<ExprMathEval<T> > &left, const RefCountPtr<ExprMathEval<T> > &right) : ExprMathEvalBinaryClass<T>(left, right) {} 	virtual T Evaluate(ExprMathContextClass<T> *context) { return m_left->Evaluate(context) OP m_right->Evaluate(context); } };

EXPR_MATH_BITWISE_CLASS(ExprMathEvalBitAndClass, &)			// NAME 3 [ExprMathEvalBitAndClass]
EXPR_MATH_BITWISE_CLASS(ExprMathEvalBitOrClass, |)			// NAME 3 [ExprMathEvalBitOrClass]
EXPR_MATH_BITWISE_CLASS(ExprMathEvalBitXorClass, ^)			// NAME 3 [ExprMathEvalBitXorClass]
EXPR_MATH_BITWISE_CLASS(ExprMathEvalShiftLeftClass, <<)		// NAME 3 [ExprMathEvalShiftLeftClass]
EXPR_MATH_BITWISE_CLASS(ExprMathEvalShiftRightClass, >>)	// NAME 3 [ExprMathEvalShiftRightClass]

template <class T>
class ExprMathEvalComplementClass : public ExprMathEvalUnaryClass<T>	// NAME 3 [ExprMathEvalComplementClass]
{
public:
	ExprMathEvalComplementClass(const RefCountPtr<ExprMathEval<T> > &child) : ExprMathEvalUnaryClass<T>(child) {}
	virtual T Evaluate(ExprMathContextClass<T> *context) { return ~m_child->Evaluate(context); }
};

template <class T>
class ExprMathBitwiseOpsClass	// NAME 2 builder [ExprMathBitwiseOpsClass]: flag 4
{
public:
	typedef RefCountPtr<ExprMathEval<T> > PtrType;  // NAME 2 builder
	static PtrType Create_Binary(const std::string &name, const PtrType &left, const PtrType &right)
	{
		if (name == "&") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalBitAndClass<T>(left, right));
		} else if (name == "|") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalBitOrClass<T>(left, right));
		} else if (name == "^") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalBitXorClass<T>(left, right));
		} else if (name == "<<") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalShiftLeftClass<T>(left, right));
		} else if (name == ">>") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalShiftRightClass<T>(left, right));
		}
		return NULL;
	}
	static PtrType Create_Unary(const std::string &name, const PtrType &child)
	{
		if (name == "~") {
			return Create_NEW((ExprMathEval<T> *)new ExprMathEvalComplementClass<T>(child));
		}
		return NULL;
	}
};

#endif
