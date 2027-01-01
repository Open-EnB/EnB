r"""VC6's inline decisions for a unit, one line per call site, with the numbers the compiler decides by.

    python tools/vc6/inlinetrace.py show UNIT.cpp CALLER [--depth N] [--text FILE] [--include DIR]...
                                                 the sites of every function whose mangled name contains CALLER
    python tools/vc6/inlinetrace.py cost UNIT.cpp NAME [--text FILE] [--include DIR]...
                                                 the cost of every callee whose mangled name contains NAME
    python tools/vc6/inlinetrace.py check UNIT.cpp...
                                                 the rule below replayed against what the compiler did, with its null
    python tools/vc6/inlinetrace.py fit UNIT.cpp HELPER [--text FILE] [--include DIR]...
                                                 could HELPER's body stand written out in its callers? The budgets that
                                                 give each caller's own verdicts with the helper a layer, and without
        --text FILE        compile FILE's text as the unit (a variant; the tree is not touched)
        --include DIR      a folder of header variants, searched first (emitorder.py's)

THE RULE (read in C2.DLL 12.00.8804: the entry 0x1073B588, the loop over a body's call sites 0x1073B633).
    cost(f)      a word the front end (C1XX.DLL) writes with each function's symbol; C2 keeps it at symbol + 0x6D
    expand(body, budget, depth), from expand(f, min(max(2 * cost(f), 1000), 35000), 1):
        sites = the calls of the body, in source order; left = their number
        for each site:
            refused when cost > budget and cost > 40, or when the unit-wide sum for f is over 35000,
                or when depth is over the site's inline_depth, or when the arguments do not fit
            budget -= cost when cost > 40 (a callee of 40 or less is always taken and is free)
            budget -= what expand(callee, budget / left, depth + 1) spent
            left -= 1 (refused sites too, after the division)
So a nested call is refused when its cost is over (the budget left / the sites left, this one included): more sites
behind a place, or more spent before it, send its nested calls out of line; what stands behind a place counts only as
sites. __forceinline (flag 0x2000) is neither refused nor charged.

Host VC6 only, in a compiler copy of its own (.work/inlinetrace/bin: C2.DLL there is a stand-in that loads the real one
as C2X.DLL and hooks 0x1073BBA9 in memory); changes nothing in the VC6 install.
"""
import argparse
import collections
import contextlib
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
WORK = os.path.join(REPO, '.work', 'inlinetrace')
sys.path.insert(0, HERE)
import lagmodel     # noqa: E402

FREE, LEAST, MOST = 40, 1000, 35000
PROXY = r'''
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (__stdcall *PASS)(int, char **, void *);
typedef void (__stdcall *ABORT)(int);
static FILE *out;
static DWORD delta, back;
#define AT(a) (*(DWORD *)(a))
static const char *name(DWORD symbol)
{
	if (IsBadReadPtr((void *)symbol, 0x77) || IsBadStringPtr((char *)AT(symbol + 0x18), 4096)) return "?";
	return (char *)AT(symbol + 0x18);
}
/* r: pushad's eight registers, the flags, then the loop's stack */
static void __cdecl note(DWORD *r)
{
	DWORD *s = r + 9, callee = r[0], site = r[4], caller = AT(s[0x1C / 4]);
	if (!out) return;
	fprintf(out, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s\t%s\n", (int)s[0x34 / 4], (int)(AT(site + 8) & 0xFF),
		(int)*(short *)(caller + 0x6D), (int)*(short *)(callee + 0x6D), (int)s[0x48 / 4], (int)s[0x30 / 4],
		(int)AT(0x1079F234 + delta), (int)r[6], (int)((AT(callee + 0x73) >> 13) & 1), name(caller), name(callee));
}
static __declspec(naked) void hook(void)
{
	__asm {
		pushfd
		pushad
		push esp
		call note
		add esp, 4
		popad
		popfd
		mov eax, dword ptr [ebx + 8]
		mov edx, dword ptr [esp + 0x34]
		jmp dword ptr [back]
	}
}
__declspec(dllexport) int __stdcall InvokeCompilerPass(int argc, char **argv, void *x)
{
	static unsigned char was[7] = { 0x8B, 0x43, 0x08, 0x8B, 0x54, 0x24, 0x34 };
	char path[MAX_PATH], *log = getenv("INLINETRACE");
	unsigned char *at;
	HMODULE real;
	DWORD old;
	int result;
	GetModuleFileName(GetModuleHandle("C2.DLL"), path, MAX_PATH);
	strcpy(strrchr(path, '\\') + 1, "C2X.DLL");
	real = LoadLibrary(path);
	delta = (DWORD)real - 0x10700000;
	at = (unsigned char *)(0x1073BBA9 + delta);
	if (log && !back && !memcmp(at, was, 7) && VirtualProtect(at, 7, PAGE_EXECUTE_READWRITE, &old)) {
		out = fopen(log, "w");
		back = (DWORD)at + 7;
		at[0] = 0xE9;
		*(DWORD *)(at + 1) = (DWORD)hook - (DWORD)(at + 5);
		at[5] = at[6] = 0x90;
	}
	result = ((PASS)GetProcAddress(real, "_InvokeCompilerPass@12"))(argc, argv, x);
	if (out) { fclose(out); out = 0; }
	return result;
}
__declspec(dllexport) void __stdcall AbortCompilerPass(int a)
{
	HMODULE h = GetModuleHandle("C2X.DLL");
	if (h) ((ABORT)GetProcAddress(h, "_AbortCompilerPass@4"))(a);
}
'''

