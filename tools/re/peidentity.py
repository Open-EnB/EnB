"""The executable's identity against retail client.exe: imports, resources and the section set (IMG-04).

Harness builder, 2026-12-14 (EnB-TestBench's docs/test-plan.md IMG-04). Three parts of a PE image are compared with retail's
(clientimage.IMAGE_CLIENT, either retail image: they share imports, resources and sections, D287):

  sections   the section table's names in order, with their characteristics (RVAs and sizes are not compared:
             imagediff.py measures the bytes)
  imports    the import descriptors' DLL order, each DLL's names in thunk order, and each name's IAT RVA
  resources  every resource (type, name, language) in tree order, its data RVA and its bytes

Two profiles. `exact` (the exact build, `build.py link --program client-exact`, D286): every item equal, nothing
listed. `client` (the one client build, `build.py link --program client`): the differences its link options give
by design are listed below (CLIENT_INTENDED) with their reasons; anything else is an unlisted difference. A listed
difference that no longer occurs is reported `stale` (the list is out of date: edit CLIENT_INTENDED) and fails too,
so the list stays the image's own account. The profile follows the file name (`client-exact` in it: exact) unless
`--profile` names one.

    python tools/re/peidentity.py build/programs/client-exact/client-exact.exe        expected: equal
    python tools/re/peidentity.py build/programs/client/client.exe                    expected: listed only
    python tools/re/peidentity.py OURS.exe --profile client --client OTHER_RETAIL.exe

Exit 0: equal, or only listed differences; 1: an unlisted or stale difference; 2: an unreadable image.
Tests: test_peidentity.py (no image needed).
"""
import argparse
import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clientimage  # noqa: E402
import rsrc  # noqa: E402

# The one client build's intended differences (D286: the one client build keeps its own link: app.lib and the
# libraries only, no object on the link line, the default /OPT:REF, a fixed base, no resources). Measured
# 2026-12-14 against retail (b30b21fe, the one client build of HEAD d5fdc5f6b): 348 of 423 imports from 16 of 17
# DLLs, sections .text .rdata .data.
CLIENT_INTENDED = {
    # Not built: a library-only, non-incremental link; .idata merged into .rdata (VC6 LINK's default without
    # /incremental), no .reloc (/fixed, the default for an exe), no .rsrc (no .res on the link line).
    'sections_missing': ['.idata', '.rsrc', '.reloc'],
    # No .res is linked: retail's 12 (TYPELIB 1, DIALOG 9, STRING 1, VERSION 1) are all absent.
    'resources_absent': True,
    # The one client build's import table is its own link's: DLL order, name order and IAT RVAs are not retail's.
    'import_order_and_iat': True,
    # Imports retail has and the one client build lacks: their only callers are functions the library-only link
    # never pulls in or /OPT:REF discards (LNK4089 for DDRAW.dll), the code EnB-TestBench's docs/test-plan.md §4 lists as out of
    # reach in retail among them (AVI capture, DirectDraw, AIL_open_3D_listener, the GDI HTML viewer).
    'imports_missing': {
        'ADVAPI32.DLL': ['RegDeleteKeyA', 'RegDeleteValueA', 'RegEnumKeyExA', 'RegEnumValueA', 'RegQueryInfoKeyA',
                         'RegQueryValueExW', 'RegSetValueExW'],
        'AVIFIL32.DLL': ['AVIFileCreateStreamA', 'AVIFileExit', 'AVIFileInit', 'AVIFileOpenA', 'AVIFileRelease',
                         'AVIStreamRelease', 'AVIStreamSetFormat'],
        'DDRAW.DLL': ['DirectDrawCreate'],
        'GDI32.DLL': ['CreateFontIndirectA', 'CreateRectRgn', 'DPtoLP', 'GetObjectA', 'GetTextExtentPoint32A',
                      'ModifyWorldTransform', 'RestoreDC', 'SaveDC', 'SelectClipRgn', 'SetBkMode', 'SetGraphicsMode',
                      'SetTextAlign', 'SetViewportOrgEx', 'SetWindowOrgEx', 'TextOutA'],
        'KERNEL32.DLL': ['CreateMailslotA', 'CreateProcessA', 'EnumSystemLocalesA', 'FatalAppExitA', 'FindResourceA',
                         'FindResourceW', 'GetLocaleInfoA', 'GetLocaleInfoW', 'GetMailslotInfo', 'GetTempFileNameA',
                         'GetTempPathA', 'GetUserDefaultLCID', 'GlobalHandle', 'GlobalLock', 'GlobalUnlock',
                         'IsValidCodePage', 'IsValidLocale', 'LoadResource', 'LockResource', 'MoveFileA',
                         'ReleaseMutex', 'ResetEvent', 'SetConsoleCtrlHandler', 'SetConsoleCursorPosition',
                         'SetCurrentDirectoryA', 'SizeofResource', 'TlsFree', 'lstrlenW'],
        'MSS32.DLL': ['_AIL_open_3D_listener@4'],
        'OLEAUT32.DLL': ['CreateErrorInfo', 'SetErrorInfo', 'VariantChangeType', 'VariantInit'],
        'SHELL32.DLL': ['SHBrowseForFolderA', 'SHGetMalloc', 'SHGetPathFromIDListA'],
        'USER32.DLL': ['DrawTextA', 'DrawTextW', 'GetActiveWindow', 'GetWindowPlacement', 'IntersectRect', 'SetCursor',
                       'SetRect', 'wsprintfA'],
        'WS2_32.DLL': ['getsockopt'],
    },
}
PROFILES = {'exact': {}, 'client': CLIENT_INTENDED}


