"""A VC6 decorated-name parser into a tree with back-references resolved, and the encoder back (SL, 2026-12-04).

Tree of a function name:
  dict(special=None|'0'|'1'|'_G'|'4'..., name=str|None, scope=[frag...] (innermost first), code=char, cv=char|None,
       conv=char, ret=type|None ('@'), args=[type...], end='X'|'@'|'Z')
frag: str | ('tpl', name, (targ...))        targ: type | ('num', text) | ('raw', text)
type: ('prim', code) | ('ptr', head, cv, type) | ('cls', key, (frag...)) | ('enum', digit, (frag...))
      | ('val', cv, type)   (?A.. return qualifier) | ('fptr', head, functype) | ('mptr', head, (frag...), cv, functype)
functype: ('fn', conv, ret|None, (args...), end)
Round trip: enc(parse(s)) == s is checked by the caller; names that fail are left out.
"""


class Bad(Exception):
    pass


PRIM1 = set('CDEFGHIJKMNOXZ')


class Ctx:
    def __init__(self):
        self.names = []
        self.types = []


class P:
    def __init__(self, s):
        self.s, self.i = s, 0
        self.stack = [Ctx()]

    @property
    def c(self):
        return self.stack[-1]

    def peek(self, n=1):
        return self.s[self.i:self.i + n]

    def take(self, n=1):
        if self.i + n > len(self.s):
            raise Bad('end')
        t = self.s[self.i:self.i + n]
        self.i += n
        return t

    def ident(self):
        j = self.s.find('@', self.i)
        if j < 0 or j == self.i:
            raise Bad('ident')
        t = self.s[self.i:j]
        self.i = j + 1
        return t

    def frag(self):
        """One name fragment: identifier, template name or back-reference."""
        ch = self.peek()
        if ch.isdigit():
            self.take()
            k = int(ch)
            if k >= len(self.c.names):
                raise Bad('name backref')
            return self.c.names[k]
        if self.peek(2) == '?$':
            self.take(2)
            f = self.template()
        elif ch == '?':
            raise Bad('nested ?')
        else:
            f = self.ident()
        if len(self.c.names) < 10 and f not in self.c.names:
            self.c.names.append(f)
        return f

    def template(self):
        self.stack.append(Ctx())
        name = self.ident()
        self.c.names.append(name)
        args = []
        while self.peek() != '@':
            if not self.peek():
                raise Bad('template')
            args.append(self.targ())
        self.take()
        self.stack.pop()
        return ('tpl', name, tuple(args))

    def targ(self):
        if self.peek(2) == '$0':
            a = self.i
            self.take(2)
            if self.peek().isdigit():
                self.take()
            else:
                if self.peek() == '?':
                    self.take()
                while self.peek() and self.peek() in 'ABCDEFGHIJKLMNOP':
                    self.take()
                if self.take() != '@':
                    raise Bad('number')
            return ('num', self.s[a:self.i])
        if self.peek() == '$':
            if self.peek(3) == '$$C':
                self.take(3)
                cv = self.take()
                return ('tq', cv, self.type())
            raise Bad('template arg')
        return self.type()

    def qual(self):
        out = []
        while self.peek() != '@':
            if not self.peek():
                raise Bad('qual')
            out.append(self.frag())
        self.take()
        return tuple(out)

    def arg(self):
        """An argument (of a function or a template): a type, or a back-reference to an earlier one."""
        ch = self.peek()
        if ch.isdigit():
            self.take()
            k = int(ch)
            if k >= len(self.c.types):
                raise Bad('type backref')
            return self.c.types[k]
        a = self.i
        t = self.type()
        if self.i - a > 1 and len(self.c.types) < 10 and t not in self.c.types:
            self.c.types.append(t)
        return t

    def type(self):
        c = self.take()
        if c in PRIM1:
            return ('prim', c)
        if c == '_':
            return ('prim', '_' + self.take())
        if c in 'PQRS':
            if self.peek() == '6':
                self.take()
                return ('fptr', c, self.functype())
            if self.peek() == '8':
                self.take()
                q = self.qual()
                cv = self.take()
                return ('mptr', c, q, cv, self.functype())
            cv = self.take()
            if cv not in 'ABCD':
                raise Bad('ptr cv')
            return ('ptr', c, cv, self.type())
        if c in 'AB':
            cv = self.take()
            if cv not in 'ABCD':
                raise Bad('ref cv')
            return ('ptr', c, cv, self.type())
        if c in 'TUV':
            return ('cls', c, self.qual())
        if c == 'W':
            d = self.take()
            return ('enum', d, self.qual())
        if c == '?':
            cv = self.take()
            return ('val', cv, self.type())
        raise Bad('type ' + c)

    def functype(self):
        conv = self.take()
        ret = None
        if self.peek() == '@':
            self.take()
        else:
            ret = self.type()
        args, end = self.arglist()
        if self.take() != 'Z':
            raise Bad('throw')
        return ('fn', conv, ret, tuple(args), end)

    def arglist(self):
        args = []
        if self.peek() == 'X':
            self.take()
            return args, 'X'
        while True:
            if self.peek() == '@':
                self.take()
                return args, '@'
            if self.peek() == 'Z':
                self.take()
                return args, 'Z'
            if not self.peek():
                raise Bad('args')
            args.append(self.arg())

    def function(self):
        if self.take() != '?':
            raise Bad('not decorated')
        special = name = None
        if self.peek() == '?':
            self.take()
            c = self.take()
            if c == '_':
                c += self.take()
            if c == '$' or not (c[0].isalnum() or c[0] == '_'):
                raise Bad('special')
            special = c
        else:
            name = self.frag()
        scope = self.qual()
        code = self.take()
        cv = None
        if code in 'AEIMQU':
            cv = self.take()
        elif code not in 'CKSY':
            raise Bad('code ' + code)
        conv = self.take()
        ret = None
        if self.peek() == '@':
            self.take()
        else:
            ret = self.type()
        args, end = self.arglist()
        if self.take() != 'Z':
            raise Bad('throw')
        if self.i != len(self.s):
            raise Bad('trailing')
        return dict(special=special, name=name, scope=scope, code=code, cv=cv, conv=conv, ret=ret,
                    args=tuple(args), end=end)