Site = collections.namedtuple('Site', 'depth limit caller_cost cost budget left total fits forced caller callee')


def compiler():
    """The folder of the compiler copy with the hooked C2.DLL; made on first use (emitorder.compiler's way)."""
    d = os.path.join(WORK, 'bin')
    if os.path.exists(os.path.join(d, 'C2.DLL')):
        return d
    src = os.path.join(lagmodel.vc6_root(), 'VC98', 'BIN')
    tmp = f'{d}.new{os.getpid()}'
    os.makedirs(tmp)
    for f in os.listdir(src):
        if f.lower().endswith(('.exe', '.dll', '.err')):
            shutil.copy(os.path.join(src, f), os.path.join(tmp, 'C2X.DLL' if f.lower() == 'c2.dll' else f))
    p = os.path.join(WORK, f'proxy{os.getpid()}')
    os.makedirs(p)
    with open(os.path.join(p, 'proxy.c'), 'w') as f:
        f.write(PROXY)
    with open(os.path.join(p, 'proxy.def'), 'w') as f:
        f.write('LIBRARY C2\n')
    r = subprocess.run('cl /nologo /LD /MT proxy.c proxy.def /FeC2.DLL', cwd=p, env=lagmodel.cl_env(),
                       capture_output=True, text=True, shell=True)
    if r.returncode:
        raise RuntimeError(r.stdout + r.stderr)
    shutil.copy(os.path.join(p, 'C2.DLL'), tmp)
    shutil.rmtree(p, ignore_errors=True)
    try:
        os.rename(tmp, d)
    except OSError:     # another run finished its copy first: use that one
        if not os.path.exists(os.path.join(d, 'C2.DLL')):
            raise
        shutil.rmtree(tmp, ignore_errors=True)
    return d


@contextlib.contextmanager
def tracing(log):
    bin_, plain = compiler(), lagmodel.cl_env

    def env():
        e = plain()
        e['PATH'] = bin_ + ';' + e['PATH']
        e['INLINETRACE'] = log
        return e
    lagmodel.cl_env = env
    try:
        yield
    finally:
        lagmodel.cl_env = plain


def trace(path, text=None, tag=None, includes=()):
    """(the object's path, [Site]) of one compile of PATH."""
    path = os.path.abspath(path)
    tag = tag or os.path.basename(path)[:-4]
    os.makedirs(os.path.join(WORK, 'units'), exist_ok=True)
    log = os.path.join(WORK, 'units', f'{tag}.tsv')
    if os.path.exists(log):
        os.remove(log)
    with tracing(log):
        if text is None:
            with open(path, encoding='utf-8') as f:
                text = f.read()
        obj = lagmodel.compile_unit(path, text, tag + '__inline', '', list(includes))
    with open(log, encoding='latin-1') as f:
        rows = [line.rstrip('\n').split('\t') for line in f]
    return obj, [Site(*map(int, r[:9]), r[9], r[10]) for r in rows]


def taken(s):
    """The rule's verdict on one site from the numbers the compiler holds there."""
    if s.depth > s.limit or not s.fits:
        return False
    return bool(s.forced) or ((s.cost <= FREE or s.cost <= s.budget) and s.total <= MOST)


def functions(sites):
    """The trace cut into the functions C2 expanded: [(caller, [Site])]."""
    out = []
    for s in sites:
        if s.depth == 1 and (not out or out[-1][0] != s.caller or s.left >= out[-1][2]):
            out.append([s.caller, [], s.left])
        if s.depth == 1:
            out[-1][2] = s.left
        out[-1][1].append(s)
    return [(c, rows) for c, rows, _ in out]


def replay(rows, free=FREE, divide=True):
    """The budgets the rule gives for one function's trace: [(predicted budget, Site)]. Only the costs, the site counts
    and the order are read from the trace; every budget is worked out. The null calls it with divide=False."""
    out, at = [], 0
    top = min(max(2 * rows[0].caller_cost, LEAST), MOST)

    def expand(budget, depth):
        nonlocal at
        start = budget
        while at < len(rows) and rows[at].depth == depth:
            s = rows[at]
            at += 1
            out.append((budget, s))
            verdict = taken(s._replace(budget=budget))
            if verdict:
                if s.cost > free and not s.forced:
                    budget -= s.cost
                # C's division: towards zero
                share = int(budget / s.left) if divide and s.left else budget
                spent = expand(share, depth + 1)
                if not s.forced:
                    budget -= spent
            if at < len(rows) and rows[at].depth == depth and rows[at].left >= s.left:
                break       # another body of the same depth
        return start - budget
    expand(top, 1)
    return out