def describe(data):
    """dict(sections, imports, resources) of a PE32 image's bytes.
    sections: [(name, characteristics, rva, vsize)]; imports: [(dll, [(name, iat_rva)])] in descriptor order;
    resources: [(type, name, lang, data_rva, sha256)] in tree order."""
    import pefile
    pe = pefile.PE(data=data, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = [(s.Name.rstrip(b'\0').decode('latin1'), s.Characteristics, s.VirtualAddress, s.Misc_VirtualSize)
                for s in pe.sections]
    imports = []
    for e in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []):
        imports.append((e.dll.decode('latin1').upper(),
                        [(i.name.decode('latin1') if i.name else f'#{i.ordinal}', i.address - base)
                         for i in e.imports]))
    resources = []
    if rsrc.rsrc_section(data):
        srva, sec = rsrc.rsrc_section(data)
        for r in rsrc.parse(sec, srva)[1]:
            payload = sec[r['data_rva'] - srva:r['data_rva'] - srva + r['size']]
            resources.append((r['type'], r['name'], r['lang'], r['data_rva'], hashlib.sha256(payload).hexdigest()))
    return {'sections': sections, 'imports': imports, 'resources': resources}


def _label(t):
    return rsrc.RT.get(t, str(t)) if isinstance(t, int) else str(t)


