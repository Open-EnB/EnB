/*
 * Copyright (c) 1996-1998
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/*
 * libs/sgistl (D87): SGI STL 3.0's hash_map (stl_hashtable.h, stl_hash_map.h, stl_hash_fun.h, from
 * C:\EnBDevelopment\SDK\stl-candidates\sgi-3.0-YanShenChun\src) on top of VC6's own STL, as the
 * Earth & Beyond client has it: the hashtable's buckets a VC6 std::vector<node *, _Bucket_allocator<node *> >
 * (hashtable +4), the nodes from the table's allocator<T> member (_Charalloc: operator new), no exception
 * handling inside the table, __stl_prime_list a static array (one copy per translation unit: 0xAE701C,
 * 0xAEB764, ...). This file stands for SGI's configuration (stl_config.h: under VC6 __STL_NULL_TMPL_ARGS is
 * empty, so the containers' friend operator== stand as SGI wrote them; std allocators, the hash_map's Alloc
 * being allocator<T> in the client's names) and the piece of SGI's construct header the table needs
 * (__construct / __destroy). stl_function.h (select1st: the client's thunk table names it) is SGI's own, without
 * what VC6's <functional> defines; its subtractive_rng is most of the IL the client's precompiled header has ahead
 * of hash<string> (docs/workflow.md, "What decides inpkeys.obj's order").
 */

#ifndef __ENB_SGISTL_HASH_MAP_H
#define __ENB_SGISTL_HASH_MAP_H

#if defined(_MSC_VER)
#pragma once
#endif

#include <stddef.h>
#include <utility>
#include <functional>
#include <algorithm>
#include <vector>
#include <xstring>

/* stl_config.h, for VC6: namespaces; no member templates, no partial specialisation or ordering,
   no exceptions inside the containers, SGI's (non-standard) allocator interface */
#define __STL_BEGIN_NAMESPACE namespace std {
#define __STL_END_NAMESPACE }
#define __STD std
#define __STD_QUALIFIER std::
#define __STL_TEMPLATE_NULL template<>
#define __STL_NULL_TMPL_ARGS
#define __STL_TRY
#define __STL_UNWIND(action)
#define __STL_DEFAULT_ALLOCATOR(T) allocator< T >
#define __STL_DEPENDENT_DEFAULT_TMPL(_Tp) = _Tp
#define __STL_CLASS_REQUIRES(__type_var, __concept)
#define __STL_CLASS_UNARY_FUNCTION_CHECK(__fn, __ret, __arg)
#define __STL_CLASS_BINARY_FUNCTION_CHECK(__fn, __ret, __first, __second)

namespace std {

/* stl_construct.h's construct(), under the client's name (thunk order: std::__construct(T *, const T &)) */
template <class _T1, class _T2>
inline void __construct(_T1* __p, const _T2& __value) { new ((void *)__p) _T1(__value); }  // NAME 5 thunk

/* stl_construct.h's destroy(), named after __construct (the client has no copy out of line) */
template <class _Tp>
inline void __destroy(_Tp* __p) { __p->~_Tp(); }  // NAME 2: as __construct

}

#include "stl_function.h"

namespace std {

/* The buckets' allocator: VC6's allocator with SGI's static allocate(), which takes its memory as bytes
   (the client: n * 4, a negative count to 0, operator new), and SGI's construct */
template<class _Ty> class _Bucket_allocator : public allocator<_Ty> {  // NAME 2: describes what it does
public:
	static pointer allocate(size_type _N, const void *) { return ((_Ty *)_Allocate((difference_type)(_N * sizeof (_Ty)), (char *)0)); }
	void construct(pointer _P, const _Ty& _V) { __construct(_P, _V); }
};

}

#include "stl_hash_fun.h"
#include "stl_hashtable.h"
#include "stl_hash_map.h"

namespace std {

/* E&B's, not SGI's: the hash of a std::string key, the key by value (ret 0x10) and SGI's
   __stl_hash_string of its c_str(); one COMDAT copy at 0x42DB00 (65 callers) */
template<> struct hash<string> {
	size_t operator()(string __s) const { return __stl_hash_string(__s.c_str()); }
};

}

#endif /* __ENB_SGISTL_HASH_MAP_H */
