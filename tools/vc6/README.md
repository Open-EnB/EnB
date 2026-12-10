# Build-VM tools (tools/vc6)

Everything that compiles with the client's compiler (VC6 SP4) in a build VM, and the library
import machinery. Configuration, the VM pool and its rules: [docs/toolchain.md](../../docs/toolchain.md)
§1. Workflow, the fix loop and its traps: [docs/workflow.md](../../docs/workflow.md). The
reverse-engineering side (byte matching, gaps, vtables) is in [../re/README.md](../re/README.md).

Setting up a build VM and the pool's base from nothing: [docs/setup-vc6.md](../../docs/setup-vc6.md)
(`setup/New-BuildVM.ps1`). Local settings (VM account, key, pool folder, template VM, cap) live in
`.work/vc6_config.json`, read by `vc6config.py` (its docstring lists them and their variables).

Build VMs are addressed by IP only. After a VM restart run `python tools/vc6/vc6.py discover`.
A job takes its VMs from `ENB_VC6_HOSTS=<user>@<ip>[,...]` (printed by `pool.py lease`).

## On the workstation (D311)

The VC6 tools also run on the host itself, without a VM, with the same objects and images as the VMs give.

- **Install** (once, no setup program: SHA-1-checked file copy of 2,098 files, the two VC6 ISOs of
  `C:\EnBDevelopment\Tools\Media` mounted): `tools/vc6/setup/guest/Install-VC6.ps1 -Manifest tools\vc6\setup\vc6-files.tsv
  -Target C:\EnBDevelopment\Tools\VC6`. Another folder: `vc6_root` in `.work/vc6_config.json` or `ENB_VC6_ROOT`
  (`vc6config.py`; default the VMs' path, else `C:\EnBDevelopment\Tools\VC6`, whichever exists).
- **The switch**: `ENB_VC6_LOCAL=1` (Git Bash: `export ENB_VC6_LOCAL=1`; PowerShell: `$env:ENB_VC6_LOCAL='1'`), then the
  tools as usual: `verify.py --lib app`, `build.py build`, `build.py link --program client-exact`,
  `imagediff.py --link`, `wt.py bring-over`. `--pool K` is accepted and ignored with one line (no lease); trybatch and
  appfile lease nothing either.
- **Same bytes**: cl gets the environment VCVARS32 gives on a VM, with the install named through the junction
  `C:\EnBDevelopment\_vc6\VS6` spelled 8.3 (`C:\ENBDEV~1\_vc6\VS6`) so that it is exactly as long as the VMs'
  `C:\PROGRA~2\MICROS~2`: c1xx orders some symbols of an object by heap addresses that move with the INCLUDE paths'
  length (C:\ENBDEV~1\Tools\VC6, one character longer, changed 109 of 1,055 objects: a template's vtable
  destructors in another order, code bytes equal; then the link placed some functions elsewhere). Measured
  2026-12-09: all 1,055 objects equal to a VM build of the same tree (COFF time stamp aside), host builds run to run
  equal, `client-exact` linked on the host equal to the VM's but for the 3 link time stamps.
- **Serialised**: one job at a time on the machine (`vc6.vm_lock` on `%TEMP%\enb_vc6_vmlocks\local.lock`, every tree's
  job: they share `subst E:` and `C:\EnBDevelopment\_vc6`); a waiting job prints the holder (pid, tree, command).
  E: must be free on the host. Inside one job the compiles run in parallel: `ENB_VC6_JOBS` cl processes (default half
  the logical cores): build.py splits each library, verify.py spreads app's chunks and the libraries over that many
  slots, as over leased VMs (the same objects: compared byte for byte, all 1,055).
- **Incremental build and the image loop** (builder HV2, 2026-12-09): `build.py --incremental` (or
  `ENB_VC6_INCREMENTAL=1`; workstation only, a VM builds in full with one line) compiles only the sources changed since
  the stamp `DIR/<lib>/incremental.json` into a copy of the kept objects, a `/YX` chunk whole, then lib / members /
  symbols / summary / tar as a full build; any header, setting or tool change gives the full build (`incbuild.py`'s
  docstring has the rules). Measured on app: one plain .cpp 3.4-3.8 s, a `/YX` stretch member 11 s (its 45-file chunk),
  nothing changed 0.6-0.9 s (DIR/app/ untouched), a header 31 s (the full build); every case's objects, app.lib,
  members.txt, symbols.txt and the client-exact image (but for its 3 link time stamps) equal to a clean full build's.
  `imageloop.py` is the loop's one command: build app incrementally, link client-exact, imagediff --exact, one summary
  (one-file edit: 6.3 s in all, against ~37 s with the full build).
- **The root-length experiment** (builder EV1, 2026-12-09; off by default, never for a verify or a landing):
  `ENB_VC6_EXP_ROOT_LEN=N` spells the install root N characters long (4 and up; from 18 a junction `_vc6\x...`,
  below it a junction under `_vc6\exp_drive` reached by `subst R:`, `ENB_VC6_EXP_DRIVE` another letter) in the
  variables `ENB_VC6_EXP_ROOT_VARS` names (INCLUDE, LIB, PATH, MSDEVDIR, MSVCDIR; default all), every other entry as
  the default's; `python tools/vc6/vc6.py exp-cleanup` removes the junctions and the subst. `lensweep.py` builds and
  scores length classes (README row). Unset, the 20-character default of `vc_root_alias()` stands. Measured (EV1): of the five
  variables only INCLUDE's root changes objects; cl's TMP (not TEMP) does too, in 20-character steps (ui_mfd.obj:
  4-18, 19-38, 39-58, 59+ characters four variants; the workstation's and the VMs' TMP lie in 19-38); the /Fo folder's
  length and a command line instead of the response file do not; the tree's own /I spellings do (a worktree's
  `C:\EnBDevelopment\EnB\.work\wt\X\...` entries, 12 characters longer than the main tree's, give other objects).
- **Timings** (16 logical cores; VM figures from pool VMs): build of all 11 libraries 162 s serial, 56 s with 16
  jobs (VM `--pool 2` app alone 115-140 s); app alone 138 s serial, 37 s with 8 jobs, 39 s with 16; exact link 3 s
  (12-24 s on a VM); `verify.py --lib app` 76 s with 8 slots (compile 28 s + match 47 s), 176 s serial (VMs
  `--pool 2`: 126-134 s, compile 61-65 s); `verify.py --lib wwlib` 9 s (VM 27 s). Serial app compile: 75 s user +
  47 s kernel CPU in 138 s.

## The VM and the pool

| Script | Does |
|---|---|
| `vc6.py compile [--flags F] [-I dir]... [-D name]... [--sync dir]... --out DIR files...` | Compile sources in a VM (same paths as on the host), bring the objects back |
| `vc6.py run "command"` | Run a command in the VM after VCVARS32 |
| `vc6.py check` | Print compiler and linker versions of every VM |
| `vc6.py discover [--network CIDR]` | Find the build VMs (SSH with our key and VC6, at the addresses Hyper-V reports for running VMs, or every address of CIDR), save them in `.work/vc6_hosts.json` |
| `vc6config.py` | The local settings, `.work/vc6_config.json` with `ENB_VC6_*` overrides (user, key, pool_dir, template_vm, prefix, max_vms, reserve_gb, switch, vc6_root: the workstation's install, D311) |
| `setup/New-BuildVM.ps1 [-AcceptDownloads]` | Build the VM and the pool's base end to end; no Python on the host. Lists its downloads with the third-party notice and asks first (`-AcceptDownloads` for an unattended run) ([docs/setup-vc6.md](../../docs/setup-vc6.md)) |
| `setup/EnBSetup.ps1` (dot-sourced) | The PowerShell helpers of New-BuildVM.ps1 and Build-Client.ps1: `Confirm-Download` (the notice and a y/N), `Save-Download` (hash-checked), `Get-VC6Media` (the VC6 and SP4 discs from the Internet Archive: SHA-1 check, 7-Zip, MDF -> ISO), `Invoke-VMBat`, `Test-BuildVM`, `Get-SdkSha` |
| `setup/guest/Setup-Guest.ps1`, `setup/guest/Install-VC6.ps1` | In the VM: OpenSSH with the key, VC6 SP4 by file copy from `setup/vc6-files.tsv` (SHA-1 per file), the base's settings |
| `setup/Test-BuildVM.ps1 -Target user@ip` | A VM compiles as VC6 SP4: cl 12.00.8804, link 6.00.8447, `@comp.id` build 8799 |
| `pool.py list` | Pool VMs, their state and leases, VMs busy (being created, stopped, destroyed) and the lease queue |
| `pool.py lease --agent NAME [--count N] [--holder-pid P] [--timeout S] [--wait S]` | Start VMs and print `ENB_VC6_HOSTS=...`; the lease dies with the holder pid (`$ENB_HOLDER_PID`, `$CLAUDE_PID`) or after `--max-age` hours, or with the lease process if it ends before its VMs are ready. A VM starts only while the host keeps `reserve_gb` free after its 2 GB start. At the cap (or with others queued) it waits first come, first served (D232; a ticket in `.work/pool/queue/`, a dead waiter's dropped) up to `--wait` seconds (1800; `0`: exit at once with "pool cap", as before), a progress line on stderr each minute; `verify.py --pool` and `appfile.py --pool` wait the same way (verify leases before it takes the importer lock, D234). `leases.lock` is held only to decide and save: creating, starting, waiting for and stopping VMs run unlocked |
| `pool.py release --agent NAME` (or `release VM...`) | Give the VMs back |
| `pool.py reclaim [--max-age H] [--idle-minutes M] [--prune [--keep K]]` | Release orphaned leases, stop idle VMs, optionally destroy free ones beyond K |
| `pool.py stop-idle [--minutes M]` | Stop free VMs idle for M minutes; each idle stop compacts the disk, and one still over 25 GB is reset to the base |
| `pool.py create [N] [--max M]` | Make N differencing clones of the base disk |
| `pool.py destroy VM...` or `--all-free` | Delete pool clones (never other VMs) |
| `commit_mine.py MSGFILE [SPEC.json] [--base REV] [--file NAME ...] [--addr A ...] [--path F ...] [--library-files] [--dry]` | Commit only your own work when the index is shared with other builders (D62, D112(2)): the `whole` paths as they are, plus only the hunks of shared files (`importer.py`, headers) whose +/- lines contain your keywords; built in a private index (one per run) and landed by compare-and-swap (`commit-tree`, then `update-ref <branch> NEW OLD`; one rebuild on a moved HEAD, then a loud failure). The ledger by whole shard: `--file NAME` takes `<lib>/NAME.json` and its stem's header shards (a header name as NAME takes that shard), as the working copy has them (added, changed or removed); `--library-files` takes every `library.json`. `attempts.csv`, `not-exact.md`, `names-review.md` by row, always: HEAD's file plus/minus the rows whose address (`--addr`, SPEC `addrs`, 0x keys, the --file blocks' in_tree) or file (`--path`, SPEC `files`/`whole`, the blocks' sources and headers) is yours; their count lines follow. `--dry` lists the choices |
| `commit_rows.py` | commit_mine's row merges (no git): csv records with multi-line fields, .md table rows by path (ledger shards are taken whole) |
| `wt.py new NAME [--base REV]` / `list` / `bring-over NAME [--target B] [--lib X] [--dry] [--preflight-only] [--skip-naming NAME]` / `bring-over A B C..D [--batch-name N] [--target B] [--dry] [--picks-only] [--resume]` / `rebase NAME [--onto B] [--continue] [--pool K]` / `list --unlanded` / `remove NAME [--delete-branch] [--force]` | Builder worktrees (D113). `new`: `.work/wt/NAME` on branch `wt/NAME` at REV (HEAD), junctions `.work/locks`, `pool`, `pseudo`, copies of `vc6_hosts.json`, the `.dgram` captures and the non-app libraries, the base in `.work/wt/NAME.base`; importer.py there runs as agent NAME. **Stacked**: `new C --base wt/P` also records `parent P`; bring-over refuses C until P's commits are on B unless P comes before C in one batch; `list` marks C "parent landed: rebase" once P landed, and `rebase C` then replays C's own commits only (`--onto B <P's recorded tip>`). `bring-over`: the branch's commits not yet on B (master) are fast-forwarded or cherry-picked in a scratch worktree `NAME.bo` (conflicts resolved as in the batch form; any other conflict refused; when a generated file took B's side, report, names.py, notexact.py and a generated commit after the verify), the libraries they touch verified there (`verify.py --pool 1`), and B moves only when no address is lost outright against B's ledger (D202: D66 moves and shared holders land, printed, and the merge still needs the maintainer's `/accept-d66`) and the commits record what the verify gives, and no function new in app/ is still defined by a test program's hand stand-in (`standins.py`, item 6a; single and batch) and, when the commits touch app/, stubs/, programs/client/, tests/clienttest/ or tests/udpreplay/, the client (no unresolved symbol, no stand-in object), clienttest and udpreplay link there (`linkgate.py`, item 6b; once per batch; `--no-link` skips it with a warning): under the importer lock, by compare-and-swap, the checked-out worktree's uncommitted copies 3-way merged; when B moved meanwhile by commits touching none of the landing's paths and no generated file, the landing is replayed onto them (no re-verify), else refused naming the overlapping paths. A modified non-generated tracked file in the builder's worktree stops it. **Preflight** (both forms, first, seconds: no importer lock, no VM; not on `--resume`): every refusal decidable without compiling, one line per branch (`preflight NAME: ok` / `REFUSED, builder|coordinator acts: ...`), the whole bring-over refused when any is: a dirty builder worktree, a stacked branch before its parent, merge commits, the naming check (`declcensus.py --changed <merge-base>` at the branch tip, as the lander's; `--skip-naming NAME` for a waived branch), the cherry-picks with the landing's conflict resolution in a scratch `.work/wt/<first>.<pid>.pf` at B (a batch in order: a branch that picks alone but not after the earlier ones is the coordinator's), the loss rule on the committed ledger records against B's accepted corrections, the stand-in check, a dirty B (batch) and B's checked-out uncommitted copies that would not 3-way merge. `--preflight-only` stops there: run it from any worktree before reporting a branch (tools/test_wt_preflight.py). **Batch form** (two or more branches, a range `A..B`, or `--batch-name`; D202), one verify over all of them: each branch's own commits cherry-picked in order onto one scratch worktree `N.bo` of B (patch-equivalent and empty ones skipped); generated files take B's side, attempts.csv keeps both sides' rows, libdefs.py and importer.py keep both sides when both only add and the result compiles, a conflicted ledger shard takes B's side (keeping the branch's description); any other conflict stops with the file and commit named, B untouched and the scratch left mid-pick (finish it, rerun with `--resume`, or `wt.py remove N`). Then `verify --lock-wait`, the same loss rule, `report`, names.py, notexact.py, a generated record commit; B moves only if clean (a dirty B is refused and named; a moved B as in the single form). `--picks-only` stops before the verify. Also the cure for "the commits record other pairs than the verify gives": `bring-over A --batch-name N`. `rebase`: the builder's own worktree rebased onto B (default the run branch it was based on), conflicts resolved as in the batch form, any other conflict stops the rebase with the file named and the commands to finish (`--continue`) or abort it; then verify of the touched libraries, report, names.py, notexact.py and a generated commit; `tools/agy/rebase_gen.sh` is this plus a bring-over. Generated files are never merged: target's side, then regenerated. `tools/re/symbols_named.json` is merged row by row (`namedrows.py`, keyed by address: both sides' new rows kept, the branch's changes win; refused, rows listed, only where both sides renamed one row differently), symbols.json takes B's side and `symbols.py --apply-named` rewrites it and ghidra_symbols.py (rebase, bring-over and the preflight's picks); the preflight also refuses the branch's rows whose `replaces` is not the exact / vtable symbol symbols.json holds (`namedrows.py check`), and `rebase` warns of them. `remove`: junctions first (rmdir), then `git worktree remove`; refuses a dirty worktree, or a branch with commits on neither master nor a run branch (listed; cherry-picked, rebased or patch-equivalent copies count as landed), without `--force`. `list`: every worktree, its base, commits ahead, dirty or clean; `list --unlanded`: the wt/* branches with unlanded commits (pacing.py's heartbeat prints its first line) |
| `standins.py check [--rev A..B] [--repo DIR]` | Pipeline-plan §4 item 6a, seconds: the functions A..B defines anew in app/ (by qualified name and parameter types) that a test program's hand stand-in still defines (`stubs/app_stubs.cpp`, `tests/clienttest/client_stubs.cpp`, `ui_stubs.cpp`; the client has none, linkgate.py holds it to that): exit 1 with symbol and stand-in file:line. Notes, not refusals: a coexistence A already had, a stand-in the change adds itself, a stand-in marked `standins: keep` (on or just above its line). Default range: the builder worktree's recorded base..HEAD, else HEAD~1..HEAD. Run it before asking for a landing; `wt.py bring-over` runs it after the verify |

