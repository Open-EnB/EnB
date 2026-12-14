"""LINK 6.00's import address table order: a model, and its check on an image (image builder IM4C, run 2026-12-13).

    python tools/vc6/idataorder.py IMAGE [--qsort vc6|msvcrt] [--ordinal-after DLL=PREV ...]

THE RULE (measured on LINK.EXE 6.00 and synthetic links on the host; it reproduces client.exe):
* LINK keeps the contributions to `.idata$5` (the IAT; the ILT `.idata$4` runs parallel) as a list in creation order:
  each import's entry as its library member is pulled (the hint / name order, `.idata$6`, which LINK leaves in that
  order), and each DLL's null thunk right after the DLL's first run of pulls (the end of the first library search
  that pulled from it). LINK.EXE 0x40F580 (called from 0x4422A9 for these groups) copies the list into an array,
  sorts it with MSVCRT.dll's qsort by the contribution's module name (`[elem+0x18]+4`: the DLL name, a byte compare,
  comparator 0x40F630) and relinks it. qsort is not stable, so each DLL's IAT is a permutation of its pull order
  that depends on the whole array's key sequence: the forward and backward runs.
* LINK.EXE imports qsort, so the order depends on the msvcrt.dll the linking machine has. The client was linked with
  the VC6-era msvcrt.dll (6.0.8168 / 6.0.8797, the VC6 media's: middle element as pivot): `--qsort vc6` gives every
  DLL the client imports by name exactly (15 of 17; WS2_32 and OLEAUT32 are imported by ordinal, without hint / name
  entries, so their pull order is not in the image). Windows 10 / 11's SysWOW64 msvcrt.dll (7.0.x) sorts with a
  median of three: `--qsort msvcrt` gives the same 15 of 17 for a link with the installed LINK.EXE there. The exact
  link runs tools/vc6/mkenbcrt.py's LINK.EXE, whose msvcrt.dll qsort is 6.0's (C30): its IAT is the client's.
* Ordinal-only DLLs (no hint / name entries) are placed by library order: `--ordinal-after DLL=PREV` puts DLL's
  imports right after PREV's first run (PREV `-`: at the front); the defaults are the client's (ws2_32.lib first,
  comctl32.lib after mss32.lib, oleaut32.lib after wininet.lib).
"""
import argparse
import sys

DEFAULT_ORDINAL_AFTER = {'WS2_32.DLL': None, 'COMCTL32.DLL': 'MSS32.DLL', 'OLEAUT32.DLL': 'WININET.DLL'}


def vc6_qsort(a, cmp):
    """MSVCRT.dll 6.0's qsort (VC6's qsort.c: CUTOFF 8, the middle element as pivot, shortsort selecting the max)."""
    a = list(a)
    if len(a) < 2:
        return a

    def shortsort(lo, hi):
        while hi > lo:
            mx = lo
            for p in range(lo + 1, hi + 1):
                if cmp(a[p], a[mx]) > 0:
                    mx = p
            a[mx], a[hi] = a[hi], a[mx]
            hi -= 1
    lostk, histk = [], []
    lo, hi = 0, len(a) - 1
    while True:
        size = hi - lo + 1
        if size <= 8:
            shortsort(lo, hi)
        else:
            mid = lo + size // 2
            a[mid], a[lo] = a[lo], a[mid]
            loguy, higuy = lo, hi + 1
            while True:
                loguy += 1
                while loguy <= hi and cmp(a[loguy], a[lo]) <= 0:
                    loguy += 1
                higuy -= 1
                while higuy > lo and cmp(a[higuy], a[lo]) >= 0:
                    higuy -= 1
                if higuy < loguy:
                    break
                a[loguy], a[higuy] = a[higuy], a[loguy]
            a[lo], a[higuy] = a[higuy], a[lo]
            if higuy - 1 - lo >= hi - loguy:
                if lo + 1 < higuy:
                    lostk.append(lo)
                    histk.append(higuy - 1)
                if loguy < hi:
                    lo = loguy
                    continue
            else:
                if loguy < hi:
                    lostk.append(loguy)
                    histk.append(hi)
                if lo + 1 < higuy:
                    hi = higuy - 1
                    continue
        if lostk:
            lo, hi = lostk.pop(), histk.pop()
        else:
            return a


