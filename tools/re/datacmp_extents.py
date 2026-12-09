"""Account for datacmp's inferred extents and check separately reviewed sizes.

This is a separate command; datacmp.py is imported unchanged. Reviewed sizes
are evidence inputs, not types recovered automatically from the retail image.
See docs/data-audit.md for the CLI, report statuses and limitations.
"""
import argparse
import collections
import json
from pathlib import Path

import datacmp

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_EXTENTS = ROOT / 'docs/data/data-extents.json'
EXCLUDED = {'literal', 'vtable', 'rtti', 'eh', 'stl'}


def short_name(name):
    return name[1:].split('@', 1)[0] if name.startswith('?') else name.removeprefix('_')


def load_extents(path):
    doc = json.loads(Path(path).read_text())
    if not isinstance(doc, dict) or doc.get('version') != 1 or not isinstance(doc.get('symbols'), list):
        raise ValueError('extents require version 1 and a symbols list')
    out = {}
    for row in doc['symbols']:
        obj, name = row['object'], row['name']
        if Path(obj).name != obj or not obj.endswith('.obj') or not name:
            raise ValueError('each extent needs an object basename and symbol name')
        size = row['size']
        if type(size) is not int or size <= 0 or not row.get('evidence', '').strip():
            raise ValueError(f'{obj}:{name}: positive size and evidence required')
        address = row.get('address')
        if address is not None:
            address = int(address, 0) if isinstance(address, str) else address
            if type(address) is not int or not 0 < address < 2**32:
                raise ValueError(f'{obj}:{name}: invalid address')
        if (obj, name) in out:
            raise ValueError(f'duplicate extent {obj}:{name}')
        out[obj, name] = dict(row, address=address)
    return out


def validate_extent(obj, sec, start, size):
    info = obj.sections[sec]
    end = start + size
    if start < 0 or end > info['size'] or info['raw'] + end > len(obj.data):
        raise ValueError('reviewed extent exceeds initialized object section')
    neighbors = [s['value'] for s in obj.symbols
                 if s['section'] == sec + 1 and s['class'] in (2, 3) and s['value'] > start]
    if neighbors and end > min(neighbors):
        raise ValueError('reviewed extent overlaps the next object symbol')
    return end


def relocation_checks(audit, filename, obj, sec, start, end):
    resolved, unresolved = [], []
    for offset, index, kind in obj.sections[sec]['relocs']:
        width = datacmp.RELOC_SIZE.get(kind, 4)
        if offset >= end or offset + width <= start:
            continue
        symbol = obj.symbol_at(index)
        complete = start <= offset and offset + width <= end
        target = audit.target(filename, obj, symbol) if kind == 6 and complete else None
        row = {'offset': offset - start, 'size': width, 'type': kind,
               'symbol': symbol['name'] if symbol else None}
        if target is None:
            row['reason'] = ('crosses extent boundary' if not complete else
                             'unsupported relocation type' if kind != 6 else 'unresolved target')
            unresolved.append(row)
        else:
            resolved.append(row)
    return resolved, unresolved


def compare_extent(audit, filename, obj, sec, start, end, address):
    info = obj.sections[sec]
    size = end - start
    native_section = datacmp.client_section(audit.img, address)
    if native_section is None:
        raise ValueError('placed address is outside retail data sections')
    base, length, _, _ = audit.img.sections[native_section]
    if address + size > base + length:
        raise ValueError('extent crosses a retail section boundary')
    physical_size = audit.img.sections[native_section][3]
    if address - base < physical_size < address - base + size:
        raise ValueError('extent crosses the retail initialized/BSS boundary')
    diffs, _ = audit.compare(filename, obj, sec, start, end, address)
    ours = info['name'].split('$')[0]
    if ours != native_section:
        diffs.insert(0, (0, 'section', ours, native_section))
    resolved, unresolved = relocation_checks(audit, filename, obj, sec, start, end)
    return diffs, resolved, unresolved


