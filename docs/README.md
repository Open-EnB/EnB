# Documentation

| Document | What it covers |
|---|---|
| [progress.md](progress.md) | Log, decisions made, decisions open, next steps |
| [prior-work.md](prior-work.md) | What earlier protocol research by the maintainer already found |
| [EnB-TestBench docs/test-plan.md](https://github.com/Open-EnB/EnB-TestBench/blob/main/docs/test-plan.md) | The E&B test plan (draft 4; moved to EnB-TestBench with the harness, 2026-12-15): the five layers of evidence, what exists, capture tools to build, the cases by risk, the bug ledger, this week's order and status, the freeze criteria, decisions. The working copy of the published page |
| [binary.md](binary.md) | client.exe: hash, toolchain, sections, code regions, imports |
| [source-tree.md](source-tree.md) | The original source tree, recovered from the client, and how this repository mirrors it |
| [conventions.md](conventions.md) | Coding conventions for the rebuild |
| [toolchain.md](toolchain.md) | Compilers (VC6 and modern MSVC) and the third-party SDKs, checked against the client |
| [library-matching.md](library-matching.md) | Matching EA's published Westwood code to the client: method, results, plan |
| [workflow.md](workflow.md) | How a library fix is found, checked and kept; working state outside git; known traps |
| [imports.md](imports.md) | The imported libraries, file by file: origin, merges, local changes (generated) |
| [coverage.md](coverage.md) | How much of client.exe is identified (generated) |
| [app-inventory.md](app-inventory.md) | E&B's own code: functions by source file, names, RTTI (generated) |
| [app-plan.md](app-plan.md) | Proposal for reconstructing E&B's own code (decisions D6-D8) |
| [kernel-map.md](kernel-map.md) | The client's task kernel (KernelClass, the tasks, WinMain's start-up) and the packet layer (connections, the opcode factory, the handlers): a map and a reconstruction order |
| [kernel-map-step9.md](kernel-map-step9.md) | Step 9's dependencies (2026-10-27): client.cpp's client base and SClient, the login and character-select screens with their UI base classes and CharacterViewClass, kcom auth (authlogin.dll), the login's data objects; an order with sizes and a recommendation |
| [milestones.md](milestones.md) | Milestones M1 (capture harness) and M2 (working VIDTEST): spec per work item, link procedure |
| [vidtest.md](vidtest.md) | VIDTEST.EXE's functional spec: program flow, scenes, tests and results.ini, E&B scene classes, library API, function table (M2.0) |
| [CSC.md](CSC.md) | The Character and Starship Creator (2002-09-13): what it tells us about the client, its program flow, and whether the tree could rebuild it |
| [naming-guide.md](naming-guide.md) | Replacing placeholder names, step by step; its board is [data/describe.md](data/describe.md) |
| [builders.md](builders.md) | Builder subagents: startup set per kind, rules, models (D72), report format |
| [pipeline-plan.md](pipeline-plan.md) | Plan of 2026-11-07: the integration pipeline's failures and tooling, the EA libraries' freeze as plain source, importer.py's split and the sharded ledger; builder-side integration and the spread rule recorded for later |
| [archive/progress-log-2026-10-22-to-2026-11-22.md](archive/progress-log-2026-10-22-to-2026-11-22.md) | progress.md's log entries from the first session to run 2026-11-22 (archived 2026-12-02) |
| [archive/week-plan-2026-11-24.md](archive/week-plan-2026-11-24.md) | The usage weeks of November 2026: history only |
| [archive/progress-log-2026-11-23-to-2026-12-14.md](archive/progress-log-2026-11-23-to-2026-12-14.md) | progress.md's log entries of those weeks |
| [archive/next-steps-2026-12-21.md](archive/next-steps-2026-12-21.md), [archive/decisions-archived-2026-12-21.md](archive/decisions-archived-2026-12-21.md) | progress.md §4 as it stood and the decision rows retired by the 2026-12-21 rewrite |
| [decode-path.md](decode-path.md) | The client's AUX_DATA decode path, function by function (M1.1) |
| [packet-flow.md](packet-flow.md) | From a received packet to the object model (2026-10-28): the Process_Packet dispatch and the frame it runs in, the client base's object tables, ClientObjectClass (bases, layout, vtable), create / find / update / remove, how AUX_DATA deltas and positional states reach an object, the object-affecting opcodes with handler addresses and rebuild states, a worked example, an unblock order |
| [build-your-own.md](build-your-own.md) | Building the client from a fresh clone with one PowerShell script (`tools/Build-Client.ps1`, no Python on the host; downloads asked with the third-party notice): the build VM, the SDKs, the generated VC6 workspace (`tools/vc6/dsp.py`, built by `msdev /MAKE` through `tools/vc6/msdev.py`), the stand-in build, running it (D248) |
| [setup-vc6.md](setup-vc6.md) | Setting up the VC6 SP4 build VM and the pool's base: requirements, the one-script route (`tools/vc6/setup/New-BuildVM.ps1`), the manual route, renewing the Windows evaluation, how the file-copy install was derived (D146) |
| [github-plan.md](github-plan.md) | Record of the Open-EnB GitHub setup (2026-10-29/30): repo layout, integrity and permissions, the publishing items P-GH-1..10 and their decisions, claims and verification |
| [archive/](archive/) | Dated one-off reports (overnight runs), superseded by progress.md's log |
| [commit-map.txt](commit-map.txt) | Old -> current commit hash per line, for both history rewrites (D126, 2026-10-29; D153, 2026-10-30): the tracked files cite current hashes; older commit messages cite earlier ones (`grep ^<old> docs/commit-map.txt`) |

