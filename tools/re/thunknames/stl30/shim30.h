/* SGI STL 3.0's hash containers on VC6's own library, for stl30.py's name measurement only (never in the tree).
   The bucket vector's allocator is the macro BUCKET_ALLOC (stl30.py sets it per form); the forms are
   placeholders, renamed afterwards: QqBucketAlloc in std or the global namespace, as a class or a struct. */
#include <list>
#include <memory>
#include <stddef.h>
#include <utility>
#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#define __STL_BEGIN_NAMESPACE namespace std {
#define __STL_END_NAMESPACE }
#define __STD std
#define __STL_TEMPLATE_NULL template<>
#define __STL_NULL_TMPL_ARGS
#define __STL_TRY
#define __STL_UNWIND(action)
/* Westwood's VC6 STL allocator (Renegade's wwlib/FastAllocator.h, its _MSC_VER branch), the global form */
template <class T>
struct FastSTLAllocator {
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
	typedef T value_type;
	T* address(T& t) const { return (&t); }
	const T* address(const T& t) const { return (&t); }
	static T* allocate(size_t n, const void* = NULL) { return (T*)operator new(n * sizeof(T)); }
	static void construct(T* ptr, const T& value) { new(ptr) T(value); }
	static void deallocate(void* ptr, size_t) { operator delete(ptr); }
	static void destroy(T* ptr) { ptr->~T(); }
	static size_t max_size() { return (size_t)-1; }
	char* _Charalloc(size_t n) { return (char*)operator new(n * sizeof(char)); }
};
template<class T> inline bool operator==(const FastSTLAllocator<T>&, const FastSTLAllocator<T>&) { return true; }
template<class T> inline bool operator!=(const FastSTLAllocator<T>&, const FastSTLAllocator<T>&) { return false; }
template<class T> class QqBucketAllocGC : public std::allocator<T> {};
template<class T> struct QqBucketAllocGS : public std::allocator<T> {};
namespace std {
class alloc {};
template<class T, class Alloc> class simple_alloc {
public:
	static T* allocate(size_t n) { return 0 == n ? 0 : (T*) operator new(n * sizeof (T)); }
	static T* allocate(void) { return (T*) operator new(sizeof (T)); }
	static void deallocate(T* p, size_t n) { if (0 != n) operator delete(p); }
	static void deallocate(T* p) { operator delete(p); }
};
template<class T1, class T2> inline void construct(T1* p, const T2& v) { new (p) T1(v); }
template<class T> inline void destroy(T* p) { p->~T(); }
template <class Pair> struct select1st : public unary_function<Pair, typename Pair::first_type> {
	const typename Pair::first_type& operator()(const Pair& x) const { return x.first; }
};
template <class T> struct identity : public unary_function<T, T> {
	const T& operator()(const T& x) const { return x; }
};
/* D87's bucket allocator, as libs/sgistl has it */
template<class _Ty> class _Bucket_allocator : public allocator<_Ty> {
public:
	_Ty *allocate(size_t _N, const void *) { return ((_Ty *)_Charalloc(_N * sizeof (_Ty))); }
};
template<class T> class QqBucketAllocSC : public allocator<T> {};
template<class T> struct QqBucketAllocSS : public allocator<T> {};
/* SGI's three-argument distance (the range inserts use it) */
template<class I, class N> inline void distance(I f, I l, N& n) { for (; f != l; ++f) ++n; }
}
#include "sgi30/stl_hash_fun.h"
#include "sgi30/stl_hashtable.h"
#include "sgi30/stl_hash_map.h"
#include "sgi30/stl_hash_set.h"
namespace std {
/* E&B's string hash (libs/sgistl/hash_map.h: the key by value, SGI's __stl_hash_string of c_str()) */
template<> struct hash<string> {
	size_t operator()(string s) const { return __stl_hash_string(s.c_str()); }
};
}
