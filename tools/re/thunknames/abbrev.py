"""Abbreviations and case styles of a proposed name, for the hash test (namevote.py hash; tier2 tools may use it).

A model's name is often right in meaning and wrong in spelling: `Set_SP_Current` for the client's `Set_SP_Cur`,
`Set_Relative_Velocity` for `Set_Rel_Vel` (namevote pilot p2, 2026-11-28). The hash settles spelling for free, so
every proposal is also tried with one word swapped for its other spelling (or all of them) and in each case style.
Each variant is one more candidate tried: the caller counts them in the chance.

PAIRS is short form -> long forms; classsearch2.ABBR (class-name parts) is merged in. `python abbrev.py` counts
both spellings among the confirmed names (docs/data/thunk-names.tsv, on slots): which one Westwood wrote.

    from abbrev import spellings          # spellings('Set_SP_Current') -> ['Set_SP_Current', 'Set_SP_Cur', ...]
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

PAIRS = {
    'Cur': ['Current'], 'Curr': ['Current'], 'Dist': ['Distance'], 'Recv': ['Receive', 'Received'],
    'Rel': ['Relative'], 'Vel': ['Velocity'], 'Init': ['Initialize', 'Initialise'], 'Max': ['Maximum'],
    'Min': ['Minimum'], 'Idx': ['Index'], 'Ptr': ['Pointer'], 'Str': ['String'], 'Buf': ['Buffer'],
    'Buff': ['Buffer'], 'Len': ['Length'], 'Cnt': ['Count'], 'Src': ['Source'], 'Dst': ['Destination', 'Dest'],
    'Dest': ['Destination'], 'Tmp': ['Temp', 'Temporary'], 'Temp': ['Temporary'], 'Prev': ['Previous'],
    'Calc': ['Calculate'], 'Gen': ['Generate'], 'Alloc': ['Allocate'], 'Del': ['Delete'], 'Rem': ['Remove'],
    'Disp': ['Display'], 'Res': ['Resolution', 'Resource'], 'Dir': ['Direction', 'Directory'],
    'Param': ['Parameter'], 'Params': ['Parameters'], 'Arg': ['Argument'], 'Args': ['Arguments'],
    'Spec': ['Specification', 'Specular'], 'Stat': ['Statistic', 'Status'], 'Stats': ['Statistics'],
    'Anim': ['Animation'], 'Coord': ['Coordinate'], 'Coords': ['Coordinates'], 'Orient': ['Orientation'],
    'Rot': ['Rotation'], 'Trans': ['Transform', 'Translation'], 'Xform': ['Transform'], 'Tgt': ['Target'],
    'Sel': ['Selected', 'Selection', 'Select'], 'Vis': ['Visible', 'Visibility'], 'Col': ['Color', 'Column'],
    'Lvl': ['Level'], 'Exp': ['Experience', 'Explosion'], 'Dmg': ['Damage'], 'Wep': ['Weapon'],
    'Equip': ['Equipment'], 'Nav': ['Navigation'], 'Sys': ['System'], 'Util': ['Utility'], 'Ref': ['Reference'],
    'Conn': ['Connection'], 'Addr': ['Address'], 'Auth': ['Authenticate', 'Authentication'], 'Cmd': ['Command'],
    'Ack': ['Acknowledge'], 'Seq': ['Sequence'], 'Sync': ['Synchronize'], 'Err': ['Error'], 'Val': ['Value'],
    'Var': ['Variable'], 'Func': ['Function'], 'Proc': ['Process', 'Procedure'], 'Hdr': ['Header'],
    'Lang': ['Language'], 'Loc': ['Location', 'Local'], 'Mem': ['Memory'], 'Net': ['Network'],
    'Pref': ['Preference'], 'Prefs': ['Preferences'], 'Prop': ['Property'], 'Props': ['Properties'],
    'Qty': ['Quantity'], 'Rect': ['Rectangle'], 'Reg': ['Register', 'Registry'], 'Sec': ['Second', 'Section'],
    'Secs': ['Seconds'], 'Tbl': ['Table'], 'Txt': ['Text'], 'Vert': ['Vertex', 'Vertical'], 'Verts': ['Vertices'],
    'Horiz': ['Horizontal'], 'Vol': ['Volume'], 'Avg': ['Average'], 'Amt': ['Amount'], 'Id': ['Identifier', 'ID'],
    'Elem': ['Element'], 'Env': ['Environment'], 'Freq': ['Frequency'], 'Grp': ['Group'],
    'Mat': ['Material', 'Matrix'], 'Mtl': ['Material'], 'Poly': ['Polygon'], 'Diff': ['Difference', 'Diffuse'],
    'Spd': ['Speed'], 'Accel': ['Acceleration'], 'Mag': ['Magnitude'], 'Rad': ['Radius'], 'Ang': ['Angle'],
    'Lerp': ['Interpolate'], 'Interp': ['Interpolate', 'Interpolation'], 'Vec': ['Vector'], 'Quat': ['Quaternion'],
    'Cam': ['Camera'], 'Bkgnd': ['Background'], 'Bg': ['Background'], 'Fg': ['Foreground'], 'Tex': ['Texture'],
    'Msg': ['Message'], 'Mgr': ['Manager'], 'Obj': ['Object'], 'Pos': ['Position'], 'Info': ['Information'],
    'Num': ['Number', 'Count'], 'Char': ['Character'], 'Desc': ['Description'], 'Cfg': ['Config'],
    'Config': ['Configuration'], 'Ctrl': ['Control'], 'Btn': ['Button'], 'Win': ['Window'], 'Dlg': ['Dialog'],
    'Pkt': ['Packet'], 'Req': ['Request'], 'Resp': ['Response'], 'Attr': ['Attribute'], 'Opt': ['Option'],
    'Opts': ['Options'], 'Img': ['Image'], 'Snd': ['Sound'], 'Dyn': ['Dynamic'],
}


def _table():
    """word (lower) -> its other spellings, both directions."""
    t = collections.defaultdict(list)
    src = dict(PAIRS)
    try:
        from classsearch2 import ABBR
        for k, v in ABBR.items():
            src.setdefault(k, v)
    except Exception:                                    # noqa: BLE001  (the class table is an extra)
        pass
    for short, longs in src.items():
        for long_ in longs:
            for a, b in ((short, long_), (long_, short)):
                if b not in t[a.lower()]:
                    t[a.lower()].append(b)
    return dict(t)


TABLE = _table()


def tokens(name):
    """`Set_RelVel` -> ['Set', 'Rel', 'Vel']; acronyms stay whole (`Get_Network_INI`, `Set_SP_Cur`)."""
    return re.findall(r'[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+', name)


def _cap(w):
    return w[:1].upper() + w[1:]


def styles(ws):
    """The case styles of one word list: Westwood's `Get_Name`, `GetName`, `getName`, `get_name`."""
    return ['_'.join(_cap(w) for w in ws), ''.join(_cap(w) for w in ws),
            ws[0].lower() + ''.join(_cap(w) for w in ws[1:]), '_'.join(w.lower() for w in ws)]