def parse(s):
    try:
        return P(s).function()
    except (Bad, IndexError, ValueError):
        return None


class E:
    def __init__(self):
        self.stack = [Ctx()]

    @property
    def c(self):
        return self.stack[-1]

    def frag(self, f):
        if f in self.c.names:
            return str(self.c.names.index(f))
        if len(self.c.names) < 10:
            self.c.names.append(f)
        if isinstance(f, tuple):
            return '?$' + self.template(f)
        return f + '@'

    def template(self, f):
        self.stack.append(Ctx())
        self.c.names.append(f[1])
        s = f[1] + '@' + ''.join(self.targ(a) for a in f[2]) + '@'
        self.stack.pop()
        return s

    def targ(self, a):
        if a[0] == 'num':
            return a[1]
        if a[0] == 'tq':
            return '$$C' + a[1] + self.type(a[2])
        return self.type(a)

    def qual(self, q):
        return ''.join(self.frag(f) for f in q) + '@'

    def arg(self, t):
        if t in self.c.types:
            return str(self.c.types.index(t))
        s = self.type(t)
        if len(s) > 1 and len(self.c.types) < 10:
            self.c.types.append(t)
        return s

    def type(self, t):
        k = t[0]
        if k == 'prim':
            return t[1]
        if k == 'ptr':
            return t[1] + t[2] + self.type(t[3])
        if k == 'cls':
            return t[1] + self.qual(t[2])
        if k == 'enum':
            return 'W' + t[1] + self.qual(t[2])
        if k == 'val':
            return '?' + t[1] + self.type(t[2])
        if k == 'fptr':
            return t[1] + '6' + self.functype(t[2])
        if k == 'mptr':
            return t[1] + '8' + self.qual(t[2]) + t[3] + self.functype(t[4])
        raise Bad(k)

    def functype(self, f):
        _, conv, ret, args, end = f
        return conv + ('@' if ret is None else self.type(ret)) + self.arglist(args, end) + 'Z'

    def arglist(self, args, end):
        if end == 'X':
            return 'X'
        return ''.join(self.arg(a) for a in args) + end

    def function(self, d):
        s = '?'
        if d['special'] is not None:
            s += '?' + d['special']
        else:
            s += self.frag(d['name'])
        s += self.qual(d['scope'])
        s += d['code'] + (d['cv'] or '') + d['conv']
        s += '@' if d['ret'] is None else self.type(d['ret'])
        s += self.arglist(d['args'], d['end']) + 'Z'
        return s


def enc(d):
    return E().function(d)


if __name__ == '__main__':
    import json, sys, collections
    ok = bad = unp = 0
    ex = []
    for s in json.load(open('docs/data/symbols.json')):
        if s['kind'] != 'function' or not s['symbol'].startswith('?'):
            continue
        d = parse(s['symbol'])
        if d is None:
            unp += 1
            if len(ex) < 12:
                ex.append(('unparsed', s['symbol']))
            continue
        e = enc(d)
        if e == s['symbol']:
            ok += 1
        else:
            bad += 1
            if len(ex) < 30:
                ex.append((s['symbol'], e))
    print('round trip ok', ok, 'differs', bad, 'unparsed', unp)
    for x in ex:
        print(x)
