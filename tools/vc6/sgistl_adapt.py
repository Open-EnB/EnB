"""Writes libs/sgistl/stl_*.h from SGI STL 3.3 (C:\\EnBDevelopment\\SDK\\stl-3.3), adapted for VC6 (D87).

    python tools/vc6/sgistl_adapt.py

Every change is an exact (old, new) pair that must occur once; the result is LF (D147).
"""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 're'))
import roots  # noqa: E402

SRC = roots.SGI_STL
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
        ('class _ExtractKey, class _EqualKey, class _Alloc = alloc>',
         'class _ExtractKey, class _EqualKey, class _Alloc = allocator<_Val> >'),
        ('  vector<_Node*,_Alloc> _M_buckets;',
         '  vector<_Node*, _Bucket_allocator<_Node*> > _M_buckets;  ' + TAG + "VC6's allocator has no rebind; the client's buckets allocate bytes (hash_map.h) */"),
        ('      _M_get_key(__ext),\n      _M_buckets(__a),', '      _M_get_key(__ext),\n      _M_buckets(),'),
        ('      _M_get_key(_ExtractKey()),\n      _M_buckets(__a),', '      _M_get_key(_ExtractKey()),\n      _M_buckets(),'),
        ('      _M_buckets(__ht.get_allocator()),', '      _M_buckets(),'),
        ('#else /* __STL_MEMBER_TEMPLATES */\n  friend bool __STD_QUALIFIER\n'
         '  operator== __STL_NULL_TMPL_ARGS (const hashtable&, const hashtable&);\n',
         '#else /* __STL_MEMBER_TEMPLATES */\n  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('enum { __stl_num_primes = 28 };\n\n'
         'static const unsigned long __stl_prime_list[__stl_num_primes] =\n{\n'
         '  53ul,         97ul,         193ul,       389ul,       769ul,\n'
         '  1543ul,       3079ul,       6151ul,      12289ul,     24593ul,\n'
         '  49157ul,      98317ul,      196613ul,    393241ul,    786433ul,\n'
         '  1572869ul,    3145739ul,    6291469ul,   12582917ul,  25165843ul,\n'
         '  50331653ul,   100663319ul,  201326611ul, 402653189ul, 805306457ul, \n'
         '  1610612741ul, 3221225473ul, 4294967291ul\n};\n\n'
         'inline unsigned long __stl_next_prime(unsigned long __n)\n{\n'
         '  const unsigned long* __first = __stl_prime_list;\n'
         '  const unsigned long* __last = __stl_prime_list + (int)__stl_num_primes;',
         'static const int __stl_num_primes = 28;\n\n'
         'static const unsigned long __stl_prime_list[__stl_num_primes] =\n{\n'
         '  53,         97,         193,       389,       769,\n'
         '  1543,       3079,       6151,      12289,     24593,\n'
         '  49157,      98317,      196613,    393241,    786433,\n'
         '  1572869,    3145739,    6291469,   12582917,  25165843,\n'
         '  50331653,   100663319,  201326611, 402653189, 805306457, \n'
         '  1610612741, 3221225473, 4294967291\n};\n\n'
         'inline unsigned long __stl_next_prime(unsigned long __n)\n{\n'
         '  const unsigned long* __first = __stl_prime_list;\n'
         '  const unsigned long* __last = __stl_prime_list + __stl_num_primes;'),
        ('      construct(&__n->_M_val, __obj);', '      _Construct(&__n->_M_val, __obj);'),
        ('  allocator_type get_allocator() const { return allocator_type(); }\n',
         '  ' + TAG + "no get_allocator(): the client's table has no allocator (three-argument constructor, buckets "
         "without one); with it, the member count of the class moved two stack slots of DeltaPrimaryCategoryClass's "
         "constructor 0x6FB1E0 (aux_roots.cpp, through delta.h's kv_list.h; H6) */\n"),
        ('  void _M_delete_node(_Node* __n)\n  {\n    destroy(&__n->_M_val);\n',
         '  ' + TAG + "the value's destructor through a member, so the class template's own _Val names it: the client "
         "calls the pair's destructor directly (ComboFileFactoryClass's _M_delete_node 0x4E6D00); destroy() / "
         "_Destroy(), a function template, give VC6's scalar deleting destructor (push 0; call ??_G) and inline more "
         "(H6: KVListClass's destructor 0x4B6520 and ComboFileFactoryClass's 0x4E5230 exact) */\n"
         '  void _M_destroy_val(_Val* __p) { __p->~_Val(); }  // NAME 2: describes what it does\n'
         '  void _M_delete_node(_Node* __n)\n  {\n    _M_destroy_val(&__n->_M_val);\n'),
        ('      vector<_Node*, _All> __tmp(__n, (_Node*)(0),\n                                 _M_buckets.get_allocator());',
         '      vector<_Node*, _Bucket_allocator<_Node*> > __tmp(__n, (_Node*)(0));  ' + TAG + 'a default allocator: the client copies no allocator byte from the buckets (0x4B7B80) */'),
        ('            const _EqualKey&   __eql,\n            const allocator_type& __a = allocator_type())\n'
         '    : __HASH_ALLOC_INIT(__a)\n      _M_hash(__hf),',
         '            const _EqualKey&   __eql)  ' + TAG + "no allocator argument: the client's out-of-line copies take "
         'three (ret 0xC: buff_database.cpp 0x6778A0, tutorial_manager.cpp 0x6AE250) */\n'
         '    : _M_hash(__hf),'),
        # VC6 refuses `typename` inside the pair<> of an out-of-class member's return type once the member is
        # instantiated (C2899); without it VC6 takes the dependent name as a type (P-H7-1)
        ('pair<typename hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator, bool> \n'
         'hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>\n  ::insert_unique_noresize(',
         'pair<hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator, bool>  ' + TAG + 'no typename (C2899) */\n'
         'hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>\n  ::insert_unique_noresize('),
        ('pair<typename hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator,\n'
         '     typename hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator> \n',
         'pair<hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator,  ' + TAG + 'no typename (C2899) */\n'
         '     hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::iterator>\n'),
        ('pair<typename hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::const_iterator, \n'
         '     typename hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::const_iterator> \n',
         'pair<hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::const_iterator,  ' + TAG + 'no typename (C2899) */\n'
         '     hashtable<_Val,_Key,_HF,_Ex,_Eq,_All>::const_iterator>\n'),
    ],
    'stl_hash_map.h': [
        ('#include <concept_checks.h>\n', ''),
        ('#else /* __STL_MEMBER_TEMPLATES */\n  friend bool __STD_QUALIFIER\n'
         '  operator== __STL_NULL_TMPL_ARGS (const hash_map&, const hash_map&);\n',
         '#else /* __STL_MEMBER_TEMPLATES */\n  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('#else /* __STL_MEMBER_TEMPLATES */\n  friend bool __STD_QUALIFIER\n'
         '  operator== __STL_NULL_TMPL_ARGS (const hash_multimap&,const hash_multimap&);\n',
         '#else /* __STL_MEMBER_TEMPLATES */\n  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
    ],
    'stl_hash_set.h': [
        ('#include <concept_checks.h>\n', ''),
        ('#else /* __STL_MEMBER_TEMPLATES */\n  friend bool __STD_QUALIFIER\n'
         '  operator== __STL_NULL_TMPL_ARGS (const hash_set&, const hash_set&);\n',
         '#else /* __STL_MEMBER_TEMPLATES */\n  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('#else /* __STL_MEMBER_TEMPLATES */\n  friend bool __STD_QUALIFIER\n'
         '  operator== __STL_NULL_TMPL_ARGS (const hash_multiset&,const hash_multiset&);\n',
         '#else /* __STL_MEMBER_TEMPLATES */\n  ' + TAG + 'no friend operator== (VC6 has no <> friends) */\n'),
        ('      pair<typename _Ht::iterator, bool> __p = _M_ht.insert_unique(__obj);\n',
         '      pair<_Ht::iterator, bool> __p = _M_ht.insert_unique(__obj);  ' + TAG + 'no typename (C2899) */\n'),
        ('    pair<typename _Ht::iterator, bool> __p = \n',
         '    pair<_Ht::iterator, bool> __p =  ' + TAG + 'no typename (C2899) */ \n'),
    ],
}