def msvcrt_qsort(a, cmp):
    """MSVCRT.dll 7.0's qsort (Windows XP+; the median of three of lo, mid and hi), as SysWOW64's msvcrt.dll sorts."""
    a = list(a)
    if len(a) < 2:
        return a

    def swap(i, j):
        a[i], a[j] = a[j], a[i]

    def shortsort(lo, hi):
        while hi > lo:
            mx = lo
            for p in range(lo + 1, hi + 1):
                if cmp(a[p], a[mx]) > 0:
                    mx = p
            swap(mx, hi)
            hi -= 1
    lostk, histk = [], []
    lo, hi = 0, len(a) - 1
    while True:
        size = hi - lo + 1
        if size <= 8:
            shortsort(lo, hi)
        else:
            mid = lo + size // 2
            if cmp(a[lo], a[mid]) > 0:
                swap(lo, mid)
            if cmp(a[lo], a[hi]) > 0:
                swap(lo, hi)
            if cmp(a[mid], a[hi]) > 0:
                swap(mid, hi)
            loguy, higuy = lo, hi
            while True:
                if mid > loguy:
                    loguy += 1
                    while loguy < mid and cmp(a[loguy], a[mid]) <= 0:
                        loguy += 1
                if mid <= loguy:
                    loguy += 1
                    while loguy <= hi and cmp(a[loguy], a[mid]) <= 0:
                        loguy += 1
                higuy -= 1
                while higuy > mid and cmp(a[higuy], a[mid]) > 0:
                    higuy -= 1
                if higuy < loguy:
                    break
                swap(loguy, higuy)
                if mid == higuy:
                    mid = loguy
            higuy += 1
            if mid < higuy:
                higuy -= 1
                while higuy > mid and cmp(a[higuy], a[mid]) == 0:
                    higuy -= 1
            if mid >= higuy:
                higuy -= 1
                while higuy > lo and cmp(a[higuy], a[mid]) == 0:
                    higuy -= 1
            if higuy - lo >= hi - loguy:
                if lo < higuy:
                    lostk.append(lo)
                    histk.append(higuy)
                if loguy < hi:
                    lo = loguy
                    continue
            else:
                if loguy < hi:
                    lostk.append(loguy)
                    histk.append(hi)
                if lo < higuy:
                    hi = higuy
                    continue
        if lostk:
            lo, hi = lostk.pop(), histk.pop()
        else:
            return a


QSORTS = {'vc6': vc6_qsort, 'msvcrt': msvcrt_qsort}
NULL = '<null thunk>'


def contributions(pulls):
    """PULLS [(dll, name)] in pull order -> the .idata$5 list: each DLL's null thunk after its first run."""
    out, seen = [], set()
    for k, (dll, name) in enumerate(pulls):
        out.append((dll, name))
        if dll not in seen and (k + 1 == len(pulls) or pulls[k + 1][0] != dll):
            seen.add(dll)
            out.append((dll, NULL))
    return out


def iat_order(pulls, qsort='vc6'):
    """{dll: [names in IAT order]} for imports pulled in the order PULLS [(dll, name)] (dll as the import names it)."""
    key = lambda c: c[0].encode('latin1')
    srt = QSORTS[qsort](contributions(pulls), lambda x, y: (key(x) > key(y)) - (key(x) < key(y)))
    out = {}
    for dll, name in srt:
        if name != NULL:
            out.setdefault(dll, []).append(name)
    return out


def image_imports(path):
    """[(dll, name or '#ordinal', hint/name RVA or 0, IAT index)] of an image."""
    import pefile
    pe = pefile.PE(path, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    out = []
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        for k, i in enumerate(d.imports):
            out.append((d.dll.decode(), i.name.decode() if i.name else '#%d' % i.ordinal, i.hint_name_table_rva or 0, k))
    pe.close()
    return out


def pull_order(imports, ordinal_after=None):
    """The pull order of an image's imports: hint / name order, ordinal-only DLLs placed by ORDINAL_AFTER."""
    ordinal_after = DEFAULT_ORDINAL_AFTER if ordinal_after is None else ordinal_after
    named = [(d, n) for d, n, hn, _ in sorted((x for x in imports if x[2]), key=lambda x: x[2])]
    ords = {}
    for d, n, hn, k in sorted(imports, key=lambda x: x[3]):
        if not hn:
            ords.setdefault(d.upper(), []).append((d, n))
    out = [x for d, after in ordinal_after.items() if after is None for x in ords.get(d, [])]
    done = set()
    for k, (d, n) in enumerate(named):
        out.append((d, n))
        if (k + 1 == len(named) or named[k + 1][0] != d) and d.upper() not in done:
            done.add(d.upper())
            out += [x for od, after in ordinal_after.items() if after == d.upper() for x in ords.get(od, [])]
    placed = {d for d, _ in out}
    out += [x for d, xs in ords.items() if xs[0][0] not in placed for x in xs]
    return out


def check(path, qsort='vc6', ordinal_after=None):
    """{dll: (exact?, places equal, n)}: the model's IAT order against the image's."""
    imports = image_imports(path)
    pred = iat_order(pull_order(imports, ordinal_after), qsort)
    res = {}
    for d in dict.fromkeys(x[0] for x in imports):
        want = [n for dd, n, _, _ in sorted((x for x in imports if x[0] == d), key=lambda x: x[3])]
        got = pred.get(d, [])
        res[d] = (got == want, sum(a == b for a, b in zip(got, want)), len(want))
    return res


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('image')
    p.add_argument('--qsort', choices=sorted(QSORTS), default='vc6')
    p.add_argument('--ordinal-after', action='append', default=[], metavar='DLL=PREV')
    a = p.parse_args()
    oa = dict(DEFAULT_ORDINAL_AFTER)
    for spec in a.ordinal_after:
        d, prev = spec.split('=')
        oa[d.upper()] = None if prev in ('', '-') else prev.upper()
    res = check(a.image, a.qsort, oa)
    print('%d of %d DLLs exact (qsort %s)' % (sum(v[0] for v in res.values()), len(res), a.qsort))
    for d, (ok, same, n) in res.items():
        print('  %-14s %s %d of %d in place' % (d, 'exact' if ok else 'off  ', same, n))


if __name__ == '__main__':
    main()
