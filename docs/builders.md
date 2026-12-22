# Builders: startup set, rules, models, report

A *builder* is a subagent given one work item by a coordinator session. The user talks to the
coordinator, not to you: never stop to ask. Inside your item you decide what its evidence settles
(D246: names, types, forms, D66 kinds, D240 forms, placements in your own files, marked provisional
where the evidence is thin) and list each call in your report. What reaches past your item (a shared
header, another builder's file, a tool, a rule) is a proposal to the coordinator, with a
recommendation; the coordinator decides it. Only a missing input (an SDK, a DLL, data) is the user's.
Never trade other files' exact pairs for your own item without saying so in the report.
Decisions are in [progress.md](progress.md) §2 (D-numbers).

## 1. Read first, by kind of work (sections only, never whole docs)

Everyone: `CLAUDE.md`; this file; `docs/workflow.md` §1-§2 (the fix loop) and §3.0 (traps for
everyone); the newest log entry of `docs/progress.md`; your item's own section in
`docs/milestones.md` or the brief the coordinator gave you. Then by kind:

| Kind | Also read | About |
|---|---|---|
| **App code** (E&B's own files under `app/`) | workflow.md §2.1 (adding an app file), §3.1.1 (VC6: read first), §3.2 templates, §3.3.1 (app code: read first), §3.4 verify and pairs, §3.6 RE tools; conventions.md §1 | ~57 KB |
| **Westwood library** (`ww3d2`, `wwlib`, ...) | workflow.md §3.1.1, §3.2 when templates are involved, §3.4, §3.5 build VMs, §3.6; `docs/library-matching.md` §3.6.1 (your library's rows) | ~45 KB |
| **Harness, test or program** (`tests/`, `programs/`, `tools/tests/`; the shared harness is EnB-TestBench) | workflow.md §3.5, §3.7 programs and unattended runs, §3.8 hygiene; in `tools/tests/README.md` (or EnB-TestBench's `tools/harness/README.md`) the rows and quirks of the tools you use (its protocol notes only when you touch the wire format) | ~31 KB of workflow.md |

Looked up, never read whole: workflow.md §3.1.2 (the symptom -> lever table and the lookup bullets under
`explain.py`'s classes: `grep -n` the class or the symptom between `#### 3.1.2` and `### 3.2`), §3.3.2 (app-code
forms by subsystem) and §3.9 (one `####` heading per file or library: grep the files you touch). Sizes measured
2026-11-10 (D223); re-measure when a section grows by a third.

`grep -n '^#' docs/workflow.md` gives the section lines. Decisions cited by a section (D9, D20,
D23-D25, D54, D56, D62, D66, D69, D292) are one table row each in progress.md §2; read those rows.

## 2. Rules

**Verification (CLAUDE.md, D66).** Library or app code changes are kept only if the set of
`(file, address)` pairs gains and loses nothing: save the ledger (`ledger.py export -o .work/<item>/before.json`), run
`verify.py --lib X [--pool K]`, compare with `tools/vc6/pairs_cmp.py`; then `report.py`, commit. A change to an EA-derived file is a
direct edit plus its entry in the file's end-of-file `// EnB:` block, never a comment line above code
(D211; conventions.md, "E&B changes to an EA-derived file"). D66 names the
seven kinds of non-loss, (i)-(vii) (say which in the commit). **D240:** a form backed by client.exe's own evidence
(assert / FAIL_IF text, RTTI, a symbol, a byte pattern) is kept even when it loses pairs: never revert it for its
losses. Commit it naming the evidence, try to regain the lost pairs (never by a pad sweep: a `pad-held` line in pairs_cmp's output is no loss and
needs no row, D279), and list each address still lost in your report as a D240 row (address, file, the form, the evidence); the
coordinator commits those rows to `docs/data/accepted-corrections.json` on the run branch before the landing. Any
other loss: try one regain round, then either drop the change or, when it gains more than it loses, commit it on
your branch and report both sides (addresses gained and lost); the coordinator decides under D246's valve.

**Shared tree (D62).** Other builders may be working in the same tree. Their changes must not be
*compiled* into your verify: their untracked files aren't, unless the ledger lists them; check
`git diff` of shared files (libdefs.py, app headers, `stubs/app_stubs.cpp`, `docs/data/`). Commit
only your own hunks; keep the uncommitted window short (edit, verify, commit). Never wait for the
other's tree to be clean: that deadlocked two builders for an hour. `index.lock` on commit: wait
and retry. The importer lock serialises `verify`.

**Claims (docs/github-plan.md 4.5.2, 4.5.3).** Your brief names the address ranges the coordinator already
claimed for you (lines in the run PR's body): don't check or claim them. Rebuild functions only there; only if
the work leads into a function outside them, check it first (`python tools/claims.py check ADDR`, one GitHub call,
answered from a 5-minute local cache; never in a loop): held by someone else, stop and report it instead of
rebuilding it. Editing a claimed file for cross-cutting work (a
rename, a header retype, a D66 move) is fine. You never push (D148).

**Safety (D69).** Never a modal dialog: vidtest's `-nomsgbox` (implied by `-frames`/`-shot`), and
every new program needs the same. Full screen is allowed. Images only from the program's own back
buffer, never a screen grab. Never run a program with the game's install folder as working
directory or write into it; reading its files in place and copying them out (into build/) are fine (D143). No registry changes (the original E&BConfig runs only supervised, with a backup).
Running the tree's own programs unattended is allowed (D48).

**Names (D292, conventions.md §1).** Tag every name you choose or rename at the
end of its declaring line, in the form `// NAME <score> <kind> ...`: 5 only with the client's own evidence, its
kind stated (`string`, `assert`, `rtti`, `file`, `thunk ...`); `2 builder` for a name that says what the thing
is or does; `1 neutral` for an `Unknown...` placeholder or a filler name, with the reason when you looked and
could not tell. A function's parameters are scored in the tag's bracket list, and a header's and its .cpp's
parameter names match. Never write 3: it takes a second model's blind vote. Keep `; was <old>` when you
replace a placeholder. Run `python tools/re/names.py` and commit `docs/data/names-review.md` with the change.
**Before you report an item finished, run the `naming` skill** (`.claude/skills/naming/SKILL.md`): it names the
placeholders your item touched from what the code does, tests each function name against the thunk order
(`thunknames/tryname.py`) and leaves every declaration on your changed lines tagged; the landing refuses a branch
for which `python tools/re/declcensus.py --changed BASE` lists an untagged declaration. Renames in a header other
items include are proposals for the coordinator, not yours to make. Functional code written from pseudocode carries
`// NOT EXACT:` above the function (D64; names.py lists them in `docs/data/not-exact.md`).

**Attempts.** Read `python tools/re/attempts.py show ADDR` before retrying any function (rows and
stashed forms in `docs/data/attempts.csv`, `docs/attempts/<ADDR>/`; `attempts.py check FILES` before
committing a retry); record every near miss you abandon (`attempts.py record ADDR ... --status
partial|parked|blocked`, with the forms tried and `explain.py`'s class as `--blocker`). A function too short for the matcher
but byte-identical to the client (objdiff 0 rows) gets an exact row (D99). Before a register residue is marked
LIMIT REACHED, its second round includes a tryv2 sweep of loop forms in the inlined helpers it calls (D98).

**Build VMs (D30, D31).** Lease from the pool (`python tools/vc6/pool.py lease ...`, or
`verify.py --pool K`); release everything you leased before you finish. Never use the
base image. VMs are addressed by IP (clones share a computer name).

**Client instances.** Every test runs the two-stage exact image (D326): `build.py link --program client-exact` (stage 1's
stand-ins come from `build/2004-02-05` by themselves, in `.work\s1dir`) in your worktree writes `build\programs\client-exact\client-exact.exe`, run as retail is (the terms box clicked).
`build.py link --program client` (every library, no stand-in: an unresolved symbol fails the link) is the link
check, not a client to test. Run the exact image only through `clientrun.py run|replay --instance NAME` (your builder id) or `e2e.py`
(`--instance NAME`), never by copying builds into `C:\EnBDevelopment\ClientPOC` (the client's runtime data,
CLIENT_DATA_ROOT) yourself. Run from your worktree through `tools/tests/testbench.py`, both take that tree's exact image by
default (`--exe PATH` another). Before you report, delete yours:
`python tools/tests/testbench.py clientrun.py clean --instance NAME` (your shots stay in .work/poc/shots).

**Git.** Never push (the coordinator pushes the run branch, D148); never `git reset --hard`, `git checkout -- .`
or `git clean` on anything you didn't create. `git add` only your files, by name (never `-A` or
`.`; `.claude/settings.json` stays out). **The index is shared with the other builders**: a bare
`git commit` takes whatever they have staged, and a path commit (`git commit -- <files>`) takes the
whole working-tree copy of a shared file, other builders' uncommitted hunks included. So: files
only you touch, `git add <files> && git commit -- <the same files>`; any commit that includes a
shared file (`tools/vc6/libdefs.py`, app headers, `stubs/*`, `docs/data/*`, `docs/library-matching.md`)
goes through `python tools/vc6/commit_mine.py MSGFILE SPEC.json` (your whole files, your ledger shards (`--file`, header shards
included) and your rows of attempts.csv / not-exact.md / names-review.md; it lands by compare-and-swap). Never `git reset`,
`commit --amend` or `commit-tree` to repair a sweep: report it.
Before reporting a branch finished, `python tools/vc6/standins.py check` in your worktree (seconds): a function you
rebuilt that a test program's hand stand-in (clienttest's) still defines refuses the landing; delete the stand-in in
your branch (workflow.md §3, "A landed app definition collides with stand-ins"). The client has none: the landing's
link check refuses any unresolved symbol in `build.py link --program client`.
Commit each finished, working piece right away: one imperative subject stating the evidence or
gain (see `git log`), counts before -> after; end the message with the `Co-Authored-By` line your
harness gives you (D71).

**Scripts and docs.** Python with backslashes goes through the Write tool, never a shell heredoc
(escapes get mangled). Line endings need no care: the tree is LF everywhere (D147; workflow.md
§3.0). Docs stay UTF-8. Don't
edit `docs/progress.md` (the coordinator writes the log); in `docs/milestones.md` touch only your
own item's section. New traps go in your report, not in workflow.md. Where things go: `tests/`
for test programs, `programs/` for VIDTEST, `tools/tests/` for their Python runners (the shared harness: EnB-TestBench) (D45, D67).

**Deadline.** Check it with `date`. When it passes, stop at the next clean point, revert
uncommitted unverified work you made, and report.

**Context.** Noisy output to `.work/<item>/*.log`; read only what you need. RE tool order:
`docs/data/*`, `tools/re/client.py dis|name|refs|callers`, `python tools/re/pseudocode.py --show
ADDR`, REA last (5 minutes of start-up). `python tools/re/triage.py show ADDR` gives D163's hint for an
application-range function (kind, file, class, the evidence it cited; the table is `docs/data/triage.json`, D172):
a hint, never evidence (D56, D167); the client's strings, asserts and objmatch decide. A low-confidence hint, or
one for a function at a file boundary, is a lead: confirm the object's boundaries (statics, literals, padding)
before placing (`docs/data/triage.md`).

## 3. Report (final message, under 40 lines)

1. Commits (hash, subject); counts before -> after where relevant.
2. What was built and how to run it.
3. What didn't work, so nobody repeats it: every NOT EXACT function with `explain.py`'s class, and the
   `attempts.csv` rows you wrote (`attempts.py record`), one line each.
4. Calls you made (D246; one line each: what, and the client's evidence), then proposals for the coordinator
   (what reaches past your item; a recommendation each), then any input only the user can supply.
5. New traps for workflow.md §3 (the coordinator files them).
6. What's left and the best next lead. Confirm the tree is clean of your work and VMs released, and give the
   result of `python tools/vc6/wt.py bring-over <id> --target run/<date> --preflight-only` (seconds; it runs the
   landing's naming, conflict, record-loss and stand-in checks without the lock).
7. Model and approximate tokens used (the coordinator logs them, §4).
8. The naming pass's lines (the `naming` skill's Report section).
9. Budget devices (D302: no dead-code spender is ever added; existing ones are logged): each device kept in a function
   you touched or removed, and any other device added (layer, pragma, kept direct read): function, file:line, kind, what it
   holds; each kept or added one carries `// device (D302): ...` in the source.

## 4. Which model runs what (D72, consolidated 2026-12-02)

| Role | Model | Why |
|---|---|---|
| Coordinator | Opus | the user's choice (D96, after D93's evaluation) |
| Builders: verify loops, byte matching, RE, programs | **Opus** (default) | their tokens are mostly tool output; a stronger model doesn't cut the iteration count |
| A stuck function (any residue class: D271 lifts D89's register / order bar), largest first: round one at medium effort, round two at high, each under D89's per-round limit as D273 / D274 count it (8 hypothesis batches a round as a checkpoint: go on while recent batches cut the residue or an evidence-backed lead remains, stop after three batches in a row that cut nothing; each hypothesis written first; a batch may compile any number of variants locally through a batch tool that returns a filtered summary); a round that raises the best score does not count; a step without progress moves it to the next: **Opus medium -> Opus high -> Fable high**, then it is parked with its attempts row until a new lever | Opus medium, Opus high, then Fable high (D72; the effort level set on the Agent call) | the user's effort ladder replaces a repeat of the same builder; Fable, about a third of Opus's pairs a point (week of 2026-11-10), only as the last step |
| Read-only audits, cross-referencing, doc moves, log digging, generator reruns: anything a tool checks afterwards (verify, names.py, a diff); Explore agents | Sonnet | cheap, and the check catches mistakes |
| Landing finished branches for the coordinator (`.claude/agents/lander.md`: `wt.py bring-over`, one line back per branch) | Sonnet (D223) | the tools decide; it never edits source, and the logs stay out of the coordinator's context |
| The harness check (D182) and a client run or replay for the coordinator (`.claude/agents/checker.md`: one line back per program) | Sonnet (D226) | the programs decide; it never edits source, and the logs and the frame stay out of the coordinator's context |
| Filing builders' traps and leftovers into workflow.md §3 and progress.md §4, and returning their calls and proposals to the coordinator (`.claude/agents/doc-filer.md`) | Sonnet (D226, D246) | it quotes the reports and docs_check checks it; the log entry, the decisions and §3 stay the coordinator's |
| Grep-level searches, log triage | Haiku | never edits tree code |
| Known-pattern new-file rows, files' untried functions, bounded triage items (30-60 min each; not a step of the stuck-function ladder), when the user's agy window has room (down to its floor) | Gemini 4 Hydrogen (high) through agy (D187, D263; `tools/agy/README.md`) | the user's Google subscription, outside the Claude windows (about 255 pairs in one session at no Claude cost); the coordinator verifies each landing and runs the client checks itself |

**Order of worth** (pairs per meter point, the week of 2026-11-10:
[archive/week-2026-11-10-record.md](archive/week-2026-11-10-record.md)): crediting ~430, known-pattern new files
~100, finishing ~33, harness ~19 (it also finds behaviour bugs byte matching cannot), levers and stuck functions
~9; names alone ~1-2 (their pairs show up as crediting's). Coordinators order a run's launches by it.

The plan log of each run (`.work/<run>/plan.md`) records model and tokens per builder, so this
table gets evidence; a model change is the user's (D246 (d)).
