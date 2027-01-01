# Working on the libraries: workflow and known traps

How the library work is done day to day, and what has gone wrong before. Written for whoever
picks the work up next. The tools themselves are listed in tools/re/README.md; the VMs are
described in docs/toolchain.md §1.

## 1. Working state outside git

| What | Where | How to recreate |
|---|---|---|
| Byte-match evidence for every EA copy (R/G/Z); reference only since the freeze (D211), no tool takes it as input | `.work/bm2` (git-ignored) | `tools/vc6/bytematch_all.sh` (all three copies, each against its own libraries; `RAD` points at `SDK\radtools\include_enb`, written by `tools/vc6/sdk_patch.py`) |
| The tree's own compiled objects, read by `gaps.py`, `layoutdiff.py`, `vtables.py`, `symbols.py` | `%TEMP%\enb_import\verify-<lib>` | `python tools/vc6/verify.py` |
| The build VMs' addresses | `.work/vc6_hosts.json` | `python tools/vc6/vc6.py discover` (after the VMs restart: DHCP) |
| The behaviour audit's rows: literals, relocation targets, switches, immediates, call arguments and data compared by value (what byte matching masks), x87 evaluation order, unadopted stashes; **run at each handoff** on the handoff's fresh build, its open rows go to the behaviour list (real ones to a builder, the rest into `tools/re/behaudit_known.tsv` with their result) | `.work/behaudit/` (`report.md`: the open rows) | `python tools/re/behaudit.py all --objs <build>/app/obj --tree <the tree built>` (~20 min; tools/re/README.md) |
| Scratch scripts, ledger snapshots (`ledger.py export -o .work/...`), logs | `.work/` | disposable |
| The importer lock: one run at a time of `verify.py`, `report.py`, `tryvariants.py`, `trydiff.py` (and anything calling `verify.compile_and_match`/`ledger.save_state`; `vc6lock.py`), held until the process exits; global for the main tree, runs on unleased VMs and landings, per worktree (`<tree>/.work/treelock/importer.lock`) for a worktree's run on its own lease (TL2, §3.4); JSON with agent (`ENB_AGENT`, else user@host), pid, command, start. A second run prints `importer in use by ...` and waits `--lock-wait` s (env `ENB_LOCK_WAIT`, default 600), then exits 1; a dead holder (same host) or one older than 4 h is taken over | `.work/locks/importer.lock` | nothing to do: removed at exit; if a run dies it is taken over by the next one (delete it by hand only if no importer is running) |

`.work/` holds nothing that the repository depends on. Every kept change lives in the tree. In an
EA-derived file it is also described in the file's end-of-file `// EnB:` block (D211;
conventions.md, "E&B changes to an EA-derived file"). What matches is the ledger `docs/data/imports/`
(`tools/vc6/ledger.py`: one JSON shard per source file, which also holds a reconstructed file's
description, `RECONSTRUCTED`).

## 2. The loop for one fix

1. **Find it.**
   * `python tools/re/gaps.py --title ww3d2 --out docs/data/gaps-ww3d2 %TEMP%\enb_import\verify-ww3d2\*.obj`
     locates the functions that aren't byte-exact. Its pairings (and the `gaps-*.json` rows) can
     be wrong: confirm a pair with `objdiff.py` before working on it (§3).
   * `layoutdiff.py --gaps ... --objs ...` ranks classes by consistent member-offset shifts.
   * `vtables.py --objs ... [--class C]` aligns vtables.
   * `objdiff.py OBJ SYMBOL ADDRESS` shows one function's instruction-level difference.
   * `tools/vc6/layout.py CLASS HEADER` prints a class's offsets as VC6 lays it out.
2. **Find the evidence in the client.** Usually that's a constructor: it initialises members in
   declaration order, so it shows the true layout. Then look for the EA copy that has the member
   or virtual. Unknown E&B additions get neutral names in the library's own style (`UnknownXX`;
   `m_UnknownXX` in WWAudio, whose members are `m_`-prefixed: conventions.md §1), with the evidence
   in a comment.
3. **Edit the file directly** (D211), with a file tool, not a shell heredoc (escapes such as
   `\t`, `\r\n` and `\x` get mangled by the shell). Then add an entry to the file's end-of-file
   block: `// EnB:`, the function or declaration, what changed, the client address
   (conventions.md, "E&B changes to an EA-derived file"). A file changed for the first time gets
   the block and the banner note: `**	Modified for the Earth & Beyond client reconstruction: each
   change is recorded at the end of this file.` replaces the bare `**` line under EA's copyright,
   one line for one. Never put a comment line above code in an EA-derived file (§3.0). To find
   one function's form quickly, try variants first: `tools/vc6/tryvariants.py LIB FILE V.py`.
4. **Check.**
   * Save the ledger first: `python tools/vc6/ledger.py export -o .work/<item>/before.json`.
   * Run `verify.py --lib ...` for every library that includes the changed header.
     WWLib headers reach every library. Add `--pool K` to build on K VMs leased from
     `tools/vc6/pool.py` instead of the default host (the hosts in `.work/vc6_hosts.json`;
     released at the end; toolchain.md §1.3).
   * Compare the sets of `(file, address)` pairs before and after. Compare sets, not totals:
     a total can stay level while functions are traded.
5. **Keep or drop.**
   * Keep the change only if it gains and loses nothing. Any accepted loss must be written down,
     in the commit message and in docs/library-matching.md.
   * Then run `report.py` and commit.

Counting: the "in tree" totals that verify prints count each client function once. The
`(file, address)` pairs in the ledger also include app-region duplicates (inline functions
compiled into E&B's objects), so they run higher.

### 2.1 Adding an app file (E&B's own code, D23)

E&B's files are the non-EA library `app` (`APP_LIBS` in libdefs.py): no EA copy,
every file in `RECONSTRUCTED` (a ledger shard with a `description`), under `app/` as in `e:\build\beta\G\app\...` (A1, lower-case
directories).

1. **Draft.** `python tools/re/appfile.py show app\shared\auxdata\x.cpp` gives the window, its
   asserts and their lines; `draft FILE --out .work/<item>/` writes a skeleton with `// @0xADDR`
   markers and the saved pseudocode. Write the C++ (names: conventions.md §1, D10, D24), with
   `#line N` before each assert in the draft, and run `appfile.py match DRAFT.cpp [-I DIR]` until
   every marker is EXACT.
2. **Tree file.** Write it at its client path (`app/shared/auxdata/x.cpp`, its header beside it)
   with the Write tool. The asserts sit on the client's `__LINE__` through the layout (blank
   lines, comments; no `#line`, D25), so little fits above the first assert: put the
   reconstruction notes at the end of the file (as bitset.cpp does) and check with
   `grep -n 'G_ASSERT\|FAIL_IF'`. The assert macros: `#include "..\g_assert.h"` (relative).
3. **Record.** `python tools/vc6/ledger.py describe app shared/auxdata/x.cpp "EVIDENCE"`, and the
   same for its header (lower-case paths with `/`): the shards `docs/data/imports/app/x.json` and
   `docs/data/imports/app/headers/shared/auxdata/x.h.json` hold the description (`RECONSTRUCTED`);
   verify fills in the rest (`ledger.load_state` makes the state entry from the descriptions). Two app
   `.cpp` files may not share a base name (it is the file key; `describe` and `load_state` refuse it).
4. **Verify** as in §2: `verify.py --lib app` (`/MT /W3 /O2 /Ob2 /GX`, `NDEBUG`
   defined: D61, G_ASSERT / FAIL_IF don't depend on it; matched within 0x401000-0x8C1B50 only),
   `tools/vc6/pairs_cmp.py`, `report.py`, commit. Functions
   too short to search for (objmatch `short`: bitset's 10-byte destructor) aren't counted by verify:
   show them with `appfile.py match` on a copy with markers on the blank lines before each
   function (so no assert moves; `.work/night/item10/mark.py`, untracked, historical), and say so
   in the commit.

`__FILE__`: the client's strings are absolute (`e:\build\beta\G\app\shared\auxdata\bitset.cpp`),
and VC6's `__FILE__` is the source path exactly as cl was given it (case kept). So verify names
app sources to cl as `e:\build\beta\G\...` (`vc6.compile_sources(source_alias=...)`: in the VM,
`subst E:` of `C:\EnBDevelopment\_vc6\alias_e`, whose `build\beta\G` is a junction to the
repository; every compile repeats the setup). Check a new file's string in the obj under
`%TEMP%\enb_import\verify-app\`. appfile.py drafts compile under their own path: their string
differs, their bytes don't (the string is reached through a relocation). Headers' strings in
the client are relative (`..\shared/auxdata/auxdata.h`, `..\..\wwlib\ref_ptr.h`): E&B's
compiles ran in a project directory with relative includes. The string differs, the bytes
and lines match through the relocation. D283 (rescinding D41): the client's header strings and
include spellings are the target, adopted as one tools-first item (progress.md §4), not by
editing includes file by file: a builder leaves include spellings as they are until that item lands.

## 3. Known traps

§3.0 is for everyone. Then app code: §3.1.1 and §3.3.1 up front; §3.1.2 and §3.3.2 looked up by symptom; §3.2,
§3.4, §3.6, §3.8. A Westwood library: §3.1.1 up front (§3.1.2 by symptom), §3.4-§3.6, §3.8 (§3.2 if
template-heavy). A harness or program: §3.5, §3.7, §3.8. §3.9 is looked up by file or library name (grep its
`####` headings for the files you touch), never read whole. Tool usage is in tools/re/README.md,
tools/vc6/README.md and EnB-TestBench/tools/harness/README.md.

### 3.0 Everyone

The rules themselves (pair sets against the baseline, the `// EnB:` block (D211), D69 safety, `git add` by name,
UTF-8 docs, never waiting for a clean tree) are in CLAUDE.md and builders.md §2; this section holds the traps.

* **Other builders' uncommitted edits reach your verify.** Tracked edits, files the ledger lists and a
  half-edited widely included header all compile into your verify: their compile errors show as your losses,
  their gains as yours, and verify writes all of it into the working ledger shards (docs/data/imports/), which
  can change again between your verify and your commit. udpreplay.py build and `build.py link --allow-dirty`
  likewise compile into the shared build/. Symptom: a non-zero error count on verify's last line or in
  `compile_errors`, changes in others' files: read both before `pairs_cmp.py`, compare against HEAD's shards
  (`git show HEAD:...`) over the whole library, commit your own blocks, and only then restore the shards (`git
  checkout docs/data/imports` before the commit discards gains commit_mine still needs). Draft in a scratch
  copy (`appfile.py match` on `.work/<id>/m/`), touch the tree only to verify and commit at once (another
  builder can overwrite an uncommitted edit within minutes); harness builds go in a worktree. A verify
  compiles the tree as it stands when it gets the importer lock, not when launched (check the .obj times under
  `.work/<agent>/tmp/enb_import/`). Before changing a member's type, grep the other builders' working copies,
  not only HEAD; list your own files by name, never from `git status`.
* **What the shared index and working copy take from you.** Another builder's `commit_mine` or path commit
  takes your ledger hunks while the files they name are still untracked: commit a new file with its records in
  one step. Never write a hand-built ledger shard into the working copy (commit_mine takes the file as it is;
  build a private record elsewhere). names.py reads the working tree, others' untracked drafts and line shifts
  included: commit through commit_mine and restore the leftover diff. `git stash` is shared across worktrees.
* **A worktree compile before f082a7db4 kept the worktree's own `__FILE__` (2026-12-03, R0a):** `vc6._alias_setup` named the alias folder by `basename(REPO)`, so from 32945ab6e (2026-11-26) a worktree's sources kept their own path in assert strings and c2 ties, and every worktree verify and bring-over .bo verify disagreed with the main tree's (residue, keyshift and the handoff verify were aliased). Symptom: pad-sensitive pairs flip between a builder's verify and the landing or residue.py, with no source difference. Remedy: f082a7db4 (`prefix_rel` from under_root; test_vc6_alias.py); a worktree older than it cherry-picks it before its next verify.
* **The importer lock** (§1). In a worktree on its own lease (`--pool K`) only that tree's lock; global for the
  main tree, unleased runs and landings (§3.4). A script holding it that starts `importer.py`, `tryvariants.py` or `trydiff.py` as a child
  deadlocks: start children from an unlocked parent or call in-process; release it between variants of a long
  experiment. `tools/vc6/zhall.py` holds it ~15 min (ww3d2); read-only `tools/re/objdiff.py` still works. A
  killed run or a transient `PermissionError` on a tree write (tryv2's restore included) leaves a half-written
  file: `git status`, restore, delete the lock.
* **Shell heredocs, `sed` and `printf` mangle escapes silently.** `\n`, `\t`, `\v`, `\r\n`, `\0`, `\\b`, `\\1`
  become control characters, NULs or the wrong regex; backslash paths halve (`sed -i '3a\#include
  "..\\..\\x.h"'`); `"app\shared\$f.cpp"` swallows `$f`; `IFS=:` splits C++ `::` names. Symptom: a file that
  fails to compile for everyone, a regex that deletes what it should keep. Write scripts and specs with the
  Write tool and save them in `.work/`; in Python use raw strings, forward slashes or `chr(92)`
  (`'..\shared\a'` puts a BEL in an `#include`), and `ast.parse` a patched script. The Write tool drops tabs
  on whitespace-only lines: anchor with `"\t"`.
* **Git Bash rewrites arguments that start with `/`.** A `// @0xADDR` or `// 0x...` argument arrives as `/
  @...` or a path and silently matches nothing; `'/nologo ...'` and `/usage` become `C:/Program Files/Git/...`
  paths. Prefix the command with `MSYS_NO_PATHCONV=1` (then pass `C:/` script paths) or use PowerShell; the same for a compiler option such as `/YX` or `/Fp...` handed through a shell.
  Windows Python wants `C:/` paths, not `/c/...`; `bash` started from Python is WSL's (name Git's bash.exe);
  Git Bash's `ps` / `pgrep` do not see Windows processes (use `tasklist`); `cat > /dev/null` waits on stdin. Git Bash also rewrites `tasklist /FI` (MSYS_NO_PATHCONV=1), and a foreground Bash call moves to the background after 180 s (2026-11-26).
* **`git grep -E` has no `\b`.** It matches nothing silently (a check for remaining uses said "none" where 22 app files used the hash containers' 3.3 identifiers, 2026-11-30): use `git grep -w` or `-P` for word boundaries.
* **On macOS a Windows-style relative path (`libs\wwonline\wnet`) is one file name.** `os.path.join(REPO, r'a\b')` finds no directory and the caller skips it quietly (libdefs.dest: wlib / wnet were never synced to the VM, 47 app files failed to compile): split such paths on `\\` before joining (toolchain.md §1.4).
* **Line endings: LF everywhere** (D147, `.gitattributes`). Every checkout and worktree is LF; Git normalises
  what it stores, but until a CRLF working file is fixed, byte compares and edit anchors see the CRs. Python's
  text mode writes CRLF on Windows (`open(p, 'w')`, `Path.write_text`): write with `newline='\n'` (or bytes),
  read in the default text mode, and assert each replacement's match count. After a scripted edit `python
  tools/eol.py check` (and `fix`). (Conflicting reports, unresolved: D147's test found the Write tool writes
  LF, one later report saw it create CRLF; `eol.py check` settles each case.) A CRLF file list breaks `xargs git add` (strip the CRs). A list a Python script writes on this workstation ends its lines with `\r\n`: `$(cat list)` then passes names ending in `\r` and no thunk slot matches; strip with `tr -d '\r'` (2026-12-13, IM8). A tool that stamps or compares a checked-in file's text (a `.def`, a build stamp) must compare ignoring line endings: git checks the files out with LF.

### 3.1 VC6 code generation

#### 3.1.1 Read first

**Triage.** Classify a near miss first: `python tools/re/explain.py OBJ SYMBOL ADDR` prints one class,
the first mismatch and the masked residue. Fix the classes in this order, since an earlier one masks
the later ones: **relocation** (wrong or unresolved target, string or symbol) -> **misplaced start**
(the window opens like another function's tail) -> **frame** (frame size) -> **field offset** (same
shape, `[reg+N]` differs) -> **literal** -> **register-only** / **order-only** -> **inline budget**
(a callee called at one site and inlined at another; `??_H` temporaries) -> **shape**. Before any
retry read `python tools/re/attempts.py show ADDR` (builders.md §2). Compiler switches: one
`tools/vc6/flagsweep.py` run rules them out; never loop it. No switch has ever fixed a near miss (every
`/O1 /O2` x `/Ob0-2` x `/G3-/G6 /GB` combination on Make_Screen_Shot 0x9182C0; the library's own
`/O2 /Ob2 /GB` was best): an allocation residue comes from the source. Count instruction rows from
`appfile.py match --diff` or objdiff, not the similarity score (0.81 stayed while rows went 3 -> 0), and
believe verify over `explain.py`'s class. One hypothesis batch (D273) is one `python tools/re/trybatch.py run
VARIANTS.py [--record]`: every form compiled lock-free on pool VMs, a <= 30-line summary (masked residue, groups of
identical code, the best form's regions; tools/re/README.md). In large x87 functions the masked residue swings: two forms that
each helped can score worse combined; compare diffs by hand. The whole-function res can jump into the thousands while the per-region
sums improve: read the region list, not the total (0x474B30).
For a stuck function's many small source forms, `python tools/re/lab.py SPEC [--section NAME] [--top N]` compiles them all as derived-class members of one scratch unit on one leased VM (~5 s for 20 forms, 27 s for 500) and ranks them by raw rows against the client (F3's lab, tools/re/README.md; DEFS needs a same-file function the client inlines, defined later in the .cpp; an exact form shows 2 raw rows in an EH function); a ranking only, confirm the best with trybatch / verify.

**Two-attempt stop rule.** After two failed attempts on a register-only or order-only residue,
record it (`attempts.py record ADDR ... --status parked --blocker register|order --forms N
--evidence ...`, stash the best form) and move on. A register-only or order-only residue never gets a
third attempt by anyone: VC6 collapses local rewrites into a few canonical outputs (Make_Screen_Shot 0x9182C0
took ~110 forms to learn this; a two-value clamp swapped esi / edi / ebp under ~120 forms); the lever is
function-wide or nowhere, and it waits for a lever proven on another function. An inline-budget, frame or
shape residue climbs the ladder of builders.md §4, then
a written explanation in attempts.csv and `LIMIT REACHED`; `attempts.py check` refuses a later retry
unless `--lever` cites a new row of the table in §3.1.2.

* **A pair that holds only with other files' exact text is a near miss (D203):** never work round other code
  (keeping a header byte-equal, dropping a needed edit) to keep a pair won earlier; aim for both changes exact
  at once, and name D203 in the commit when such a loss is accepted under D66 (the first: nav_list_builder's
  0x7B7EF0).
* **A gain with no text change is not a gain:** a full verify once credited 10 pairs (wwaudio
  sound3dhandle) with no source change and a rerun gave the baseline: rerun before keeping such a gain. A
  single-file trial (`tryv2.py`, `zhall.py`) can report +1 for an address another file already holds: confirm
  with a full library verify.
* **The inline budget, the rule itself (2027-01-01, read in C2.DLL; it outranks the measured notes below):** budget = 2 x the
  caller's cost, at least 1,000, at most 35,000. For each call site in source order, a callee dearer than what is left is refused,
  otherwise its cost is charged; its own calls share (budget left / sites left, this one included). A callee of cost 40 or
  less is free and always taken (only the unit-wide 35,000 per callee stops it). Calls behind a `return` still count as
  sites, which is why unreachable code "spends". `tools/vc6/inlinetrace.py show|cost` prints every decision with its numbers:
  work out which budgets the client's calls allow first, then look for the source form whose cost fits.
* **Three questions that replaced dead reads (0x5F3770, 0x6987A0, aux_projected_decal.h):** is a hand-written search loop that
  reads `end()` once an inlined `std::find_if`? Do the asserts' line numbers leave room for the code at the site, or was it a
  function? Is a run of floats a `Vector3` (its own copy operators give member-by-member copies, plain floats a `rep movsd`)?
  A second build (EA's 2002 client, the February stage-1 slot) is a strong judge: one source has to fit both.
* **Scratch measurements that mislead (2027-01-01):** `trybatch` applies header edits only to headers the unit includes directly: overlay the whole include chain. A scratch compile starts
  at another symbol key offset: calibrate it with the unchanged header first. `.work/im11/client.exe` is not retail.
* **The inline budget (/Ob2), measured:** each caller has a budget, raised by its own non-inline code. A
  callee costs its *source* size: dead code counts, which is why dead reads spend budget; `inline`, the order of
  definition, explicit instantiation and `auto_inline(off)` do not change a callee's cost (`auto_inline(off)`
  only removes it from the candidates), `__forceinline` ignores the budget. Top-level call sites spend in
  source order, so the last ones lose first; an expansion *before* a site takes the later sites' top-level
  budget; an inline call or dead read *after* a site takes that site's *nested* budget and sends its deepest
  nested expansion out of line, never the site's own top-level callee. Unused plain locals cost nothing; an
  unused *named* `size()` local costs like a dead read. Templates take the inline state at the file's END.
* **Budget: what the model explains (resolves "spend is forward only" against "spent from the end"):** a dead
  read after a site never changes whether that site's top-level callee inlines (the "forward only" reports);
  it does push that site's nested expansions out (reads after the last inlined site flipping earlier sites'
  `~RefCountPtr`, `_Eos` or Cast out of line; reads or assigns after the final `return`, unreachable, still
  count). Reads at the end do nothing when no site before them has a nested expansion left to cut. So a
  callee the client calls out of line at the top level means a missing source layer, not a budget form.
  Freed-budget trap: removing a spender or adding a layer pulls *later* code inline: judge the whole file.
  VC6 cuts inline expansions deepest-nested first, then, among equal depths, the earliest site first: a long
  function whose early sites lose inlining first is that tie rule, not a conflict.
  A dead `std::string::size()` spends nothing, a dead container `size()` (vector / list / map) does (2026-11-16,
  IB2: inpkeys and the tooltip forms).
* **Dead spenders (D130) and sweeps:** dead `size()` / `length()` / `c_str()` / accessor reads, `str == ""`, a
  dead find, an unused type test or a user `operator=` assignment spend budget without code. Per call or
  per callee size: conflicting reports, unresolved. **D302: never add, move or re-count one in new work** (D130 /
  D272 reverted): a function exact only with dead code stays parked; mark each existing one you keep `// device
  (D302): KIND, holds ADDR`, report it, and remove it where nothing is lost. Below, what dead code does is a
  diagnostic: it says how much budget a missing real form (an accessor, a layer, a statement shape) spends. The effect is not monotonic in the
  count (4 reads 0.91, 5 0.30, 6 exact) and depends on the file's other inlines: sweep every count, don't
  bisect, re-sweep after each structural change. Counts above 6 are diagnostics only (a parked function).
* **A dead read costs its expansion depth:** a vector's `begin()` is one level, `Get_Size()` (a layer over `size()`) two. Choose the
  read whose depth cuts the one nested expansion the client lacks: `Children.begin()` gave the client's inlined `_Tidy` in a
  not-found return where a two-deep `Get_Size()` cut a different one. The kind matters as well as the depth: a vector's `size()`
  spends more than a map's (ui_registration), and one dead read can flip which of two equal-depth nested expansions
  is cut (0x73B150). A `goto` that removes a duplicated block is not budget-neutral: re-sweep the reads after it.
* **Later-defined same-file functions are inlined (/Ob2):** VC6 inlines a non-inline member or static free
  function defined *after* its caller in the same .cpp (a non-static one also keeps its out-of-line copy), and
  a new member added near an exact caller. Where the client calls it out of line, put `#pragma
  auto_inline(off)` / `(on)` on existing blank lines around its definition (the helper keeps its bytes; also
  for a destructor reached from `delete` and `delete []`), or define it at the client's position. The pragma
  does not reach in-class or `inline` functions (rtti.h's Cast) and does not stop Unknown_Find_Field's
  inlining. `#pragma inline_depth(N)` at a file's end changes every template member's inlining in the file:
  a lever, but check every marker (one file fell from 21 exact to 8); around one function, inline_depth(1..3) does
  nothing, but inline_depth(0) does act (it sends that function's template callees out of line, see below).
* **`__LINE__` moves with every line above it:** FAIL_IF / G_ASSERT / WWASSERT / WWDEBUG_SAY push `__LINE__`,
  so any added or removed line above them (a comment, a multi-line `// NOT EXACT:`, an `#include`, a deleted
  `#define`, a pragma, a helper, a shorter `#include` replacing a stand-in block, a trailing blank line from
  the Edit tool, a variant or marker a runner inserts) moves every later assert: later functions go `none`,
  variants show false losses and can look exact while losing later ones. In an EA-derived file a comment
  line above an assert loses its pair: E&B notes go in the end-of-file `// EnB:` block (D211). Keep the
  line count (a reconstructed file's header comment included, and a data fix that drops a table's NULL line:
  keep a blank line; 2026-12-10, image builders; a definition line dropped from udpbss lost 8 functions, 2026-12-16) (techniques: "Keeping `__LINE__`" in §3.1.2; a line added to a header above G_ASSERTs (a member, an in-class constructor) shifts `__LINE__` in every function that expands them: many losses at once that look like budget, explain.py `relocation unresolved` / `literal`, residue 2, and objdiff shows only `push <line>` immediates off: put additions on an existing blank line and take the line from it) and check: `git diff --numstat`, then every
  FAIL_IF / G_ASSERT line against HEAD and the client's pushed line numbers, not only the pair count. A function that goes `none` after a `#define` or
  guard line is removed or added above it is this, not inline depth: compare the push immediates (`client.py dis`,
  our .obj) before looking for an inline cause; a blank or comment line in its place keeps every line. Deleting a NOT EXACT comment line or cutting blank padding shifts every later assert line the same way: recheck the pushed lines after each such edit. Moving a definition within a .cpp shifts every assert between its old and new place the same way: take the lines from existing blank lines and leave a blank where it stood. Removing a repeated declaration from a .cpp (to an owner header) shifts them the same way: 125 pairs lost in one such item looked pad-driven (2026-11-30); leave a blank line for each removed line and compare the pushed lines before reading a loss as a pad loss. A call that replaces a spelled-out body shrinks the file (2026-12-11): pad the hunk with blank lines until `git diff -U0` shows equal added and removed line counts; check the push immediates after the first verify.
* **Re-verify the whole file after a change:** shrinking a function (or wrapping a find in an early-return
  helper) can make it small enough to inline into callers that then stop matching; added code can make the
  file's other near misses exact (re-verify its NOT EXACT functions); a header with inline bodies, a changed
  macro (FAIL_IF's form) or an unused declaration (even one unused inline accessor line: keep accessor reads file-local) in a widely included header (duration.h,
  delta_template.h) moves the budget in files that never use it; even a body-less member declaration in a widely included class can move a stack slot in a function that never names it (prefer a `friend` declaration for an app file's access to protected members). Try such edits in a draft and run a full
  verify; compare pairs over every file that includes the header. Whether a header HAS an inline function at all (not
  its name) can flip register allocation in other files that include it (a forwarder removed from ui_mesh.h
  changed one constructor's registers; so did removing an accessor): `appfile.py match` compiles a draft apart
  from the tree and can say exact where the tree build is not, so the verify decides.

* **VIDTEST.EXE is a second oracle for a function whose copy it holds** (land, heightfield, stars, curves): compare the unit's code in it with the client's (`auto_inline(off)` round the helpers, in a scratch form only; the compare script is `lv1_vtcmp.py` in the run's folder) before searching forms; a function VIDTEST has no copy of (Split_String) has no second oracle. VIDTEST holds copies of land functions (Render 0x410B90, Limit_Levels 0x406F70, Update_Patches 0x4078F0, Upload_Lightmap 0x40A7A0, 0x46F120 -> 0x40BFB0, 0x470F80 -> 0x40D830, Build_Vertices 0x4107F0, Build_Decorations 0x416170); for Limit_Levels, Upload_Lightmap and Build_Vertices its copy equals the client's, so it is no extra source evidence there. A `source: exact` name in symbols.json can be stale; explain.py then prints "unresolved relocation" as noise.
* **A member with no thunk slot in client.exe is a file static** (the helpers of spln_db's 0x488870 and 0x487F00 were: VIDTEST.EXE's own split shows them): over the ledger's matched app functions no other member lacks a thunk; functions not matched yet are not covered.

#### 3.1.2 Look up by symptom

**D302:** rows and bullets that fix a residue with dead reads, dead finds or dead Peeks describe what the budget does;
they are not fixes for new work. Use them to size the missing real form; never land them.

Find the row for what `explain.py` or the diff shows; the bullets after the table add detail per class.

| Symptom (what the diff or `explain.py` shows) | Lever (the source change that fixed it) | Proven (one address) |
|---|---|---|
| **inline budget** | | |
| A callee called at one site, inlined at another (or the reverse); a big constructor stops inlining partway | The budget model (§3.1.1): fewer `Add`s anywhere, dead IL in a callee, an accessor instead of a same-bytes field read, a `SNAPSHOT_SAY` (§3.9) move where inlining stops. `#pragma inline_depth` doesn't reproduce it | 0x700B10 in Ship 0x6F66E0 |
| A header macro change (D165's `&&` FAIL_IF) makes callers inline more, or less, than the client | Put the old cost back with one dead inline read at the right spot (`text.size();`, `WWAudioClass::Get_Instance();`), or one more implicit conversion among explicit ones; a `return` that became `break` can move a merged return block | co 0x6FFFF0 |
| The client inlines `~list`'s `erase(first, last)` but calls `it++` / `erase(it)` out of line on a FAIL_IF return path | Two dead `size()` reads on the copied list on that path | |
| The client calls a callee out of line (an insert's last `size()`, string::erase) that ours inlines | Diagnostic (D302: never landed): one or two dead inlined reads *after* the call site show its nested budget is short; look for the client's real accessor or layer there | `DeltaCompoundClass::Add` 0x4A5670 |
| Dead `size()` reads at the function's own top level change nothing | They spend only inside an inlined callee: a find-if-set wrapper holding 1-2 reads; their position matters (one before the loop and one after: exact; two after: 0.81) | ui_group 0x598370 |
| Inlining differs although the caller's own code is the same | The budget counts loops inside inlined callees, even an empty release `WWASSERT` loop; empty `WWASSERT`s and dead loops in the caller itself count for nothing | `Process_Foreground_Load` 0x949C60 |
| A `Transpose`'s `Vector4()` through `??_H` at only one site, every stack slot moved | Tiny accessors tip the budget: `view[r][c]` (two inline `operator[]`) against `view[r].X`; `Vector3::operator[]` spends, `.X` does not | `PointGroupClass::Render` 0x954960 |
| Callers that inline a loop function call others out of line | `it++` spends budget `++it` does not (also on list iterators) | Release 0x826870 |
| An out-of-line copy right after its first caller; a member inlined at every site yet emitted out of line | An inline function not inlined there: make it `inline`, or a non-inline member defined after its callers (§3.1.1). An EA `WWINLINE` the client calls out of line moves to the .cpp | 0x6FA150 |
| Stack slots swap in a function you didn't touch | Inlining depends on the whole file: an unrelated edit moves it. An emptied function (`#if 0`) gets inlined: callers matching the other copy's call point at it | 0x6FB1E0 |
| Many callers missing, one inline to blame | Code compiled out in ours: restoring `Is_Disabled`'s `#ifdef G_CODE_BASE` matched 13 callers. One out-of-line `operator==` can hinge on the condition (`!=` keeps it out) | |
| A helper the client keeps out of line with no caller | A global, not a static (statics vanish when inlined) | connect.cpp 0x821890 |
| A callee the client calls out of line only inside an inlined function (nested table helpers, a node construct, a `_Construct`), inlined at the direct sites | The depth lever: wrap the call or the loop in a one-line inline helper (one more layer); the budget drops the deepest nested expansion | land 0x46DA70 |
| Many repeated inlinable calls all out of line in ours, the budget spent on later expansions (the depth lever's reverse) | The repeated calls sit in an inline helper: write it as a macro, and they inline again; a whitespace skip inlined at some sites only is a macro too | Render 0x474B30 |
| The client keeps a nested `_Construct` out of line | `std::distance(begin, it)` spends the budget that `it - begin` doesn't | `Remove_Dead` 0x822B50 |
| An empty inline wrapper around a find | Enough to send the find out of line, but the freed budget lets later callees inline | ui_group 0x596770 |
| A small function whose client calls the *first* case's helper out of line (one `_Eos`) | A D130 spender after the last `return` (unreachable) where one at the top fails | ui_manu 0x5B6060 |
| Nested inline temporaries flip (the sixth `??_H` Transpose temp) | An inline cost placed *after* an expression (`Matrix4(view)` in a restore) decides whether that expression is inlined | 0x9961E0 |
| `std::string(const char *)` shows three inlining profiles in one file | Budget, not source: don't read the profile as a different form | tutorial_manager.cpp |
| A hashtable's `_M_delete_node` out of line in the client, inlined by ours | In a template `p->~T()` on a function template's parameter gives `push 0; call ??_G`, the class template's own `_Val` a direct `??1`: libs/sgistl destroys through a member (`__p->~_Val()`) | kv_list 0x4B6520 |
| A hashtable's find called out of line, the key's string constructed inline; an SGI result the client converts through `const_iterator(const iterator &)` (a 0x13-byte copy) | `const_iterator it = T.find(std::string(name)); return it == T.end() ? NULL : (*it).second;`: the `const_iterator` local is the essential part, also for int keys (miss returned first); not for `const char *`-keyed tables. Table-level changes don't help. Not universal: one lookup the client inlines needed a plain iterator with `it == end()` tested first | ui_line_display 0x5A8B60 |
| The client shares one report call between two FAIL_IFs over an iterator | A `const_iterator` plus `key_ptr++` on its own line | Load_Keys 0x71BD90 |
| A caller's destructor gets extra EH states (7 -> 11) | Defining an out-of-line class's destructor in the same file inlines it into the caller's: leave it declared only when its bytes occur at several client addresses | land.cpp |
| A virtual `Set_Step` (or same-file base slot) the client inlines | Call it qualified, `LoginTaskClass::Set_Step(...)`; a qualified sibling call also adds one inline level | tsk_login.cpp |
| An aux-data lookup with `G_ASSERT(t)` inlined in many callers | A template helper `Unknown_Find_Field<T>(root, name)`: `NameClass name(...)` a local in the caller, the lookup a separate statement, no ternary | co.cpp 0x6F5E40 |
| An aux-data type test (rtti.h) inlined for some fields and called for others | A class-static `UnknownRTTIClass<T>::Cast` (a function template with an explicit argument hits VC6's one-instance bug); a cast nested three deep exhausts the budget at the first expansions, two deep at the last; then dead reads (§3.1.1) | co.cpp 0x700400 |
| An EH-tracked RefCountPtr local declared at the top of the function | Sends Find and `_Eos` out of line as the client has them (block-local: both inlined) | fontmanager 0x6D2700 |
| A large constructor loses a neighbouring inline after a header layout change | A budget knock-on, not the changed statement: objdiff for a call that replaced inlined code first | tsk_login 0x767240 |
| A string compare pushed out of line by a C-style reference cast between RefCountPtr types | Cast through a pointer (the reference cast builds a temporary) | cpacket ITEM_BASE 37 |
| The client expands std::string assign in some of many temporaries | Mix explicit and implicit constructions: the split tunes the budget | ui_cpit |
| Which helpers an out-of-line insert calls | A probe, not a shippable form: a non-inline same-file helper holding the push_back emits exactly those | Get_Triangles |
| The client calls a `hash_map()` constructor out of line with the hashtable constructor inlined in it, ours inlines it | A missing inline layer, not budget: a struct that derives from (or holds) the hash_map and has an implicit constructor sends `hash_map()` out of line (gives the client's frame too) | LookupTableSetClass::Load 0x4EC7D0 |
| One `hash_map()` is flat where the client calls it out of line, but calls `_M_initialize_buckets` out of line where it is inlined into a large owner constructor | Two inline layers of the same source: no header form gives both (a flat `hashtable(n)` gains the first and loses the second; `m(100)` initializers spend the owner's budget). Leave sgistl as it is; attempts row 0x71DCE0 | ckm 0x71DCE0 vs OptionClass 0x7F0F60 |
| Temporaries' stack slots or flags differ, and they follow the inline decisions; arguments built from `const char *` | VC6 builds an implicit-conversion temporary before the explicit ones in one argument list: write the string arguments as implicit conversions (only that form gave the client's order, slots and flags) | ClientClass constructor 0x726100 |
| Dead reads change later sites' inlining in narrow steps, and a position change does nothing | Diagnostic (D302: never landed): dead reads act by their total and the callee they inline, not by position; the count that fixes it sizes the missing real form (thresholds are exact and erratic: 0x73B150, 0x5FBD30; an inline accessor costs about two thirds of a `size()`) | client_lego_impl Add 0x72B7F0 |
| A file written from pseudocode with its own members flattened: nested std helpers (insert, begin, string ctors) inlined where the client calls them out of line; sign: an inlined member's parameter stored back into the caller's argument slot | The client calls the file's own members and /Ob2 inlines them: write them as members and call them, so the nested helpers go out of line inside the inlined copies. Route a loop or a push through the member the client calls (0x5FBD30: `_Tree::begin` x7, the push through Unknown_5F87D0) | ui_registration 0x5F1A10, 0x600000, 0x5FBD30 |
| Dead reads at a function's end compile to calls once the budget is spent | Diagnostic (D302: never landed): the budget is spent; compare the call rows before and after to see which callee the real form must spend (a dead read there can add call rows instead of spending budget) | 0x600000 |
| A block holds a `std::string` range ctor the client calls out of line (0x73F680) | A missing layer: wrap the block in an inline file-static helper; look for the real layer, not dead reads after the helper's call | cpacket 0x73B150 |
| One change loses a COMDAT instance outright | Look for its real caller among the file's flattened functions | ui_registration |
| `if (a && b)` against two nested `if`s: the same bytes, but callers inline differently | The cost is in the source's structure: try both forms when a caller's inlining is off | unknown_6af220.cpp |
| A wrapper template calling through a second template | Costs one inline level (§3.1.1): count it | signal_list.cpp |
| A static helper defined later in the file is inlined into earlier callers; the client calls it | `#pragma auto_inline(off)` around the helper. The client's callers are the evidence (`client.py callers`: a function with no callers in the client is always inlined there, keep it outside the bracket); definition order is not an inline barrier in VC6 | steering `Predict` / `Avoid_Obstacles`; damtype's section reader; sclient 0x7555B0 (/Ob2 inlined it into Shutdown 0x741BB0; the pragma sat on its existing blank lines, every `__LINE__` kept; B96, 2026-11-15) |
| The client calls a function out of line from one caller but its other callers inline it | Try `auto_inline(off)` only after an `appfile.py match` over those other callers shows they still inline it | avatar.cpp |
| The client inlines `std::string` assign at the later call sites of a long function, not the earlier ones | The budget ran out inside the function: classify inline-budget, park | ui_starbase 0x637130 |
| A callee taking a by-value `Vector2` stays out of line as in the client | Keep the by-value parameter (a const reference inlines it) | 0x543200 |
| A float max the client compiles as `fld X; fld Y; fcompp` | A double compare: `(double)X > Y`, or an inline float-returning getter on both sides; plain float compares give `fld X; fcomp Y` in every order | mv3dsnd |
| The client calls a callee out of line that ours inlines, at a site whose nested callee the client also calls out | Diagnostic (D302: never landed): a 1-16 sweep of dead reads of the client's own accessors on the same line right after the site finds how much budget the site is short (the count matters, and the kind, see §3.1.1; cliffs are common); replace it with the client's own accessor calls. Sweep the whole file: the lever can cost another instance elsewhere | 0x57DD20, 0x597E40, 0x593180 |
| **register-only, order-only** (two attempts, then the stop rule) | | |
| A byte-order call's argument (`ntohs` / `ntohl` / `htons`) loaded through ecx / edx where the client uses eax | Westwood's network code (Kettler's wnet: Renegade `Tools/wnet/packet.cpp`, `field.cpp`) reads the field into a local and swaps it in place: `x = hdr->F; x = ntohs(x);`, every field of the header alike (one or two fields only made it worse). A `#pragma pack(1)` header struct alone is byte-neutral, but through it a read can pick the client's registers where the cast offset does not (0x851AE0: 8 without, 6 with). Lines added above a `__LINE__` user (FAIL_IF, INFMSG, Message_Warn) look like a register interaction: keep the hunk line-neutral | 0x8514D0 (13 -> 6), 0x851AE0 (14 -> 6) |
| A constant loaded before a variable, or the reverse | Operand order: `elapsed * 0.05F * K` loads the constant first, `step = elapsed * 0.05F; step *= K;` loads `elapsed`; `a == b` vs `b == a`, `Pos > size` vs `size < Pos` differ (D18/D28) | |
| Registers differ around a call or an argument | A temporary, a local copy of an argument, or a member / id read into a local before the call (`int id = Client->X; Packet p(N, id);`); one shared variable reusing a dead argument slot. `tools/vc6/trydiff.py` keeps a variant's object for `objdiff.py` / `explain.py` | Accept 0x82A6C0 |
| A member read twice, or read before a temporary, where the client's register order is the other one | Read it through the class's own inline accessor (`Get_Selected()`, `Get_Unknown3C()`, a neutral `Get_*` in the class header, NAME 1): the client inlined that accessor, so its load order is the client's; an out-of-line copy of the accessor in the client is the sign | 0x74EDB0, 0x7683F0, 0x7B2B30 |
| The client keeps a single-exit function's `int n` length local in a register, ours folds it away | VC6 folds the local away where an early `return(literal)` exists: keep one exit (small letter-rule helpers) | |
| Register-only: the client loads the called object after the arguments | A named local for that object (`RsTrackClass *track = ...; track->X(a, b);`) | cpacket 0x737610 |
| The client loads packet fields, ids or a member chain before the argument pushes; a member pushed before `mov ecx,eax` after `new` | Read them through (file-static) inline accessors (`Get_Avatar_ID()`, `Unknown_Player_ID(Client)`); `View_Of(this)->f(args)` loads ecx before the arguments; a bare spilled `this` the client reloads before the pushes resists `X_Of(this)` (2026-11, 0x43C780) | cpacket handlers 32-35 |
| A different frame slot for a helper object | A temporary (`X().Unregister(p)`) gets another slot than a named local | memconn.cpp |
| Registers of an inlined `DynamicVectorClass::Add` on a global | The global's linkage (file-static or not) orders them; or a `DynamicVectorClass &` local | |
| A register mismatch on a converted argument (`ntohl(*(int *)p)`) | Assign twice: `len = *(int *)data; len = ntohl(len);` | tcpconn.cpp |
| A virtual call in a destructor | `((Base &)*this).X()` | dbgconn |
| The prologue loads the arguments' members in the wrong order | A temporary or reference local that reads the member first: `const Vector3 &min = boxtest.SweepMin;` | Cast_AABox 0x465030 |
| `[base + index]` operands swapped in a store | `mask[row + i]` with an unsigned row offset, not `row[i]` through a pointer | land's sea mask |
| A pointer kept in a register across two member stores | An inline setter on the class; a local pointer for two stores through one member gives one load | ui_manu 0x5B4850 |
| A direct member store or load scheduled elsewhere | Store through a local pointer to the member: `RenderStateListClass *list = &RenderStateList; list->Current = x;` | rs_track 0x460940 |
| ebx / ebp saved up front in the client, after the early exit in ours | Declare locals at first use and return per branch | Play_Audio 0x806BD0 |
| The client's zero register (`xor ebx,ebx; cmp reg,ebx; push ebx`) | Write the `= NULL` store in both branches | ui_scut 0x612430 |
| A per-branch pointer reload; one shared indexed load before two calls | `(font = style.Peek())->X`; `if ((p = a[i].Peek()) != NULL)` | ui_cpit 0x5845A0 |
| The client still indexes `array[index]` after testing `index == 0` | It tested the member the local was copied from, not the local | ui_group 0x592A80 |
| An order-only residue in a scheduled store pair | Model the 8-byte member as two ints | opcode 108 |
| A class template in a header struct member moves registers (`TPoint3D<int>`) | Define such structs in the .cpp after the affected functions | fontdatabase Load_Init |
| Calls in a `+` chain evaluated right to left | Separate `size += ...` statements | Get_Data_Size |
| A whole function's registers off in a strtok loop | One `char *token` for every strtok result | Load_PGM 0x4637C0 |
| Index scheduling off where ours expands same-file accessors by hand | Call the client's accessors (`Get_Height(i, j)`): they fix the scheduling and spend the budget the client spends | heightfield 0x464600 |
| A clamp: the client's `movsx` and compare | Through an int local: `v = x; x = v < 6 ? v : 6` | avatar_desc |
| `end()` read through the wrong register in a vector append | `push_back` and `insert(end(), x)` differ: try the other; also `pop_back` vs `erase(end()-1)` | Flush_Lines |
| A repeated null test of a literal / 64-bit memory value: the client re-tests, ours threads it | Unsolved stop signal (VC6 SP4 value threading): after `if (x == C)` on a register local a later `x == K` folds on every path through copies, unions and no-code statements; the test survives only for relational compares, undefined values or real code between. 8 header and call forms plus a 30-flag sweep changed nothing | ShdMesh ctor 0xA08F80 |
| A float read through an inline getter goes through the FPU, a direct member read uses integer moves; an x87 `fst` / `fstp` double store | The product written twice in the temporaries' constructor arguments gives the `fst` / `fstp`; use the getter or the member read the client's bytes show | eff_seek 0x6F1C40, debrsint.cpp |
| An order-only `fild` residue next to two float locals | An unsigned frame time converted once into a named float, after the other float local | user_click_indicator.cpp |
| Inlined file-static helpers get the client's registers only with the new value as the first argument (old value in ecx / esi) | Argument order of an inline helper moves registers: try both | recustomization_cost.cpp |
| FP work the client fetches early (all heights before the differences) that ours schedules after a call | VC6 schedules independent FP work above only the last call of a group: fetch it up with the others | candidate (one function): 0x46F120 |
| x87 operand order of a sum or ray end reversed | Copy first, then the compound assignment (`p = a; p += b`) flips the order against the one-expression form. Unrelated slot differences shift it too: fix the slots first | 0x7A7560 |
| x87 load order of an inlined `Vector3` sum argument | The `+` operands' order decides it once inlined (`pos + Extent` against `Extent + pos`); the out-of-line copy is the same either way | px 0x44F8F0 |
| x87 operand order of a vector product: the two arms of one function load rows in opposite orders | The order follows how the vector was made: constructor-built (`Vector3 o(a, b, c)`) loads X first, member stores (`o.X = ..; o.Y = ..`) load Y first; copy the client's arm by arm (2026-11) | eff_line 0x6E6030 |
| A parked register / order function whose region has a different row count in ours and the client's | A source difference, not a register choice: read the client's bytes in that region first (one store per branch cross-jumped, a turn through another accessor, a reference local) | 0x6F3FA0 |
| Same-liveness slots swap (two locals, two scalars, an index and a count) | Dead end: names, declaration order, scopes and earlier file content give byte-identical objects. Leave it parked | 0x4691D0 |
| **shape: returns, tails, loops, switches** | | |
| test/setne against neg/sbb; shared or separate `return false` tails | `if (g()) return true; return false;` gives test/setne, `return g();` neg/sbb; a shared `return false` tail is `if (p) {...; return true;} return false;`; an eax-wide 0/1 is `return(!a() && !b());` | |
| A plain `sete al` | `if (f() == 0) return(true); return(false);`; `return(f() == 0)` doesn't | |
| The client addresses records as `[ptr + IV]` or keeps extra induction variables; ours has one counter | Reuse a counter declared earlier in the function (a shadow of an outer local) as the loop index, or write `for (i = 1; i < 7; i++)` over `[i - 1]` tables for three induction variables | 0x46E670, 0x47A2F0, 0x5629E0 |
| A loop's registers differ and its last block is the loop's tail | `continue` on a miss against the body nested under `if (found)` allocate differently: try the nested form, with `while (true)` loops | 0x634140 |
| A switch whose `default` sits after `case 0` in the client's layout and tables | `case 0: ...; goto gen;` and `default: gen:` with the shared body under the default label | 0x512BB0 |
| `setne` / `test` on a compare result | `bool changed = a != b; if (changed)` | ui_manu 0x5B67C0 |
| The client repeats a success tail (`Handle = 0; return true` three times) | A return inside each success block (one tail, an `ok` flag or `&&` chains merge it) | `Try_Connect` 0x8290A0 |
| Ours merges two failure tails the client keeps | Nest the first case's success path (`if (x != 0) { ...; break; } return(false);`); early `return false` when `find()` returns `end()`. Still open: `Listen` 0x82A470 (`attempts.py list --blocker shape`) | 0x826D00 |
| An early `if (x == NULL) return(false);` keeps its own epilogue where the client shares the FAIL_IF exit | Wrap the rest in `if (x != NULL) { ... } return(false);` | scriptedmovie 0x807600 |
| A sibling function exact with a nested success path, ours (copied from it) differs | Read how the client's early exit leaves before copying the sibling's nesting: a `jne` past the stores to a `jmp` of its own is a separate return, a `je` into the shared ending is the nested form (2026-11, 0x43C780 against bridgesounds 0x436BF0) | 0x43C780 |
| Two FAIL_IFs sharing one exit | Nest them as `{} else {}` | attrib_dir |
| A duplicated WWPROFILE destructor test at a branch's end | An early `return` in that branch; a guarded reporter matches only as `if(!cond) return` | land |
| The client leaves a loop by a jump to the single return | A `goto` to the single return | `Get_Log_Directory` |
| `jb top` against `jae exit; jmp top` | A for loop gives `jb top`; `jae exit; jmp top` is a do-while behind a count test | the array templates |
| A pump loop duplicated / rotated | `while (true)` where ours had `for (;;)`; a loop with a mid-body break rotates as `for (;;)`, not as `while (true)` | tcpconn.cpp |
| A near jcc where a short one fits in an "if NULL create; Add_Ref; return" getter | Return inside the creating branch too | proj_man 0x492290 |
| A strtok path walk with one strtok call at the loop top | `while (name) { next = strtok(NULL, sep); if (!next) { last step; break; } ...; name = next; }` | rs_track |
| `push_back` keeps 0 in a register and calls insert out of line | `push_back(T(x))`; three field stores into a named local don't | |
| A copy walk, a getter or a map entry from control_keys_manager-style code | `push_back(&*it)` for a `vector<T*>` fed from `vector<T>::iterator`; `M &m = map[k]; m.Init()`; `end()` tested first in a find-returning getter; a copy walk over two iterators where indexing misses; the cleared-key case returning first; a struct with its own constructor where an aggregate initialiser misses | control_keys_manager.cpp |
| The client materialises `begin()` before a hashtable loop | Declare the iterator before the loop: `T::iterator it; for (it = X.begin(); ...)` (per function, not per file) | inpdsp 0x429800 |
| A caller that expands a find loop matches only with `x.end()` re-read each pass | Don't cache `end()` in the loop | ui_group Add_Member |
| `mov eax,key; dec eax; je` | A one-case `switch` with the default written first | ui_scut 0x610A40 |
| A 4-argument `_Sort_0` call (push 0; push a garbage byte) | std::sort with a comparison functor; `operator()` giving `mov eax,1` returns int | ui_scut 0x6129C0 |
| An out-of-line loop function also inlined one level into its callers | A self tail-recursive `X_Rest(p, left)`; a plain `while` gets fully inlined | boolpars |
| EH state numbers or the bigger inline expansion on the wrong branch | Lay out `if (a) X else Y` with the client's then-branch | ui_chat_panel 0x563910 |
| A word load, `shr`, test-1 sequence on flags | bool accessors on bit fields (the "Bit tests" bullet below) | inpdsp 0x42A410 |
| A bitfield test compiled as `shr` / `test cl,1`; `if (!Is_Active())` loads `al` first | An explicit `(bool)` cast on the test; `if (!Active)` (the member) compares the member instead | ui_dynamicwindow.cpp |
| A plain bool member test loads into `cl` where the client has `al` | An inline getter for the member gives `al` | (2026-11-19) |
| `if (a \|\| b) {X} else {Y}` lays Y first while the EH states follow source order; `while (flag)` gives the unrotated loop | Known layouts: judge by the bytes before choosing the form; a bool helper written `if (find != end) return(true); return(false);` gives `je` / `mov al,1`, `return(find != end)` gives `setne` | unknown_6af220.cpp |
| A switch whose cases push the full argument list and share one call | The client has a call per case with a `break`, not a shared tail | user_click_indicator.cpp |
| `setne dl; mov [esp+N],dl; mov eax,[esp+N]; push eax` before a call taking a bool | A named bool local: `bool b = expr; f(b);` | shiputils 0x80F470 |
| `test al,al; setne al` after a bool call, or a bare `setne` for a byte / int compare returned as bool | `return x ? true : false;` / `return (a != b) ? true : false;`; `!!x` does not give it | ui_starbase, recustomization_cost.cpp |
| A loop helper whose first call is peeled (do-while, `for(;;)`, goto); the client loads a constant on one exit | Only `while (true)` with a return at each exit keeps the client's loop; the constant on one exit means two return statements, not one after the loop | avatar.cpp |
| The if / else block order is swapped | A `goto` into an if-body, or a `bool ||` guard, swaps the blocks: avoid both | emote_data.cpp |
| Several "return zero" paths | Each is a separate early return: Ghidra's nested if-structure is misleading | steering (unknown_445740.cpp) |
| A loop bound compiled to a signed `jl` against an unsigned count | An `(int)` cast on the count | |
| A `box.Extent` read the client does through one pointer (`add eax, 0xC`) | `const Vector3 &extent = robj->Get_Bounding_Box().Extent;` | eff_pass.cpp |
| A callee returns int in eax but a caller reads `al` as bool, and declaration and definition will not link | C linkage (`extern "C"`) on both | distance_calc.h 0x831F90 |
| A small value class (a few scalars, a `_Tidy(false)`-style call) is copied through bitwise inline code where the client's bytes show a user-written inline copy (constants as immediates, the call out of line) | Write the inline copy constructor + `operator=` the bytes show (the value-class copy). NOT for a class with a member that already has a user `operator=` (`Vector3`: the implicit copy is already a non-trivial inline call; avatar 0x780810 and radar_data 0x7BBC00 showed no change) | |
| A loop's induction values or array bases differ | The client's running indices (`rows index++`, `yp - 2`), `j = i + k` for a `k * 3` index, a per-block array declaration, the exit value of an index used after the loop; a same-file helper inlines under /Ob2 only where the client's bytes show it | candidate (one function): 0x470F80 |
| Zero stores in the order a, b, g, r | The chained zeroing written in reverse: `r = g = b = a = 0` | candidate (one function): 0x4691D0 |
| A flag the client builds with `sete` / `je` where ours branches | `bool rebuild = !newer; if (newer) rebuild = !Load_PLD(...)` | candidate (one function): 0x4691D0 |
| One late constant-address load (`lea`) and a `mov al,cl` in a block where the client has them one block earlier | The jump-threading signature: VC6 threads the jump unless a statement that emits no code sits between the two loops; the client's source has one (a probe store proved it) | candidate (one function): 0x8099B0 |
| explain.py class `branch`: code identical once masked, a jump target or jump length differs | A logic difference, not a layout one (a short `je` where ours is near: a search done in a case the client skips). Compare the jump lengths or run objmatch; trybatch's identical groups mask branch targets A masked residue hides jump targets at any residue: an order-only residue-8 function had 14 jumps going elsewhere and was 32 bytes short; compare every jump target (a jcmp-style script; trybatch BRANCH) before calling the rest order. | 0x7A7560 |
| Switch case blocks in another order than the client's | Dead end: VC6 orders the blocks itself; moving the cases in the source does not move them (only default's place moves: the `goto gen` row) | |
| **frame** | | |
| Each inlined copy has its own buffer slot | A function-scope buffer gives each inlined copy its own frame slot | 0x752E60 |
| The client's frame has one slot nobody stores to | One function-scope array (`float rgb[3]`) shared by sibling blocks' colour groups: slots only some groups write stay unwritten | 0x4909D0 |
| An `int[2]` (small array) local the client keeps in registers | Index it only by constants: it stays in registers and takes no frame slot | |
| The frame size differs | The frame counts every local: a difference names a local too many or too few (a second RECT: +0x10; `char name[MAX_PATH + 1]`: +4) | 0x9182C0 |
| A temporary for an `Add()` argument grows the frame | A cast temporary instead of a named local | opcode 128 |
| Locals share dead parameters' stack slots in the client | Declare the locals at the top of the function, not in a later block | udpconn.cpp |
| Switch cases with frame slots of their own | Temporaries, not named locals (named locals share one slot) | ui_cpit |
| Two NameClass locals sharing one stack slot in the client | Put each inside an inline helper; two block-scoped locals get two slots | ui_manu 0x5B3640 |
| A frame off in a loop over a computed index | A hoisted invariant in a named local: `int slot = Bar*3+1;` | ui_scut 0x611300 |
| Our loop hoists addresses into stack slots the client doesn't have | Move loop-invariant inline math (a Matrix3D multiply) out of the loop | 0x9BEB20 |
| Index-building loops: the client keeps a running row base | `int row1 = 1; ... row1 += nx` with the Adds in the client's order; also makes the static guards exact (`mov cl,al; or cl,N`) | 0x9961E0 |
| A frame 0x30 too small; int-move copies | A Matrix3D local (its user copy constructor) | client_lego_impl |
| A 12-byte local holding a translation | `Matrix3D::Get_Translation(Vector3 *)`, the out-parameter overload | 0x479A50 |
| One-byte temporaries where the client passes an empty tag type by reference | A fresh temporary per call | co_data |
| A float member initialised before the next unwind state | It belongs to the inline member whose constructor initialises it, not to the caller's frame | ui_power.cpp |
| The client's frame counts by-value `Matrix3D` / `Vector3` copies whose dead stores VC6 removed, and lacks the temporaries where the source used in-place operators | Sign: frame slots written by integer `mov`s from `[reg+N]` at 0x10 strides and read back with `fld` (the scanner `lv2_intcopy.py`): copy by value where the slots are, operate in place where the client has none; slot order follows operand order in a product; when the client keeps a vector's components on the x87 across a `Length` / `Length2`, look for a second copy of the same subtraction (a temporary or `Distance`) that VC6 merged with the named one | |
| Frame class, code identical once masked; the client's frame differs by whole objects (temporaries or inlined locals that share, or do not share, slots with later locals) | Change the block shape, not the declaration order: a temporary -> a named local (its own slot); `if (!p) return;` -> `if (p) { ... }` (inlined locals share, later locals pack into dead argument slots); if-return with function-scope locals instead of if / else; an inline callee's `?:` -> if / return (its temporaries are reused by the caller). Does not fix chatgadg 0x65E250's buffer order | ui_option_font 0x5CC9D0, ui_attrb_skills 0x54A640, client_item_property_special_level_requirement 0x530AA0, fontdatabase 0x6C52B0 |
| Frame short by the size of an address-taken object (a `DynamicVB` access class) in a late block; its client slot is shared with nothing | Widen its scope so it lives from the top of the function | candidate (one function): 0x9961E0 |
| Frame short by 0x30 | A `Matrix3D` temporary (a light offset built as a matrix) | candidate (one function): 0x50F1B0 |
| A `Vector2` call temporary the client packs into a dead local's slot | Build the call temporaries right to left (each argument in its own `Vector2`) | candidate (one function): 0x7AD850 |
| Locals the /FAs listing puts in one client slot | Map the listing onto the client's frame (`trybatch.py --slots`): locals that share a client slot are one variable or a temporary | candidate (one function): 0x47A2F0 |
| A form cuts the masked residue while raw rows rise | A slot moved, not the code: run `trybatch.py --slots` on the kept form before keeping it; judge by the slots as well as the masked count. The masked residue is blind to slot roles and to frame-slot rows; a masked count above the raw one is a misalignment in explain.py / trybatch: read the raw rows and objdiff before trusting it | 0x47A2F0 |
| **constructors, destructors, vtables** | | |
| A destructor that is a lone `jmp` to the base's, or one that stores the vtables first | The compiler-generated destructor stores no vtable; a user-declared `virtual ~X() {}` stores them first (and adds an EH state to its owner's destructor): declare one exactly where the client stores | 0x4AA210 |
| Members stored before or after the vtable | An init list stores members before the vtable (in declaration order), body assignments after it; the base's vtable store comes first and is dropped | 0x4A8370 |
| A base vtable store that survives in the client | A member initialiser reading through a reference that may alias `this` | pkunknown 0x888B60 |
| Virtual slots in the wrong order | Overloaded virtuals are laid out in reverse declaration order; a same-named overload of a base virtual takes the slot right after the overridden one | dbgconn.cpp's `Describe` |
| A base function kept in a slot plus an empty own slot (`ret 4`) | A changed base signature hides the virtual: the derived overrides became new virtuals | 2f9bb70 |
| `Value(...)` stores into a +4 subobject that keeps its own vtable | A member object, not a second base | boolpars |
| A base's sub-block destructed in the wrong store order as plain fields | The block is a struct with its own inline destructor | client.cpp +0x0C |
| The destructors that expand a member struct's destructor gain an EH state | An empty user destructor on the struct: drop it | ui_group |
| An out-of-line "constructor" called through `??_H` without `mov eax, ecx` | A default-constructor closure: give the constructor default arguments | 0x71BD70 |
| An out-of-line 16-byte copy (`mov eax,ecx; ... ret 4`) | An inline user `operator=` the budget cut: declare one | 0x80B100 |
| A derived destructor stores its base's vtable last and its members' EH states are shifted by 1; or the client's implicit destructor stores no own vtable | A base class with an empty inline virtual destructor adds that state and store (as does an empty user-declared one on the class itself): when the client shows neither, declare no destructor | SelectorClass; PassEffectClass |
| **field offset** | | |
| `[reg+N]` differs in otherwise equal code | The displacement can belong to another class: trace the register before patching; `tools/re/layoutdiff.py` tallies offsets per class. explain.py picks this class from its first-mismatch window, so a one-row misalignment reads as a `[reg+N]` difference: check objdiff's alignment and the register-masked memory-operand multiset first (equal multisets: codegen only) | 0x470F80, 0x796440 |
| A `malloc`'d / `new` size larger than the class | Extra E&B members, or a stray `#pragma pack(4)` | `FastAllocatorGeneral` |
| Several members reached through a pointer to a sub-block | Those members are a struct | pkunknown 0x888B60 |
| **literal, floats** | | |
| One `exp` call where ours has two (or the reverse) | Two `(float)exp` of one argument merge, `expf` doesn't | |
| `fild qword` (high dword 0) + `fidiv dword` | Unsigned `(float)u / (float)v`: such parameters are `unsigned` | |
| `mov dword [..], 0` among register-zero stores | That member is a float | |
| A float constant loaded from memory (or divided at run time) where ours folds | A named or function-scope `static const float` (VC6 does not fold it) | `Prepare_Lighting` 0x46C730 |
| A float copied through the FPU (`fld`/`fstp`) where ours uses `mov` | The value goes through an inline setter's parameter or an inline getter | soundlib |
| `v*(p*k+1)` folded where the client computes `v + (v*p*k + a)` | Spell it as the client computes it; read the old value before calculating | attrib_dir |
| `fmul dword` where ours has `fmul qword` | `float * literal` folds to the double: `DEG_TO_RADF(x)` or `(float)atof(p) * k` | 0x806AF0 |
| A static `__int64` initialised at load time | `static __int64 x = 5;` gets a dynamic initialiser in VC6 | ui_manu 0x5AF9D0 |
| A `static const int` read from memory where ours folds it | A class static defined after its uses | boolpars |
| A FAIL_IF / assert string the client pushes names a variable ours lacks (`ret == SOCKET_ERROR`) | Renaming the variable inside the macro changes the string (relocation masking hides it): a nested block that re-declares the same name as a local copy | 0x82A470 |
| **reading the client** | | |
| `ret 8` / `ret N` with ecx set, or never read | Still a member function, even if it ignores `this` | |
| A body equal to two later functions | Both are inlined into it | Process_Messages |
| 0x9CCD10 (`xor eax,eax; ret`) in a vtable | A pure virtual slot: `= 0` | |
| A static function right after an unrelated one (misplaced start) | A static sits right after its first out-of-line caller | 0x4B43E0 |
| A helper the client calls out of line from one site | A file-static helper defined after its caller | 0x872E30 |
| An unreferenced client function next to a not-exact caller | The out-of-line copy of a non-static helper the caller inlines: define it non-static, non-inline in the .cpp; a callerless function beside siblings inside `auto_inline(off)` may be such a copy of an everywhere-inlined one: keep it outside the bracket | land 0x46EE60 |
| C2660 on wwlib vector.h's placement `new[]` | Declaring `operator new[]` in a file makes VC6 resolve it there: declare the allocator's members instead of including FastAllocator.h | unknown_new.cpp |
| A direct call to a client virtual where ours goes through the vtable | Qualify it: `client->ClientClass::Add_Object(...)` | scriptedmovie |
| A call order or frame off around by-value arguments | `Get_Client()` inside the argument list; a named copy before a by-value argument; block-scoped temporaries | 0x808330 |
| A RefCountPtr released twice in a row | `REF_PTR_RELEASE(ptr)` | scriptedmovie |
| `G_ASSERT(!"text")` tests the string pointer | VC6 doesn't fold it: keep the form | cpacket |
| One inline source that fixes the inlined copy and breaks the out-of-line one | Expected: judge by pairs over both | 0x801D70 |
| `setne / test al,al` on a RefCountPtr test | `0 != ptr` (ref_ptr.h's template operator!=), not `if (ptr)` | client_lego_impl Init |
| `lea reg,[node+0x14]` on a table node's value | A reference local to the value: `T &v = (*it).second` | client_lego_impl |
| Two `sete` combined | A bitwise or of the tests: `(a == 0) \| (it == end)` | client_lego_impl |
| A second triangle's normal through TriClass | Set all three V pointers again before the second triangle | land Compute_Normal |
| Both sums of a Vector2i computed before the two stores; `lea` addressing | `Set(a, b)` on a reference local; member stores don't give the `lea` | land |

**Inline budget: more levers** (the model and the dead-read rule are in §3.1.1)

* **What sends a Cast / find out of line (aux data, the Find / Cast pair):** the unit that moves it is a statement-level inline call of a non-static member, also nested inside an inlined callee that runs before the lookup; a static wrapper, `(void)0`, `;` and most accessors inside a subexpression are not units (test per function: one accessor in a subexpression counted in one function and not in its sister). An inline call spends the lookup's budget only after the lookup at the function's own level. Count first: k diagnostic statement reads (`x->Get_Client();`, never committed) give the number of missing calls (1..6 exact, 0 and 8 not), then name the real members. A conversion at an argument (a reinterpret cast node, derived-to-base) counts in the caller's budget with no bytes, and inside an inlined Find it weighs one unit.
* **A callee's own auto-inline cost counts statements:** `(void)0` and an explicit `return;` count, `;` does not; a helper replacing a repeated statement pair lowers the cost of the function that held the pair (check its same-file callers). An inline first used in an earlier function changes a later function's count (a setter used only in one function moved a later function's residue); an out-of-line member defined later in the same file is a real inline call at its callers. A `return` that is the base's inline `Process_Input` can look like a plain `return(false)`.
* **A member read spends or frees inline budget by how it is written, and the lever runs both ways:** an inline accessor (`Get_Unknown3C()`) spends nested budget at its site like a dead read, a direct read of the same member spends none. Ours inlines a callee the client keeps out of line after that site: replace the direct read by the class's existing inline accessor (it stands for a dead-read device; `tools/re/accessorsites.py` lists the sites and the accessor to try; each needs a control). Ours calls out of line what the client inlines: read the member directly (a direct `old->GameID` freed the nested budget and the dead `size()` went). The residue's direction decides. A callee the client keeps out of line at one site only wants a one-argument inline overload or a file-static layer first.
* **`budgetdev.py eaxscan` false hits (accessor leads):** a hit is an accessor lead only when the client's load into eax is the whole read. Not evidence: a callee-saved register (esi, edi, ebx, ebp) read again after the call is a named local, often inside an inline helper (the member held across the call); a load that overwrites its own base register (`mov esi,[esi+N]` with esi = this, dead afterwards); a row whose call column is '-' (no call site). Check each lead's register after the call before building an accessor form; a form the client's bytes back and that verify keeps lands, one without evidence is only a device swap.
* **A costlier callee shape replaces an `auto_inline(off)` bracket or dead reads with identical code:** a statement form that spends more in the callee (`else` / `else return` / `continue`, `!= NULL`, `erase(begin, end)`, a result local, a find or player-id swap through the class's real accessor) sends the later expansion out of line as the client has it. Try the shapes before a bracket; narrow a needed bracket to the functions the client's out-of-line calls name (it spends on everything inside it) and cite those callers. A dead find with a NULL root spends the find's body, not a read.
* **An inline RenderObj setter spends inline budget like any accessor:** `Set_Force_Visible(true)` before a neighbour's call (the client's bytes show one call fewer) put an out-of-line `Switch` and an inlined `Convert_Color_Clamp` back (Rect3DClass ctor); a setter added or dropped for another function's lever moves pairs elsewhere. An inline member setter on the class spends less than a file-static `float &` helper with identical code (ShipPIPClass's rate setters, 0x624E50).
* **A getter's failure path with an inlined `std::string(NULL)` stores `_Eos` in the other SIB order (`[ecx+ebx]` against the client's `[ebx+ecx]`):** a dead `std::allocator<char>().max_size()` in the FAIL_IF block flips it (D14's lever from 0x81AEB0; the four InvDataPeekClass getters 0x68A090 / 0x68A270 / 0x68A450 / 0x68A8C0 exact); where the success path is the inline one (skill_data_peek 0x6A5730) the device does nothing. The allocator `max_size()` device acts only on an `_Eos` store residue: a different residue class does not move.
* **Forms that made functions exact (2026-11-28 evening):** a valid test as one ternary inside the compare (co 0x6F5F60); members initialised in declaration order (0x436A60); a `moved` flag set in the clamp branches and one `if (moved)` call (0x431AA0); one ternary per modifier, the control value stored in the parameter's own slot, a short copy for the tests (0x430CA0); a NULL data local first, assigned in `new`'s argument (0x7A52F0); `Set_Entry_Sent` written out, id before stamp (0x4AB7D0); `AccelClass::Set` computing IsActive from the members just stored (0x4990C0); a `DeltaMission *const &` slot reference (0x5C66D0); a named robj local in the caller 0x617660 (0x616220); `Free_Unused`'s drc local and a static `RefCountPtr<INIManager>` from the two operator= instances (0x4EA2B0, Get_INI); wlib's getPointer, i declared before (0x850FD0); a `const MoneyClass &` local in a MoneyClass specialisation (0x4A7630); block-scoped Min / Max / filter names (0x5B4B10); named AuxDataName block locals (0x74BFB0); both PreviousAttempts finds as `Unknown_5B3580(true)` (0x5B3640).
* **VC6 decides inlines in reverse evaluation order:** a dead read after a string temporary pushes its `_Eos` out of line (ui_friends 0x534CA0).
* **A callee's own source sets its inline threshold:** `!= 0` on an inline result, or a `long` where the client has an `int`, costs more budget at every caller; read the inline decision per site, not from the residue. A block reached by `goto` is laid out at its predecessor but weighed where it is written (ui_registration 0x600000).
* **The /Ob2 budget grows with the caller's statement count** (braced blocks add more), and a relocation-count profile (`tools/re/inlineprof.py`) shows the per-site decisions where the masked residue does not (SClient 0x74CA90). Mass seen in one function: a brace pair ~1 unit, an `operator->` or a nested `?:` ~3, a dead `Peek()` 2-3, an empty statement nothing. A one-line `if` / `else` spends less than the same code in braced lines, helper bodies included (0x5FA900's copies).
* **An out-of-line STL helper can vanish from the object when another function inlining the same callee changes form:** pay the budget with one client-evidenced inline call elsewhere (`list::begin` 0x5922E0 kept by ui_friends 0x58FBA0).
* **Reading an inline-budget function (2026-12-03):** the residue is periodic in the unit count: map the ladder (the residues at each unit count) before choosing a form. Brace pairs count; an accessor as a statement costs differently from the same accessor as an argument; `x.operator->()` spends 1 unit, `&*x` 2 (0x71B1F0 exact with `DefPtr = &*def_ptr`, no dead read). Declarations, scopes and bool constants do not move VC6's inline decisions. The masked residue misleads here (0x5FBD30: inline-site differences 8 -> 2 while the masked residue rose 189 -> 318): judge by the call-sequence diff.
* **VC6 cuts the nested inline sites of one statement out of order (1..4, 8, 5, 6, 7):** a diagnostic count of dead reads before the cliff and after the return sizes the missing real form (D302: never landed; ui_registration 0x5F3770).
* **A function with no caller in the client is its neighbour's inline layer:** draft its body as that layer, not as a
  function of its own (land.cpp's Load_Prototype_Names); and a D302 inline-helper device whose body equals an uncalled client function of the same object is that function: call it and the device goes (ui_starbase's 0x63C4B0). Every app function has a thunk: "no caller" means no call or jmp through it and no dword reference. **Dead reads act by their total**, not their place: sweep the
  count of identical reads. **Your own statement mass moves the budget both ways:** statements added to a function
  that is itself inlined can stop an inline in its caller, and fewer can start one.
  A body written out in two functions and called by two others can be one function nested in another: look for a caller whose code is another function's whole body before reaching for a pragma. An uncalled same-file function whose body a near miss writes out, or whose calls the client makes out of line in it, is that
  near miss's inline layer: call it there instead of the written-out body (found by statement copies; it closed members of
  galaxy_map_render, the ui_group / ui_registration destructors and a registration case switch; Set_Corners 0x44C900 has no
  candidate). A written-out copy of a same-file function called instead, with no gain, leaves the object unchanged or worse: log it in attempts. A try script that
  runs `git checkout` on the file resets it: commit before running one. An out-of-line thiscall getter COMDAT in the client (`mov eax,[ecx+N]; ret`) means the class had an inline accessor; for a function with no caller, read its inlined copies in the caller for the source shape (a join point means one variable) (0x603A60).
* **Levers that closed inline-budget and order near misses elsewhere:** step with `Next_Valid()`; an unused argument
  for a `ret N` mismatch; increments inside conditions; the object read into a local before the call; `clear()` for
  `erase(begin(), end())`; the member passed instead of the local; the client's own member as the missing inline
  layer; plain `RefCountPtr` elements instead of a one-member struct; an inline overload layer; dead reads in a shared
  inline constructor; a case's own copy of the next case's body.
* **An extra inline layer moves the budget:** one no-code inline layer (a handle method, a file-static
  forwarder, a qualified sibling call, a template like SignalMap's `connect`) leaves one more nested call
  out of line; writing `it._Inc()` out removes a layer. One layer left exactly the client's first operator=
  out of line, two left two. Try it before declaring a residue final; with 8+ dead reads after it the layer
  itself goes out: use the shallowest one. A layer acts on the callee one level below it, not the deepest.
* **A file-static / inline helper can be evidenced by the inline budget (2026-12-04, cg1: handlePacket 0x851AE0's byte `Cord_Get`, buildHeader 0x8551F0's byte `Cord_Put`, 31 -> 2):** subset diagnosis: keep the helper (the byte reader / writer) only at the sites where the client's inline count needs it and call the plain form elsewhere; the subset that cuts the residue is the client's form.
* **A header change that only adds an inline member's declaration can move a function's budget by one row (2026-12-04, cg1: handlePacket 0x851AE0 4 -> 5):** measure every user of the header after such an edit.
* **Top-level budget details:** it runs out in a narrow window of dead reads (sweep by 1); the function's own statements raise it by about 3 units each, and a dead read inside a helper sends the helper out of line. A D272 dead read can stand in for a real accessor: sweep accessor forms together with the dead-read count. A near-miss form can be an accidental budget device: when a region goes exact but rows appear elsewhere, keep the region's form and look for the missing inline layer elsewhere.
* **A local class's inline member that contains a loop is not inlined by VC6** (it stays a call): put such views at file scope.
  Where a wrapper around an STL call fails, try the other level. A helper the client inlines whose own
  callees it calls: route the call through the helper. Levers can work only together: try pairs. A layer declared as a member in a widely
  included header can cost pairs in other files (fontmanager.h's cost 0x5CE830): a file-static inline helper gives the same codegen.
* **A top-level callee the client calls out of line is a source layer:** spenders cut the deepest
  expansions, never a top-level callee: write the helper the client had (a file-local inline `Clip_Text`;
  about 20 budget forms failed first). `clear()` is one inline layer over `erase(begin(), end())` (vector
  and list); `x.clear()` through the class's own inlined clear member is another.
* **Shared static helpers when a family inlines both less and more:** stop spending budget forms; the client's
  candidate set differs. Traces: distinct stack slots per copy, a `set::begin() const` copy called while
  `_Tree::begin()` inlines elsewhere. Inside an inlined helper a set-walking `for` leaves `_Inc` out of line;
  `it = begin(); while (it != end()) { ...; ++it; }` inlines it (also costs less budget than the `for` header):
  try the while form on every inlined helper loop first. In a non-inlined body it++ / ++it, iterator /
  const_iterator, += / append(ptr) and for / while give identical bytes: no lever there.
* **A non-tail nested multi-return expansion before a conditional call sends a Cast out of line:** the unit
  that pushes a find's `C *t = Cast(d); G_ASSERT(t);` out is a nested inline with several returns in non-tail
  position followed by a conditional call; the same body flat or `return Cast(d)` in tail position does
  nothing. Two layers (find + mark test inside a helper, the NameClass built in the inner one, the root copied
  to a local) or one inline call after the helper reproduce it. A `char *` root is read through a
  `char *const &` cast in the inner layer; a root read after the NameClass needs the helper to take it by
  reference. `?:` between two inline finds expands both branches. Where the rule did not decide it:
  `attempts.py list --blocker inline-budget` (ui_missn 0x5C4C90, lookup.cpp 0x4ACA90). An inline helper's nested `~RefCountPtr` stays out of line (O6, 2026-11-14). Wrapper layers alone (a template layer over a find, a static layer) do not move an inlined Cast out of line; the source size of the inlined test does (explicit `!=` compares). Explicit instantiation of an inline static member needs the class form `template class X<T>;` (the member form emits nothing) (2026-11-19).
* **A member test right after a store to that member folds away:** `Flag = true; Get_List();` drops the getter's other
  branch, so a shared getter can compile like the client's one-branch code at that site. And `inline` on a
  forward-defined helper inlines it where /Ob2 alone does not, but then emits no out-of-line copy unless one
  is called: it cannot reproduce a client that inlines a helper and still keeps its copy.
* **Assignment as a spender:** `T x; x = T(...);` through a user-written inline `operator=` spends budget where
  the matching constructor does not: placed after a site, it cuts that site's deepest nested inline (a
  DurationClass assigned after a two-layer find sent Cast out of line, ui_mfd 0x5BE120). A struct with only
  the compiler's bitwise operator= spends nothing. Try it before D130 dead spenders. A large struct copy
  inlines only through an explicit inline operator=; the implicit one is called out of line.
* **Repeated destructor sites of one local:** when the budget lets only some sites inline, ours sends the
  textually first site out first; a dead read after all the sites changes which one goes out, reads before
  or between them do nothing. A client that picks a block-exit site may have a scope closing before the
  returns (untried). With repeated `??_H` Matrix3D copies in some blocks only, the budget runs out partway:
  dead reads at the top move that point.
* **`#pragma inline_depth(0)` around a function** emits the compiler's ??_G / clear copies out of line,
  byte-exact, where the client calls them, and keeps an inlined member ctor out of line, and sends an implicit operator= out of line too (write the field copies, read the result back through a pointer: fontmanager 0x6D1010); inline_depth(1..3),
  auto_inline(off), an out-of-class or virtual dtor or a member operator delete do not make VC6 call ??_G.
  inline_depth around a function did not reproduce out-of-line Casts (dead finds did). An explicit template
  instantiation inside an auto_inline(off) region keeps that template out of line for some types only. inline_depth(1..3) compiles as the default and only 0 changes anything (it beats `__forceinline`); explicit specializations defined later in the TU are still inlined. The same pragma around a constructor that needs a `??_F` default-ctor closure (a deque member's) gives the closure that constructor's pragma state: `inline_depth(0)` on the existing blank lines around SoundManagerClass's ctor sent the deque ctor's `??_F` call out of line (0x75AB50 / 0x75B4B0).
* **Clearing forms inline differently:** `Set_Contents(NULL)` vs a `RefCountPtr<>()` temporary, and `clear()`
  vs `erase(begin, end)` (`??_G(0)` calls vs inlined destroy loops): try both. Top-level code empties a VC6
  vector with `clear()`; `vector::insert(end(), 1, x)` written out is inlined while push_back keeps the
  3-argument insert out of line (sclient 0x74CA90: `insert(end(), 1, record)` was the client's form, push_back reaches the
  fill-insert one layer deeper; B97, 2026-11-15). A hash_map node with an inline recursive dtor: `delete node` in both places.
* **Vector destructors inlined late in a function come out as `??_G(this, 0)` calls in the client** (SClient::Shutdown
  0x741BB0: the +0x133C element's destructor after the decal views' inlined ones): the inline budget is spent by then, so no
  destructor form changes it; the function stays NOT EXACT on it (B96, 2026-11-15: 0.32 -> 0.73 by the client's camera-callback
  removal and real member views).
* **`std::string` construction forms:** `name(p)` and `std::string name; name = p;` give different inline
  profiles; where the client stores the string's EH state before its inline assign, default-construct then
  assign. An inlined `std::string::find` needs `find(s, 0, strlen(s))` inside `while (>= 0)`.
* **A RefCountPtr retype flips operand order after a loop:** retyping a member to RefCountPtr can flip x87
  or `lea` operand order in a function that uses it only after its loop; the inline `operator->` is the
  cause and neither operand order nor dead reads fix it. A raw-pointer read of the member is the quick
  diagnostic. The ctor's EH states (one per member) show which members are RefCountPtrs: retype one at a
  time; a shared `RenderObjClass **slot` parameter forces every caller's member at once: verify the group. An inline layer changes a commutative `lea` operand order the same way: calling `SystemTime()` (SysTimeClass::operator()) in place of the TIMEGETTIME macro's `SystemTime.Get` gave the client's `[eax + ecx]` for `[ecx + eax]` (2026-12-13, FA5, CPUDetectClass::Init_Processor_Speed 0x9D49B0).
* **Inline copies come out in definition order:** VC6 emits pending inline copies in source definition
  order: define nested constructors before their root for the client's depth-first order. Of several
  inline copies of one function the last is the most inlined. A function emitted out of line from one
  class but inlined from another is two COMDATs in two objects: check which TU owns the client's copy.
* **Budget fingerprints:** `??_H` with the out-of-line Vector4 ctor 0x468E70, or a function the client inlines
  elsewhere, means a budget residue (int3 padding where helper copies would sit is no trace under the
  incremental link). A helper shared by two functions would not inline even with `__forceinline`
  (unexplained against the model). A dead `size()` in a function inlined elsewhere spends at every inlined
  copy; a set-never-read local bool spends only where it stands. The budget is not a plain source-order
  budget for string ops: one client function inlined later string ops and called earlier ones (0x5615C0).
* **A dead call in its own `if (0) { f(); }` raises the inline budget** with no code of its own (2026-11, soundlib 0x43D3E0, residue 73 -> 0): where the client inlines the earlier helpers and keeps the later out of line, it moves the split. Needs client bytes for the split; `budgetdev.py` has no kind for it yet (progress.md §4).
* **A function inlined into a not-exact neighbour:** a client function with no code callers whose bytes match
  part of a not-exact neighbour was inlined there: call it from the neighbour. An unreferenced .cpp member
  (`python tools/re/unref.py FILE`, D195) that VC6 auto-inlines is often the layer that leaves nested
  helpers (??_G, clear, erase) out of line; a member whose inline twin is "own begin / ++ called out of line"
  is such a .cpp function: define it out of line. Inside an auto-inlined member, a `delete` in a file-static
  inline helper gave the client's out-of-line ??_G / erase. Functions with no callers are still emitted.
* **Keeping a later-defined helper out of line, other ways:** an empty `for (int i = 0; i < 0; i++) {}` in the
  callee compiles to nothing and stops auto-inlining (less reliably than the pragma). A helper the client
  inlines at one site and calls at another: keep it out of line and repeat its body (or an inline twin) at
  the inlining site. For an out-of-line copy of an always-inlined template (Unknown_Find_Field) to compare,
  write a dummy caller with 40+ calls.
* **STL call forms move what goes out of line:** `push_back(x)` keeps `insert(P, n, x)` out of line,
  `insert(end(), 1, x)` inlines it; `std::swap(a,b)` stays a call where `a.swap(b)` inlines; `clear()` against
  `erase(begin, end)` decides whether a struct's implicit operator= goes out of line and changes inlining
  elsewhere in the function; a `static inline` wrapper around `vector::erase(begin, end)` or `list::clear()`
  puts exactly one more callee out of line; a `std::queue` member leaves two of push_back's three
  `_Construct` calls out of line; `resize(n)` whose temporary lives to the function's end is `T blank;
  v.resize(n, blank)`; a find taking its value by value is `std::find_if` with a one-field predicate struct.
* **String appends and set / sort forms:** `.assign(p)` against `= p` moves a budget limit by one call;
  `s += x` against `s.append(x)` decides whether a later `+=` inlines; a spend before a second append pushed
  the first append's `_Eos` out. A set's destructor has three forms in one function (~_Tree out of line;
  inlined with `erase` / `begin` out of line; fully inlined) chosen by spends elsewhere. An empty default ctor
  on std::sort's element struct switches `_Sort`'s form; a user copy ctor or operator= pushes `_Median` and
  the partition out of line. A sort helper differing only by registers: read both keys into int locals.
* **Codeless layers and dead calls inside a callee:** one codeless inline layer can fix two budgets at once (a
  nested callee inlined in one caller, a sibling keeping only std::copy out); a ctor's `_Buynode` out of line
  with `_Init` inlined came only through two layers at every site; one layer around a find plus many no-code
  finds gave "find out of line, Get_Value inline" (over D130: diagnostic). Dead no-code inline calls inside a
  callee tune its inlined copy in callers (7-9 kept a call out, 10 broke it). These match bytes; they are not
  evidence of the source.
* **Accessors as spends:** trivial inline accessors can move the budget more than dead `size()` reads (one
  function exact only with `Get_Filter()`, another 317 -> 109 rows with three getters), though they spent
  nothing in other lab cases: test per function and check every marker. An inline getter (`Get_Flag(bit)`) can
  push the client's other callees out of line; naming a member's intermediate results as locals spends budget
  where moving its definition later does not. Since the budget grows with the caller's own code, dead
  statements at a function's end let earlier sites inline; `clear()` vs `erase(begin, end)` can let an
  uncalled function at the auto-inline limit inline.

* **A dead read inside the callee sends the callee out of line** (ui_inv.cpp, UIInvClass::Unknown_5A0740's
  helper): the dead-read rule of §3.1.1 also acts inside the callee, not only after the call site.
* **A file-local `static` the client keeps as a function but every caller inlines is never emitted:** the object
  then lacks the function. Give it external linkage.
* **Inline inside inline:** one caller calls a function out of line where another inlines it when the first caller
  inlines an intermediate helper that holds the call (one inline level deeper, VC6 keeps it out of line): rebuild
  that intermediate as its own inline function. A wrapper the client inlines can be closed by rewriting it as a
  layer over its siblings; an out-of-line `map::find` inside an inlined `Find_Child` comes only from calling
  `Find_Child` itself; call the client's own helper functions (an rtti `Cast`) so nested calls stay out of line.
* **A destructor's inlined helper whose callees all go out of line:** write `Clear(); X.Invalidate(...)` (the inline
  after the call site spends the budget); an SGI `const_iterator` conversion the client calls out of line needs an
  inline layer, a file-static helper holding the find and its test. Landing a member body can make a same-file
  caller inline it: re-check the callers after the landing.
* **A store VC6 schedules after a later load / push** (sunk below the next call's argument setup) moves back with a file-static helper layer: try it before calling a residue order-only (ui_shipcust 0x624270).
* **Small edits swing a far region's inline budget:** read the regions of the diff, not the totals. A budget window can be narrower than one dead `Peek()`; an extra inline layer moves nested destructors where dead reads cannot; a real inline call after a site flips later sites' budget as a pair. Dead reads inside an inline helper move the state back without mass of their own and not monotonically: sweep their count.
* **Inline accessor or dead read in place of a plain member read:** `Get_View()->X` for a member read at one call site both spends the inline budget and changes register ties; try it before a D272 sweep. InterfaceClass's view read as `Get_View()` / `Get_Owner()->Get_View()` in place of `View` / `->View` (the bare member too) gives the client's ecx / edx colouring around argument pushes and fixed residues labelled register and inline-budget alike (ui_group 0x595530); with several read sites batch every subset: often only all sites together are exact, sometimes one site alone (ui_petition_entry 0x5D4890). Dead `Get_View()` reads at the top of a large function can change its shape rather than spend budget. An `(unsigned short)` cast on an `unsigned int` argument makes VC6 work in byte registers and schedule the computation earlier: pass it uncast where the client reads the dword. Dead reads of an inlined helper's own accessor (`Peek_Model`) cut that helper's nested destructors, other accessors' reads do not. A dead `RefCountPtr::Peek()` / `vector::begin()` read can raise the budget (pull a later call inline): prefer a container `size()` read. Dummy locals cost budget; an inline helper's parameters give VC6 no new allocation variables (copy-propagated); `inline_depth(1)` / `(2)` compile as the default depth. A member read in place of the inline accessor (`UnknownBC->Unknown34->` for `Get_Unknown34()`) spends no budget (ui_registration 0x5FBD30, 900 -> 691, frame 0x9B0 as the client's); its reverse holds too: an inlined same-file accessor spends budget where a member read spends none, and it is the client's form when the client reads through one (ui_ship_cust 0x61DF80 reads the metal through the inlined 0x61D230; ui_starbase 0x634140's file-static `Unknown_View_Layer` / `Unknown_Map_Manager` accessors). Test both per site. An accessor for the field's role (RenderObjGadgetClass::Peek_Font_Style, the pair of Set_Font_Style) read in both loop arms tipped the `this` / `button` esi / edi register tie and gave the client's schedule, residue 110 -> 0 (2026-12-13, FA6, AvatarDialogInterface::Activate 0x552980); a real accessor, no dead read.
* **One inlined call site per inline layer:** a helper holding both branches costs more budget than a one-site helper called twice; when a layer cuts a nested callee the client inlines, go flat (a diagnostic count of dead reads sizes what is still missing; D302: never landed).
* **Cuts are not monotonic in the count of reads at the end:** when the client keeps a later site and cuts earlier ones, one diagnostic read right after the earlier site shows the lever's size (D302: never landed); map the cuts per count with a call-target sequence (a script listing the call targets in order). When a function starts compiling the client's layout, its old dead reads stop helping: sweep again from zero.
* **An inline layer around a nested call the client keeps out of line:** when the client inlines a helper but calls its nested std call, add one inline layer around that call (an SGI `begin` / `find` written inline over a one-line `bucket_count()` layer: 0x63AAF0, 0x63D280). VC6 cuts the deepest nesting first.
* **Dead reads move the budget in discrete steps (a diagnostic; D302: never landed):** `size()`, `Get_View()`, `max_size()` and a `std::pair` temporary are one step; `value_comp` / `key_comp` / `get_allocator` / `begin` / `end` another. Map each site's call mix (map::insert, _Tree::insert, pair ctor, operator[] called or not) against the client before a sweep: a client state between two adjacent steps is unreachable by dead reads. Reads after the last inline site of a case act like reads at the end, and the cut depends on both their count and their distribution. 2026-11-27 (B26, B31, B34, FB24, FB25): dead `size()` / `Get_Game_ID()` reads compile like a dead NULL-root find (one step whatever the kind); a dead `max_size()` read on a std::string is a mid-size spender (between `size()` / `Peek()` and the cliff; sweep its count by 1: 0x64D770 exact at 2, 0x64C8D0 at 6, neighbours not). The budget is a per-function pool: dead reads spend it from the last call site backwards (put the read after the site to be called, before the site to be expanded), dead arithmetic statements (`(void)(count + k);`) grow it (four in 0x7B9DC0), and a dead read can do both (0x522860: swap reads for sums one for one, 56 -> 0 at 18). Any inline call after the last inline site strips that site's nested expansions; B31's pool acts on nested cuts only, not on top-level inlining. When two sites inline the same callee and ours picks the other, add or drop a codeless layer at one site with the count sweep; `inlineprof.py profile`'s call strings show each step where the residue does not. trybatch `--file-check`'s `-1/+1` for a dead-read-only form is a COMDAT helper coming or going, not a loss. The cliff can sit past ten: the exact plateau is 11-13 dead `Get_Avatar_ID()` reads, which put `Cast<DeltaTemplateClass<int> >` out of line (0x744560); sweep further before calling a plateau. A dead `*ptr` read or a dead register parameter is no device (0x733440, 0x84BE60).
* **A reduced count of an existing marked dead-read device can be the client's own form:** when a lower count of a function's dead reads gives code the client has (an inlined constructor that calls a callee, where the old count gave the out-of-line one), the count is not a new device: keep it and re-measure the neighbouring pairs it shares. Check the callee call in the client's bytes before accepting.
* **A budget lever found for one member layout can be an artefact of that layout:** after retyping a member, try the siblings' plain form first, before keeping a dead read or layer that fixed the old layout's residue.
* **Inline layers, accessors and locals that fixed register / order residue (2026-11-27):** (B23) an inline accessor on the other operand of `==` fixed a load order plain operand swaps did not, and a plain scalar local for a pushed member argument fixes register choices in that loop and later; (B32) an inline accessor's load can be scheduled ahead of other argument loads where a direct member read stays in source order (read the public member directly: 0x48CB40; B35's 0x76A7B0 was the same lever). (FB23) named locals in an inlined same-file callee decide the caller's registers but each can stop the callee expanding: move its call-heavy part into a file-static layer to buy room (0x7C2850). (B36) a plain one-line inline layer over a RefCountPtr factory (0x497300) can send the inlined ~RefCountPtr out of line by itself: try it with zero dead reads first (the two-read version cost three exact functions). (FB24) byte-identical duplicated tails (one register in every copy) mean one statement in the source; written per branch each copy takes another register and can move a prologue push.

* **Forms that fixed register / order residue, each in one function:** a find and its set-check as two helpers (`Unknown_Find_Set` then `Unknown_If_Set`) where the combined helper gave other registers; an argument mask built by a ternary inside one call (`f(a, c ? x : y)`) where the client pushes the constant through a register; for an x87 length sum (z, x, y) a named float local holding the sum, which parentheses and operand swaps did not give; ref_ptr.h's `NULL == ptr` overload under an if / else; a file-static one-line layer (`Half_Track_Length`) that moves a load the way an inline accessor does. Try them only when the residue shows the symptom.
* **Inlinee locals and slots (2026-11-27, FB21, B35):** an inlined value-returning function with nested ifs keeps its own slots; early returns inside it or a void helper filling a reference share them again; closed-scope locals after it join the last-created slot. Slot position is no evidence of declaration order: compare the partition of locals into slots from /FAs `_name$N = off` lines. A plain inline one level deeper is called out of line where `__forceinline` keeps it inline with identical code. A local the slot map shows sharing a later temporary's client slot was in a closed block (a `{ ... }` on existing lines keeps `__LINE__`; 0x4DC310). A hash_map iterator VC6 keeps in registers where the client keeps it in memory (the client re-tests the null `_M_cur` in the inlined `++`): try `iterator it = m.begin(); for (; ...)` first; `it = m.begin()` assigned lets VC6 split it into registers.
* **Zero register, flags and conditions (2026-11-27, FB22, B27, B28, B34):** `call; xor ebp, ebp; cmp eax, ebp` with ebp pushed in the prologue is a zero-initialised local declared between the call and its test; `if (x) {...} else { p = NULL; }` and `if (!x) { p = NULL; } else {...}` differ, and a second Vector3 declared then assigned packs onto an address-taken vector's slot and flips an inlined Normalize's x87 form. `fld A; fld B; fcompp` (not `fld A; fcomp B`) is always.h's MAX / MIN macro form, not a hand-written ternary; `cmp al, bl` on a bool call result is a bool flag assigned from the call (do/while flag loop); a zero register the client has and ours lacks, with a loop variable spilled: route every compare through one named int result declared at the top of the loop body. An `||` early-return test the client lays out inline (hidden block right after the tests, its own epilogue copy) comes from a bool local (VC6 moves an `||` test's block to the end). Two floats as one 8-byte local (Vector2 / float[2]) for a never-written slot (0x805420). A masked residue 0 that trybatch flags `BRANCH Nt` is not exact yet: compiler jump threading, fix by moving the compare inside the if block (find the jumps with explain.branch_shape; 0x522860's level compares inside their Has_Field blocks).
* **Loop order, include order and compares (2026-11-27, B29, B30, B25, B33):** a reverse cursor-bump order in a loop: a derived local (`int id = i + K;`) written first makes VC6 create that cursor first; write the expression at each use. When the client keeps separate profile-dtor tails only for its early returns, the other paths reach the final return by goto / fall-through. The call order of the two operands of `a() - b()` can follow the TU's header (include) order, not the expression: decide include-order forms through verify's compile path (trybatch's overlay compile breaks such ties differently; 0x6A1180, `padprobe.py`). A std::sort comparator's source form (else-if chain vs separate `if ... return`) gives the same comparator code but moves the STL instance's inline cut (0x6129C0); strcmp operand-load order tells `strcmp(a, b)` from StringClass `==` / `!=` (Compare loads the argument before m_Buffer). A whole-object copy (`Matrix3D m = f();`) passes floats through the FPU (`fld a; fld b`) where a const reference gives `mov`; the inline cut can depend on how a loop counter is declared (for-init with an increment clause).
* **When the client keeps a separate exit per block (2026-11-27, B38, B37):** and calls out of line a helper inlined elsewhere, look for a missing inline member layer around that block; a reference local to the member at the layer's top gives the client's early `lea` of its address (0x488500). An `inline` keyword on a later-defined member drops its out-of-line copy when the file has no other out-of-line caller (though the client keeps one). A masked residue of 0 with raw rows left can be a wrong member: a stack-offset row, after the pushes are subtracted, can point at another field of a local object (a packet's string at +0x14 instead of +0x24): read the raw rows before calling stack-slot rows layout noise.
* **Budget levers seen again (2026-11-27, B39, B40, B41, FB27):** when a caller's expansion of an inline callee is at its size limit, spend the budget inside a callee-of-the-callee the caller already calls out of line: an in-TU explicit specialization of a header template (starmap_pip.cpp's `Find_Set_Field` for `DeltaCompoundClass`, 0x7C2760; ui_petition_player_entry.cpp, 0x5D6EE0) adds that budget without touching the header (provisional: an ODR mismatch in name only); its window is one count wide (6 against 4 in the second file): sweep each count. Dead reads must sit after the site to be called out of line (before it they do nothing). Dead reads before a function's last return can move a nested `~vector` cut that reads at the site cannot; pair them with the site's branch tests written in the sibling branch's order (0x437C30, five `max_size()` reads). 0x6FF4B0: one statement of any kind after the assign gives the client's assign but sends the default arm's first `Find_Field` out whole; that first `Find_Field` is always cut before any type-1 `Cast` (inlineprof strings, client `NGFCA NGFC NGFCA NGFCA M X TTTPE`, ours `NGFCA NGFC NGFA NGFA X TTTP`). A one-step cliff between `Save` 0x484D00 and `Save_Chunks` 0x487B20: 4 or more dead sums make Save exact and Save_Chunks 115 residue, 3 or fewer the reverse. A function the client inlines and also keeps out of line uncalled had no `inline` keyword (the keyword drops the copy): look for a missing inline layer that brings it under the size limit.
* **Dead-read budget, counts and layers (seen again; a diagnostic to size the missing real form, D302: never landed):** dead member sums (`(void)(Member + k);`) and codeless accessor reads (`Is_Empty()`, `size()`, `max_size()`) spend or grow the budget with a sharp count cliff (10 right, 9 or 11 not): members act, a file static does nothing; mid-function reads spend, reads at the end grow it; count matters more than position. A dead read that is an out-of-line call adds call rows: use a codeless accessor. The client's own accessors (`Get_Game_ID`, `DeltaString::Get`) in place of member reads spend like dead reads and are client source: use them first, but in a function already near its budget measure per function: any `Get_Avatar_ID()` in sclient.cpp's Handle_Command 0x74ABC0 (48 rows) cost 26 rows. A file-static inline layer's own locals take the client's registers and operand order (Split_Four 0x6C2A10's `[esi + edx]`, Make_Proportional 0x6BC120's empty-cell test, Split_Text under `if (ch != 0)`), and a one-line layer over `size()` (Verb_Count 0x659BF0, Message_Count 0x84E260) makes the client's own out-of-line copy exact. Two nested cuts can trade (cutting one re-inlines another with the freed budget): sweep the counts together. Cuts go earliest site first: when the client keeps an earlier site and cuts a later one, put the later site behind a one-line file-static inline layer (read inlineprof's call strings).
* **Helpers VC6 will not inline, and forms that are levers only:** a helper whose body holds a destructor-bearing temporary (a RefCountPtr) is never inlined, even `__forceinline`; copy a WWINLINE helper as WWINLINE (a plain static inline copy changed a frame). Closed blocks do not make VC6 share one stack slot between two destructor-bearing locals. A variable live from entry that joins every exit forces the shrink-wrapped pushes to the entry; a single-return form that merges the client's separate exits is a register lever, not the source. A loop that clears an array can move a whole function's register allocation (the client unrolls it): keep it provisionally and mark it as a lever in attempts.csv and the report. A stashed 'exact but loses X' form from another model's matching can land cleanly: re-measure it with `trybatch --file-check` and a verify.
* **Float temporaries, clamps and x87 order (seen again):** float temporaries in unrelated frame slots, one per use, are by-value struct copies per expression (`Vector3(ref).X`); named locals get copy-propagated: `trybatch --slots` showing two client locals in one slot means call temporaries. A clamp `mov reg,A; cmp A,B; jl; mov reg,B` is if/else with A the default, not a ternary (it can flip inline decisions elsewhere); reversed operand loads in `x > y ? x : y` are always.h's max template; a `fimul` of an int after a float compare is the product written in each branch. x87 memory*memory loads first the operand defined later in the source: move the definitions, not the expression; VC6 canonicalises written-out sum orders. A member stored through a reference or `int *` local makes VC6 reread it at the next use and pins later loads below the store.
* **Loop forms on large loops:** `while (true)` and `for (;;)` compile differently (one head every `continue` reaches against a rotated copy); `for (; it.Current; it.Next())` when the client releases the body's RefCountPtr before `Next`; a `continue` in a branch whose release inlines when the other path's is out of line.
* **Near misses and operand forms (2026-11-27, B37, FB26, FB27):** measure near misses on trybatch's raw column, not only `res`: a stack-slot-only difference is source evidence the masking hides (`objdiff.py OBJ SYM ADDR` shows the raw rows). A value passed as `x` after an early `x++` where the client increments right before the push: write `x + 1` at the call and `x++` at the body's end (VC6 merges them into one `inc`; 0x64A9B0). A constructor `Vector3 v(c, c, c)` stores X, Y, Z; the client's Z, Y, X is a chained `v.X = v.Y = v.Z = c`. VC6 keeps `var & local` as written but `var & Field->Get_Mask()` puts the member read first: a client `mov eax, [var]; and eax, reg` means the mask was a local. The statement position of a second CSE'd member local decides which later copy gets `eax`: sweep it jointly with the declaration order (0x473780, 0x473BC0).
* **Inline accessors combine non-additively:** `Peek_Model` alone made a function worse and was decisive once `Peek_Render_Obj` was in. Re-run the diagnostic dead-read count after each accessor added (0x625A60; D302: never landed).
* **A hand-expanded macro** (no `do { } while(0)`) at one site can swing a far function's budget by over a thousand masked rows (LandClass::Render): test macro-site changes alone.


* **A callee the client inlines whole while ours keeps it out of line, because its own body has many calls:** VC6 inlines a non-inline same-file function by its *own* IL size, and a call-heavy body stays out of line. Move the call-heavy part into a file-static helper the callee calls: the callee shrinks under the limit, the helper's code lands where the client has it (TimedLogConnectionClass's constructor 0x824540: the file open as a static `Open_Log`). Try it on a parked inline-budget function where the client inlines a large same-file function and keeps an uncalled copy of it. Dead code in the callee cuts inline sites in its callers, dead reads in the caller add them (co.cpp, §3.9). A helper body added to a file whose function is near its budget spends it (a helper in cameraeffects.cpp pushed Unknown_34's `r7` / `r8` / `r15` out of line).
* **A same-file callee that is identical out of line with or without a named local can inline differently:** drop or add its named local (Nearest_Normal without its `dot`, Land_Normalize's `len2` written out, land.cpp 0x46F120) before concluding the budget is the cause.
* **A top-level call the client keeps out of line can be a whole same-file function inlined into ours:** when no layer or spender lever explains a call, compare the caller's rows with the callee's body: the client's 0x56C180 holds 0x56C6A0's body inline (142 -> 0).
* **`#pragma inline_depth(N)` at the file's end governs a template's nested calls:** a plain base class plus `#pragma inline_depth(2)` at the end gave the client's inlining for UnknownPowerParentClass / UnknownExperienceParentClass users. Under it, one extra file-local inline layer (a static `Unknown_Experience_Find`) sends the find out of line at one site only, as the client has it (ui_experience 0x58CB50).
* **An index local in the callee's body can replace an `auto_inline(off)` pair:** `int i = index;` keeps one caller's call out of line while another caller inlines it (0x61D230 called from 0x61D260 and inlined elsewhere).
* **A function whose early string constructions ignore every dead read is missing an inline layer:** a file-static wrapper over a `const char *` (`Unknown_Register_Key`, sclient 0x7436A0: 485 -> 209) rather than more spenders.
* **An earlier cut can be compensation for a missing accessor:** after a big lever lands (the file-static accessors of ui_starbase 0x634140), re-test the dead reads and sweeps that were cut before it.
* **A helper's body written in place when the client's inlined copy schedules differently:** a one-line same-file helper call spends a whole inline layer, and its body in the caller can free a deeper STL inline (AttribDirCollective's destructor 0x4DBFD0: Detach_Owned_Mods in place lets `clear()` inline `_M_delete_node` and emit ??_G 0x4DF850; a named local in Remove_Member fixes its register rotation), or match a client copy that differs from the standalone function (UITradeClass 0x650A40 against 0x653A80's body). Try the body in place before more dead reads. The reverse also holds: where dead reads get a nested call only within a row or two, a one-line file-static helper around that single statement moves the cut a whole layer (0x6CCE60: `Add_Dots(text)` around `text += "..."` sends += / Get_Length / Store_Length out of line); over an operator= it sends the operator= itself out, not its Store_Length (Change_Text 0x6CDBC0).
* **A store VC6 sinks below the next one, where the client keeps source order:** a volatile store at the site (`*(volatile int *)&Member = 0;`) pins it (sclient 0x744D80: every client copy keeps 12B0 before 12B4). Never on the member's declaration: that moves the constructor's EH-state store above it (0x7405E0 lost). Mark it provisional.
* **Change_Text 0x6CDBC0 (104 forms) fixed three effects; do not re-spend forms on them:** VC6 cuts the second of two inlinable sites before the first whatever argument each takes; dead reads before or between the sites have one fixed effect whatever their count; `#pragma optimize("a", off/on)` around one function is the base form.
* **Nested inline layers plus one dead read after the outer layer:** each layer alone cuts one call, so two invented layers (inv_render's file-static Unknown_Cannot_Use / Unknown_Refresh) and one D272 dead read after the outer one are tried together (0x68C6B0, 27 -> 8 masked).
* **One helper can need two source forms when its callers' inline patterns differ:** split at the callers (two helpers, one per pattern), not inside the helper. A header helper's body form, not only its layers, decides which nested callee a big caller cuts, because a callee costs its source size (auxdata.h's Unknown_Find_Set_Field as if / if / return, starmap_pip 0x7C30E0; file-static Delete_Labels / Delete_Label layers put ??_G and the erase at depth 3 for 0x7C2D00 / 0x7C2DF0).
* **Where a dead read sits decides which layer is cut:** reads inside the inlined callee, right after its nested site, move the cut up a layer; reads in the caller cut the deepest expansion (two dead reads in the inlined Get_Child moved chat_filter 0x4E2D60's cut up one layer).
* **Two identical `+=` / appends inline differently:** the client's second one sits one layer shallower (0x61E8E0: the append on the cost line, with three dead `Gadgets.size()` reads).
* **A deep dead read costs more budget than a shallow one** (ui_manu: five deep dead reads, within D272's six). Fewer rows than the client's means a missing statement, not budget.
* **`Find_Field` plus a hand-written set test is not `Unknown_Find_Set_Field`** (chatgadg 0x65E840 / 0x65E5E0 matched through the helper and a `Vector3` translation form).
* **A D272 dead read placed after a call can move into the call's argument as a comma expression (2026-11-26, ui_ship_cust 0x61BD80, 49 -> 41):** the position inside the statement is a budget step of its own: try it where a sweep of dead-read positions after the call leaves rows. Comma-joined dead reads spend only on the constructor side of the statement (ClientClass 0x726100).
* **A dead read's kind is a finer budget step than its count (2026-11-26, 0x600000 341 -> 302):** sweep the kind first (`begin()` on UnknownD8 against `size()`), then the count; dead reads on different vectors spend the same budget but map to different rows. `#pragma optimize("p")` (/Op) is ruled out for floats the client spills at assignment.
* **A dead string read inside an inline ctor or dtor raises that callee's own cost (2026-11-26, 0x7D4E30 exact):** the dtor is the lever to send it out of line: the dead `Query.size()` reads went into `~SubsRequestClass`. A `~vector` sent out of line the same way removed a zero-register cascade at ui_buff 0x561030 (sending site 2's).
* **The client's out-of-line `erase(begin, end)` / `insert(_Last, &x)` on a list member is `clear()` / `push_back()` inlined one level (2026-11-26, cordcon 0x84E260 270 -> 28):** a nested inline list `operator=` loses the Clear / getPointer: write the Incoming loop at the function's top level.

* **Dead reads against inner scopes, kinds and states:** reads placed before an inner scope's destructors keep a nested inline that the same reads at the function's end cut (ui_slot_scut 0x6309F0: three `Slots.size()` on the Save_Current line). A dead `max_size()` spends where `size()` / `c_str()` do not (five in `~SubsRequestClass`, 0x7DC0B0) and every one draws on one shared pool by total count, whichever vector or key it reads (0x500760: six dead `key.max_size()` cut 42 -> 23; a device only, not kept); one before an `= ""` clear flips the inlined `_Eos` store's address order (0x81AEB0). A count can act as a two-state switch (one sum gives one register state, two or more the base): the register state is tied to the inline cut, so compare per-region sums before calling a form worse (0x58DC20). Three dead `Sent.size()` after handlePacket's resend insert: the erase destroys through `??_G(0)` as the client does (0x851F66) and `xor ebp, ebp` leaves the prologue; the plateau is 3-6, the cliff 8. Re-sweep the reads after any structural change. A dead read that holds one site's nested expansion out of line can keep a later site's inline (0x73B150: 0-2 reads put case 22's copy `_Tidy` out of line but kept the range ctor 0x73F680 inline, 4-16 the reverse): fold the work into one larger real layer and check both sites with a call-sequence diff. Before calling a state 'the client's calls', compare each call region's rows, not the total (equal totals hid an insert ctor still out of line, 0x7A8B70); a dead-unit sweep is not monotonic and does not predict what real code reaches: six real toggles gave two codes only (the base and a one-unit state) while dead units went on to the client's calls at four.
* **An extra layer or local picks which nested expansion a dead read cuts:** a `Get_Size()` layer on the first count plus two dead `Children.size()` reads (RecordTableClass::Add 0x4A9C30); an added local moves a later STL inline cut, so balance it by statement count (plain `if (normals)` tests where the client has them, 0x47C6A0); an extra inlined lookup the client lacks eats a whole function's inline room (handlePacket: the fragment's message looked up only when new, 74 -> 17).
* **Where a non-inline member sits decides how its callers expand it:** one defined before its callers emits the vtable and compiles the inline virtual dtor first (callers then expand it in the "already compiled" form); one defined after its callers is never expanded in them: put it at the client's function position (SubsRequestClass(const std::string&) after 0x7DBDA0). A client getter nobody calls, defined later in the file, still inlines into earlier callers.
* **Named locals the client's frame and registers show:** a temporary sharing a slot with a later local is a named function-scope local (ui_buff 0x5615C0); a call the client makes before pushing the outer call's arguments gets its result bound to a reference local first (a bounding box as a const reference, textgadg 0x6AAD10); a `lea` reload of an address is a named local, not a temporary; `f(p->a, p->b)` with the pointer dying into eax is two locals read in push order (LoginTaskClass 0x7698E0: Minor before Major); a named temporary, then a named copy, then `copy.Get()` (0x4FE890); `||` through a bool local fixes block order; a result zeroed before a switch is init then `break`; the textually last return falls into the epilogue. Block-scoped no-dtor locals share slots only when every one of them is block-scoped (0x512400's four AuxDataName slots). An extra used reference local can flip another case's allocation, and an extra live pointer local diagnoses one more client live value; an `int[2]` local moving the frame (0x38 against 0x3C, 0x7B63C0) is a spill probe, not the form.
* **Float and flag forms:** a float copied through a named local is an `int mov` when its use is inlined and `fld` / `fstp` standalone. An inlined reciprocal under a member `fld` (the `st(1)` multiply) is a named local times an inline accessor's return, and neither half alone cuts it (0x50CCF0's copy in Render_Space_Mode, Render_Planet_Mode and Render_Gas_Giant_Mode: one fix cleared three functions). A volatile accessor (`Get_Flag`) blocks scheduling a flag test between `fmul` and `fstp`: a plain `Flags & 1` (0x792750).
* **Two adjacent file-static setter layers against one:** two layers fix an off-by-one rotation where one leaves order rows (camctrl_dock 0x792750's +0x14 / +0x18 stores; a budget device, provisional, listed by budgetdev.py); two rotating forms can cancel each other, so try each alone and together.
* **A top-level call the client makes out of line needs a one-line layer before dead reads act:** dead reads cut only nested expansions, so `clear()` (the layer over `erase(begin(), end())`) comes first, then six dead `size()` (0x819FB0). `__forceinline` on a file-static helper re-inlines a nested site the dead reads cannot reach.
* **The client's nested calls out of line below a one-line layer:** a file-static `Copy_Field` around `Copy_Member` pushes the expansion's calls one level deeper and out of line (KVTripleList copy ctor 0x4B8A20).
* **Dead reads after the function's final `return` cut a local string's destructor:** two dead `str.size()` there, plus an `Erase_Char` layer around the erase, give the client's destructor-free tail (Substitute_Symbols 0x4FD3B0).
* **`#pragma auto_inline(off)` at a callee every client caller calls out of line:** it brings the inlined copy to the client's calls where no dead read does (0x5A02E0: 0x5A0740 127 -> 37). Around a helper that an earlier same-file caller inlines it keeps that caller exact (0x7B75E0, the guard for 0x7B7040).
* **A static inline helper makes a Cast out of line at some sites only:** the helper (`Unknown_Damage_Pool`) calls the out-of-line Cast for Spot / Line and the decal test generator-first; the direct sites keep it inlined (0x709A40).
* **Dead spenders against dead growers form a grid, and the exact cell sits mid-plateau:** 104 dead `Notified.size()` reads with 31 dead `(void)(box->Self + k)` sums (0x44C900); one dead `(void)(count + 1)` after the accessor (0x596770). Sweep both axes with no cap (D272).

* **A call's result kept in a named `bool` raises the caller's inline budget (2026-12-03, F4; coordinator C59: real source, not a device):** the budget is count-based and saturates. 0x7A8B70 303 -> 39 with a named bool for Attach_To_System's result, the gate loop's item as a named local (the client's `lea` shows it) and a plain `if` around the insert, no dead code (the 7 dead sums it replaced had held the same budget). Try it on a function whose dead reads were removed.
* **A statement shape with no discarded expression is real source (2026-12-03, D1; C6):** a function-wide `!= NULL` on every pointer test, or a nested `if (p) { if (p->X()) ... }` instead of `&&`, spends budget where one `!= NULL` changes nothing: measure the whole set, not one site. Real accessors that held budget: `InterfaceClass::Get_Client()` (0x547FD0, ui_talkt 0x64C8D0's 6 max_size reads, ui_friends 0x591A30's `Get_Client()->Send_Packet`), `InterfaceClass::Is_Active()` (0x5C4C90; ui_group's assert is the evidence; Unknown431E30's ctor, client code at 0x431F61 / 0x432080), `gadget->Is_Held()` (0x624270, twin 0x54E3C0), `TutorialManagerClass::Get_Instance()` (ui_avatr 0x553AF0 11 -> 2 reads), `Set_Slider_Top(0)` (0x5EC270). An inlined real setter or layer the client has (Set_Window 0x565F60, 0x56BA40, 0x565C40) spends budget like a read: try the client's own functions around a device's statement. D5's 0x567760 lost 8 dead Peek by inlining the real 0x565C40.
* **Out-of-line finds at depth 3 (2026-12-03, D2, D13):** the client calls the first find out of line at depth 3 under `inline_depth(2)` (0x546710 / 0x5BF2B0, 0x54A640's two branches): auxdata.h's `Unknown_Find_Field_By_String`, `Unknown_Find_Set_Field_By_String`, `Unknown_Find_Changed_Field_By_String` / `_By_Name` are the client's out-of-line finds (C9, C33), and the file-local layers onto them are gone in ui_experience, ui_power, ui_attrb_skills, ui_ship_cust, ui_faction, ui_scan, ui_manu, ui_refinery, ui_groupopt, ui_cpit, ui_avatar_cust, co.cpp and sclient. A `const char *` overload of an auxdata find captured 18 literal sites (lost 10); ui_analyze keeps its layers (a copied-root header form would cost 0x546710 / 0x42A970, C34). A file-local layer swapped for another invented layer is no remedy (C42: ui_hdamg).
* **A release `FAIL_IF` / `G_ASSERT` does not parse its arguments, so it is not the dead reads' cause (2026-12-03, FM; C29):** our macros test once like the client's and EA's release macros drop their arguments; on 0x71B1F0 only a plain dead `size()` spends what the client spends (`sizeof`, `1||` spend nothing; `if (0)`, `0&&`, condition copies spend elsewhere); 1 of 115 marked devices is within 3 lines of a macro. 0x71B1F0's two missing expansions point to a real loop statement.
* **The count diagnostic: temporary dead statement reads, placed and counted, show how many statement-level inline units the client has after a site and where they sit; the real code is then looked for:** a function that is exact with N dead reads anywhere in a window needs N units there (one too few, one too many or reads before the site make it worse: 0x5E85F0 needs two after its `Names[Selection]` assign, one gives 46, before the site nothing). A dead `size()` / `begin()` / `Get_NLP()` read counts alike. The count sorts a device into one of three kinds, in this order: (1) units after a site, which real inline members fill: a void setter or a one-statement member (`Close()` = `Deactivate(); Closed = 1;` at 0x5E85F0; `Set_Request_Pending(true)` beside the client's `Is_Request_Pending()` at 0x5EA370; a static `Get_Instance()` for a global's copy at 0x5CF9B0 / 0x656FF0; an out-of-line `c_str()`, below); (2) a whole-function pool weighed by `size()`-like inlines only (a vector `size()` / `empty()` / `size() - 1` counts, simple accessors and compares count nothing: 0x672120); (3) a budget only dead non-constant expression statements grow (a sum, a compare, a product, `x = x + 0` count; constants, `(void)x`, bare reads, blocks, unused ints and re-stores do not; every live rewrite neutral: 0x7B9DC0): no live form exists to find, the device stays marked. `x = f()` is never a statement-level unit, a void setter call is: an assignment is not a way to fill a window (0x782200: `entry = Unknown_781B20()` leaves 8; the only exact form, an invented setter, loses 0x783B50 and has no client evidence). A count that shows no gap while the residue is large means placement, not count (0x73B150). When `Get_Client()` at a send fixes the inline choices but not the load order, the missing calls are elsewhere after the site (0x5EA370). Do not call an empty client member (0x567520, a lone `ret`) for its budget: it counts exactly like a dead read (D302). `Get_Instance()` is one generic unit and replaces one of three dead reads at 0x565390 only with two more reads (alone 8).
* **Where an inline accessor counts a unit when it stands for a dead read:** in an ARGUMENT position (the environment-map call's `SBaseView->Client`, a title's `Avatar` argument: `SBaseView->Get_Client()`, 0x61F250 101 -> 5) and in a TEST position (`if (Queue.Is_Active())`, 0x588A70) a real inline accessor counts one unit; on the right side of a plain assignment (`x = f()`) it counts nothing. `[Peek]` accessors (RefCountPtr `Peek()`, `Interface_Mesh()`, `Get_Selected`, `Get_NLP`, `Peek_Camera`, `Get_Avatar_ID`) compile the same as the plain read and count nothing (or move the frame): never stand for a dead read. A `[&]` accessor (`return(&Desc)`: `Get_Desc()`) counts about half a unit and counts BEFORE the site (0x55F140: two `Get_Desc()` reads before the list copy replaced one dead `size()` after it, either alone nothing; 0x54BD30, 0x553AF0, 0x63CA50). One dead `vector::size()` can weigh two dead `Get_View()` units. A container's own inline `Length()` at the loop tests that follow dead reads counts one unit each (CordCon 0x851AE0: any 3-subset of five receive-list loop tests compiled to one code, 1-2 left 19, all 5 gave 715; the choice among them is the source's, not the measurement's). A string argument read through `Peek_Buffer()` counts where the plain member or a `RefCountPtr<Font32Bit>&` local does not (0x6CDBC0). The cut can need several sites at once (0x5615C0), and a dead read standing in for a string `= ""` can need two real forms together: the accessor moves the budget, `assign("")` then fixes the order (0x63AC60). `accessorsites.py` ranks every site alike and misses accessors returning `&M` / `M.Peek()`: sites with no accessor read after the site cannot be cut this way. Never change an asserted expression to free budget: G_ASSERT / FAIL_IF texts are the client's (0x6DB380).
* **A member's `c_str()` written directly at a call's argument counts a unit at each site; hoisted into a local it counts none at its uses:** the client calls `c_str()` out of line at snprintf arguments, so `snprintf(buf, ..., Sender.c_str())` spends the budget where `const char *x = Sender.c_str();` does not (0x73B150 287 -> 158 with four sites direct; more sites were worse), and the count diagnostic can show no gap while the lever still cuts. Where every `c_str()` is already direct (0x5FBD30: 97 sites, 0x600000) hoisting any site is identical or worse; a `Get_Text()` local is an owned buffer, not a hoisted accessor.
* **A bitfield store written as the client's asserts name the field costs less budget than `Flags |= mask`:** where the asserts name a field (an `IsInt` flag), store the bitfield member; a helper that does `Flags |= 4` spends more. It is not a general lever: turning flags that no assert names into bitfields cut nothing, and one setter went back to `Flags |= 4` once the rest was exact (mfd Get_Value 0x5BD540, together with the code-less case position, Shape below).
* **An uncalled out-of-line neighbour is a helper the client inlines in your function:** call it by name instead of spelling its body (PlanetNode::Get_State calls the uncalled Get_Orbit_Center 0x7135F0, then the offset and tangent by fields: exact). The same for any small client function whose body you find written out by hand in a function held by a device: look it up (`client.py name`) and call it (Is_In_Space() 0x744B60 replaced a dead-read device in Process_AI and nine hand-spelled sites in sclient.cpp).
* **An inline-budget unit placed after the copy site counts for the caller's nested copies; before it, or one inline level deeper, it does not** (radar_data): place the spender by its position relative to the copy, not by file order.
* **Units after a constructor decide a later inline:** `ShaderClass::Reset` stays inline in `FontSys::Update_Text` with 5-6 units between the constructor and the call site and is called out of line with 7-9; an `int` array local shifts the count by one. Count the units between the two sites before choosing a spelling.
* **A callee's parameter count is part of its inline cost:** a level over a find with a third parameter, even a constant or a default, stops a small caller (`Get_Lock_States`) from inlining into its own caller (0x5806E0); `inline` on a picker level changes nothing. The level's parameter list is a lever to measure, not a given.
* **Explicit tests in an out-of-line callee are natural spelling, not a device:** `p != NULL` / `() != false` written in a callee keeps it out of line with no code change; it spends budget only inside an inlined callee (nothing at the caller's top level), and a caller-side `!= NULL` tips the caller's own budget. In a member auto-inlined in its own file it changes nothing (a `#pragma auto_inline` holder is not reached by this lever). Removing `static` keeps a pragma-wrapped file-local function out of line (not one already external). `OptionManagerClass::Get_Instance()` spends no budget, unlike a member accessor.
* **When a budget change can only flip two nested cuts in the wrong order,** no budget gives the client's state: every raise converges on one residue with the other cut flipped. Look for a source layer: a named callback local in a template body under one non-template inline layer (the client's `lea` of a callback after an out-of-line constructor call is a named object; a temporary passes the constructor's `eax`); the nested constructor / base constructor cut follows the non-template inline layers above the site, not template depth.
* **A smart-pointer member typed as a derived class grows the caller's budget:** `RefCountPtr<Derived>` adds a no-byte conversion at every `ptr->BaseMember()` call and a nested callee late in the function inlines (casts back to the base do not help); each brace pair dropped from a one-statement `if` removes about one budget unit, so which two go is a formatting choice. An `int` argument to `push_back(const unsigned &)` makes a temporary copy: the client passing the parameter's own address shows an `unsigned` parameter.
* **A dead read inside a `std::string` erase depends on the call's nesting; a D302 dead-store removal that costs residue:** try the same values as named locals that are read first (a read local is a statement shape, not a device; the send's `game_id`, `inventory` locals gave 0x59FE30 a lower residue). A template helper's out-of-line client copy can carry the bare helper name while budgetdev says 'no client address': `client.py name` on the late-template addresses first.
* **An inlined same-file helper written with one result variable set in every arm (the default included) and one `return` keeps its own code but changes its cost at the call site:** that moves which nested expansion the caller loses (0x70B450 via 0x70B3D0). A flag assigned in only some cases changes the helper's own code instead. It moves nothing for a helper that is one `if` / `return` (every form compiles alike at the call site): aim it at a switch or several returns separated by work.
* **A client function with no caller (`client.py callers` empty) is its neighbours' inline layer:** calling it from them keeps its own nested inlines out of line, as the client has them (0x63DFE0, 0x63E770 via 0x63D280; 0x6C38F0 via 0x6C5730).
* **Naming a call result in a local before its use (also where an argument is a call result) moves the inline decisions** (0x7AD090, 0x7A8B70) and VC6's x87 sum reassociation (0x79C970).
* **Nested inline cuts: at depth 2 they go latest-first, at depth 3 earliest-first** (0x468240).
* **Where one call site's inline depth must differ from its siblings', a different lookup spelling at that site does it; the fail block then lands after the test:** a bool flag set in the success arm and tested failure-first moves it back to jump-only (0x485440).
* **A late inline getter at the end of a `std::string`-returning function pushes an earlier `return("")`'s assign out of line** (0x5C0350).
* **Lab trap:** the lab's unchanged form `b` can differ from `base` (instruction counts); rank inline-budget functions' forms with trybatch, not the lab.
**Register-only, order-only** (two attempts, then the stop rule)

* **Scratch registers turned by one from some statement on:** a pointer load with its own register in the client (`mov eax,[this+N]; lea edx,[ret]; push edx; mov ecx,[eax]` where ours reuses ecx, or argument / return-slot registers swapped): a named local pointer, or the class's inline accessor, at the first differing statement.
* **The operand VC6 reads first decides its register:** cache it in a local declared first, or read it
  through an inline accessor (also a member pointer that becomes `this`; an entry pointer `entry = *it`
  before several `raw->Add` calls). `float t = a; t += b;` gives a load order `a + b` and `b + a` both miss.
  Dead definitions fix operand order too: lea order follows the first definition (`nbytes = ebytes = 0`).
  Which operand of a commutative add loads first can flip when an unrelated expression changes: re-check
  every compare after each edit; the x87 operand order of an inlined commutative product follows the operand's symbol kind (a
  named local against a temporary), not the source order; an AABox reference bound from an if / else (not a `?:`) loaded in the
  client's order.
* **Argument types and by-value structs:** `Add(..., char, char)` with `movsx` arguments takes `char`, not
  `bool`; a flag tested then flipped with `test ecx,ecx; sete` is an `int`. A client `sub esp, N; mov eax, esp`
  before a call is a struct passed by value (Vector3 / Vector2, a DurationClass with a user copy ctor), even
  where a separate-floats callee has equal bytes. A `Vector3` member copies register-wise, a `TPoint3D` as a
  structure. A by-value struct argument is copied from the caller's stack copy.
* **Zeros in registers:** with many integer zeros VC6 caches 0 in ebp / ebx; `money = MoneyClass()` gives
  `xor eax / xor ecx` and stops the caching; a float-typed struct where the client has one cuts the count.
  Floats initialised to 0 store an immediate 0, ints the zero register. A zero that seems cached in ebx
  through a loop may be a loop index from 0: look for `inc ebx` before chasing registers. `delete p;` without
  `if` keeps immediate 0 stores. VC6 propagates every local constant: a bool / int local never reproduces a
  `push ebx; mov ebx,1` before a jump table.
* **Branch-local loads and pushes:** an inline accessor (`Peek_Model(Button)`) reproduces a model loaded in
  each branch; an `if` / `else` on a bool moves pushes where `?:` does not; an else-if re-reading a member
  avoids a hoisted load where a bool local does not; a static const stops a member load hoisting above a
  branch. A reference local to an array element schedules member stores late: write `Channels[i].X`. One
  Vector3 local shared by several Set_* calls changes a later temporary's slot. The reverse also occurs: a
  loop whose client base pointer sits at a later member wants `UIMountPointStruct &p = Points[i];`.
* **More register levers:** a reference parameter copied into a plain local keeps ecx = `this` across a
  thiscall (`unsigned int key = id; Find(key)`); a call to a later-defined member inlined under /Ob2
  evaluates its arguments before the inlined test; buffer fills VC6 reorders go through inline pointer
  helpers (`Put_Long(p, v)`), and the order of two member stores can pick the slots behind them; a Vector3
  result passed member by member is `Vector3 c = f(); g(c.X, c.Y, c.Z);`.
* **Register side effects of spenders and accessors:** a D130 spender written
  `*(NameClass *)&param` takes the parameter's address and moves registers, `*(NameClass *)this` does not;
  an inline `operator->` on a member of a call result leaves a dead `add eax, off`: a block-local pointer
  (`SClient *client = ...; client->ChatPanel->f()`) removes it; a member copied to a local lets VC6 thread
  its tests; a pointer-keyed hash find that converts per find wants `unsigned int` keys.
* **A named local or pointer decides the register:** a 3-register rotation (eax / ecx / edx) goes away with a
  named local (`UIMFDClass *owner = Owner`) or an inline accessor around the read: sweep these first; a named
  local for one argument of a 3-argument cdecl call swaps eax / edx / ecx; which pointer is named decides the
  register (`HeightFieldClass *field = ...` decided the object's and `&pos`'s). A local declared in the
  branch that uses it, not at the top, changes allocation. Reading a member as `Get_View()->Get_X()` (through
  eax) or `View->X` (ecx) differs per function: try both.
* **An inline accessor decides a register:** `mov eax,[ecx+N]` against our `mov edx,[ecx+N]`, or swapped eax /
  edx around an interface member: try `Get_X() { return X; }`. A field read before an out-of-line or virtual
  call in the same expression is an inline getter (VC6 loads a plain field after the call); an accessor in an
  argument list is evaluated before the other arguments. A rotation that diverges after a store came from an
  inline setter (`opt->Set_Value(x)`, not `opt->Value = x`); one from the first instruction (`this` in ebp,
  not esi) went away with inline getters.
* **Reference locals:** `mov ebx,[this+N]` before a branch and `add ebx,0x50` later is `T &data = *ptr;`;
  `mov eax,[p]; add eax,0x2C` before an inlined std::string ctor is `RefCountPtr<T> &r = p->Member;` declared
  before the string; `add eax,N; mov edx,[eax+4]; mov eax,[eax]; push edx; push eax` is two floats read through
  a reference local (`const T &p = g->M; f(p.X, p.Y)`), not a struct. `add ecx,0x50` after the argument load
  with `xor ecx,ecx` on a null path is an inline member of the returned class calling the sub-object's method
  (`p->Get_Level(x)`; `p->base.F(x)` gives `lea ecx,[eax+0x50]`).
* **Loop and walk forms that set registers:** `while ((node = ...) != NULL)` where a `for` re-reading its head
  swapped registers; a cached end is `for (it = begin(), end = end(); it != end; ...)`; a `for (;;)` counter is
  rotated and peeled, `int i = 0; while (true) { ... i++; }` keeps i in memory with the increment after the
  locals' destructors; a pointer walk with `lea` after the empty test and `mov eax,ebx; add ebx,4` is
  `array[i++]->f()`; an iterator constructed in place (not assigned later) stays in memory; a find loop loading
  `end()` before `begin()` is `std::find(begin, end, x)` with the not-found return first.
* **Bools and ints that look like bytes:** `mov al, byte ptr [esp+N]` on a parameter, or a flag the client
  stores with `movzx`, is `bool` (an `int` changes the callers); `sete cl; mov [slot],cl; mov edx,[slot]; and
  edx,0xff` is a named bool local passed as an int; `mov [esp+x],bl; mov ecx,[esp+x]` is `bool good = ...`
  passed to two calls; `mov edi,eax` with no movzx before `and ecx,2; cmp cl,2` is an int return and local
  though Ghidra says byte; `bit8` returned as `bool` shows as `setne`. The mangled name fixes parameter types
  (`...IED`: pass int fields uncast; a `(char)` cast makes byte loads).
* **Unexpected stores and stack values:** a self-store of a parameter (`mov [esp+0x3c],ebx`) marks an inlined
  by-value callee: a sibling is called, not repeated; two floats set to (0, 0) out of order were a Vector2
  with an inline ctor; a scheduling difference on a constant can be a sub-object (`Vector2 Size(-1, -1)`);
  `memset(member, -1, sizeof)` against a fill loop changes a whole ctor's registers; a local set to NULL
  outside a loop whose address is taken (push_back) keeps the client's dead store and frees the argument slot
  for the loop counter.
* **Store order against source order:** VC6 hoists a member store / load above an earlier member store where
  the client keeps source order: put those members in a sub-object with an inline method (its own `this` stops
  the hoist; reorderings of the flat class do not); constant member stores that must land after the EH-state
  store, or a bitfield read-modify-write before the vptr stores, are a member struct with its own ctor. A
  `std::string` member in the init list puts the vtable store after `_Grow` (assign it in the body);
  `Value = f();` in the body stores before a member's call, an initialiser after it. A flag stored before an
  unrelated load needed `volatile`; `float d = f(); entry.Distance = d;` delays `fstp` past later pushes.
* **Operand and argument order:** an order-only swap can come from unrelated header text (one new member in a
  widely included header flipped a function; D18, D28): swap the compare's operands at the mismatch and test
  across header states with dummy declarations. `co == Object` vs `Object == co` decides the order
  (`std::find` with `operator==(T *)`). A byte-identical `?:` with swapped registers can be argument order
  (right to left): swap the ctor's parameters. `odd = false;` then passing `odd` differs from passing `false`.
  The high words' order in `add` / `adc` over values returned through hidden pointers comes from a member
  `operator+` (a free one schedules differently). A field copied through a named block local, or a node built
  as `DataNode<T*>(NULL)`, fixed store-order residues.
* **Shrink-wrapping (late callee-saved pushes):** VC6 pushes callee-saved registers late (after early returns;
  the late ones popped first) only when a single branch region after the split uses them; two sibling branches
  using them push everything at entry. Return-value merging, `if (x != NULL)` wrapping, else-if chains and
  up-front locals did not change it in the open cases (htmlview Draw_Item 0x7767A0, Value_To_String 0x84C470,
  Play_Audio 0x806BD0), against the table row "declare locals at first use": prove a lever on a test
  function first.
* **A member read loaded between a table load and its test:** needs a named local, or the register order differs.
* **VC6 canonicalises operand order, declaration order and names:** a variant that changes none of them gives a byte-identical object. Check that a variant changed the code before counting it as an attempt. objdiff's similarity has a ceiling from relocation and branch noise: count masked rows. 2026-11-27 (B24): it also canonicalises the term order of an inlined x87 sum of products: source term order never changes the bytes, so an 'order' residue there is not a term-order form (a one-line file-static inline accessor around the first test kept the client's re-test, 0x54F390). In a product it evaluates a `c - e` factor first and an `e - c` factor last whatever the source order (FB23).
* **An extra inline accessor temporary can flip a far inlined function's x87 order;** a reference local restores it. VC6 orders the spilled-local leaves of a byte sum by the preceding statements and the loop step order, not by declarations or term order, and hoists a constant into a callee-saved register by use count after tail duplication (probe batches and a grep for `xor ebx, ebx` find what tips a zero register).
* **Loop-init and index-derived pointers:** VC6 sets up index-derived per-loop pointers in reverse order of first use; take the other's address earlier (a reference at the loop top) to put one first. A near miss whose only residue is a swapped pointer-setup pair before a loop is this case.
* **Register rotation by a local:** reading a member's field into a local before a call rotates eax / ecx / edx; a `next` temporary at a loop end stops VC6 merging an identical advance elsewhere into it; in a switch VC6 assigns struct-copy sequences' registers in code order, so a duplicated tail copy changes the later cases' registers.
* **x87 operand order inside an inlined expansion** (`Rotate_Vector` rows) can follow the function's set of locals: adding or dropping a plain local flips it; declaration grouping, casts and scope moves do not. VC6 canonicalises a float dot product's term order: only parentheses change code. Redundant parentheses are load-bearing: a `(a + b)` that reads as noise fixes an x87 load order, so a cleanup that drops them loses the function; keep them.
* **A local can move a far branch's ending:** removing one can move a branch's shared ending in an unrelated case (compare the whole region list); adding one can un-spend a fragile budget. In a large function a correct local form can rotate the callee-saved registers across a whole loop: check its own regions (`trybatch.py regions ... --show K`), not just the total.
* **Off-by-one register rotation** (each temporary one step off the client's eax / ecx / edx) is one inline layer more or less at an earlier site: a file inline accessor, or the class's own (`Get_Info()` at 0x63CA50 / 0x642740, `Get_Unknown1138()` at a packet constructor), at the first differing site.
* **A function-wide ebx / edi / ebp rotation in a function with 64-bit pairs can hang on one named value live in the tail (2026-12-03, F8; cpacket 0x737960):** the client held a flag in a register before its `if` (`bool debug = sclient->DebugMode; if (debug) {` after the zero stores), and that one value flipped the whole callee-saved allocation to the client's (28 -> 0). Probe: one extra static store of a constant the function already holds, at several points between the last blend and the tail's end; the point where the allocation flips names the value. Then try the named-flag form on other register-only functions ending in a debug-flag block.
* **An index variable for `key - N`** used only as an array index is folded into a displacement; VC6 materialises it (`add reg,-N`) only when the value is used, and that one variable moves register choices in unrelated cases.
* **A large switch function scores per case:** a dead read or extra inline layer moves far-away sites, and the function-wide zero register flips with one site's inline state: compare region sums, not only the total. VC6 orders frame slots by first use, not declaration order.


* **Read a member id into a local before the packet that carries it:** the packet's constructor takes the local, and the member load moves where the client has it (0x738970 and its siblings: two exact, three cut).
* **A dword store through a pointer local is an alias barrier:** it stops a later member load being hoisted above it (ui_petition_entry 0x6366A0, 8 -> 4). A store through a reference or `operator[]` pins loads the same way (FontSys 0x6CA0C0's Info.Text appends: the client's order).
* **A long-lived local takes the function-wide zero's callee-saved register when an inlined callee goes out of line;** WWPROFILE's flag takes `bl`, so the zero goes to `esi` (FontSys 0x6D64C0: an ebx contest). An int-typed store of a position that gives 156 against 158 is a hack with no client evidence: not kept.
* **An index local in a font-text setter:** `int i = index;` gives the client's load order (ui_manu 0x5B5320 and its setters).

* **A `lea` operand order follows the set of locals in the caller:** sweep combinations of which locals exist, not statement order. A counter per loop is needed only while a written-out `operator=` stands in for the implicit one (see Field offset, layout).
* **A register held across the function (`edi` = `&member`)** comes from a pointer or reference local declared where the client first computes it (orbitalmanager 0x4F2CB0: the `Direction` reference).
* **A member read into a local after the call shifts `eax` / `ecx` / `edx` in the inlined copies** (sclient 0x749590 / 0x749A70).
* **Swapped `ecx` / `edx` can come from the previous statement** (0x6FF7A0, 0x466F60).
* **A bare index lands in the zero register** (ui_manu 0x5B2480 / 0x5B2BD0).
* **Compare a folded form against a kept one:** the client keeps a reference to the global where a plain read folds (Get_Font 0x76EB70: the length through a reference).
* **`string::_Eos` base / index order (`[eax+ecx]` against `[ecx+eax]`) is not behaviour** (ui_starbase 0x634140). It follows the register of the sum (`_N = _M + _Len`) the store reads, so fix the sum's register, not the store. The order is set by the flow before the site: flow the back end removes (an empty or one-pass `for` loop, a branch on a constant local, `?:` on an inlined constant) turns it, front-end-folded flow (`if (0)`, `do {} while (0)`, dead reads, inline layers) does not, and a `for` loop changes it where a `do` loop does not. A small exact file with both outcomes in the client is a rule probe (pkmdestroyitem's two constructors; `eos_scan.py OBJ --list`).
* **The count of definitions orders commutative x87 products:** VC6 orders the operands by how many definitions a variable has in the whole function, not by source text (0x454730 was exact with exactly four dead-initialised scalar locals; one to three and five to eight were not); unused uninitialised locals count nothing. Diagnostic: sweep k dead ints, then look for a form (D272) with the same effect. `float d2 = v.Length2();` after a call keeps the vector's components on the x87; a `const T &` bound to a call temporary packs like a named local. explain.py reports `fld st(0)` against `fld st(1)` as "literal": that is x87 operand order. The count is an index threshold over the inline-expansion symbols (the numbered symbols of inlined callees), not a plain tally of source definitions: a dummy-inline-symbols diagnostic reaches masked 0 but is no client helper (D272), so look for the form that moves the threshold. It also orders `pointer + index*scale` address adds (`[ptr+idx]` against `[idx+ptr]`: one function-level counter settled it), and a counter given a second `= 0` definition gives `[IV + ptr]`. In inlined template bodies the operand order is function-wide state set by unrelated code: map it by sweeping the budget (2026-11-26, 0x634140). After gauging the count with dead ints, swap them for live named scalars (0x542A10: four). The dead-int sweep is not monotonic (one count moved the order where its neighbours did not): try every count. In repeated inline expansions of a commutative add the order follows the number of live locals modulo 8. At an inlined store the `[ptr+idx]` / `[idx+ptr]` order follows the count of two-definition locals (a definition plus one reassignment: `{ int a = x + 1; a = a * 5 + k; if (a == N) return; }`) live ahead of the site, in the earlier case or at the function's top; branches, dead locals and CSE'd expansions count nothing, single-definition locals far less, and a dead-initialised local is not two-definition though a few switch the function's state. Calibrate with a dummy inline of such locals (repeated identical dummies are CSE'd: vary a constant), then look for that many real locals ahead of the site (0x6CA0C0: about 14 flip the second store site, 20 the second and third; 13-17 expansions gave the client's order, 18 and more reshaped the case, and regions already exact moved with any such count).
* **VC6 packs a by-value call temporary onto the Vector3 it is assigned to; a 24-byte local gets its own slot, a 12-byte local shares its first half:** the client's lone slot in a frame can be a 24-byte `AABoxClass` local of which only `Extent.X` is written, and a position set per arm (`pos.X`, `pos.Y` from members, or `pos = Get_Position()`) takes the call temporary's slot (0x6CA0C0's frame 0x2C -> 0x38). Worse: a whole `AABoxClass` copy, a `Vector3` extent, an `Extent` assignment, a whole `pos = member`, a ternary, an initialised `pos`.
* **Blend terms and a cached factor:** in a blend that caches a factor in a static, assigning the inverse factor first stops VC6 caching alpha in a register. VC6 fixes the evaluation order of OR'd blend terms whatever the source order; a pixel cast such as `(unsigned short)c` in one term moves it first.
* **An inlined same-file callee's spelling settles the caller's registers:** when only registers differ and the caller calls a same-file helper the client inlines, retry the helper's own spelling (`if` / `return` against a ternary or one `return`; a natural respelling of an inlined `Type_From_Name` made its caller exact) before any device in the caller. A helper layer can fix a cross-call cache and still move the inline budget.
* **Hoisting has a function-wide store-count limit:** VC6 stops hoisting loads above the `[ebp+N]` stores once the function's stores pass a limit counted over the whole function, not the block (Change_Text 0x6CDBC0). A form that adds stores in one place loses hoists elsewhere: count the stores of the client's listing against ours before trying more spellings. Only direct `this->member` stores count (many of them stop VC6 scheduling member loads and stores above earlier member stores); stores through another base do not.
* **A declaration removed from a shared header flips registers in other files:** removing a declaration changed another file's register assignment. After any header declaration removal verify every file that includes it, not the one you edited.
* **The /Ob2 budget can jump to far regions of a function, and VC6 threads a join block only for a pure test:** a small change in one region can move inlining far from it (compare every inlined site, not the nearest); a join block holding more than a pure test is not threaded.
* **Masked residue 0 can hide order (2026-11-26, 0x446000 masked 14 -> 0, 0x542A10):** swapped stack operands of a commutative `fmul`, slot-permuted stores and permuted sum terms all mask away. `explain.py` shows them; rank forms by the raw rows and read objdiff before calling a masked 0 done. A jump table is masked too: a masked-exact function can send cases to other bodies (trybatch's TABLES counts differing, `behaudit.py tables` naming each case); write the case bodies in the client's table order. A masked 0 with `BRANCH 1t` can be a real logic difference: the `3 * pi` clamp as `&& U50 < 0` left the value unclamped for U50 >= 0, the client's branch target is `(U50 < 0) ? -fabs : fabs` (0x710530, a behaviour fix); read the branch row before calling it layout.
* **VC6's order of commutative x87 operands and its reassociation of three-term sums follow the order of the defs in each block:** an extra def shifts it globally (several dead stores in the first block changed later blocks' sites). Masked residue sees neither operand order nor association: measure swaps and association separately (`cmp2.py --swaps`, `len2order.py`). Block-scoped scalar locals feeding a Set change "these keys" (and behaviour) where an in-place `h -= h` does not.
* **A `Matrix3D * Vector3` row sums its products in the order the vector was built:** `Vector3::Scale(1, 1.25, 1.25)` gave the client's `(M02Z + M01Y) + M00X`, `*=` per member did not; VC6 adds the first-defined component last, so a placeholder constructor value (`Vector3(0, c * range, s * range)`, the X set late) sets the row order (CameraController02Class 0x7987F0 / 0x7981B0). Rotation rows computed Z, Y, X, each summed from its Z term with no W add, are `Matrix3D(x, y, z, zero) * v` (zero a named `Vector3` with the constructor).
* **`operator[]` member stores, `Subtract` against `operator-` and pointer-out products move x87 terms (2026-12-13, FO1, 0x6F0D40 / 0x75FB00):** `operator[]` stores reorder the x87 terms of later inlined products; `Subtract` against `operator-` moves a tie; a pointer-out product pushes its address early, a by-value one late. 0x6F0D40's fcx_tv form (Transform_Vector, a named `float l` copy) cut raw 95 -> 4 with masked 4 unchanged.
* **VC6 picks a scratch register by the previous statements' last use:** read the previous statements' last uses before trying a rename (ClientClass constructor 0x726100).
* **A file-static inline `Unknown_Min` flips the x87 min / max spill:** reading `Unknown0B0` through it gave the client's (ShipPipClass::Unknown_84 0x80CA30).
* **The zero register is born from `mov [mem], 0` stores and competes for ebx (2026-11-26, 0x73B150):** sweep the placement of those stores with a state signature (which register holds the zero at each point), not by eye.
* **`v.push_back(s)` through the implicit `const char *` to string conversion re-loads the temporary with `lea`;** `push_back(std::string(s))` pushes the constructor's eax. The client's `insert(P, n, x)` is either `push_back` with `insert(P, X)` inlined and its offset dead, or a real `insert(end(), 1, x)` (the client's direct call to 0x47D930) (0x479D00, 0x671CB0).
* **A block-scoped `T *self = this;` read as `self->Member` inside a nested block flips `test` / `cmp` operand order** (the first two flag tests of 0x6AAD10); the same pointer local for an owner whose member struct the client folds is under Field offset.
* **A memory local the client rereads at a join (no known-zero threading), with same-use locals in another slot order, is a local whose address the client took:** an unreachable call taking `&x` / `x` by reference after the last return reproduces it for a pointer local that already points at another local (0x717430). For a plain float VC6 drops the dead address (0x710A20); `(void)&x` and the like are resolved away.
* **A slot reference `T *&slot = a[i]; slot = new T;` in an earlier loop flips a later inlined `_Eos` form** (0x574710); a `PositionalStateClass *const &` slot reference with a file-static `Negate_Float` layer made 0x7140E0 exact.
* **A value-returning one-line layer around a by-value argument puts the slot address before the load:** `Scan_Clock()` around the DurationClass argument puts the slot address before the `+0x10BC` load (0x60E6A0).
* **A specialisation binding an accessor's result to a `const T &` local** (`const __int64 &v = Accessor->Get();`) gives the client's registers where the generic template does not (0x8C0F90, as 0x4A7630); a `const Vector3 &a` plus a target local does the same for a sum (0x5BDC20).
* **An `int` local for a call's argument shifts the temp rotation:** `int id = ...; Find_Object(id)` (0x797770).
* **A block-scoped no-destructor local swaps a callee-saved pair:** the sort local declared in its block after the frame lookup (0x60D8D0).
* **A named local against a temporary changes a `lea` re-take; a `const T &` of a member struct is read via `add reg, off`:** both in one function (0x7C0440).
* **A chained constant assignment into an array keeps the constant in a callee-saved register:** `levels[3] = levels[2] = levels[1] = levels[0] = 1` (0x6FEAC0).
* **A struct pair whose first half the client copies out of line at the early sites:** the pair constructor from named halves, the first half re-assigned per site (`push_back(ColorizationRegionStruct(first, second))`: 0x8020B0, as avatar 0x780810).
* **An inlined constructor's parameter order moves its argument loads:** the NavLineClass ctor takes `sort` first (0x7B99C0).
* **A later function's register or reload order can rotate with an earlier function's parameter, local or branch counts in the same TU (a TU-level tie-break):** re-measure the base after a same-file landing (the cordcon ack loop's back-edge reload order, 0x851AE0). An edit whose object is byte-identical for its own file can still flip a neighbour's tie-break under verify: probe a form through `compile_and_match` or verify, not through the file's objdiff alone.
* **`std::string::npos` read from memory at inlined string calls:** the client loads it through a relocation; VC6 folds it to -1 only in string members first instantiated in the end-of-unit template pass (a caller that is a template or a class-template member). A plain class or function reads memory. Count the npos relocations in the verify object against the client's reads before a probe batch: equal counts mean the lever cannot apply.
* **Accessor and dead-read levers, what they reach:** a member read through an existing inline accessor in every branch spends the budget; an accessor cut can expose an order residue or register rotations that an older form or a control-flow form (early-return polarity) then removes. `tools/re/accessorsites.py --function / --blocker` finds the sites; it works on inline-budget residues, not register-only ones. One dead accessor read on the same line right after an inlined site reaches only a nested expansion the client calls out of line (explain.py shape "N calls in ours, N+1 in the client" finds the case), never a top-level inline or a layer's direct callee: wrap that callee in a second layer and put the reads after the inner call.
* **A register-only residue already at the inline budget** does not move with dead reads: compile one tail read first. Compare the call relocations in order with the client's call string to see which nested decision differs.
* **Helper size limit and `#pragma inline_depth`:** a helper that indexes an array of structs is never inlined, named members are; a lone nested call left out of line means the caller's budget ran out on its last nested expansion. `inline_depth` is read at the end of the file for template expansions (a push / restore around one plain function does apply to that function), and the file must tolerate the depth: ui_manu needs 6 or more, co.cpp loses 0x6FF330 at 5.

* **VC6 weighs register candidates before tail-merging (2026-12-03, F3):** writing out the duplicate arms the client shows merged changes the allocation: Cord_SHA 0x8B4A90 132 -> 7 (FIPS 180-1's four f ranges written out, the block count after the start values, `w` by pointer); FpTTClass::Unknown_08 0x449EA0 173 -> 78 (each AvoidState arm stores its own fields). A register swap can be a measured tie: drop one statement as a diagnostic to see which candidate is one reference short (0x552980's esi / edi swap: one `this` reference fewer gives residue 10 of 110; parked at 110, no source change).
* **Register-weight probe, then split the variable:** when callee-saved registers differ, store each suspect variable to an extern in turn (a live use the optimiser keeps) and see which one lacks the weight the client's frame gives it. A value defined on several paths gets its final value in its own variable (a found map held in its own variable: the co_data `Get` family; Trigger_Effect 0x6CD950; 0x621390), which re-ranks the callee-saved registers; a read through an inline accessor (`Get_Selected_Text()`'s own read, 0x57A060) gives weight where a local copy does not. A dead read gives no register weight (a release expansion with a dead read compiled identical): a probe needs a live use, and a removal probe cannot find a constant register the client has and we lack, only added uses show it. A function with no callers next to a not-exact one in address order is probably inlined there: calling it makes its out-parameter's local address-taken and changes x87 order and inline spending (0x61F250, 0x84BE60 unchanged by any dead read).
* **A bool local tested after a switch threads the flag:** `bool pulse` set in the arms and tested once after the join gives the client's layout, cross-jump and registers (RadarDataClass::Update_Color 0x7BB570); an early-exit `&&` test kept in a bool local leaves VC6 no zero register (0x7BCA70), but only inside the client's loop shape (`while (node)` with the advance copied at each exit): a bool local alone compiles like the inline test (13 parked functions swept: no cut). When a case's first copy takes the registers that follow the previous case's copy, the case has no code of its own after the copy: look for a flag tested after the switch. `bool found = Helper(..); if (found)` and `if (Helper(..))` compile differently when Helper is inlined. A found flag against testing the call itself is the same kind of lever (Get_State).
* **`const_iterator` in an inlined find / peek helper flips the inlined string's SIB order:** Peek_Font, Find and 0x6D1600 as `const_iterator` made FontManager Get_Style exact; a `const_iterator` over a D4 walk gave the client's 0x30 frame (0x641FA0). Try it per function: shared find helpers move the whole file's budget, and eleven other candidates gained nothing.
* **Whether a variable opens a new callee-saved register is a count:** each use counts 1, a use after an inline string op 2, each return 1. "One more saved register than the client" means too many source uses of that variable.
* **VC6 loads a byte only for a test-only byte reference:** a shared dword load before `test al` means the test read a register value. It forward-substitutes a single-use expression and folds copies globally, so naming a value earlier does not move its code.
* **Operand order in an inlined `Matrix3D * Vector3` and the `Length2` sums follows how the multiplied vector was defined** (struct copy against member-by-member copy); one change re-keys every sum in the function. For operand-order near misses compare the `fld` / `fmul` / `fadd` memory-operand stream: masked residue 0 can hide wrong sums (0x50F1B0).
* **A store through an inlined member's `this` stops VC6 sharing `this->A + this->B` across it,** even under /Oa. A float the client keeps in a struct temporary's slot (not a dead argument slot) is a field of a small struct local: set only the needed fields.
* **An FP store the client emits after the next statement's load:** hold the value in a local and store it after that statement. `int x = m; float f = (float)x;` gives the same int-slot copy as a dead-store int set inside a test.
* **Register-web levers (measured on parked register functions):** a dead parameter's home slot reused for a local removes a register-allocation web without web-splitting (0x68E360); `(int)(c ? f1 : f2)` with the cast outside drops a temporary slot (0x6D64C0); an extra loop-invariant web across an inner loop, or a reused dead parameter, can bump a constant out of `ebx` and promote a value into it; `Set()` temporary-symbol balancing and pre-initialised locals before an in-place `Rotate_Vector` cut 0x61BD80. Levers to try, not recipes: each cut some functions and none the others.
**Shape: returns, tails, loops, switches**

* **A flag `or` / `and` followed by `test` of the same register:** write a named `bool changed` set in a block (with an else) and tested after the join; VC6 keeps `test al,al` only when the `or` ends a block (co 0x6F4610).
* **Branch and loop spellings seen once:** `if (a || b) x.Set_Hidden(...)` against `if (a) {...} else if (b) {...}` (try both when the qualified setter's jumps differ); a `^` gives the client's `xor al` bool test; a bool local read by two conditions emits `sete` + `test`, not a re-test; a `DynamicVectorClass` delete loop is `while ((count = Count()) != 0)`.
* **Per-arm statements, their reverse and an inline layer decide a cross-jump:** VC6 merges identical arm endings itself, so a client that shows one merged tail can be per-arm source (per-arm hit tests, a per-arm `Set_Hidden`, each gave the merged tail), and a client that shows separate copies can need the reverse (one statement written once after the arms) or a one-line inline layer around the repeated statement to block the merge. Read the client's arms first, then try the three forms.
* **VC6 weighs statements before its late tail merge:** a statement repeated at the end of both branches, or shared by a `goto` (cases 2 / 3 sharing one call), is weighed as written before the tail is merged, so the repeated source form and the shared form can compile to the same bytes. When the client's bytes show a merged tail with a duplicated read, a repeated statement (or a shared label) in the source may be the only way to the budget; such a device has no bytes of its own: describe it above its function (D272, budget-devices).
* **Shape forms seen once:** a shared tail after a switch merges a case's ending: one `return` per case keeps them
  apart; two `return(call())` statements give the tail-merged form; return by value gives a dead store of 0; `break`
  against `if` can differ by one jump target, visible only in the bytes; a derived-to-base reference conversion is
  null-tested (`test` / `je`), so pass the form the client passes; a strip width written as a conditional
  expression in the call argument.
* **Bool returns:** `return x ? true : false;` drops the `xor eax,eax` before setne / sete and the `mov al,dl`
  (`!= 0`, `(bool)`, `!empty()` keep them); `return(x->Active ? false : true)` gives `mov al / test / sete`,
  `!x->Active` adds `xor eax, eax`. `p ? p->f() : false` inside an && loads the member pointer straight into
  ecx. A `sete` before a null test comes from a bool local (`bool fresh = !flag;`); a bool local for the
  return also matches; `if (result = f())` on a RefCountPtr goes through the pointer conversion, `!= NULL`
  computes `setne` early. A bool test of a member mask comes only as `if (x & y) return true; return false;` (`test` / `setne`; L1, 2026-11-14).
* **Exits and cross-jumps:** early returns after a big local object repeat its destructor chain; nested ifs
  give a single exit, and `if (cond) { ... } return(false);` shares the epilogue with a later
  `return(false)`. VC6 cross-jumps identical arm endings only when the shared tail is not tail-duplicated:
  one `return true` at the end, not one per branch (`ok = false` in each arm blocks it). In switch cases
  if / else + `break` versus `return` decides which copy of a shared tail survives; a shared `return(true)`
  reached by `break` keeps the constant live over the switch. A bool flag set in each branch then
  `if (flag)` reproduces block order and shared blocks. An early return kept in place beside an EH dtor
  comes from a value the next test rejects (`frames = 0` before `frames < 3`). A shared `Set_View` tail cross-jumps unless the argument loads after `this`; a `break` that sets a tested flag is jump-threaded (O6, 2026-11-14). Cross-jumping merges into the first `return(true)`'s home (a difference of the BRANCH flag only), and `/Gf` always cross-jumps identical `return("")` tails whatever the form: such a residue is not a source form (0x5C0350). A `break` out of a `while (true)` to a trailing `return` instead shifts the CFG block order, so the loop's failure exits jump to the `')'` return-0 tail rather than the allocation-check tail (2026-12-13, FA2, BoolParserClass::Parse_Param_List 0x49AE30).
* **Early returns move destructor sites and pushes:** an early return when not found, or the NULL return first
  in an if / else, reorders destructor sites and slots (a conditional expression instead of an if can too);
  a success test after the `if (x)` block, not inside it, gives the return-value EH flag; a slot that saves
  edi only in its range-test branch is `if (index == cur) A; else B; return(true);` (two early returns push
  edi on entry); an early `if (!robj) return false;` keeps a later struct's initialisation at function
  scope; a function the client never inlines stayed out of line written `if (!on) return;`, not with `&&`.
  A group creator matches as `if (name == "x") return Create_NEW((Base *)new X(l, r));` per branch.
* **Exit polarity decides nest or early return:** a function-wide register-only residue can be one early return whose cleanup copy cannot merge with the end chain: before any register work compare each exit's branch polarity and target with the client's (explain.py's `branches:` line, printed only when they differ; `client.py dis`). Work nested in the "present" test where ours returned early fixed one large function. An early return taken before any local exists has no cleanup copy, so nesting the body gives identical code: check the client's exit targets before a nesting batch. Residue 0 with trybatch BRANCH short against near `jcc`: the conditional exits target the function's last `return false`; write it after the if / else and drop the switch default.
* **A constant shared by two switch cases through a `goto` is loaded at the switch dispatch** and takes a register function-wide. A per-case `mov reg, 1` with `mov al, bl` at every exit means one `return true` at the end of the case with if / else arms (VC6 cross-jumps the copies itself).
* **VC6 drops a walk's entry guard** (`end != this`) when the pre-test is on the same variable: the client's second `cmp / je` means the pre-test reads the member expression and the loop restarts from the member.
* **VC6 places blocks by flow, not lexically:** a labelled block reached by gotos compiles the same wherever it is written; the code after a switch is emitted right after the last `break` reaching it in source order. Multi-block copies merge after layout only when their returns share one epilogue (about 20 return sites): with few returns each keeps an inline epilogue.
* **Calls per branch, not expressions:** the client's `cmp / jne / push A / jmp / push B` with one call is
  `if (x) f(A); else f(B);` (VC6 merges the calls); `?:` between arguments gives a cmov-like load, a bool
  expression gives `setl`. Per-case calls the client tail-merges are separate calls per case; two
  `Change_Text` calls in an if / else are not a ternary; a statement repeated at the end of both branches is
  tail-merged with its constant in a register. Ghidra shows cross-jumped calls as one call through a
  variable: write two calls.
  `?:` over two by-value (struct-returning) calls is the same: the client has if / else, one call in each arm
  (acticon 0x6762B0, 2026-11-16, BS1); a `?:` around a packet constructor's call argument loads before the push,
  so write if / else with two calls (QD).
* **A getter that is an earlier getter inlined plus a NULL test (2026-11-16, QA, personality_manager):** a
  client getter that loads a member through another getter and tests the result for NULL is the earlier getter
  inlined inside the new one, not a second member read; write the call, then the test.
* **A sum of two calls plus a constant has one canonical VC6 order (2026-11-16, QB, packet sizes):** the
  client's split form is separate statements, `size = f(); size += g(); size += 4;`; a one-expression sum gives
  another order and registers.
* **Loop forms VC6 rewrites:** `while` / `for(;;)` with the test at the top rotates and peels the first call
  (`strtok_r`); `do { tok = ...; } while (tok);` keeps one call site; an unrotated loop is `bool more` +
  `while (more)` + break, or `while` on the other condition plus if-break. A one-trip loop whose body has an
  index ternary is removed: write if / else. A search loop stays top-tested only as `while (true) { if (end)
  return NULL; if (hit) return &x[i]; i++; }`. A loop-invariant float test before the first pass means
  `while`, not `do-while`. A loop bound computed once wants a local; `for (id = 1; id < 5; id++)` with
  `[id - 1]` and `for (i = 0; ...)` with `[i + 1]` differ.
* **Loop offsets and fills:** write a loop's start offsets as `i * step + k` in the body, not a running
  `at += step`, for the client's induction setup after the count test. `&a[n++]` vs `&a[n]; n++;` change
  registers and induction pointers. A small constant-fill or zero loop is unrolled with its value in a
  register, interleaved with neighbours; written-out stores keep them together and use another register;
  a separate `for (i < 4)` zero loop gives its own zero register next to a shared one. An inline `memset`
  computes `lea edi` after `mov ecx` / `xor eax`; `lea edi` first is a byte (element) loop that VC6 turns into
  the same `rep stos`.
* **Strength-reduced inner loops follow declaration order:** VC6 folds `src` into `dst + (src - dst)` when the inner loop reads through pointer locals; int offsets computed inside the inner loop from the whole 2D expression give two stepped pointers and move row / bound variables into registers, and the offsets' declaration order sets the inc order. An `imul`'s operand order in a strength-reduced initial value and the spilled bounds' store order follow declaration order (later-declared first); a loop's `[index + pointer]` operand order follows a count of inline expansions, per block.
* **Switches:** case bodies are laid out in source order: write the cases in the order the jump table's
  targets (the table is numbered by case value, not by source order: sort its targets by address for the source order), or the EH state numbers the cases set, show (a switch's EH order beats its layout order); where
  reordering gives identical bytes VC6 normalised it: the residue is elsewhere. A one-case switch on 1..3
  is `lea eax,[x-1]; sub eax,0`; a `sub eax,0 / dec eax` chain with a shared tail is a `switch`; cases 1 and
  5 sharing one `return` give `dec / sub 4`. `default: G_ASSERT(false); case 0:` reproduces EH states. Paired
  keys each as their own case (no `key ==` test). A case with its own copy of the tail and one that breaks
  to the code after gives a cross-jump into that tail. An if chain may be a switch in the client.
* **Value threading, redundant tests:** a redundant NULL re-test comes from `if (a && b) {...} else if (a)
  {...}`; a top-level `if (!a) return;` then `else if (a)` folds away. `time >= Time` with the operands
  swapped keeps VC6 from deriving a range fact for the else branch's loop test. `int result = wcscoll(...);
  if (result < 0) break;` gives `cmp eax,ebx`. A backward step through a local (`prev = index - 1; index =
  prev < 0 ? 8 : prev`) gives test / jge.
* **Inline predicates and helpers lay out blocks:** an inline predicate (`Is_Pressed(g)` returning
  `a == g || b == g`) puts each if's true block right after its test; written out, the true blocks go to the
  function's end. `a == this || b == this` lays the else branch first, `a == this ? true : b == this` gives
  the other order; `b ? x : -1` emits the x branch first, `(b == NULL) ? -1 : x` the reverse; a chain of
  `G1 == x || G2 == x` tests with the else blocks first is an inline bool helper. A `goto` label's placement
  decides which sibling-branch statements merge.
* **Whole calls in both arms:** VC6 hoists common code out of if / else arms and merges tails. A client
  `push A; jmp; push B; common pushes; call` is an if / else with the whole call in both arms, as is a `fld
  Frame` before the branch with `push ecx; fstp [esp]` before a `cmp`; a ternary argument `f(c ? a : b, 1)`
  puts the result in a saved register instead; a shared float local gives yet another form. A `push ebx` of a
  parameter just compared with a constant has the call after the if / else (repeating it in the arms, or an
  early return, folds the constant). Two Get_String calls in an if / else tail-merge at the call.
* **Separate exits:** an early `return(true)` at each branch's end keeps per-branch tails VC6 would merge;
  `if (!x) return(true);` per test gives separate je exits; a local pointer copy stops tail-merging identical
  `*out = 0; return;` arms; an early return on a RefCountPtr temporary matched as `if (a == NULL || a->Get()
  == NULL) return(true);`. A shared `sub esp; asserts; jmp` exit where the client repeats epilogues was the EH
  frame of an inlined vector insert, not the return statements.
* **Which arm comes first:** Ghidra's `if (x == 0)` can invert the source's arms (`if (Split) {loop} else
  {single}` went 0.40 -> exact); the client puts the non-null case first wherever it tests `x == NULL`; assert
  lines running backwards against execution are each the else of its if (`if (x) {...} else { G_ASSERT(x);
  }`); a `||` condition whose then-block returns is sunk to the function's end unless an inline bool helper
  wraps it; .rdata literals descend in order of first use, so the highest address gives a switch's first
  source arm; a loop run in one branch only can look like a shared tail: check where that branch returns.
* **Switch cases that share a return:** case labels sharing one `return` compile to a range check (test / jle
  / cmp 2 / jg); the client's dec / je chain needs one `return(true)` per case. Reading the jump table's targets
  against code addresses made 33 cases exact in one step.

* **A three-case switch the client reaches through a jump table needs a `case 0`** (sbase_info.cpp's room
  loader); `Is_Int` / `Is_Float` / `Is_String` tests (item_info.cpp's field types) are an if-chain, not a switch.
* **A shared `return true` exit** (the client's single `mov al,1` the early returns reach): write the early
  returns as the literal `true` and use a result variable from the transfer's first return on
  (UIInvClass::Unknown_5A0740, 0.68 to 0.74; a register-only residue remains). Its placement is the lever.
* **A `virtual bool` override with no `return` at all:** is error C4716; a missing return on one path only is
  warning C4715 and eax keeps what it had (the client's form). `return ++global` is mov / inc / mov / ret; `if (p)
  f(p, 0); else f(NULL, 0);` keeps the client's branch; a `jle` loop is `i <= N`.
* **Twin loops and merged tails:** twin loops reuse one count variable, and a counter the client spills after the
  loop wants the count kept in a second variable; per-branch locals (own buffer each) stop cross-jumping; a separate
  `result < 0` per sort branch gives the merged tails.
* **VC6's tail merge of identical switch-case suffixes** is done on the generated code: source-level rewrites (`operator[]`, split assignments, labels) do not stop it, and changing the order of stores inside a case can swap the frame slots of locals used elsewhere (0x463F00 Get_Downhill). Identical case bodies written apart decide which case the merged tail follows: separate `case 0:` and `case 5:` bodies each ending in `break;` and `case 1:` ending in `return;` merged case 0 into case 5 right after the dispatch and put case 1 after the exit (2026-12-13, FA3, MainViewClass::On_View_Mode_Changed 0x514010; the twin pattern of BridgeInterface::Play_Animation 0x53CD60).
* **Loop rotation:** VC6 rotates `for (x; ; y)` whose first statement breaks (the head is copied to the bottom); `for (x; true; y)`, or a `while` with a nested block, keeps it top-tested; `do {} while (true)` does not.
* **An artificial `end()` local blocks loop-invariant code motion (2026-12-13, FA2, AttributeInfo::Notify 0x4D71D0):** the client hoists both zero stores of `AttribModValuesStruct()` out of the loop (0x4D72DA); ours kept them in while `Updates.end()` sat in a local (pre-SGI-3.0 `end()` locals block LICM). Removing the local: masked residue 4 -> 0, raw 15 -> 11.
* **Per-case tails and merged cases:** identical `sound; return` tails taken by alternate cases are one tail per case in the source (VC6 merges them; a `break` to one shared tail costs registers). A jump-table entry pointing inside another case's code plus jmps into it is duplicated tails in the source, merged by VC6; a `goto` to a shared label gives a different layout. A separate `if` instead of `else if` keeps a block apart rather than jumping into a shared tail.
* **Branch-sense and return-site forms:** `x == "US" ? 0xC : 0xD` (constants differing by 1) compiles branch-free (setne / add): `test / jne / push / jmp` in the client is an if / else with two calls. A trailing `else { dead store; }` after an else-if chain can flip VC6's branch sense at the chain end (jne-fallthrough to je + jmp) and move the block layout. One `goto` return site instead of many `return(false)` avoids each expanding its own destructor.
* **One `done: return(true);` site with gotos** gives the client's cross-jumps into a shared tail (0x749ED0).


* **VC6 places a jump-target block after its last jumper, wherever its label sits in the source, and identical `mov` / `jmp` blocks merge into the last copy:** read the conditional-jump targets for shared labels before moving code (pdaint 0x693E70: one play label in case 1 with gotos from cases 2 and 3 / 8).
* **VC6 merges identical release tails only when the copies use the same register:** a local that gives every copy the same register merges them (avatar_pip 0x7E3A20's `robj` local).
* **Case labels in another order give identical code:** the switch's bytes follow the jump table, not the label order in the source (ui_registration 0x5FBD30).

* **A row loop that starts from a pre-loop row copy makes VC6 fold src into `[src - dst + dst]`:** assigning src at the row's end keeps it stepped as the client has it (env_map 0x760770, 106 -> 75 masked).
* **A return from the function's own `if` instead of an `else` pushes `ebp` in the prologue** (sclient 0x749A70 / 0x749ED0).
* **`return F(...)` against `result = F(...); return result`** differ (steering Evade 0x447690 is exact with the second form).
* **An `||` return cross-jumps the FAIL_IF tails:** route the test through an inline helper (ui_manu 0x5B2480).
* **An index loop that takes `&a[i]` into a pointer** (optdlg 0x846FC0 / 0x846CD0: the client reloads `Choices`; `&controls[index]` matched).
* **EH state numbers give the case order** (0x63DFE0: case 3 before 4, states at 0x63E129 / 0x63E178; 0x56B700's constructor form).
* **An extra release in an inlined copy is a `RefCountPtr::operator=`** (the camctrl_land seeds).
* **A call-count difference can be a merged call site, not a missing call** (camctrl_takeoff 0x796440: 16 against 17).
* **A branch flag at residue 0 can be VC6 merging identical return blocks:** the client keeps two tails where ours has one (or the reverse); list the aligned jumps that differ before blaming the logic.
* **`if (0) { case N: }` is a `goto` into case N (2026-11-26, 0x73B150):** a jump into a case from outside the switch; anchor trybatch variants on blank-line runs when moving it.
* **A `je` into another case's `mov reg,const; jmp` block is a redundant own assignment in the jumping arm:** VC6 merges the arm's own identical assignment into that block, so write the assignment in the arm and let it merge.
* **Which of two locals gets the register follows the count of live assignments:** sharing one `result = true` between cases (a `goto`, a label, a fall-through) loses the register the client's separate assignments give; write one assignment per case.
* **`c ? A : B` lays A's arm out first:** a `je` to the negation with the other arm falling through means the condition is written the other way round: read which arm falls through before choosing the test's sense.
* **A same-.cpp member out of line in the client and called only by earlier functions is inlined into the later ones:** a reference local taken from it explains member re-reads after calls (the client re-reads `[esi+8]` where a cached local would not): write the local as the helper's reference and let the re-reads show.
* **A goto from a switch default into an if's else places the shared block after (2026-11-26, emote_data 0x7E6860 exact):** a constant that fails the test (the default case's `t = 2.0f`) lets VC6 jump to the shared stop block. VC6 also folds a nested test of the same expression in its own then-arm (0x542A10).
* **Test the expression and `break`, then read it:** testing `node->Next()` and breaking first, then reading it, gives the client's register: the loop pointer wins ebx over the constant 1 (0x4A17B0, 0x7EC7C0).
* **A list head read into its own local before the loop** gives the client's walk (0x42FAC0).
* **Returns inside an inlined file-static helper keep their own return blocks:** `return 1.0f;` is no longer cross-jumped when the distance returns live in the helper (0x7B75E0).
* **One shared `return(true)` after an if-chain changes a leaf's register, and `if (!x) return` fixes a threaded early-return `BRANCH`:** state locals at the two leaf calls, one shared return, `if (!object) return(true)` (0x734130); `if (!lego) return` with four dead allocator `max_size()` (0x732880).
* **A down-counted loop where the client decrements the bound:** `for (rows--; rows > 0; rows--)` (0x671CB0). `setge al` with no `xor` is `if (...) return true; return false;` (0x52F010).
* **`!bool(a && b)` negates a chain as a separate `operator==` does;** `!(bool)(...)` flipped other functions (0x708CF0; the aux headers carry the return form for 0xB01A40).
* **A ternary argument against the client's `push K; je; push a; jmp; push b`:** the client wrote an if / else of two identical calls (exact 0x561B40, 0x5E2F70); a `?:` of the argument gives the other shape.
* **Return forms:** the client keeping a value in eax to `ret` means the function returns it (`retfind.py` over a list finds the cases). A copy-first return with dead reads after each return site is a 2-D sweep (count at each site), the sites separate. `p = A; if (!p) p = f();` that costs a callee-saved register is a ternary or an if / else. `G_ASSERT(p);` as its own statement before `p ? a : b` puts the arm after the function's end. VC6 places a goto label's block after the last goto reaching it. Jump threading of a repeated test (the client keeps a test whose value VC6 knows on one edge) has no form that removes it.
* **A client assert block reached by a `je` after a loop's back edge is the else arm of `if (f()) { body } else { G_ASSERT(false); }`:** VC6 lays out the then-arm first, so the success arm comes first and the assert block follows the loop (0x7EDCB0: the test as `Get_String(...) != 0`). The assert's `__LINE__` is the client's pushed line: hold it by shortening the file's own blank padding when no other `__LINE__` user sits below.
* **A cross-jump residue whose duplicated bodies differ only in address operand order:** the client writes an `operator+=(char)` store as `[edx+esi]` at one site, `[ecx+esi]` at the next and `[eax+esi]` at the third, where ours writes `[esi+edx]`; the one-byte operand-order difference stops the client's cross-jump at the first differing instruction, and ours merges further (a `continue` after the site 35). Char locals at case or loop scope, 5-120 unused locals, a dead `Get_Buffer` earlier, a pointer per site and `continue` / else-if per site did not flip the order (0x6CA0C0, 13 rows). It is not the count lever.
* **A one-statement join after an if / else chain is copied by VC6 into each leaf:** write one store per arm, after the leaves' own code, when the client has the store in every leaf (ui_mfd Update_Line 0x5BCE50); the same lever is open on 0x850C70 and 0x59FE30.
* **Assign on every path instead of a `goto`:** a sound-call if / else with the gauge mode set on every path replaced a `goto` and cut Unknown68DC20Class::Update_Render 0x68E360 from 15 to 2 rows.
* **A `case` with no code of its own takes its place from the client's jump table:** the note above (case labels in another order give identical code) holds for labels with code; the code-less labels' position (a code-less case, such as an empty inlined setter call, moves nested inline cuts by where it stands in the switch; a label with no call also changes the jump table), with the bitfield stores as the asserts name them, took Get_Value 0x5BD540 from 36 to 2.
* **VC6's block order is canonical:** source arrangements of a one-tail switch (gotos, case order, the tail inside the switch) compile to one code, and a join block always follows all its predecessors. Cross-jumping runs before scheduling and merges only a block ending in `jmp L` into the block that falls into L: two jumpers to one label are not merged with each other, and nothing merges across a conditional jump. A `ret`-terminated block not entered by fallthrough is moved up behind the first unconditional `jmp` to it.
* **An `||` test with an assignment moves the early-return block to the end:** `it == end() || (p = (*it).second) == NULL` puts the early return last; a ternary pointer keeps it in place (ui_starbase 0x63DFE0).
* **A level returning through `?:` brings back the unthreaded null merge** (`xor eax,eax; test eax,eax`) where the client threads the null result into the caller's test: write the level as an `if` / `return` body.
* **VC6 puts a goto-shared block after the last goto:** a client block placed inline after the first test with a later test jumping back is two returns tail-merged, not a `goto`.
* **A `goto`-first `Append` separates the inliner's lexical order from the CFG block layout (2026-12-13, FA3, TimeStringFormatClass::Add_Unit 0x4FEDB0):** `if (Result.length() == 0) goto first; Result += ", "; Result += text; return; first: Result = text;` puts the two appends before the assign in lexical order (so the assign, `append(ptr, n)` and `append(str, 0, npos)` go out of line as in the client) while the conditional jump is inverted to `jne` and the assign block comes first in the layout. Exact, zero devices.
* **An EH function whose failures cross-jump: nest the child visits so the failures share one exit;** a register load CSE'd into the next statement marks a test whose failure arm is jump-only (Visit_Binary).
* **In VC6's three-way return-tail merge, flipping `if (valid) {B} else if (c) {A}` to `if (!valid) { if (c) {A} } else if (...) {B}` with plain returns reverses the tails' prepend order** (0x749ED0).

**Frame and stack slots**

* **Unwind maps are layout evidence that byte matching never sees:** the funclets and maps (`.xdata$x` / `.text$x`) lie outside the matched bytes, so an exact function can carry the wrong map (a `vector<int>` against `vector<unsigned long>` element type, a local alive across a call). `python tools/re/unwind.py client|obj|cmp|audit` compares states, parents, NULL actions, funclet code, callee identity and try blocks (`audit --named --by-lib`, `--objs` repeatable; audit the app and the libraries in one run, else ~34 false COMDAT rows); trybatch's UNWIND flag and explain.py's line say a form's map differs: read them as evidence beside the bytes. The funclets' slot offsets count temporaries and some named locals, so they fix the frame's local order (0x73B150's two locals after the channel copy gave the client's whole 14-state map and frame); an `if (0)` block keeps its EH states; `delete c` gave a NULL state (SYN1 / SYN2).
* **VC6 orders stack slots by reference count, and the 64-bit statement order together with the declaration order of the copies steers the schedule:** try both before a device (0x737960 went 52 -> 28 with the four copies declared client_sent, server_received, client_received, server_sent).
* **Temporaries that hold a frame slot:** named `Vector3` locals reproduce a frame holding two temporaries; a float ternary argument makes a temporary (write an if / else with two calls); a `rand()` packet argument needs a local before the temporary.
* **Stack slots follow scopes:** sibling block scopes share frame slots; a client frame equal to the sum of
  its cases' locals means one case's locals sit at function scope. A local declared later at the enclosing
  level does not overlap a closed block: place declarations from `sub esp` and `lea [esp+X]`. Two
  address-taken locals the client keeps in one slot need each its own `{}` block; an inlined callee's form
  decides whether its temporaries share slots (a ternary gave a 0x10 bigger frame than if / return); early
  returns in a wrapper give an iterator temp its own slot. A named local where a temporary grew the frame by 4.
* **A `lea [esp+S]` before the call means a named local, not a temporary**. VC6 packs locals by weighted uses and size: a colour as `unsigned int c[4]` and a large array at function scope gave the client's frame (LandClass::Load_Assets 0x4691D0).
* **A frame slot followed by unreferenced dwords (up to 12 bytes) is a by-value `Vector3` copy with dead stores:** test it with a cast before choosing the accessor (a three-float constructor gives `fld` / `fstp`, not integer moves). Raw rows left at masked 0 that are only stack offsets mean another variable (a loop-local where the client assigns an outer one).
* **Position within a scope does not move slots:** only block-scoped locals share slots (moving `float width,
  height` into the loop body fixed a frame); declaration order and where in one scope a local is declared do
  not move VC6's frame slots (120 orders: identical): don't sweep them. A one-slot `new`-temporary difference
  went away with the iterator assigned inside the `if` condition. A float member passed by value after a
  by-value virtual call matches only through a named local (`float radius = X; Update(Get(), radius);`).
* **Frame size clues:** 4 bytes larger: a struct holding an 8-aligned `__int64` (shifting later members), or
  separate int temporaries (`push_back(0)`, `push_back(atoi(p))`; one inline helper at both sites shares the
  slot); 4 bytes short: a cast temporary for a count (name the local); 0xC larger with z unused: `Matrix3D tm =
  ...; Vector3 pos = tm.Get_Translation();`; 0x14 larger with a lone register copy: a by-value AABoxClass of
  which 2 floats are used; extra bytes: a by-value getter's temporary (`Get_X_Vector()`). Too small by a
  matrix or vector: a named copy (`Matrix3D light_tm = camera`): temporaries share slots with named locals,
  named locals don't share with each other.
* **A 0.0f kept in memory and added to a translation is `Translate_X` / `Translate_Y` / `Translate_Z` on an
  identity (2026-11-16, FN, 0x497700):** `Adjust_Translation(Vector3(0, 0, r))` became `Translate_Z(r)` and the
  frame matched; the Vector3 temporary form keeps the 0.0f as a stack slot. Also a matrix whose constant parts the client loads as `fld 0.0`: an identity local post-translated inline, `Matrix3D translation(true); translation.Translate_Z(distance)`, folds `0 * z` on the known identity and gives the client's fld of the 0.0 literal and its 48-byte temporary (0x80C640).
* **`Vector3 r; r = f();` against `Vector3 r = f();` (2026-11-16, BS3, 0x447180 SteeringClass::Follow):** the
  assignment form leaves Y on the FPU stack (the copy back goes through `fld` / `fstp`), the initialised form
  copies by integer moves; when the client keeps one component on the FPU, declare then assign.
* **A frame "dead store" reloaded at a loop back-edge is a loop-carried argument (2026-11-16, BS2, 0x4E1300):**
  a store the frame shows with no reader, reloaded into a pushed register where the loop jumps back, is the next
  iteration's argument (a find offset carried across the loop), not a dead local: it is not a frame lever, keep
  the carry.
* **A 4-byte local below the larger object, early return (2026-11-16, BS1, e34c3e07d):** the sign is the client
  keeping a 4-byte local (flag, int, pointer) at a lower address than the larger object while ours puts it above
  (slot swap, code identical once masked); a function written as `if (x) { ... }` at its end flips it when the
  client has an early return (`if (!x) return;`): 0x478B50, shared 0x47D670, 0x53DDE0 (three float locals). BS3
  swept the app: it is narrow (strict sign on 10 functions, all with a high residue or at LIMIT; most slot swaps
  are FPU operand order or register allocation), so try the early return once, not twice.
* **Buffer and array sizes:** a Get_String size of 251 means `char[252]`; a 0x84-byte buffer with a pushed size
  of 0x80 is `char x[129]`; Ghidra's `char buffer[1028]` can be `char[1025]`; a key buffer's size moves slots
  (`char[15]` vs [16] swapped the INIClass and the buffer); Ghidra's `param_2` used as a float is a local packed
  into the argument's slot; `char pad[n]` after a bool packs at alignment 1 (use int arrays); a `Vector2 uv[4]`
  array gives an `and esp,-8` ebp frame, four locals the esp frame; `IntersectionResultClass` declared before
  the block avoids the array ctor, inside the block it emits `??_H`.
* **A frame 4 bytes larger with a named local and a `new` temp in separate slots:** split the function into inline
  helpers each with its own buffer; `char[1025]` with 1024 passed also gives a one-dword-larger frame.
* **A non-virtual inline helper's out-of-line copy and the virtual that inlines it differ only in stack slots
  (2026-11-14, O26, unknown_480b10.cpp SplineLightClass):** when the client keeps the helper's out-of-line copy and the
  virtual that inlines it as two functions, expect the frame / slot class on both (explain.py), and judge each against
  its own bytes: the helper's slots do not carry over to the inlined copy.
* **VC6 packs stack slots by liveness:** declaration order does not set slot order (a frame sum or slot swap is not fixed by reordering locals); the lever is the block shape (see the frame rows).
* **A function-scope variable the slot map sends to two client slots** is per-block variables (a per-case `for (int x ...)`); a struct local stored contiguously and read as `fld other; fmul field` is built by fields, not by its constructor; an int going through a register before `fild` is an int local assigned inside the expression; a pointer kept in a register across two calls is the inline call's return stored in a local.

* **A copy-initialised local where the client re-reads a slot:** `RefCountPtr<T> route = expr;` against a default-constructed local assigned later changes whether the client's second read hits the slot (0x522860: the re-read at 0x5268BA, 58 -> 56).
* **An iterator initialised in its declaration from an out-of-line find can leave a spare frame slot:** declare it, then assign (fontmanager 0x6D1600).
* **A wrong argument shows only as stack-slot rows,** under masked residue or 'identical' (galaxy_map_render 0x7AC130 passed its own flags where the client passes its 2nd and 3rd arguments to 0x7AD090; evidence: the pushes at 0x7AC1E8 / 0x7AC1EF).
* **`NameClass` slot pairing across the arms of one function** (co 0x6FF7A0: about 98 forms, none moved it).
* **An address-taken DWORD constant used twice** is one DWORD local (landdmap 0x466F60's spacing array).
* **Block-scoped loop declarations** give separate frame slots per if-branch; declare the variable once at the top when the client shares one slot.
* **A Vector3 member the client holds as an FPU constant: assign it late; `return local` when the client's return copy reads the input's slots (2026-11-26, B7).** `trybatch.py --slots` can list as 'separate' a local that is a struct's own member (0x449EA0 `Vector2::Rotate_Towards_Vector`: frame 0x94 and 785 rows were the client's); a float stored and never read beside a by-reference Vector3 is a member of that struct (0x542A10).
* **One named local reassigned per use, against one temporary per use:** one `Vector3` corner per vertex gives the client's frame (0x510D40).
* **Two side-by-side arrays as one local struct:** the section / entry buffers declared as one struct give the client's frame (0x65E250).
* **A local in the slot of a dead argument:** declare it at its first assignment, block-scoped (`height` in 0x671CB0).
* **Locals, flags and float setters:** read a flag through the member, not a cached local (register or frame allocation moves). The declaration point of a named struct local relative to an in-place operation moves allocation. A by-value float parameter of an inlined setter (`Vector3::Set`) gives `fld / fstp` copies where the client has a `mov`.
* **A whole-object copy VC6 interleaves with its neighbours comes from a block-scoped local:** `Matrix3D tm` declared inside `if (camera != NULL) { ... }` (as mclient 0x7ECDC0 has it) gave SpaceClientClass::Render 0x744690; the same local at function scope does not interleave. Check the other exact functions for the pattern before writing a new form.
* **`int` arrays of locals:** the elements stay in registers while the whole array gets frame slots, which reproduces slots the client allocates and never uses; their declaration order and place in the function change nothing.
* **The declaration order of two scalars can move a third between a register and its home slot far downstream:** when a distant local flips, try swapping two unrelated declarations.
* **A masked residue hides slot numbers and the frame size:** judge a Frame-class form by the frame size and the slot map near zero residue (`trybatch.py --slots`), not by the masked count.
* **Frame-slot facts (measured):** the frame is sorted by reference density, equal-density slots by an unstable sort over the slot population (not keys, names or declaration order), so a form moves slots only by changing the population: code-free named locals do not (VC6 copy-propagates them first; only temporaries and address-taken locals move slots, and an address-taken local holds its slot for its whole block); an aggregate local never shares a dead parameter's 4-byte home slot (a single-field spill there means a scalar or a temporary). A function longer than the client's with near-equal instruction counts is a frame-slot problem: count `[esp+N]` with N >= 0x80 (one slot per macro-local instance is typical; one function-wide `Vector3` for repeated corner sites fixed one). A named `int` passed to an inlined `Add(const T &)` is re-materialised per store, an expression temporary is CSE'd into a callee-saved register. Masked residue 0 can hide swapped operands (a symbol with two client targets in `--slots`; `Vector2 v(a, b); v /= k;` against `Vector2(a, b) / k`): compare frame offsets with `trybatch --strict-frame`.
* **A short-lived local's size moves the whole frame's packing with identical instructions (2026-12-13, FO2, 0x9961E0):** the grid offset as a `Vector3` with Z 0 added (`verts.Add(screen0 + offset)`) takes the client's slot (-500, shared with the fourth Transpose temporaries) where two floats or any `Vector2` spelling did not; the density ties behind it then come out as the client's (trybatch raw 324 -> 0, FRAME-ROWS 242/666 -> 0/666, 6,750 -> 6,759 bytes).
* **Named locals decide a register parity (2026-12-13, FA6, AvatarSelectionInterface::Update_Character_Info 0x55F140):** `int prof` bound from `Avatars[SelectedSlot]->Get_Desc()->Profession` (beside the preceding `int race` local) and `int total` for the three-level sum gave the client's registers (residue 18 -> 0); the local count is part of the lever.

**Constructors, destructors, vtables**

* **Template emission order (COMDAT):** VC6 emits a template's in-class bodies first; out-of-class definition order does not move them, in-class against out-of-class does. A member specialisation is emitted at its definition, never deferred; a whole-class specialisation's in-class bodies follow the first function that uses its vtable (delta_money.obj's order 0x4A7080-0x4A7700 came from DeltaValueAccessorClass<MoneyType> as a whole-class specialisation placed before the function that first uses it). An unexpanded inline is emitted after the template instance that first calls it (co's 0x707430 after its only caller 0x707040).
* **A struct's copy operations show in its containers' bytes:** dword moves in the container's `_Ucopy` / `std::copy` mean a trivial copy (no own operator=); ControlKeyValueStruct's members 0x71C9C0-0x71CA80 are its own, not KeyMappingStruct's (the merge loses 12).
* **A member pair built by an inline two-argument constructor** (the four Vector2 members of ClientClass) reorders independent stores: type the members as the class the constructor builds (any two-float inline-constructed class compiles the same).
* **Initialiser lists and helper placement:** `: Field(0)` initialisers put the vtable store last; heap helpers can sit after the object's ctype guard (not a second object). A guarded ctype initialiser (the client's `$E` guard, 0xC416FC) lying between a callee and its callers marks a separate translation unit: functions on its two sides are different .cpp files (0x721C70..0x721D20 split off their file by it); cite it as the evidence for the split.
* **Constructor forms seen once:** a vtable store after the member initialisers says whose `+0x04` member it is (a
  listener base of 4 bytes, the subclass's own member after it); a file-static pointer global gives the client's
  release sequence, an extern one does not.
* **Reading construction from the listing:** a vtable store after the member stores is an init list (every
  member in it, declaration order; `Member(NULL)` there stores before the vptrs); `esi = this + 8` is a struct
  assigned from a temporary; a ctor moved out of a header keeps its stores in the body; a callback's vtable
  stored first: assign in the constructor body. A vector member at the start of an init list copies a byte
  from an argument slot into the allocator (+0x0C): not a member. A `ret 8` ctor keeps its unread second
  parameter. Virtual calls in a ctor / dtor mean a base inline helper or same-file member, not the virtual.
* **Destructor and EH-state evidence:** a function that only returns, referenced only from unwind funclets,
* **VC6 gives EH states to objects in optimised-away branches:** a local constructed in a branch the optimiser removes still takes a state (a NULL action), and every later state number shifts by it. A residue of EH state numbers (the client's 10 against ours 9) with no visible object means a construct whose branch was removed (0x853A30). A state exists only when a throwing call happens inside the local's lifetime. objmatch does not compare unwind maps: read both unwind tables.
  is an empty user-written destructor; a destructor's definition order sets the EH state numbers; an empty
  user-declared destructor on a member adds an EH state to its owner's (the count tells the member's type);
  an empty inline dtor on a local iterator gives the client's EH frame. A deleting dtor inlines the class's
  dtor only when the class's own-side interface has no virtual dtor. A missing EH `-1` store: an explicit
  `ptr = NULL;` last. A hash_map / RefCountPtr release repeated with another store order is two written
  copies; with the same order it is a member inlined. Two RefCountPtr locals under one EH state are a struct. A ctor defined after its callers in the file is inlined into them and drops the `new`'s EH state (N1, 2026-11-14: viewbttn.cpp 0x6B56A0 / 0x6B5FD0 frame).
* **Bases, members and vtables:** a null-checked `this ? this + off : 0` around an inlined member dtor means a
  base, not a member; a class whose ctor / dtor store no own vtable holds the struct as a member; with a
  non-polymorphic first base VC6 moves the polymorphic base (RefCountClass) to offset 0. An implicit copy
  ctor storing a second vptr means the member's class has a polymorphic base (a `_purecall`-only vtable).
  Defining a ctor emits the vtable and, for undeclared overrides, the base's inline virtuals: declare the
  client's overrides. VC6 has no covariant return types. A `ret 4` slot with nothing in eax takes an
  out-parameter; a ref-counted member set is release-then-add-ref.
* **Element copies name the element's members:** a `rep movsd` where the client copies member by member
  means the element has a member with a user copy constructor (Vector4 / Vector3); a copy compiled to
  `rep movsd` in the client is a data struct. VC6 puts the loop pointer on the third dword of the first member
  with a copy constructor: when the client's pointer sits elsewhere, nest the members into sub-structs.
  Contiguous float slots reaching a setter through fld / fstp are an aggregate (Vector4, not float[4]);
  integer `mov`s copying a float pair mean one Vector3 / Vector2 block.
  Three or four dwords copied through an argument pointer, with the base vtable store kept, are a Vector3 /
  Quaternion member of a packet or object (QD, 2026-11-16); a clone through the copy constructor keeps the base
  vtable store, so bytes with the vtable store last mean a constructor taking plain values (QC, kv_encoder (T*,
  T*) ctor).
* **Declared or implicit destructor, more evidence:** a deleting-only destructor with no vptr store is
  implicit; `call dword ptr [vtable+slot]` right after the vptr store is an inlined helper's virtual call
  (written directly it is a direct `call`); an `atexit` stub that is just `ret` means the static's type has an
  empty destructor; a `??_G` with flag 0 inside an inlined `clear()` is a one-member struct element with an
  implicit destructor; an empty base destructor the client calls must be out of line; a packet class the
  client destroys out of line needs a declared `virtual ~X();` defined empty; unwind states tell a member's
  destructor from a cleanup method. A declared empty virtual destructor stores the vptr where an implicit one is a `jmp` to the base's (V1, 2026-11-14).
  An explicit empty virtual destructor can be exact where the implicit one is 6 bytes shorter (guild packets 127
  against 121 bytes, 2026-11-16, QA / QB): when the client's size is the larger, declare `virtual ~X() {}`
  before judging the rest.
* **A static whose `$E` calls its constructor out of line, with an atexit stub `mov ecx, X; jmp dtor`:** its type is a class over the container, not a bare `vector` (VC6 keeps a class's implicit ctor / dtor out of the `$E` and its stub). A no-argument ctor copying a local allocator byte is that class's implicit constructor; a ctor called with an allocator temporary built in the `$E` is a user ctor with the allocator as a default argument. An unguarded stub means a file static or global, a guarded one a class static member. A static whose ctor equals a plain container's (no class layer: ControlKeysRegistry) is that container itself. `inline_depth` / `auto_inline` pragmas cannot reproduce this form.
* **A file-scope static whose class has an in-class constructor / destructor gets its atexit stub after the class's `??_G` / `??1`:** define the constructor / destructor inline after the static to put the stub where the client has it.
* **MFD adjustor thunks rotate with unrelated header changes:** the multiple-inheritance adjustor thunks of one object (0x5BF3D0's group) are emitted in a compiler heap order, so an include or class-text change elsewhere in the unit shifts the groups by exactly one place (ours are the client's rotated by one).
* **A scalar the client initialises at run time with a constant** (a `$E` storing `__int64 5`): constant forms (`5.0`, `__int64(5)`) stay static data; only a call, e.g. an inline helper returning the value, gives the run-time initialiser.
* **EH states and callee visibility:** a `new` loses its EH state when the same-file ctor can't throw: define
  that ctor after its caller; a state store before an out-of-line call means the callee's body isn't visible
  in the client's TU (a full specialisation with out-of-line members, delta_money.h); a body the client
  repeats inline is an inline member defined before its callers. VC6 gives EH states only to objects whose destructor emits code (cordcon's handlePacket 0x851AE0). Definition order can drop an EH frame (one
  function kept the client's frameless form only when defined before its neighbour). REF_PTR_SET's null test
  disappears when the cache-or-new choice is an inline helper with two returns. A function that inlines a
  same-file helper one level and calls it recursively out of line calls the helper; a hand copy inlines twice.

* **An extra vtable-pointer store in a destructor the client keeps bare:** a declared empty destructor stores
  the vtable pointer (gd_scut_proxy.cpp); a bit-field read needs a `(bool)` cast.
* **Zero-fills:** `memset` of 0x10-0x14 bytes is unrolled stores, 0x20 bytes `rep stosd`; a `rep stosd` after the
  vtable stores is the member-array memset.
* **A value computed between a `new`'s allocation and its constructor** is the new-expression's argument. A helper whose inlined copy differs from its own standalone exact copy: write the loop in the caller, and check forms on the helper with `--file-check`. The lever can be the inlined callee's statement order: moving a read after a store in the callee fixed its inlined copy while the callee's own bytes stayed exact (px Tight_Exit -> Overlap 0x44E470).
* **An inline constructor in a mem-initializer list is a scheduling barrier:** a later member's construction (its `this` and EH state store) is hoisted up to the last one, and an init-list load schedule can be off by one store per load. Build the members as a small struct with its own inline constructor (ui_avatr +0x1BC's pair 0x553AF0; 0x5EF0B0's seven bools as one Flags struct). The same for two flag bytes (+0x68 / +0x69 of 0x50B360 as one sub-object with an inline ctor): it moves where VC6 drops a `??_H` call's pushes (partial, 6 -> 4).

* **An EH frame with no state stores in a constructor is a body call that inlines to nothing on the fresh object (2026-11-26, 0x6BCFB0 exact):** `Clear()` in the ctor, on FuncInfo 0xB40210's one state unwinding `~VectorClass`.
* **A codeless identity layer around a temporary passed to a call gives its constructor the "ctor, then `operator=`" expansion:** a file-static `Channel_Text` around the std::string temporary (0x5EB2F0).
* **The EH state store around `delete p` missing in the client:** `<new>`'s `throw()` operator delete plus a `throw()` destructor makes the delete nothrow: check for an E&B-added `throw()` on the destructor (it costs the EH state); or the client's object never included `<new>`: a diagnostic `#define throw()` over the unit, or over `<new>` only, shows it.
* **The order a failure and a success `~list` are emitted follows the returns' parse order (2026-12-13, FA6, ChatPanelInterface::Unknown_567540 0x567540):** `return(false)` in the `else` branch and `return(true)` after the if / else emit the failure path's `~list` first, so the failure's erase temporary claims the dead slot [esp+0x30] and the success one takes [esp+0x10] (raw 2 -> 0).

**Field offset, layout**

* **Layout facts:** an 8-byte member (DurationClass, `__int64`) in a class with a vtable pads the vptr to 8
  and grows the class: `#pragma pack(push, 4)` as client.h does. A dead high-half store means the member was
  read through an `__int64` local. Members reached through a pointer to a sub-block are a struct; helper
  members that ignore `this` sit on the base. Two classes over one std::map value type share COMDATs and the
  matcher trades their template addresses: give each file its own struct when the client's `_Nil` globals
  differ (the exposed false matches are D66 (iii)).
* **Allocators and bases in a layout:** a VC6 vector member's allocator byte sits first, so "a member at +0xC,
  vector data at +0x10" is one vector at +0xC, a `mov byte ptr [this+4]` allocator copy reads like a bool
  member, and a ctor "reading an extra bool" is the default allocator argument; copying an allocator from a
  bool argument's slot matched as `*(std::allocator<char> *)&arg` (matches, not evidence). A non-polymorphic
  base at +4 under a vptr shows as the base dtor called through `this ? this+4 : 0` (as a member it costs the
  ctor and dtor). An implicit copy of an anonymous union `{bool; char[]}` copies every member: write
  `operator=` out inline. ClientClass (0x1150 bytes, tsk_game.h) is the `pack(push, 4)` example.

* **A member-wise inlined copy of a struct means the implicit `operator=`:** array members that are really small structs are the tell (a cast like `*(TPoint2D<float>*)arr` in the pseudocode); type them as the client does and drop the written-out `operator=` (FontStringStruct Offset / Target / BoxOffset as `TPoint2D<float>`, from Load_String 0x6C0430's struct stores: 0x6D0A70 and 0x6D4C70 exact).
* **A pointer local for an owner whose member struct the client reads folded (`[eax+4]` / `[eax+8]` / `[eax+0xC]`), plus a block-scoped copy of the colour:** the settings pointer local and a block-scoped `Vector3` copy (0x8012C0).

**Relocation**

* **`Peek_*` against `Get_*` (and similar twin accessors) differ only by the vtable slot,** visible in explain.py's relocation rows, not in the instruction count: read the relocation list before blaming order.
* **Symbols that differ only in decoration or relocation:** a file-static reached by displacement
  (`[GutterColors+8]`) is unrelocated in objdiff: make it a global. VC6's decorated name of a static data
  member encodes its access (public / protected / private change the mangled name). A file `static` the
  asserts read unqualified (`_AllSkills`) gives other registers in its users and a plain global loses the
  guarded atexit stubs; only a class static member gives both (look for it in parked files whose statics are
  `_Xxx`).
* **`explain.py` says relocation for a function whose `__FILE__` text sits in an aux header (auxdata.h):** the real
  class can be inline-budget; compare the call counts (23 against 26) before chasing names.
  It also says relocation for a wrong literal (a format string, an assert text, a `__FILE__`): grep its rows for
  "string differs" (not only `__FILE__`); about 6 of 45 such functions were real string differences (2026-11-16,
  BS3, SD: `.work/BS3/strdiff.py`, `.work/SD/strscan.py`). Verify credits a function whose literal differs, so a
  string fix shows 0 / 0 pairs: read the text, not the count.
* **`extern` globals that nothing defines link only while their object stays unreferenced** (UnknownBF9330 / UnknownBF92D0 in ui_mount): define the real global (here Matrix3D::Identity / RotateZ90) before the object gains a user.
* **A list head's offsets folded by a function:** the iterator is returned by value from an inline getter (the Renegade pscene.cpp form), not read member by member.

**Literal, floats**

* **VC6 factors `a*2 + b*2*c` into `2*(a + b*c)`;** `c*(b*2.0f)` stops it; `x*(WWMATH_PI/4.0)` gives the client's `fmul qword`. `Matrix3D(true)` + `Set_Translation` and the 12-float constructor store in different orders: read the client's store order; `Transform_Vector` on a camera-depth term gives the client's stack layout.
* **An OR chain of memory constants loads last to first** (`a|b|c` reads c first): a source chain written in the client's reading order compiles byte-exact but names every constant wrong.
* **Floats through integer registers or the FPU:** an int-register copy of a float member means a reference
  accessor or a plain assignment; an inline accessor is the form when the client copies the float through the FPU
  (`fld` / `fstp`); `c + 0, 0 - s` is `Matrix3D::Rotate_Z` on an identity; `WWMath::Sin` / `Cos` are asm inlines; a
  `Vector3` with Z 0 stands in for a `Vector2`, and a `Vector3` temporary inside a `new` expression.
* **x87 order and constants:** parenthesise each product (`(width * u) + left - center`, `(keep * U) +
  (rest * W)`); `(a*b)*c` differs from `a*b*c`; `-480.0f * y + 240.0f` compiles to fsubr, `(-480.0f * y) +
  240.0f` to fmul / fadd; VC6 moves a literal summand to the end of a sum (a static const or float local keeps
  the order); build differences as a Vector2 then divide per member; `x * 2.0f` is `fadd st(0),st(0)`; a
  compare against a literal or local const folds to `fcomp qword`, the client's `fld dword; fcompp` is a
  function-static `static const float`; a float the client loads with `mov eax,[.rdata]` is a named const. VC6 constant-folds `x * 3.0f * -0.71f` (V1, 2026-11-14: write the product the client's way); `Vector2` points in switch cases are filled member by member (L1, 2026-11-14).
* **Float copies and returns:** route non-zero float stores through an inline `(float &dst, float value)`
  setter where the client uses fld / fstp and zeros come from an integer register; a file-static inline
  returning a float member passes it by fld / fstp, a direct member read by mov; an inlined float-returning
  helper in an argument spills to a stack temp, the client's `push ecx; fstp [esp]` is the expression written
  out in the argument; a dead `fstp st(0)` comes from a named float feeding `1.0f - t`. A Vector3 local
  copied from a vertex stays on the FPU across a loop; copying through a POD (D3DVECTOR) gives integer moves.
* **Clamps and min / max:** speed clamps are WWMath::Min / Max (by-value stack copy): separate
  `WWMath::Min` then `WWMath::Max` statements match, if-chains, `Clamp` and the macros do not; where the client
  reloads the member, always.h's `MAX(a, b)` (a ternary reverses the compare); a float max as
  `min > r ? min : r` gives `test ah,0x41 / jne`. A `max()` pair's evaluation order shows named floats vs
  constructor arguments.
* **Matrix and vector helpers:** a float copied by fld / fstp into a matrix element is Matrix3D's inline
  Set_X / Y_Translation, not `m[0][3] = x`; `Matrix3D::Transform_Vector` emits a run-time alias check where
  `mulVector3` stores straight; the static `Matrix3D::Rotate_Vector(tm, in, &out)` folds its alias test only
  when both are locals (a member input never folds: a file-static copy without the test, terms as
  `X + (Y + Z)`); the 3-argument `Vector3::Cross_Product(a, b, &r)` keeps inputs in memory and a zero in a
  frame slot. `Matrix3D m = obj->Get_Bone_Transform(...)` emits ??_H after the call; writing `tm[i][j]` by hand
  pulls in the Row array's eh vector constructor. `Set_Transform(D3DTS_WORLD, Matrix4(true))`, not
  `Set_World_Identity`, gives the render-state flag ops. Rotate_Y in both if arms differs from one on a ternary.
* **`Transform_Vector` into a named position:** the third row of `tm * point` loaded the point first; a named position for the result gives the client's order, and a named length gives z, x, y in the squared sum (2026-11, eff_seek 0x6F1390 / 0x6F1AD0).
* **Integer forms:** `int i < sizeof(a)/sizeof(a[0])` compiles to `jb`: cast the count to int for `jl`. A
  16-bit `imul` in an index is `(unsigned short)a * (unsigned short)b + x`; unsigned sums show as `shr`. A
  local index (`int i = a*2+b; T1[i]; T2[i]`) gives `[reg*4+disp]`, the expression written out in each
  subscript gives `lea / shl; [reg+disp]`; an `int index` subscripted twice keeps the -1 out of the
  displacement. `(uchar & 0x80) != 0` gives `shr al,7`. An `or ecx, edi` where an immediate was assumed is two
  or'ed .rdata constants. `GetKeyState`'s down bit matches only as `((unsigned)GetKeyState(k) >> 15) & 1`.
* **Bit tests:** the client's `mov eax,[p+4]; shr eax,n; test al,1` comes only from bit fields read through
  inline bool accessors (`Is_X()`), in a union with the whole word for the `== 0` test; plain
  `(x >> n) & 1`, `flags & BIT` and bare bit fields fold to `test byte, mask`. Two bit tests in nested ifs
  with the body repeated give a byte load + two `test al`. A bit-field flag is set through a `bool` local.
  An `&` test of two bit-set values may go through `rend()`'s form. Three stores through `lea edx` are a
  memset of a 3-element array; `xor eax` before `lea edi` is memset, not an element loop.
* **Folded constants:** VC6 folds a constant product into one constant (`x * 0.5f * 1000.0f`, `x / 180.0f *
  WWMATH_PI`, DEG_TO_RADF, `(int)(x * 2 * 0.95f)`): the client's two fmuls need the intermediate as a named
  float local or its own statement; `y * -480.0f + 240.0f` folds to `240 - 480 * y` (fsubr); `(a * b) * c`
  and `a * b * c` differ when c is a float local on the FPU; a `(float)` cast stops VC6 moving a negation
  (`(float)(-(a * inv)) * scale` keeps `fchs` before `fmul`; keep `inv` double); a double literal `0.5 / x * y`
  assigned to a float gives `fdivr qword`.
* **How a float value was declared:** `push imm` is a literal; `mov reg,[mem]; push` with duplicated .rdata
  values is a named `static const float` (which gives fld-constant-first code where the client used
  literals); `fild dword ptr [rdata]` holding a constant is an extern const int defined after its use; `if (c)
  X = K; else X = -K;` compiles to `mov [m], imm`, a named `float e` set in each arm then `X = e` gives `fld K;
  fstp X` (a file-static const gives an integer copy). Evenly spaced .rdata floats are literals merged across
  objects, not file statics. A float COMDAT's name comes from the float-rounded value, so only a division (`x / N.0f`) gives a second copy its own name; a second client copy of a float is usually a reciprocal. Function-local and file statics go in the object's main `.rdata` ahead of its vtables (after its prime-list copy), literal COMDATs after the vtables: which side of the vtable a value sits on tells static from literal. VC6 drops an unreferenced function-local `static const` and an unreferenced file-static const array; `extern const` keeps them. Two equal-valued `static const float`s are one constant to VC6 (the second stays in a register). A literal or const addend into an inlined `+=` is moved after the member load; a non-const local keeps the client's order.
* **Float locals and the FPU:** a float local for a shared value stays on the FPU and reorders stores with an
  fxch; `fld x; fsub st(1); ...; fstp st(0)` after an inlined float call is a named float local holding the
  result, `fsubr` the plain expression; `float d = other->Radius; d += r;` gives `fld other; fadd r`; `fld m;
  fst [tmp]; mov eax,[tmp]; fstp m` around an inlined setter is `Set_Frame(Get_Frame())`; `Vector3 step =
  delta; step /= (float)count;` keeps X in memory; `pt.X *= size; ...` differs from the combined expression;
  a client `fadd 4.0` between `floor` calls is `float w = floor(a); ...; w += 4.0f;`.
* **Integer against FPU copies:** element-wise and plain copies (`float a = x; float b = x;`) give integer
  moves, chained assignment `fst`, `Get_Z_Vector()` / `Set()` the FPU; `Matrix3D(-v)` copies the translation
  through the FPU, `Matrix3D m(true); m.Set_Translation(-v);` as integers; a two-int copy loading the high word
  first with one destination load is `int *to = ...; int j0 = from[0]; int j1 = from[1]; to[0] = j0; to[1] =
  j1;` (a struct or `__int64` copy does not give it); a run of `mov [x], 0` with no zero register is float
  members set to 0.0f; `lea reg,[this+N]` then stores through reg is an inlined `memset` of a member array.
* **Retyping a field to unsigned is checked only by exact functions:** a NOT EXACT user can silently change from a
  signed to a zero-extended conversion (`(float)(u - i)`). After such a retype read the client's instruction at
  each NOT EXACT use: `fild dword` is signed; `fild qword` of a zero-extended value, `jae` or `jb` is unsigned.
* **Signed, unsigned and compare forms:** an `int` index gives `jl` where the client has `jb`: use `unsigned`
  (a pointer loop gives `jb`; an unsigned index test gives `jae`); `test r,r; jbe` is an unsigned `x > 0`,
  `!= 0` gives `je`; a bare `return a == b;` gives `xor eax,eax; cmp; sete al`, the client's form without the
  xor is `?:` or an if; `cond ? f() : true` keeps `sete` / `test al` where `||` folds it; a nested `!= NULL`
  gives setne for sete; a key built from 16-bit halves is `(hi << 16) | lo`, not one dword cast.
* **Keeping `__LINE__` (the rule is in §3.1.1):** put new statements, dead reads, pragmas, includes and
  defines on existing lines or blank / comment lines (shorten the opening comment by a line; a needed
  `#include` can go after the asserted code; new code after the file's last `__LINE__` user); declare a
  destructor on its ctor's line; join statements; replace a deleted line by a one-line comment and keep NOT
  EXACT comments one line (a `NOT EXACT` mention in any comment also adds a not-exact.md row); with no room
  for one, put the preceding one-line function on one line. Pay for each added function with padding in the
  same script (D25); pad a draft's `#line` gaps before the signature only for the first assert; pair a
  variant's added line with an opposite edit. Rebalancer script (cm1, 2026-12-04): `.work/run-2026-12-04-evening/cm1/lib.py`'s `edit()` takes the delta from the first run of blank lines after the edit. Moving a function inside a file shifts the later asserts' `__LINE__`: take the same number of lines out of blank padding. Initialiser stubs before a function can be the next object's opening: check the object's symbols before attributing them.
* **`appfile.py match` keeps only the last file's object:** match one file per run.
* **`__LINE__` tool traps:** a trailing blank line before an appfile `@N` anchor eats a line; a tryv2 edit
  anchored on a loop line can match twice (anchor on the line before); variant runners that insert markers
  (vr.py) shift lines: re-run the exact-form check without them; after a fixpad / assert-line script check
  every assert of the file (a moved line broke postate's type 15 ctor silently); a function can go exact by
  its assert line alone; scratch test commits of landing tools go outside library directories. In an
  EA-derived file the banner note replaces the bare `**` line under EA's copyright, one line for one. `#line N`
  alone switches `__FILE__` to the full path; `#line N "..\\shared/..."` needs escaped backslashes.

* **File-scope `const float` operand order** (gd_gauge.cpp, gd_pip_scene.cpp, gd_proxy.cpp): where a
  file-scope const stands in the expression decides the instruction's operand order; try it in both positions
  before reaching for the named function-static form above.
* **Float calls:** `atan(x)` compiles to `fld1; fpatan`, `atan2(x, 1.0)` loads a double; `Min(Max(x, 0), C)` reloads
  x; `fabs()` on a float kept as a double local gives `fst qword`; `(e + e) * 0.95f` gives `fadd st0,st0`; an inline
  accessor for a member next to a known constant (`Get_Avatar_ID()`) gives `push 0`.
* **`Vector3`'s member `v.Normalize()`** recomputes `Length2` after the zero test (the tree's form is right); a client site that pushes the stored len2 and writes to a new temporary is the free `Normalize(const Vector3 &)`.
* **A float local with a dead initialiser declared ahead** is not kept in st0 after its real definition (fstp + reload instead of fst). A dead initialiser on only the components an inlined product reads (`x.X = 0; x.Z = 0`) flips that product's x87 operand order one component at a time (0x7E70A0).
* **VC6 cross-jumps switch-case tails only when they use the same symbols:** function-scope locals set per case merge, block-scoped ones do not (0x7E70A0: one set of pos / x / y / z shared by cases 1 and 2 gives the client's `jmp` into case 2's tail, 79 -> 13).
* **A changed-field find layer over a NULL-tail find** (a `co.cpp` Unknown_Find_Changed over the file's own Unknown_Find_Inner) puts each Cast-success test below its loop; dead root-NULL finds after the Nth site cut the nested Cast at the earlier sites (0x6FD310 exact). The client's changed-field test inlined from a bool-returning one-layer helper jumps straight into the true block (`ja` on `[t+0x70]`); a pointer-returning find compared `!= NULL` does not, so co.cpp's file-local `Unknown_Field_Changed` (object pointer in, cast inside) is the client's shape and auxdata.h's pointer wrapper or a bool helper there loses every co.cpp site (2026-12-03, CF, T6).
* **A branch that returns the same expression as the code it falls through to is tail-merged** and changes the tail's scratch registers: write the return in the branch (`return !Is_Busy();`, 0x5A0740 exact, with the ShipID local as in 0x59FE30).
* **A block-scoped `Vector3` built from members and copied component-wise** keeps X / Y in memory and adds its 12-byte slot: the client's frame 0x40 (0x464290, 20 -> 17). VC6 resolves `float *p = &h; *p = ..` and `float &r = h` away: no store / load barrier.
* **Repeat the tail statements in an arm whose identical store the client keeps in that arm** before it jumps into the shared tail (0x50ABC0 exact). A vtable-load swap in a block entered with the object in eax: a pointer local (a camera pointer) for the first member store.

* **`Translate(float, float, float)` and `Translate(const Vector3 &)` compile differently:** the float overload gave the client's frame (0xE4) at avatar_pip 0x7E3A20. They also evaluate the rows in different orders: at 0x542A10 the client sums (m0x + m2z) + m1y, ours had (m2z + m1y) + m0x (2026-11-26, a last-bit rounding: test-plan B-22).
* **Float folds seen once:** VC6 folds `x + 0.0f`, so a value passing the x87 unchanged can be a folded add (`Adjust_Translation` with a zero component); a client `(x + 1) - 2` is not `xp - 2` in the source: name both neighbours, minus one first (a hand-written `xp - 2` is folded and hoisted); a colour's alpha store is hoisted above its three `fstp` only when all four stores share one pointer base.
* **VC6 reassociates three-term x87 sums** (0x61E8E0). `m[2][3] += f() + c` compiles as (f + z) + c; `m.Adjust_Z_Translation(f() + c)` gives the client's z + (f + c). Comparing a float constant with a relative tolerance hides a 1-ulp error: compare the packed bytes.
* **VC6 reassociates unparenthesised float chains that contain a literal:** the chain regroups around the literal; parenthesise the client's association (FontSys::Update_Text's line height is `(Scale * 480) * U / H`). It is behaviour under the single-precision FPU control word: with the other grouping a scaled font's line came out one pixel off. `tools/re/behaudit.py fpu` reports this kind of case (it reproduces this one).
* **A float constant passed to or stored into a `bool` compiles silently** (no C4800 / C4305) as a garbage `imm8` that varies between builds and reads as true: write `false` / `true` for bool arguments.
* **x87 loads first the operand whose first definition is later:** initialise at the declaration to move a definition earlier (`float dist2 = 0.0f;` at its declaration: 0x75DEE0); a tilt correction local defined first did the same (0x710A20, 9 -> 5). A by-value `Lerp` / operator result against an out-parameter changes only the load order before a later call (`Vector3 mid = Lerp(...)` against `Vector3::Lerp(..., &mid)`: 0x6B88F0).
* **A double copy of a float, kept twice on the FPU:** `dz` copied from `dir.Z` into two locals (0x7A72C0).
* **Dead self-assignments flip an x87 product's load order,** with the out-parameter `Cross_Product` for y and z per component: `up.Y = up.Y; up.Z = up.Z` (0x718830; no code, no behaviour change).
* **Matrix3D `Set_X_Translation` / `Set_Y_Translation` sink the store below the next call's pushes,** and a `Vector2` built by its constructor stops a later compare hoisting (0x624E50, 0x61B170).
* **An inlined one-line void setter keeps a store's `fst` ahead of a byte store:** a file-static `Set_Target_Speed` setter, with a negated acceleration local (0x7102B0, 0x710530).
* **The x87 order of inlined matrix code is a per-function tie-break moved by the count of class-type locals and empty inline expansions:** the same body orders differently in two functions (0x75FB00, 0x70E850); a body copied into a header changes the others (0x4469A0 lost).
* **A matrix column the client copies by `fld` / `fstp` and loads first in a later product can be a rotated unit axis** (`Rotate_Vector(rot, Vector3(1, 0, 0))`), not a stored copy of the column; and `v[0] *= k` on a vector an inlined product reads changes that product's x87 order.
* **A float's address passed to an inlined helper stops the shared (double) conversion.**
* **VC6 drops a test it can decide from an earlier one late, after it has fixed a product's factor order:** a float local computed before such a test keeps its place in the frame and the order, so the client's product order can show a guarded form (`(range > 0) ? 1 - d / r : 0`) whose test the object no longer holds.

* **The Pentium scheduler's 80-instruction pieces and `(float)` casts as pre-schedule units (2026-12-03, F2, X1):** VC6's scheduler works on 80-instruction pieces counted from the block label before x87 allocation; a `(float)` cast on a float product or sum before `+=` adds one such instruction, a `Vector3` temporary 2, casts on call results, int reads and constants none; where the cast stands matters. A residue of 'one scheduled `mov` late' / x87 row order near an inlined Translate / Rotate may be this: 0x80CE10 exact (EA's three-float Translate overload, whose casts count; locals at the top), 0x794A90 exact (casts in the file's rotation helper), 0x7E3A20 exact (a const-reference camera position removes a dead copy, plus a cast); 0x80D5E0 40 -> 16, 0x796920 26 -> 0 masked (raw 4), 0x70E850 10 -> 0 masked (raw 2). Not the lever: casts inside `Matrix3D::Translate(const Vector3 &)` (loses 8 library pairs); operand order is not a piece effect (12 parked with attempts rows). 0x75FB00 44 -> 34 with EA's inline `obj_box.Contains`; 0x67F7F0 47 -> 46 with `max_lines + 4 > old_size`; 0x7AD850's 8 dead `p.X` reads became component-built Vector2 lengths (exact, no dead code). `NULL == ref_ptr` needs g_assert.h before ref_ptr.h.
* **A float local assigned from the inline-asm `WWMath::Sqrt` is copy-propagated into the asm's retval, gets a memory home, and spills other float locals across a later branch:** a statement sum, a named `len2` and `Sqrt(expr)` all do it. Where the client keeps the value on the x87 stack (`fxch` / `fchs` / `fxch` on st(1), no reload), go one inline level deeper: `float sine = cross.Length();` (0x75B8F0; `Sqrt(Length2())` 12, `Vector3(cross).Length()` 8, a Vector3 ctor / Set from `Cross_Product_X..Z` with frame 0x18 15).
* **`Length2()`'s association follows how the vector was built:** members stored from `Vector3::Cross_Product_X / _Y / _Z` give the client's `(Z2 + Y2) + X2`, the out-parameter `Cross_Product(&v)` gives `(Y2 + X2) + Z2`. A one-expression three-term float sum (`Dot_Product`, `dir * sun`) reassociates even with parentheses and gives (Z + Y) + X, which rounds differently (a behaviour difference, not acceptable); the cosine as member statement sums (`c = dir.Y * s.Y; c += dir.X * s.X; c += dir.Z * s.Z`) keeps the client's order (0x75B8F0).
* **VC6 keeps a `Vector3` field copy only from offset 0 of its symbol:** copy a matrix's rows as `Vector4` row copies so each z source has its own symbol (Matrix3D code at 0x4F2CB0, raw rows 85 -> 12); a 12-float `Matrix3D::Set` keeps the Row constructors inline.
* **A named float beside a repeated sum is homed in memory:** the float passed to the rotation next to a sum that appears twice stays in memory (ShipState::Tick 0x710A20); VC6 orders a commutative float product's operands itself: a field stored through `Set()`'s by-value parameter loads before a plain float, a directly assigned field after it, so `Set(x, y, z)` against assigning the fields changes the load order: take the form the client's loads show.
* **A literal nobody would type is a macro's fold:** the client's constant at 0xAF3630 is `RAD_TO_DEG`'s fold; the macro gives it and a file-local define does not (ui_mfd Get_Value).
* **x87 product order by register need, and by definition order:** VC6 orders a product's factors by register need (a constant-left subtraction needs 2; a tie goes to the factor with the int-to-float; constants move right after inlining); a file-scope `static const float` gets its own symbol where the client has a shared literal (0x6A4020, parked). A memory operand's order follows definition order: a second `Vector3` defined after `sx` / `sy` (FontSys::Render 0x6D8270), a `Vector3 y` defined before the translation copy with one field read and no frame slot (0x79BFC0), edge products reading the later-defined `extent[k]` copies (PxCollision 0x453F10).
* **Direct component stores (`x.X = ...; x.Y = 0; x.Z = ...`) instead of `x.Set(...)` flip `Vector3::Normalize`'s load order** (0x7E70A0). A two-statement float conversion (`float t = f(); t *= k;`) reorders an unsigned-to-float conversion's qword stores (0x63E770).
* **An if/else arm order that compiles identically alone can decide x87 operand order combined with another change** (0x449540).
* **In-place `__int64 ms -= expr * C` emits `allmul(-C)` + add/adc; `ms - expr * C` emits `allmul(+C)` + sub/sbb and spends one more inline unit** (0x68F510).
* **`float base = 0.0f;` before `std::_cpp_max(a, base)` unifies the literal's temporary with `base` (2026-12-13, FA2, Get_Clamped_Base in 0x4D71D0):** one slot ([esp+0x18]) for both put value, it, &it and this on the client's slots (raw 11 -> 0, frame 0x28).
**Reading the client**

* **`lea eax, [this+X]` / `mov ecx, [eax]` at one site against `mov ecx, [this+X]` at its twins** marks the site that goes through an inline layer.
* **Object boundaries:** a missing `<string>` guard is no evidence of one object; a small member the client calls out of line from another file is evidence of separate objects (an included .cpp would inline it); a function record can join a trailing thunk to the next object; check where an object really starts (`appfile.py show` lists unattributed neighbours).
* **Out-parameters, thunks and calling conventions:** a `ret 4` function writing its result through eax with
  no copy on the early return takes an out-reference (`void Get_Bounds(AABoxClass &box)`); a function that
  reads its first argument as an output pointer and leaves eax unset returns void through a pointer; a
  by-value return the client copies through a temporary wants an assignment, not an initialisation. A client
  function called directly, not through a `j_` thunk, is `static`. A `ret N` helper reached with
  `mov ecx, this` is a thiscall member with `this` unused (non-static). `new T(a, b)` inside a call merges
  the null tests.
* **Which object a function lives in:** VC6 inlines a later member of the same .cpp, so an out-of-line call in
  the client where ours inlines can mean another object: split the file (an appfile exact in one file but
  none in the client's object). An EH state around `new X(...)` with an out-of-line ctor means the ctor is in
  another TU. Templates can compile with or without an EH frame for `new` depending on the instantiating file.
  A large `#import` header changes register allocation elsewhere in the translation unit.
* **Port a twin's form first:** functions duplicated across twin files (an exact ui_avatar_cust function and
  its ui_avatr twin) take the exact twin's form before any lever; an EA inline (`Create_Get(source->Clone())`)
  before a stack-slot chase; a getter chain the client uses (`Get_Client()->Peek_...()`) at the call sites. A
  NOT EXACT comment can hide a functional misread: re-read the listing.
* **Small idioms:** `T::iterator it; for (it = X.begin(); ...)` keeps the iterator in registers in hash_map /
  map delete loops (the extra line moves `__LINE__`); `if (it)` loops match with `it != NULL`; a never-re-read
  stack temporary is a reference bound to an element; `push_back` of a copy of the pointer a FAIL_IF tested
  stores after the null test; `snprintf` is VC6's `_snprintf`; `&Packet(args)` passed directly is a temporary;
  a virtual call made before the pushes is its own statement first. `near` is a Windows macro (C2181); VC6
  rejects a second `for (int i ...)` in one scope (C2374). FAIL_IF stringises its unexpanded argument: a
  local `#define` can supply the client's expression text.
* **Deletes and dead calls the client keeps:** consecutive `delete p;` calls share one stack cleanup
  (`add esp, 8`); the client's per-call `add esp, 4` is `if (p != NULL) delete p;`. A dead `ntohs(Port)` or
  accessor call the client keeps: keep it. A test of a part name's address constant (`mov ecx, imm; test ecx,
  ecx`) means blocks written out, not a loop over an array. Removing a dead labelled block changes layout.
  SGI hash iterators: begin / end / find results kept in locals change what is inlined.
* **Returns through memory:** a caller copying the result through eax means a getter returning the struct by
  value (`Vector2 result`, member stores, one `return(result)`); a hidden output pointer as first argument plus
  two Vector3s in the frame is a Vector3 returned by value; a method ending in `ret N` that ignores ecx is
  still a member (`static` inlines it away: the marker reports "defined but not compiled"); an int copy of a
  float with Z = 0 stored first into a TPoint3D argument is TPoint3D's base-copy ctor over a TPoint2D
  temporary.
* **Counting `rep movsd`:** a struct copy has `mov ecx, imm` before it; an inlined string memcpy has `shr
  ecx,2` before and `rep movsb` after.
* **A declaration in one header can make VC6 fail C1001 in another header's template:** the trigger is a free function declared directly before duration.h's class template (Unknown_6A93E0 / Unknown_6A9660 once in slot_data_render.h gave C1001 at duration.h(25) in two translation units); declared above its class, in the order inv_render.h uses, it compiles and the copies can go. A verify that reports N errors names no file: read `compile_errors` of docs/data/imports/app/library.json before pairs_cmp.
* **`class INISection;` forward-declared before wwlib's inisup.h makes its struct members private (2026-11-30):** VC6 then rejects INISection member access: include inisup.h first.
* **VC6 compiler limits:** C1001 on `template<> void C::M<T>(...);` and on out-of-class specialisations of
  member templates, C2893 on an out-of-line member template, C2909 on explicit instantiation of a ctor:
  define them as plain overloads in a minimal class declaration of your own (member-template functions are
  mangled without their template arguments). A `VectorClass<T>` member needs `operator==` / `operator!=` on
  T even when no ctor is emitted. A static member `hash_map<K, OwnClass>` inside its own class fails with
  C2079: define it at file scope, or declare the static as a forward-declared class over the container, defined after the class
  (the guarded atexit stub and implicit ctor / dtor then match; that extra layer inlines the container constructor one level
  deeper, which writing the helper out in a specialisation fixes). A friend `Create_Peek(T*)` inside RefCountPtr<T> resolves only once
  RefCountPtr<T> is instantiated: declare the named local first.
* **A switch label that is not a case start changes register allocation function-wide:** a result moves from a register to the stack once a `goto` label sits anywhere but at a case start. Recognise it by a whole function's registers differing after a label was added for cross-jump placement; label forms cost more than they win, so place shared tails by statement order instead.
* **A per-case tail comes from a view local set in the switch:** `mov eax,N / push eax / call Set_View` in every case is `if (view != DEFAULT) Set_View(view); return(true);` after the switch, inside an if whose function-level exit is `return(false)`. A per-expansion `RefCountPtr` temporary with its own stack slots per case comes from a macro that calls an inline helper with `temp.Peek()`.
* **A callee's `_Tidy` inlined in ours but called in the client can be the helper's parameter type:** passing the containing object and calling its inline accessor fixed it where dead locals did not. A Route of a temporary against a named `RefCountPtr` moves every frame slot (the named one overlays a sibling block's slot): look for a named local before chasing slot order.
* **A StringClass's EH state around a call to an inline template that runs out of line (`Get_Hash_Value`) depends on definition order:** the first such function in the file keeps the state, later ones drop it. Compare the unwind tables of the file's functions before changing a body. Lever: when the client's out-of-line copy of an inline helper sits after its users in the object and every user keeps the state around the call, declare the helper first and define it after the users (a body compiled before a call lets VC6 treat the call as nothrow); the library headers (hashtemplate.h, listnode.h) carry no such gate any more: their EA text gives the client's state. It changes only the state: VC6 still inlines a body it has seen only later in the file, so a caller that inlines the helper where the client calls it has another cause.
* **A template's out-of-class (non-inline) member is compiled at the end of the TU, an in-class inline one where first referenced:** whether the body is compiled before a `new` that calls it decides whether that `new` gets an EH state. So whether a node class is a template, and the order of first references, both matter (a function with no state where the client has one, or the reverse).
* **Offset-0 conversions emit no code but can reshape a large function (2026-11-19):** derived-to-base pointer conversions at offset 0 (implicit upcasts, conversions through `void *`, `this` adjustments) and int-to-unsigned argument conversions change a large function's register allocation and tail merging as a whole; a stand-in exact with an unrelated-class cast can lose exactness once the real hierarchy is declared. Bisect with renamed scratch copies of the base classes, not by editing their declarations. A stand-in's declared virtual destructor against an implicit one changes the EH states and registers of a caller that only news it.
* **A `float *` argument to a `const Vector3 &` parameter compiles silently through a temporary:** after a retype of a parameter to `const Vector3 &` a caller that still passes a `float *` builds a temporary with 0 errors and the function is lost; grep the callers for leftover casts after the retype.
* **Where a root class is incomplete the implicit derived-to-base conversion does not compile:** a call that relied on it needs the class's definition included first or its explicit cast kept (starmap_pip.cpp, ui_buff.cpp when a root's cast was drained).
* **A `return` inside a loop (2026-11-19):** `if (!(a && b && c)) return;` puts the failure blocks after the next unconditional jump and adds a frame slot; the client's form was `bool same = (...); if (!same) return;` with `same` declared per iteration. Float locals declared once per loop iteration instead of per branch change the frame. The client's `fld [x]; fstp [x]` self-copies are `Matrix3D::Set(x, y, z, pos)` with `pos` = `Get_Translation()` of the same matrix; `Quaternion::Rotate_Vector(v, &out)` computes X, Y, Z in that order, the value form Z first.
* **Loop exits and continues (2026-12-02):** an early `break` out of a loop the source wrote as `return(0)` merges the exits; VC6 then sinks the callee-saved pushes past the early returns (a "pushes after the early returns" shape residue: look for a break that should be a return). In a long loop function, `if (!x) continue;` before the work moves frame and budget state that dead-sum sweeps cannot reach: try it before them. A form that gives the client's back edge can exclude the one that gives its registers; each gets one.
* **Flag and float shapes seen once (2026-12-02):** a dead `!X && ((v == 0) & 1)` test after `v = 1; if (X) v = 2;` gives the `jne` on the same flags plus `sete / test cl,1`; a ternary or an if/else start gives `setne / inc`. VC6 sinks a single-use float scalar into its later use even across an unused label or an empty `do {} while (0)`. Dead inline reads between an outer `if (n)` and a `while (n--)` loop do not stop it folding the loop's `!= 0` entry test.
* **A goto into `if (0) { label: }`:** a `for (int i ...)` in the skipped part leaks its scope to the enclosing block (C2362): put the skipped loop in its own block.
* **Invented container stand-ins create fake D302 devices (2026-12-04, cc1):** wlib's `LinkedList` / `ArrayList` in place of a hand-made list removed both of 0x84E260's (CordChannel Copy) devices; before marking a device, try the real wlib container.
* **Swapping a hand-written STL stand-in for the real header's inline member moves functions nobody edited:** a hashtable `begin()` that was declared out of line and is now inline changes every user's inline budget (one function 38 -> 69 residue). After such a swap re-measure every function that uses the container; no local form sends `begin()` out of line again in a function that spends the budget elsewhere.

* **Masked calls can make a wrong template-instance form look exact:** before keeping a template-argument change, check which instance the client calls (`client.py`): AvatarRObj as `RefCountPtr<CharacterViewAvatarClass>` made same-type `operator=` read `rhs.Referent` and ui_avatar_dialog 0x552FC0 exact, and the client's call to Create_NEW instance 0x53CF50 (not 0x47D2E0) is the evidence.
* **Case-blanking probe:** blank each `case` body of a big switch in turn and read the residue: the case whose blanking drops rows holds the inlined callee you are missing (LoginTaskClass::Run 0x767F50, case 17's inlined `Kill_Kernel`: `Get_Kernel()->Quit = true`, the accessor Start_Game uses). Run it on any switch residue before trying forms. In `tools/re/lab.py` it is one spec: a form per case `(case body, ';')`, `REGIONS` around the symptom. Blanking only finds code we have and the client lacks; for a register the client has and we lack (a constant in ebx), inject instead: a live use (an extern store) at one block per form; the block where it flips is where the client's missing use sits (0x769500 / 0x769680: the switch head only).
* **A hoist above the jump table needs a use of the value in the switch head:** the client sets `ebx = 1` before the jump table; only a use of 1 in the head reproduces it (0x769680 / 0x769500, 49 forms otherwise).
* **Identical case labels written apart, one store after the switch, give a callee-saved constant register across a jump table.** Symptom: the client holds a constant in a callee-saved register (`ebx`) across a jump table and the residue sits at that register. Cause: VC6 counts a value's uses before register allocation and merges identical blocks afterwards, so every case written on its own (`case a: x; break; case b: x; break;`) counts once per case and earns the register; a grouped `case a: case b:` counts once. Remedy: write each case apart with its own body and one plain flag store after the switch (Go_Back_Step 0x769680, Go_Next_Step 0x769500); a duplicated store inside the switch only mimics it.
* **Four zero-device levers for a flag test or a trailing call that the client threads or merges:** (1) a jump-threaded `bool`: `bool flag = false;` before the `switch` / `for`, set in the arms and tested once after (no `goto` / `continue`): fits where the client drops a flag test onto an existing `jmp` or keeps a `test reg,reg` across arms (0x65DE90, 0x693E70, 0x53CD60, Split_String 0x4F9D90; `if / else` over an early `return` on 0x750F70). (2) A named common argument with the full call in each `if / else if / else` arm: fits where the client hoists a trailing constant `push` ahead of the `cmp` and tail-merges the call (0x6A34E0). (3) One trailing call after the `if / else` instead of one per case: fits where `this` steals `ebp` from a loop counter because the call plus `return` is duplicated; VC6 tail-duplicates it itself (0x6D5920). (4) A named intermediate pointer plus `bool invalid = (a || b); if (invalid) return(false);`: the name shifts the register ranking and the bool stops VC6 cross-jumping the return onto an earlier `FAIL_IF` epilogue (0x5A0D00).

* **A /YX unit with a header inline out of place: permute the includes it has (spln_db, 2026-12-22).** `emitorder.py client UNIT` says how many bytes of IL must stand ahead of the body in the .pch; library headers first and the unit's own header last took spln_db from 4 bodies out to 0 of 99. Another order of the same headers needs no evidence for an include.
* **What decides inpkeys.obj's order, and what does not (0x42DB00 against 0x42DAA0 / 0x42DAD0, 2027-01-01).** The rule is emitorder.py's rule 1 in closed form: a header inline comes out behind its first user only if its offset in the .pch's IL is below the user's offset in the .cpp's IL, the two streams compared as one. `hash<string>::operator()` stood at .pch offset 0x10D45 and had to stand at 0x117F6..0x1212A: 2,737 to 5,093 bytes of IL were missing ahead of it. Proof over the 49 /YX units (2,341 functions, 952 of them header bodies): the rule misplaces 4; the nulls "every main body behind the header's" 566 and "every header body behind the main ones" 82.
  * **What supplied the bytes:** (1) SGI's own stl_function.h (less what VC6's `<functional>` has) in place of our hand-written `select1st`: its `subtractive_rng` alone is 1,459 bytes. The thunk table names `select1st` 860 times. Null: in its place none of SGI's other headers behind stl_hashtable.h (iterator, algobase, alloc, construct, tempbuf, heap, algo, uninitialized) puts the body right: 1,368 to 1,477 bytes stay missing. (2) The unit's own header ahead of `<windows.h>`, as in inpdsp.cpp and winmsg.cpp: 1,233 bytes. (3) Three one-statement ifs without braces: 39. Result: -8..2,348, 0 of 36 out. The margin is 8 bytes, so an edit to hash_map.h, kernel.h or the unit can lose it. That Westwood had the header whole is inferred.
  * **The number of symbols a header adds is a second test of its form.** With SGI's stl_construct.h and type_traits.h added as well the order fits better (-105), but the 394 symbols flip ui_registration 0x5F3770 and its unwind data and the image gets 9 bytes worse than without. Dummy symbols on top of that form: of 22 counts only 54, which makes the sum a multiple of 64, keeps all 15 watched functions. stl_function.h alone adds 130, two more than such a multiple: image 338 -> 173 bytes left, with 24 bytes of ties flipped in co.cpp (D279) and two adjustor thunks of ui_registration swapped (13). What takes the two symbols away is open. A count is easily met by leaving pieces out, so it can refuse a form, not prove one.
  * **Include order changes the content, not only the sequence:** with `<windows.h>` first, ctype.h declares the wide-character functions and wchar.h then leaves out its inline `isw*` bodies; with `<string>` first the .pch has 1,233 bytes more. Try the order before looking for a header.
  * **An index of 0x8000 or more costs 4 bytes per reference in the IL instead of 2** (C1XX's symbol index). A unit near 32,768 symbols can therefore move by a declaration without a body. inpkeys' highest is 0x79E8, 1,559 short: 1,500 declarations added move nothing, 2,000 make 19 references wide, and no number closes its window.
  * **No effect on the function order:** the length of the source path (48, 49, 64 and 100 characters, and %TEMP% of 42 and 54: 0 IL offsets moved in the four input units; control: one inline function more moves 47 of 47 bodies; what the length does move is the symbol order, below in the image traps); the number of symbols declared ahead (64 shifts: 0 of 51 bodies change).
  * **Refuted:** input.h's queue classes split into a header of their own. It closes the window, but 30 of 283 project headers taken singly do too, and EA's 2002 build speaks against it: its w32mouse.obj needs the queue class inside input.h, and a unit that parses its `new[]` emits `??_H`, which the client has in input.obj only.
* **Adjustor-thunk order: ask the build, not a probe** (ky2, 2027-01-01). `emitorder.py`, a host compile of a copy and the `/P` key-shift probe can disagree with the
  build about the order of adjustor thunks. Settle it with a VM compile of the real file in its own tree, then an exact link.
* **Removing an unused declaration can leave the key count unchanged** (ky2, 2027-01-01): if a later header declares the same class, the symbol is only created later. The
  count, and so the `.bss` order, stays; the thunk order can still move. Each distinct header file costs one symbol key, even an empty one.
* **`emitorder.compile_unit` with include folders is not thread-safe:** its temporary folder is named after the process. Run one process per variant (`xargs -P`), and search copies of a header while a `tryv2.py` job has its variant in the tree.
* **Moving a template member a wave earlier or later without touching its caller (15 synthetic programs, 2026-12-22):** earlier: any written body outside a template that names the member (unused or under `if (0)` too), or a function template whose return type is the class (`K<T> *` instead of the base pointer parses K's members before the maker's body). No effect: a typedef, an extern object, a by-value member or parameter, `sizeof`, a template body never instantiated. Later: only when no ordinary body names it, so the caller must name a shallower layer whose inlining comes out right by its structure. Three checks settled avatar_desc, tcpconn and sclient: test the callee's name one layer down (`tryname.py`; 0x4FDE10 is `hashtable::find`, not `hash_map::find`), write a loop's exits inside the loop (no `goto`: VC6 moves them behind it), use the class's own accessors. An assert whose line is out of step with the emission order stands in an inlined helper.
* **"The client's .pch has N more bytes" also means "the client's .cpp part has N fewer" (winmsg, 2026-12-22).** `emitorder.py` compares two streams as one. Before looking for a missing header body, list what our .cpp part spends ahead of the place: a type or inline defined in the .cpp that belongs in the unit's own header (winmsg: a struct's constructor, 146 bytes, moved to winmsg.h: 1 body out -> 0), and the text layout: a statement's line record takes 3 bytes of IL up to line 127 and 5 from line 128.
* **Braces around a single statement cost IL (2026-12-22):** unbraced one-statement ifs placed unknown_445740, rs_list and input with every function's bytes unchanged. They can also tip VC6's inlining (Predict, Add_Render_State_Effect_Pass keep theirs on byte evidence): verify after each.
* **Where EA published a file, compare whole functions with it before searching forms (enbassetmgr, 2026-12-22):** mutually recursive helpers look like hand-written loops and switches once VC6 has inlined them; EA's own file is also the second oracle D335 asks for an include.
* **`emitorder.py` traps (2026-12-22):** `--include DIR` does not replace a header included from its own folder or through `..\..\wwlib`, and wants the headers flat when the unit names them bare; `client` cannot read the symbol file under /Z7 or /Zi; adjustor thunks (`??_E...W`) move with unrelated edits and prove nothing; `??_H` comes out of every /YX unit whose headers hold a `new[]` of a constructed type, so its first holder in link order shows which earlier units lack such a header.
* **A float constant's COMDAT is named after the folded value (2026-12-22):** `x / 1000.0f` and `x * 0.001f` (also 100, 255, 640) give the same code and two different `__real@` symbols; `1.0f / 255.0f` folds to the literal's. A constant at another address than the client's tells which spelling is Westwood's.
* **An entry at the end of `APP_YX_EXTRA` collides with the stage-1 patch to libdefs.py:** the link then wants `--allow-stale` and shows a false loss (97.06 %). Put the file in a stretch.
* **Never start a second landing while one runs, and read the landing's last line:** the later one is refused ("moved ... while landing; nothing landed") although its log looks complete until then. A bring-over killed by a shell timeout keeps its VM leases (`pool.py release --agent importer-PID` once the PID is gone).
* **Header inlines emitted after all the unit's plain functions mean a precompiled header, not a source order.** Symptom: the client's header-inline COMDATs (`??_G`, in-class bodies) stand behind the unit's last plain function while no source reordering of ours gets them there. Measured rules (`tools/vc6/pchorder.py`): a unit uses an existing `.pch` only if its leading lines start with that PCH's lines, else it writes its own; with no PCH the inlines stand after their first user; a PCH user keeps them in place with a few late; a PCH-creating unit's inline bodies lag, by the inline body code mass (not the inline count; names and templates add nothing) ahead of the lagging class's own definition. Check a unit with `tools/re/fnorder.py` (functions out of the client's order) against `/YX` objects before moving code around; forcing `/YX` on a whole project is wrong where units disagree (px, landdmap), so it is a per-project option only, never a per-unit switch for a pair. Example: the input and render stretches fit `/YX`, the audio and display ones do not. A /YX creator's lag of the PCH's header inlines flushes at the first later `#include` that parses new headers; compiler-generated members (`??_E`, implicit destructors) and template members never lag, except an implicit special member generated inside a `.pch` header inline, which gets the lag too (it comes out last, behind the ctype `$E`); one generated in the .cpp follows its first user.
* **A short leading PCH keeps the plain order yet can flip a tie or change a function's code.** A PCH made from one or two leading headers leaves the order of every unit as it was, so the order does not show whether the client's project had `/YX`; it can still change the code of one function (a target flipped out with a lone `permstr.h` as the PCH). `keyshift.py` / `keymap.py` compile preprocessed text and cannot show a PCH's effect.
* **/YX header order and weights:** an inline the client places right after a particular function (mid-file in the client, last in our /YX object) is fixed by header order in the PCH or by a header outside it, not by key shifts (landdmap: `<d3dx8.h>` first). A lag is measured as header weight in pad equivalents placed before the lagging class's definition (`pchorder.py variants`); one out-of-order set cannot tell under- from overshoot, so a fit that needs an include the unit never uses (wwprofile.h, vector4.h) is a count-fit, no evidence.
* **Checking a /YX include change:** run `pchorder.py project --mode cur` and `--mode alpha` before landing: a unit whose first include lines equal an earlier-compiled unit's reuses that `.pch` (no lag), so a form that fits in variants or link-order runs can fail in the full build. Pads of a variant go in a temporary header (written inline in the `.cpp` they end the /YX region); an inline the client places at the end of a /YX unit can be an identical-code-folded empty function whose name belongs to another empty inline. `pchorder.py` runs on the host (`ENB_VC6_HOSTS=local`) (2026-12-13, IM4).
* **`tools/vc6/lagmodel.py` models the creator lag and the template-wave order (2026-12-13, IM7; D246 call C14):** 13 rules checked on VC6 (9 tests): a /YX creator has two mass streams, a header inline lands after max(its first use, the main-side mass passing its header mass), `??_G` at its class's end, template rounds by instantiation order; `sweep` / `weigh` / `reorder` / `order` run it on real units. `pchorder.py`'s pad weights were fitted on rs_list only: take a unit's range from `lagmodel.py sweep`. The rs_proj_sup include move is not landed (it leaves an `??_E` thunk out of order: rule 8). To find where each template's first completion falls, run `cl /E` with the unit's own flags (`lagmodel.py`'s `unit_flags`) and read the expansion order. A hand-made `/YX` chain test must use the unit's real flags in one `cl` invocation.
* **COMDAT emission rules (what puts a function before or after another in the object):** (1) emission goes in waves: a constructor, then `??_G`, `??1`, then the small virtuals; a destructor and virtuals defined out of class stand behind the constructor, in-class ones emit in declaration order before `??_G` at vtable emission (moving trivial virtual getters out of `.cpp` into the class body puts them before `??_G` as in `unknown_4dfbf0`/`map_pip`/`target_find`/`unknown_6b6050`/`unknown_70e2e0`, whereas moving virtual inlines below `.h`'s `Get_Debug_String` or into `.cpp` puts them after `??_G`/`~dtor` as in `VirtualPacketClass` / `unknown_51c800`); (2) class declaration order across a header decides the order of its in-class bodies (moving a class up moves its functions); (3) in class or out of class is a placement the client's order shows: a body that stands with its class's group is in class, one among the file's plain functions is out of class; (4) template classes' members and `std::pair` members sit among the std instances behind the file's last plain function (a template's `??_G` / `??1` come with its constructor's wave; an out-of-class template member still inlines but its callees come a wave later; a function among the template instances that is plain in ours is a template: a function template, a class-template static, or `std::queue`'s implicit members); (5) a class local to a `.cpp` has its in-class bodies behind a later factory although its asserts stand above; (6) an early `insert` / `erase` is `push_back` / `clear()` instantiating in place; (7) a template wave holds what the unit's plain functions reference, the next one what those reference; inside a wave the instances follow the order their classes were completed (header and member order, the members defined in the class before those defined after it), not first use, so the wave shows the spelling behind identical bytes: `size()` a wave late is `empty()`, `insert` a wave late is `push_back`, `_Inc` a wave early is `++it`, late MemberCallback members are `SignalMap::connect`'s template; plain header inlines follow header and class order too (try include and class order before /YX); (8) `??_E` adjustor thunks come at an object's end in class declaration order until enough text before or between the class bodies rotates them irregularly (not the key count mod 64): there is no source form but the original header text, and the order changes with the build context (the same header gave the client's order in one verify and several thunks out in another), so never land an include move or a reorder for it. Read the client's order (`fnorder.py`, `vtables.py`) before touching a pad: a function in the wrong wave adds or drops keys. Member-destructor order: an out-of-class inline destructor defined after the struct that contains it as a member is emitted behind the implicit destructors; defined before that struct, in-class or implicit, it comes first.
* **COMDAT emission rules, more (1):** `it++` emits `operator++(int)` in wave 1 even inlined, `++it` moves it a wave later; a direct template member call (`it._Inc()`, `insert(P, n, x)`) emits in wave 1 even when inlined, the client's wave-2 placement needs the layered spelling (`++it`, `push_back`); container calls (`clear`, `push_back`, `os << string`) move `erase` / `insert` / `operator<<` a wave later than `erase(begin, end)` / `insert(end, 1, x)` / `c_str()`. A static member's instances emit where it is declared in its class, not where it is defined. An implicit special member is created at first use (after every class already complete), a user-declared one with its class: the order shows which; one used by a header's inline body is defined where that body is parsed (include order decides it), and a user-declared empty destructor of a local helper class template emits ahead of the other template destructors.
* **COMDAT emission rules, more (2):** a base's `??_G` (and destructor) is emitted in the wave of the first function that stores the base vtable; EH unwinds pull a base destructor into the constructor's wave; `/Ob`, `/Gy`, `/O1` do not shift waves. An inline defined out of class after its first out-of-line use is emitted where its definition is parsed; an unused static inline helper in a `.cpp` still instantiates its templates and fixes their wave; unexpanded inlines that template instances call emit in definition order. Inside a template wave class-template instances follow class-completion order (include order moves them), function templates (`Create_NEW`) do not; `RefCountPtr<T>` groups emit in the order each is first used as a complete member along the include sequence. A function-template instance mangles like a plain function (rule 4 needs no name or caller change); the client's `??_G` of user-written virtual classes often stands one wave after their virtual bodies.
* **An unused in-class copy constructor in a /YX creator's header moves its class's `??_G` (2026-12-13, IM5, RenderStateTrackerClass, InputDispatcherClass):** it emits no bytes, yet its declaration there puts `??_G` (0x4633E0 after Class_ID) and `~hash_map` (0x42B340, last) at the client's positions: +11,720 and +6,126 masked bytes (rs_track, inpdsp).
* **An adapter (`std::queue`) moves a container's destructor to its first user (2026-12-13, IM5):** the emote and sound channel queues as `std::queue` put the destructors at the client's 0x7E6570 and 0x75AB70 (+4,538, +2,245 masked bytes; queue-only use).
* **A search accessor added to a header shifts keys everywhere the header goes:** a trial accessor that fixes one function can flip a target elsewhere (or break another site of the same file), so a `trybatch` hit with accessors in headers is a lead until a verify on clean headers confirms it; an accessor added must be verified at its own call site, and one used at all sites of a read can break functions that stay exact with the plain read.
* **A header edit's reported app-wide loss needs a clean re-measure:** before acting on it, re-measure in a clean worktree and separate the key count (`keyshift.py shift FILE 0:N` on the base, about 2 min) from inline budget; the losses are often neither (see the `__LINE__` shift in 3.1.1).
* **An uncalled member the client inlines is not fixed by the `inline` keyword (2026-12-11):** the client has no out-of-line copy of it, ours keeps one and `inline` drops the client's copy of a neighbour instead; the lever is a body under the auto-inline limit, the call-heavy part moved into a file-static helper. A call can also move the host's own inline budget either way (a cheaper host inlines `begin()` or a string copy the client calls; a smaller callee helps only when the callee itself is over the limit), and a helper called at two sites inside an inlined callee can cost the outer host its inline: judge a new call by the host's whole function, not the call site.
* **An inline helper whose read sat inside an argument list (2026-12-11):** read into a local first, then call. Removing an inline layer can keep every pair yet worsen a not-exact caller: compare `appfile.py match` lengths before and after.
* **Byte-identical uncalled twins get the same hosts; a shared FAIL_IF prefix makes chance device matches (2026-12-11):** two uncalled functions with equal bytes are called from the same place, and a device whose text matches only through a common FAIL_IF prefix is chance: check the function's own `__LINE__` values in the host before taking it.
* **The D302 preflight misses `Client->As_X();` (2026-12-11):** it flags a bare `Get_X();` statement but not a dead call through a member pointer; read those by hand.
* **trybatch header forms compile against the tree's copy when another header includes that header first (2026-12-12, FC2):** a form of fontsys.h (Change_Color copying TargetColor member by member) measured in a trybatch while galaxy_map_render.h pulled in the tree's fontsys.h first showed the old header's bytes. Test a header form in the tree itself (a scratch edit and one app build: `.work/fc2/cc_forms.py`), not through trybatch / lab.py, before keeping it.
* **VC6 merges a `jne` / `jmp` exit with another `jne` / `jmp` exit, but not with a `jne` that falls through (2026-12-12, FA2, Visit_Binary):** an exit written so its test falls through stays a separate epilogue; whether the compiler tail-duplicates the epilogue into one failure return and merges the other exits into it did not change with 157 source forms (CX1). The exact Build 0x4CF580 duplicates epilogues with four saved registers, so register count alone does not explain it (CX1).
* **Braces and statement forms that move an inline step (2026-12-12):** braces `{ stmt; }` on the single-statement arms of an `if` / `else` create block scopes that perturb the inline thresholds (FC3, cordcon handlePacket 0x851AE0: braced res 57, brace-less res 0); `else { return true; }` inside `while (true)` plus a trailing `return true;` keeps `??_GCordMessage(0)` out of line; unbracing single-statement `if`s in a helper inlined many times lowers the AST cost (FB3, 0x5F8560 / 0x5F89F0: 318 -> 137). Expanding `Next_Valid()` into `next = node->Next(); if (next != NULL && next->Is_Valid())` gives identical loop-tail code and one more post-site inline unit (FC1, 0x487660); `DEG_TO_RADF(x)` on both pitch and yaw supplies the `(float)` pre-schedule instruction that lands `push eax` at the client's boundary (FC1, 0x796920).
* **A discarded real call and member-wise copies are the client's, not devices (2026-12-12, FC2, 0x7AD090):** the client's `Peek_RObj()` call at 0x7AD0B3 is a local, the line is reached through `Get_Line()` and the scene through `line->Peek_Scene()`, and `FontSys::Change_Color` copies TargetColor member by member: all three were needed.
* **A call missing from one branch of a switch case can be a cross-jump of calls hoisted out of both branches (2026-12-12, cg-pkt2, 0x73B150):** the client made 21 snprintf calls and ours made 20 because case 4's if and else shared two leading calls (Unknown_74D990, Unknown_750F70), so VC6 merged the `if` branch's snprintf into the `else`. Writing both calls in both branches brought the 21st call back. Duplicating only the first of them tipped `xor ebx, ebx` and cost 639-1080 residue. `callgraph.py` shows the symptom as a `missing` row with a count one short.



### 3.2 Templates and STL

* **VC6's `vector::clear()` is an extra inline layer over `erase(begin(), end())`** (cordcon Reset 0x84E770):
  it changes which `_Destroy` / `??_G(0)` calls stay out of line. Making a callee exact can inline a shared
  template everywhere and lose its pair: check pairs_cmp, and win it back by fixing a client caller.
* **Pointer/POD instances count only in D54's ambiguous column.** `VectorClass<T *>` members, `??_G` of empty
  bases: same bytes for every `T`, 30-140 client copies, objmatch lists 5 (uncap `[:5]` for all: D19's
  0x997EA0..0x9981A0). Don't rebuild them for pairs. D54 ignores `__FILE__`'s directory; copies differing by
  EH handlers, `_Nil` statics or vtables don't count.
* **Explicit instantiation.** Not a constructor alone (C2909), not after `extern template` (C2949):
  specialise, static members before the constructor (C2908). Only `extern template` (C4231) stops VC6 inlining
  a template member.
* **Template virtuals compile on instantiation** (a `DeltaTemplateClass` virtual compiled `Set_Value` for
  money: `MoneyClass` needed `operator!=`).
* **`std::string s(x); v.push_back(s);` isn't `v.push_back(std::string(x))`:** use the local.
* **VC6 C1001 deducing `T` from `hash_map<std::string, T*>&`:** template the helper on all of hash_map's
  parameters, or on the whole map (`template<class M> void f(M &)`); `T::iterator` in the signature also ICEs.
  VC6 has no `snprintf` (use `_snprintf`): the miss shows only as "1 errors" in verify's summary line and
  gains nothing. A VC6 `std::list` member at +0x10 puts its allocator byte there, head +0x14, size +0x18. The same ICE hits `HashListClass<T *>` deduced in a template helper: write all three parameters, `template<class T, class U, int N> f(HashListClass<T,U,N>&)`.
* **A hash_map loop's iterator declared in the `for` header** (fontdatabase 0x6C4F50): VC6 makes it
  `begin()`'s return slot and keeps its node in memory. The client declares it before the loop and assigns it
  in the `for` (`iterator it; for (it = T.begin(); ...)`); a const_iterator copy puts the table pointer in a
  register instead. Write the not-found test first (sbase_info.cpp). A map's key member in its owner must
  have the map's exact key type.
* **A template's instance order in the client is its source shape** (data_binder.h's accessors, co_data.cpp):
  the order the instances are emitted in tells the order the source defines and uses them; changing the
  emission order changes EH stores and registers; a function defined later in the file is inlined into the
  earlier ones; an explicit and an implicit `std::string` conversion are different forms.
* **Two classes whose functions differ in one argument type are one template instantiated in that file**
  (ui_inv.cpp's UIInvStripOfClass<MODEL>): explicitly instantiate its constructor at the file's end (17
  functions exact, all on the first form).
* **A hash_map value whose destructor the client never runs** (operator[] 0x71D4D0 leaves its pair temporary
  alive, 0x7198B0 frees nodes bare): give the value class a private, empty, inline destructor and make the
  `std::hash_map<K, V>` its friend (a private destructor alone is C2248 in operator[]). It also frees
  operator[]'s inline budget, sending the hashtable copy constructor out of line as the client has it. The client's
  out-of-line `resize` / `_M_new_node` under an operator[] site (sclient 0x74C3B0: call 0x759660, call 0x759030) come from two dead
  `size()` reads after the site (marked `// (dead, D130)`), which take operator[]'s nested budget (B97, 2026-11-15).
* **sgistl's `__STL_TRY` is empty** (B97, 2026-11-15): it emits no try / catch, so an STL function's source shape says nothing
  about the client's frame there.
* **SGI hash_map and vector inlining.** Leave hash_map members the source default-constructs as they are (100
  buckets already): writing `Systems(100)` moves `_M_initialize_buckets` inline into another member. Partial
  inlining depends on the iterator type: a member declared `const_iterator` (begin()'s iterator converted)
  reproduced begin() out of line and size() called; an extra inline helper layer around begin() also pushes
  size() out of line, forwarding-only wrappers change nothing. `vector::resize(0)` shows as an out-of-line
  size(), `test; jbe`, then `erase(begin, end)` after a zero store.
* **A file-local explicit specialisation reaches the client's form where a header change cannot:** when an out-of-line `hash_map()` calls `reserve`'s `size()` where the client inlines it, a file-local `template<> inline` specialisation of that type's `hashtable(n, hf, eql)` constructor written flat gives the client's form; a cheaper allocator or `#pragma inline_depth` does nothing. Keep it in the .cpp (a shared header macro is not the client's source).
* **A file-local specialisation can disturb a fragile neighbour's register order by its position:** declare it early and define it at the end of the file (VC6 instantiates at the TU's end).
* **The client's hashtable is SGI 3.3's node allocation:** SGI 3.0 and 3.3 differ in code only there, and the client takes 3.3's `_M_get_node` layering; 3.0's one-layer node `allocate` loses exact functions.
* **VC6 mangles a function template as `?Name@@...`, not `??$Name@@...`:** a COMDAT name that lacks `??$` is
  not evidence against a template: compare against the client's symbol by the plain `?Name@@` form before
  concluding the function is not a template instance. The name leaves out the template arguments: one function template whose
  argument appears in neither its parameters nor its return type (`T *safe_cast(DeltaItem *)`, `Find<T>(root, name)`) has one
  decorated name for every instantiation, so one body serves all of them in a unit, and a relocation-masked exact pair can hide the
  wrong type's cast: compare the type-id each call pushes, not only the pair. A direct `Find<T>` call from plain code also instantiates `safe_cast<T>` early: its type-ID numbering moves into an earlier separate `$E` and `safe_cast<T>` lays out before the ctype guard (`trybatch --file-check` shows a lost `$E` plus a gained one); check where `safe_cast<T>` sits relative to the ctype guard before accepting a form that removes a template level.
* **Identical template instances in one object's range need caller-evidence names;** `Create_Peek` binds after
  `RefCountPtr<T>` instantiates.
* **A `reverse_iterator` against a `const_reverse_iterator` in one compare is C2678 in VC6's STL:** declare both ends with the same type.
* **An out-of-line copy among an object's template instances is a template instance:** a client function placed in the COMDAT tail beside the file's template instances (0x514B00, `operator+` among mainview's) is a member template of the class (duration.h inside `__DURATION_SUM`), not a free helper: write it as the template, then confirm by the thunk order. `python tools/re/templfind.py scan` lists such candidates (COMDAT-tail marker; thunk-confirmed hit: `Create_Get` is `Create_NEW` of a `RefCountPtr`).
* **VC6 C2244 on an out-of-class template member that takes `LIST::iterator`:** typedef the iterator in the class and take that name in the parameter.
* **A const `hash_map::find` the client shares between callers: bind the result to a const iterator reference (2026-12-12, FO2, Load_Options 0x7F84F0):** the client's thunk 0x40FE11 is `hashtable::find const` and all three callers (Load_Options, Get_String 0x7F9700, Get_Default_String 0x7F9970) call 0x7FD890; a non-const lookup emits a second out-of-line find (+208 bytes in option.obj, one thunk too many and the code start at 0x429640 instead of 0x429630). Result locals lost five helper copies; iterator and entry references worked, and the six D302 dead reads went with it.
* **A template the client calls out of line, and ours inlines, can need an explicit instantiation in the unit (2026-12-12, cg-expr, Visit_Binary 0x4CB260 / 0x4CFB00):** callgraph.py showed 0x4CFB00 calling ExprMathEvalClass<int>'s ctor (0x4CD9E0) and RefCountPtr's dtor (0x4CC6B0) out of line where ours inlined them. Early returns plus `template class ...;` in each translation unit made both visitors byte-exact. Check the instantiation's COMDATs against the thunk order before landing, since an explicit instantiation emits every member.


### 3.3 E&B app code

#### 3.3.1 Read first

* **Asserts sit on the client's lines (D25):** the `__LINE__` rule is 3.1.1; in app files keep every change
  line-neutral per file (`git diff --numstat` net 0 for a retype or splice). To add code above a logged line,
  remove as many blank lines from the same function's stretch (pad inside a function, not only before it;
  `.work/milestones/a3/relines.py`); a new `#include` or forward declaration replaces a blank line (or goes
  inside a declaration: `class X *`); a removed class block or NOT EXACT line becomes blank or `// 0xADDR`
  lines. Log calls are pinned like asserts: E&B's INFMSG pushes `__LINE__` as an immediate before the " "
  string 0xB6E948 (cordcon, cordmgr). `appfile.py match` markers replace lines, never add them.
* **`__FILE__`: §2.1;** header strings stay as they are until D283's item lands. A `__FILE__` that differs only in case
  (`app\Client\`) differs in the string, not the bytes.
* **Assert text is evidence of the source:** a FAIL_IF's text is `#expr`, so a helper that matches the bytes
  but changes the condition's tokens changes the client's string (don't keep it); names can be reversed
  (`readbytes == bytes` is `cmp ebp, eax`, the wanted size in `readbytes`); FAIL_IFs sharing a string share a
  variable name; consecutive assert lines with a store between them go on one line (`X = ...; G_ASSERT(X);`);
  an assert one line low shows as a cast-text difference. A FAIL_IF on `!iface_ptr` over a RefCountPtr
  parameter, cached in a register afterwards, is a raw local `InterfaceClass *iface_ptr = iface.Peek();` on
  the assert's own line.
* **Where a function's source ends:** a neighbour's FAIL_IF / G_ASSERT line bounds it (a function had to end
  before the next one's line 4804); the blank run before a file's notes can hold a later function's asserts
  (`appfile.py show`); one `__FILE__` window can mix two files (`.work/h8/layout.py` places each `#line N`
  from a draft). An inlined FAIL_IF can carry another file's `__FILE__` (co.cpp's line inside client.cpp's
  0x7283B0): explain.py calls it relocation, and no source of the compiled file can produce it. At a file
  boundary check the `__FILE__` the function pushes before trusting asserts.txt (3.6).
* **Object boundaries (placement evidence):** objects link in name order, so a boundary bounds the file name.
  Ends of objects: a guarded `atexit` static initialiser in mid-range; every object including `<string>` ends
  with the 32-byte guarded `std::ctype<unsigned short>::id` initialiser (guard 0xC416FC; scan raw bytes for
  `8A 0D FC 16 C4 00 B0 01 84 C8 75 08`, it is not always a verified start; pairing questions: 3.4), so code
  placed after a file's guarded `<string>` static lands in the next object. A PermStringInitClass static opens
  an object, it does not end the previous one (a header static's `$E` that is exact in the previous object can belong to the next); a file's own guarded static initialiser can also sit at the START of its object (proj_man.cpp's cos initialiser 0x491660), and a queue row's range can run past a guard: scan for the guard bytes before trusting a row's end. A static function stored by address with no incremental thunk
  marks a file-local function and a boundary.
* **What is not placement evidence:** out-of-line copies of inlines (VC6 puts them among the file's own
  functions), a static's place in .text, shared string or float literals (merged across objects; the object
  linked first holds them), and a header static's `_$E` copy: the guarded `<string>` initialiser has 533
  copies and one inside a file's window is often the neighbour's; the client's CRT initialiser table
  (.CRT$XCU, 0xB6427C-0xB6E59C) lists them in link order: check it before trusting a range credit (P-IR3-1).
  An object's client range never comes from the ledger's `in_tree` (it holds COMDAT copies elsewhere): use the
  object's own non-COMDAT / NODUPLICATES exact functions. A COMDAT placed after file F's last function puts
  every lower caller in F's object; one placed inside a window can belong to code the linker dropped
  (0x42C330).
* **Where an uncalled out-of-line copy comes from:** an unreferenced function with incremental-link thunks is
  a non-inline .cpp function; an uncalled run of a class's inline members (ctor, copy ctor, operator=) whose
  thunks are never called comes from non-inline .cpp definitions that same-file callers still inline; an
  uncalled inline member (operator== used through a vector) gets its client copy only from an out-of-line
  definition; an out-of-line function with no callers right after a FAIL_IF handler, or a member that never
  uses `this` (ret 4), is what earlier functions in the file inline. A lone `ret` is that case, not a COMDAT fold; declcensus misses template definitions in headers, so its owner for such a row is wrong.
* **Definition order in a file:** a shared epilogue or a function's form can be file state: write the
  functions before it first (two went exact unchanged). A static helper whose asserts sit after a big caller
  can still be defined before it (the client emits it after either way); a static helper called directly sits
  right after its caller. Adding functions changes earlier functions' inlining: re-run every marker of the
  file (3.1.1).
* **A declaration that mangles differently from the definition links to a do-nothing gen stand-in:** a free
  `Unknown_<ADDR>` declaration, a caller's local stand-in class, a `struct` / `class` mismatch (PAU vs PAV), a
  `const Vector3 &` where the definition has `float *`, a `void` / `bool` return mismatch, or an `extern
  Unknown_...` global standing for a library static (WW3D::OverbrightModifyOnLoad; 0xBFAEE0 is
  `WW3DAssetManager::Get_Instance()`) all compile and link silently, and the call does nothing or returns 0
  (Do_Frame's free Unknown_65F780 was GadgetClass::Process_Input: no click reached any gadget). Recognise:
  stubs.log `gen` lines (in the POC's in-world run) whose `client.py name ADDR` exists in the tree;
  explain.py's "relocation: unresolved ... a different declaration?". Fix: call the real name and include its
  header (a new include: D25 above and the pads in 3.4; when an include costs a pair, declare locally). Grep
  the callers' declarations before writing a "missing" function. A phantom class (a file-local class declared
  only to call one member of a real class through a cast of a singleton accessor) is the same: the code is
  byte-exact and the window does nothing; grep for such casts.
* **Renames and retypes break other files:** grep `->Member` across app/ (and the run branch's head) before
  renaming a member or replacing a char-array stand-in (`->Unknown0..\[0x`); a by-value parameter added to a
  shared header needs a forward declaration. One compile error drops every pair of that file (C2039, C2059
  from a `#define` in another header against an enum, C2259, C2440 in ref_ptr.h, C1083), and pairs_cmp shows
  only a mass "lost outright": any error in verify's summary is a stop; it names no file, so compile the one
  file (3.4).
* **Check Renegade's Commando / wwphys for E&B debug code before rebuilding it by hand:** a profile display
  matched console.cpp byte for byte (0x510440); the sea tint is phys.cpp's `#if 0` quad (0x510D40).
* **The symbol pads (SYMBOL_PAD, SEND_SYMBOL_PAD) are gone (D279, D294):** source comments and tools that cite
  "workflow.md 3.3" for the pad rule mean 3.4's two pad bullets (co.cpp's aux pad: `auxpad.py`; the send pad: `sendpad.py`),
  now history: nobody sets or sweeps a pad.

#### 3.3.2 Look up

**Declarations and headers**

* **A .cpp with asserts cannot gain an include line** (`__LINE__` moves every assert after it): when a unit needs
  one more header, include it from a header the unit already includes (a combo header such as aux_group_ship.h, or a
  trailing include at the end of the family header), or swap it onto the line of an include the unit no longer
  needs. Check `git diff --numstat` shows equal added / removed counts in the .cpp.

* **Create_Peek / Create_Get bind to whichever RefCountPtr<X> is already instantiated** (VC6 injects the
  friends only on instantiation): until `RefCountPtr<T>` exists in the object, `Create_Peek(T *)` resolves to
  the base's or `RefCountClass *` overload (C2440 in ref_ptr.h(249), naming another class than the caller) or
  the COMDAT goes missing. Instantiate first: a named `RefCountPtr<T>` local, or `enum { X =
  sizeof(RefCountPtr<T>) };` (no code). A RefCountPtr<InterfaceClass> passed to InterfaceSortClass's
  constructor gives the same C2440: pass `.Peek()`.
* **`RefCountPtr<T> x = Create_Peek(p)` of the same type is elided:** the client's copy and release want
  `RefCountPtr<T> x = RefCountPtr<T>(Create_Peek(p))`; a factory's RefCountPtr result passed on to the next call wants a named local (the nested call came out 4 bytes short).
* **`Create_Get(x->Peek_*())` drops a reference that was never added (2026-11-16, LV):** a delayed crash: a sub-object is
  freed while its HLod still holds it, EIP in a junk vtable slot. Use `Create_Peek` for a peeked pointer (the client's
  0x497300 is Create_Peek byte for byte).
* **An inline empty virtual in a base header is emitted by every file that makes a derived class's table:** a per-file
  view that declares it out of line hides those pairs. A base whose constructor the client calls out of line belongs in its own .cpp.
* **RefCountPtr<T> needs T complete:** an inline constructor with RefCountPtr<T> members in a shared header
  fails (C2027 in ref_ptr.h) in every includer where T is incomplete (an inline constructor moved into a shared header's class body does it too: VC6 compiles the body for EH cleanup; trybatch's single-file check passes it, only a full verify shows it): define it in the one .cpp that uses it,
  or include T's header (camera.h for RefCountPtr<CameraClass>). A function-local static `RefCountPtr<T>` (a
  lookup's null return) makes its atexit destructor inline Release_Ref: an empty shell class deriving from the
  base works where a forward declaration fails; such lookups match as `if (it == Map.end()) return null;
  return (*it).second;`.
* **A member name hides a library type or base member:** `Node` hides wwlib's `Node<T>` (write `::Node<>`),
  `Surface` hides `::Surface`, and a window's own `View` shadows InterfaceClass::View at +0x48 (the client
  reads `[ebp+0x48]` where ours read the derived member).
* **A `//` comment between two declarations a macro joins swallows the second.**
* **A class moved from several .cpp files into a shared header (2026-11-19):** remove every local copy (grep the class name across app/ first); a file still declaring its own stops compiling and loses all its pairs in the verify.
* **`#include <string>` in a widely included app header changes code in every includer** (message.h cost
  message_server.cpp's 0x4BCB50 outright): give such a declaration its own small header. A declaration moved
  into a header shows in names-review as an "untagged neutral name" at its first use.
* **A minimal local class with the real class name** (UIGuildClass : ChatPanelUIBase) makes a call link to the
  real member, line-neutral, while the real class has no header; replace it with the header when one exists.
  Before adding a class to sclient.h, grep the app .cpp files for a local definition (sclient.cpp defines
  PDAInterfaceClass itself). To rebase an interim class in sclient.h on a later base, move it to its own
  header included on a blank line after the base.

* **A member that ignores `this` looks like a static function in the disassembly** (item_info.cpp): check that
  its callers pass `this` in ecx before declaring it static.
* **A member rename must grep the derived classes' files too** (ChatPanelUIBase): a derived class in another
  file keeps using the old name and fails there, not in the file you built. The same holds for files landed on the
  run branch after yours was cut: after the rebase they show as N lost outright (their compile fails): grep the
  rebased tree for the old names. `udpreplay` compiles files (effect_description.cpp, item_effect.cpp) that neither
  verify's app build nor the link gate's two programs reach.
* **A static counter or id seed starts at the client's `.data` value, not 0 (2026-11-14, O19c):** symptom: the real
  combos' row gadget ids equalled key codes (Y 0x59, U 0x55), so 0x6871D0 registered them as key records and the key
  picked a combo item (the POC's e2e pda_pages scenario failed after O19 landed its real combos). Cause: the gadget id
  counter 0xB8C9E0 starts at 0x8000 in client.exe's `.data`, ours at 0. Remedy: `static int Unknown_B8C9E0 = 0x8000;`
  (gadget.cpp). Read the initial value of every static counter / seed from the client's data section when you write it.
* **Initialised data precedes an object's literals in `.data`:** a file-scope initialised table or constant defined late in a .cpp still sits ahead of the object's string and float literals, so moving a definition changes the literals' addresses (unknown_490900's two `1.0f` stay at the file's top); a local static of an inline function goes to `<common>`, and a nameless static loses the D188 short credit. VC6 keeps unreferenced file statics; an object's plain `.data` stands in front of its string-literal COMDATs whatever the source order, and the literals of initialisers come out reversed (later initialisers first). A file-scope object's `$E` initialiser is emitted where the object is defined, and its literal follows in `.data`. VC6 emits a file's tables and their literals before any literal of its code: a client table whose literals stand after that file's code literals belongs to a second object, so split the file (2026-12-10, OP2: faction's FormationState converters).

**Classes, vtables and layout**

* **Declare every override the client's vtable has:** once a constructor is exact, D188 ties the vtable to the
  client's, and an override the class doesn't declare gives the base's inline virtual two addresses: it is
  lost in every file (a stand-in base included); if unrelated files lose short pairs, run `vtables.py --seed
  C=ADDR --list` on the new object. A base virtual whose signature differs from a subclass's same-named one
  adds a slot and shifts the later ones (grep the subclasses first); an override with another parameter list
  leaves the class abstract (C2259); in a class with two bases an override cannot share a name with a slot of
  another return type in the other base. A qualified `Base::operator =` gives the unchecked this-adjust where
  a cast adds a null test.
* **Read slot numbers from the compiled object, not by counting `virtual` lines:** RenderObjClass 0x180 /
  0x184 are Is_Hidden / Set_Hidden; RefCountClass has two virtuals here, so a derived class's first slot is
  +0x08; ViewClass +0x18 stays `int` (a bool base opened a new slot); overloads' slot order is reversed (a
  forwarder at +0x88 is Remove_Sub_Objects_From_Bone's `const char *` overload); name overloaded virtuals
  differently (Get_Text_Width / Get_Char_Width) to keep MSVC from grouping them.
* **A renamed vtable slot:** an inline compatibility wrapper makes callers inline it instead of the client's
  `call dword ptr [eax + slot]`: change the callers. Retyping a base's `void Unknown_XX()` virtuals gives
  C2555 in every stand-in subclass that redeclares placeholders: grep descendants first
  (`.work/gc/derived.py`). `tools/re/slotrename.py` renames a slot and its uses across the classes; a use it cannot
  type stays marked UNRESOLVED (finish by hand); mind CRLF files.
* **slotrename's misses and thunk-order rename pitfalls (run 2026-11-28, R5 / R6):** it also misses calls through
  template members (`UIInvStripOfClass<T>`), StarbaseInterface members, file-local stub classes and typed locals
  (`CurrentView->Unknown_14`): only the compiler finds them, and a compile error shows as hundreds of lost pairs in
  many files, with only the first 50 errors in `compile_errors` of docs/data/imports/app/library.json: read that
  field first. Renaming an empty inline virtual loses its 1-byte stub pair unless a `symbols_named.json` `replaces`
  row goes in with the rename (`symbols.py --apply-named` before the verify); a not-exact function's new name also
  needs a `replaces` row, or sigaudit reads symbols.json's old one. Flipping a virtual to protected breaks
  free-function callers (a friend line on the same declaration keeps lines and bytes). A tag script must work on the
  lines that held the old name, not match the new name over whole files (it tags other classes' Hide / Shutdown).
  A friend we added ourselves is no exception to D290 (b)'s access check.
  Also (2026-11-30, BB2 / BB3): its object_type misreads `x[i]->m` with an operator[], `T name(args)` locals and array index variables, and it cannot type typedef'd template members or `Tmpl<T>::` definitions. A slot rename needs a verify with 0 errors, not only the dry run's UNRESOLVED list: calls through `UIInvStripOfClass<T>` members, sbaseview's +0x17C / +0x180, view.cpp's interface list and `FormationButtons[0]->` (a ButtonGadgetClass element) were missed with nothing listed; a miss shows as app compile errors and hundreds of lost pairs.
* **Mass renames by tools/re/agreeapply.py (2026-11-30):** one batch runner per worktree (two share the batch state); the asserts come in many macro spellings, so a name used in an assert expression is parked, not renamed; a library's friend declaration ties a class name to that library (never renamed from app/); the `Clienttest_*` stand-ins rename in step with their classes (only the link finds a missed one).
* **Client-style virtual calls on members:** a call through the object's own class (reference included) is
  devirtualised; cast to the base class reference (`((DeltaClass &)EndTime)`, `((VectorClass<T>
  &)Entries).Clear()`).
* **Pure-virtual placeholders** for not-yet-rebuilt slots of a base no program instantiates are an accepted
  interim (0x7251C0): they must become real before a program instantiates a derived class.
* **Layout clues from a NOT EXACT function:** a wrong `push <size>` before the call to 0x4E9CB0 (`new`) means
  the class's layout is wrong; a raw-pointer member where the client's is a RefCountPtr (read through Peek)
  costs registers.

**Stand-in classes in app sources (link and POC stand-ins: 3.7)**

* **A stand-in class must have the real size and slots:** one used with `new` needs the client's size (a 0xE0
  stand-in whose real ctor wrote 0xF4 crashed later), and a local partial base can hide a smaller real class
  (real GadgetClass 0x30, a local one 0x50: pad the subclasses when moving to the real header); a local
  stand-in for another file's class overrides the base's pure virtuals (C2259). A stand-in's ctor / dtor
  defined in the same file, even last with `auto_inline(off)`, inlines into exact callers or breaks `$E`
  tie-breaks: put it in a separate file. Renaming a stand-in to the client's class name links the real calls
  without the real header; a stand-in class name keeps the real functions as gens. When the first assert sits
  on a low line, stand-ins must fit above it: one line each. Before moving a ui_* file onto a real class
  header, check that it doesn't declare its own stand-in of a base (ui_group / ui_manu's GadgetClass: C2011 /
  C2555).

**Library types in app code**

* **Releasing a RefCountPtr:** a hand-written `if (p) p->Release_Ref(); p = NULL;` schedules the store after
  the next load where the client's `RefCountPtr = NULL` stores first (on a raw member, cast it to
  `RefCountPtr<T> &`); the client's doubled test is `if (p) { p = NULL; }`; a `je` skipping the NULL store is
  `if (p) { p->Release_Ref(); p = NULL; }`, not REF_PTR_RELEASE (the macro stores NULL unconditionally: replacing the hand-written form at every site loses pairs outright).
* **Exact does not prove the right helper:** `Create_Get` and `Create_Peek` compile to identical bytes and
  only the call target differs (a Get freed the quit box): check the client's target with `client.py dis`.
* **RefCountPtr conversions:** a `RefCountPtr<Derived>` passed to `new T(const RefCountPtr<Base> &)` makes the
  temporary with its conditional-destroy flag (`test bl,1`, `and ebx,~1`): the implicit conversion reproduces
  it; a RefCountPtr<Derived> assigned to RefCountPtr<Base> goes through the template `operator=`, with another
  register order than the same-type one. `mov eax,[ecx]; ret` is RefCountPtr::operator-> out of line.
  With a `RefCountPtr<Derived>` of an object deriving from both sides of an overloaded pair (Add_Object(
  DynamicWindowElementClass*) / Add_Object(DynamicWindowRenderObjectClass*)) the call silently picks the most-derived
  overload (2026-11-16, TT): the client's overload shows which RefCountPtr type its source used.
* **HashList walks:** the client uses both forms, and the test decides: `while (node && node->Next()) ... node
  = node->Next()` tests only `Next()`; `HashNodeClass::Next_Valid` adds the Is_Valid test (`[eax+8]`), and
  `cur = node; node = cur->Next_Valid();` decides a whole function's register allocation (0x7B8210 exact on
  that alone). Match the test the client has.
* **Matrix3D and vector forms:** `+0` / `0-` sums in a rotation mean `Matrix3D tm(pos); tm.Rotate_X(a)`; a
  16-byte value read as X, Y, Z, W / tan(fov/2) is a SphereClass; four floats loaded in reverse then stored
  mean `RectClass::Set(l,t,r,b)`; `Vector2::Set(x, y)` stores directly where `= Vector2(x, y)` goes through a
  temp. A Matrix3D inline (Translate) the client calls out of line at only some sites came out of line once
  its block was a file-static inline helper. A float constant loaded with `fld` and stored a row apart (0x20)
  through `[esp+N]` points to a Matrix3D temporary (no form reproduced it yet). `Vector3 pos(offset); pos +=
  Transform.Get_Translation();` is Set_Offset's form.
* **Transform against Get_Transform():** a render object read as `Transform` (no `call [edx+0x4C]` in the
  client) must not use Get_Transform(), which validates through slot +0x4C; some functions (ProxyRObj::Render)
  do use it: check each.
* **WWMath clamps:** `if (x < 0.0f) x = 0.0f` compiles to `test ah,1`, `WWMath::Max(x, 0)` to `test ah,0x41`;
  a clamp matching `ja` (not `jae`) is Clamp_Int on unsigned, not always.h's min or std::_cpp_min; the
  client's `fld const; fcomp st(1)` matches `WWMath::Min(1.0f, v)` / `Max(0.0f, v)` with the constant first.
  An FP-only clamp with the bounds in stack slots is a local `if (v<lo) v=lo; else if (v>hi) v=hi;` when the
  value comes from memory, `WWMath::Clamp` when it is on the FPU from a preceding expression. Float min / max
  loops keep each extreme as a separate `float`.
* **INI calls:** INI code calls `Find_Entry(section, entry)` directly (EA's `Is_Present` adds an `entry == 0`
  test VC6 does not fold for an array argument); `INIClass::Is_Present(name)` compiles to setne / test,
  `Find_Section` / `Section_Present` to a plain test.
* **Signal maps and MemberCallback:** the client's `disconnect(Collection, this, &F, GadgetEvent())` is the
  templated form (the signal-map call before the temporary callback is built), not `disconnect(void*,
  MemberCallback(...))`; a dtor whose callback's base ctor is out of line is `Get_Signal_Map().Remove(sender,
  this, &fn, Event())` over unknown_signalbase.h's `EventCallbackClass<EVENT>`; removing a derived class's own
  Event_Type override loses other files' short MemberCallback pairs. A template body identical across
  instances (MemberCallback's Is_Equal / Call / ??_G) pairs only inside the compiling file's window. A MemberCallback instance in a masked-exact function can carry a guessed template type: relocations hide wrong typeids, and the Event_Type typeid decides whether Emit_To 0x4F7A60 calls back at all. Check each instance's Sender_Type / Event_Type / Type descriptors against the client's `mov eax, imm` (the RTTI name sits at +8). VC6's linker folds identical Event_Type / Sender_Type bodies of MemberCallback instances (FlashingGadgetEvent: the client has 7 functions where we have 15 symbols), so per-descriptor function counts differ for that alone: compare per callback-table slot.
* **iostreams:** `std::stringstream` compiles byte-exact from VC6's own `<sstream>`
  (unique_design_id_lookup.cpp); operator<<(int), operator>>(int&) and stringstream::str still differ as
  library code: no include helps. When a toolchain iostream instance (operator<< / >>) differs while its EH states match, compare which facet vtable slot it calls (num_put 0x10, num_get 0x1C): a slot difference means the argument type in our source is wrong (unsigned against int).
* **Client constants, not literals:** a field loaded from 0xAECC44 is `UniqueDesignIDLookupClass::INVALID_ID`;
  0xBDA908 is the pooled "" literal (strlen + assign), not a static std::string; E&B's INFMSG keeps `char
  timebuf[40]` while strftime is told 80; `DurationClass now((unsigned)client->Unknown10BC)` explains a
  register holding 0 (the high half) and an unused slot beside the low half; the tree's WW3DAssetManager is
  already 0x408C bytes.
* **An inline member added on an existing header line** goes before the `// +0xNN` comment (after it, it is commented out and the compile shows no change).

**Colours (the 2026-12-05 sweep)**

* **Colours are Vector3 / Vector4 in every confirmed signature** (thunk order: FontSys::Change_Color, Set_Emissive,
  Update_Name_Decal, DebrisInt, AvatarClass, DynamicMeshClass); no colour class exists. Keep another form only on
  evidence, with a one-line reason at the declaration: a thunk name with floats (Bar3DClass, LineBoxClass), bytes,
  or 0..255 ints the client loads with fild (ColorInfoStruct, influence).
* **A `float *` over a colour can be the client's form:** through `float *color = &C.Color.X` VC6 reloads each
  channel as the client does; struct members, references and Vector3::operator[] keep them in registers
  (Update_Text 0x6D64C0: masked residue 158 -> 1094, no pair moved). Likewise `.Color[2]` and `.Color.Z` differ
  (0x6CA0C0 +4 rows). Measure every NOT EXACT function's masked residue and frame before and after, not only pairs.
* **Vector4's operator= spends less inline budget than a {Vector3; float} struct's implicit copy:** 0x63AC60 then
  inlined string::assign and lost; FontStyleColorStruct stays the struct.
* **A Vector3 local in place of `float x[3]`** filled by Get_Float copies through the FPU (fld / fstp) where the array
  moves ints (0x4909D0 lost in 4 forms); in place of three float temporaries it can grow the frame by 4 with the same
  masked residue (0x472F80: raw 17 -> 49).
* **Pushed channels:** a caller that pushes each channel, or an inline setter that reads them back Z, Y, X
  (0x53E220), keeps float parameters; a Vector3 by value has the same stack layout but other caller bytes.

* **`__FILE__` spellings in header asserts show the include route of the unit that compiled them.** The same header appears in the client under several spellings: `'..\shared/x.h'` is `/I ..` with `"shared/x.h"`; `'..\shared\x.h'` is `/I ..\shared` with `"x.h"`; `'...\Client\../shared/x.h'` is a Client file quoting `"../shared/x.h"`. Compare the spelling in a function's string against ours before blaming its order; a unit whose spelling differs includes the header through another route (an include order or quote form to fix), and no project-wide first include can hold when one header has three spellings. Example: a header reached as `'..\shared\duration.h'` in one unit and `'..\shared/duration.h'` in its neighbours. A header literal takes the spelling of the first path that opens it in the unit, (the route through which the header is first included decides the literal). An absolute `/I` at the front of the include list also captures the `"../x"` spellings and changes their `__FILE__` strings (2026-12-10, IM5).
* **A packet's `Print` name table can be out of step with its enum:** the table's rows are not the numbering. Number the enum by what the senders pass (and the switches test), then check the table against it; an enum numbered by table rows misnames every value past the first gap.
* **windows.h's `near` / `far` macros break locals named `near` / `far` (C2513):** rename the local, as for the other windows.h macro names (`RGB`).

### 3.4 Importer, verify and pairs

Shared-tree effects on verify and commits (other builders' uncommitted work, the working ledger, commit_mine)
are in 3.0.

* **Exact with the wrong object: objmatch masks every relocated field** (2026-11): the matcher checks no target outside D80's ties, so an exact function can use another preset, string, global or vtable of the same shape (a galaxy map picture drawn with `_PresetAlpha2DShader` where the client's 0xC01180 is Additive2D: exact, wrong blend). When a visual or behaviour is wrong in an exact function, compare its relocation targets with the client's bytes; `python tools/re/relocaudit.py` lists the exact functions whose targets differ. It is a report, not a crediting rule: stale symbols.json duplicates and fold / deleting-destructor rows give false hits. A FAIL_IF / assert whose text differs is credited exact too (relocations are masked), and an assert's `__LINE__` drifts when a header gains lines above an inline's G_ASSERT (input.h): only the pushed constant shows it. A data relocation whose symbol maps to several client addresses in docs/data/called.json matches any of them, so an exact function can read the wrong global (0x466B20: IsSortingEnabled mapped to 0xBB9644 and 0xBFAE50, the client reads 0xBFAE50): when a draw-order or behaviour difference points at an exact function, check its data references with `client.py dis`. `CoffObject.literal()` (tools/re/objmatch.py) returns None for the empty literal `??_C@_00A@?$AA@`, so a scan built on it skips every `""` site.
* **A relocaudit `call` row whose callee is a tiny setter / getter can be a bytematch name swap between EA copies** (identical shapes, different offsets): check the callee's placement and the ledger shard that credits it before calling it a wrong call. `relocaudit.py --only` filters on the relocation symbol, not the object or file.
* **`verify.py --lib`** takes `--lib a --lib b` or `--lib a,b`; a name the ledger does not hold exits non-zero.
* **A verify started with `&` inside a shell call keeps running detached,** holding the importer lock and its VM lease: run it in the foreground or as a background task you can stop.
* **A new app file is not compiled until it is `git add -N`'d and has a ledger shard** (`ledger.py describe`):
  before that the verify builds nothing new and reports no change. A file added while a verify waits for the
  lock gives "a description without a file block".
* **A function written in C++ with only `// @0xADDR` (no NOT EXACT marker) is invisible to not-exact.md and the progress card (2026-11-19):** mark it NOT EXACT on the same line (`.work/n1/unmarked.py` finds them).
* **A change to clientimage's function-start rules needs `tools/re/app_inventory.py` and `tools/progress.py --fill-table` rerun (2026-11-19):** app-functions.json and fill-runs.tsv carry the starts, so the card and the claims read stale ones until then.
* **Verify keeps only the first 50 compile errors per library** (`compile_errors` in the library's
  `docs/data/imports/<lib>/library.json`): a library losing functions with no error for that file means a loud
  file hid them; fix it first. A failed verify records its errors only in the working ledger: read them (or rerun
  the file through `appfile.py match`) before restoring the shards. A HEAD that briefly does not compile shows as
  many losses in a worktree verify: read `compile_errors` before pairs_cmp. The log's "N errors" names no file
  ("2 errors" there means build.py shows FAILED; a rebased retype that removes a type landed files still use shows only so): compile the suspect file alone with
  `importer.compile_and_match` (verify's includes, defines, flags and `source_alias`) to see the errors. VC6's build log shows the first error per file only (2026-11-30): a second error in a file appears after the first is fixed.
* **Verify compiles the tree as it is:** chain a tree writer and verify with `&&` (a failed writer leaves verify
  compiling new headers with old sources), and a worktree script must `git checkout -- .` before `checkout
  --detach`, or the checkout aborts and the next verify runs on a stale tree. `verify.py` imports objmatch at process start: editing objmatch while a verify waits for the lock does not change that verify.
* **The importer lock has two scopes (TL2, 2026-11-30; D238's first-come queue in both, `importer.py lock-status`
  lists both):** a verify, report.py or sweep in a linked worktree on its own lease (`--pool K`, an exported
  `ENB_VC6_HOSTS`) takes only `<tree>/.work/treelock/importer.lock`, so builders' verifies and bring-over's verify
  (in `NAME.bo`) no longer queue behind each other (run 2026-11-29: 55-70 % of a contended landing was that wait).
  The global lock stays for main-tree runs, runs without a lease (vc6_hosts.json's VMs are everyone's: always pass
  `--pool`) and `wt.py`'s landing step. A worktree made before TL2 landed runs the old code until rebased: it takes
  the global lock for everything (safe; it waits only for the other old-code runs, landings and main-tree runs). A
  ticket untouched for 120 s loses its place. Two runs in one tree still wait for each other; `vc6.vm_lock` makes
  two processes on one VM wait too (a VM shared by hand: `vc6: VM ... in use by another process`). The
  default wait (600 s, vc6lock, `ENB_LOCK_WAIT`) gives up. Pass `--lock-wait 6000` to verify.py (it has no `--allow-dirty`; build.py has) and (never wrap a verify in `timeout`: the queue wait counts, and verify's own 600 s default expires behind a `--hold` sweep)
  `wt.py bring-over` (wt.py's default is 3000; it passes it on to its report.py step), set `ENB_LOCK_WAIT` for auxpad.py, iterate with the lock-free
  `appfile.py match FILE --pool` (about 1 minute or ~20 s a form, against a 30-minute lock wait; `--allow-missing`
  runs a variant of one function in ~15 s; for draft rounds `build.py --pool 1 --allow-dirty` plus `explain.py`
  also take no lock), and run the full verify once per batch of gains. A queued verify compiles the
  tree as it is when it starts, not when it was launched. Never wrap verify or an `auxpad.py` sweep in a shell
  `timeout`: it kills the job while it waits, orphans a lease named importer-PID (3.5) and can leave a pad
  variant in co.cpp. A verify started with `&` inside a foreground call is the same orphan. A `timeout` chained after a trybatch run in one command kills the verify queued behind it the same way. A pad sweep takes
  the lock once per value unless `--hold` (once for the sweep, released in a finally); `sendpad.py --first-window`
  tests the current pad first and stops at a run of three full values (it saves no per-value sets).
* **Verify's match runs in worker processes (TL3, 2026-11-30):** `--match-jobs N` (default `$ENB_MATCH_JOBS`, else min(8, cores / 2)) for the pattern search, shared by the libraries; the tie rounds stay single-threaded in the verify. The pairs are the same at any N. Measured (TL3, an app verify on the same tree): match 213 s before (one process, ~790 MB) against 113 s at `--match-jobs 1` and 54-62 s at 8 (wall 128 s on 2 VMs, 161 s on 1; peak ~1.0 GB for the ~10 s the 8 workers live, ~115 MB each, then ~525 MB); two app verifies at once on one VM each: 158 / 165 s (TL2's: 366 / 370 s); a full verify on 2 VMs: 152 s (TL2's: 374 s). Several verifies at once each start their own workers: with many verifies running pass `--match-jobs 2..4`. build.py's VM folders are under `vc6.vm_lock` too.
* **behaudit / relocaudit read `build/<lib>/obj`:** verify leaves its objects under the agent's scratch (below); copy them there before the audit. The ledger fallback of the audits (lit / rel / imm / fpu / tables) places an unnamed exact function only with at least 12 fixed bytes and one hit. `behaudit.py --only ADDR` finds nothing on stale objects: point `--objs` at a fresh directory and add `--no-stale`. (2026-12-04) `verify.py --pool` does not refresh `build/app/obj`: `unwind.py` / `objdiff.py` on it read stale objects; use `trybatch.py base FILE SYMBOL ADDR`.
* **Verify scratch is private only with an agent:** with `--agent NAME`, `ENB_AGENT`, or inside a wt.py worktree
  (automatic) verify writes `.work/<agent>/tmp/enb_import/verify-<lib>`; a main-tree run without an agent uses
  `%TEMP%\enb_import`, which every other such run overwrites (a new file's .obj vanishes minutes later). Copy the
  objects out before vtables.py or objdiff. A verify also deletes and rebuilds that folder when it gets the importer lock: an offline measurement reading those objects meanwhile fails (FileNotFoundError), so copy them aside first. Verify keeps no objects of its own for an object check (a clean exit leaves none): build them with `build.py --out .work/cbuild --allow-dirty`.
* **`wt.py bring-over NAME` without `--target`** lands on the main tree's branch when that is `run/*` and refuses
  on any other; in a run still pass `--target run/<date>`.
* **`ledger.py describe` takes the plain path:** `describe app shared/damtype.h`, not `headers/shared/damtype.h` (that writes a doubled `headers/headers/` shard; Tools item: make describe strip it).
* **`ledger.py describe` for a non-app library leaves out the verify keys (2026-11-14, O29):** `describe wlib ...` died
  with `KeyError: 'expected'` in the verify step; the shard lacks copy / expected / in_tree / merged / ambiguous /
  headers_from (an app file gets them). Add them by hand in a private record and take care to commit through
  commit_mine; the tool fix is a progress.md §4 Tools item.
* **A `ledger.py describe` while a verify waits:** makes that verify exit 1; describe before or after a verify, not
  while one waits. A file-static helper byte-exact in objmatch stays uncredited by verify when same-bytes copies
  live outside the file's range (progress.md §4 Tools).
* **A background verify's output lags:** its "waiting" lines can be minutes stale even with PYTHONUNBUFFERED: read `importer.py lock-status` instead.
* **Library flags (D12):** library-matching.md §3.5 (wwshade `/GX /Ob1`, the other EA libraries `/Ob2` without
  `/GX`, app `/GX`, D23). Signs of wrong flags: EH prologs (`push -1; push handler; mov eax, fs:[0]`) only in the
  client, or a file's callers all calling what ours inlines. Compile through verify's path
  (`importer.compile_and_match`), not vc6.py defaults.
* **What verify can't count.** Overloads differing only in callees become one pattern at both addresses
  (`WW3D::Set_Render_Device` 0x917790 / 0x9177E0), not identical copies for D54 either: `objmatch.py OBJ` finding
  both is the evidence, 0 gain. Small generated inline virtuals and too-short functions never count: show them
  with `objdiff.py` / `appfile.py match` in the commit. Same-shape template instances stay `multiple` until their
  relocation targets have names in symbols.json.
* **Byte-exact matching does not check which global a relocation names, and pairs cannot see wrong initialised
  data:** a function can match while calling the wrong factory, and a hand-copied table reached through a
  relocation can be wrong while every function using it stays exact (a class-select table sent Next from
  Enforcer to Scout). Compare hand-copied tables with the client's bytes and run the program. An exact function can still read two globals swapped (`A | B` against the client's load order): check the relocation names when called.json gains a cross entry.
* **A "none" for a callee proves nothing** (targets are masked): follow the client's call first.
* **A dropped COMDAT copy is a move, not a loss (D20, D66(i)):** a rewrite that stops emitting an inline COMDAT
  copy, or a struct change that moves an identical COMDAT onto another type's copy, drops a (file, address) pair
  while the address stays matched elsewhere; pairs_cmp shows it as a D66 move. pairs_cmp's "lost shared holder"
  entries are D66 (i) too while other files still hold the address (an inline slot shared by 45 files is listed
  as lost when one stops holding it). Name it in the commit.
  Example: a 32-byte element's `_Construct` moved to ColorizationRegionStruct's identical 0x62A560.
  `wt.py bring-over` refuses such a commit (P-CS1-2); the coordinator lands it.
* **Compare pair sets against the session's baseline, not the last step:** out-of-line copies of inline functions
  (`Set_Texture` 0x47F3F0) come and go with their callers' inlining.
* **In a worktree compare pairs against the worktree's base commit, not the run baseline (2026-12-03, D29):** the run baseline holds what other builders landed since the base, which shows as gains and losses the worktree's edit never made; `pairs_cmp.py` the base commit's verify against the edit's.
* **A gained address can be another function's identical code:** check that each gained address belongs to the
  function you changed (`client.py name`, `client.py callers ADDR`, the obj's relocations) before keeping or
  porting it. Cases seen: a variant's gain is another type's byte-identical template instance; a template copy
  pairs to file X only because X's non-exact caller calls it out of line; a gain through an invented forwarder is
  the client's out-of-line template copy; `new`-and-construct functions match across libraries, so a loss in one
  library's region can still be matched in its own; while a vtable-emitting ctor / dtor is not exact, an
  identical deleting destructor pairs with a twin class's `??_G` (it settles once the ctor is exact: don't commit
  the vtable's table before). Example: a user `operator=` "gained" `vector<Vector3>::erase` 0x47D3D0.
* **A member added to a locally declared base shifts every derived class's padded fields:** re-match the whole
  file after any base change (a draft silently broke 10 exact functions).
* **A base's implicit destructor costs another file's pairs:** deriving from a base with no declared dtor makes
  your object emit copies of its dtor and deleting dtor, and the base's own file loses them outright (credited to
  your copies). Declare the base dtor where the client calls it out of line.
* **Caller tie-break (D166, D174):** an identical-copies function (D54's ambiguous column) becomes a pair when
  our callers reach one of its addresses and every client call or jump to it sits in a function the same file is
  exact at (no data reference; the linker's merged copy with callers everywhere stays ambiguous). D174: the
  copies may differ in a relocation target (such twins count only once their caller is in the file); a call from
  an EH unwind funclet (0xAA8000-0xACD000) counts for every parent whose unwind map lists it; same-bytes symbols
  of one file proposing one address credit the first by name (`folded`; since D194 every COMDAT with one
  `body_sig` is credited). The credits feed D80 / self name / range / initialiser, which rerun until nothing
  changes, so a late credit can change an early phase: check every `lost` against the client's layout. The pair
  exists only in verify (`match_objects(callers=True)`), not in `appfile.py match` or `objmatch.py`; losing its
  caller's pair loses it too (D66 (vii)); anything that rewrites a file's `in_tree` without verify can leave its
  `tiebreak` list stale. pairs_cmp's "with its caller" is approximate (it sees no call edges); its output is one
  labelled list per line (`gained tie-break` / `lost tie-break` follow `gained` / `lost`).
* **A new crediting rule runs last and keeps its credits out of `ranges` (2026-11-16, FE, objmatch
  USE_FUNCLET_TIES):** a rule placed inside the D80 rounds widened object ranges with linker-placed COMDATs and
  silently cost neighbours' `$E` / order pairs (9 lost, sclient's ~deque<int> moved); as its own last round it
  gained 423 at 74 addresses, 0 lost. A measure script pointed at a missing obj folder prints 0 / 0: check the
  folder first.
  A tie rule that runs before D166 can take D166's credits (which widen ranges) (2026-11-16, CR4): new tie rules go
  after D166 or must count toward ranges. For non-short tied COMDATs, other objects' calls reach their own copies:
  only the object's own calls are evidence.
* **A header static can sit after its object's guard (2026-11-26, IM7):** the object's `.CRT$XCU` run then starts later than its first static; five objects ran an extra PermStringInit nifty counter until a header was dropped (loadingview, 644e50 / 646170, udp, fp_ita). A stretch should end at the header static that opens the next object (`xcu_position`, progress.md §4).
* **A crediting rule's call stream can reach a function an older rule's test expects to stay unresolved with that rule's switch off (2026-11-19):** add the new switch to that test's also-off list after checking it reaches the same address.
* **A widened candidate pool moves credits:** a rule family that adds candidates for tied / short functions (caller-located: a located not-exact caller's rel32 calls, a string-located holder) can take another rule's credits; compare the credit list (`pairs_cmp.py` addresses) before and after, not the total. A widened search window (a CRT initialiser's window run to the next object's exact function, an initialiser placed before the range round) must be limited to the initialiser kind it was measured on (plain `<string>` guards: relocations only to the ctype guard byte, the static and atexit): unlimited, it reached the numbering initialisers of two other objects and lost their functions outright.
* **Under /Gy every own function is its own section (2026-11-16, CR5):** order an object's functions with objmatch's
  `_object_order` (section, then offset), never per section. objmatch's `_call_lock` is not reentrant (CR2): a helper
  that holds it must call eh_stubs() first, else a silent deadlock.
* **One tree file can be several client objects, and objmatch's own-range rule assumes one:** a file that spans
  objects (land.cpp: three) credits across the boundaries wrongly. Splitting it regained functions and moved the
  rest by D66 between the files (interim names, D137).
  An object's own range can also span a quarter of the app through one stray exact function (unknown_7cef30, 2026-11-16,
  CR6): never use "inside another object's range" as a guard.
* **Code at far-off addresses added to a file widens its range, and identical twins elsewhere in that range turn
  ambiguous (lost outright):** recognise it by a file that gained a function far from its object and an address in
  the middle that was exact before. Give the far code its own file (the 0x6B6050 gadget in ui_starbase.cpp cost
  0x643BA0 / 0x646120).
* **Shared COMDATs move range credits (D114(b)):** a new file that instantiates another file's inline COMDATs
  makes them "held by two objects", and the other object's range stops widening: its range-credited COMDATs near
  the boundary are lost outright. Name them in `tools/re/symbols_named.json` from structural evidence (unwind
  funclets' `add ecx, member; jmp`), then `symbols.py --apply-named` (P-IS-1). objmatch's tie-break never proposes a
  template destructor whose only callers are unwind funclets: name those the same way (no source change). appfile's `exact` for such a destructor may point at a neighbour file's identical copy: trace the funclet to its owner (`clientimage.eh_stub_area()`) and add the symbols_named row. Crediting a COMDAT to every holder
  lets the later object's range reach over the first object's code (the linker keeps the copy with the object it
  meets first): widen only the nearest holder (P-IS-2). A new template instance (e.g. MemberCallback `??_G`
  copies) can propose an address in objmatch's range round and take another function's tie-break (P-CW1-1).
* **Byte-identical `??_G` copies with no name or range evidence:** a class's `??_G` and a template callback's can
  be byte-identical with the call masked; when the class's destructor lives in another file only the callee's own
  bytes (D213) tell them apart. Byte-identical destructors are also told apart by the unwind funclets that
  reference them (D66 (vi); 0x7E1CA0 / 0x7E1CF0 against 0x604150).
* **Short pairs (D188) are dropped when two symbols claim the address:** `objmatch.short_known` drops an address
  two symbols claim (since D193 all claimants are credited when they are COMDAT bodies with the same bytes and
  relocations; different bodies still drop), and skips a symbol when symbols.json names another one at the
  address. So making a caller exact can lose a folded short pair it calls, and retyping a base virtual with an
  empty body or a visitor slot's parameters renames the short stubs and loses their pairs until
  `tools/re/symbols_named.json` carries `replaces` rows (then `symbols.py --apply-named`). Renaming a generated or
  exact-vtable type likewise changes the mangled names its symbols_named.json rows rely on: add `replaces`
  entries (a retype or the rename of a short virtual does the same; `--apply-named` rewrites them as source `named`, dropping length and proof); out-of-line conversions
  need their client addresses named there before their callers match. A symbols_named.json
  rename alone can change pairs: rerun the verify before keeping such a gain. A source rename that leaves a symbols.json name stale drops that name silently out of the objects (a scan after each rename finds them; `symbols.py --apply-named` with `replaces` rows fixes them without a regeneration), and retyping a template argument means renaming that type's function names there too, not only its vtables: twin instances with identical bodies otherwise lose their name tie-break and drop out as lost outright. Check `lost outright` for short
  pairs before keeping a change. Example: an inline `Get_Desc` lost a folded RefCountPtr `Peek` / `operator->`. A name alone does not credit a short (D188): name the vtable (kind `vtable`) to credit the slots' shorts. Renaming a short inline drops it from short_known (not in_tree) until symbols.json is regenerated. Retyping a 3-byte virtual's return drops its credit silently (the verify's "short at known addresses" falls): replace its rows in symbols_named.json and run `symbols.py --apply-named`. An access change of an inline virtual does the same: Line2DClass::Set_Size 0x6DF980, MainViewClass::Get_Stars 0x50B840 and AuxDataPlayerVarPacketClass::Packet_Type 0x8771C0 lost their `named` short credit when made non-public, until symbols.json took the new decorated names (pairs_cmp: 0 lost, 0 moves; 2026-12-13, IM6).
* **symbols_named.json mangled names must use VC6 back-references (`PAV1@`), else they silently match nothing
  (2026-11-16, F1):** read the name from the object (`objdiff.py OBJ --list`). Naming one of several same-byte template
  copies can push other files' tie-broken copies onto it: pairs_cmp after every naming.
* **symbols_named.json and `--apply-named` traps (2026-11):** `symbols.py --apply-named` keeps names removed from symbols_named.json (restore docs/data/symbols.json and ghidra_symbols.py from HEAD and apply again); an address's last row is its name (earlier rows are history the apply skips once the address holds that name), so a correction edits or appends the last row. When `wt.py rebase` stops on docs/data/symbols.json, re-run `--apply-named` before continuing: taking either side drops one side's names and the recorded verify still looks clean. Renaming a class or virtual that symbols.json names loses its short / vtable-proved pairs: add `replaces` rows, and the mangled `PAV<name>@@` / `ABV<name>@@` forms need their own. A name for a symbol that two objects define takes away the other object's range credit when that object's copy sits elsewhere; a name for a function far from its object, or a COMDAT beside identical `$E` initialisers, can move range credits too: screen with `.work/FD/conflicts.py` and trust only the verify. Funclet evidence (0xAA8000-0xACD000) must use the whole .text (`objmatch._whole_text`): match_objects' text / start is the region slice for app files.
* **A scripted write of `tools/re/symbols_named.json` can drop its trailing newline:** check the file's last byte after every script that writes it (a diff shows `\ No newline at end of file`).
* **symbols.json regeneration is not neutral:** objmatch reads docs/data/symbols.json (self names D88 / D213,
  known vtables, D115's initialiser targets) and symbols.py reads the existing file through objmatch, so a
  regeneration changes verdicts and depends on the file it replaces. With the run's own names, D80's `known`
  completes a vtable chain at once and a pair can move (a D171 self name settles a `??_G` before D100's range
  round: a false range pair). Regenerate from the landed file, only on a quiet tree (the coordinator's job), and
  run a full verify of every library after it; check every `lost outright` against the client's vtable layout
  (slot count, slot 0's thunk) before calling it a loss. symbols.py reads only the objects given: copy every
  library's verify-* folder and pass each as `--objs` (with none it refuses). A tool fed by symbols.json must keep its evidence when symbols.json
  records that tool's own result (a regeneration once lost 268 pairs that way).
* **Guarded `<string>` initialisers are range questions, not missing code:** every `<string>` includer compiles a
  byte-identical guarded initialiser of `std::ctype<unsigned short>::id` (guard 0xC416FC, atexit 0x42B320; the
  client has 533 copies). An `_$E` initialiser is `short`, never exact by its bytes: objmatch's D115 round locates
  it by its relocated fields (atexit, the global) within the object's range +-0x1000, and D100 credits it to
  whichever copy the file's range reaches first. So: one left unpaired is a range question (check the .obj for
  its `_$E` before editing includes); when the client's object holds two copies and ours compiles one, moving the
  range (a new function lower in the file) shows the other as lost outright: not a code loss, the user's ruling
  (D196, D197; see accepted corrections below); a copy inside a file's window is no placement evidence (3.3). A guarded initialiser marks an object's end, and its
  absence from the client's object says which headers that file never saw (before adding an `#include`).
  Other dynamic initialisers (PermStringInit's `$E70` / `$E68` pairs) and implicit destructors emitted out of
  line for funclets need D99 rows. A function only thunks name (nothing calls it) is credited only by a D99 exact row (O1, 2026-11-14: co.cpp 0x6F4550 / 0x6F4570 / 0x700800). A neighbour's `<string>` initialiser reaching a shared header costs the other file a pair the client's object lacks (N1, 2026-11-14: view.cpp 0x6B55D0 / 0x6B5620 against viewbttn.cpp, accepted under D246).
* **Initialiser order in an object:** VC6 always emits `<string>`'s guarded initialiser as an object's last `.CRT$XCU` entry (a guard before another initialiser of "the same file" means two objects); statics defined before an `#include <iostream>` are initialised before ios Init; consecutive class static members share one guard byte (bits 1, 2, 4, ...), so a guarded atexit stub where ours has a file static is a class static member.
* **A guarded ctype initialiser that does not fullmatch in the client may be merged with template-static numbering** (the guard's `call atexit` followed by `mov eax,[0xBE3B44]; mov [id],eax; inc eax ...`): check the bytes after it before blaming an include.
* **Where a template static's numbering initialiser lands (Delta `UnknownGlobal` counters, 2026-11):** an object gets up to three numbering initialisers, in order: (1) guard-less, for statics instantiated while the file is parsed (a direct reference in a non-template function body; an in-class member body of the template reached from a compiled non-template body, inline in-class ones counting even if never called; an explicit instantiation); (2) the guarded `std::ctype<unsigned short>::id` initialiser, which takes every implicit end-of-file instantiation (VC6 instantiates it in the end-of-file template pass); (3) another guard-less one for second-round instantiations. Inside each, first-instantiation order. The number of template levels over `UnknownRTTIClass<C>::Cast` decides whether template-id initialisers come out as one `$E` function or several, and trybatch's file check reports `$E` initialisers as lost by name when their numbering shifts (only the full verify tells a merge from a renumbering). An out-of-class or `inline` template member never puts its statics into the first initialiser, and a class whose constructor is only declared numbers nothing: an object numbers exactly the types of the root classes whose inline constructors it sees (so an object that includes a header of all root classes numbers them all). By template depth where the Delta global is first used: depth 0 (plain code, a class template member called from plain code, even an unused inline constructor that is only parsed) gives its own initialiser before the guard; depth 1 (a function template called from plain code) merges into the guard's initialiser; depth 2+ gets its own after it; within one initialiser the globals follow the order their classes were instantiated. Levers: which aux_<family>.h a unit includes (an object numbers the families whose inline constructors its .cpp parses: the include list is the gate), and the include order. Check a header change by dumping each object's numbering initialiser stores before and after (set, order, initialiser; normalise every `_$E\d+` label before diffing), not only by pairs: pairs stay equal while a unit numbers another set.
* **A contributor's PR conflicting only in names-review.md / not-exact.md needs no rebase (D278):** every landing
  rewrites those two, so an open contributor PR conflicts in them whenever master moves (#226, #228 after #224).
  verify_pr.py merges it itself and regenerates them; GitHub's merge box still says "conflicting", which is
  harmless since a contributor's PR lands through `verified/prN`, never GitHub's merge. Land green contributor PRs
  (`/land SHA`) before merging a run PR when both are ready: each landing costs the others a verify.
* **Accepted corrections must be on master, and on the target branch, before landing (D202):** verify_pr.py and
  verify_watch.py judge a PR with master's tools and read accepted-corrections.json from master, never from the
  PR; `wt.py bring-over` reads it at the target's tip. So a run that changes the file hands it over as a PR of its
  own, that file alone, merged before the run PR (D268: `run_branch.py ready` / `corrections` open it). A PR's own objmatch change or corrections entry does not
  count for it, and a coordinator's in-run `--accept` is not that ruling. `/accept-d66 SHA` (the maintainer)
  accepts D66 moves only and is ignored when any pair is lost outright. An accepted outright loss (a D66 (vi)
  twin: a guarded atexit pair that turns ambiguous because the client carries its own byte-identical instance,
  shown as `lost outright` by pairs_cmp / wt.py; a duplicated guarded initialiser): land its correction alone in a
  small PR to master (no library: it passes at once, and master's move reruns the run PR), cherry-pick it onto the
  run branch before the landing, and name it in the commit. Precedent: 0x5495A0, 0x604150.
* **Never resolve accepted-corrections.json conflicts line by line (2026-11-30):** restore the target's file and re-apply your entries with a script.
* **The pads and the key residue (D1, 2026-11-30; D279 as revised):** c1xx numbers every symbol it creates, per
  file (a key: an enumerator, typedef, `extern`, variable, forward declaration, local (unused too) or string literal 1;
  a prototype 1 + its parameters; a definition 2 + its parameters; a class 8 + its members; a `#define` 0), and c2.dll
  (12.00.8804) breaks its optimizer's ties by **key % 64** of the symbols a function uses: its own locals, labels and
  literals and the globals / vtables it addresses (64 list heads per function, unused ones freed in bucket order, the
  freed candidate numbers reused last-in first-out). So a declaration added or removed anywhere above a function in its
  translation unit shifts its keys and can flip a tie; n and n + 64 extra symbols give identical objects, and nothing
  crosses translation units (build order, batching, paths: no effect). The pads (co.cpp's `CoSymbolPadType`,
  aux_roots_send.h's SEND_SYMBOL_PAD) stand for how many declarations (mod 64) our headers still lack before that
  point; only the missing declarations themselves replace them. Constructors also follow the keys of the vtables
  declared in earlier headers, so a declaration added between those headers and a pad reshapes the windows: keep the
  guard macros (`__MONEY_MEMBERS` and the like) until they are removed as an item of their own (dropping one keeps
  every pair only when the header's addition is a multiple of 64 keys; D1's `.work/run-2026-11-29/d1/keycount.py` counts them).
  **pad-held.json is a measurement:** `python tools/vc6/residue.py run --pool 7` compiles the whole app at the 64 key
  shifts (a force-included header of n enumerators) and matches each build verify's way; `write` lists every pair
  exact at some shifts and not at all, with its exact shifts and the measuring commit. `pairs_cmp.py` prints such a
  pair's loss as `pad-held`, never as lost, names the measuring commit and warns when it is stale. Residue losses go to
  pad-held by measurement, not to D240 / D246 / D293 entries: builders and landers do not sweep, do not set a pad and
  do not file them. A pair exact at no shift is a real loss (never listed). The coordinator, once at the handoff with no
  builder running: `residue.py run --pool 7`, `report` (twin and shift-0 checks), `write`, commit pad-held.json. Both
  pads are gone (D279, D294): no sweep follows; the two pad bullets below are history.
  residue.py (2026-11-30): a function's fingerprint must strip `$gen$NNN` (else D1's count of 33 changed functions is inflated); a hard-killed parent leaves Popen workers holding claim files. Two residue-shifting changes in one header can cancel (I11: "residue changes cancel").
* **Key probes and pad edits:** tokens after an `#include` on its own line are ignored (C4067), so a probe or pad token anchored on an include line does nothing: anchor on the next line or force-include; a pad placed after the includes does not move header-symbol ties; an inline accessor adds 3 keys. Removing a line in a pad file (co.cpp, sclient.cpp, a header they include) shifts later `__LINE__` of G_ASSERTs and the keys: turn it into a comment line (deleting co.cpp's dead find lost 11 pairs). `tools/vc6/keyshift.py sweep co|send|both` (lock-free, no tree edit, FAITHFUL MISMATCH check) finds the windows; its shift 0 needs `--keep-pads` and its `obj/` holds the last batch only. One guard alone can differ per file against the whole app.
* **Which operand of a sum is called first is arithmetic on symbol numbers** (sbv 2027-01-01, read in C2.DLL, 60 of 60 controls; [attempts/0x6A1180/folded_key_order.txt](attempts/0x6A1180/folded_key_order.txt)): for operands of equal complexity C2 calls the one with the larger `(key >> 16) ^ (key & 0xFFFF)` first (the call node adds 0x3F and wraps at 16 bits), whatever the source order. "Key parity" below is this rule for keys of 65,536 to 131,071. So read the client's call order, and place the headers that declare the functions accordingly. Pairs mask relocations: a pair can be exact while its sum calls the wrong functions; compare the calls in the image.
* **Initialisers and implicit members are written at the next top-level declaration, `$E` before `??_G`** (sbv 2027-01-01, read in C1XX.DLL; [attempts/0x68C160/flush_order.txt](attempts/0x68C160/flush_order.txt)); the flush is skipped while a function is parsed, a template instantiated or tokens replayed.
* **The length of a path moves the symbol order** (2027-01-01): c1xx orders by more than the source text: the /I list, the source path and %TEMP% count by length. `vc6.tree_named` and the fixed-length %TEMP% keep one commit at one image in every folder; never compile a comparison outside them. Two exact links can only be compared when both used the same stage-1 commit.
* **A class rename moves the `.bss` keys of function statics in its methods** (nam 2027-01-01): their decorated names spell the class. Pairs do not show it; one swapped pair cost 25,000 image bytes. Run `imageresidue.py` after a rename.
* **Small ones (2027-01-01):** `imagediff.py` exits non-zero when the images differ, so `&&` skips what follows; `emitorder.py client` takes the .cpp's path, and its "0 out" skips renamed symbols; in a new worktree run `budgetdev.py scan`, not `table` (which writes 0 rows), and build all libraries before the exact link; after a change to mkmss32.py run `mkmss32.py lib` in every tree that links; an include's spelled route changes the `__FILE__` of the headers it includes; a device both builds keep exact can still hold unwind data (`unwind.py`).
* **Include order moves key parity:** including `fastallocator.h` / `wwmemlog.h` before the dx8 headers closed FrameInterfaceClass::Update_Render's key parity; probe a candidate order with `keyshift.py` and `verify.compile_objects` before editing. A key tie is told from a real form difference by an enum shift: add a leading enum of n values, sweep n, and a residue that stays the same at every n is not a key tie (0x84BE60 stayed at 23).
* **co.cpp's aux pad (`CoSymbolPadType`, `tools/re/auxroots.py`, `tools/vc6/auxpad.py`):** the aux-data constructors are plain source in
  co.cpp's region after 0x6F5F60, in the client's order (the generator that wrote it is retired; see the aux headers entry in 3.9).
  aux_roots.cpp is retired: the client compiled them inside co.cpp's object. The padded ones (0x6FB1E0, 0x702240, 0x7045F0,
  0x7014B0, 0x701D70) are exact only in a window of the 64-step cycle of tie-breaks, and the pad is co.cpp's `CoSymbolPadType`
  enum (`auxpad.py set` writes its enumerators; never copy its value elsewhere). **What the pad counts** (measured): an enumerator,
  a typedef, an `extern`, a forward declaration, a local variable: 1 each; a prototype 1 + its parameters; an inline definition
  2 + its parameters; a class 8 + its members; a `#define` 0. So any header co.cpp includes that gains or loses a declaration,
  a rename with the same count, or a rebase touching its inputs (even when the generated output is unchanged) can leave the
  window: re-sweep 0..63 with `python tools/vc6/auxpad.py sweep --lockfree` (own VM in a worktree, no importer lock, same
  results as the locked sweep; the window can be narrow or split; every value's exact set goes to `.work/log/auxpad-sets.json`)
  and `auxpad.py set N` at the window's middle. A landing that touches co.cpp's headers moves it: a window found on one base
  can be lost after a rebase (rebase, then sweep again). Declare locally in the .cpp when that is enough. No window exists when:
  a separate `operator==` sits among the value types (a single negated `!=` expression keeps one); a template declaration such
  as DeltaArrayClass's bounds accessor is visible (keep such helpers local); a root's classes built inline in another file go
  into aux_roots.h instead of aux_roots_send.h (extract them with auxextract's `run(start, this, regs0={'esi': this},
  stop=addr)`). Explicit `template class` instantiations and padding between definitions move all of them alike. A sweep
  killed mid-run leaves its VM leased under `importer-PID` and a pad variant in co.cpp (`pool.py release VM --agent
  importer-PID`, then check out co.cpp); a sweep whose every value fails to compile is a tree problem (`git status`), not a pad
  one. `appfile.py match` pads through a different window than verify: use it to narrow candidates, decide with the sweep.
  clienttest compiles co.cpp itself without the factory 0x6F6000 (its `stage_co`): no aux_roots stand-ins.
* **SEND_SYMBOL_PAD (`tools/vc6/sendpad.py`):** aux_roots_send.h's SEND_SYMBOL_PAD keeps sclient.cpp's padded
  constructors 0x758210 and 0x702240 exact (different instances, not twins), and 0x74D990, which sclient.cpp
  defines after `#include "aux_roots.h"`. The window moves with any declaration or definition-order change
  sclient.cpp sees (an extra header at its top, a class leaving aux_roots.h, FontSys's implicit destructor; the
  headers: `python tools/vc6/sendpad.py --includes`), cycles mod 64, can split, and is unaffected by .cpp files
  sclient.cpp does not include. Never store or copy a pad value and never sweep only a neighbourhood: after any
  landing that touches such a header, rebase, then run `python tools/vc6/sendpad.py --pool 1 --lock-wait 6000`
  (the 0..63 sweep through verify's path, or `--lockfree` on its own VM without the importer lock; it sets the pad to the window's middle); `wt.py bring-over NAME`
  runs it (unless `--no-sendpad`) when the verify loses sclient.cpp pairs and the diff touches such a header. One sweep base
  at a time: a second landing needs a rebase and a new sweep (bring-over refuses a branch losing 0x74D990 or
  0x758210 outright). The sweep's watch set comes from HEAD's ledger (a verify that
  already lost 0x758210 no longer drops it from the set; after a rebase with watched addresses lost the sweep's summary window is wrong: read its per-value rows and the sets file for the values where all three are exact): check 0x758210 / 0x702240 in `.work/log/sendpad.log`. `appfile.py match`, its draft compiles and single-file compiles pad and break ties through a
  different window than verify (a constant set of false losses, tie-break pairs it cannot see): decide with sendpad.py / the full verify only.
  A member added to a header that sclient.cpp or co.cpp includes flips pad-sensitive pairs beyond the
  watch list (client_item_property_builder.cpp in §3.9 has the case). The window's middle is not safe either:
  skill_data.cpp includes aux_roots_send.h, so skill_data 0x4A0880 / 0x6A4F40 follow the send pad but are not
  watched (a middle value of 50 lost both; 57 kept them): confirm the set value with one full verify.
* **More pad-sensitive headers:** declarations added to a header reached through sbaseview.h move sclient's send pad 0x758210 (a declaration stays local in the .cpp that needs it); replacing aux_roots.h's views with an include of a new header lost the six padded constructors (0x702240, 0x7045F0): keep co.cpp's declaration count, with money.h's guard pattern. Out-of-class definitions of member templates compile in VC6 (only explicit specialisations hit C1001): a way to add a member without changing a pad-sensitive header (a plain overload in kv_encoder_base.h cost the send pad and 0x597080). Members added to aux_roots_types.h move skill_data 0x6A4F40, client_lego_impl 0x72D5F0 and sbaseview 0x6A1180 like a pad window; `appfile.py` cannot see it, only the full verify does. (2026-11-30) A header gaining declarations moves tie-breaks in files that never include it directly: pairs_cmp the files you did not touch. One unused inline added to client.h changed registers in TUs that only reach it (key % 64): an inline layer one file needs goes in that file. One inline in a wide header undid another TU's include-order fix: re-measure include order after every header change. After an include swap an order-only loss came back by putting the include on an existing include line (no new line).
* **Names inside a header guard macro** (money.h's `__X_ALL` pattern) cannot be enumerators of a type declared outside the guard: use anonymous enums, with casts where an enum value is returned or passed (C2440 / C2665).
* **COMDAT emission order is shift-independent evidence of definition order; a pad's missing keys can be one out-of-order function (2026-12-03, PH2-PH6):** the client's COMDAT function and vtable order does not depend on the pad, so `PH2/fnorder.py` / `vtorder.py` read it directly and our unit is placed to match; a function defined at the wrong place adds or drops keys (PH6: sclient's 0x744560 defined between Process_AI and Render, with auxdata.h, aux_ship_player.h and pkuitrigger.h moved up to it, took the pad-less send window from 9..14, 17..18, 34..36 to the whole watch set at shifts 61..14). Moving an out-of-class / in-class definition changes `??_G` emission order and keys (1 + params per prototype). Not a lever: reordering sclient.cpp's 35 definitions alone left the window unchanged (PH5); relative `__FILE__` content (PH). `keyshift.py`'s faithful text has no `#line` (anchor on code lines) and its shift cache keeps variants (`--fresh`). The co unit's pad stood for ~4 missing keys, not 59; 0x758210 follows the unit's total key count, 0x74D990 only the keys above it. A header-versus-.cpp placement of one class does not show in COMDAT order, but a definition placed before or after another header's class does: read it with fnorder on trybatch's per-form objects (2026-12-03, AX6: the policy helper classes, see 3.9 aux headers).
* **Keeping both pads still:** put members only one file needs behind a guard macro defined only by its users
  (money.h's pattern; a declaration added to delta_array.h reaches aux_roots and sclient: `#ifdef
  __DELTA_ARRAY_MEMBERS`), and keep a single caller's accessor file-local. A hash_map / list / vector member in a header sclient.cpp includes can leave no pad window at all (the signal classes' members sit behind `__SIGNAL_MEMBERS` for that). A stopped sendpad.py leaves its pool lease: release it.
* **Retypes and guard removals:** a retyped signature drops the short-function credits of its name (`symbols_named.json` replaces the row: re-add it); a guard removed from a header leaves its stand-in index rows in the tests alive (grep for them); verify has no kernel library, so kerneltest / movietest are linked by the handoff checker; compare `pairs_cmp.py` against the branch's own base; the main tree's build/app/obj goes stale between landings.
* **An explicit cast at an argument changes no byte but moves the unit's key numbering:** a pad-held pair moves when casts are added or drained; never keep or add a cast for its key, and expect pad-held movement from any cast drain (the handoff's pad sweep decides).
* **trybatch is not key-faithful for a pad-held pair:** its verdict on such a pair does not carry the file's key numbering; take that pair's verdict from verify or `keyshift.py` only.
* **Locating a key-count hang of a pad-held pair:** `keymap.py measure FILE @LINE:N` localises a key deficit (about 40 s a variant on a held VM); a pair can hang on the key parity of one declaration in a library header (a probe typedef per line plus `keyshift 0:0 --fresh` finds it); per-commit keyshift profile totals plus `shift UNIT 0:0 --fresh` find the commit that moved a pair out of its window; keyshift probes need their own worktree (preprocessing starts at the lease). Friend declarations in class templates add keys per instantiation (measure each unit with `keyshift profile`). Before adding an inline member to a key-count header measure the pad-held pairs app-wide, and before acting on a reported app-wide loss for a header edit re-measure in a clean worktree and separate key count from inline budget (`keyshift.py shift FILE 0:N` on the base, about 2 min); trybatch cannot show what a header edit costs other files (base and form both compile with it): verify the whole app before keeping any header change. A total-count insert (`keyshift` `0:N`) hides a split point: sweep a positional insert too (`0:P,IDX:N`); co's four DeltaItemArrayClass constructors want 35..37 extra keys in all, 0x6FB1E0 wants 8..34 of them after aux_manu.h:122 (2026-12-13, FO3). A plain detached git worktree is safe for an old-commit keyshift bisect.
* **An object's CRT initialisers are include evidence:** one side having `__PermStringInit` or a header static's `_$E` pair settles whether a header is included (`tools/re/initscan.py`; retail's gadget object has no `_PermStringInit`, so gadget.cpp includes a smaller header than auxdata.h; auxdata's own object has only one). CRT table zero slots are not object boundaries. A 6-byte `mov eax,X; ret` pad-held pair can be a crediting dependency that follows the function that resolves its type_info.
* **Verify housekeeping:** a removed `.cpp` leaves its `.obj` in `verify-app` and the next verify matches it (a false 'gained shared'): delete it and `git rm` its ledger shard; a new app file without a ledger shard is not compiled (verify skips it silently and its address reads lost). Removing or adding a line in an app `.cpp` moves every later FAIL_IF / assert `__LINE__` (explain.py class 'literal'): keep the line count with a comment line, also in a diagnostic edit (it fakes large losses). `build/app/obj` is the last `build.py` build; verify's objects are under `<worktree>/.work/<ID>/tmp/enb_import/verify-app/`. A full verify, not trybatch, decides whether a removal is free: read trybatch's FILE field, not its first line, and confirm every 'free' write-out.
* **A verify can lose sbaseview 0x6A1180 to unrelated header changes** (an order-only print-argument pair; a D246 entry is open); `appfile.py match` scores 0x6A1180 / 0x69D030 'none' even at baseline: check build.py objects or the verify. It flips with any header included before it (it is pad-held): a flip there is not evidence for or against the change that carried it.
* **A COMDAT whose kept client copy came from an app object (app flags, first in link order) can byte-match another library's function:** that false credit then blocks its callers in D80. Before changing source, check the client caller's call target (`client.py dis`) to see which copy it reaches.
* **`objmatch.py` on a single .obj does not apply USE_NAMED_AWAY unless a competitor is in the same run:** a standalone check can show a credit the full verify drops. Confirm in the verify's own output.
* **Offline objmatch measurements must read the same `docs/data/called.json` on both sides, and a new tie rule placed before `callseq_ties` hides the functions it credits as aligned callers:** put tie phases after callseq. An offline measurement without the extern_called data of `called.json` overstates gains (shorts placed by cross-library calls show as gained): check against the before-ledger.
* **CR2's XCU_KNOWN cannot confirm an initialiser that only a file-static uses** (it has no call tie): such an initialiser needs the object's own data / linked rule (objmatch `USE_..._XCU_OWN_DATA` / `_LINKED`).
* **A line added to a widely included header, and any change to the `/I` list, shifts compiler keys and flips residue-sensitive pairs:** compare pair sets after every such change; an `/I` change is never byte-neutral.
* **`verify --lib app` in a worktree rewrites `docs/data/called.json`:** restore it, never commit it. It is also rewritten when a function reads a different global (audit builder, 2026-12-16): check `git status` after a verify.
* **A function exact by masked bytes can still call a surplus out-of-line copy (2026-12-11):** pairs and verify count it exact; compare its call targets by name with the client's (`client.py dis` against our .obj), not only the byte rows.
* **verify.py leaves no `build/app/obj` in a worktree (2026-12-11):** `sigpass` and the object audits need `build.py build --lib app` first; `sigpass --symbols-only` reads a stale symbols.json, so use the build objects.


### 3.5 Build VMs and vc6.py

* VM addressing, `SOURCE_EXT` sync and `.tlh` paths, LIBCPMT, mss32, stub vtables and checked builds:
  tools/vc6/README.md (Quirks).
* **Tools without `--pool` use the default VM host, which can be stopped:** tryv2.py, `build.py link` in a
  worktree, `appfile.py match` without `--pool`, harnesses and scratch compiles take `ENB_VC6_HOSTS`, else
  `.work/vc6_hosts.json`'s default host (symptom: an ssh timeout, nothing done). Lease with
  `pool.py lease --agent ID --count N` and export the `ENB_VC6_HOSTS=...` line it prints; check the lease
  succeeded first (exporting a failed lease's last line falls back to the stale host). appfile.py: use `--pool`
  with `ENB_AGENT` set. When every VM is leased, point `ENB_VC6_HOST` at your own lease and verify without
  `--pool`. Export `ENB_AGENT` and `ENB_VC6_HOSTS` in every Bash call (each call is a fresh shell), or build.py /
  appfile.py compile on whichever VM vc6_hosts.json names, possibly another builder's lease; never hard-code a
  leased VM's IP in a runner. `clienttest.py build` has no `--pool`: set `ENB_VC6_HOSTS`; in a worktree give
  build.py `--pool 1` (without it build / link failed with FileNotFoundError on cl.log). A build on a
  just-released lease fails every file and deletes app.lib, and the POC then silently runs the old exe: check the
  build output says 'compiled'. Without `--pool` it also compiles on a VM lacking the worktree's programs/ files (C1083, then LNK2005s; L2, 2026-11-14). An app build on shared leases can die partway with "no object, no error": a private `build.py --pool 1` lease compiles the whole app. A fresh worktree whose app build fails with "no object" is on the shared, stale `.work/vc6_hosts.json`: use `--pool 1`.
* **A killed or stopped job keeps its pool lease:** a killed verify, auxpad sweep or `appfile.py match` stays
  leased (under its agent, or `importer-PID`): `pool.py release --agent NAME` (releases every lease of that agent); killing verify's bash wrapper leaves verify.py running and holding its lease. Never TaskStop a verify queued for the importer lock: its Windows python keeps its place, later dies on ssh 0xC0000142 and leaves an `importer-PID` lease whose holder pid is claude.exe (it looks alive): kill the python pid. TaskStop on a Git Bash loop of
  `appfile.py --pool` runs leaves the Windows python children re-leasing VMs as the agent: kill them by PID
  (`Get-CimInstance Win32_Process`) and release. A builder stopped mid-verify leaves its VMs leased and
  running; the verify service then
  cannot start a clone (it needs 6 GB free: 2 GB plus a 4 GB reserve) and posts "verify failed (compile
  errors?)" (the reason is in `.work/verify/prN.json`). `pool.py list`, `pool.py release --agent importer-N VMs`,
  `stop-idle --minutes 0`.
* **`pool.py release --agent X` releases every VM leased under X,** your own POC build's lease included.
* **`pool.py lease --max-age H` reclaims the other builders' leases:** pool.py still accepts it on `lease`; never
  pass it. Lease holder pids die across an API outage and the lease is reclaimed silently: re-lease and check
  `pool.py list`.
* **Leases change under you:** `pool.py lease` and `release` take `--agent NAME` (a bare IP released nothing). The
  pool can stop or turn Off a leased VM mid-session: on an ssh timeout check `pool.py list`, release and lease
  again. A VM leased with `--agent` can later show as another holder's (release then finds nothing).
* **Pool contention:** at the cap a lease (`pool.py lease`, `verify.py --pool`, `appfile.py --pool`) waits in a
  first-come queue (`--wait S`, 1800; `pool.py list` shows the queue; D232) instead of exiting, and leases.lock is
  held only to decide and save. `verify.py --pool` leases before it takes the importer lock (D234). The queue
  does not wait for host memory: a lease can fail for 25 minutes with "Unable to allocate 4096 MB" while a
  memory-heavy program runs on the host: retry. With the lock busy, a scratch copy
  compiles alone on a leased VM in ~20 s (vc6.py compile with the library's flags).
* **Host memory:** `verify.py --pool K` exits when the host lacks memory for the VMs it would start (2 GB startup
  plus the reserve each): pass `--pool` = the VMs already running. `appfile.py --pool` exits at once on "host
  memory ... not starting" instead of waiting, and `pool.py lease` exits at once with no VM: retry in a loop
  (sleep 45-60 s) until the output holds an IP. Low host memory (MSBuild's `.NET Host`
  workers: `dotnet build-server shutdown`) shows as compile errors.
* **At most 4 parallel `appfile.py match --pool` jobs:** more made pool.py half-create a clone (Off, 0 GB disk;
  remove it with `pool.py destroy`). (Reported once; the limit is not measured.)
* **`appfile.py match --pool` refuses a stale object** (the object older than the draft, or lacking a marked
  non-inline function): rerun.
* **`appfile.py match --pool` on a scratch copy takes no importer lock** (about 24 s a variant). With HEAD's copy as an untracked baseline it is about 1 minute a file; keep a second draft worktree so work continues while a verify waits (the verify compiles the tree as it is at its start). When the draft's own
  header changes, the copy needs that header too (the invocation bullet below says a header beside the draft is
  not used: unresolved); move scratch files out of app/ before names.py runs, else they land in not-exact.md;
  trydiff.py's FILE is relative to the library root, and its `%TEMP%\td_<name>` folders are shared between builders
  (short names collide).
* **A worktree verify on a freshly leased VM can fail with "cannot open linearbu.h":** delete
  `%TEMP%\enb_vc6_synccache_<ip>.json` or run a full verify first. A cache left by an older worktree of the same name fails every compile of the new one: delete it. The same stale cache makes a worktree verify compile other builders' landed sources at the worktree path (gains in files you did not touch are the sign): drop the worktree's keys from that file and verify again.
* **A one-off C1083 on a tracked, unchanged header:** a worktree's first `build.py build --lib app` failed one file
  with "Cannot open include file '..\packets\pkcolorization.h'"; the rerun built every file. Rerun once before
  blaming a commit; a new file can fail the same way while other worktrees verify (read `compile_errors` in the app library.json).
* **An app build that compiles "0/690" after a chained binkmovie build (2026-11-14, O25):** a transient tool failure,
  not your source: rerun the app build alone (the chained command is the trigger).
* **A pool VM failing with "tar: Can't unlink" during the source sync:** rerun once; it passed the second time.
* **Never edit or sweep a worktree while another compile syncs it (2026-11-30):** the sync tars the tree as it is, so an edit or a pad write made meanwhile lands in that compile's objects.
* **Background jobs:** a Bash `&` job is killed when the tool call ends (`cmd &` also leaves a verify detached):
  use the tool's run_in_background. Claude
  Code's memory reaper can kill background shells (lease-wait loops); a process started detached (PowerShell
  `Start-Process`) survives. TaskStop of a background shell leaves its child processes: check Win32_Process before
  restarting.

* **The IDE build (`dsp.py` / `msdev.py`, D248, 2026-11-16):** (a) give cl the include directories as build.py does,
  absolute real paths: relative ones (`..\..\wwlib`, reached through the E: alias) changed the code of 10 app
  objects (aux_roots.obj's register choice and frame offsets; its tie-breaks follow cl's internal state, see
  "co.cpp's aux pad"). (b) `msdev /MAKE` does not build a project whose dependency failed: `main` (the
  client) depends on every library, so one library's compile error stops the exe. (c) Compare objects with `objcmp.py`, not bytes: the symbol table holds the source path (the
  `.file` record) and compiler label numbers (`$L`, `$T`) that differ between any two builds, and moves every
  relocation's symbol index; COMDAT order can differ with the same code. (d) Over SSH, `cmd /c cd /d X && tool`
  runs `tool` in the outer shell's folder (the `cd` was a subshell's): give the tool its folder (`tar -C X`).
  Windows' `tar -T LIST` keeps a CR in each name: write the list with LF. (e) `msdev /MAKE` keeps the last exe when no
  input is newer, a source dropped from the project included (the stand-in build's two passes needed the old exe
  deleted first; the one client build links once). (f) The SDK header hashes
  (toolchain.md §2) are of CRLF files (this host's `core.autocrlf=true` checkout); GitHub's archives and an
  `autocrlf=false` clone have LF: hash headers through `Get-SdkSha` / build_client.py's `sha256`, never raw. (g)
  Python's embeddable package confines `sys.path` with its `python312._pth`: Build-Client.ps1 deletes it in the VM, so
  the tools import their neighbours. (h) In the VM's copy (no `.git`) every git-backed read needs the files themselves:
  build.py's `tracked()` walks the tree, and the ledger's shards (`docs/data/imports`) travel with the copy.
* **`vc6.py compile --sync app` is not recursive:** a scratch unit needs every app directory synced plus `importer.late_sync()`, as tryv2 does.


* **`vc6.pch_options` adds its own `/Fp` after the flags:** a `/Fp` in `extra_flags` is ignored, so no `.pch` outlives one `compile_objects` call. Creating and using a PCH must share one cl call (a test that creates in one call and uses in the next only ever rebuilds).
* **`build.py build` needs `ENB_VC6_HOSTS`** like the other tools without `--pool` (it times out against a stopped default host): lease, then export the line `pool.py lease` prints.
* **Host mode (ENB_VC6_LOCAL=1) beyond tools/vc6/README.md's "On the workstation":** never edit VCVARS32.BAT or point the tools at another install path without the 20-character junction. A worktree build is not the main tree's build (about 90 app objects have another symbol order, the image differs by a few bytes): compare image figures only between trees at paths of equal length. A ww-library object built in a worktree records the worktree's source path. Unit tests must not inherit ENB_VC6_LOCAL. About once in 14 parallel host builds cl stops with C1001 (px_callback_type.cpp): rerun. Seen once, cause unknown (2026-12-10, OP1 / IM5): two builders' host builds ran at once in the shared `_vc6\build_app` despite `vc6.vm_lock` (C1900 / C1083, objects holding another file's code, LNK2005); a full non-incremental build repaired it. Unverified hypothesis: a `cl.exe` orphaned by a killed build. Two host builds in the shared build folder at once lose objects ("FAILED x.cpp: (no object, no error listed)") or give LNK2005 duplicates; a full rebuild clears it, and a landing's link check refused this way is a flake (retry once).
* **A host build fails files with "no object, no error listed" (2026-12-12, S1 sync: wwlib, 9 files):** transient, like the C1083 and "0/690" entries above; rerun the build before diagnosing (the rerun built 77/77); a shared build folder can flake the same way (dozens of no-object files, LNK2005): a full non-incremental build clears it. `verify.py`'s `_alias_setup` can lose a thread race: retry. A verify failing with C1083 "Cannot open compiler intermediate file" means another host `cl` outside the machine lock collided in `%TEMP%`: restore the ledger files and rerun. A long `TMP` path fails heavy units with C1076 / C1001: use a short private `TMP`.
* **Multi-VM runs can hang with no error (2026-12-12, cg-ship2):** `trybatch.py --vms 2` stopped at 16:16 after its second VM printed `ready` and wrote nothing for 2.5 hours; a `verify.py --pool 2` stuck in `cmd /c rmdir` the same evening. A builder that ends its turn to wait on such a job never wakes. Use `--vms 1` / `--pool 1` (or ENB_VC6_LOCAL=1 for verify and build); a job whose log is silent for 10 minutes is hung: kill it (`taskkill //PID P //T //F`) and release its lease. `trybatch.py` without `--vms` stalls at the pool's cap and leaves its leases (2026-12-13, FA1 held two VMs from 22:13 to 00:04; FA5): always pass `--vms`.
* **A lease without a holder pid outlives its job (2026-12-12):** `pool.py lease` with no `--holder-pid` / ENB_HOLDER_PID (`pool.py list` prints `no holder pid`) is freed only by age. Two dead verify jobs held four VMs for three hours and a landing waited 30 minutes for two. Check that the holder process is gone, then `pool.py release --agent NAME`. Pass `--holder-pid` (or set ENB_HOLDER_PID) in every brief that leases.
* **A host-mode verify can drop a shared COMDAT copy the pool's verify keeps (2026-12-12, master merge 2ad493d48):** with ENB_VC6_LOCAL=1, gd_text_editor's 0x4740B0 and ui_chat_panel's 0x541A10 did not match (other holders kept both addresses); on enb-vc6-01 both matched, and vc6-verify refused the host's committed ledger ("the PR's ledger records other pairs than the verify gives"). Before committing a ledger for a PR, verify on the pool (`--pool 1`), or re-verify there when a host verify loses a shared holder. `--holder-pid $$` from Git Bash passes MSYS's pid, which Windows does not know: the lease fails.


### 3.6 RE tools, Ghidra and REA

* **Renaming a class into its owner (`Owner::X`, 2026-12-22):** inside the body of `class Owner::X`, name it `X` (VC6 gives C2027 for the qualified form); a header that only forward-declared the class must include the owner's header. Short functions lose their pair until their rows in `symbols.json` / `symbols_named.json` carry the new name; when pairing old and new symbols by position, check that the method names agree (two MFD deleting-destructor thunks crossed). After the landing, give the new names to the thunk state (`gapguess.py test`, `loop.py --write`), then `bounty.py write`.
* `.work/pseudo/`: never delete it, and remove a worktree only with `wt.py remove` (CLAUDE.md, RE tools step 3).
  A zip copy sits in `.work/pseudo-backup/`.
* **appfile.py markers:** `--diff` shows only the marked functions. A `// @0xADDR` marker attaches to the first line within the next 5 that is neither
  blank, `//` nor `#pragma`, so a `/* */` block in between is read as the definition (a `#pragma
  auto_inline(off)` between marker and definition is skipped; it still counts toward the 5 lines). Stripping a trailing comment can make a
  declaration look like a definition. A marker with a trailing comment is ignored (put the bare marker directly
  above); the tree's `Exact` / `NOT EXACT` comments don't attach; in-class inline definitions are ignored
  (define them out of class). Markers apply in order among functions with the same demangled name: mark every
  overload, or rename while drafting, since same-named overloads (two constructors) get mixed up: check with
  objdiff and the mangled name. appfile prints EXACT in capitals. Reported, not verified against the code (which
  skips `//` lines): a plain `// 0xADDR` line between marker and function overrides it. `--diff NAME` prints
  nothing for a demangled name, for a function without a marker, or on a tree file (copy it to a draft): use
  `objdiff.py .work/<agent>/appfile/obj/X.obj MANGLED ADDR` (the name from `objdiff.py --list`). Constructors
  can fall outside `appfile.py show`'s `__FILE__` windows. mark.py's `NAME=ADDR` can't name `operator=`. mark.py puts its `// @ADDR` marker on the nearest blank line above a definition: a `// 0xADDR` comment or `#pragma` directly above it makes the marker land on an earlier function ("defined but not compiled"); an appfile marker with trailing text after `// @0xADDR` reads "(no marker)".
* **appfile.py invocation:** `--pool` takes no count; a marker is exactly `// @0xADDR` on its own line; a header copy
  placed beside the draft is not used (the tree's header is); parallel runs under one agent name share one objects
  directory, so give each run its own `--agent`; `-D V=1` breaks `<utility>`; the markers over blank lines count the
  blank lines; a static generated stand-in is reported "defined but not compiled"; `explain.py` wants appfile's own
  object path (`.work/<agent>/appfile/obj/X.obj`). `match --pool` reads stdin: inside a `while read` loop it eats the loop's input (add `< /dev/null`).
* **appfile.py's `match` keys nested-struct methods by full name, objmatch demangles without the outer class** (2026-11): appfile.py's match key for a nested-struct method is its full name, the demangled object name lacks the outer class: a missing match for such a method may be the key, not the code.
* **`attempts.py check` matches by bare member name** (2026-11): a row for one class's member can refuse or allow another class's same-named one. A `trybatch.py` variant with an empty SYMBOL can resolve to a function whose comment names the address. Also a trap: a SYMBOL on a base object whose mangled name the form changes (ui_shipcust). The refusal on a same-named parked member of another class is passed with `--ack ADDR` once the address is the right one.
* **`tools/re/siblings.py`** ranks the parked and blocked functions by an exact sibling in the tree; its 'untried' column is a keyword match of attempts rows, so read the rows before treating a lead as new. `--shape`'s `[early]` flag compares our early-return count with a sibling's, not with the client's exits: read explain.py's `branches:` line before planning a nesting batch.
* **appfile.py, `match` and `show` limits:** `match` wipes the agent's `appfile/obj` on every run, so two runs of same-named drafts under one `--agent` overwrite each other's object (FileNotFoundError or another variant's result): run variants in series or one `ENB_AGENT` each. `match` refuses "the object lacks void" for a parenthesised definition `static void (Name)(...)` unless `--allow-missing`. Operator members (`??_5`, `??U`) and nested-class members (the demangled name drops the outer class) show as no marker: `--allow-missing` too. `show` refuses a file app-functions.json does not attribute (a new file): a throwaway wrapper that sets the range's `file` in memory gives show and draft (Tools item: a `--range` option). A `#line` in a draft is easy to lose when the file goes into the tree: count the padding from the draft without it.
* **`attempts.py record --forms` takes a count; `--blocker` one class from a fixed list (2026-11-16, QE / F1):** `short`
  and `type` are refused; free text goes in `--evidence`. `--forms` takes an int; `--blocker` takes `order` or `register`, not `order-only` / `register-only`. `residue_of` reads the first `residue N` token ("residue 14 -> 10" counts 14).
* **trybatch / attempts readings:** trybatch's overlay compile (like appfile.py match) breaks ties through another window than verify: a function whose only residue is two hoisted loads' order can read exact there and still not be credited (`padprobe.py` / `formprobe.py` in a builder's `.work` measure through verify's path, about 5 s a compile). A `/FAs` slot map must subtract the pushes before a call (`--slots` does not). A form that leaves a local unassigned compiles silently and can look like a cut: look for an `[esp+N]` load where the client reads a member. trybatch truncates its "= identical forms" line: the per-form rows are in the batch's trybatch.log. Old attempts rows ranked by score can hide a row cut: re-measure by masked residue.
* **Tests of LINK's own behaviour must run against the 32-bit `msvcrt`:** the 64-bit one keeps equal sort keys in order and hides the difference; the VC6-era `msvcrt` (middle pivot) and Windows 11's (median of three) sort differently, and XP SP3's will not load on Windows 11. `/O2` inlines a call of a constant argument and drops the import call.
* **imagediff and link experiments (tools/re/imagediff.py, binary.md §5.7):** a worktree `build.py build` fails if a tracked file is missing, so take a "before" figure from a separate worktree at the parent commit; `/include` on a COMDAT symbol defeats `/OPT:REF`; incremental-link data contributions are padded by S/5, so `.bss` and `.CRT` gaps are layout, not missing data.
* **A link that prints no "performing full link" is not thereby incremental:** read the `link` line of the log (or the debug stamp in the image) before calling a figure an exact-link or an incremental one.
* **declcensus misses a type's tag when the tag text holds `(...; ...)`.**
* **Cherry-picks between image branches conflict only in names-review.md:** take either side and rerun names.py.
* **A wrong library member order in the exact link: look for an app duplicate of a library static before trying `/include` (2026-12-10, OP1):** the app wrote its own global where the client writes the library's (mainview's `DopplerEnabled` against `Sound3DClass::_UnknownDopplerFlag`, 0xC404F8: a behaviour bug too), so wwaudio's member was not pulled in retail's order. `.work/run-2026-12-10/keep/linksim.py --inject` simulates LINK's pull (untracked).
* **The image figure does not fall steadily as `.text` shrinks** (code shifts move chance alignments): judge `.text` work by the exact `.text` vsize and the displacement curve (`curve.py`); a surplus object by object comes from not-exact functions longer than retail's, definitions retail's object lacks (uncalled ones can be dropped as definitions only), out-of-line template copies, and library member pull order. The `.bss` start absorbs small `.data` shifts, so the figure can swing by about 6,000 bytes for 8: it is not monotonic with correctness, judge a correction by its anchors (binary.md §5.7).
* **A scalar initialised to 0 and any all-zero aggregate go to `.bss`, not `.data` (VC6):** a zero dword in the client's `.data` behind a table is therefore the table's empty last entry (a terminator in the table), not a separate variable (binary.md §5.9).
* **A `.data` contribution is padded S + S/5, so a shift downstream is the difference of S + S/5 rounded to 4, not of S:** behind an object with RTTI descriptors or an 8-aligned section it arrives modulo 8. An array of structs aligns to 8, an array of pointers to 4: read the alignment with `tools/re/objsec.py`, not from the strings' level. So a string level that is not a multiple of 8 turns into +-4 steps at later 8-aligned sections, which look like separate breaks: apply the EA-URL patches temporarily (progress.md §3), which removes the fenced shifts and shows the real ones (2026-12-10, IM5, OP2). The same pad shows in `.rdata` as holes between an object's contributions (about size/5, up to 4): a zero run there is padding, not data, so read it under the pad model before typing it as data. In an incremental link the slot is up4(S + S/5).
* **The pad between an object's plain `.data` and its literals holds stale text that looks like literals:** do not count it as strings in place or place a string on it.
* **The two-stage exact build (binary.md §5.15) builds its stage-1 tree by itself (2026-12-15):** `.work/s1dir` is our working tree with only build/2004-02-05's stand-ins written in, so every master edit is in stage 1 without a merge; an edit to a stand-in file (or to the lines of libdefs.py the branch patches) stops `client-exact` until the stand-in on the branch carries it (`--allow-stale` to diagnose). `.work/s1dir` is one directory for every tree: a link from another worktree than the last one re-syncs it and recompiles the stand-ins (about 20 s; a lock file makes two links take turns). An incremental update's miss never takes the slot rests of its own object, and COMDAT ownership comes from stage 1's full link: a change made only in stage 2 (an include, say) moves nothing. An order-only fix in a stand-in file needs its stand-in commit. A rename touching an object a stand-in also spells breaks the two-stage link: FontManagerClass -> FontManager (anchor 0x4039F9) needs a stage-1 branch, since main.obj and ui_registration.obj stand-ins spell it (2026-12-13, IM9).
* **LINK searches a library named twice with the same spelling only once, and `/FORCE` / `/FORCE:UNRESOLVED` drop `/INCREMENTAL` (LNK4075):** spell the repeat differently (`libs\x.lib`); a mini link built with /FORCE therefore shows no incremental padding, so do not read slots off it.
* **`build.exact_order` puts a new file (and a code-less object) last until its ledger shard has pairs:** verify before the first exact link of a new file; a link before it was 0x110 off and showed +18,261 equal bytes by shift.
* **A thunk proves a function external, not its name:** the thunk count must stay inside 19,974..19,976 or the first app slot leaves 0x429630 (first app slot = up16(0x401005 + 5 x thunks + 0x10000)); check the count after every correction that makes a static external. One extra thunk in stage 1 can cross the 3-byte slack at 0x41962D and shift all of `.text` by 16 (first app slot 0x429640 instead of 0x429630); stage 1's surplus thunks come from not-exact bodies that call inlines out of line. Removing a thunk drops all `.text` by 0x10 the same way: pair a thunk removal with a genuine client thunk we lack (stage 1's count is the client's 19,976; the rule is binary.md §5.15). A `static` function gets no incremental thunk, and the client thunked four such functions (their callers push or call the thunk): make them external, or inline.
* **Emission order of definitions in VC6 (image work):** an external function defined before its caller is emitted at its definition; `static` and `inline` ones after their first user. A class template's inline members (in-class friends included) are emitted grouped by class, in class-instantiation order. Deferred template functions are generated in passes and the template statics' single `$E` closes its pass; a function reached only through an inline wrapper is generated one pass later. A non-trivial implicit `operator=` (a member with a user `operator=`) is generated among the template copies; a trivial one is inlined everywhere. A file static's `$E` is emitted where it is defined; a static used before its client initialiser position is a class static, and guarded atexit statics (one shared guard byte) are class static members.
* **A bare `#include <hash_map.h>` emits the SGI prime list into that object's `.rdata`:** the client has two lists, so check which objects carry one before adding the include.
* **VC6 folds a const scalar defined before its use to an immediate; an element of a const array or a field of a const struct is read from memory:** an object's `.rdata` is in definition order, a second copy of a literal is a division's reciprocal, unreferenced constants are kept only as `extern const`, and dropping a literal's reference moves its COMDAT's first definer later.
* **An object short by exactly one template instance, another long by one:** our type spelling sends the COMDAT to an earlier object (a `RefCountPtr<Base>` where the client has `RefCountPtr<Derived>`). The client's unwind funclet for a temporary names T through its destructor's thunk; Create_NEW and Create_Get are one body under two COMDATs. Fixing such pairs can lower the masked figure: they cancelled. Pair every thunk a fix adds with a surplus removed.
* **imageloop rebuilds app only:** after an edit in another library rebuild that library, and gate every loop on the thunk count. A failed compile deletes the `.obj`.
* **Image figure gains from a placement show only where the level is 0:** anchors taken with a temporary patch applied are off by that patch's level; land subsets by measured prefixes. Growing the app region shifts every library pointer in `.rdata` / `.data` and the `.reloc` blocks with them.
* **Two getters that differ only in a member offset match either address (2026-12-16, emitcount):** objmatch masks the disp32, so CameraClass's Get_Horizontal_FOV / Get_Vertical_FOV bodies were exact at each other's address and every caller ran the wrong one (a behaviour bug no byte comparison or callgraph.py sees: the callers call the right address by name). Name such twins from the offsets the client's own bytes read and EA's definition order, never from bytematch's names; a runtime trace (TestBench det runs) is what shows them.
* **VC6's `.bss` key is known (2026-12-21, `tools/re/bsskey.py`; read from C1XX.DLL 0x104084AF):** `h = (h >> 4) + 4 * h + c` over the name, key `((h >> 16) ^ h) & 0x3FF`, ascending, equal keys in reverse definition order; a global or file static hashes its identifier, a class's or a function's static (guards included) its decorated name. Start from `bsskey.py diagnose OBJ`: it gives every misplaced variable the key window the client allows and marks the ones that stand in the zero-initialised tail (D329). The entries below are the earlier measurements; where they say the key is unknown, this replaces them.
* **A function static's scope number counts the blocks before it, so brace style moves the `.bss` key with the same code bytes (2026-12-22; measured on synthetic functions):** the `?N?` of `_?name@?N??fn...` is ?1 at the function's top; before it, `if (p) return;` adds 2, `if (p) { return; }` 3, a bare `{}` 1, a `for` body 2; a static inside `if (p) { }` is ?4. Test plain brace styles before inventing a name; never an empty block (D302).
* **Bytes at the end of an object's `.bss` that nothing references are either a variable of its own or a COMDAT it defines first:** list the object's COMDAT `.bss` sections before adding a placeholder (main.obj's 0x14 bytes were ATL's three variables). A placeholder is a neutral `Unknown_<address>` with `= {0}` (the tail), its slot and size in the tag; an unreferenced static is dropped by VC6 when its object has no other `.bss`, a global is not. `bsskey.py steps` shows where the section slides; an error can hide the next one, so fix them in address order.
* **An object out of its `.bss` order is rarely short of an include: test the names first (2026-12-22).** Four objects whose guard seemed to prove a missing header lacked none. In this order: (1) the class key of every type in the neighbours' names (`thunknames/keyflip.py show TYPE`; a `struct` declared `class` moves a template static's key: nav_list_builder); (2) the scope number of a function static, which the brace style sets: `if (!p) return;` gives ?3?, `if (!p) { return; }` or a static inside `if (p) { }` ?4?, `if (a) x; if (b) { static` ?6? (landdmap, co, item_template); (3) our own names and access levels beside the guard (bandwidthaccounting, linegrp, unknown_distortion). Only then a header.
* **Which header an object lacks takes two oracles:** the guard's number and the `.bss` size (`bsskey.py classes`, `sizes`) admit dozens of headers; the function order (`emitorder.py client UNIT --text VARIANT`) left 3 of 98 for skillnam.cpp, all through fontmanager.h. Where both leave many (nav_list_builder, bandwidthaccounting, landdmap), no header is evidenced: leave it.
* **What moves VC6's `$S` / `$E` counter (measured 2026-12-22):** a static data member declared, also in each instantiated class template, 1; a function static with a run-time initialiser 1 (2 with a destructor); a global with one 3, with a destructor 5. Enums, unnamed types, strings, `try`, `throw`, local classes and windows.h: 0. `<string>` 13, `<iostream>` 24, dx8wrapper.h about 197, cpudetect.h 53, sclient.h 68. An include after a file's static definitions leaves their guards with low numbers.
* **A variable at the far end of `.bss` (`<common>`, 0xC403FC and up) while its file's others are elsewhere** is a static of an inline function or a template's member, never a file static (htmlview's blend variables, 2026-12-22).
* **An object's `.bss` is ordered by a hash of the source identifier, statics and globals alike; VC6 drops an unreferenced file static and keeps an unreferenced global (2026-12-13, IM2, IM6; synthetic t8 / t23 / t24):** neither declaration nor alphabetical order gives it, the communal block (template statics, inline-function statics) follows names too, and `.data` keeps definition order, so no byte shows a variable's linkage. A gap of unreferenced `.bss` in the client (616 bytes after pkpointeffect.obj, 288 between htmlview and personality) is therefore a global of some object no byte names: no padding for it (D246 call C16). VC6 drops an unreferenced file static only in an object with no other `.bss`; the order keys on identifiers alone with hash-table head insertion (`tools/re/bssorder.py` compiles a candidate set and reads the order back: a match on an object of 9+ variables is name evidence, on 3-4 only a tiebreak; it can disagree with the real build for a `/YX` object, so confirm with a real build; its source path and `keyshift.py`'s come from the ledger).
* **VC6 `.bss` order, zero-initialised variables (2026-12-16, bssdrift2):** an explicitly zero-initialised variable (`= 0` / `= NULL` / `= {0}`) goes after the hash-ordered group, in definition order, whatever its name; uninitialised, constructor-initialised and function statics follow the hash. A plain-data object out of order is fixed by `= 0` with the definitions in the client's order, no rename.
* **VC6's `$S` counter, per translation unit (2026-12-16, bsslib, bssapp, hdrmembers):** each static data member declared in any class body costs 1 (defined or not), a dynamically initialised global 3 (5 with a destructor), a function-static guard 1, unused inline statics 0. A guard's `.bss` place depends on every header's static members before it; `bssorder.py guards SRC` probes shifts. Score any header change across all objects (accuracy over app and every library), never on one object: three placeholder dx8wrapper.h members fixed 2 objects and broke 9.
* **A `.bss` key carries its scope (2026-12-16, bsslib):** a function static's key includes its function's name (a placeholder function name moves it), a class static's the class scope.
* **VC6 gives any struct / class-typed variable an 8-aligned `.bss` section; pointer and char arrays stay 4-aligned (2026-12-16, bssapp):** a client variable at 4 mod 8 is not struct-typed.
* **Only app / wlib / wnet objects on the link line get the incremental link's S/5 padding; library members taken from a `.lib` do not (2026-12-16, bsslib).**
* **Fixing one `.bss` step can expose another object's cancelling error (2026-12-16, bssdrift, bssapp):** downstream addresses can get worse while each object gets closer; judge by objects, not by the address after.
* **Private / protected static members mangle `@@0` / `@@1`, not `@@2` (2026-12-16):** a map search for `@@2` misses them.
* **A landing's link check links the main tree's prebuilt non-app libraries unless they are named (2026-12-16, ww3d2.lib):** bring-over skips the link check when no linked path is touched, so after a library symbol rename lands, rebuild that library in the main tree's build/ before the next app landing, or the client has an unresolved symbol.
* **The thunk table comes in place only when nearly all names are the client's (2026-12-13, IM6, IM9):** a thunk's bytes depend on its absolute slot, so every off-order name shifts all later slots; our table re-sorted at the client's split pointer with our names put 102 slots in place against 71 at ours (`psim.py`), and correct name rounds moved the masked figure by -449 (71 corrections) and -600 (IM9). Judge a name round by slots (anchors, near-bucket counts), not the figure; the names first, the count last.
* **The host-cl bench (a unit's object order in seconds, `.work/IM4/bench/bench2.py` of a builder's tree) answers order questions without a prediction slot.**
* **appfile.py drafts and header copies on the pool:** a header copied into a draft directory to shadow the tree's stays
  on that pool VM after it is deleted locally and silently shadows later drafts there (one draft compiled to different
  sizes on two VMs): use a fresh draft directory per header experiment.
* **appfile.py keeps only the last object it compiled (2026-11-19):** run explain.py on each file right after its own match.
* **appfile.py, markers and includes:** a `// @0xADDR` marker skips a `template <...>` line on its own, so it never attaches to a template function: join the template line to the definition line. `--diff` prints nothing once the marker line is replaced by a `// NOT EXACT` line: run explain.py on `.work/<agent>/appfile/obj/X.obj`. A draft outside app/ with relative `..\..\wwlib\x.h` includes needs `-I app/shared -I wwlib -I wwdebug -I wwmath`; `-I DIR` did not resolve app/shared's subdirectory includes (`auxdata\permstr.h`) even absolute: run `match` on the tree path with the default `-I auto`. A draft outside the tree fails on relative includes (QE): put it in its file's directory as an untracked file. A draft can be tried lock-free while your own verify waits: copy the .cpp and the edited header into `.work/<id>/dr/` (reported: quoted includes resolve from the draft's folder first, against the invocation bullet above: check which header the object used).
* **appfile.py PREFIX means "ours is a prefix of the client's measured size":** the client size runs to the next
  verified function start, so it can include int3 padding after the client's `ret`, inter-object padding, or a
  file-local static / initialiser stored without a thunk (the tools' function starts lack those). Verify counts
  such a function exact, and verify's count decides; check the disassembly (`client.py dis`) for the padding or
  the following symbol. A start missing from the function starts makes match report the previous function as
  PREFIX: give it its own marker. Example: 0x81EEA0, 402 bytes, padded to 0x81F0DF. The last function before a
  PermStringInit static reports PREFIX the same way, and REL shows on float immediates. A trailing jump table or `$E` initialiser makes PREFIX mean exact; conversely
  appfile can say EXACT where verify does not (a jump table's bytes, a stale callee name in symbols.json, a register-order residue that depends on the file's state): verify decides, and a sweep under verify's compile costs about 3 s a form.
* **A crediting rule over call chains reaches only callers something locates:** most uncredited COMDAT siblings hang
  off callers that are themselves unnamed and uncredited; measure how many callers a new location source adds
  before building the rule.
* **An out-of-line definition of a COMDAT the linker placed elsewhere counts as the object's own code** (selection
  NODUPLICATES): it stretches the object's range for range rules. Check `CoffObject.own()` on the .obj; `inline`
  (selection ANY) gives the same bytes without it.
* **A symbols.json "exact" mangled name is our older build's, not client evidence:** explain.py's "relocation:
  ... a different declaration?" against such a name can be a stale entry (the initial map took some from
  Renegade / Generals headers). Grep the symbol in the current build/<lib>/obj before retyping to match it.
* **explain.py's class can be wrong:** it says inline-budget for a function followed by a static initialiser (read
  objdiff first), and register-only where the lever was an inline-budget one (an `x.clear()` two layers down).
* **appfile.py false exacts:** one template compiled from two files (with and without an EH frame) can match at
  the other instantiation's address, and a static can pair with another one whose initialiser is identical (a
  16x16 icon size, 0x531630): check the address and read the initialiser's disassembly.
* **appfile.py and verify can disagree:** appfile's automatic include list omits `SDK\directx8\include` and
  verify's `source_alias`, so a function exact under appfile can be non-exact under verify (two reloads swapped),
  and `#include "soundlib.h"` compiles under appfile but fails in verify (use `..\audio\soundlib.h`). For a
  result only verify shows, compile with verify's includes, defines, flags and alias (`vc6.compile_sources` with
  `importer.tree_includes()` and `source_alias`, then objmatch, ~3 s a form: `.work/sr1/vsweep3.py`), or
  objmatch verify's own object under `.work/<agent>/tmp/enb_import/verify-app/`. Include order can be a lever,
  and a fragile one.
* **appfile.py scratch:** without `ENB_AGENT` its objects land in the shared `.work/appfile/appfile/obj`, where
  another builder's run overwrites them; every match clears the agent's obj directory, which then holds only the
  last run's object (copy the .obj before objdiff). Concurrent matches under one agent fail ("objs.tar missing",
  FileNotFoundError on the .obj): run one at a time per agent and worktree (two at once was reported to work;
  not re-tested). In a worktree it needs `--pool`. A match takes ~1 min per form under lock contention. It reads
  stdin (`< /dev/null` in loops; reported). Its definition regex reads `static void (Name)(` as a function named
  `void` (harmless).
* **appfile.py markers:** a marker on the blank line above an `extern` attaches to the extern, not to the function
  below; a function followed by the 32-byte `$E` initialiser takes a PREFIX (verify credits both); `attempts.py
  record --forms` takes a count.
  `MARKER` sees only `// @0xADDR`: a `// 0xADDR` comment (272 of 406 app files) or a `// NOT EXACT` line with no
  `@` is invisible, and `match` stays silent for a file without `// @0x` markers (BS3, SD, QA, 2026-11-16).
  Markers are assigned by demangled name in object order, so overloads need a marker on every same-named
  function (QC); a marker script must skip forward declarations (lines ending in `;`, QB). `match --pool` waits
  silently with the pool full (QD).
* **One compile tests N forms (2026-11-16, FN):** N renamed copies of a member function in one file, one per
  form, compile once and objmatch each; ignore the `__LINE__` rows between them (a FAIL_IF / G_ASSERT line added
  or removed shifts every later `__LINE__`: it cost FN 7 pairs before the fix).
* **A callee with several or ambiguous client patterns is credited only through an exact caller (2026-11-16,
  IB2):** appfile.py match calls it EXACT or NOT EXACT without saying so; the inline-budget list's 0x7099F0, the
  musicmanager four and 0x56CC30 / 0x56CD50 stayed untried because their callers are parked. Look at the caller
  before spending forms on such a callee.
* **appfile.py includes:** `-I auto` is the default; an explicit `-I` list without `auto` sends no headers to
  the VM, so a VM holding an old copy fails with C1083: add `-I auto` to the list. A header's relative includes
  resolve from the including file. Where a client/ draft may sit (conflicting reports, unresolved): in
  `.work/<id>/client/` so `..\shared\` resolves; under `.work/<id>/m/` (resolves and compiles while a verify
  runs); or only inside app/client (under .work it failed with C1083). A gameedit draft's relative include is
  one level deeper (`..\..\..\wwlib\nstrdup.h`; reported before `-I auto` became the default). An explicit `-I
  app/client ...` list failed on co.h's `..\packets\` include. Edit the tree header, not a copy, for a header's
  own relative includes. A draft-folder copy of a shared header can't override it when its include guard is
  already defined: give the copy a unique name and `#include` it on the draft's line 1. A scratch header beside
  a marked copy stays on the VM after you delete it locally, and the next match fails with C1083: put an
  unmodified copy back. Reported before `-I auto` mixing (not rechecked): avatar.cpp needed `-I
  C:/EnBDevelopment/SDK/radtools/include_enb -I C:/EnBDevelopment/SDK/directx8/include` (mss.h), an app/shared
  draft needed `-I wwlib -I ww3d2 -I wwmath -I wwdebug -I wwsaveload -I wwaudio`, and concurrent runs on sibling
  drafts failed at random with `..\audio\surfacetypes.h` not found even with distinct `ENB_AGENT` (run them one
  at a time).
* **asserts.txt and funcmatch take the nearest preceding path, not the function's `__FILE__`:** a string at an
  object's edge, or in a shifted run, is filed under the neighbouring file. Check an attribution against the
  neighbouring rows' line numbers and the `__FILE__` the function itself pushes (`client.py refs` on the
  string). Known shifted runs: around
  0xB71324 and 0xB7CB6C-0xB7CD30 (filed under ui_buff.cpp, ui_chat_panel.cpp's). Example: 0xBA8FE8 / 0xBA9018,
  listed under chartemplate.cpp, are chat_defs.cpp's (0x830770's `__FILE__`).
* **`explain.py OBJ 'Class::name' ADDR`** takes the function whose mangled, demangled or bare method name equals
  the argument, and falls back to substrings only when none does. `--n` is the candidate index among overloads,
  not a row count (out of range lists the candidates); `--window 200` shows a whole function.
* **explain.py's client window can run through int3 padding into the next function or stub,** inflating the
  residue and naming another function's lever (773 client instructions against 388 real): trim the window to the
  function's end. The same stop hits capstone sweeps (it ends at int3: sweep across the padding), `90 90` after a `ret` looks like fall-through, and `.debug$F` relocations look like calls (2026-12-11, uncalled.py). The same span can hold an atexit `$E` destructor the importer has not recorded (`crt_registered_starts` misses atexit registrations through incremental thunks, `j_atexit` 0x75E076: `$E138` 0x75E6B0 and the 0x190-byte int3 run before it sit inside 0x75DEE0's span and add 422 rows): check objdiff's raw rows before trusting a masked count. False classes: 'relocation: X vs Unknown_X' can be a symbols.json naming difference, not code
  (Fail_If_Report 0x4E9450); on a draft with an assert it prints "relocation: string differs" (the draft's own
  `__FILE__`) and hides the real class; a static's atexit `$E` shows as a relocation before the real class;
  and libc names in symbols.json can be wrong (0xA297A7 `_wcscoll` is `strcoll`; 0xA27B12 / 0xA284C7 `_wfopen` /
  `_fwprintf` are fopen / fprintf): check a libc body before relying on its name.
* **On a big function objdiff's similarity hardly moves:** (appfile's `none` / similarity can also come from relocation-only differences: count the non-REL `*` rows in `--diff`) read explain.py's instruction count and
  register-masked residue instead, and compare the call relocations per callee (`objrel.py`) to see which callees
  inline. For a function with a different instruction count, `.work/t20/align.py` lines up explain.py's
  `--window` columns.
* **objdiff.py display:** it prints every relocated call as `call REL`, so an IAT `call dword ptr [REL]` always
  shows as a mismatch even when the bytes are equal; it stars a row whose relocated immediate is 0; a file-static
  reached by displacement (`[GutterColors+8]`) shows unrelocated. More in tools/re/README.md (Quirks). `or eax,-1` shows as REL (O1, 2026-11-14).
* **objdiff, `appfile.py --diff` and explain.py mask targets and literals:** "identical" there while objmatch says
  `none`, or a similarity like 0.78 with every visible line equal, means compare raw bytes
  (`.work/pk2/patcmp.py OBJ SYM ADDR`): a jump displacement (two `je` to a shared exit), a `jl` against `jb` (a
  starred masked line; a filter dropping `REL` lines hides it) or a literal (0x3DCCCCCB against 0x3DCCCCCC; `""`
  against `" "`: compare the string's address) was the whole difference. explain.py's `identical` and `branch` classes at a masked 0 were not exact either: stack offsets and jump targets were masked, and nine such functions were real stack / jump differences; its `residue_raw` counts stack offsets unmasked and no longer calls a stack-only difference identical, so rank and credit by `residue_raw`. objdiff's similarity counts REL-masked lines (0.87 was exact): read the starred lines that are not REL.
* **objmatch finds symbols.json at `__file__/../../docs/data`:** a copy of objmatch.py outside tools/re silently
  runs without symbols (D80 and the self name do nothing; false "losses"): measure variants from inside tools/re.
* **`tools/re/symbols.py` with no arguments refuses** (it used to regenerate symbols.json, ghidra_symbols.py and
  coverage.md without any object's names); a regeneration is the coordinator's (3.4, symbols.json regeneration).
* **Check objmatch's status of the STL helpers a caller should call out of line** in your variant's obj before
  working toward them: `multiple` (identical client copies, e.g. `vector<RefCountPtr<T>>::insert` 0x47D690) never
  becomes a pair, however byte-identical; only the caller itself can gain.
* **variants.py:** workers can hang on ssh to a VM (50 minutes seen): kill the tree, remove the round's `.claim` markers that have no result file, restart (it resumes from results.d). A NOT EXACT note is often followed by an address-only `// 0xADDR` line, or holds the function's only address marker: a blanking script keeps both; `--fit` squeezing a brace onto the signature line can break exactness. Use `variants.py try --fit` (it keeps the definition's line count and puts each assert on its
  line). When applying, restore every touched line, reproduce the line counts with blank lines after the function
  (in the file's padding), not the fit's packed braces or `#line`, and re-add the `// NAME` tags and address
  comments variants drop. `try` compares one object's exact set by address: a filter, never verify or pairs_cmp;
  every applied variant goes through the full verify (a gain-only try lost another address outright).
  Byte-identical twin functions report losses and gains: apply the form to both. Distrust an 'exact' that needs
  inline asm (D70); don't apply a gain-only variant that lowers its own function's similarity by more than 0.1; a
  stash in docs/attempts holds one function at given lines: check they still hold it before splicing. A best form stashed there may never have been committed: compare the tree's residue with the attempts row before a round.
* **tryv2.py:** its single-file verdict on register allocation needs the full verify to confirm. It refuses an anchor that occurs twice. It writes tree files with `open(..., 'w')`: a concurrent
  reader makes it fail (OSError 22 / PermissionError, also while restoring), later variants are skipped silently
  and a variant can stay in the tree file: check the log's variant lines and grep / `git status` after every run.
  It deletes its variant objects (`.work/lg3/keep.py` keeps each .obj); copy `tryv2-base` objects out at once
  (shared between builders). To try a shared header's macro without touching it, copy the header into a private
  folder with the same include guard, replace each compiled file's line-1 comment with `#include "<copy>.h"` (no
  line moves) and pass `EXTRA_INC = ['libs/sgistl', '<folder>']` (`.work/fi1/v2.py`); other builders never compile
  a half-done header.
* **Other variant runners:** tryvariants.py edits one top-level library file and refuses app subdirectories ("no
  such file in the tree"; tools/vc6/README.md): use tryv2.py, or `appfile.py match --pool` on an untracked marked
  copy next to the tree file (`X_v.cpp`; ~16 s a variant, no importer lock; delete the copy before verify, or
  verify compiles it too). With `#define private public` members mangle as public (`QAE`), and objdiff needs that
  name. To probe several forms in one compile, add members V1..V6 to the draft's header copy and objdiff each
  (each counts as a form, D141).
* **Text appended by a script:** text appended to an `#include` line is dropped by the preprocessor, and text appended after a
  `//` comment on a header line is commented out (tryv2 helpers): add a line, then check `__LINE__`; a tryv2 variant replaces the whole file
  when its anchors repeat in it.
* **names.py run while a tryv2 variant is in the tree** writes the variant's line numbers into not-exact.md: rerun
  names.py on the restored file before committing.
* **attempts.py:** never split attempts.csv on line endings (its rows hold quoted multi-line text; one split
  truncated 157 rows): use attempts.py or the csv module. `check` matches by unqualified name: a new file's `Unknown_2C` / `Unknown_60` are flagged against other classes' parked rows (false positives). `record` takes `--score` float, `--forms` a count,
  `--stash` (function only), the description in `--evidence`; it has no `--lever` (`check --lever` has) and
  refuses a `--blocker` outside its classes (no class for "identical copies waiting on a tie-break": use
  `relocation`). `check` matches by bare member name across classes, flags any address named in a comment, and
  reports pk.h's parked 0x8770A0 for every packet file (`--ack 0x8770A0`). `--stash` writes an untracked
  docs/attempts/<ADDR>/NAME.txt: add it to the commit.
* **Sweeps: take addresses from attempts.csv or the NOT EXACT markers, not gaps.py:** its app pairings are often
  wrong (a 2-3 instruction client window, or a neighbour's address); see tools/re/README.md on gaps.py.
* **References through incremental-link thunks:** vtable slots can point at thunks (0x40xxxx; the packet
  factory's `Process_Packet` slot +0x08): resolve them with `ClientImage.incremental_thunks()` before looking the
  target up. `client.py refs` and clientimage.py's `dword_refs` miss a vtable's reference to a function the table
  holds through a thunk: find the E9 thunk first, then references to it. Live or dormant code: look for call,
  jump and pointer references to the function and to its incremental thunk (`.work/px2/thunkrefs.py`).
* **Incremental relinks move grown COMDATs into free holes of other objects:** signs are no int3 padding before the start (25 of 18,691 app starts) or functions packed with nop alignment only; such a function belongs to its callers' object and its address is never range or boundary evidence.
* **Two byte-identical helper copies reached from one file are not evidence of two objects:** check for two element types (int / long) first; the tests are the asserts' `__FILE__` address, the CRT group with its guard last, and one template tail.
* **Vtables and .rdata:** count a table's slots up to its 0 entry, not up to the next constant (a subclass's
  float constant can sit right after its own vtable). The pooled empty string literal 0xBDA908 lies in .bss, so
  `ClientImage.cstr()` returns None for it: read "" there. symbols.json can name a base's vtable after a derived
  class (0xAEDE88 is PacketClass's, not PushMessageLinePacketClass's), so explain.py's "relocation" class on code
  that destroys such a temporary is a false lead. Header-local inline `return false` slots are real (textgadg.h's
  0x65C920 "folded"): read the client's slot (`clientimage.ClientImage().u32(vt + 4 * slot)`, then the thunk)
  before suspecting them.
* **Pseudocode and Ghidra:** pseudocode can be wrong (check `client.py dis`); pseudocode.py drops call arguments
  in long functions (0x600000: the pushes in `client.py dis` are the check; in a big function that calls thunks it also
  omits the string pushes: O9, 2026-11-15, every string and argument of the registration reply handler came from `client.py dis`), and a concurrent `pseudocode.py`
  run clobbers the shared `.work/ghidra/targets.tsv` (rerun if "ok N" is short). capstone shows the CRT's
  `fpatan` helpers as plain calls: read the callee's body before trusting a doc's asin / acos. A `__thiscall`
  can be a cdecl free function, and Ghidra can attribute an argument pushed for a later call to the call before
  it: check each callee's `ret N` and the caller's pushes before writing a member. Read a template's value type
  from Ghidra's mangled name (`...I_` is unsigned int: a `hash_map<string, int>` lost two pairs to the other
  instance).
* **`client.py dis` annotates only strings of 3+ characters:** `" "`, `"?"`, `"0"` show as bare addresses; read short strings from the image.
* **A relocation, literal or argument audit run on stale objects or a stale exe reports rows already fixed:** compare the object's (exe's, library's) time with its file's last commit first. An import or call-site count that differs only through `/incremental:no` pruning (an uncalled function's import, e.g. `_AIL_open_3D_listener@4` via 0x9F1820) is no gap: compare against the incremental trial link.
* **A map field's name is not its meaning** (ui_registration 'Next' 0x5FBD30: the radio-driven states could never advance):
  RegistrationButtonStruct +0x04 was named RObj, but 0x5F2B20's stack slot that fills it holds the button's id (renamed int
  `Id`; 0x5F33E0 returns int, still exact). Read the filling function's stack slot before trusting a map field's name (O8, 2026-11-15).
* **Scripts on Windows:** Python's `subprocess` 'bash' can resolve to WSL's bash (empty output): use Git's
  `C:\Program Files\Git\usr\bin\bash.exe` by full path. In Git Bash `cmd //c mklink //J` makes broken links: use
  PowerShell `New-Item -ItemType Junction`. `client.py dis` on a cp1252 console: `PYTHONIOENCODING=utf-8`. Python `open()` without an encoding writes non-ASCII (`§`) as cp1252 on this workstation: pass `encoding='utf-8'`.
* **A reused worktree name finds old headers on the VM:** the VM keeps the files an earlier worktree of that name had, so a bare `#include` can reach a header the commit no longer has (an error path that `git ls-tree` does not list). Use a name never used before.
* **Harness and worktree setup (2026-11-27):** a fresh `wt.py new` worktree has no build/mss32log and an old build/d3d8shot (no texture_life): e2e `--audio` fails at once, copy both (CS10). Python edits written with the default newline on Windows leave CRLF working copies (`newline=''`). `git bisect` on a hangar audio pick is not reliable (the pick varies run to run). Under live.py plain `bash` launches WSL's bash (the cd fails): pass "C:/Program Files/Git/bin/bash.exe" (A15).
* **Live runs against antprox (2026-11):** the live antprox logs opcodes only unless asked: `--antprox-arg=/DUMP:00a3,0004` logs the named opcodes' payloads (RS27, D322); a scenario without an `sb_` / `sp_` / `ui_` / `_` prefix joins the /REPLAY default set (`ui_` keeps it out); editing a hold script while bash runs it re-runs part of the loop. since RS25 (D322, 2026-12-14) antprox places every build's inputs from the wire alike; before it, retail's were placed at its own frames and ours by an estimate, so warp-start jump rates or mob-death distances measured before 2026-12-14 compare retail and ours under different placements.
* **Tool changes:** compare outputs on a snapshot of the verify objects. Starts are verified (D27).
* **Placement evidence from raw scans:** a raw call scan counts the unwind funclets (0xA9F000 and above) as callers (a
  destructor "with 14 callers" may have none in code): filter them. A tree comment that names the next object's first
  address makes that address look like the file's own in an address grep: a mention is not a placement. A scan of a function's
  immediates for source paths can hit by accident (0x449EA0 "references" two files; app-functions.json leaves it unattributed): check
  the assert call. `.inl` asserts (spline.inl) mark template code instantiated in the using object, not the .cpp of the same name.
  The map's function counts can omit `<string>` initialisers and adjustor thunks.
* **client.map stack frames in a CRASH line are a raw stack scan, and some are stale:** confirm a call chain by
  disassembling OUR linked exe (pefile + capstone; `tools/re/client.py` refuses a non-retail exe). There is no
  tool for it in the tree yet (progress.md §4, Tools).
* **explain.py, 2026-11 limits:** it stops at the auxdata.h `__FILE__` string relocation (D41) on co.cpp's finds (use objdiff row counts); its client window overruns a function whose next start is not verified, inflating the masked residue (cut it at the client's `ret`, `.work/nf/ex.py`); and it masks jump targets, so a branch that skips one store reads as "identical once masked" and can be misread as a relocation / slot class: run `.work/JD/rowdiff.py OBJ SYMBOL ADDR` (branches whose targets differ) or `.work/Q1-relcheck.py` first. A NULL test whose `je` jumps past the `= NULL` store is `if (p) { release; p = NULL; }`, not REF_PTR_RELEASE / `RefCountPtr = NULL` (both store unconditionally). Its first-mismatch `[reg+N]` line is not evidence of a wrong member when the blocks are ordered differently: count the displacements on each side first. Its relocation check is lenient (two swapped globals pass when both appear on both sides); a strict per-relocation compare is needed. objdiff truncates long rows in our column, which hides immediates. Look objects up by mangled name, never demangled: overloads pair with the wrong body.
* **`appfile.py match`, 2026-11:** it prints nothing / "0 of 0 markers" for files whose functions carry `// 0xADDR:` comments and no `// @0x` markers: run objdiff.py on `.work/<ID>/appfile/obj/<file>.obj`, or add the marker in a draft copy. In its exact list, dead `vector.size()` reads add template instances (_Ucopy, _Ufill, insert) as "exact": other objects' copies, not gains. Further (2026-11-30): its key count differs from verify's (shiputils -13, sbaseview -15, sclient -17 keys), so it calls a function lost that verify keeps; it reports `$E` initialisers, `ctype::id`, 10-byte inlines and `<string>` guard initialisers as lost or short (compare with an unedited baseline match, not with the client); it cannot compile ambientsoundmanager.cpp (its include search misses wwaudio / ww3d2); do not wrap `--pool` in `timeout` (the kill while it waits for a VM reads as 0 exact).
* **names.py** reads `// NAME 1: neutral` after a `static std::string X(...)` declaration as naming `std:`: use `// NAME 1 [X]: ...`.
* **Crediting-tool scripts hard-code a worktree:** a crediting session's measure.py / census.py carry `MREPO = .work/wt/<id>` of the session that wrote them: set it to your own worktree before running, or they read another tree's objects.
* **Census `credited_callers` counts the client's callers of the uncredited address, not the tree's callers of the symbol:** bound a location source by client call sites.
* **Reading verify's scratch objects while a verify runs in the same worktree fails:** verify rewrites `verify-<lib>/*.obj`; run census.py (or anything that reads them) before or after, not during.
* **A vtable slot that names `??_E` is often a weak external of `??_G`:** match on `??_G` as well, or the virtual destructors are missed. In a .obj's relocations that symbol is storage class 105 (weak external): a filter on classes (2, 3) drops it.
* **`objmatch.same_copies` read a vtable starting with thunk 0x406573 as the C string "se@":** the identical-copies check should compare relocation targets (switch USE_VX_SAME_TARGETS; check objmatch.py has it before relying on it).
* **`tools/re/test_objmatch.py` tests rules on invented cases (2026-12-08):** a case pinned to a real function of build/app/obj went stale with each rename, edit or new rule (19 stale at once), so those are gone. Give a new rule a small made-up case and the near misses it must refuse: verify's pairs show a rule that loses functions, but one that credits too much looks like a gain there.
* **`vtables.py` insert / delete lines can come from duplicate labels in symbols.json** (two names at one address, an identical copy named by vtable slot): check the slot counts and the client's call offsets (`client.py dis`) before changing a library header.
* **A vtable alignment between two candidate slot orders can look proven when both put the same kind of stub (`ret 4`) in the checked slot:** check every slot's body. symbols.json's vtable-proved slot names then carry the wrong order and lose pairs when the header is fixed, until `replaces` rows are added.
* **Tool arguments:** `verify.py --pool` takes an integer (the VM count). `appfile.py match --diff` needs the full `Class::Method` name and a `// @0xADDR` marker on an existing blank line (a new line shifts asserts). It cannot find operators (`??_5`, `??U`): use `objdiff.py .work/<ID>/appfile/obj/X.obj MANGLED ADDR`.
* **Unwind funclets show a function's local `RefCountPtr` types:** N funclets jumping to one destructor means N locals of one instantiation; use them before retyping locals. To find which function owns an EH funclet, `client.py refs` its handler stub (`mov eax, FUNCINFO; jmp CxxFrameHandler`); a constructor's and destructor's funclets sit side by side.
* **trybatch traps:** a file's NOT EXACT markers go stale when a later edit fixes a function (half of one brief's list was already exact): `trybatch.py base` each marker before a round; form names that differ only by case share one overlay folder on Windows and mix their results (the tool now refuses such names); a variant that changes the line count shifts later `__LINE__` (put dead forms on existing lines; the tool flags the shift); a header hunk appended after a `//` comment is commented out; an overlay is bypassed when another tree header includes the edited header first (client.h via sclient.h): move its `#include` to the top of the unit in the hunk and add a control form with the swap alone; a draft header reached through another header needs a no-op hunk on every intermediate header (the symptom is C1083 or a compile that shows no change: the tree's header compiles silently; a co_data.h form needed them on the includer co_data.h and on g_assert.h), and a draft-folder header copy does not shadow a quoted include from another header; hunk anchors must be unique in the whole file and stay unique after the earlier hunks (hunks that overlap fail); a hunk on a header alone is ignored (add a no-op hunk on the .cpp that includes it); a variants file must be self-contained (no exec of another variants file; chain with `rsplit`); the masked `res` can rise as a form nears the client (read objdiff and compare region sums); two threads on one VM collide on sync.tar; `listing.asm` is written only with `--slots`; region diffs are kept only for the best form (`trybatch.py regions` on that form's object); a form that changes a function's mangled name makes trybatch fall back to another function's marker (silently, a same-named overload's too), so it measures a different function (use `trybatch.py regions OBJ MANGLED ADDR`); `identical` masks branch targets; a lever's cost to another instance in the file is invisible to its single-symbol measure (sweep the file with appfile); names from attempts.csv go stale (pass an empty `SYMBOL`, which fails on an unmarked function: mark it first); SYMBOL resolves on the base object and reuses its mangled name, so a form that changes a signature fails "no such symbol" (change the tree first, then empty SYMBOL), and a new function absent from the base object reports "not in the object" for every form (measure with `trybatch.py regions <form>/obj/X.obj MANGLED ADDR`); a header with relative includes fails to compile in the overlay (use a same-depth local copy in the .cpp); the whole-function `res` can jump while the per-region sum is small when a block moves (check the spans), and masked 0 can hide raw x87 rows (measure raw too on near-exact functions); wildcarded relocations make same-shape initialisers all match. Header forms for app / shared / auxdata headers fail on their sibling relative includes: edit the header in your own worktree with no other batch running, `trybatch base`, restore. A header member added to a widely included class can flip another file only under verify (`--file-check` cannot see it). A variants helper module named `grp` shadows the stdlib; two runs of one variants file started in the same second collide on the batch directory. A hunk's anchor is the tree's text: after a commit re-anchor it, and an anchor that repeats in the file fails (anchor on the whole function's text). trybatch's base compiles at a key count 16-19 keys below verify's (cause unproven): it cannot measure residue windows, and its file check is no evidence for a co / sclient gain (predicted pad gains were not gains under verify): decide with `keyshift` or verify. `--only` still compiles the base; trybatch and a probe script on one .cpp race (run one at a time); a `TaskStop` on a probe leaves the .cpp modified and its VM leased; a hunk anchor shared by two functions applies to the first, and an anchor on a pragma line that a hunk replaced fails. A hunk appended to an `#include` line is dead and one appended after a `//` comment is dead or C2014 (2026-12-03, F8). The UNWIND flag also catches a residue cut that changes the number of return sites: the profile sample's slot moves with its reference count, so a shared-send `goto` form on a function that has a return per case trips it (0x73B150, S4).
* **trybatch / attempts / commit traps (2026-11-27):** `attempts.py record --blocker` rejects explain.py's `branch` class (FB21; use the nearest listed class). A trybatch form that changes parameter types fails 'no such symbol' (the mangled name resolves on the base); a whole-definition form does not match a signature line carrying a trailing `// NAME` comment: use an (old, new) hunk (FB22); an (old, new) hunk with the wrong tab depth fails 'anchor occurs 0 times': copy anchors from `cat -A` (B31); a helper's text appended to a `//` anchor line is commented out, and a variants generator run with a relative output path writes into the current worktree (FB23). `commit_mine.py --path` does not take the .cpp: the source goes in its own commit, and the credit and its source must land together (B28). A form editing `app/shared/auxdata/auxdata.h` fails C1083 `delta.h` in trybatch (the overlay copy's quoted neighbour includes did not resolve; B39: fixed 2026-12-03, trybatch puts each edited header's tree folder on /I after the overlays, so the sibling resolves). `res 0 ... identical` with raw > 0 is not exact for verify (stack slots or store order): `trybatch.py run --slots` names the variables (FB27). Run `linkgate.py check` only when no verify or trybatch of yours is pending (B35).
* **trybatch, more (2026-11-27):** `trybatch run --only X` swallows the variants path (put VARIANTS.py first); trybatch reads every module-level name in VARIANTS.py (a variable named `FLAGS` goes to the compiler); a slice by a common anchor (`case 3:`) can match an earlier function; a `timeout` around `run --file-check` kills the batch: run long batches in the background with `ENB_LOCK_WAIT=6000`; trybatch prints its summary only when the batch ends (nothing to poll); judge forms by region sums, not the whole-function figure (it misaligns once the call structure changes); anchor a destructor's hunk on its signature line (the body text repeats); a batch whose old text no longer matches the tree compiles the base silently, and a variant anchored on text a later commit changed fails 'anchor count 0'; a form script's `str.replace` of an indented statement can also match a deeper copy (once it deleted `pos += len`): anchor on full indentation and the previous line, and diff behaviour-bearing statements before the commit. The claim runners' stashes are unified diffs in four layouts whose anchors go stale after renames: re-anchor with `genpatch.py`'s rename map, one span hunk per form (`genvar.py`).
* **Renames and thunk names (2026-11):** a vtable-referenced thunk to a `??_G` deleting destructor is `j_??_E` (VC6's weak alias): every pass that derives thunk names goes through `symbols.thunk_symbol`; mangle.py's pattern needs the name's start, so strip a thunk row's `j_` first; symbols.json's `name` can be a plain `Class::Method`. Another header may test a renamed file's include guard (`#ifdef UNKNOWN_675120_H`: 102 compile errors): `filerename.py` renames guards everywhere. A generator that builds names by a pattern (pkemit.py's name tables) must follow a rename or the next `generate` undoes it. An access-label edit script reads a label already on the line (`protected:`, a trailing `public:`). A whole-word rename regex in a raw string misses a name after `
` (clienttest.py's stage regex); moved declarations show in declcensus; `.work/im3/namecheck.tsv` predates the tree's names.
* **Reading a list or an anchor (2026-11):** a list's ours column taken from symbols.json can be stale while the source is right: compare against the objects (`sigaudit.py --refresh`). A confirmed single-slot anchor can be a chance hit a sibling form fits as well: test a family-wide alternative's near part before using the anchor as a reference. `loop.py` appends only its own hits: a separate `gapguess.py test --out` run's hits go in with `loop.append_hits`. A const on an inline in a widely included header (SignalMap in unknown_signalbase.h) flipped register / order ties in three files that never call it: measure header renames with build.py objects, not appfile.py match. `symbols.py --apply-named` rewrites ghidra_symbols.py wholesale when HEAD's copy is stale.
* **gapguess.py / loop.py (2026-11-30):** `gapguess.py test`'s summary overstates "confirmed" after a cascade (reload the state); loop.py appends to docs/data/thunk-name-hits.tsv even without `--write`: never run it in the main tree.
* **Name searches by hash (class, slot and family names), what misleads:** a hash tie proven on a few slots need not hold on the others: test a tie over the whole role (a name tied on 3 slots was near on 3 of 14; the partner of an independently found name wins). Quote a family's chance against the smallest vocabulary tier that holds its hits, with that tier's own count (adding synonyms grows the union: 8.4e-5 became 1.1e-4), and call a family proven below 1e-4 only when the shift null gives no such family and an independent vocabulary finds it too. Class names missed by an `InterfaceClass` dictionary are two-word compounds in no identifier list (`Combobox`, `PDA`, `MFD`) and abbreviations of the client's text ('GM Edit Player Inventory' is `GMEditInv...`): search word pairs and triples with the bare `Interface` suffix and vary the words. A probable name applied to a neighbouring slot narrows that slot's window (`Push_Name_Value` took `Store_Value` out): re-test families against the current state, not an older hits.tsv. Role groups read from header comments count as fixed before hashing. A parked-row exhaust (every signature edit under one hash) adds nothing without other names.
* **Rename scripts (class and slot renames, G1-style passes):** skip the `was OLD` text in tags (`(?<!was )`); match decorated names with `(\?\?_?[0-9A-Z]|[?@VU])OLD(?=@)`; a script that skips symbols already holding the new token adds no symbols_named rows on a re-run after `--apply-named`: reset docs/data/symbols.json with the script's inputs. `grep Set_Render_Obj` also hits `Set_Render_Object`: use `-w`. declcensus counts locals and params on lines a rename touches (call sites): tag them `// NAME 2 builder`. `verify` rewrites docs/data/called.json: commit it with names.py's output. A file rename makes `budgetdev check` read the renamed file's devices as all new (it now follows `git -M`), and `filerename.py` does not update budget-devices.json (`budgetdev scan` does); it also rewrites the old stem as a whole word everywhere, so a file whose stem is a plain word moves by hand, and a rename to a stem another header already uses renames the include guard: grep the libraries for a same-named guard first; a class-renames.tsv row needs the state's original column (stale-pass slots have none). `TS/stale.py` writes a fixed output path (it overwrote the state's stale list at the run head): check what its output path holds before running it. A slot rename on a class renamed in the same pass: merge the slot into the class's symbols_named row (the rows keep the new class and the old slot name), do not add a second row from symbols.json. On-order Interface ctors take `LayerClass &`, not `*`: a ctor miss on a `LayerClass *` row means the parameter type is wrong, not the class name.
* **trybatch, budgetdev and claims, small (this run):** a form that is base-identical appears only as an `identical to base: NAME` line under the table (grep it); the summary residue in a multi-function batch is ADDRESS's only: read each form's file-check lines. `budgetdev measure` on a tree with an edit in flight reports an error or a false 'free': measure a quiet tree (devices also go free as the tree changes: re-measure at the run head). `run_branch.py claim` runs from the main tree and cannot claim a function with no `// 0xADDR` line; `attempts.py record --stash` from a worktree needs an absolute run-folder path; never `git stash` in a worktree while its verify compiles (a stale lease stays on the VM).
* **trybatch.py compiles the tree of the path it is started by:** run from the main tree's path it compiles the main tree and ignores the worktree's header hunks, so run it from inside the worktree. Even there a header hunk can fail to take effect (an indirectly included header is ignored unless the including header is overlaid too): measure a header-dependent form in a worktree whose header edit is committed (`trybatch.py base` shows it). trybatch also reads stdin: give it `< /dev/null` inside a `while read` loop.
* **trybatch's header overlay can miss a function-order change that a real compile shows:** a header edit that reorders COMDATs (an in-class constructor, a moved inline) reads as no change in the overlay; judge order with `pchorder.py` variants or a real build.
* **A trybatch row count can run past the function's end** (0x68F510: rows beyond the last instruction): check the rows ours / client before reading the count.
* **trybatch / regions / seq details (2026-11-26):** trybatch's obj lives under `<worktree>/.work/trybatch`; `regions.py --show` takes the number without the `r`; a heredoc replace in a variant file mangles `\n` and `\t` (so does `sed -i`: `\n` becomes a real newline) (write the variant with a script), and an anchor matches deeper indents too (prefix it with `\n`; blank-line runs are stable anchors); `FILE -1` on a template copy is the file-end inline state; behaudit's rel flags pair 'inconsistent' rows wrongly in long NOT EXACT functions; `seq.py`'s byte scan reads 0xE8 inside `mov ecx, imm32` as a call (use capstone). A trybatch anchor must be unique in the file (a repeated one hits the first site, not yours).
* **tryv2 under a busy importer lock:** a run that times out while queued for the lock runs nothing, and tryv2 gives up behind a busy lock: use `appfile match` on mark.py drafts. A variant that adds lines shifts later `__LINE__`.
* **appfile match on a library file** uses the app's /GX unless you pass the library's own `--flags` (ww3d2's); explain.py needs a virtual's UAE decoration to find it. Parallel appfile runs need distinct `ENB_AGENT`, and `$(... &)` drops it.
* **budgetdev.py: a device that is free for the exact functions can hold a NOT EXACT function's cut** (an optdlg device was dropped by an apply that measured exact pairs only): measure every function's residue in the file.
* **Tool traps seen once:** `budgetdev.py scan` (and `table` alone, which writes empty files) rewrites the generated budget-devices files (do not commit them mid-run); it counts any comment containing 'budget' or 'dead' as a device, measures stale after an edit (`freeset` keyed by the old lines), and in a worktree writes 0 measured: regenerate in the main tree at the handoff. `attempts.py record` rows written in the same minute collide (pass `--date`); `claims.py` says "all exact" for library rows the ledger lacks; declcensus reports a duplicate-parameter false positive and its `--changed` must run against the merge base; symbols.json's vtable-derived names cannot confirm a slot.
* **Stuck functions, patch transforms and slots:** a patch transform's float-copy state and SIB operand order flip with ANY change to a local of the loop or to the inline count: read regions, not totals; a right form can score 100-200 worse alone and hit only after a neighbouring temporary is right. A masked residue of 0 can hide swapped operand cells: the slot table or raw rows show it. A frame equal in size can be an accident: compare slots. A named local of a block does not share its slot with another site's temporary; `??_H`-built temporaries share by lifetime. trybatch prints slots only for the best non-base form (`trybatch.py slots` for the base).
* **trybatch, symbols and anchors:** a renamed symbol (template to plain class, changed return type) shows "COMPILE FAILED: no such symbol": measure with `trybatch.py regions OBJ <new mangled> ADDR`. (2026-12-04, cg1) Any form that changes the function's decorated name (signature, scope, return type) fails this way: measure it with `explain.py` on the form's object under the new mangled name, or with a full verify. An overloaded SYMBOL can resolve to another class's method: give UNIT = FILE. A header hunk does not reach a header included by a quoted same-dir or relative path: add a no-op hunk on the includer, or test as a file-static inline first. A single-line anchor that repeats fails "occurs N times": anchor on the whole definition. `SYMBOL=''` fails for a function the base does not emit. A relative variants path resolves against the worktree: pass an absolute path for a script kept in the main tree's `.work` (`attempts.py record --stash` resolves its path inside the worktree too). The overlay compile does not reproduce every function (a frame 0x30 against verify's 0x20): measure those through verify only. A variants file may `open(FILE)` the tree's source and use a whole function text as one anchor (regex-wide rename forms); written in Python, escape `'\\0'` (a single backslash writes a NUL byte, C2137). trybatch and verify compete for pool VMs.
* **trybatch, more:** a form named like a Windows device (`aux`, `con`, `prn`, `nul`, `com1`) fails every compile (C1083 'Local volumes are required'); `--no-lease`, or `base` without `ENB_VC6_HOSTS` in the same call, uses every VM in `vc6_hosts.json` (others' leases too), and `base` leases even with `--no-lease`; FLAGS apply to the base too (no non-/YX twin in a /YX batch). An overlay header is reached only if the draft or an intermediate header includes it: give every neighbour header a no-op edit (`auxov.py`; `unknown_signalbase.h` is never compiled from an overlay: edit the worktree header), and a header FILE the unit reaches through another tree header first (duration.h via delta_interpolator.h; expr_math_builder.h needs no-ops on expr_math_int.h / expr_math_float.h) makes every form read identical to base: measure with a verify plus objdiff on the verify-app objects. `fnorder.py .work/trybatch/<batch>/<form>/obj --unit STEM` measures a form's order without a verify (a single-object folder lacks the neighbouring units: compare only within one batch). Do not edit a worktree while its verify reads it. A clean textual merge of two forms of one big x87 function can be worse than either and inline a COMDAT helper the file needed out of line (pairs_cmp shows the helper lost): trybatch each half before keeping the merge.
* **budgetdev, declcensus, attempts, small:** a D302 mark on a line with several functions fails declcensus / the preflight (duration.h:38's three functions); budgetdev does not split a second mark on one line into its own row ('dead-call x2'); a comment still naming a removed dead read keeps its register row unmeasured; a template helper's out-of-line client copy counts as client evidence by name (a bare name only inside the unit's own address window, a qualified name globally); `attempts.py record --forms` takes an int, `--blocker` a fixed category, `--score` 0..1 (residue goes in `--evidence`); a naming tag's `[..]` list precedes the `:` text, one entry per repeated declaration on a line; a class rename leaves that class's symbols.json names stale (grep symbols.json for the class first); moving an include out of a header breaks units relying on it transitively (compile every includer before the verify); `git apply` inside a scratch folder of the repo silently skips the patch (paths resolve against the repo root): use `patch -p1`; a file named `grp.py` beside lab scripts shadows Python's `grp`.
* **Tool traps, small:** `declcensus.py --changed run/<date>` counts other builders' landed lines once the run branch moved: pass the worktree's start commit. `notexact.py`'s MARK matches prose "NOT EXACT": write prose in lower case and put the address right after the marker. `attempts.py record --stash` copies under the base name and overwrites a same-named stash: use unique names; `attempts.py check ADDR` crashes (it reads a path). `keyshift.py` caches in `.work/keyshift/<stem>/shift.json` across edits: delete it before re-running. The main tree's `build/app/obj` can be days old: scan the newest `.bo` objects or the verify's temp folder. `run_branch.py claim` refuses library addresses ("0 functions, all exact": its index is app functions only). Before a rename, count uses with `grep -rnw -e A -e B app tests stubs | cut -d: -f1 | sort | uniq -c`. `attempts.py list` rows: the library is column 2, the status column 3.
* **Header and member traps:** including `sbaseview.h` needs `fontsys.h` first (RefCountPtr<FontSys> members, C2027). A raw-pointer stand-in member turned into a RefCountPtr adds a `Peek()` per access and can spend the inline budget: use one Peek per object with locals. explain.py's "relocation ... a different declaration?" can be a stale symbols.json vtable name (source "vtable"): check rtti.txt and class-renames.tsv before proposing a rename.
* **behaudit.py (tools/re, the standing literal / relocation / argument audit) and client.py: what they cannot see:** the R5 / R6 masking never aligned switch jump rows; pairing by demangled name mixes overloads (and `client.py dis` names a thunk by its demangled name, overloads alike); the data check compares only up to the next symbol, and datacmp compares function pointers raw. D185 variant stashes (`seeds`) go stale after renames: re-run the check before adopting one. A 2-byte change in a function's length moves the filler before its jump table.
* **A stale marker plus its blank padding is credited to the next function** (galaxy_map_render's blanked markers): check the neighbour's pairs after blanking one.
* **Thunk-order names (tools/re/thunknames, binary.md §5.11):** (a) find or rename a class inside a decorated name only
* **Names the matcher cannot tell apart:** `strcoll` and `wcscoll` are byte-equal apart from relocations, so the matcher can pick either name: read the callee (`strcmp` + `__crtCompareStringA` is `strcoll`). `Create_NEW<T>` and `Create_Get<T>` compile to the same bytes: objmatch's exact name for such an address is not evidence; test with `thunknames/tryname.py ADDR --name SYMBOL`, then a `replaces` row. `fnorder.py` places a multi-address symbol by its unit window or lists it ambiguous, so identical-code COMDATs no longer show as false out-of-order entries.
  with `tools/re/thunknames/mangle.py`: a "not after an identifier character" boundary misses the class after `??0` /
  `??1` / `??_G` / `??_E` and after its type code (`PAVFoo@@`), and a plain `replace(old + '@')` renames inside
  longer names (`GuildPacket@`) and the method name (`?Foo@Foo@@`); both missed cases cost ~840 anchors on
  2026-11-26. (b) Never accept on a modelled chance alone: score every kind or round against a null (random names,
  the window shifted, or other classes' candidates), seeded deterministically (Python's `hash()` of a string is
  randomized per process). (c) A deleting destructor has two spellings, `??_G` and `??_E` (often in two slots): test both.
  (d) A class confirmed on a few slots may be a split of two retail classes: an anchor that still spells our class
  name means do not propagate the rename (`propagate.py`).
  (e) Vtable families are per index (`vt.families`): two vtables are the same virtual at index k only when joined by
  an entry shared at an index >= k, or below the length of the shortest vtable holding a shared entry. One
  family over all indexes (union-find on any shared entry) joins every RefCountClass descendant through
  `Delete_This` at [0] and hands Policy's `Evaluate` the mappers' `Get_Scene_ID` (2026-11-27; tier1a's templates
  and tier2_methods' override groups both used it).
  (f) (2026-12-04, cg1, udpn) wlib's `bit8` is plain `char` (mangled `D`), not `signed char`: a thunk-hash test of a `bit8` return must spell `D`. LINK's hash is weak in the name's tail (a return letter 3 characters from the end moves the bucket a few places), so return-type variants cluster and a near hit of a no-argument member's return letter is weak evidence (Pump `QAEXXZ` / Pump_Connections `ABEHXZ` were near-neighbour false hits; the bytes' `bit8` `QAEDXZ` hits).
  (g) (2026-12-08) LINK's hash forgets: two names that differ only at the front of a long decorated name often end in
  the same bucket (a method name before a template's or an overload's long tail). One method name that hits 12 of 12
  instantiations after a search of millions is one of about 20 well-formed aliases: accept it only from a short list
  written beforehand (Get_Type, Execute) or when its meaning settles it (Get_Subject_Type). Class names sit in
  several different prefixes per class and do not alias (combosearch.py's control). (h) A round's scorer must not
  accept an earlier round's candidates: they were judged then, and at-chance hits come back as new ones. (i) After a
  source rename, put the new decorated names into symbols.json before the verify's match: short functions are credited
  by symbols.json's name, and read as lost otherwise (about 30 on 2026-12-08). sigaudit.py without build/<lib>/obj
  silently compares symbols.json's old names: copy the verify's objects there first. (j) (2026-12-13, IM9) Correlated hits of one prefix inflate combosearch's odds: require hits across prefixes. Name a family through its common prefix; vary access and const together.

* **budgetdev.py (2026-12-03 night):** `measure` / `apply` cut at the character offsets stored in budget-devices.json: after a source edit they are stale (false 'free', broken compiles): `scan` first, or read each form's diff; a bare `scan` / `measure` rewrites docs/data/budget-devices.md / .json: `git checkout --` them before committing. 'Free' counts pairs only (`nearmiss` measures residue: a not-exact host can lose residue, C5 / C13), and `measure`'s 'identical' compares only the measured function. It removes only the first statement of a multi-statement dead-read line (D14). `scan` once missed a bare member-read statement (`p.X;`, D18), the kinds comma read, `max_size`, set-never-read local, static helper, layer comments (D9), header-declared addresses and statements after a return (T1, T2 added them; T2 also fixed the mark-text address leak and the 'polygon budget' false positive). `check --since REV` from a stale base counts others' devices: pass the base commit (D16). The committed budget-devices.json lags the tree (578 rows against 656 fresh): compare fresh scans. A mark outside a comment is not seen (`marks_of` now warns); `check` maps a class renamed by a classrename keep row. Client-evidenced reads go in its EVIDENCE table (Unknown431E30's ctor Is_Active, Reset_Effects' `sub->Get_Position()` 0x941E60, 0x6CA0C0's two Get_Length calls 0x6CA50B / 0x6CA7D7; `check` consults it).
* **A tree-wide rename or uncast that touches a `device (D302)` line reads as ADDED in the device check:** the renamed device looks like a new one; skip such lines in the script, or get the rename into budgetdev.py first (its MEMBER_RENAMES table; a renamed holder, C40 / C41).
* **trybatch `--file-check` (2026-12-03 night):** 'not needed' can still hold under the full verify (0x572040: remove only after a verify shows no loss, C8); '+1' / '+3' can be an address another file holds (0x7E5170, 0x429630 / 0x4D42C0 / 0x79DE00: check in_tree); it is skipped when the target is identical to base (compare the .obj, D19: a form whose target equals base never reaches the file check; use a whole-file exact-set script), and without `--file-check` 'identical to base' covers the measured function only; it calls a function inlined everywhere lost (0x53EB00's sums); a form can change a function that does not call the edited code (D10: file-check always); the overlay misreads some functions (frameint 0x53EB00: 118 against verify's 120) and regions misalign on 0x6CA0C0 (read the bytes). Header hunks on auxdata.h do nothing when reached through another tree header (edit the tree header, measure base); from a worktree run its own trybatch.py (the main tree's compiles the main tree's files, F4 again); do not edit the tree while a trybatch waits for a VM (the base compiles from the live tree, D9); `--show K` is a region index, objdiff.py shows the rows (D2); a script's `str.count` of repeated lines counts non-overlapping (D9). A header inline whose signature changes breaks other files' callers: grep app/ first (verify shows only '2 errors', D11). A worktree verify rewrites docs/data/called.json (restore, F2).
* **declcensus / names.py / notexact.py (2026-12-03 night):** declcensus reads only the last `//` comment on a line: put the `// device (D302)` mark before the `// NAME` tag (D2); two declarations on one line leave the second untagged (D20: a two-name line needs one `// NAME n who [a, b]`); a local's tag with a bracket list reads as a parameter (D15); `--changed run/<date>` counts others' landed lines (builders' 52 untagged in 33 files were base-relative; on the run head 0), and moving code in an assert file makes it list unmoved neighbours (PH5). names.py credits a NAME tag on a dead-read line to `size` (D5). The words 'NOT EXACT' in a device marker add a not-exact.md mention row (D4). A shell `until [ $(grep -c ...) -ge N ]` spins forever when the log is missing (PH). A `// NAME 3` tag needs the agree kind (`// NAME 3 agree <who> [...]`, conventions.md): a bare `NAME 3` is refused (2026-12-03, S4).
* **After a change to a stage-1 stand-in file (fp_tt.cpp), re-derive the stage-1 pad (`stage1data.py code --pad`) (2026-12-12, FC2 / C14):** FC2's new 0x449EA0 form made stage 1's Unknown_08 body 2,800 against the client's 2,784 and the two-stage figure fell 269k until the pad was re-derived (450 -> 431 at FA1, 415 at FC2). Every change to a function whose stage-1 stand-in carries a pad needs the re-derive and a slot check (`slot 3488 ok`) in the same sync.
* **A fix that removes a surplus can lower the two-stage figure by exposing cancelling level shifts (2026-12-12, FO2):** removing the duplicate const `hashtable::find` moved the code start from 0x429640 to retail's 0x429630 and the masked figure fell 693k (3,507,108 -> 2,813,596); the old +16 had hidden +48 (0x479D00), -32 / -32 (Visit_Binary), +32 (0x61BD80), -48 (0x7AD090), so 0x4D0230-0x61BD80 had sat at +0 by cancellation. Diagnose by per-window equality (`.work/coord/eqscan.py`, the level of each window against retail), name the shifted functions, and regain by fixing them; do not revert the correct form (IA's `List<DataNode<...>*>` base and FO2's find landed on the same reasoning, 12-11 C7).
* **Measuring a change against stage 1:** a `.cpp` change outside the stand-ins is a stage-1 pair too; measure it with a stage-1 folder holding only the stand-in objects of the stage-1 tree. The stage-1 tree cannot carry fills (a fill is a stage-1 pair). A `verify` run in a stage-1 worktree rewrites the stand-ins' ledger shards: restore them, never commit them. An object built in a worktree (`ui_registration.obj`) differs from the stage-1 tree's by the source path length: take the stage-1 tree's object (`.work/s1dir` has the old `.work\wt\S1`'s length on purpose).
* **`stage1data.py`'s placeholder lengths move the `.bss` start:** LINK's `.data` group size depends on every placeholder's length, so a stand-in regenerated with other lengths shifts the whole `.bss` with every slot equal (check with `datatail`; `stage1data.py plan --short` gives the client's lengths). Within a unit the `.bss` order also depends on the guard numbers (`$S<n>`) of all its function statics: a counter shift moves later numbers.
* **`bssorder.py`'s faithful compile can disagree with the real build for a `/YX` object, and a structurally right reorder can raise the lane while the region is still off level:** fix from the upstream difference down, and confirm each step with a real build.
* **bssorder.py traps (2026-12-16, bssorder builders):** `check --rename` renames every token of the `.i` (it hits e.g. `empty()`); `check` reuses the cached `.work/bssorder/<stem>/faithful.i`: delete it after a source or header edit; a rename made by editing the source is not mapped to the client's names, so `check` can print MATCH falsely; `bssorder.pairs()` can give one object's `_PermStringInit` to another (check `client.py refs`). It now keys function and template statics by their full symbol.
* **behaudit / callgraph (2026-12-16, audit builder):** a thunk-order rename breaks test_behaudit's fixtures (`rename_coff` keys); callgraph.py's "not-exact" label means symbols.json's source is not exact, not a masked comparison; `build.py compile` takes the files before the options.
* **An empty unaligned `.text` aligns to 16:** an unexplained `int3` run of under 16 bytes in the library region is a library-order question.
* **A regenerated or edited stage-1 stand-in can bring a surplus the cut does not remove (2026-12-12, ID, ui_registration.cpp):** FB3's unbraced `!empty()` made On_Complete call `std::copy<long *>` out of line (the client's one caller is On_Error, thunk 0x41964B the update's last); `--cut` no longer removed it, ui_registration's misses changed and main.obj's `??_Estringdispid` took the freed hole 0x4297B0 (two-stage 2,283,030, imageblockers front broken). The fix is stage-1 only: a forced-inline `copy<long *>` specialization (On_Complete pad 241 -> 223). After any ui_registration.cpp change `textcheck` must show stage 1 one COMDAT short (copy<long *>, today-only); `.work/run-2026-12-12/ID` holds the scripts.
* **Stage 1 compiles the stand-ins against our headers (2026-12-15; before, a header mirror on the branch, IA, IC):** a header change that breaks a stand-in stops `client-exact` with the stand-in named: fix the stand-in on build/2004-02-05. `build.py` keeps stage1.exe for the measure.
* **IB's stage-1 stand-ins can hide a level (2026-12-12, IB, C7):** a missing or stale stand-in (GlobalPlayerStatusPacketClass ctors 0x8667A0 / 0x866870, pkdirlock's ten update-grown functions 0x8816D0-0x882630) hid about 1.5M of the masked figure behind one +208 level; ww3d2 is compiled with `/Z7` (the client keeps aabtree's unread `sign[2]` at 0xB14328 only with debug info; /Zi's shared pdb fails parallel cl).
* **callgraph.py: read a row against the objects it ran on (2026-12-12):** it reads `build/<lib>/obj` of the tree it runs in, so after a landing the main tree shows the old rows until that tree is rebuilt (0x73B150 kept its `missing snprintf` row after cg-pkt2 landed). A run with one library's `--objs` lists `extra` rows for COMDAT copies whose holder lives in another library; run every library before treating an extra row as a lead. Give it a fresh map (`symbols.py --objs ... --out DIR`, then `--symbols DIR/symbols.json`): the committed symbols.json may be a day stale.
* **trybatch.py header overlays are shadowed by the tree's copy when an intermediate header includes them (2026-12-12, cg-ship2, cg-pkt2):** an edited gadget.h reached through sclient.h, or pk_classes.h through `..\packets\` / ui_playeropt.h, compiled the tree's version silently. Overlay the intermediate includer too, or include the edited header first in the variant, and check that one variant differs from the base before trusting a batch.
* **The two-stage masked total can swing about 40k on .reloc alone (2026-12-12, master merge):** base-relocation blocks that run off the client's by a few bytes can realign by coincidence behind another miss; fixing that miss (ui_registration's functions exact) removed the realignment and .reloc fell 236,531 -> 193,559 while .text rose 22k. Judge a change by the .text / .rdata / .data lines, not the masked total alone; `.work/s1reg/cg/reloccum.py CLIENT OURS` shows where the blocks drift.

### 3.7 Harnesses, programs, unattended runs

Builds and links (every program: clienttest, udpreplay, kerneltest, VIDTEST, the POC):

* **`e2e.py --det retail` is not deterministic (2027-01-01):** `retail` starts its two runs without `--det`, so shots and a packet or two differ by the real clock. Compare with `detrun.py`, or
  run each side with `e2e.py run SCN --det` and use `e2e.py compare OURS RETAIL`.
* **Build app.lib before linking.** `build.py link`, `clienttest.py build`, `udpreplay.py build` and the client's
  link take `build/<lib>/<lib>.lib` as they are, and `importer.py verify` does not rewrite app.lib: run
  `build.py build --lib app` (`--allow-dirty` for your uncommitted files) first. A stale lib hides LNK2005s
  and unresolved symbols, shows other builders' committed work as differences from expected.txt, or ships old
  code with no warning (a library fixed in source but not rebuilt: check the function in the exe at its
  client.map address). `build.py link --program client` gives the exe a fresh date with old code inside. A
  dirty tree makes `build.py --lib app` refuse unless `--allow-dirty`, leaving app.lib stale: a renamed
  function then passes the harness build as a gen stand-in ("gen Message_Error") with only an expected.txt
  mismatch. After a file rename delete its stale `build/app/obj/<old file>.obj` (it can still link in). Never
  run clienttest on an app.lib with a failed file (the unresolved list and trace diff are that file's).
  `build.py link --out DIR` reads every library from DIR: copy the whole build/ there. A fresh worktree's check builds every linked library (wwlib's `_mono.cpp` defines `?Mono@@3VMonoClass@@A`), not only app and binkmovie, or that symbol is unresolved. (an exact link in a fresh worktree needs `build.py build --lib wlib`, `wnet`, `wwlib` besides `app`)
* **build.py builds tracked files only** (`git ls-files`). `build.py --lib` refuses a dirty library unless
  `--allow-dirty`; even then a new untracked file is silently left out and a gen stand-in (of its constructor,
  say) takes its place: `git add -N FILE` (or commit it, a detached WIP commit inside the worktree will do)
  before building. A tracked app file you delete breaks build.py's definitions scan (FileNotFoundError) until
  the deletion is staged (`git rm --cached`) (not re-verified since the report). Edits under programs/
  count only once linked: `build.py build --lib app` does not compile them.
* **A worktree has no build/app.lib.** `wt.py new` copies the other libraries, the .dgram captures, build/art
  (MSS32.DLL in it) and build/d3d8shot as the main tree has them at that moment. In a fresh worktree run
  `build.py build --lib app --allow-dirty` (before `udpreplay build` or any link). A worktree made before
  2026-11-10, or before the main tree had the folders, lacks them: clienttest "wrote no trace (exit 3221225781)"
  (0xC0000135, STATUS_DLL_NOT_FOUND); a client replay without d3d8.dll; copy them in. kerneltest in a worktree: pass
  the main tree's build/ as `--out`.
* **Link the programs after adding a function to a library file or touching stubs/ or pk.h** (`python
  tools/vc6/build.py link`): a stub in stubs/app_stubs.cpp that calls RawPacketClass pulled pk.obj and ~280
  externals into VIDTEST, so packet stand-ins go in tests/udpreplay/, never stubs/app_stubs.cpp. A commit
  subject must not claim a program links unless that command ran at that commit. New Win32 imports in app code
  (WinInet) need the library in clienttest.py's and build.py client's `sys` lists; any harness linking
  CordCon needs the old iostream (LIBCIMT); a file-local `Stub_Log_Line` declaration needs `extern "C"` (else
  LNK2005: the generated stand-in collides). Scratch `Stub_Log_Line` calls are never committed. Any program that constructs an SClient needs a stub for the registry read 0x75A280 (D69). A first-call flag in a stand-in's logging must be `static`: a stack flag crashed `Stub_Log_Mark` after 300 s (E1, 2026-11-14).
* **A link with unresolved symbols (the test programs' /force:unresolved) still writes the exe.** A call to an
  unresolved symbol jumps into the PE header: EIP 0x400003 with no caller (the header's bytes pop the return
  address). The client links without /force:unresolved: an unresolved symbol is "client: exe NOT written; N
  unresolved", and the fix is the function itself (rebuilt, or the caller's change undone), never a stand-in. Match
  the unresolved list to its objects (`.work/WE1/coffsyms.py`).
* **Reading a link failure.** One compile error (often C2027 once a stand-in class became real) gives hundreds
  of unresolved and LNK2005 lines, all fallout: read the `cl:` lines first (`grep -v unresolved`). Fixing one
  LNK2005 layer exposes the next. Which symbol pulled an object: `set LINK=/VERBOSE` in the link batch (`Found
  X / Referenced in Y / Loaded lib(obj)` chains back to the program's own object).
* **Shared build/.** `udpreplay.py build` writes the shared build/ and `conn` runs whatever exe is there:
  build right before `conn`, or in a clean worktree. Two `static` tables with the same name break udpreplay's
  single-TU build. A build or deploy fails with PermissionError while another builder's udpreplay.exe or
  client.exe runs: retry after ~45 s.

Stand-ins and gen_stubs (clienttest, udpreplay, kerneltest, the POC):

* **e2e.py (D237, EnB-TestBench/tools/harness/README.md):** every client check builds `--lib binkmovie` before the link, else a stale
  binkmovie lib leaves `Play` unresolved (the stand-in builds made it a generated stand-in and the start-up movie ran
  to its end); `build.py` has no `--lock-wait`; a trigger file
  must be renamed into place; input is tagged 0x5043 and `D3D8SHOT_INPUT_TAG=1` drops untagged input. Counting asserts in messages.log (stubs.log's copy is appended to it): count timestamped lines only and normalise by frames; retail fires effect_description.cpp's asserts 266 / 318 / 348 in the same 4:3:3 ratio, so a flood there is the client's own (F1, 2026-11-14). A recording that starts docked logs no 'Render: Frame Rate' on either
  client (EnB-TestBench/tools/harness/README.md); a ~5700 s session (/play 7's session 5) grew messages.log to 2 GB and e2e.py's in-memory
  Events list until the host ran low on memory (E2, 2026-11-15; progress.md §4 Tools).
  Live runs (2026-11-16, checker, LV): the login screen swallows the first click on the username field (the remembered
  name stays): `_login_live.scn` clicks twice with wait-quiet 0.5, then End + 14 Backspace before each `text`. `e2e.py`
  options (--live, --retail, --instance, --antprox-arg) go before `run`. One admin account on the local Net-7 server:
  two logins collide (no START_ACK, the character starts in space): check tasklist for client.exe / antprox.exe
  before each live run. Net7.exe holds `logs\Net7_server_YYYY_MM_DD.log` without sharing: it cannot be read while the
  server runs; the server is ready when UDP port 3693 is bound (netstat).
* **Live station scenarios (sb_buysell, sb_jobs, sb_manufacture ...):** a job board tab click sends nothing, a row click sends STARBASE_REQUEST for JOB_DESCRIPTION; the board is random (assert one tab, not a row) and Net-7 refreshes it every 5 minutes, empty after a server start; a crafted item's sale answers PRIORITY_MESSAGE; slash commands (/createitem) go out as CLIENT_CHAT; the chat entry does not open while a terminal window is up; vendors refuse their own goods (sell something they do not make). Components, warheads and credits drift between runs: assert deltas, not totals. Run one sb_* scenario per session.
* **Retiring a test program's stand-in must not take its neighbours with it** (deleting a hand stand-in from
  stubs/app_stubs.cpp also removed the CRT wrappers beside it): gen_stubs' generated stand-ins return null, so the
  test program's trace shows it, not its link. The client has no stand-in (one client build, `build.py link
  --program client`): run the e2e set after every landing that changes its behaviour (D237). The reverse: a test
  stand-in for a function written later becomes LNK2005; delete it in the commit that adds the function. A hand
  stand-in of an app constructor emits the old vtable: LNK2005 when the real class is rebuilt, and standins.py
  misses it (S1, 2026-11-14). A move of a function a harness stand-in defines into a real object fails udpreplay / clienttest's link the same way: drop the stand-in (and any clienttest.py regex that edits it) in the same branch.
* **A landed app definition collides with stand-ins** in the test programs' files: stubs/app_stubs.cpp,
  tests/clienttest/client_stubs.cpp and ui_stubs.cpp (the client has none). `python tools/vc6/standins.py
  check` finds them (wt.py bring-over refuses on it); a stand-in that must stay gets `// standins: keep (why)`
  on or just above its line. New callers can also make app.lib pull an object clienttest compiles itself
  (LNK2005 with a clean verify): `python tools/vc6/linkgate.py check` (bring-over runs it). A new app file
  that defines a stubbed function deletes its stub and joins udpreplay.py's source list. A `// standins: keep`
  marker does not help when clienttest links the object itself (it links ui_chat_panel.obj and sclient.obj): a
  real function there that clienttest stubs gives LNK2005, which linkgate catches.
* **A harness linking app.lib can pull in most of the client through one inline constructor:** auxreplay's reference to the DeltaPlayerClass constructor resolved from sclient.obj and dragged in almost all of app.lib (171 unresolved). Link it as the stand-in builds did (auxreplay's build.py entry): logging stand-ins, wlib / wnet and the system libraries, gen_stubs, force_unresolved, MSS32.DLL beside the exe; the client itself links whole.
* **Generated stand-ins answer 0.** A gen stand-in of a bool hook answers false (Pre_Render hides every hooked
  model), of a data pointer is NULL (newly real code that dereferences it crashes: use the tree's symbol, e.g.
  DX8Wrapper::CurrentCaps), of a data global `Unknown_XXXXXX` may really be a library's static or a global the
  client starts at 1 (check `client.py refs ADDR`); an uninitialised gen object corrupts memory every frame. A
  missing effect or control in the POC is most often a gen stand-in or empty body on its path: grep stubs.log
  for `gen` lines called after the screen appears and rebuild those. The reverse also crashes: a 0-returning
  gen stub kept its callers on the "no item" path, and the real function returns data that walks them into
  other gen stand-ins (an access violation in the shortcut bar's gadget constructor): run the in-world replay
  on a baseline exe and on the change before landing. A gen stub returning a NULL `const char *` crashes
  string concatenation. App externs for WW3D statics get no POC stand-in: call `WW3D::Get_Frame_Time()` /
  `Get_Sync_Time()`.
* **A class going real runs its set-ups for real.** They create every window the class owns, so each class the
  tree lacks needs a POC stand-in (a generated constructor leaves no vtable and the POC crashes); once a real
  class replaces a gen stub, its constructor's `new` of a still-stubbed class leaves no vtable: rebuild that
  class's start too, and look for an already exact class under another name. A POC stand-in class a real
  caller reaches needs every virtual slot the caller uses (a proxy button without +0xA4 called 0); slot-window
  virtuals the POC filled with empty windows come back real. Swapping a window stand-in for the real class
  (ui_chat_panel, cpacket) pulls app.lib's window object in: it needs the window's .rdata constants
  (poc_data.cpp, tests/clienttest/ui_avsel_stubs.cpp) and clienttest's fakes of its callees renamed per object
  through clienttest.py's `#define`; run `linkgate.py check` after the switch (an `#include` that replaces
  exactly one stand-in line keeps every `__LINE__`). A `RefCountPtr<T>` member in a header breaks every file
  that builds the class without T complete (clienttest): keep it a raw pointer until the constructor is
  rebuilt. clienttest's fakes must cover every function that goes from stub to real; removing a clienttest
  stub means the test sets the state the real code reads (expected.txt updated).
* **A generated stand-in for a constructor leaves the object without its vtable:** the usual cause of a crash right
  after a `gen X::X` line in stubs.log. gen_stubs also skips some overloads (ENBAssetManager::Recolor_Texture
  0x48B7B0 needed a hand stand-in).
* **What gen_stubs cannot write.** A struct or class by value (parameter or return: std::string, Vector3,
  KernelEventClass, MoneyClass operator+), `std::vector<struct>` (the call links to 0), a Matrix3D return, a
  non-const global object, `const int` data, `const RefCountPtr<T>&`, template-pointer signatures, data
  globals (`--link` skips `MonoClass Mono`). Its output lists them as `// skipped`: hand-write them
  (client_stubs.cpp for clienttest, stubs/app_stubs.cpp for the programs) or compile the real .cpp, and delete
  them when the real code lands. A VC6 member-template stand-in defines the out-of-class specialisations as
  plain overloads in its own minimal class declaration (tests/udpreplay/shipcust_stubs.cpp). It writes pointer
  parameters as `class` (a `struct` parameter mangles PAU and never resolves), one pointer-returning signature
  per name (a void overload such as GadgetClass::Unknown_08 needs a hand stand-in; clienttest.py does not
  apply `link_aliases.txt`), and a second, differently mangled member under `#define protected public` (reach
  the member through a derived class). One compile error in the generated file used to lose every stand-in
  (guarded now).
* **A rename or signature fix strands the harness's stand-ins.** Pointing app code at a library symbol, fixing
  a caller's declaration (the mangled name changes) or renaming a stand-in to the real class leaves the test's
  old stand-in behind: it pulls a library object (LNK2005 a chain later) or no longer intercepts, and the real
  function runs on a fake (0xC0000005). After such a change grep tests/ (kerneltest.py SOURCES, clienttest's
  lists) for the old form and run the D182 check. A stand-in class the tree now declares for real leaves
  clienttest.cpp (C2011). A file-local declaration of another file's function must spell the same parameter
  and return types (`void` vs `bool` included): otherwise it links to a gen even when the real one is exact
  (clienttest LNK1120 on InvDataClass::Unknown_688830). Template bodies added to a header that tsk_login.h
  includes broke kerneltest. The same holds for a header that loses an include: the library link and clienttest still build, kerneltest (or another program that relied on the include) does not, so build every test program (clienttest, udpreplay, kerneltest, auxspawn) after dropping an include from a widely used header.
* **Stand-ins for an object the link already pulls.** A stand-in for one member of an app.lib or library
  object other code pulls gives LNK2005: stand in for every member the program reaches (each WWAudio member
  the new code calls; Play_3D_Sound beside Play_2D_Sound, else all of soundlib.obj links; wlib Wstring
  operators a new app object pulls), or compile the real file into clienttest with the function renamed
  (clienttest.py's APP list), or redirect one call with `#define NAME Clienttest_NAME` in that file's wrapper
  in clienttest.py and define the renamed method in client_stubs.cpp. Hand stand-ins are deleted in the commit
  that rebuilds the function (grep tests/ for each signature, udpreplay included); a faked app function made
  real: rename the fake, then link. A rebuilt callee or gen-stubbed constructor can pull its whole object in
  (hand stand-ins for its by-value-return callees; control_keys_manager.obj needed one); co.obj holds the aux constructors itself (clienttest's `stage_co` compiles co.cpp without the factory 0x6F6000; aux_roots.cpp is retired and its stubs are gone). ui_registration.h pulls in many UI headers.
  clienttest.py strips udpreplay's staged stub of a function that became real. A constant the client's link takes from an
  app file clienttest does not link needs its twin in clienttest's stand-ins.

clienttest (`python tools/tests/clienttest.py build|run`):

* **clienttest's failure layers.** LNK2001 / LNK2005 first; then a missing DLL (0xC0000135 at load, no trace
  file: copy MSS32.DLL or stand in the import, e.g. `_imp__AuthLoginLib_GetComponentFactory`); then a pre-main
  static-initialiser crash (no trace file: a link stub calling Trace before Out exists); then runtime crashes
  in newly real code. After a crash `.work/harness/clienttest/out.txt` is the last good run's; the real output
  is clienttest.out.txt. The crash address prints only when the exe runs by hand; `.work/ct3-dbg.py` (ctypes,
  Wow64GetThreadContext) prints a 32-bit exe's exception address and stack. VC6 with /GX catches an access
  violation in a constructor and unwinds before crashing: flush the trace per line. A reported clienttest
  crash at HEAD in a worktree: check the link first.
* **Rebuilding a callee clienttest drives: run clienttest before landing.** A rebuilt function in an object
  the link pulls runs its real code on the fakes (0x513700 on the fake main view, no StarField). Fakes then
  need the real size and vtable; a table-calling member made real while its object's constructor is still gen
  crashes at run time (verify does not catch it); a gen stub that tolerated a null `this` crashes once real:
  give the test a zeroed fake object. When cpacket.cpp gains handlers, re-run and refresh expected.txt with
  `--update` after checking the difference.
  A real class that indexes a sub-object through a zeroed fake crashes (0xC0000005; DebrisInterfaceClass +0x58 indexes `Fields[Mode]`):
  grow the fake with one zeroed sub-object.
* **linkgate, clienttest and `build.py` build only tracked files** (`git add -N` a new file or commit, then run them; `linkgate.py check` (a foreground Bash call outliving its timeout kills it mid-link: run it in the background) without `--lib X` links the libraries copied into the tree (a worktree's are old): pass `--lib X` for each library you changed. `clienttest.py build` / `udpreplay.py build` with no VM leased fail with an IndexError at `hosts()[0]`: lease first or set ENB_VC6_HOST.
  linkgate's occasional sync.tar failure passes on a rerun; run `linkgate.py check --tree .` after any rebase of a
  header-changing branch; `--tree` needs a path); clienttest has its own library list: a commit
  that adds a Win32 import (ShellExecuteExA) fails linkgate with an unresolved `__imp__...` until the library (SHELL32.LIB) is added to clienttest.py and
  the program's build.py entry. ATL headers compile in the VMs. A virtual destructor in a layout header breaks the
  harness stand-ins: run linkgate after the layout commit, before the first verify. After a wlib / wnet header change, rebuild those libraries in the main tree and in each worktree before a link check (`linkgate.py check --lib wlib --lib wnet`).
* **clienttest's fakes.** Set a fake only for the section that needs it, so other handlers' FAIL_IF paths stay
  covered (the radar stays NULL for WARP_INDEX 156). Fake objects called through a slot need a `__stdcall`
  slot with the callee's argument count (Set_LOD_Bias, slot 75; ~ClientObjectClass deletes AuxData through
  slot +0x04: `__stdcall(unsigned)`). A stand-in object whose real constructor isn't run needs
  `Node.Set(object)` before Add_Object. DX8Wrapper::Init clears D3DDevice after the static initialisers:
  install the fake device from main (d3d_stubs.cpp). Real kernel / input code needs a fake task on a real
  KernelClass and an empty KeyQueueClass. Synthetic sections that create models run after section (3), or they
  renumber its models; a packet whose member classes are gen stubs (no vtable) can't go through Build: call
  Process_Packet on a value-built packet.
* **tests/udpreplay/wtime_replay.cpp re-implements Xtime's members:** an Xtime signature change must be copied there (else clienttest / udpreplay stop linking).
* **clienttest's data files.** co.cpp's loader 0x6F51D0 reads basset.ini, Set_Model's radius 0x6F39F0 and the
  mount points 0x7251C0 read cbasset.ini, from the working directory (clienttest's copies in its data folder).
  Once eff_o.obj links in it needs tests/clienttest/data/effect.ini (EA's shipped EFFECT sections for the
  descs a session asks for, and their links) and eff_ base assets in basset.ini numbered from 1001; concrete
  effect classes not yet rebuilt need stand-ins on their real ends. A real app function clienttest reaches
  needs its data in the harness (a NULL CameraManager crashed 0x79B2B0).

udpreplay:

* **udpreplay's gate is `conn`, not `run`:** `run alex7` fails at HEAD (one rejected datagram); `conn alex3` /
  `conn alex7` pass. A baseline worktree needs the libraries and `.work/harness/*.dgram` (`wt.py new` copies
  them). loop0 can differ once (the 90 s give-up reads time(0)): rerun first. Harness counters live outside
  the client's classes (D176: `tests/udpreplay/cord_counters.h`, `CORD_HARNESS_COUNT`). udpreplay compiles its
  app files as one translation unit: a header's macro gate is defined at the top of app_sources.cpp (written
  by tools/tests/udpreplay.py).
  The include guards are seen across files in that one TU: a file-local `#define` before an include
  (pkclientchat.h's `__CHATGADG_MEMBERS`) must also go into the TU's preamble, or an earlier include hides the
  declaration (2026-11-16, QB); and no app member may be named like a windows.h macro (`RGB`: `RGB(rgb)`
  expanded, QD, renamed ColorRGB).

The client (the one client build; instances and your own build: builders.md §2 "Client instances"):

* **Running it.** Run clientrun.py from your tree (it takes that tree's build\programs\client\client.exe) or with
  `--exe`; instances keep their saved options (a stale option changes the run). Name crash stacks from the run's own
  client.map (copied beside the exe it ran), never retail's
  (`__validdrive+0x...` is the map's CRT tail). Read the run's `client exit:` line: "still running when this
  run killed it" also appears when antprox logged `Client exited` right after the quit: compare antprox's time
  before calling it a hang. Check the host's free memory before trusting a stalled replay (a 7 GB game
  collapsed the frame rate). The client writes *.th6 thumbnails into ClientPOC\Data\client\mixfiles (CLIENT_DATA_ROOT), as retail
  does; the real 0x442AC0 reads the registry (read-only). The client's message server (-ENABLE_MESSAGES) sends
  only while a listener is connected, at most once a second: start-up reports before its first run are lost
  (the stand-in builds teed them into stubs.log; the one client build has no tee). WinMain's dialogs (0x847D20
  shows the ROC text in retail too) stay (D69). `.work/poc/runs.md` row numbers collide: read the last row before appending.
* **Input.** The client reads the cursor through GetCursorPos / GetMessagePos, moves it with SetCursorPos and
  takes input only while it is the foreground window (input.cpp 0x42EE90): drive it with `clientrun.py --input
  FILE` (the d3d8shot proxy's virtual cursor), never the real desktop. Input times are ms from the window's start
  (the full creation flow needs `--seconds 150`); `T down X Y` / `T up X Y` drag; a click at 43,928 opens the
  inventory, 87,928 is the character button (`.work/hc2/in2b.txt`). A typed letter that hits hotkeys means
  control_keys.ini was not read. A replay that never selects a target can't show target lines (ui_scan
  0x60F1A0); antprox does not answer CLIENT_CHAT_REQUEST 0x00A3 (antprox's work, not the client's).
* **A CLIENT_CHAT_REQUEST 0x00A3 at a sector connection's hand-off (play1 / play1_windows, first sector, ~4 s) is a race:** retail misses it in some playbacks and our build in others, so a +-1 in the e2e packet compare is not a regression: never bisect it from single runs (repeat both sides several times first).
* **Client shot timing is not one number.** `--shots 1` is needed for any shot, and shots count presented frames,
  not ms: login runs ~5,000-15,000 frames/s, the world ~670, in-world shots around frame 330000-420000, retail
  ~4x slower late; the rate varies ~10 % between runs. Use `D3D8SHOT_EVERY=20000 D3D8SHOT_MAX=60` for ours
  (`EVERY=2000 MAX=400` also works; `EVERY=10000` with `--retail`), map a frame to time with d3d8shot.log's
  ticks, dump a dense spread and keep the last frame with ship draws (fvf 0112). A 0.5 s effect needs a sweep
  of up to 64 shots around its time, picked by time / pixel stats (`.work/cs12/pick.py DIR`) before opening
  one image. An image that "stays on top" can be a stale back buffer (space mode clears no colour). 29
  `combo_ffactory.cpp(101)` FAIL_IF lines are retail behaviour (duplicate data rows), not a regression.
* **Draw dumps.** `D3D8SHOT_DUMP=N`, compared with `EnB-TestBench/tools/harness/dumpcmp.py A B [--frame N]`; a dump run is
  slower (~2,200 fps against ~3,500): pick the frame from a run with the dump set. The main tree's
  build/d3d8shot/d3d8.dll may predate d3d8shot.c (no `draw N: material` lines): rebuild before diffing.
  d3d8shot.log logs every CreateFileA. A black model with AMBIENT=0 in a dump is a missing light, not a
  texture (`drawdump.py`).
* **Retail reference runs.** `clientrun.py replay --retail` needs the d3d8shot proxy rebuilt with the input
  hooks (`python EnB-TestBench/tools/harness/run_reference.py build --pool 1`, copy build/d3d8shot into a worktree; `wt.py new` copies a build/d3d8shot that can predate the dialog / CRASH hooks, so rebuild it before the first run of a new client); the
  retail exe is `<install>\release\client.exe`. `find_window` takes the terms dialog (#32770) as the input
  window; with `--retail` the kill ends antprox before it logs "Client exited", so the exit line says "still
  running when killed". Retail character select presents only a few thousand frames in ~50 s: shots at 300 /
  1000 / 3000.
* **A draw-log DIFF in a replay scenario with a flying ship is usually shot timing or retail noise:** before hunting a code cause, compare against each stored retail run (pairwise unpaired counts, retail against retail), not the verdict's "stored N". Draws that differ only in a moving object's world matrix come from shots taken later after world entry; trail-ribbon draws (tex 112072, fvf 0x252) vary 2-17 per shot in retail, and option_control_closed's 64x64-texture draw varies 16 / 18 / 20 prims in retail itself. A draw with FVF 0x252 and an identity view is the particle point group (ww3d2 pointgr): its quad count (8, 9, 10) varies with the frame clock on retail too, and world_entry's planet draws follow the time from the first `Unknown_Get_Ticks` to CLIENT_SET_TIME on both clients; neither is a code difference.

Programs and tests (VIDTEST, kerneltest, drawcheck):

* **Exes from Python by absolute path** (`subprocess` can't start a relative `/` path). Tools that write the
  tree refuse a cwd in another tree: run them by absolute path from a worktree.
* **Programs:** `WW3DAssetManager` before `WW3D::Init` (else `ShatterSystem::Init` crashes); an HLOD's LOD 0
  can be empty (`Get_LOD_Count()-1`, recursively); `SortingRendererClass::Flush()` before a shot taken before
  `End_Render`. Custom render objects: EnB-TestBench/tools/harness/README.md.
* **Kernel tests set `Quit` directly:** the pump (0x443E90, in Process_Messages) tests WM_QUIT only after
  GetMessage returns nonzero, so a posted quit doesn't stop the kernel.
* **Capturing originals, VIDTEST frames, d3d8 proxies:** EnB-TestBench/tools/harness/README.md.
* **Any program that constructs LandClass reaches RegistryClass(create=true) through 0x468120** (D69): call
  `RegistryClass::Set_Read_Only(true)` first. LandClass writes the .pld beside the art it reads whenever
  loading it fails: always pass `-art` / `--art` with a copy of EBCONFIG made with `cp -rp` (without -p the
  .pld's date changes and Save_PLD rewrites it). drawcheck, vidtest_sbs and run_vidtest default to `build/art`
  when it exists (D120, `tools/tests/artdir.py`) and warn when it doesn't.
* **The client's login host is `Data\client\ini\auth.ini`'s `AAIUrl`** (and `rg_regdata.ini`'s `regserverurl`), not
  network.ini (2026-11-20). An unelevated client reads the VirtualStore copies
  (`%LOCALAPPDATA%\VirtualStore\Program Files (x86)\EA GAMES\Earth & Beyond\Data\...`, set to localhost), an elevated
  one the install's (sunrise.net-7.org): Net7Proxy's `launch_client_local.bat` run as administrator logs in to the
  live Net-7 servers while antprox (unelevated) reaches the local one. Net7SSL's certificate names `localhost`, so a
  hosts entry for sunrise fails with INV-300.
* **An assert flood keeps `wait-quiet proxy` from ever passing:** each G_ASSERT / FAIL_IF reopens stubs.log and the
  d3d8 proxy logs every CreateFileA, so a client asserting each frame looks busy (sp_combat on our build,
  2026-11-20: `not quiet within 60 s`). Read stubs.log's counts before suspecting the scenario. The stub log's own CreateFileA opens also landed in d3d8shot.log (e2e.py now filters them, stub_log.cpp opens once). Per-frame counts (asserts, effects) differ by frame rate (ours ran about 3x retail's in space): normalise by frames.
* **E&B's Next Target can pick your own ship** when an object is within the sum of the radii; for a hulk use `press until` (sp_combat does).
* **A failed compile in a `--allow-dirty` app build still links:** the broken file's functions become generated stand-ins (`gen_stubs --link: N unresolved`). Check FAILED in build_app.log before running.
* **Live space (`sp_*`):** the hotbar travels with the character's rows (a drag in one run is gone after
  `--db-snapshot`'s restore); the PDA's skill list does not open at a fixed scroll, so replayed drags from it miss;
  the number keys (Fire/Activate slot N) sent nothing on retail where a click on the slot works; E right after
  `/createmob`'s CREATE can come too early (`key 0x45 until ... REQUEST_TARGET`).
* **Live scenario traps:** two live scenarios in one `e2e --separate` run share the end-of-run db restore (the character stays where the first left it): one scenario per restore. Net-7 refuses `/wormhole` from a planet surface unless `avatar_info.admin` is exactly 90 (`pldcheck.py --admin-level 90` sets and restores it).
* **The baseline tools (2026-11-25):** Net7.exe started as the harness's child dies with a stopped capture: `net7_start` starts it detached. `baseline.py capture NAMES --set SET`: names before the options, or argparse refuses them. A run stopped mid-way can leave the instance's d3d8.dll locked ("Access is denied" at the next run's cleanup). Memory pressure can stop a background shell while its e2e child keeps running: check `tasklist` before the next run. `build/d3d8shot/d3d8.dll` and the client exe in the main checkout can be days old: rebuild the proxy from the source you run, and read `verify --run`'s `STALE BUILD` line. In-place restore keeps the server's world state and guild roster: use `--restart` where the scenario depends on them. Station scenes' 3D audio (footsteps, greetings) is random in retail, so a strict compare fails for any client. Miles' own providers import from mss32.dll too: filter the audio log by caller. The Rust antprox 1.2 cannot `/REPLAY`: replay runs go through `antprox_replay` (C# 1.1.0). (2026-11-26) A fresh tree needs build/mss32log/mss32.dll, the first launch after a build is cold, and `live.py` through `bash` gets WSL's (give Git's bash.exe). The hotbar is `Data\client\output\shortcut.ini`, not the DB; PDA abilities (Rally, Repair Equipment) are dragged, not clicked. Editing a stored scenario, comments included, splits it from its runs: recapture. Retail under /NOPATCHES crashes at 0x6C2134. `baseline.py` filters messages.log over 1 MB (48.8 MB -> 0.3 MB). Restart the Net-7 server before every live space run (its uptime moves the planets). `wait-event` matches every line since the last input. The camera-track view order differs by place. `/NOPATCHES` through Git Bash needs `MSYS_NO_PATHCONV=1`. Character pages drop clicks about 3 s after a page change; Account Management needs the pointer at rest. A `tutorial.dat` present means no character-creation voice lines. Compare ui_account shots only within one greeting line. A 3D ambient's logged start means audible, not scheduled.
* **Recorded-session shots compare only at the same playback phase:** a sector shot taken in flight is darker than one at rest (36-42 against 44-52 was this, not a fault). Take the camera from the view matrix and compare at equal phase (play1's phase-locked shot, the `wait-since` step). d3d8shot's view 0 in space is orthographic (the 2D pass): the 3D camera is a later view. A scenario run alone or in another order reports DIFF against the store, which holds the set's order (verify prints NOT COMPARABLE, exit 3); a different scenario order also changes the draw logs.
* **Load events:** `Render: Frame Rate` is not a sector-loaded event (it fires while loading); the loading screen's second `fc_map_load00.ini` read is. On a starbase wait on `Changing room from -1`. `live.py --wait 40` can time out behind another run's hold.
* **Keys and terminals:** the client reads Shift / Ctrl / Alt through GetKeyState (0x4307A0; no DirectInput). A posted key-down with lParam bit 30 set and bit 31 clear (a real keyboard's repeat) is dropped outside text entry, so e2e's `hold` (a fresh key-down per repeat) does not behave like a held key. A terminal answers only inside its reach (the refinery's edge is y -5.0): aim the walk-to point inside it with a tolerance that cannot end outside. `e2e.py --audio` in a fresh worktree needs `audiolog.py build` first.
* **tests/pklayout/pk_layout.cpp is generated and nothing checks it (2026-12-14):** a packet member or header rename
  breaks its compile unseen (761 -> 0 compiling offsets between 2026-11-27 and 2026-12-14). After renames in
  `app/packets` run `python tools/re/pklayout.py gen --check` (CI cannot: it reads pkdecode's output under `.work`).
* **e2e: names after `run`; input times; parallel retail sessions (2026-12-14):** `e2e.py --retail --instance X run
  NAME` (a name before `run` is an argparse error). A walk-to, face, hold or rdrag step sets its input time when it
  ends: a check against it uses the proxy's newest input line. Two `--retail` sessions 20 s apart, or `_play3` runs
  beside a live run, failed before the login ('Server initialized' never seen) or on the next round's file copies:
  run retail-mode sessions one at a time. Rebuild d3d8.dll only between runs (a running session reads the new
  proxy's answers). The exact image's .bss is not retail's: KernelClass::Instance is 0xBDADB8 there, 0xBDADBC in
  retail (the gadget lookup reads the exact image's addresses from its .map).
* **A full-screen tint can be retail's own (2026-12-14):** WW3D's ParticleBufferClass draws a group's quads at the
  lowest LOD without computing their size and colour (B-41), so now and then one quad of 1e21-1e29 covers the screen
  (`_play3`'s play3_s2_p120: ours and the exact image 6 / 15, retail 0 / 11 without a dump, 1 / 4 with one). Before
  calling a tint ours, run `EnB-TestBench/tools/harness/dumpquads.py` on a `shot dump_*` of retail's.
* **e2e: `expected-fail` covers stand-in failures only (2026-12-14):** a crash is always FAIL. Narrator line files
  mix `se` and `Se` (wait-event patterns: `[sS]e`). Character select's Delete writes an empty `Avatar4.dat` into the
  Creator folder.
* **In a replay the target is the recording's (2026-12-14):** the recorded server's SET_TARGET picks it and neither
  antprox-rs nor antreplay answers REQUEST_TARGET, so a target-dependent window (ui_interrupt) is shot where the
  recording itself targets that object (SET_TARGET against the aux trace), not by targeting input.
* **Git Bash rewrites `--antprox-arg=/NOPATCHES`** into `C:/Program Files/Git/NOPATCHES` (antprox refuses it): set
  `MSYS_NO_PATHCONV=1`. A gadgets.txt key can end in `#N`: a reader takes `#` as a comment only at a line's start or
  after a blank.
* **Clients started at the same moment can fail at the login (2026-12-14):** several e2e instances launched together
  miss 'GLOBAL_AVATAR_LIST' now and then; stagger parallel starts by about 20 s. `e2e.py compare` joins folders with
  `,`, not manifests.
* **A renamed function breaks clienttest silently when `clienttest.py`'s `#define` and the stub keep the old name:** the real code then runs without a D3D device and the run crashes partway (0xC0000005 after 64 of 102 after Unknown_80FF20 became Update_Name_Decal). After a rename `grep` the old name in `tests/clienttest/` and `clienttest.py`.

* **A thunk window cannot separate two names in one bucket; sibling trees with the client's own words can.** Two candidate names that hash to the same 64-slot bucket both fit the slot, so the thunk order alone proves neither (a type test named by one hit sits in the same bucket as its neighbour's name). Separate them by the shape of the family (a nested set of ranges, each name a different test) and by the client's own strings (debug commands, editor lists) that name the members; a hit against the chance level of the whole name list is the evidence, not a single slot.
* **Renamed file statics can be spelled in tools/tests' generated sources (2026-12-16, udpbss):** tools/tests/udpreplay.py writes `Conn_Receive_Buffer` returning udpconn's buffer; grep tools/tests for the old name on every rename.
* **A few-ulp texture-matrix difference with equal clock and world matrices is usually update history (2026-12-16, uvscroll):** LinearOffset mappers accumulate per Apply, so it is not arithmetic; check the draw history first.
* **Runtime debugging (Frida 17, 32-bit cdb; user-approved 2026-12-16; EnB-TestBench tools/harness/README.md "Debuggers"):** attach only to harness-started clients. Frida injection changes a det client's object lifetimes: compare traced runs only with traced runs and hook only cold sites (partlife). Retail-mode det clients share the `enb_mutex_lock` mutex: another client outside the lock makes WinMain exit in about 1 s. `clientlock.py -- bash x.sh` runs WSL's bash: use python wrappers.
* **A retail exe through e2e needs `--retail --exe PATH` (2026-12-16, lodpick):** EA's is `C:\EnBDevelopment\ClientPOC_EA\release\client.exe`.


### 3.8 Git, docs and scripting hygiene

The shared index, heredocs, Git Bash paths and line endings: §3.0.

commit_mine.py:

* **commit_mine's `-U0` hunks merge adjacent added lines across builders:** a library-matching.md row, an
  imports.md line, a ledger description or (with `--path` / `"whole"`) every attempts row of the file next to
  another builder's uncommitted one travels with yours: put new rows somewhere other than next to another
  builder's. Hunk keys must be on changed lines (a key on an entry's first line misses an edit to its
  continuation; the hunk lands in the next commit) and specific: a key matches any hunk containing it, another
  builder's identical line included, so use a full key (`('app', 'client/x.`), not a file's stem. A whole-file
  path (`docs/library-matching.md` in "whole") sweeps other builders' rows: use a hunk key. attempts.csv,
  not-exact.md and names-review.md go row by row (only your rows travel).
* **What each commit_mine form commits.** `--path FILE` commits only that file's rows, not the source: list
  the source under `"whole"` in the SPEC; `--file <unit>` takes the unit's ledger entry (the SPEC's "files"
  key does not) as the working copy holds it when the commit runs: after every commit check `git show
  HEAD:docs/data/imports/<lib>/<name>.json` for your addresses. `--addr ADDR --path attempts.csv` commits one
  row. A widely included header you edited shifts names-review rows: (conflicting reports, unresolved) one
  says give commit_mine `--path <header>` too or the shifted rows stay behind; another says a header listed in
  "files" takes rows from the working copy with other builders' shifts, so leave its rows out and regenerate
  before the PR. names.py also rewrites rows of others' files: restore the leftover diff after your commit. A
  stale ` M` stat after commit_mine is cosmetic. commit_mine skips the library totals unless
  `--refresh-totals` (which takes other builders' counts too): leave totals to the coordinator.

wt.py:

* **`wt.py`'s record commit adds a Co-Authored-By line itself** (the newest one on the target): a branch committed without attribution lines still gets one on its record commit.
* **`wt.py remove` deletes the worktree's `.work/` scratch:** keep scripts you want in the main tree's
  `.work/`. It refuses a branch with unlanded commits unless `--force` (also needed when files were copied
  in); `wt.py list --unlanded` lists them; `--delete-branch` drops wt/NAME. Never rebase a worktree by hand:
  `wt.py rebase ID` regenerates the generated files and stops on any other conflict (`--continue` or abort).
* **`git stash -u` undoes a file split** (the untracked ledger shard is stashed too); `git mv -k` on an untracked file is a silent no-op: `git add` the file first.
* **`wt.py rebase` runs its own app verify and commits the pairs record:** another builder landing the same correction empties that commit on the rebase.

* **A script that reads and writes one file in one expression empties it** (open for write before the read ran):
  read into a variable first.

attempts.py and names.py:

* **`attempts.py record`** refuses a non-integer `--forms` and a `--blocker` outside its list (the forms' text
  goes in `--evidence`). In a shell loop, `set -- $a` cuts a symbol at its first space: quote each field or
  call once per row. `attempts.py check FILE` also flags functions compiled into the file through headers
  (0x726100 ClientClass for ui_mfd.cpp).
* **names.py quirks.** It files a NOT EXACT marker under the next function when a static helper's signature
  spans two lines (not re-verified). A second `// NAME` tag on a line swallows the first in names-review: put
  a new getter on another line with its own tag. Removing an extern `NAME` tag drops its row on the next run;
  match exact names (`Unknown_BFAE52` is another global than `Unknown_BFAE4F`). `names.py --tree DIR`
  regenerates from another worktree.

Edit scripts:

* **`open(p, 'w')` truncates p before anything else runs:** `open(p, 'w').write(open(p).read()...)` empties p,
* **Tests and scripts that fail silently (2026-11):** `unittest discover -s tools` does not reach tools/re (run `discover -s tools/re -p "test_*.py"`); behaudit's tests read untracked objects (`.work/behaudit/fixtures`), so a rename stales them: add the new name to test_behaudit.py's FIXTURE_RENAMES. CI has neither the objects nor client.exe and skips such tests. **After a rename batch** run `behaudit.py lit,rel,imm,fpu,data,tables` (under 3 min) and build what linkgate does not (auxspawn): a rename rewrote the text of a string (OrbitalManager::Update, 8e60c2954), which byte matching masks, and one missed `programs/`. A script that opens a file `'w'` or `'wb'` before the edit can fail truncates it: write a temp file, then replace.
  and an exception between `open(p, 'wb')` and the write (a bad `newline=` argument included) leaves it empty:
  build the content first, then write. Never copy a draft over the tree file: a stale or template-regenerated
  draft drops later edits and applied fixes; apply the form as an edit and check the tree file before
  verifying. Park scripts go stale when part of the parked work lands separately: diff the park folder against
  HEAD before using it.
* **Anchors and slices.** A Python edit that appends a declaration to a line ending in a `//` comment swallows
  it (C2039): prepend instead. A slice between two `str.index()` markers is empty when the second comes first,
  and `replace('', x)` destroys the file: assert it. A short anchor can be part of a longer line. Moving a
  declaration block "up to the next blank line" cuts classes that contain one: end the block at an explicit
  marker. A regex that strips `((T *)x)` casts also eats the call parentheses of `f((T *)x)` (C2065 on
  verify).
* **A self-initialised reference compiles:** `const std::vector<DeltaItem *> &Items = Items;` is accepted by VC6 (the reference binds to itself) and silently loses functions; a rename script that turns a local alias into a member name must assert it removed the alias line.
* **Sweeps and runners.** Check the variant index before any parsing that can raise, or a failed apply spins
  the loop forever. A runner that edits the tracked file breaks once a variant is committed: make each edit
  conditional on the old text being present. Run `git status` after every tryv2.py run (it once failed to
  restore a tree file, OSError 22, and left a variant in place; not re-verified, its docstring says it
  restores whatever happens). A failed helper's pipe can go unnoticed (`pad.py | tail -0` killed the script
  and a commit went in with `// @0x` markers): check exit codes. Chain dependent steps with `&&`, never `;` or
  `||` (a `cp` into the tree after a failed script; `importer.py replay` then commit, which can fail with
  PermissionError while another builder's replay holds `.work/replay`: rerun, not re-verified).
  `subprocess.run(['bash', ...])` from Windows Python can pick another bash and fail in seconds, leaving the
  old log in place (the sweep looks identical): use the full path to Git's bash.exe. In Bash, an expression
  ending in `}` inside `${5:-...}` truncates the default value.
* **A rename across our files must leave an imported library's own names alone:** app code reaches into
  imported classes by their names (soundlib.cpp's `using AudibleSoundClass::m_Unknown7C`); renaming
  `m_UnknownXX` in app/ broke it (12 compile errors, soundlib's pairs lost). Check every renamed name against
  the libraries' headers, and run a full verify (D159).
* **A class rename (classrename.py) leaves work after it:** old names in `#include` lines' comments (it skips those
  lines: grep for them), every declaration on its changed lines untagged in `declcensus.py --changed` (a tagging pass,
  generator output included). It also refuses a class without a keep row in the symbols rows (load_rows): feed it through a shim that supplies the row (2026-12-11).
* **A NOT EXACT marker the progress card can place** names its function's address right after the words
  (`NOT EXACT 0x9182C0: ...`) or sits in a comment block with the function's `// 0xADDR` line; "NOT" and "EXACT"
  split across two lines never match, and an address no start list knows is not placed. In an EA-derived file the
  marker goes in the end-of-file `// EnB:` block.
* **A split-suspect class row can rest on one wrong anchor** (a t1c-ptrref hit with a pointer where STL's
  signature has `const T &`): re-hash with the real signature before treating it as two classes; a wrong anchor
  is retracted in a scratch state and settled with `loop.py --state` (gapguess skips anchors).
* **slotrename.py misses receivers typed by a template parameter** (`T *t`, a copy template's `to->`) and
  `Children[i]->` (a `vector<DeltaItem *>` element) without listing them UNRESOLVED: only the compile shows them.
  declcensus gives each bracket entry to one declaration: a one-line multi-function helper that repeats a
  parameter name needs one entry per occurrence. tryvariants.py refuses app/client files: use tryv2.py.
* **Run the doc generators only after a merge's conflicts are resolved and staged:** while the index still
  holds a file's three conflict stages, `names.py` and `notexact.py` read each of them (PR #403's merge of
  master: names-review.md tripled rows, 1,492 duplicate lines, not-exact.md 234 entries for 224) and the
  checks job's freshness step fails. Resolve, `git add` the files by name, then regenerate.
* **`wt.py bring-over` cherry-picks,** so `git merge-base --is-ancestor <builder commit>` stays false after a landing: compare the file's content instead. `commit_mine` edits names-review.md by row, so its "Score 5" totals line stays stale: restore the working copy after committing.
* **A partly adopted stashed seed:** diff it hunk by hunk against the client, not file against file (camctrl_dock / camctrl_land / avatar seeds).
* **A store whose files are hashed needs `* -text` in `.gitattributes`:** with `core.autocrlf=true` git rewrote the CRLF logs and every manifest hash failed on a fresh clone (the baselines store, 2026-11-24). `python -m unittest discover -s tools -p "test_*.py"` does not descend into subfolders (no package): tests live in `tools/`. Git Bash rewrites `/SWITCH` arguments as paths (`MSYS_NO_PATHCONV=1`) and its heredocs eat `\r`, `\a`, `\\`: scripts go through a file.

* **A job started with `&` inside a tool call loses its log:** use `run_in_background` with a log file.

* **Never print the values of environment variables:** a listing of the environment (`env`, `set`, `printenv`, a dump in a log) puts keys and tokens (the API key's variable) into a transcript. Print names only (`env | cut -d= -f1`), or test one variable for being set.
* **A fresh worktree has no `.work/log` (2026-12-11):** create it before the first `> .work/log/X.log` redirect, or the command fails before it runs.
* **`open(p, 'w', newline=X)` with an invalid X empties the file before it raises (2026-12-12):** the mode truncates first; `newline='\\n'` (a backslash and an n) raised ValueError and left callgraph.py empty twice. Read the whole file, keep the newline style in a variable, and write with `newline=''` or `'\n'` only; restore a casualty with `git checkout -- FILE`.


### 3.9 Library-specific

Looked up by file or library name, never read whole: grep the `####` headings for the files you touch. Headings
are alphabetical; add a note under its file's heading (merge with what is there) or add a heading.

#### app/packets (packet classes, pk.cpp, pk.h)

* The switch 0x869790 (`tools/re/pkclasses.py`) puts the 5000/30000 bodies last: take source order from unwind
  states. The match: `packet = new X(raw); break;`, `packet` uninitialised, the default `packet = 0;` before
  its assert (`return(new X(raw));` drops `mov esi, eax`). A pack(4) member changes a packet class's sizeof
  (0x5C for 0x60) and the switch stops matching: check it whenever a packet layout changes. Game-editor
  packets whose Process_Packet returns true are not in the switch, so pk_classes.h does not list them: find
  them by unmatched objects.
* A new header line above pk.h's PacketClass shifts its assert lines (~400 pairs). wwlib's pk.h shadows
  app/packets/pk.h: include `..\packets\pk.h`.
* `tools/re/pkdecode.py --report` says why a class doesn't decode yet; `pkemit.py --write` drafts the files.
  pkemit.py's NAMED keys must be addresses inside their own object. pkclasses.py sees a class as rebuilt only
  when `// opcode N (` sits directly above `class X`; a comment between them duplicates it in pk_classes.h.
  When a class in pkclasses.py's OVERRIDES is rebuilt with inline virtuals, empty its harness stub list
  (pk_ctor_stubs.cpp would redefine them).
  (2026-11-30) pkemit outputs already differ from the tree: compare tag lines only; run pkdecode.py before pkemit (a stale pickle).
* Objects: a class's inline virtuals (Get_Channel, Get_Type, Get_Name) come before its scalar deleting
  destructor; an out-of-line one comes after Build. An object without an assert ends at the guarded-static
  atexit call inside its last Print; handlers without asserts can be moved so the asserted ones sit on the
  client's lines. Game-editor objects share one `__FILE__`: read the assert string (0xBB2410:
  gameedit\pkgesave.cpp) before naming a pkunknown_* file, and rename the whole object.
* `PacketClass::Unknown_14`'s second argument is pushed early (`push -1` well before the call), so a
  disassembly filter on `push -1` hides it. explain.py reports a false relocation on PacketClass's vtable
  0xAEDE88 (a COMDAT name shared with PushMessageLinePacketClass): the masked residue is what counts. A
  RawPacketClass just written with Add can't be read back by a raw constructor (its cursor is at the end):
  push it through `Memory->Incoming`. Renaming a packet class's member breaks other files that read it
  (extrap.cpp read pkupdate's Planet Unknown14). symbol_substitution.cpp's symbols are `$Name$`, not `%Name%`.
* **Packet constructors, sending form (2026-11-16, QB / QD):** the position of the vtable store tells body from
  init list (CreateAttachment is exact with every store in the body); members that are Vector3 / Vector2 /
  Quaternion copy as one struct (the Print text names them); `?:` around a call argument is if / else. No member
  named like a windows.h macro (NameDecal `RGB` -> `ColorRGB`: udpreplay builds the app as one TU). Explicit
  empty virtual destructors: see §3.1.2, declared or implicit destructor. Packet classes with two constructors whose retail `~dtor` sits after the second constructor need an explicit empty `virtual ~Packet();` defined right after the second constructor (preserving any `G_ASSERT` line numbers below via blank-line padding), and moving `Get_Type()` out of line after `Encode()` matches retail COMDAT order.

#### aux headers (aux_<family>.h, aux_roots_<family>.h; auxextract)

* **The scheme (since the generator's retirement, 2026-12-03):** `aux_roots_<family>.h` hold a family's class declarations only (aux_roots_types.h the shared types); `aux_<family>.h` is the plain header a unit includes (the classes, their inline constructors, delta_numbering.h), so an object numbers the families whose aux_<family>.h its .cpp includes; aux_roots.h, aux_roots_ship.h, aux_roots_hull.h and aux_player.h are the roots, and only root headers include auxdata.h. The constructors and the CREATE factory sit in co.cpp's region and aux_roots_send.h's enum is the send pad (3.4). All of it is hand-maintained source: edit the headers, never a table. `auxroots.py` keeps `schema` / `check` / `tree` / `layout` (the placement tables the generator held, with their client evidence, are in its history: `git log -S SPLITS -- tools/re/auxroots.py`). `layout` needs libs\sgistl and the header dirs synced into its worktree. Class names are the client's (DeltaTemplate<T>, DeltaArray<T>, ShipAuxDataClass, ..., the root AuxDataClass in shared/auxdata/auxdata.h); placement under app/client is provisional (progress.md §4 item 8).
* **auxdata.h's layout and the policy helper classes (2026-12-03, AX6):** the send root's three policy helper classes (AlwaysTrueConditionClass, the rule set's helpers, PolicyConditionClass) are policy.h's, not auxdata.cpp's: Attach 0x4A42D0 precedes `??_GPolicyRuleSetClass` 0x4A42F0 only when AlwaysTrue is defined before PolicyRuleSet (auxdata.obj COMDAT-order descents 5 -> 1; PolicyConditionClass's constructor is user-declared inline at the header's end, Evaluate out of class after the conditional set; `Create_Always_True_Condition` is a static member of IncludeAllRuleSetClass). auxdata.h has one assert (line 155, 186 sites); EA's 2002 builds have it on line 183 and every other aux header on retail's lines (28 lines left above the find: the send root's four inline bodies, sclient COMDATs in 2002): `tools/re/asserts_any.py EXE SUBSTR` reads any EXE's assert lines, and a shift dates a header change. The line map (provisional rows; lines 78-144 are 67 blank lines with no client evidence) is in `.work/run-2026-12-03-day/AX6/report.md`; do not move auxdata.cpp / auxdata.h placements to try the descent, none removes it.

* A `*BF` enum redeclared in app/common breaks every file that includes aux_roots.h (EffectGeneratorUsageBF).

* auxextract misses defaults via a register (`or reg,-1`, byte stores, masks) or a stack temporary (1.0f
  arrays, Validity 0x100): check the bytes before each constructor call.
* Get_Value_String needs a `const T &` parameter in Value_To_String (by value: another register);
  Set_Value_String 0x75A140 passes the value itself to sscanf (a client bug, keep it).
  `DeltaTemplate<int>` needs aux_roots.h for `Type_Name(int *)` (else C2665 in kv_pair.h); a missing value overload of `Type_Name` falls to the int one silently. Its 8
  inline-budget pairs flip with any change to duration.h / delta_template.h (see there).
* aux_roots.h's blank lines are `__LINE__` padding: put NAME comments on existing comment lines, never on a new
  line (2026-11-16, SD, the InvSlotStruct rename across 19 `replaces` rows).
* A new header a unit sees, and every split or move of a class between aux headers, moves the aux pad window: sweep (`auxpad.py sweep`) after each. A file includes its object's family header only when the client's object numbers that family's types.
* **`auto_inline(off)` left on at a file's end stops VC6 merging numbering initialisers:** close every `auto_inline(off)` with `(on)` on an existing blank line. `crtnum.py`'s attribution of a CRT table entry to a file can be wrong: check an entry's file against its own bytes before placing a function on it.

#### avatar.cpp

* 0x783B50: RefCountPtr objects passed through `Message_Error`'s ellipsis are the client's reload; no flags local (the bytes only).
* 0x783B50: the client spills `accel` at 0x783C36 and rounds it to float on the store; ours keeps x87 precision (equal under D3D8's single-precision FPU). Parked after two rounds (2026-11-26).
* 0x781410 keeps BodyObj a raw pointer (a RefCountPtr retype flips its post-loop operand order).

#### button-name tables (ui_*.cpp)

* A file's table can start at the pooled "not used" string (0xB85C38) and be indexed by id; a wrong table
  start showed only as one load-order swap.
* ui_analyze 0x545610: the table is 1-based (0xB79660), with the client's "not used" at [0].

#### callback_manager.cpp / timer_manager.cpp

* VC6 guards the atexit destructor of a plain class static too, so a guarded initialiser points to a template
  static, not to a plain class one.

#### chat windows (cht01..cht05, ui_chat_panel.h)

* ClientChatRequestPacketClass: request 6 (join) has the text and "" in Unknown24 / Unknown34, 21 'none' in
  Unknown34 and the channel in Unknown24; 4 create, 7 leave. Every chat window cht05..cht01
  (0x5E3F00-0x5EAB3F) ends with its own adjustor thunk pair: each is its own object. `if (state != State)
  return;` gives the CLIENT_CHAT handlers' layout (0x5E8FF0).
* UIChatPanelWindowClass (+0xF8 / +0x104) is really ChatPanelUIBase.

* ui_chat_panel.h (2026-12-03, D5, D11): `Unknown_56BA40` -> `Set_Lag_Flag`, `Unknown_565C40` -> `Set_Reply_Target` (NAME 2; thunk misses). 0x567760's 8 dead Peek were the real 0x565C40 inlined (no callers in the client); 0x567DF0 3 -> 2 (`Set_Window` 0x565F60), 0x5629E0 2 -> 1 (0x56BA40's body).

#### client.cpp / ClientClass's constructor (0x726100)

* Adding a line to client.cpp loses nine assert-line functions. The constructor 0x726100 is exact with four Vector2 members (+0x10D4, +0x10DC, +0x10E4, +0x1110) built in the initialiser list and the dead `Num_Records` reads as comma expressions in the "Null Item" statement.

#### control_keys_manager.cpp (Load_Key_Definitions 0x71B1F0)

* Load_Key_Definitions 0x71B1F0 is exact without a dead read (2026-12-03). It uses one loop variable, a brace-less if / else and `DefPtr = &*def_ptr`. The same inline budget keeps both calls to First_Valid out of line. The whole file 0x719640-0x720F80 is exact.
* **Check the call at 0x71B24E when replacing ContextMapStruct (#849).** Both the plain `hash_map` and the derived type emit the 112-byte cleanup matching 0x71BCE0 immediately after `First_Valid`. Its position cannot identify the owner. The client calls the map constructor at 0x71DCE0 through 0x40B505. With the plain map VC6 SP4 inlines that constructor and calls the underlying `hashtable` constructor instead. A single map member with a reference for the lookup can also reproduce the client's call and cleanup, leaving the choice between a member and a base open.
* Check relative emission order even with all 163 pairs. In the client the map constructor sits between the registry subscript at 0x71DAD0 and the pair destructor at 0x71DEC0. Giving a derived class template an explicit empty constructor kept every pair but moved the map constructor past the pair destructor, just before `find` at 0x71ECD0. Creating and reusing an automatic precompiled header (`/YX`) changed the function indices but preserved this distinction.
* Compare the first two unwind actions with `python tools/re/unwind.py client 0x71B1F0`. State 0 cleans up the map object at [ebp-0x3AC] and unwinds to -1. State 1 destroys the INI at [ebp-0x3BC] and unwinds to 0. Putting the first insert or all six inserts in the constructor produced two cleanups at [ebp-0x3AC], both unwinding to -1, with the map as either a member or a base. This rules out those forms even when the total is 18 states.

* 0x71C9C0-0x71CA80 are ControlKeyValueStruct's own members (the client copies KeyMappingStruct as dwords in `_Ucopy` 0x71F110 / `std::copy` 0x720850: trivial copy operations, two classes); the thunk order names none of the 18 candidate classes (0 hits).

#### client_item_property_builder.cpp / builder.h

* builder.h's four inline FAIL_IFs fix the file's line count. builder.h and an item property's effect header
  include each other: an appfile draft hits the cycle. A visitor-slot class retype needs `replaces` rows in
  symbols_named.json. DeltaItemArrayClass::Get_Size (the client's FAIL_IF text) costs five pairs: 0x702240,
  0x7045F0, 0x758210, 0x6A4F40, 0x597080 (symbol-table sensitive); left out.

#### client_lego_impl.cpp

* Its canary function (the bone map constructor 0x72D5F0) flips with the file's contents: check it each
  verify.
* Replacing a class in the aux headers by an `#include` of its split header alone lost 0x72D5F0 (2026-11-19, when the layout was generated): check it after any move of a lego class between aux headers.
* Add 0x72B7F0 and Get_Lego_Transform 0x72B000 are exact with D130 dead reads (marked). aux_roots' inline-budget pairs flip with
  lego_identifier.h and client_lego_impl.h too; 0x72D5F0 flips with the file's inline state. An inline `LegoSplitStruct::Get_Name()`
  accessor makes Get_Lego_Transform exact without dead code but loses 0x7045F0 and aux_roots' hold of 0x702240 (lego_identifier.h reaches it
  through co.h).

#### co.cpp

* 0x6FDBD0 is exact (2026-11-26): the client inlines `Find_Valid<bool>` at 0x6FDBD0, and 0x6FCB70 is the one client caller of the out-of-line copy 0x705450 (D240 entry; 0x705450 exact again by 2026-12-02).
* **The aux constructors and the CREATE factory (0x6F6000-0x6FBEF0) sit in co.cpp's region near its end** (plain source; the generator that wrote it is retired). The enum `CoSymbolPadType` after it is the aux pad (3.4).

* The inline budget cuts the bigger callee first and same-size callees in source order, so earlier finds go
  out of line first. auxdata.h's find is the client's early-return form (rtti.h's test inverted: `!= global ->
  NULL`). The lever for its finds is `Unknown_Find_Aux((C *)NULL, this, "Name")`, which builds the NameClass
  before reading AuxData (one shared stack slot); used everywhere it loses functions, so the small finds keep
  their explicit NameClass. The find-if-set helper (bool copy 0x705450) is auxdata.h's find plus "NULL unless
  +0x70 is set": co.cpp's local `Unknown_Find_Valid`. An inline member defined before both reproduced the
  client's not-inlining of 0x6FEAC0 into 0x6FCB70. Other levers that matched: `if (!Is_X()) return x;`, the
  one-case switch, `Get_Float` / `Set_Floats` / `SphereClass::Init`.
* The aux-data Cast: refuted as the per-find spender: the accessors (mark / Value / AuxData / Client / Model /
  GameID), NameClass temporaries, G_ASSERT as an inline function, an empty ~PermString, Get_Lookup / Find
  wrappers, Is_Null / Type_Of in Find_Field or Cast, a checked-cast wrapper (moves 0x6FFC80 / 0x700400 /
  0x6F3FA0's Casts only), NameClass's ctor and LookupClass::Find made inline-visible, /Zi and /Z7. In 0x6FD310
  one static inline helper around the three finds sends all three Casts out with no dead code; two helpers
  (Spot, Line) with Blotch's find explicit gave the client's calls. A dead find at the top of 0x6F3FA0 sends
  Rotate_X out; as the last statement it gives the client's calls.
* **Dead code in a callee cuts its inline sites; dead reads in the caller add them (history: since marked devices, never a lever, D302):** a dead `child->DeltaClass::As_Delta()` read in Ship's narrow Add 0x6F8C70 (in aux_roots_ship.h) makes the callee's IL bigger and gives the client's 4 inlined Adds in DeltaShipClass's constructor 0x6F66E0 where we had 5. The change is aux-pad-adjacent: the verify decides.
* Its constructor calls the aux-root factory 0x6F6000 (test links: §3.7); its loader reads basset.ini /
  cbasset.ini from the working directory (§3.7 clienttest's data files).

* **co's definition order is the client's COMDAT order (2026-12-03, PH2, PH3, D16):** the aux headers place Starbase / Planet / Hulk dtors in class after Ship's group, Stargate's after Decoration's; Stats / Lego / ShipInv / Shake ctors out of class in the client's order; Ship's Add in its class (its dead read moves with it, marked, holds 0x6F66E0); the lab's PrimaryCategories / KnownFormula ctors before the lab ctor; the unit now lacks 0 keys: without the pad all six watched pairs are exact at shifts 62, 63, 0 (0x6FD310 exact at any pad). Harvestable's `??_G` / `~` order is the one difference left. D16's removed helpers moved the window 55-58 -> 25-28 (pad-held flux: the handoff sweep sets it). 0x6FEF70's dead `size()` -> `Get_Client()`; 0x6FE1E0's 4 dead finds gone; 0x6FDBD0's 3 helpers -> auxdata.h By_Name / Set_Field; 0x6FCB70 9 -> 6 reads (Get_Client, Get_Game_ID; C44).

#### connect (Key_Exchange 0x829180)

* Byte readers keep a running offset (`offset += 4; offset += len`); `buf + len + 8` changes the arithmetic;
  the loader matched as `KeyPair.Load(file_auto_ptr(...))` (a named `file_auto_ptr` adds a 4-byte slot).

#### cordcon

* Header-field reads go through Cord_Get_Small / Cord_Get_Seq, out of line but inlined once declared before
  the caller: that gives the client's `mov eax, n` / `add edi, eax` and register choice (examinePacket
  0x8514D0). buildHeader, write and read still use the byte-wise Read_* / Write_* statics. `CordCon::read`
  with peek adds to `BytesRead_`. `CordCon::Is_Closed` is `cmp bl, 1` in Connect, Is_Connected and the
  destructor, a plain test in Send_Data and Receive. CordCon::write takes `(channel, len, data, priority)`.

* (2026-12-03, D12) cordcon 0x851AE0's 3 dead reads removed (res 13 -> 19), 0x8551F0's 1 (25 -> 49): C5 residue costs recorded in the attempts rows; CordCon ctor 0x84F640's 6 reads and Copy 0x84E260 are marked devices.

* **cordcon forms (2026-12-04, cg1, cc1):** (a) a static member function compiles to the free `__stdcall` function's bytes (no `this`, `ret N`), so a free helper with a client address can become a class's static member without loss (`Cord_Put` / `Cord_Get` as CordCon's, handlePacket 0x851AE0 6 -> 4); the thunk order cannot tell a free function from a static member (the overload-pairing rates are equal for both shapes over 19M candidates). (b) An inline writer's pointer parameter keeps store order: pass the pointer the client increments, not an offset. (c) `ArrayList<uint32>::addTail` given an `unsigned int` makes a conversion temporary that moves the inline budget (handlePacket 6 -> 46): pass the container's own element type.
* `CordCon::Get_Channel`'s definition is dropped (retail's Add_Channels 0x84FAA0 runs to 0x84FDE0); tests/udpreplay/udpreplay.cpp keeps its own copy.

#### cpacket.cpp

* 0x73B150 stays at 218 after four rounds (2026-11-26): the dead `size()` reads (D272, since marked) cut 272 -> 218 as a diagnostic; its case 4 writes `Unknown_74D990(3, buffer, 0)` in both branches (the lead).
* Two exits testing the profile flag in bl are early returns; which Is_Valid_Float calls go out of line
  follows the inline budget (Orientation.W, Position.Z, Orientation.Z, ImpartedVelocity.Z in that order). A
  forward declaration on its own line shifted every later `__LINE__` (41 functions): use `class X *` inside
  the declaration. Calling SoundLibraryClass needs a clienttest stand-in (wwaudio's globals break the link).
* **A field reread after a store that cannot alias it** (the client rereads it): the field's address is taken in the client; pass the fields by reference to an inline helper (0x733DC0).

#### debrsint.cpp / frameint.cpp (the main view's windows)

* POC: a settings.ini without Debris00 crashes in DebrisInterfaceClass (+0x58 indexes `Fields[Mode]`), as the client would. FastAllocator.h (wwlib)
  carries E&B getters in its EnB block: a change there needs a wwlib verify.

* frameint 0x53EB00 (2026-12-03, D20): the FPS / Video layers and a dead `Is_Empty` were written out under C5 (120 -> 162): the earlier 'res 2' was an old key-shift reading, the head's residue is 120.

* frameint Update_Render 0x53EB00: the memory page is the inline member `Build_Memory_Statistics` one level deeper (the client's page-wide nesting); Update_Render keeps its own Draw_Text and resets, and the two file-layer memory-line devices are gone. Key parity needs `fastallocator.h` / `wwmemlog.h` included before the dx8 headers.

#### duration.h / delta_template.h

* A member added to the DeltaItemArrayClass template cannot be padded (no send pad restores sclient's addresses):
  put it on the base DeltaCompoundClass (`Get_Size()`, from the client's FAIL_IF texts).
* Any change, even an unused declaration, flips aux_roots' 8 inline-budget pairs and slot_data_render
  0x6A7C00: draft and full verify first.
* Duration's user-written `operator=` and copy constructor are the client's copy shape, not devices: the implicit ones lose pairs outright; the client copies the `__int64` members one by one through the reference (0x4A6380 holds EndTime in edx:ecx before the test, 0x4FF390 stores from esi, 0x737960 rereads +0x10C4). No other declaration gives it.

#### EA data (.work/eadata)

* The Castanet manifest's 16-byte hash is MD5 with each 8-byte half reversed; key it on full paths (basenames
  lose rows); size equality misled for 8 files. RTPatch's path search patched `common\blood.ini` at the demo's
  `client\ini` copy. 7z's case-insensitive lookup collides MSS32.DLL and mss32.dll. The project's client.exe
  carries Net-7's URL edits in `.data` (P-EA1-2); `.work/eadata/ea2004/` has EA's own.
* `CharacterStarshipCreator.exe`'s payload `Data1.cab` (28 files, 36.8 MB) is a stream of a second MSI (OLE file at
  offset 4,385,985). Carving the cab from its `MSCF` header gives LZX data errors, because the stream's sectors are
  not contiguous. Carve the MSI to the end of the file, extract its streams (7z), then the cab.
* `rtp_parse.py` misreads `enb-up.exe`'s `release\client.exe` entry (`rtp_map.tsv`: garbage sizes and dates,
  `old!=2002`): its header carries 4 more bytes than the others. The raw header names one source, 7,962,689 B (the
  2002 build), and one target, 8,642,625 B: the RTPatch holds no intermediate client.exe.
* A second thunk table with the same hash (the 2002 build's) is no independent test of a retail name: the
  slot's 2002 window covers the same buckets, so judge a hit against the conditional null (`null2002.py`: names
  already in retail's near part, 78 of 102 pass), never against random names (0 of 40,800).

#### eff_robj.cpp / eff_seek.cpp (effects)

* cpacket.cpp's local `Unknown6EF4C0Class` stand-in: the real class loses 0x738970. 0x6EF4C0 is exact only with one D130 dead read in
  0x6EEEA0. Replacing a stand-in class in eff_o.cpp changes clienttest's trace stand-ins and expected.txt. `appfile.py match` outside
  app/client needs `-I auto -I app/client`. Curve members need the base-reference cast for virtual calls.

#### emote_data.cpp

* 0x7E6860 is exact (2026-11-26): the default case's `t = 2.0f` lets VC6 jump to the shared stop block; `deque<EmoteType>` is on the file's own COMDAT copies (0x7E6570, 0x7E7B10, 0x7E7CD0, 0x7E7D70, 0x7E7E00; NAME 3).

#### extrap.cpp (motion code)

* Rotations are `In_Place_Pre_Rotate_Z` (rows 0 and 1, +8 / +0x18; `Rotate_Z` leaves a field-offset residue);
  quaternion compares are quat.h's `Equal_Within_Epsilon`.
* **`-a * K` folds into a load of -K:** write `(-1.0f * a) * K` to keep the `fchs` and a shared `fmul` (extrap.cpp).

#### FontSys (font files)

* FontSys's own `Bits` (+0x2BC) shadows `RenderObjClass::Bits` (+0x18): the client's 0x6D60C0 reads the base
  one (the shadowing was a real POC bug); 0x6D60C0 may need a little budget spent between its inline `Play`
  copies.
* A generated stub for 0x6CE420 (vsnprintf, then Change_Text) leaves every formatted text in the POC empty
  (chat lines, inventory counts): poc_world.cpp's stand-in fills them.

* (2026-12-03, D7, D14, D20) fontdatabase's invented inline `Load` is the client's `Reload` 0x6C1EC0 (body match), its Split_Text layer and `auto_inline` pair gone (Split_Four writes Parse_Justify's loop inline, sibling 0x6C2890). unknown_6ca0c0.cpp 0x6CA0C0: Set_Complete / Add_Dots / Copy_Text layers and 3 reads removed (29 -> 365, C5), then the client's two Get_Length calls put back (365 -> 264; C58); fontsys 0x6D64C0 164 -> 187 with Apply_Shader / Append_Ellipsis written out; Set_Complete as a FontSys setter has no client evidence (C60). Pass_Vertex_Color marked (holds 0x6D80A0).

#### gadget.h / ui_manu.cpp / ui_manu.h

* **A UI class with its own zero `UnknownGlobal` statics breaks the numbered `Cast`** (2026-11, refinery / manufacturing terminals showed no list): once the template globals are numbered, every Cast against a local stand-in type fails and logs `auxdata.h(155)` asserts (thousands per session). Derive the UI classes from the real Delta / aux types (0x6FA6F0's stores, 0x707A20 / 0x5B71A0 numbering); grep a live log for `auxdata.h(155)` when a list stays empty.

* gadget.h's GadgetClass is 0x30 bytes; ui_manu.cpp's local one is 0x34 and pads UIManuCheckButtonClass from
  +0x34, so a copy over gadget.h puts Checked at +0x60, not +0x64: pad from 0x30. ui_manu.h's UIManuClass had
  a stray `#pragma pack(4)` (new size 0xBC8, 4 over).
* A gd_robj.h inline getter and a direct member access compile differently: keep the form the local view had.

#### gd_text_editor.cpp

* FAIL_IF(!Slider) on line 361 depends on the D25 blank lines at 350-357: any line added or removed before it
  needs a 1:1 adjustment.

#### intrface.h (InterfaceClass)

* The `__INTRFACE_MEMBERS` define goes on an existing header-comment line so no `__LINE__` moves.
* InterfaceClass::Unknown_54 is emitted with every ctor of a class that doesn't declare its overrides (cost
  0x515690 in 11 files): declare the client's overrides (+0x54 0x5439F0, +0x60 0x5443F0).

#### inv_render.cpp

* 0x68CCC0 is exact only through a by-value file-static inline `Unknown_Has_Value` (NAME 1) used for both structure tests: a no-byte device, the only exact form of 270 tried (D272, 2026-11-26).

#### land.cpp and the land family (landdmap, Apply_Colors, Get_Triangles)

* The land companion (vtable 0xAE8974, displacement maps, Matrox-only) needs its own file: inside land.cpp the
  land's destructor inlines its delete and loses 0x46A480 / 0x4691A0. No `Get_Num_Polys`/`Get_Cost` override
  unless the client's class has one (land vtable 0xAE8994 hasn't). Program safety (.pld, registry): §3.7.
* Before tuning land lighting, diff the lightmap dumps texel by texel (`run_reference --dump`'s
  `tex_00900_*.bmp` against ours, read with the .pld's horizons): every shadowed texel lit in the original
  pointed at the sun input (0x5286A0 is the CRT's acos: SunAngle is the elevation), not at the land code.
* One texel index n with the pointers built from it gives the client's stepped pointers instead of i-indexed
  addressing (0x46D410); where the client's strength reduction keeps runtime base differences (`ebp - (ebp +
  2)`), the source had a separate pointer per channel (one pointer with constant offsets folds to
  displacements, 0x46D6B0); `extra` declared in its else branch made Apply_Colors exact; `float y` for v2.Y
  and v3.Y made Get_Triangles 0x465D30 exact.
* Every client instance copies ClientPOC's 2022 .pld files, so the land horizon code (0x46E670 / 0x46F120) never runs on a normal run: delete the instance's own .pld (`pldcheck.py`) to exercise it.
* landdmap.cpp is compiled `/YX` with `<d3dx8.h>` first: the client emits 0x468730 after 0x468240 and 0x468E70 last, which key shifts do not change.

#### mv3dview.cpp / mv3dsnd.cpp / meshsnd.cpp / mclient.cpp

* Four objects: mclient.obj 0x7EC3E0-0x7ED140 (the "task helper" 0x7ECC80 is inside it), meshsnd.obj
  0x7ED150-0x7EDCA0, mv3dsnd.obj 0x7EDCB0-0x7EEF50, mv3dview.obj 0x7EEF60-0x7F0F50. asserts.txt credits
  'movie3d.ini' to mv3dsnd.

#### nav_list_builder.cpp

* A POD in a vector whose `insert` helpers are "multiple" wants a user copy constructor (NavLinkStruct's explicit
  one gave 0x7B92A0 / 0x7B95E0 / 0x7B9630 / 0x7B9670).
* 0x7B7EF0 is exact only with the exact text of the headers it includes (client.h, sclient.h -> ui_mesh.h);
  any change swaps two stack slots, and its two vector destructors (0x7B8ED0, 0x7B8F10) then lose their caller
  among 174 identical copies. Under D203 that loss is accepted: name it in the commit and record it in
  attempts.csv; don't work around it.

#### PlayerList destructor (std::list, 0x886C20)

* A destructor that deletes the elements then empties the list: the client's inline erase with an out-of-line
  `it++` comes from `erase(begin(), end()); PlayerList.size();` or `++it` in the delete loop plus `clear()`;
  `clear()` alone inlines neither, `erase(F, L)` alone both.

#### postate.cpp

* One call fed by a duration local comes out as four tail-duplicated pushes; an inline helper whose inlined
  and out-of-line copies must both match took `if (a == b) return(true); return(false);`; `Get_Position()` is
  out of line, the client inlines `Get_Transform().Get_Translation()`.

#### px.cpp / px_wrapper.cpp

* Whether VC6 inlines Is_Valid / Fabs depends on the wrapping comparison: a static `Is_Close(const Vector3 &,
  const Vector3 &)` made 0x456900 exact. A one-case `switch (Type)` in an inline helper gives the client's
  adjusted `this`; `PxObject *o = ...; Vector3 pos = o->Pos;` against a `const Vector3 &` decides the client's
  `add eax,4` (0x452D50 / 0x452020). Guarded `<string>` statics bound app\shared objects too (0x451BD0,
  0x452750).
* px.cpp stays plain (no /YX): the only /YX fit needs dynamic_obj's PCH plus an invented include list. Its `PxBoxAccess::Enter` / `Exit` layer stays: direct `On_Enter` / `On_Exit` breaks Set_Corners 0x44C900.

#### ref_ptr.h

* A `Create` returning `RefCountPtr<Derived>` wants a named local of that type (item property files).
* A template friend function binds to the TU's own RefCountPtr instances, not to the client's: cast to the client's `T` at the call. `FAIL_IF` in an EA template body needs g_assert.h included before ref_ptr.h (else C2065).
* `RefCountPtr::Clear()` does not NULL the pointer: the client's `X.Clear(); X = NULL;` is two statements.
* Including it needs g_assert.h first (G_ASSERT). A script that finds `G_ASSERT(0 != Referent)` by text also
  hits ref_ptr.h's header note: match the whole statement line.

#### ro_proxy.cpp (ProxyRObj)

* Float-returning forwarders get the client's `jmp [eax+N]` tail call only as a ternary, `return (p != NULL) ?
  p->F() : k;` (the if form gives `call`); a copy constructor can use the default base `RenderObjClass()`,
  members copied one by one; the client's Cast_* / Intersect_* call ProxyRObj's own slot, not the proxied
  object's (recursing when one is set): exact as written, kept. The same form holds for mainview.cpp's six float getters and ui_scan.cpp's Get_Space_Client 0x60ECF0, `return (true ? p->F() : 0.0f);` (O3, 2026-11-14).

#### sbase_info.cpp

* A `permstr` static appears in a file through avatar_desc.h (it reaches permstr.h).

#### sclient.cpp / sclient.h / client.h

* Readers outside sclient.cpp (the group units) take `SpaceClientClass::AuxData` as `(DeltaContainer *)`, cast on the line of their aux include (line counts held); sclient.h's shared pad-sensitive header gains no accessor for it.
* A class sclient.cpp newly sees whole (six audio classes; BridgeInterface's enums and uncalled members) can leave
  no pad window: BridgeInterface's first answer was a member guard in the header; the unguarded form worked once
  its deleted `#define` lines became blank lines (a removed line costs `__LINE__`). sendpad's "no value" line reads as if the pad moved; appfile is no predictor for sclient's pad.
* Any declaration added to charview.h or avatar.h, even an inline accessor, moves the 0x702240 window (tsk_login.h
  includes charview.h): guard a file-specific addition with a macro only that file defines, defined before
  `tasks\tsk_login.h`.
* client.h's partial EffectObjectClass clashes with eff_o.h (C2011): include eff_o.h before client.h /
  sclient.h. Including auxdata.h in sclient.cpp breaks kv_pair.h's Type_Name overloads (C2665; blocks
  0x750B60). Headers sclient.cpp includes take ChatPanelUIBase from ui_chat_panel_base.h, not ui_chat_panel.h;
  a new call from sclient.cpp to a panel method needs the method declared where sclient.cpp sees the class.
* `Create_Peek(X *)` needs `RefCountPtr<X>` instantiated earlier in the file; `Send_Packet(&TempPacket(...))`
  is a temporary (a named local costs rows). Do_Frame's lost-connection dialog matches only as an if / else of
  two complete calls. `int id = list.front();` before `std::find` and a named local for a singleton gave the
  client's forms (0x74FA30 / 0x74FEC0, 0x751460). A quick exactness check: an appfile draft of sclient.cpp
  with `// @0xADDR` marker lines (~3 min).
* A plain member test (sclient 0x744C10's +0x34 flag) in the wrong register: a file-static inline accessor for the member read last gives the client's register; the form is provisional (the bytes are its only evidence).

* **The send pad and the unit's order (2026-12-03, PH4, PH5, PH6, D15):** the aux headers' order (Player's tree children first; Hull / Reputation ctors out of class in aux_player.h's objects) puts all 37 functions of 0x7518A0-0x7551D0 in the client's order; sclient.cpp's 35 definitions are in client order (asserts' lines kept; Unknown_73FEF0 / 0x740050 not static: the client emits them first) and 0x744560 sits between Process_AI and Render (client order 0x744260 / 0x744560 / 0x744670 / 0x744690). The pad-less window then holds sendpad.py's whole watch set around 0 (the send pad looks removable; the handoff sweep decides). Moving auxdata.h earlier in sclient.cpp moves the window; sclient's copies of 0x701D70 / 0x702240 are not pad evidence (co.obj supplies them). D15: Init 0x741180 9 -> 4 reads (`Peek_Environment_Map_Manager`, `Get_Player_Chase_Camera_Module`), 0x744560 12 -> 2 (`Unknown_Find_Set_Field`), 0x74C3B0's dead `size()` -> AvatarClass `Get_Desc()`, 0x74DFF0's layer -> `lines.clear()` + `Is_Active()`. ScriptedMovieCameraStruct::operator= 0x80B100 is client code (called at 0x800C9C).
* sclient.h's `Unknown11AC` / `Unknown120C` are `std::deque<unsigned int>[2]` (the thunk order puts all twelve deque slots on `deque<unsigned int>`, `int` / `long` / `unsigned long` miss every one); the id parameters of 0x74E710 / 0x74EB00 are `unsigned`. 0x7436A0 stores through a reference to `Unknown28` (`T &r = M; r = ...;`): the client rereads +0x117C / +0x1178 after the store, which a volatile cast only imitates.

#### settings_store.cpp / unknown_6af220.cpp

* Declarations added to tsk_game.h flip ui_radio_main 0x5E9410 in verify's path only (the BrowserType enum's position compensates). The five
  `map<string,string>` instances 0x6B15E0, 0x6B1A40, 0x6B1EC0, 0x6B1F40, 0x6B1FC0 belong to the window object 0x6AF220: exact settings_store code calls
  them out of line as the client does, so the window's file must hold them.
* A new name in a widely included header (even `friend struct X;` in kernel.h) can move fragile order-only functions in other files (settings_store 0x7CB8F0): reach test access through a derived class instead.
* **ATL dual dispatch (2026-12-07):** `GameDispatchClass` uses `GameDispatchBaseClass` + `ATL_NO_VTABLE` + `CComObject<GameDispatchClass>` backed by a checked-in MIDL-generated `[dual]` `IGameDispatch` header (`app/client/gamedispatch.idl` / `gamedispatch.h`), keeping `LIBID_EGAMEDISPATCHLib` (`0xB07290`) and exact dispatch/Release/QI COMDATs without introducing hand-rolled `IDispatch` vtables or touching `tsk_game.h` include order.

#### sgistl hash_map (attrib_dir.cpp, ini_manager.cpp)

* **The hash containers' source (libs/sgistl/hash_map.h, stl_*.h rebased by `tools/vc6/sgistl_adapt.py` onto `roots.SGI_STL30`):** `_Bucket_allocator` derives from `allocator<_Ty>` and has a static `allocate()` (ordinary source, no D302 device: SGI's allocators have it static); nodes and buckets are built through `std::__construct` (thunk-proven: `std::_Construct` misses the order) and destroyed through `std::__destroy` (SGI's `destroy()`) behind `_M_destroy_val`; `select1st` and `identity` stand in SGI's own stl_function.h, cut to what VC6's `<functional>` lacks (2027-01-01). There is no `simple_alloc` / `node_allocator` typedef: `_M_get_node` and `_M_put_node` are SGI 3.2's member form, calling a node allocator held as a table member (VC6 has no rebind: `_Charalloc(sizeof(node))`; the client's thunk-confirmed hashtable names take `allocator<T>`, SGI's `__STL_USE_STD_ALLOCATORS` form), placed after the three functors (the client addresses them at +0..+2). Only `_M_destroy_val` stays a D302 layer (load-bearing: it keeps `delete_node()` emitted rather than inlined into callers; a member call inside `delete_node` keeps it out of line, call depth does not matter, but only while both of its callees are hashtable member calls: a static `simple_alloc` or a free-function layer lets VC6 inline it into about 70 functions. Retail is SGI 3.0 plus Westwood's own changes: no SGI release (3.0 to 3.3) has `_M_destroy_val` or `__construct`, 3.11 on rename every identifier the thunk order proves, and SGI-text node forms lose about 70 hash-unit functions outright). SGI's five friend `operator==` are restored (`__STL_NULL_TMPL_ARGS` is empty under VC6 in SGI's own stl_config.h). SGI 3.0's own `new_node` / `delete_node` text puts the three hash units in their key windows but inlines `~pair` where the client calls 0x83BEA0 out of line, losing many pairs: refused. The explicit `hash_map` / `insert_unique_noresize` specialization hacks are gone from attrib_dir.cpp, ini_manager.cpp and the hashtable units; 0x677410, 0x71D2F0 and 0x7F1470 are exact. An allocator whose `deallocate` comes from a base made 0x677410 and 0x7F1470 exact but lost 19 pairs elsewhere: not kept. The bucket vector's own allocator name is still unknown (`_Bucket_allocator` is ours).
* **A declaration added to `hash_map.h` moves pad-sensitive pairs app-wide:** run `tryv2.py` over the 43 hash users (about 35 s a form) before keeping a header edit there; it catches the header's losses (3-4 variants over the 11 hash units take about 2 min).
* **`_M_destroy_val` is the form for the hash_map's pair destruction:** stl_hashtable.h's `_M_destroy_val` fits 110 of the 114 client pair callers; a `push 1; call _Tidy` beside a `??_G(0)` site is an inlined `~pair` (inline budget), not the deletion form (FontDatabaseClass::Remove_String 0x6C3030).
* ini_manager's `SingletonClass<INIManager>` destructor is the implicit one (the user-declared empty line is commented out, line-neutral): 0x4EAB00 / 0x4EAB30 / 0x4EAB60 stand in the client's order. attrib_dir's `AttribDirCollective::MemberStruct` has the implicit constructor (retail's thunk table has no `??0MemberStruct`; keep the line count with a comment, FAIL_IF's `__LINE__` moved Value_Changed 0x4DCD40 once); the client emits both list destructors before both vector destructors, and an explicit inline `~ActiveIteratorsClass` is refuted.

#### ship customisation (ui_ship_cust.cpp, ui_shipcust.cpp)

* The client has both ui_ship_cust.cpp (0x6186A0-0x61E8xx, not in the tree) and ui_shipcust.cpp (from
  0x620E40): check the window with `appfile.py show` before placing anything in 0x618xxx-0x61Exxx.

#### ship_equip_pip.cpp

* 0x542250 is exact (2026-11-26): target and unit are one SphereClass from a named centre, by the client's dead radius store at 0x542292 and the slot adjacency. 0x542A10 is exact: the to_object rotation about the sphere centre (EA's W3DView GraphicView.cpp, reference only), four live named scalars; its six Translate rows sum as the client's (test-plan B-22).

#### shiputils.cpp

* `appfile.py match` refuses the file ("the object lacks void") unless `--allow-missing`: the parenthesised `static void (Unknown_80EAF0)(...)` definition.

#### stredit.h

* `#include <string>` must not go there: a forward declaration of `std::basic_string` with its three
  parameters works.

#### spln_db.cpp / rs_list.cpp / rs_proj_sup.cpp / unknown_431e30.cpp (the /YX lag)

* The late GenericNode / GenericList / RefCountClass inlines of spln_db, rs_list and rs_proj_sup are the PCH lag: about 300 pad equivalents of inline body code more ahead of listnode.h / refcount.h would fit (at the top of rs_track.h or rendobj.h; inside refcount.h / listnode.h it overshoots), and no header the units use gives that weight, so the three stay unfitted (count-fits refused: chunkio + wwprofile, mempool + vector4, multilist + wwprofile before rs_track.h). Lead: the client's `__FILE__` / include-route evidence for a heavy first include. unknown_431e30 reuses no `.pch` (it starts with `<stdio.h>`; no input unit does) and the client's order is a PCH-creating unit's: `/YX` moves 0x4334D0 / 0x433CE0 about seven functions early (2 -> 2); 0x433CE0 is a bare `et` folded from 21 EH-unwind callers, its name a guess.
* 2026-12-13 (IM7): `lagmodel.py` (§3.1.2) settles none of spln_db, enbassetmgr, winmsg, unknown_445740, inpkeys, unknown_431e30, rs_list, rs_proj_sup, unique_design_id_lookup, unknown_79d250, encode: each needs another text of a library header or a lost E&B header.

#### tooltip.cpp

* 0x6AB930 needs a named callback local in SignalMap's `Remove` template body (unknown_signalbase.h) under one non-template inline layer: the client passes the callback by `lea` after calling constructor 0x6AC050.

#### tsk_login.cpp / tsk_login.h

* Including a packet header mid-file turns a handler order-only: keep the one-line views with the real
  signatures (P-P9-3). Template bodies in a header tsk_login.h includes broke kerneltest.
* tsk_login.h's include and forward-declaration placement (CharacterViewClass forward-declared, charview.h / sclient.h included after LoginTaskClass) decides ui_avsel's function order; interim (D137). Moving an include out of a header breaks the units that relied on it.

#### ui_avatar_cust.cpp

* In drag functions `tm[2][3] = 0` is the client's (a missing 12th dword of the matrix copy). Forms that move
  spills / scheduling: box edges or float locals declared up front, a Vector2 set member by member, an inline
  Set(u, v), Matrix3D Set_X / Set_Y_Translation instead of `tm[i][3]` stores, a named local for a virtual's
  result. Adding 0x5513E0-0x551C80 made 0x550A10 inline a third Rotate_Y, and 0x551BF0's form flips with
  0x551520's body. Switching the file from a local view to real headers added inline slots and grew the TU's
  inline budget: 0x550A10 needed one more D130 dead find; recheck such functions after every view-to-header switch.

* (2026-12-03, D11, N1) avatar.h `Set_Head_Mode(bool)` (was Unknown_Inline_231) sets IsHeadMode and Unknown214 together as the client does at 7 sites: 0x556B20 6 -> 1 reads, 0x54DFE0 2 -> 1; with `TutorialManagerClass::Get_Instance()` (ui_avatr 0x553AF0 11 -> 2). Including avatar.h drops sbaseview's 0x6A1180 and co's 0x6FD310 to pad-held (flux, C18).

#### ui_avatar_dialog.cpp

* A `std::string` member initialiser is inlined only when the +0x1C member is read through `Peek_Mesh_Object()`; a
  direct field read calls it.

#### ui_class.cpp

* The float-field key event `ControlKeyComboStruct(0x1B, 0)` cuts 0x646360's zero count; GadgetSlider's Value
  is read through an inline float getter. Two Get_String calls in an if / else tail-merge at the call; dead
  `Descriptions.size()` reads move the inline budget (2-3 gave 0x576AC0's 17 inlined assigns).

#### ui_combobox.cpp / cameraeffects.cpp

* The client's two fmuls need the intermediate in a named local; a flag the client stores before an unrelated
  load needed `volatile` (0x57AC70 / 0x57AD50).
* ui_combobox.cpp has a `#line 310` (l.238): compile-error line numbers below it are shifted.

#### ui_dynamicwindow.cpp (the dynamic window family)

* In the family a factory's RefCountPtr result passed on wants a named local (bullet in §3.3.2).

#### ui_guild.cpp

* 0x81AEB0 sorts guild members with `strcoll` on the narrow names (the callee 0xA297A7 is `strcmp` + `__crtCompareStringA`; symbols.json named it `_wcscoll`, and the earlier reading of a wide-character compare of byte pairs rests on that wrong name).

#### ui_hot_keys.cpp

* Key-name lists passed to `Add_Keys` / `Remove_Keys` all as implicit `const char *` give the client's assign split.
  `(float)i64 / (float)i64` is `fidiv`; the client's two `fild qword` and `fdivp` are `(double)` casts. A toggle
  with flag-dependent arguments: if / else with constants per call (passing `!flag` gives `sete`).

#### ui_mfd.cpp

* Worth trying the "find out of line, Get_Value inline" codeless-layer form (target_reticle.cpp 0x7C5690) on
  0x5BDED0 / 0x5BE120.
* ui_mfd's `??_E` order: ui_mfdm.h at the end of ui_mfd.h gave the client's order in one verify and several thunks out in another (rule 8 of the COMDAT emission rules): not landed.

#### ui_pterm.cpp / pt_data.h

* VC6 inlines a member defined later in the same .cpp: a tiny function the client calls out of line lives in another
  object (unknown_5de6e0.cpp). Read `Layer.Scene` directly (`Peek_Scene` is out of line); reset a shared pointer to
  NULL inside the `if (p)` block; a ternary computed before a `new` is a local; a switch with shared break / return
  compiles to a compare chain, a `return(true)` per case gives the jump table.

#### ui_registration.cpp (msxml, D222)

* `#import` the client's own type library, found by its GUIDs: a coclass CLSID is data, so pairs never see it;
  msxml3.dll's `DOMDocument` is `F6D90F11`, not the client's `2933BF90` (`.work/msxml/guids.py` searches
  client.exe for a GUID list). The full msxml3.tlh lost 0x5FA5F0; msxml.dll's whole header does not. The
  `_com_ptr_t` wrapper copies in unknown_7dfed0 / ui_registration are two COMDATs in two objects.
* RegistrationInterface's 0x5FB330 / 0x5FB540 / 0x5FB750 are members (0x5FA900 calls 0x5FB330 with ecx =
  this). The `$E` flag initialisers 0x5EED20-0x5EF070 are identical (`multiple`) or too short (`short`) in
  appfile and mostly not known function starts, so they don't count as pairs (file attribution of that range
  not verified).

#### ui_shard.cpp (character creation)

* A step hook that jumps to creation's galaxy select must create the narrator (0x67AB20 / 0x67C440) or
  ui_shard's constructor crashes.

#### ui_starbase.cpp

* 0x63F490 / 0x640F50 / 0x63E930 were exact once the Matrix3D temporaries' order was fixed (2026-11-26): their literal-class rows were that order; run behaudit (lit 0 rows) before editing. 0x634140 assigns the ambient avatar after Create_NEW as the client reads it (0x634634).
* Retyping UIStarbaseClass +0x190 breaks the destructor 0x633B50. Integer copies of a point go through a named
  TPoint3D (`Get_Point`); a vector member the client initialises as `Member(0)` is written that way.
* The file is padded with blank lines so FAIL_IF `__LINE__` values match the client: copy a draft whole or keep line counts, and replace a removed NOT EXACT line with a plain comment instead of deleting it.
* COLLISION_TYPE_0 is 2 and COLLISION_TYPE_1 is 4: check the client's push.

#### unknown_7cef30.cpp (SubsRequestClass)

* 0x7D4E30 `Add_Param` reads `*Query.rend()`, the VC6 string's refcount byte `_Ptr[-1]`: the client's own behaviour, kept (2026-11-26; test-plan B-23). It is exact with the dead `Query.size()` reads in `~SubsRequestClass`.

#### vector<string>::erase (0x4FC7C0)

* The client's call is always one inline layer below the call site (a dtor calls its own `Unknown_5C()`, which
  reaches the clear helper then `clear()`); fills use `push_back`, not `insert(end(), x)` (the client's last
  push_backs show as insert(it, 1, x) calls). Exact: 0x5E76B0.

#### wlib (libs/wwonline)

* Renegade's `Code\Tools\RenegadeGR\wtime.cpp` is the client's revision (no localtime_r wrapper, no "aa"
  format), not matchbot's: look for older per-file copies in RenegadeGR before changing matchbot's.
  wstring.cpp's and configfile.cpp's client revision is E&B's own, matchbot's with E&B's changes (its `//
  EnB:` block); matchbot, mangler and Renegade's Tools\wlib are one text (tell: no Joe Howes / MDC additions).
* wlib is built with /GX (`LIB_FLAGS['wlib']`): a by-value return of a class with a destructor leaves a
  construction flag (`push ecx; mov [esp+8],0`) even without an EH frame, a cheap sign of /GX.
  `tools/re/names.py` does not scan libs/wwonline (not re-verified; O29, 2026-11-14: unknown_8b45b0.cpp's functions
  got no NOT EXACT / name marker rows from it; progress.md §4 Tools item).
* gaps.py pairs configfile wrongly (the client's object is 0x8B23C0-0x8B3E70: ctor, dtor, clear, readFile,
  enumerate, getString x2, getInt x4): confirm with `client.py callers`. A static helper whose last caller is
  one function gets inlined (Get_Date_From_Day into getTime once getYDay is gone).
* arraylist.h's getPointer sets the out pointer NULL on a miss: don't write call-site NULL forms. A 2-argument
  `Dictionary::remove(key, temp)` frees enough budget for remove itself to inline; wlib's 1-argument wrapper
  keeps it out of line. Dead getSize / getEntries spend nothing.

#### wnet (E&B's TCPCon, UDP)

* A reset connection is `CONNRESET` (-16): reads and writes end quietly on it and `isConnected` treats it as
  closed; `pumpReads` needs a dead `retval = -1;` (the client's stray `or edi, edi`). wnet's udp.h defines
  `close` / `read` / `write` as macros under `_WINDOWS`: app files that include it `#undef` them
  (app/wwudp/udp.h forwards to wnet's and does).

#### ww3d2

* A `SNAPSHOT_SAY` costs inline budget (`Apply_Default_State` 0x9270D0): try them first when inline calls
  switch at another point. meshmatdesc's 0x946EB0, 0x947490, 0x947310 differ in `UVSource` load order that
  moves with unrelated headers: noise (D18, D28). 0x4E9CB0 is E&B's `::operator new`, never inlined.
  dx8webbrowser: E&B's `BrowserEngine.dll` (D21).
* Before reverse engineering an asset-manager or render-state class, look for EA's published source:
  `C:\EnBDevelopment\EA\CnC_Renegade\Code\ww3d2\hueshift\enbassetmgr.cpp` is E&B's ENBAssetManager
  (Make_*_Unique, Recolor_*, Create_Render_Obj with HSV).
* SimpleSceneClass adds at the head and renders from the head: an object meant to draw after another is added
  before it. RenderObjClass's Set_Animation overloads are in reverse order: the combo one at slot 0x94, the
  no-argument one at 0xA0; 0x90 is Update_Sub_Object_Transforms.

#### wwshade

* Older than ZH in places: an error asking for a ZH WW3D2 feature isn't evidence (`CheckTranslucent`,
  `MultiListIterator::Last`, `get_deformed_vertices`). Registered names and class-id bounds show missing
  modules (no LegacyW3D).

#### wwudp (app/wwudp)

* E&B's UDP is 0x2C bytes (a second socket, a list of CONNRESET peers); udp.cpp includes <string> and app's
  permstr.h directly (interim). pk.h shadowing: see app/packets.

#### Zero Hour porting (every EA library)

* D9 places ZH edits. A one-sided trailing block or a callee-saved register shift is usually removed code:
  diff Renegade, Generals, ZH (`//DMS`, ZH tags, commented-out lines, `b_wire` "(gth) Renegade-specific hack",
  HY "Earth and beyond"), scan the client's strings (`tools/re/strscan.py`), diff ZH's file-header history
  topics. Enum values are evidence (gradient mode 5: `GRADIENT_MODULATE2X`).
