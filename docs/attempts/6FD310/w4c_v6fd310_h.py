HYPOTHESIS = ('0x6FD310 h (tree: pool helper + generator-first + the find returning NULL after its assert: 27 rows): the client places each Cast-success path '
              '(cmp [eax+0x70], ebx; jbe NULL; mov ebp, eax; jmp) between the pool loop and the memset: mark-test / store / branch forms inside the helper')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FD310'
ADDRESS = 0x6FD310

src = open('app/client/co.cpp', encoding='utf-8').read()
i = src.index('static inline void Unknown_Damage_Pool(')
j = src.index('\t// NAME 1: neutral (D10): one damage pool of 0x6FD310', i)
H = src[i:j]
MK = 'if (t && t->Unknown70 <= 1) t = NULL; array = t; '
assert H.count(MK) == 1
LOOP = 'if (t) { for (int i = 0; i < count; i++) changed[i] = t->Children[i]->Unknown70 > 1; } else { memset(changed, 0, count); }'
assert H.count(LOOP) == 1
def h(mk=MK, loop=LOOP):
    return [(H, H.replace(MK, mk).replace(LOOP, loop))]
L2 = 'if (!t) { memset(changed, 0, count); } else { for (int i = 0; i < count; i++) changed[i] = t->Children[i]->Unknown70 > 1; }'
FORMS = {
    'tern': h('array = t = (t && t->Unknown70 > 1) ? t : NULL; '),
    'chain': h('if (t && t->Unknown70 <= 1) t = NULL; '.replace('t = NULL; ', 't = NULL; ') + 'array = t; '),
    'ifelse': h('if (t && t->Unknown70 > 1) array = t; else array = t = NULL; '),
    'arr': h('array = (t && t->Unknown70 > 1) ? t : NULL; t = array; '),
    'neg': h(loop=L2),
    'arrloop': h('if (t && t->Unknown70 <= 1) t = NULL; ', 'if ((array = t) != NULL) { for (int i = 0; i < count; i++) changed[i] = t->Children[i]->Unknown70 > 1; } else { memset(changed, 0, count); }'),
    'ret': h('if (t && t->Unknown70 <= 1) t = NULL; array = t; ', LOOP.replace('if (t) {', 'if (t) {').replace('} else {', '} else {')),
}
del FORMS['chain'], FORMS['ret']