def tree(rows):
    """A function's sites as [[Site, taken, [nested]]]."""
    root = []
    stack = [(0, root)]
    for s in rows:
        while stack[-1][0] >= s.depth:
            stack.pop()
        node = [s, taken(s), []]
        stack[-1][1].append(node)
        stack.append((s.depth, node[2]))
    return root


def flatten(nodes, is_helper):
    """(the tree with every expanded helper replaced by the sites of its body, the number replaced)."""
    out, n = [], 0
    for s, verdict, kids in nodes:
        kids, k = flatten(kids, is_helper)
        n += k
        if verdict and is_helper(s.callee):
            out += kids
            n += 1
        else:
            out.append([s, verdict, kids])
    return out, n


def same_verdicts(nodes, budget):
    """What the sites spend when BUDGET gives every one the verdict it has; None when one comes out otherwise."""
    start = budget
    for i, (s, verdict, kids) in enumerate(nodes):
        if s.fits and s.depth <= s.limit and s.total <= MOST:       # else refused whatever the budget is
            if (bool(s.forced) or s.cost <= FREE or s.cost <= budget) != verdict:
                return None
        if not verdict:
            continue
        if s.cost > FREE and not s.forced:
            budget -= s.cost
        spent = same_verdicts(kids, int(budget / (len(nodes) - i)))
        if spent is None:
            return None
        if not s.forced:
            budget -= spent
    return start - budget


def fits(nodes, step=2):
    """[(first, last)]: the budgets from LEAST to MOST that leave every verdict as it is."""
    out = []
    for budget in range(LEAST, MOST + 1, step):
        if same_verdicts(nodes, budget) is not None:
            if out and out[-1][1] == budget - step:
                out[-1][1] = budget
            else:
                out.append([budget, budget])
    return [tuple(r) for r in out]


def cmd_fit(a):
    _, sites = trace(a.unit, source(a), a.tag, a.include)
    shown = 0
    for caller, rows in functions(sites):
        nodes = tree(rows)
        flat, n = flatten(nodes, lambda callee: a.name in callee)
        if not n:
            continue
        shown += 1
        text = [', '.join(f'{x}-{y}' for x, y in fits(t)) or 'none' for t in (nodes, flat)]
        print(f'{caller}: {n} expanded, budget {min(max(2 * rows[0].caller_cost, LEAST), MOST)}')
        print(f'  a layer: {text[0]}')
        print(f'  written out: {text[1]}')
    if not shown:
        raise SystemExit(f'no function expands a callee named like {a.name}')


def cmd_check(a):
    for unit in a.units:
        _, sites = trace(unit)
        line = []
        for what, kw in (('rule', {}), ('null: no division', {'divide': False}), ('null: nothing free', {'free': 0})):
            right = n = 0
            for _, rows in functions(sites):
                got = replay(rows, **kw)
                n += len(rows)
                right += sum(b == s.budget for b, s in got)
            line.append(f'{what} {right}/{n}')
        print(f'{os.path.basename(unit)}: budgets ' + ', '.join(line))


def source(a):
    if not a.text:
        return None
    with open(a.text, encoding='utf-8') as f:
        return f.read()


def cmd_show(a):
    _, sites = trace(a.unit, source(a), a.tag, a.include)
    shown = 0
    for caller, rows in functions(sites):
        if a.name not in caller:
            continue
        shown += 1
        cost = rows[0].caller_cost
        print(f'{caller}: cost {cost}, budget {min(max(2 * cost, LEAST), MOST)}')
        for s in rows:
            if s.depth <= a.depth:
                print(f'  {"  " * (s.depth - 1)}{"in " if taken(s) else "OUT"} cost {s.cost:4} of {s.budget:5}, left {s.left:3}'
                      f'{" forced" if s.forced else ""}  {s.callee}')
    if not shown:
        raise SystemExit(f'no function with call sites is named like {a.name}')


def cmd_cost(a):
    _, sites = trace(a.unit, source(a), a.tag, a.include)
    costs = {s.callee: s.cost for s in sites}
    costs.update((s.caller, s.caller_cost) for s in sites)
    for n in sorted(costs, key=lambda n: (costs[n], n)):
        if a.name in n:
            print(f'{costs[n]:6}  {n}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    for cmd, f in (('show', cmd_show), ('cost', cmd_cost), ('fit', cmd_fit)):
        p = sub.add_parser(cmd)
        p.add_argument('unit')
        p.add_argument('name')
        p.add_argument('--depth', type=int, default=99)
        p.add_argument('--text')
        p.add_argument('--tag')
        p.add_argument('--include', action='append', default=[])
        p.set_defaults(run=f)
    p = sub.add_parser('check')
    p.add_argument('units', nargs='+')
    p.set_defaults(run=cmd_check)
    a = ap.parse_args()
    a.run(a)


if __name__ == '__main__':
    main()
