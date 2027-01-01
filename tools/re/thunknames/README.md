# Thunk-order name recovery

Recovers retail's exact decorated names (class, method, signature) from the order of client.exe's incremental
thunk table. The rule: [docs/binary.md](../../../docs/binary.md) §5.1-5.2; this work and its results: §5.11.
Status, review and next steps: [HANDOFF.md](HANDOFF.md) (delete it when its two sessions are done).

## The idea in four lines
VC6 LINK /INCREMENTAL writes the 19,983 thunks in its symbol hash table's bucket order. A named slot on the longest
non-decreasing bucket run is an **anchor** (retail's exact name). Every other slot's real name hashes into the
**window** between its neighbouring anchors, and almost always into its **near part** (+/- 3 buckets of the bucket
interpolated by slot position). So any proposed name costs one hash; a wrong one lands in the near part with
about 7 / 16,384 (`gapguess.prob`: the buckets [6856, 8192) are unsplit, hold double and count twice). Every
acceptance therefore needs a chance figure and a null (the same test with names known to be wrong).

**Anchor grades (the review, 2026-11-26).** Only **confirmed** anchors bound windows. An anchor is **probable**
(kept as the slot's name, never a bound, not evidence for a source rename by itself) when it is a single-slot hit
of a kind with a high null (access, const, int, pointer cv / reference, callconv, underscore), a rename whose class
has one anchor, a rename `rescore.py` judged weak, or a name never tested (IM3's, a propagated one) that lies
outside its near part. Names with `Unknown` are never anchors. The rules: the comment above `WEAK` in gapguess.py.

## Data
| File | What |
|---|---|
| `docs/data/thunk-names.tsv` | **The state**: every named slot (slot, target, name, original = IM3's name where it differs, bucket, on / off, how it was found, grade = confirmed / probable: why). Every tool's default input. |
| `docs/data/thunk-name-hits.tsv` | Every accepted hit, in order: step, slot, name, before, tier, chance, window, near part. |
| `docs/data/class-renames.tsv` | Our class -> retail class: slots, anchors, destructor anchor, best per-slot chance, first step, confidence A / B / C, split suspect, and rescore's `near_alone`, `tries`, `chance_alone`, `verdict` (keep / weak). Builders draw on the `keep` rows. |
| `proposals/{pilot,scale,round3}/` | The model proposals (12,546 class candidates; ~2.3M Sonnet / Haiku tokens to make: reuse, never regenerate), their instructions and class lists. |

All three docs/data files are written by `export.py` / `loop.py --write`; never edit them by hand.
Scratch goes to `.work/names/` (`paths.py`).

## Setup
Python 3 with numpy (and the repo's `tools/re` modules). `ENB_CLIENT_EXE` = retail client.exe (SHA-256
249f8524...51c4; default: clientimage's install path), `ENB_EA` = the EA tree (default `C:\EnBDevelopment\EA`; only
the dictionary tools read it). `.work/pseudo/` only for `tier2_ctx.py`. Run from anywhere; paths are repo-relative.
Check: `python tools/re/thunknames/gapguess.py state` prints the anchor count (4,720 at the 2026-11-26 handoff) and
`python tools/re/thunknames/mangle.py` its self-test (`permnull.py` has one too). 4,764 on, 4,569 confirmed after the
review and the first local round.

## Tools, in pipeline order
| Tool | Does |
|---|---|
| `mangle.py` | The one rule for finding / renaming a class inside a decorated name (after `??0` / `??_G`, after a type code `V` / `U`, never the method name). Two bugs of 2026-11-26 came from copies of a weaker pattern: use these functions, never a new regex. |
| `gapguess.py` | The state (full thunk table, unnamed slots included), anchors and their grades, windows, near parts, the density model (`prob`, `near_part`: use them, never `width / 15048`); `test GUESSES.tsv` checks whole decorated names and cascades (each hit becomes an anchor and narrows its neighbours; conflicting hits are retried). Its per-hit `chance` counts only the guesses in the file: a tool that picked its guess among variants is judged by its kind's null (the grades). |
| `vt.py`, `strrefs.py` | Vtables from client.exe at symbols.json's `??_7` addresses; string references per function without a disassembler (`.work/names/strrefs.tsv`, input to tier1b and the contexts). |
| `tier1a.py` | Vtable relatives: an anchored method at the same vtable index in a relative gives an override's method and signature. |
| `tier1b.py` | `Class::Method` strings a function references (on anchors: right 104 of 110). |
| `tier1c.py`, `t1c_keep.py` | Convention variants of our names (access, const, int kind, pointer cv / reference, `??_G` / `??_E`, class +/- Class / Struct, a confirmed class rename + one edit), each kind against a null (window shifted); keeps the kinds at >= 5x their null. |
| `tier1d.py` | Class-name candidates from string literals the binary ties to a class (its own functions' strings, strings of its callers, strings pushed before a call of it; client.exe has no `{char *, function}` tables), as proposal files for `tier2_eval.py --props`: tens to a few thousand candidates per class where the dictionary has 1.86M. 2026-11-28: 6 classes (30 slots), 4 of them packets named by their description string. |
| `tier1s.py` | The same for strings only another build has (`--sibling 2002` or `csc`; docs/binary.md §5.13), tied to retail's classes through the function pairing (own, callee, vtable neighbour). 2026-11-28: no class from either build; kept so nobody rebuilds it. |
| `keyflip.py run\|show` | Types whose class key is wrong (`class` for the client's `struct` or the reverse): every mention flipped at once, scored against the shift null (2 of 2,283 types, 2026-12-22). Run it after a class rename: a type can have its own members confirmed and every container of it off order. |
| `combosearch.py` (+ `.c`) | **Class names by brute force** (2026-12-08): every 1-3 word name of a vocabulary against all sure slots of an open class (destructors, constructors, virtuals proven elsewhere); `control`, `run --depth 2 --vocab 6000`, `run --depth 3 --min-slots 5`, `guesses LOG`. The best lever for a class with 4+ such slots; needs a C compiler and a build. Run it first, then a method round over the classes it names. |
| `wordsearch.py` (+ `.c`) | **Class names by words over the bounty board** (2027-01-01, Windows, clang): every 1-2 (3) word name with the usual endings, or nested in a confirmed class (`--owners`), against up to 16 groups of a board row; `--control CLASS` hides a confirmed name and must find it, `--shift 5000` is the null. Depth 2 with 1,500 words takes 5 s, 7,000 words under a minute; depth 3 only with 700 words or fewer |
| `statesearch.py` (+ `statesearch_*.c`) | **Names by hash state** (2026-12-13): LINK's step inverts (0..2 preimages a character), so the slots of a prefix group (a template's destructors, a virtual's overrides, a function's overloads) give the exact state their unknown name leaves (`states`, `job-states`, `families`); no shared state means a wrong tail (signature, a type), whatever the name. `meet` then finds the names reaching it (meet in the middle: 10^11 names in seconds). Accept a name that passes two groups' states (KVTemplatePairClass, DeltaItemVector, CallbackImpl), or a short-listed / blind-proposed name on one exact state (Get_Event_Type, Get_Closest_Position, Update_Inactive); a long shared tail merges states into a class and admits aliases (`String_To_String`). `type-run` is combosearch with a type as the unknown, scored by prefix groups (GroupMemberInfo, LineDisplayInfo, KeyInfo, CallInfo). `tools/re/test_statesearch.py`. |
| `bounty.py show\|try\|search\|write` | **The bounty board** (2026-12-21): the open class names ranked by the slots they would confirm (docs/data/name-bounties.md), and an offline test of a guess. `search` crosses the words of our name and the usual endings with every confirmed class as the owner (`SectorData@GalaxyMapClass`): 21 names proven in its first hour, 0 of 41 million salted candidates. Start here. |
| `classsearch2.py` | Class-name search without a model: variants of our own name (abbreviations, prefixes, suffixes) and a 1.86M-word dictionary (18 processes, ~70 s; at chance so far). |
| `abbrev.py` | Spelling variants of a name: an abbreviation dictionary both ways (with `classsearch2.ABBR`) and the four case styles; run alone it counts each spelling among the confirmed names (Westwood spells out: `Process` 280 against `Proc` 1). `namevote.py hash` tests the variants of every vote: at chance (2026-11-29), so a vote's own spelling is the one worth testing. |
| `tryname.py FUNCTION NAME ...` | One function (address or `Class::Method`) against the thunk order, for a builder choosing a name (the `naming` skill): `on order` (the current name is the client's), `HIT` (a candidate is: NAME 5 `thunk probable`), `miss`, or `not testable`; prints the chance of a false hit for the candidates tried. `--name '?Foo@Bar@@QAEXXZ'` tests whole decorated names (any slot, also unnamed, template or free functions; near / window only / miss); `--class Ours Cand ...` renames every off-order slot spelling Ours to each candidate (hits / slots, expected, tier2_eval's joint chance). Reads only. |
| `sigpass.py run|null` | **Current-name signature pass** (S2, 2026-12-04): every non-placeholder symbols.json name at an off / unnamed slot under one signature edit (access, const, virtual, static, callconv, int kind, pointer cv / ref, class relatives; `--pairs` adds pairs), near hits vs the near share's expectation and the shift null; writes hits.tsv (graded), families.tsv, tree.tsv, xfam.tsv, summary.txt to `.work/names/sigpass/`. Uses `dname.py` (decorated-name parser / encoder) and `sigeng.py` (the variants). Seconds. Our signatures come from the build's objects (`sigaudit.ours_by_address`, cached in `.work/sigaudit/`) when `build/<lib>/obj` exists, so an applied row does not come back; else symbols.json (`--symbols-only` forces it; the source is printed). |
| `tier2_ctx.py`, `tier2_ctx3.py` | Compact per-class contexts for a model (round 3's: destructor slots marked, names already tried, confirmed relatives). |
| `tier2_eval.py` | Scores model proposals (every file under `proposals/`): each class's open slots renamed, every access / const / `??_E` form, chance = C(n, k) x prod(forms x prob(near)) x candidates tried. `--perm 1000` runs the salted null and sets the threshold (`--fwer`, expected false classes per run). The cross-class pass (300 other classes' candidates per class, `--seed`) is a search: its `CROSS HIT` lines are candidates to look at. METHOD lines are ignored unless `--methods` (the cloud rounds' rule, no threshold): `tier2_methods.py` scores method names. | `--contained` (2026-11-30): a class also owns the slots that spell it inside template arguments or parameters (only names our source declares as a class / struct); `tier2_ctx3.py --contained` lists them as USED IN.
| `permnull.py` | The salted null: a candidate + two salt characters, K salts at once (numpy). A salt can spell a true name (`HTMLView` + `er`): look at any salted draw far under the rest. |
| `rescore.py` | Every accepted rename with its own slots left out: still near without its siblings? chance with the candidates tried (round 1: 291k tokens, the dictionary 1.86M); keep / weak. `export.py` runs it. |
| `stl30.py` | The hash containers' names in SGI STL 3.0's spelling (retail's; ours were 3.3's): `build` demangles the state's hash-container names on the VC6 VM, compiles every instantiation they mention against SGI 3.0's headers (and, as a control, libs/sgistl) and pairs the compiled names with the slots (`.work/names/stl30/guesses_<form>.tsv`); `respell` puts them into a state's off names (never onto the run). Forms = the bucket allocator's spelling. |
| `tier2_local.py` | Class-name candidates from a local model (OpenAI-compatible server, one class per request, 16 in parallel, thinking off); `--pilot` measures recall on classes already confirmed. |
| `tier2_methods.py` | Method names for `Unknown_XX` methods of confirmed classes from the local model (class, its confirmed methods, signature, strings, pseudocode): `jobs`, `propose`, `score` (override groups: confirmed; single slots: probable, with the salted null's expected false count), `pilot`. |
| `round_local.py` | One class round as two commands: `propose` (classes, contexts, candidates, score) and `apply` (cascade, loop, export). |
| `run_local.py` | **The unattended run**: checks, settle, class rounds, method rounds, each with its stop rule; report in `.work/names/run/<prefix>/report.md`. HANDOFF.md brief B is its runbook. |
| `propagate.py` | Writes every confirmed class rename into every off name (qualifiers and parameter types); skips possible class splits (two retail targets, or an anchor still spelling our class). |
| `loop.py` | propagate -> tier1c -> t1c_keep -> gapguess until a pass adds nothing; appends the hits; `--write` updates the docs/data files. |
| `export.py` | Writes the state and class-renames.tsv (and once, the hits file from a session's per-step hits). |
| `bodymatch.py`, `oracle2002.py`, `null2002.py` | The 2002 build (binary.md §5.13; the exe from `--other` / `ENB_CLIENT2002`, never in git): retail's functions matched by masked body, the 2002 thunk table as a second window (P2 fit, leave-one-out, gain, `--test SLOT=NAME`), and the salted / conditional nulls. Same hash as retail's: no grading evidence (the conditional null expects 78 of 102). |
| `match2002.py find\|rows\|diff\|test` | **A retail function's counterpart in the 2002 client when its body changed** (2027-01-01; `bodymatch.py` pairs equal bodies): scored by strings, callees, constants and instruction shapes, in the window its paired neighbours give. An earlier body is a second target for a reconstruction. `rows` maps the budget-device board's functions, `diff ADDR` prints both bodies side by side. Hidden known pairs (`test`): 265 of 400 found, none wrong, 135 refused; with the true counterpart taken away 11 of 400 (2.8 %) still get a wrong one, so read the diff before using a pair. The hidden pairs are equal bodies: recall on changed ones is not measured. |
| `table2002.py build\|test\|control\|names\|shifts\|bodies` | **The whole image against the 2002 client** (2027-01-01): match2002's score run in rounds, each round's pairs the next one's anchors (16 s). 3,188 of the 5,987 functions without an equal body are paired, and each difference is classed (`docs/data/pairs-2002.tsv`: asserts only 660, offsets 1,428, inlining 32, calls 628, code 440; `inlining` is a hint to read). `names` lists the assert texts and strings the 2002 body has and retail's lacks, `shifts` the member offsets that moved, `bodies ADDR` prints the two bodies as a diff. Controls: 400 hidden equal pairs 290 right, 0 wrong; changed pairs made without strings name the same `__FILE__` in 1,023 of 1,023 and share an assert text in 1,076 of 1,080 (the next function of the file: 350 of 837); null 0 of 400. `control`: of the 1,184 names our source carries at 5 in assert texts the 2002 build lines up, it gives 1,182; the same pairs shuffled give 2 of 48. |
| `classsearch.py`, `rounds.py`, `null.py` | Round 1 (2026-11-26 morning): the dictionary and the iterated token search with its random-name null. Kept for the dictionary and for reproducing round 1 from IM3's `namecheck.tsv`. |

## The current-name signature pass (`sigpass.py`)
Run it after each naming landing (the state is the tree's: `gapguess.State` plus the current names already in their
near part, 28 on 2026-12-04): `python tools/re/thunknames/sigpass.py run` (4 s; `--pairs` 11 s). Headline at the
2026-12-04 run head: 98,711 single-edit candidates over 5,658 off slots, **131 near hits vs 26.5 expected** (shift
null 28.3), 95 slots with a hit. S2's first run (658f4efde) had 145 vs 26.6 over 5,676 slots; the 14 fewer are the
S2-A / S2-B groups applied since (those slots are on order now, so no longer tested), the slot count drops by 18 for
the same reason. Grades (hits.tsv): proven 21 (class or cross-class family), probable 35, lead 36; expected false
rows per grade in summary.txt (sum of per-slot chances). Leads are chance-level singles: never apply them. The
cross-class families (`XFAMS` in the file) were chosen after looking at S2's hits: multiply their figures by ~1e4;
a family that reads 0 hits now (effect ctors int id) is applied. Rules for applying a row: S2's report (int kinds
through trybatch first, a virtual's change to every override, an access change that breaks a caller's compile is
evidence against the row). `null` prints the false-hit rate by edit kind alone.

## A typical round
1. Propose: write a GUESSES.tsv (slot, name, tier, note), or model proposals as `CLASS<TAB>ours<TAB>candidate`
   under `proposals/<round>/` (contexts from `tier2_ctx3.py`, instructions as in `proposals/round3/`).
2. Score: `tier2_eval.py --null-sample 300 --const --perm 1000` (proposals) or `gapguess.py test GUESSES.tsv` (names).
3. Accept the class hits under the salted null's threshold (1e-4: 0.008 expected false classes per run), apply with
   `gapguess.py test <guesses> --out DIR`, then `loop.py --state DIR/state.tsv --tag T --write`.
4. Record the step in the progress.md log entry.

## How the names reach the code
Not here: builders rename the source declarations (class renames by file, then per-slot signature corrections,
like N1's 67), verify name-only on a pool VM (no pair should move except int-kind edits), regenerate symbols.json
with `tools/re/symbols.py`, and re-run `gapguess.py state` on the new names (progress.md §4). Names of slots that are
not `exact` go through `tools/re/symbols_named.json` with this evidence. Client wins: record each spelling case in
docs/conventions.md, and tag each name per D56 (the thunk order is the client's own evidence: NAME 5, the
review may grade weak acceptances lower).

Which wins where a thunk-order name and our declaration disagree (D290): a `confirmed` name, for every field the bytes do not encode (names, access, method `const`, int / long, pointer / reference with the same code); the bytes, for a field they encode (calling convention, by value / reference or signedness that changes code). A `probable` single-slot name goes into the source only after the code checks fail to refute it: `const` with a store through `this`; private / protected with a caller of another (non-derived, non-friend) class; a calling convention against the callers' stack cleanup; an override's `const` / signature against its base's.

