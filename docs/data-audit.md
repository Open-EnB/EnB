# Data extent audit

`tools/re/datacmp_extents.py` is a separate command importing the existing
`datacmp.py` without changing it. It adds explicit accounting for inferred
sizes, excluded symbols and unresolved relocations, plus a small reviewed-size
input. It reads objects and the retail executable; it never compiles or edits
either. There is no reccmp dependency or copied reccmp implementation.

## Run

Use freshly compiled objects. To reproduce the eleven-global section audit:

```console
python tools/re/datacmp_extents.py --objs build/app/obj --only gd_slider.obj --only starmap_data.obj --only bandwidthaccounting.obj --check-reviewed --json .work/data-extents.json
```

`--client PATH` selects a supported retail client. `--match FILE` reuses an
objmatch JSON result from these exact objects; otherwise the command runs
objmatch itself. `--extents FILE` replaces the default
`docs/data/data-extents.json`. To inspect ordinary accounting without reviewed
sizes, supply a version-1 file with an empty `symbols` list.

The command exits nonzero on an accounting error. With `--check-reviewed`, it
also fails if no reviewed symbols are selected, or any selected reviewed
symbol is missing, unplaced, partially checked or mismatched. Unrelated
inferred mismatches are reported but do not fail this reviewed-only gate.

## Report meanings

| Status | Meaning |
| --- | --- |
| `reviewed_match` | Every byte/relocation in the reviewed extent passed the comparator, and the section agrees. |
| `inferred_match` | Checks passed over a neighbor/zero-tail inferred extent; the complete variable size is not established. |
| `partial` | No established difference, but at least one relocation was not checked. |
| `mismatch` | A checked value, pointer or data-section identity differs. |
| `unplaced` | No retail address established. |
| `excluded` | Category excluded by datacmp, or inferred size zero. |
| `error` | Invalid bounds, ambiguous name, missing reviewed symbol or contradictory placement. |

The JSON retains resolved and unresolved relocation lists, extent basis,
inferred and checked size, placement, evidence and differences. `partial` does
not mean a pointer is wrong; it means equality was not established. Struct
members and automatic CodeView type recovery are not implemented here.

## Reviewed sizes and the demonstrated correction

Each version-1 metadata entry has an object basename, a unique undecorated
global name, a positive byte size and a written evidence basis. An optional
retail address must agree with any independent datacmp placement. The tool
rejects extents crossing the object section, another symbol or a retail data
section, including its physical-data/BSS boundary. A reviewed address can
place an otherwise-unplaced all-zero symbol.
This metadata is a reviewed input, not proof that the size or identity was
automatically recovered; update it when the declaration changes.

The initial entries cover seven four-byte integers in `gd_slider.cpp`, two in
`starmap_data.cpp`, and bandwidth accounting's two arrays including their NUL
terminators (20 and 27 bytes). The scalar definitions and retail addresses are
documented beside the source declarations; array placement comes from the
existing comparator. Nine integers and two arrays had correct contents but
compiled into `.rdata` while retail has them in `.data`. Removing their
`const` qualifiers corrects section identity without changing values or uses.

Fresh isolated VC6 SP4 controls/candidates at baseline `d8f1558be` showed
11 section mismatches becoming matches over 83 reviewed bytes. All 219 common
procedure patterns and relocation signatures (normalizing only the changed
global const decoration) stayed unchanged. Fixed-address checks retained all
217 credited file/address pairs. No new function matches or final linked
image placement are claimed; a full hosted verification remains appropriate.

## Boundaries

This is an object-symbol audit, not a retail-range coverage inventory. It does
not discover variables missing from the source, count unique matched section
bytes, or account for all BSS, literals, RTTI, vtables and EH metadata. A
reviewed match depends on the declared extent and the existing comparator's
placement/relocation rules. Raw builds must correspond to the supplied match
JSON; the command does not authenticate stale objmatch input.

Run the synthetic boundary tests without a game installation:

```console
python -m unittest discover -s tools/re -p test_datacmp_extents.py
```