## Building and linking

| Script | Does |
|---|---|
| `auxpad.py sweep [--from 0 --to 63] [--agent NAME] [--host IP \| --pool]` / `set N` | `sweep`: compile co.cpp alone (the aux-data roots' block and pad block there since 2026-11-19b; one pool VM leased and released, one pool VM leased and released, or `--host`) with each pad value and print pad -> which of the six end-of-file constructors are exact, and the all-six windows; the importer lock is taken per variant, not for the sweep (workflow.md 3.3). `set N`: write co.cpp's pad block (CoSymbolPadType) in place, the value's only copy (0 drops the block, N appends it when missing). Every value's exact address set goes to `.work/log/auxpad-sets.json` (`--sets PATH`), the input of `tools/re/matchaudit.py pad` (D240). |
| `pchorder.py project FIRST LAST [--mode cur\|all\|none\|alpha\|sep]` / `variants UNIT VARIANTS.py` [--extra FLAGS] | Function order of app units under `/YX` on one leased VM (`ENB_VC6_HOSTS`): `project` compiles a stretch of retail's link order in one cl batch with one shared `.pch` (MSDEV's project build; `alpha` = verify's order, `sep` = every unit its own `.pch`), `variants` compiles source forms of one unit (copies `UNIT__name.cpp`, deleted after) with its own flags; both print fnorder's out-of-order functions per unit. The docstring holds the measured `/YX` rules (reuse by leading-line prefix; a created `.pch` emits its inlines with a lag of about one function per inline defined ahead of the header). Objects in `.work/pchorder/`. Builder YX2, run 2026-12-09. |
| `keyshift.py sweep [co\|send\|both] [--from 0 --to 63] [--pool K \| --host IP] [--set]` / `set co\|send N` / `profile FILE` / `shift FILE POS:N[,...]... [--keep-pads] [--watch A,..]` | The handoff's pad sweep (D279), lock-free and with no tree edit (main tree or worktree alike): the unit (co.cpp / sclient.cpp) is preprocessed verify's way once, rewritten so that compiling the text gives every symbol the real file's c1xx key (`faithful()`: #line dropped, one declaration where each file is first entered), and each pad value is written into the pad enum of that text; batches of 8 compile in one cl on a leased VM and are matched like verify's single file (`verify.credit`). Prints per pad the windows where auxpad.py's / sendpad.py's watch set plus the file's `pad-held.json` pairs are all exact, whether the current value is in one, and the value to set (sendpad.py's rule: the longest window's lower middle); `both` runs the two pads at once on two VMs. The real file is compiled once at the current value and compared (FAITHFUL MISMATCH: do not trust the windows). Sets to `.work/log/auxpad-sets.json` / `sendpad-sets.json` (`--sets-dir`); log `.work/log/keyshift-sweep.log`. `set`: auxpad.py set N / sendpad.py's writers (`--set` on sweep: only a pad outside every window). `profile`: keys at every include boundary (`.work/keyshift/<stem>/profile.tsv`); `shift`: N keys inserted at boundary POS (0 the start, E the end; pads blanked unless `--keep-pads`). From builder PAD's ppx / keyprofile / shiftx (run 2026-11-30); tests `test_keyshift.py`. |
| `sendpad.py [--range LO..HI] [--pool K] [--lock-wait S] [--agent NAME] [--watch-from REV] [--dry]` / `--includes [PATH ...]` | The SEND_SYMBOL_PAD sweep (workflow.md 3.4): compile sclient.cpp alone through verify's path (`importer.compile_and_match`) with each pad value of aux_roots_send.h (default 0..63, one pool VM, the importer lock per variant), print the window where every sclient.cpp address of the pad-sensitive set is exact, and leave the pad at the middle of it (`--dry`: report only). Log `.work/log/sendpad.log`. `--includes`: the headers sclient.cpp includes, transitively within app/ (with PATHs: which of them are in it). `wt.py bring-over --sendpad` runs it when the verify loses sclient.cpp pairs and the diff touches such a header, commits the pad (the header, D227; auxroots.py's copy went with its generator, R1) and verifies once more. The watch set is the sclient.cpp addresses HEAD's ledger holds; when HEAD is a `wt.py rebase` record commit, the onto commit's (that record has dropped what the rebase lost, D228); `--watch-from REV` names the ledger, and bring-over passes its target when the landing carries such a commit Every value's exact address set goes to `.work/log/sendpad-sets.json` (`--sets PATH`), the input of `tools/re/matchaudit.py pad` (D240). |
| `residue.py run --pool K [--lib app[,L]] [--shifts 0-63] [--twins 0] [--match-jobs 8]` / `report` / `write [--dry-run]` | D1's key-residue measurement (workflow.md 3.4, D279 as revised): compile whole libraries at each of the 64 c1xx key shifts (a force-included header of n enumerators, `/FI`; n = (shift - 2) % 64, shift 0 = n 62 is the plain build) on K pool VMs, byte-match each build verify's way here (up to 8 matches at once, while the VMs compile the next shifts), lock-free and resumable (results per shift in `.work/residue/<commit>/<lib>/`; a killed run continues). `report`: twin check (n and n + 64 identical), shift 0 against the commit's ledger, the functions whose code changes with the shift and each pair's exact shifts (`windows.tsv`). `write`: docs/data/pad-held.json from it (every pair exact at some shifts and not at all, with its `exact_shifts` and the measuring commit; prints what it keeps, drops and adds). Run by the coordinator at the handoff with no builder running: app on 7 VMs with `--match-jobs 10` ~35-45 min (one shift: compile ~100 s, match ~180 s alone, ~260 s with four at once; a match takes ~470 MB). |
| `build.py [--pool K] [--lib X]... [--out DIR] [--allow-dirty] [--listings] [--root DIR]` | Build each library of the tree into DIR/<lib>/<lib>.lib (L1); refuses a dirty library unless `--allow-dirty`; never assembles. `--listings`: also a /FAs listing (`.asm`, assembly with source lines) next to each object in DIR/<lib>/obj, objects unchanged (A4's `.work/ps/build_listings.py`; `behaudit.py args` reads them next to the objects). Every build.py command refuses a cwd outside the script's own tree (rootguard.py). A library's build, the system symbols and a link hold the VM's lock (`vc6.vm_lock`, TL3) for their whole VM-side work: the folders `build_<lib>`, `build_sdk`, `link_<name>`, their tars and the exact link's `subst E:` are one per VM |
| `build.py --incremental [--no-unresolved]` / `incbuild.py` (module) | The incremental build (workstation mode only, also `ENB_VC6_INCREMENTAL=1`): the changed and new sources compiled into a copy of DIR/<lib>/obj (a `/YX` chunk whole: its objects depend on the files before them), removed sources' objects dropped, then lib, members.txt, symbols.txt, summary.json and the tar as a full build; the full build when the stamp `DIR/<lib>/incremental.json` is missing, a setting (each flag group's command, the batch setup, VC6's environment, listings, the tool sources build.py / vc6.py / vc6config.py / libdefs.py / incbuild.py) or a source's command changed, any header input (a header-extension or extensionless file under the include folders, the repository root among them, VC98's INCLUDE folders; a .c/.cpp something #includes) was added, removed or changed, or the object folder is not the stamp's. Nothing changed: DIR/<lib>/ left untouched. Content hashes (mtime and size reuse the stamp's). cl.log is rebuilt from per-source blocks: a code-generation warning cl prints after its batch's last file name can move to another file in `warnings_per_file` (totals equal). `--no-unresolved` skips the unresolved report (~3 s). Tests `test_incbuild.py` (HV2, 2026-12-09) |
| `lensweep.py build\|variants\|score\|link --lens 4-70 [--lib X]... [--root DIR] [--vars V,..] [--mix DIR]` | The install-root length sweep (EV1, 2026-12-09; workstation only): `build` builds each library per length class with `ENB_VC6_EXP_ROOT_LEN` into ROOT/<VARS>_L<n> (default `C:\EnBDevelopment\_vc6\lensweep`, outside git; a failed build, cl's C1001, rerun); `variants` lists the objects whose bytes differ between classes (one character per class) and the classes; `score` scores each class's function layout order in those objects against retail's addresses (pairs whose order varies, both inside the object's own retail span: agree / disagree / undecided per object and class, the objects no class explains); `link` swaps each class's library into a full build MIX, links client-exact, runs imagediff --exact and counts same-bucket thunk pairs in retail's order |
| `imageloop.py [--lib app]... [--out DIR] [--anchors FILE] [--tag T] [--no-build] [--full] [--stage1 DIR]` | One step of the image-layout loop on the workstation: `build.py --incremental --no-unresolved --allow-dirty`, `build.py link --program client-exact`, `imagediff.py --exact --ours ...` into `.work/imageloop/<T>`; prints seconds per step, raw and masked equal bytes, per section our VA / vsize against the client's and equal bytes (changes against the previous run of the tag), and with `--anchors` (lines `ADDRESS NAME` with NAME a link-map name, exact or the one containing it, or `ADDRESS "string"`) a met / MISSED line each from the new map and image. Logs `.work/log/imageloop-<T>-*.log` `--stage1 DIR`: the link in two stages (`build.py link --stage1`) |
| `build.py unresolved [--out DIR] [--report FILE]` | External symbols no library defines, by library and cause |
| `build.py link [--program vidtest\|client\|client-exact] [--pool K] [--out DIR] [--no-deploy] [--tag T --link-flag=-opt ...] [--stage1 DIR]` | Compile `programs/<name>` (and `stubs/` for the test programs) and link against the libraries (L2); the test programs of `tools/harness` use this step. `--program client` is the one client build, `build/programs/client/client.exe` with `client.map`: every library, no stand-in, no stubs.lib, no generated-stand-in pass (an unresolved symbol fails the link); every client test runs it (`tools/harness/clientrun.py`, `e2e.py`). `--no-deploy`: nothing copied out of DIR. `--tag T` with `--link-flag=-opt` (repeatable, added after ours; write `-` for `/` in Git Bash): a trial link into `programs/<name>-T/` that leaves the one client build alone (`tools/re/imagediff.py --ours`); `--objs LIST` (with `--tag`) puts the object files LIST names (one per line, relative to `--out`, e.g. `app/obj/x.obj`) on the link line in that order before the libraries, so an incremental link pads and thunks them (binary.md §5.1). `--program client-exact` (D286; only by name, a plain `link` leaves it out) is the exact build: the same libraries linked as retail's link was, every app, wlib and wnet object and wwlib's rawfile.obj on the line in retail's order (retail's layout puts all their functions in the padded app region; the other Westwood libraries from their .lib files) (`exact_order`: each object by the median of its own ledger addresses), `/debug /incremental:yes /fixed:no`, retail's PDB path (E: a subst in the VM), retail's library order, VC98's DDRAW.LIB, the Miles import library naming mss32.dll in the long format (LIB /CONVERT in the VM, brought back as `build/mss32/exact/mss32.lib`) and retail's resources (`build/res/client.res`, `rsrc.py extract` once): `build/programs/client-exact/client-exact.exe`, `imagediff.py --exact` `--stage1 DIR` (client-exact only; D313, [binary.md](../../docs/binary.md) §5.15): retail's two links, a full incremental link with the 2004-02-05 forms of the objects the 2004-03-17 update recompiled (every object of the exact order that DIR/<lib>/obj/ holds in another form, the COFF time stamp aside; e.g. a build of the branch build/2004-02-05), then ours over its .ilk; writes stage1.map and link1.log beside the program |
| `dsp.py generate` / `list` / `clean` | Write the VC6 workspace `app\main\main.dsw`: one .dsp per library (the EA libraries, one per app folder), `main` (the exe: the IDE's build of the one client build, `build.py link --program client`), from libdefs.py's and build.py's tables; and the exact workspace `app\main\exact\main.dsw` (D286): the EA libraries' projects and a `main` listing every object's source in retail's object order with `client-exact`'s link line (its inputs `build/res/client.res` and `build/mss32/exact/mss32.lib` come from a `build.py link --program client-exact`); generated, git-ignored, never edited (D248; docs/build-your-own.md) |
| `msdev.py make [--project P] [--rebuild] [--pool K] [--out DIR]` / `fetch-objs --out DIR` | Build the workspace in a VM with `msdev main.dsw /MAKE`, opened through the client's path (E:\build\beta\G); `--project main` (the default) is the client, its client.exe and client.map fetched into DIR/main/ (build_client.py copies them from there). Logs and exes to DIR (build/msdev); `fetch-objs` copies every project's objects in build.py's layout |
| `callcount.py targets` / `build --pool K [--out DIR]` / `report DIR... [--all]` | The call-count build (a debug build, never for matching; 2026-12-05): `targets` lists the not-exact functions (progress.py's NOT EXACT entries and pad-held functions not exact today) and the files to count (`.work/callcount/`; a header's function through every file that includes it); `build` removes DIR (default build/callcount) and builds everything fresh, mss32 / authlogin / every library, with `ENB_CALLCOUNT` (build.py: the listed files get `/Gh`; the client link adds `callcount/penter.cpp`, a lock-free `_penter` counting return addresses, written every second to `callcount-<pid>.tsv` beside the exe through CreateFileW: d3d8shot logs CreateFileA, which kept e2e's `wait-quiet proxy` from ever passing); `report` sums the dumps and names them with DIR's client.map, a target defined in the objects but absent from the map marked not linked (`.work/callcount/overrides.tsv`: decorated names for drifted source names). Run: `e2e.py run --exe DIR/programs/client/client.exe --instance X --keep`. Only out-of-line copies count (an inlined call is no call) |
| `objcmp.py A_DIR B_DIR [--libs X,Y] [--strict]` | Compare two builds' objects by section bytes and relocations by target name (the symbol table's source path and `$L` / `$T` numbers aside); COMDAT order separately. The IDE build against build.py's |
| `../Build-Client.ps1 [-AcceptDownloads] [-VMName N] [-NoStandin] [-Rebuild]` | The newcomer's one command, PowerShell only on the host: New-BuildVM.ps1 -NoBase when there is no VM, the SDKs (asked, downloaded from GitHub's archives at their commits, hash-checked), Python in the VM, the tree copied in, `build_client.py --local` run there, build/client copied back |
| `../build_client.py --local` / `[--pool K]` | The build itself: the SDKs' hashes, mkmss32 / mkauthlogin, msdev.py for main and the stand-in build, into build/client. `--local` inside a VM (vc6.py's local mode, `ENB_VC6_LOCAL=1`: commands in place, no SSH); without it against pool VMs. Downloads nothing |
| `linkgate.py check [--tree DIR] [--pool K] [--lib X ...] [--write-baseline]` | Pipeline-plan §4 item 6b, ~2-5 min: in DIR, `build.py build --lib app` (plus X), the client linked (`build.py link --program client --no-deploy`), `clienttest.py build` and `udpreplay.py build` (D244); refuses on LNK2005 / LNK1169, a compile error, no exe, any unresolved symbol or stand-in object (`stubs/`) in the client (no baseline: the client links whole), or a test program's unresolved symbol not in `link_baseline.json` (what their gen_stubs cannot write; `--write-baseline` rewrites it from the run, never with the client). `wt.py bring-over` runs it in its scratch worktree. **Without `--lib X` it rebuilds app.lib only and links every other library as it lies in DIR's `build/`: in a worktree those are the copies `wt.py new` took from the main tree's `build/` when the worktree was made (older than the worktree's sources once a library changes there), so a library change is linked only when named with `--lib` (IM5, run 2026-11-25)** |
| `rootguard.py` (module) | D112(4): `check(__file__, a.root)` refuses (naming both) when the cwd's git tree (nearest `.git`: a worktree under .work/ is its own) is not the tree holding the script; `--root DIR` replaces the cwd test and must name that tree. Used by build.py, appfile.py draft/match, udpreplay.py, clienttest.py |
| `mkmss32.py def` / `lib [--out DIR]` | Make `mss32.def` from the game's Mss32.dll exports, then the import library `mss32.lib` (D51) |
| `mkauthlogin.py [--out DIR]` | Make `DIR/authlogin/authlogin.lib`, the import library of EA.Com's login component, from `authlogin.def` with VC6's `lib /def` (D90 9a; `build.py link` adds it when present) |
| `mss32.def`, `authlogin.def`, `checked/enb_checked.h` | Export lists (Mss32.dll's generated, authlogin.dll's two names by hand); the forced header of the checked build (`ENB_CHECKED=1`) |
| `layout.py CLASS HEADER [-I dir]...` | A class's member offsets as VC6 lays them out |
| `sdk_patch.py` | Derive `radtools\include_enb` (the Miles headers as E&B's build had them) beside the SDK |
| `runtime_match.sh` | Byte-match the VC6 runtime libraries and D3DX (`docs/data/bytematch-*`) |
| `bytematch_all.sh [--pool K] [WORKDIR]` | Compile all libraries from each EA copy (R, G, Z) and byte-match them (~4 min). Reference only since the freeze (D211): no tool reads its output |

## Verifying the libraries (verify.py, the ledger)

Since the freeze (D211, 2026-11-07) the EA-derived libraries are plain source: a change is a direct
edit of the file plus an entry in its end-of-file `// EnB:` block (docs/conventions.md, "E&B changes
to an EA-derived file"; docs/workflow.md §2), then `verify.py` and `pairs_cmp.py`. importer.py was
split (docs/pipeline-plan.md §3.3):

| Module | Holds |
|---|---|
| `libdefs.py` | The libraries (`LIB_DIR`, `LIB_TREE`, `APP_LIBS`), EA's copies (`COPY_ROOT`), compile flags (`LIB_FLAGS`, `FILE_FLAGS`, `flags_of`), include paths (`tree_includes`, `late_sync`), `dest()`, `lib_of`, `NOT_LINKED` |
| `ledger.py` | The ledger `docs/data/imports/`: `load(src)` (the tree, a shard directory, a snapshot file or a git revision; imports.json's dict with the counts computed), `save`, `load_state` / `save_state`, `RECONSTRUCTED` (computed from the shards' descriptions); commands `export`, `describe`, `split`, `compare` |
| `verify.py` | Compile and byte-match the libraries, record the pairs in the ledger; `compile_and_match` |
| `report.py` | Write docs/imports.md from the ledger |
| `vc6lock.py` | The importer lock (global or tree scope, below), the agent and its scratch folder `WORK`, `pool_lease`; `status` prints the global lock's holder and queue and every held or queued-for tree lock |
| `lockq.py` | The first-come lock core (D238): tickets, hand-over on release, status, `tree_lock(root)`; used by vc6lock.py and wt.py |
| `importer.py` | Transition shim: `import importer` resolves every old attribute in the modules above; `importer.py verify\|report` forwards with a deprecation line |

**The ledger** (`docs/data/imports/`, one JSON shard per source file, so two landings conflict only
when they touch the same file):

* `<lib>/<key>.json`: one source file's block (`name`, `copy`, `in_tree`, `ambiguous`, `tiebreak`,
  `shared`, `shared_callers`, `short_known`, `expected`, `best`, `merged`, `headers_from`), key = the
  file's base name in lower case; plus `description` for a file written from the client (`RECONSTRUCTED`).
* `<lib>/headers/<name>.json`: one header row, `{"copy": origin}` (+ `description`); `<name>` keeps its
  case and the app's subdirectories (`app/headers/client/ui_mesh.h.json`). A shard with only a
  description is a `RECONSTRUCTED` entry without a header row.
* `<lib>/library.json`: `base`, `totals` (each copy's plan-time count), `compile_errors`.
* The counts (`in_tree_total`, `ambiguous_total`) are not stored: `ledger.load` computes them.
* JSON sorted, indent 1 (one array element per line), LF, final newline.

```
python tools/vc6/verify.py --lib X [--lib Y] --pool K [--holder-pid P]   compile the tree's library and byte-match it on K leased VMs (release afterwards; D166: a function found at several byte-identical client addresses is credited to the address whose every caller is exact in the same file and is the one our callers reach, `objmatch.py caller_tiebreak`; the pair is in `in_tree` and in the file's `tiebreak` list, and leaves `ambiguous`)
python tools/vc6/report.py                                              write docs/imports.md
python tools/vc6/ledger.py export [SRC | --rev SHA] [-o FILE]           the single-file snapshot (a baseline: .work/imports.<sha>.json)
python tools/vc6/ledger.py describe LIB NAME TEXT                       a reconstructed file's description (docs/workflow.md §2.1)
```

**Per-agent scratch (D112).** `verify.py --agent NAME` (or `ENB_AGENT=NAME`; `tryv2.py --agent NAME VARIANTS.py` the same) puts the compile output under `.work/NAME/tmp/enb_import/` instead of the shared `%TEMP%\enb_import`, names the importer lock's owner, and prefixes tryv2's tags (`tryv2-NAME-base`), so concurrent builders stop overwriting each other's objects. With no agent, a run from inside a git worktree other than the main tree takes the worktree's directory name; otherwise the scratch is `%TEMP%\enb_import` and the lock owner USERNAME@host, as before. vc6.py's per-host sync cache stays shared (keyed by host IP; its entries are tree-relative paths, so trees never mix) and is written atomically; a sync or compile holds its VM (`vc6.vm_lock`, below).

`verify.py` and `report.py` take `--lock-wait S` (the importer lock, docs/workflow.md §1): the seconds to
wait before giving up, as before. **Two scopes (TL2, 2026-11-30; the audit: `.work/run-2026-11-30/tl2/lock-audit.md`).**
A run in a linked worktree (`wt.py new`, and bring-over's `NAME.bo`) on its own VMs (`--pool K`, an exported
`ENB_VC6_HOSTS` / `ENB_VC6_HOST`, or `ENB_VC6_LOCAL`), or one that needs no VM (report.py), takes only its tree's lock
`<tree>/.work/treelock/importer.lock` (same queue code): it writes nothing outside that tree and its leased VMs, so it
waits only for another run in the same tree. The main tree, a run on `vc6_hosts.json`'s shared VMs, and
`ENB_LOCK_SCOPE=global` take the global lock below; so does `wt.py`'s landing step (only the compare-and-swap and the
write into the target's checkout), which also takes the tree lock of a linked worktree holding the target. The tree is
the one the running tools belong to (their REPO), not the current directory. **The VM lock**: `vc6.sync` and
`compile_sources` hold an OS byte-range lock on `%TEMP%\enb_vc6_vmlocks\<ip>.lock` (freed when the process dies;
`ENB_VM_LOCK_WAIT`, 3600 s), so two processes never share a VM's `sync.tar`, alias junction or sync cache at once (a
leased VM never waits). **app split**: `verify.py --pool K` compiles app in K chunks on the K VMs at once (the same
objects), then the other libraries share the VMs; each library frees its VMs before its match; a `timing:` line.
**Match jobs (TL3, 2026-11-30)**: objmatch's first phase (every function's pattern search) runs in worker processes (`python objmatch.py --search-worker`, the client image, flags and `known` sent by pickle), `verify.py --match-jobs N` (default `$ENB_MATCH_JOBS`, else min(8, logical cores / 2); 1: in-process); the libraries matching at once share the N slots, and fewer than 50 objects match in-process. The tie rounds stay in the verify process, with break_tie's verdicts cached (reused while every `known` entry they read is unchanged) and initialiser_targets' maps built once: the ledger, called.json and imports.md are the same as a serial run's (`tools/re/test_objmatch_jobs.py`; a full app verify, git diff empty). Measured (TL3, an app verify on the same tree): match 213 s before (one process, ~790 MB) against 113 s at `--match-jobs 1` and 54-62 s at 8 (wall 128 s on 2 VMs, 161 s on 1; peak ~1.0 GB for the ~10 s the 8 workers live, ~115 MB each, then ~525 MB); two app verifies at once on one VM each: 158 / 165 s (TL2's: 366 / 370 s); a full verify on 2 VMs: 152 s (TL2's: 374 s). Other importers of `verify.credit` (residue.py, sendpad.py, trybatch.py) match in-process unless `ENB_MATCH_JOBS` is set.
**First come, first served (D238, `lockq.py`).** The global lock is still the file
`.work/locks/importer.lock` (worktrees reach it through their `.work/locks` junction); a waiter also writes a
ticket `.work/locks/importer.lock.queue/<time_ns>-<pid>.json` and touches it while waiting, and only the
queue's head takes a free lock. A ticket whose process is gone (or untouched for 120 s) is deleted by whoever
reads the queue, and a timeout removes its own, so the queue cannot deadlock. A releasing holder with waiters
queued hands the lock to the head (the file is replaced by one naming the head, never removed), so a pre-D238
process, which knows only the file and polls it every 2 s, cannot slip in between; when a pre-D238 holder
releases (it removes the file) the head, polling every 0.25 s, usually wins: mutual exclusion always holds,
first come is exact among new-code waiters and best effort toward old ones. wt.py's landing lock uses the
same queue. `python tools/vc6/importer.py lock-status` (or `vc6lock.py status`): the holder and the queue in
order (pre-D238 waiters have no ticket and are not listed). The import
commands (plan, assemble, add, replay, refine) were deleted at the freeze (323f258d).

The pad sweeps (`sendpad.py`, `auxpad.py sweep`) take the lock per value by default, so under the first-come
queue a sweep waits one round of every queued verify between two values. `--hold` takes it once, at the first
value, and keeps it to the end of the sweep (given back on every exit, an exception or Ctrl-C included; the
pool lease is released as before). `sendpad.py --first-window` tries the current pad first, then outward
(cur, cur+1, cur-1, ...), and stops once a run of 2 or more full values (P-L18-4; 3 before) has both neighbours known; the pad goes
to its middle (the full sweep's pick whenever that nearest run is the longest; with no such run it tries every
value). `wt.py bring-over`'s retune passes `--hold --first-window` when the scratch tree's sendpad.py has them.
`--lockfree` (both; PAD, 2026-11-19b) takes no lock at all: the same `compile_and_match` per value (verify's compile
path and crediting) on the sweep's own leased VM, refused outside a git worktree. Measured on run/2026-11-19b
044f20953: auxpad 0..63 in ~4 min (window 42, as verify), sendpad 0..63 in 568 s (22..28, 50..56, as SI's locked
sweep), with no other builder's verify waiting. Never run a second tool that edits the same worktree's headers
in place meanwhile (the sweep compiles whatever the tree holds).

| Script | Does |
|---|---|
| `verify_pr.py PR [--pool K] [--approved] [--no-post] [--keep] [--lib X]` | Verify a pull request before it reaches master (docs/github-plan.md 4.5.5): GitHub's test merge `pull/PR/merge` in a detached worktree `.work/wt/prPR.vf`, the libraries it touches (wt.py's libs_touched) verified on the pool, pairs against master's record and the PR's own, `// NOT EXACT` markers before and after; posts the commit status `vc6-verify` and one PR comment (.work/verify/prPR.json). Refuses a PR that changes anything but C/C++ sources, docs and docs/data until `--approved` (the maintainer has read it) |
| `verify_watch.py once [--dry]` / `launch [--ref R]` / `land PR [--dry]` / `automerge on\|off` / `install [--minutes N]` / `uninstall` / `status` | The polling service (docs/github-plan.md 4.5.5): runs verify_pr.py on each ready PR to master whose head or master is new, and lands contributors' PRs (one commit with the verified record, through a `verified/prN` landing PR it merges when `checks` pass): by itself when automerge is on and the PR is eligible, or on a maintainer's `/land SHA`. The scheduled task "EnB verify watch" runs `launch`: master's own `once` from `.work/wt/verifier`. A gated PR waits at `vc6-verify: pending` for `/verify-approved SHA`; `/hold` stops a landing. Log `.work/verify/watch.log` |
| `pairs_cmp.py A B` | Compare the sets of `(lib, file, address)` pairs of two ledgers (each a shard directory such as `docs/data/imports`, a snapshot file from `ledger.py export`, or a git revision) and print `gained`, `lost`, `lost outright` (addresses no file holds afterwards; D66(v) needs it empty) and `moves` (lost pairs whose address another file holds): the fix loop keeps a change only if nothing is lost. Tie-break pairs (D166, a file's `tiebreak` list) are shown apart (`gained tie-break`, `lost tie-break`); one lost with its file's other lost pairs is `lost tie-break with its caller (D66 vii, not a loss)` and not in `lost`; a lost pair docs/data/pad-held.json lists is `pad-held` (D279: residue-sensitive by measurement, not a loss), and the line before it names that list's measuring commit, with a `WARNING` when more than 20 commits (`ENB_PAD_HELD_STALE`) changed the measured sources since or the commit is not an ancestor of HEAD (never a failure) |
| `tryvariants.py LIB FILE VARIANTS.py` | Compile text-edit variants of one file; report the client functions each gains or loses. FILE relative to the library's folder, a subfolder included (`app client/ui_friends.cpp`); compiled verify's way (`compile_objects`) |
| `tryv2.py VARIANTS.py` | Variants whose edits span several files (a header and its .cpp, two app files, app subdirectories): `V = {name: [(relpath, old, new)]}`, `COMPILE`, optional `WATCH` addresses, optional `EXTRA_INC` (extra include/sync directories, default `libs/sgistl`); gains/losses per variant, tree files restored. Prefer it for app code |
| `flagsweep.py FILE SYMBOL ADDR [--source COPY] [--jobs N]` | Compiles FILE (or an untracked COPY of a library file) with every `/O1 /O2` x `/Ob0 /Ob1 /Ob2` x `/G3 /G4 /G5 /G6 /GB` in place of the library's switches (30 compiles, ~1 min on one VM) and ranks exact / `explain.py` class / masked residue: rules switches out in one run. So far no switch has ever fixed a near miss (workflow.md §3.1) |
| `trydiff.py LIB FILE VARIANTS.py NAME` | Compile one variant and keep its object for `tools/re/objdiff.py`; FILE as tryvariants.py's (one shared lookup, `tryvariants.tree_file`), compiled the same way, so an app file in `client/` finds its `..\shared` includes |
| `zhall.py LIB DONOR [FILE...]` | For each function whose donor copy (Z, G, R) differs, splice it in, compile the file, print gains and losses; restores the file after each try. A single-file result: confirm a gain with a full library verify; a winner is kept by editing the file and adding its `// EnB:` entry |

Variant files (`VARIANTS.py`) live in `.work/`; write them
with a file tool, not a shell heredoc (escapes get mangled).

## Quirks

* **`bytematch_all.sh` writes to `%TEMP%\enb_bytematch` unless given a directory** (the usual one
  is `.work/bm2`). Its output is reference only since D211.

* **The importer lock and child processes.** A script holding the lock that runs `verify.py`,
  `tryvariants.py` or `trydiff.py` as a child deadlocks until `--lock-wait`: run
  children from an unlocked parent or call in-process. `tools/vc6/zhall.py` holds the
  lock for its whole run (~15 min for ww3d2); read-only `objdiff.py` on verify objects still works.
  Killing it mid-run leaves a spliced tree file and the lock: `git status`, restore, delete the
  lock (`importer.py lock-status` shows it). A transient `PermissionError` on tree writes can do the same: retry, then `git status`.

* **Type libraries.** vc6.py syncs only `SOURCE_EXT` (`.tlh`/`.tli` added; D21 done). `#import` writes absolute `c:\enbdevelopment\_vc6\obj_*\` paths into the `.tlh`: strip them before committing. Generate from E&B's `BrowserEngine.dll`, not EA's (same GUIDs, extra methods).

* **Linking: LIBCPMT, not LIBCP.** With `/MT` the C++ library is `LIBCPMT.LIB`; `LIBCP.LIB` is the
  single-threaded one and lacks `std::_Lockit::_Lockit()`. The VMs have only VC98's libraries:
  `tools/vc6/build.py` copies the DX8 SDK libs over. Its unresolved list covers only what the
  libraries reference among themselves; a program's own code adds more, and LIB members are
  pulled only on demand.

* **Stubs and vtables.** A stub constructor makes the stub file emit that class's vtable, so every
  virtual then needs a stub too; check by linking every object, not only the .lib members.
  `build.py`'s default `--report` overwrites `.work/milestones/l1/unresolved.txt`.

* **mss32.lib.** VC6's `lib /def` drops the leading underscore of stdcall names; `tools/vc6/mkmss32.py` links a dummy DLL and keeps its import library (D51, done).

* **build.py builds committed files only.** A new uncommitted .cpp shows up as unresolved symbols. Without
  `--report`, `build.py` overwrites `.work/milestones/l1/unresolved.txt`.

* **Checked builds.** WWASSERT / WWDEBUG_* are compiled out in the release libraries as in the
  client; `ENB_CHECKED=1 build.py --out build/chk` compiles them in. A checked build changes some
  mangled names (`private=public`): build every library the same way. A full build also compiles
  another builder's uncommitted libdefs.py entries.

* **CI runs the tool tests on Linux.** A test that reaches a Windows-only call fails there though it
  passes here (`wt.py new` furnishes junctions with `cmd /c mklink`, so tests calling it stub
  `wt.furnish`, as tools/test_wt_git.py's Stacked test does): stub any `cmd`, `mklink` or VM call.
