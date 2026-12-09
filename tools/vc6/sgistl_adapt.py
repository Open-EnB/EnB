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
        ('  friend bool\n  operator== __STL_NULL_TMPL_ARGS (const hashtable&, const hashtable&);\n',
         '  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('  node* new_node(const value_type& obj)\n  {\n    node* n = node_allocator::allocate();\n    n->next = 0;\n    __STL_TRY {\n      construct(&n->val, obj);\n      return n;\n    }\n    __STL_UNWIND(node_allocator::deallocate(n));\n  }\n  \n  void delete_node(node* n)\n  {\n    destroy(&n->val);\n    node_allocator::deallocate(n);\n  }',
         '  ' + TAG + "not SGI 3.0's (3.2 has this member): without delete_node's member layer 70 functions are lost */\n"
         '  void _M_put_node(node* __p) { node_allocator::deallocate(__p, 1); }  // device (D302): layer\n\n'
         '  node* new_node(const value_type& obj)\n  {\n    node* n = node_allocator::allocate(1);\n    n->next = 0;\n    __STL_TRY {\n      __construct(&n->val, obj);\n      return n;\n    }\n    __STL_UNWIND(_M_put_node(n));\n  }\n  \n  ' + TAG + "SGI's destroy() behind one member layer: called straight from delete_node it inlines "
         "more and loses 70 functions; with the destructor call in the member itself ten units emit the pair's ??_G "
         "before the __construct instances, the client behind them (0x4DA7A0, 0x4418B0, 0x731F20) */\n"
         '  void _M_destroy_val(Value* __p) { __destroy(__p); }  // NAME 2: describes what it does; device (D302): layer\n'
         '  void delete_node(node* n)\n  {\n    _M_destroy_val(&n->val);\n    _M_put_node(n);\n  }'),
        ('      vector<node*, A> tmp(n, (node*) 0);',
         '      vector<node*, _Bucket_allocator<node*> > tmp(n, (node*) 0);  ' + TAG + "match buckets' allocator */"),
    ],
    'stl_hash_map.h': [
        ('  friend bool\n  operator== __STL_NULL_TMPL_ARGS (const hash_map&, const hash_map&);\n',
         '  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('  friend bool\n  operator== __STL_NULL_TMPL_ARGS (const hash_multimap&, const hash_multimap&);\n',
         '  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
    ],
    'stl_hash_set.h': [
        ('  friend bool operator== __STL_NULL_TMPL_ARGS (const hash_set&,\n'
         '                                               const hash_set&);\n',
         '  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('  friend bool operator== __STL_NULL_TMPL_ARGS (const hash_multiset&,\n'
         '                                               const hash_multiset&);\n',
         '  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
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

HEAD = ('/*\n * libs/sgistl (D87): SGI STL 3.0 (1997), adapted for VC6 as the Earth & Beyond client\'s\n'
        ' * hash_map. The changes are marked "VC6 (E&B, D87)"; tools/vc6/sgistl_adapt.py made them.\n */\n')


def main():
    for name, edits in EDITS.items():
        text = open(os.path.join(SRC, name), 'rb').read().decode('ascii').replace('\r\n', '\n')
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