Generated data ([data/](data/); regenerate with the tools in `tools/re`):

| File | Contents | Tool |
|---|---|---|
| [data/source-paths.txt](data/source-paths.txt) | every source path in the client | `srctree.py` |
| [data/class-methods.txt](data/class-methods.txt) | every `Class::Method` named in a string | `srctree.py` |
| [data/rtti.txt](data/rtti.txt) | RTTI type names | `srctree.py` |
| [data/asserts.txt](data/asserts.txt) | assert-like expressions with their (approximate) source file | `srctree.py` |
| [data/uncalled.tsv](data/uncalled.tsv) | every uncalled app function of client.exe: verdict (inlined / twin / dead), rewrite lead and its resolved outcome, hosts, evidence | `uncalled.py --publish` |
| [data/names-review.md](data/names-review.md) | names scoring 3 or below under D56 (tagged `// NAME n:` or neutral `Unknown*`), lowest first, with their evidence | `names.py` |
| [data/library-versions.md](data/library-versions.md) | which EA copy each library file follows | `libversions.py` |
| [data/bytematch-*.md](data/) (`ww3d2`, `wwlib`, `wwmath`, `wwaudio`, `wwsaveload`, `wwdebug`, `wwshade`) and `.json` | client functions proven byte-identical to EA source, per file and per copy | `tools/vc6/bytematch_all.sh` |
| [data/bytematch-*.md](data/) (`libcmt`, `libcpmt`, `comsupp`, `d3dx8`) and `.json` | client functions proven to be Microsoft's precompiled libraries | `tools/vc6/runtime_match.sh` |
| [data/symbols.json](data/symbols.json), [data/ghidra_symbols.py](data/ghidra_symbols.py) | address -> name for everything proven; a Ghidra labelling script | `symbols.py` |
| [data/gaps-*.md](data/) and `gaps-*-classified.md` | each library's functions that aren't byte-exact, located, and split into linked / unlinked | `gaps.py`, `classify_gaps.py` |
| [data/funcmatch.md](data/funcmatch.md), [data/funcmatch.json](data/funcmatch.json) | client functions matched to EA functions | `funcmatch.py` |
| [data/app-functions.json](data/app-functions.json) | the app region's functions with addresses, sizes and names | `tools/re/app_inventory.py` |
| [data/imports/](data/imports/) | the ledger, one JSON shard per library source file: origin, in-tree state, exact addresses, the description of a file written from the client (feeds imports.md) | `verify.py`, `ledger.py` |
| [data/packet-factory.txt](data/packet-factory.txt) | the packet factory's cases (opcode, class, size, constructor) | `pkfactory.py` |
| [data/vtables-ww3d2.json](data/vtables-ww3d2.json) | WW3D2 class vtables in the client | `vtables.py` (unverified) |
| [data/match-audit.md](data/match-audit.md), [data/match-audit.json](data/match-audit.json) | D240's match audit: every exact pair labelled pad-held, workaround-held, contradicted or unstable, with its evidence; per class the count and the share of exact pairs | `tools/re/matchaudit.py table` |
| [data/not-exact.md](data/not-exact.md) | functions marked `// NOT EXACT:` in the tree (D64) | `names.py` |
| [data/behaviour.tsv](data/behaviour.tsv) | the record of checked differences from the client, per function (402 rows, 2026-11-24 to 12-04): codegen only, bug fixed, or the client's own fault kept. Closed: each row that still says `open` is closed by a later row, or its function is exact now (`data/not-exact.md` has 0 entries). Line 291's fix, recorded as unlanded, is in the tree (`ui_line_display.cpp` includes `aux_mission.h` first). The project's test plan, gate G8, reads it | by hand; not regenerated |
| [data/attempts.csv](data/attempts.csv), [attempts/](attempts/) | the attempt log: every near miss tried and abandoned (status, score, forms, blocker class, evidence) and the stashed forms per address; read before a retry (builders.md §2) | `attempts.py record` (appends; `show`, `list`, `check` read it) |
| [data/accepted-corrections.json](data/accepted-corrections.json) | pairs the user ruled false (one entry per decision: address, lib, file, moved_to, decision, note); `pairs_cmp.py` and `verify_pr.py` do not count such a loss when the same comparison gains `moved_to` ([github-plan.md](github-plan.md) 4.5.5, D173) | hand-maintained, by the user's decision only |
| [data/fill-runs.tsv](data/fill-runs.tsv) | the 0xCC / 0x90 / 0x00 run before each 16-byte-aligned verified start, with its nearest zero byte and relocation target: the card charges alignment fill to the function before it (from 2026-11-17) | `tools/progress.py --fill-table` (needs client.exe) |
| [data/progress-history.csv](data/progress-history.csv) | one row per day: bytes of `.text` by state, exact functions, pairs, functions per library (measured on each day's last commit) | `tools/progress.py --history` |
| [progress.svg](progress.svg), [progress_chart.svg](progress_chart.svg), [progress_map.svg](progress_map.svg) | the progress card, the history chart and the address map of `.text`, embedded in the README | `tools/progress.py` |

Near misses: `tools/re/explain.py` classifies one (the classes and their levers: [workflow.md](workflow.md) §3.1.2's
symptom -> lever table; the triage order and the two-attempt stop rule are §3.1.1), `tools/vc6/flagsweep.py` rules compiler switches
out, `tools/vc6/tryv2.py` / `tryvariants.py` try source forms.

Tool documentation: [tools/re/README.md](../tools/re/README.md), [tools/vc6/README.md](../tools/vc6/README.md), [tools/tests/README.md](../tools/tests/README.md) (the shared harness and the test plan: [Open-EnB/EnB-TestBench](https://github.com/Open-EnB/EnB-TestBench)), [tools/agy/README.md](../tools/agy/README.md) (agy builders, D187).

Publishing: [../README.md](../README.md) (what the project is), [../CONTRIBUTING.md](../CONTRIBUTING.md), [../AGENTS.md](../AGENTS.md) (rules for contributors' agents), [../SECURITY.md](../SECURITY.md), [../CODE_OF_CONDUCT.md](../CODE_OF_CONDUCT.md), [../LICENSE](../LICENSE) (GPL v3 with EA's additional terms). `tools/progress.py` builds the progress card, `tools/docs_check.py` and `tools/prepush_check.py` guard the documentation and what may be pushed; CI is in [../.github/workflows/](../.github/workflows/) ([tools/re/README.md](../tools/re/README.md) lists the tools).

Addresses are virtual addresses in the retail client.exe: either image, EA's (`82663b2f…7562`) or the Net-7-era install's (SHA-256 `249f8524…51c4`), which differ only in 11 URL strings of `.data` (D287, binary.md)
([binary.md](binary.md)).