HEAD = ('/*\n * libs/sgistl (D87): SGI STL 3.3 (2000), adapted for VC6 as the Earth & Beyond client\'s\n'
        ' * hash_map. The changes are marked "VC6 (E&B, D87)"; tools/vc6/sgistl_adapt.py made them.\n'
        ' * The types and member functions that reach decorated names carry SGI STL 3.0\'s identifiers\n'
        ' * (ID30: the client\'s thunk order spells them so, docs/binary.md 5.11; the code stays 3.3\'s).\n */\n')

# SGI STL 3.0's identifiers (2026-11-30): the thunk order hashes retail's hash-container members in 3.0's spelling
# (52 slots of the nine instantiations whose value types are retail's, tools/re/thunknames/stl30.py); only names
# that reach a decorated name (types, member functions) change; data members and the code stay 3.3's.
ID30 = [('_Hashtable_const_iterator', '__hashtable_const_iterator'), ('_Hashtable_iterator', '__hashtable_iterator'),
        ('_Hashtable_node', '__hashtable_node'), ('_Select1st', 'select1st'), ('_Identity', 'identity'),
        ('_M_new_node', 'new_node'), ('_M_delete_node', 'delete_node'), ('_M_bkt_num_key', 'bkt_num_key'),
        ('_M_bkt_num', 'bkt_num'), ('_M_initialize_buckets', 'initialize_buckets'), ('_M_next_size', 'next_size'),
        ('_M_copy_from', 'copy_from'), ('_M_erase_bucket', 'erase_bucket')]


def id30(text):
    for old, new in ID30:
        text = re.sub(r'\b' + old + r'\b', new, text)
    return text


# Every occurrence: the containers' constructors call the table's three-argument constructor (above);
# the containers have no get_allocator() either, as the table has none (H6: with the containers' own,
# 0x6FB1E0's two stack slots swapped again once the tree moved on, see the table's edit above)
GET_ALLOCATOR = ('  allocator_type get_allocator() const { return _M_ht.get_allocator(); }\n',
                 '  ' + TAG + 'no get_allocator(): the table has none */\n')
REPLACE_ALL = {
    'stl_hash_map.h': [('key_equal(), allocator_type())', 'key_equal())'), GET_ALLOCATOR],
    'stl_hash_set.h': [('key_equal(), allocator_type())', 'key_equal())'), GET_ALLOCATOR],
}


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
        text = HEAD + id30(text)
        with open(os.path.join(DST, name), 'wb') as f:
            f.write(text.encode('ascii'))
        print(name, 'written')


if __name__ == '__main__':
    main()
