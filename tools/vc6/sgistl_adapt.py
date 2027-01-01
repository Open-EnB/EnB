"""Writes libs/sgistl/stl_*.h from SGI STL 3.0 (C:\\EnBDevelopment\\SDK\\stl-candidates\\sgi-3.0-YanShenChun\\src), adapted for VC6 (D87).

    python tools/vc6/sgistl_adapt.py

Every change is an exact (old, new) pair; the result is LF (D147).
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 're'))
import roots  # noqa: E402

SRC = roots.SGI_STL30
DST = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'libs', 'sgistl')

TAG = '/* VC6 (E&B, D87): '

EDITS = {
    'stl_function.h': [],
    'stl_hash_fun.h': [],
    'stl_hashtable.h': [
        ('#include <stl_algobase.h>\n#include <stl_alloc.h>\n#include <stl_construct.h>\n#include <stl_tempbuf.h>\n'
         '#include <stl_algo.h>\n#include <stl_uninitialized.h>\n#include <stl_function.h>\n#include <stl_vector.h>\n'
         '#include <stl_hash_fun.h>\n',
         TAG + "VC6's own <vector>, <algorithm> and <xmemory> stand for SGI's; hash_map.h includes them */\n"
         '#include "stl_hash_fun.h"\n'),
        ('class ExtractKey, class EqualKey, class Alloc = alloc>',
         'class ExtractKey, class EqualKey, class Alloc = allocator<Value> >'),
        ('  vector<node*,Alloc> buckets;',
         '  vector<node*, _Bucket_allocator<node*> > buckets;  ' + TAG + "VC6's allocator has no rebind; the client's buckets allocate bytes (hash_map.h) */"),
        ('  ExtractKey get_key;\n',
         '  ExtractKey get_key;\n'
         '  ' + TAG + "SGI's std-allocator node allocator (3.2's _M_node_allocator): the client's hash_map takes "
         "allocator<T> as its Alloc (thunk names), __STL_DEFAULT_ALLOCATOR under __STL_USE_STD_ALLOCATORS; behind the "
         "functors, which the client's code addresses at +0..+2 (before them 43 of 908 functions of 11 hash units are lost) */\n"
         '  Alloc _M_node_allocator;  // NAME 3: SGI 3.2\'s member\n'),
        ('  typedef simple_alloc<node, Alloc> node_allocator;\n',
         '  ' + TAG + "no simple_alloc: the nodes come from _M_node_allocator */\n"),
        ('  node* new_node(const value_type& obj)\n  {\n    node* n = node_allocator::allocate();\n    n->next = 0;\n    __STL_TRY {\n      construct(&n->val, obj);\n      return n;\n    }\n    __STL_UNWIND(node_allocator::deallocate(n));\n  }\n  \n  void delete_node(node* n)\n  {\n    destroy(&n->val);\n    node_allocator::deallocate(n);\n  }',
         '  ' + TAG + "SGI 3.2's std-allocator _M_get_node / _M_put_node; VC6's allocator has no rebind, so a node is "
         "allocated as bytes (_Charalloc: the client's push sizeof(node); call new) */\n"
         '  node* _M_get_node() { return (node*) _M_node_allocator._Charalloc(sizeof (node)); }  // NAME 3: SGI 3.2\'s\n'
         '  void _M_put_node(node* __p) { _M_node_allocator.deallocate(__p, 1); }  // NAME 3: SGI 3.2\'s\n\n'
         '  node* new_node(const value_type& obj)\n  {\n    node* n = _M_get_node();\n    n->next = 0;\n    __STL_TRY {\n      __construct(&n->val, obj);\n      return n;\n    }\n    __STL_UNWIND(_M_put_node(n));\n  }\n  \n  ' + TAG + "SGI's destroy() behind one member layer: called straight from delete_node it inlines "
         "more and loses 70 functions; with the destructor call in the member itself ten units emit the pair's ??_G "
         "before the __construct instances, the client behind them (0x4DA7A0, 0x4418B0, 0x731F20) */\n"
         '  void _M_destroy_val(Value* __p) { __destroy(__p); }  // NAME 2: describes what it does; device (D302): layer\n'
         '  void delete_node(node* n)\n  {\n    _M_destroy_val(&n->val);\n    _M_put_node(n);\n  }'),
        ('      vector<node*, A> tmp(n, (node*) 0);',
         '      vector<node*, _Bucket_allocator<node*> > tmp(n, (node*) 0);  ' + TAG + "match buckets' allocator */"),
    ],
    'stl_hash_map.h': [
    ],
    'stl_hash_set.h': [
    ],
}

# VC6 refuses `typename` inside out-of-class template return types once instantiated (C2899),
# and SGI's `alloc` default maps to VC6's `allocator`.
REPLACE_ALL = {
    'stl_hashtable.h': [('typename hashtable<', 'hashtable<')],
    'stl_hash_map.h': [('class Alloc = alloc>', 'class Alloc = allocator<T> >')],
    'stl_hash_set.h': [
        ('class Alloc = alloc>', 'class Alloc = allocator<Value> >'),
        ('pair<typename ht::iterator, bool>', 'pair<ht::iterator, bool>'),
    ],
}

# What VC6's own <functional> defines: each stretch from its first line up to the line that follows it.
CUT = {
    'stl_function.h': [
        ('template <class Arg, class Result>\nstruct unary_function {\n', 'template <class Operation1, class Operation2>\nclass unary_compose '),
        ('template <class Arg, class Result>\nclass pointer_to_unary_function ', 'template <class T>\nstruct identity '),
        ('// Adaptor function objects: pointers to member functions.\n', '__STL_END_NAMESPACE\n'),
    ],
}

HEAD = ('/*\n * libs/sgistl (D87): SGI STL 3.0 (1997), adapted for VC6 as the Earth & Beyond client\'s\n'
        ' * hash_map. The changes are marked "VC6 (E&B, D87)"; tools/vc6/sgistl_adapt.py made them.\n */\n')


def main():
    for name, edits in EDITS.items():
        text = open(os.path.join(SRC, name), 'rb').read().decode('ascii').replace('\r\n', '\n')
        for first, behind in CUT.get(name, []):
            if text.count(first) != 1 or text.find(behind, text.index(first)) < 0:
                sys.exit('%s: no stretch %r .. %r' % (name, first[:60], behind[:60]))
            a = text.index(first)
            text = text[:a] + TAG + "VC6's <functional> has what stood here */\n\n" + text[text.index(behind, a):]
        for old, new in edits:
            n = text.count(old)
            if n != 1:
                sys.exit('%s: %d matches for %r' % (name, n, old[:60]))
            text = text.replace(old, new)
        for old, new in REPLACE_ALL.get(name, []):
            if old not in text:
                sys.exit('%s: no match for %r' % (name, old[:60]))
            text = text.replace(old, new)
        text = HEAD + text
        with open(os.path.join(DST, name), 'wb') as f:
            f.write(text.encode('ascii'))
        print(name, 'written')


if __name__ == '__main__':
    main()