def spellings(name, swaps=True, cases=True):
    """`name` first, then its variants without repeats: one word swapped for its other spelling, every word
    swapped (first alternative each), each in every case style."""
    ws = tokens(name)
    lists = [ws]
    if swaps and ws:
        for k, w in enumerate(ws):
            for alt in TABLE.get(w.lower(), ()):
                lists.append(ws[:k] + tokens(alt) + ws[k + 1:])
        every = [tokens(TABLE[w.lower()][0]) if w.lower() in TABLE else [w] for w in ws]
        lists.append([x for part in every for x in part])
    out = [name]
    for wl in lists:
        for s in (styles(wl) if cases else styles(wl)[:1]):
            if s not in out and re.fullmatch(r'[A-Za-z_]\w*', s):
                out.append(s)
    return out


def main():
    import csv
    import paths
    words = collections.Counter()
    for r in csv.DictReader(open(paths.STATE), delimiter='\t'):
        m = re.match(r'\?([A-Za-z_]\w*?)@', r.get('name') or '')
        if m and r['on_order'] == 'on':
            words.update(w.lower() for w in tokens(m.group(1)))
    rows = []
    for short, longs in sorted(PAIRS.items()):
        for long_ in longs:
            a, b = words[short.lower()], sum(words[t.lower()] for t in tokens(long_)) if len(tokens(long_)) == 1 else 0
            if a or b:
                rows.append((a + b, short, a, long_, b))
    print('confirmed method names using each spelling (short, count, long, count):')
    for _, short, a, long_, b in sorted(rows, reverse=True):
        print(f'  {short:8} {a:5}   {long_:16} {b:5}')


if __name__ == '__main__':
    main()