def run(image, objects, matches, extents):
    audit = datacmp.Audit(image, objects, matches)
    ordinary = {(r['obj'], r['sym']): r for r in datacmp.run(image, objects, matches)}
    rows, errors, seen = [], [], set()
    for filename, obj in objects.items():
        symbols = list(datacmp.data_symbols(obj))
        names = collections.Counter(short_name(s['name']) for s, _, _, _ in symbols)
        for symbol, sec, start, inferred_end in symbols:
            name = symbol['name']
            category = datacmp.category(name, obj.sections[sec]['name'])
            key = filename, short_name(name)
            reviewed = extents.get(key)
            row = {'object': filename, 'symbol': name, 'category': category,
                   'inferred_size': inferred_end - start, 'size': inferred_end - start,
                   'extent_basis': 'neighbor/zero-tail heuristic', 'reviewed': reviewed is not None}
            prior = ordinary.get((filename, name))
            address = prior['client'] if prior else None
            if reviewed is not None:
                seen.add(key)
                try:
                    if category in EXCLUDED or names[key[1]] != 1:
                        raise ValueError('reviewed name is excluded or ambiguous in this object')
                    end = validate_extent(obj, sec, start, reviewed['size'])
                    row.update(size=reviewed['size'], extent_basis='reviewed', evidence=reviewed['evidence'])
                    expected = reviewed.get('address')
                    if expected is not None and address is not None and expected != address:
                        raise ValueError('reviewed address conflicts with datacmp placement')
                    # An explicit reviewed address can place an otherwise unplaced zero symbol.
                    address = expected if expected is not None else address
                except ValueError as exc:
                    row.update(status='error', error=str(exc))
                    errors.append(f'{filename}:{name}: {exc}')
                    rows.append(row)
                    continue
            else:
                end = inferred_end
            row['client'] = address
            row['placement'] = prior['how'] if prior else ('reviewed address' if address else None)
            if category in EXCLUDED or end <= start:
                row.update(status='excluded', reason='category' if category in EXCLUDED else 'zero inferred size')
            elif address is None:
                row['status'] = 'unplaced'
            else:
                try:
                    diffs, resolved, unresolved = compare_extent(audit, filename, obj, sec, start, end, address)
                    row.update(differences=diffs, resolved_relocations=resolved, unresolved_relocations=unresolved)
                    row['status'] = ('mismatch' if diffs else 'partial' if unresolved else
                                     'reviewed_match' if reviewed else 'inferred_match')
                except ValueError as exc:
                    row.update(status='error', error=str(exc))
                    errors.append(f'{filename}:{name}: {exc}')
            rows.append(row)
    for key in extents:
        if key[0] in objects and key not in seen:
            errors.append(f'{key[0]}:{key[1]}: reviewed symbol missing from object')
    return {'version': 1, 'rows': rows, 'errors': errors,
            'counts': dict(collections.Counter(r['status'] for r in rows))}


def reviewed_ok(report):
    return not report['errors'] and all(r['status'] == 'reviewed_match'
                                      for r in report['rows'] if r['reviewed'])


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--objs', default='build/app/obj', help='directory of compiled objects')
    parser.add_argument('--only', action='append', default=[], help='object basename to select; repeatable')
    parser.add_argument('--match', help='objmatch JSON for these exact objects; otherwise calculated')
    parser.add_argument('--extents', default=str(DEFAULT_EXTENTS), help='reviewed-size JSON')
    parser.add_argument('--client', default=datacmp.DEFAULT_CLIENT)
    parser.add_argument('--json', help='write the complete accounting report')
    parser.add_argument('--check-reviewed', action='store_true', help='fail unless selected reviewed symbols fully match')
    args = parser.parse_args()
    try:
        paths = {p.name: p for p in sorted(Path(args.objs).glob('*.obj'))}
        if args.only:
            missing = set(args.only) - paths.keys()
            if missing:
                raise ValueError('objects not found: ' + ', '.join(sorted(missing)))
            paths = {name: paths[name] for name in args.only}
        if not paths:
            raise ValueError('no objects selected')
        extents = load_extents(args.extents)
        objects = {name: datacmp.CoffObject(str(path)) for name, path in paths.items()}
        image = datacmp.ClientImage(args.client)
        matches = (json.loads(Path(args.match).read_text()) if args.match else
                   datacmp.match_objects(image, list(map(str, paths.values())), datacmp.APP_REGION, callers=True))
        report = run(image, objects, matches, extents)
        report['objects'] = list(paths)
        if args.check_reviewed and not any(r['reviewed'] for r in report['rows']):
            report['errors'].append('no reviewed symbols selected')
        if args.json:
            Path(args.json).write_text(json.dumps(report, indent=1) + '\n')
        print(json.dumps({'counts': report['counts'], 'errors': report['errors']}))
        for row in report['rows']:
            if row['reviewed'] or row['status'] in ('mismatch', 'partial', 'error'):
                print(f"{row['object']} {row['symbol']}: {row['status']} "
                      f"({row['size']} bytes, {row['extent_basis']})")
        return int(bool(report['errors']) or (args.check_reviewed and not reviewed_ok(report)))
    except (ValueError, OSError, KeyError) as exc:
        parser.error(str(exc))


if __name__ == '__main__':
    raise SystemExit(main())