def compare(retail, ours, intended):
    """[(status, part, text)]: status 'unlisted' (a difference not in `intended`), 'listed' (one it names) or
    'stale' (one it names that does not occur)."""
    out = []

    def add(listed, part, text):
        out.append(('listed' if listed else 'unlisted', part, text))

    # Sections: names in order and characteristics.
    rs = {s[0]: s for s in retail['sections']}
    os_ = {s[0]: s for s in ours['sections']}
    want_missing = set(intended.get('sections_missing', []))
    for name in rs:
        if name not in os_:
            add(name in want_missing, 'sections', f'{name} missing')
        elif rs[name][1] != os_[name][1]:
            add(False, 'sections', f'{name} characteristics {rs[name][1]:#x} -> {os_[name][1]:#x}')
    for name in os_:
        if name not in rs:
            add(False, 'sections', f'{name} extra')
    for name in sorted(want_missing):
        if name in os_:
            out.append(('stale', 'sections', f'{name} listed missing, present'))
    common = [n for n in rs if n in os_]
    if [n for n in os_ if n in rs] != common:
        add(False, 'sections', 'order ' + ' '.join(os_) + ' (retail ' + ' '.join(rs) + ')')

    # Imports: the set of (dll, name), then order and IAT RVAs.
    rset = {(d, n) for d, names in retail['imports'] for n, _ in names}
    oset = {(d, n) for d, names in ours['imports'] for n, _ in names}
    want = {(d, n) for d, names in intended.get('imports_missing', {}).items() for n in names}
    for d, n in sorted(rset - oset):
        add((d, n) in want, 'imports', f'{d} {n} missing')
    for d, n in sorted(oset - rset):
        add(False, 'imports', f'{d} {n} extra')
    for d, n in sorted(want & oset):
        out.append(('stale', 'imports', f'{d} {n} listed missing, present'))
    for d, n in sorted(want - rset):
        out.append(('stale', 'imports', f'{d} {n} listed missing, not in retail'))
    order_listed = bool(intended.get('import_order_and_iat'))
    rdlls = [d for d, _ in retail['imports']]
    odlls = [d for d, _ in ours['imports']]
    if [d for d in odlls if d in rdlls] != [d for d in rdlls if d in odlls]:
        add(order_listed, 'imports', 'DLL order differs')
    riat = {(d, n): a for d, names in retail['imports'] for n, a in names}
    rord = {d: [n for n, _ in names] for d, names in retail['imports']}
    moved = 0
    for d, names in ours['imports']:
        mine = [n for n, _ in names if (d, n) in rset]
        if mine != [n for n in rord.get(d, []) if (d, n) in oset]:
            add(order_listed, 'imports', f'{d} name order differs')
        moved += sum(1 for n, a in names if (d, n) in riat and riat[d, n] != a)
    if moved:
        add(order_listed, 'imports', f'{moved} IAT RVAs differ')

    # Resources: (type, name, lang) in tree order, data RVA, bytes.
    if not ours['resources'] and retail['resources']:
        add(bool(intended.get('resources_absent')), 'resources', f"all {len(retail['resources'])} absent")
    else:
        if intended.get('resources_absent') and ours['resources']:
            out.append(('stale', 'resources', 'listed absent, present'))
        rk = {r[:3]: r for r in retail['resources']}
        ok = {r[:3]: r for r in ours['resources']}
        for k, r in rk.items():
            label = f'{_label(k[0])} {k[1]} lang {k[2]}'
            if k not in ok:
                add(False, 'resources', f'{label} missing')
            elif ok[k][4] != r[4]:
                add(False, 'resources', f'{label} bytes differ')
            elif ok[k][3] != r[3]:
                add(False, 'resources', f'{label} data RVA {r[3]:#x} -> {ok[k][3]:#x}')
        for k in ok:
            if k not in rk:
                add(False, 'resources', f'{_label(k[0])} {k[1]} lang {k[2]} extra')
        if [k for k in ok if k in rk] != [k for k in rk if k in ok]:
            add(False, 'resources', 'tree order differs')
    return out


def profile_for(path, given=None):
    if given:
        return given
    return 'exact' if 'client-exact' in os.path.basename(path).lower() else 'client'


def summary(desc):
    n = sum(len(names) for _, names in desc['imports'])
    return (f"sections {' '.join(s[0] for s in desc['sections'])}; imports {n} from {len(desc['imports'])} DLLs; "
            f"resources {len(desc['resources'])}")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('exe')
    ap.add_argument('--client', default=clientimage.IMAGE_CLIENT, help='retail client.exe (either, D287)')
    ap.add_argument('--profile', choices=sorted(PROFILES), help='default: from the file name')
    ap.add_argument('--all', action='store_true', help='print the listed differences one by one')
    a = ap.parse_args(argv)
    try:
        clientimage.ClientImage(a.client)            # the SHA-256 check: either retail client (D287)
        retail = describe(open(a.client, 'rb').read())
        ours = describe(open(a.exe, 'rb').read())
    except Exception as e:  # noqa: BLE001
        print(f'peidentity: {e}')
        return 2
    prof = profile_for(a.exe, a.profile)
    rows = compare(retail, ours, PROFILES[prof])
    print(f'retail  {summary(retail)}')
    print(f'ours    {summary(ours)}  [{a.exe}, profile {prof}]')
    counts = {s: sum(1 for r in rows if r[0] == s) for s in ('listed', 'unlisted', 'stale')}
    for status, part, text in rows:
        if status != 'listed' or a.all:
            print(f'  {status:8} {part:9} {text}')
    bad = counts['unlisted'] + counts['stale']
    verdict = 'EQUAL' if not rows else ('LISTED ONLY' if not bad else 'FAIL')
    print(f"{verdict}: {counts['listed']} listed, {counts['unlisted']} unlisted, {counts['stale']} stale")
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
