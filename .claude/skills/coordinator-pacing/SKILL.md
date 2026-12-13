---
name: coordinator-pacing
description: Pace an unattended coordinator run of parallel builders by API usage and host memory. Use at the start of a coordinator session, at every heartbeat, at every builder report, and when draining to a handoff; also when the user asks about usage, quota, memory or "how many builders".
---

# Coordinator pacing

The two real limits on parallel builders are the account's usage windows (a five-hour session window and a
weekly window, both with reset times) and the host's memory (each pool VM takes about 1.1 GB once running,
2 GB at startup). The user wants the quota spent, not left over at a reset, and wants a session to end cleanly,
with the handoff written, before a cap. This skill makes both measurable in one command and turns the numbers
into a launch allowance. Everything else about a run (briefs, disjoint files, shared records, the plan log) is in
`docs/builders.md` and `docs/workflow.md`.

The script: `.claude/skills/coordinator-pacing/scripts/pacing.py` (reads the local Claude Code login token
from `~/.claude/.credentials.json` for the usage figures; needs the pool, `tools/vc6/pool.py`, and
`tools/vc6/pairs_cmp.py`).

## At the start of a run

0. **The run branch and its draft PR** (D148, docs/github-plan.md 4.5.3): `python tools/run_branch.py start`
   makes `run/<date>` from origin/master (or brings an existing one up to it; an empty `Start run <date>` commit
   when it has none, `--co-author` for its trailer), pushes it, opens the run's PR as a draft at once (the claims'
   home) and writes the baseline below. Then `python tools/claims.py list`: assign builders only functions no live
   claim holds (contributors' claims included).
1. Record the run's baseline: `run_branch.py start` writes `.work/imports.<sha>.json` from origin/master (master is
   verified by construction). Every heartbeat compares HEAD against it, so a loss anywhere in the run shows up.
2. Open the plan (`.work/run-<date>/plan.md`) with a Log section; every heartbeat, launch, result and user
   instruction gets one dated line there. It is the handoff's source.
3. Create a heartbeat cron (40 minutes has worked) whose prompt tells you to run the heartbeat command, log any
   builder report not yet logged, and launch only within the allowance. Delete it when the run ends.
4. Ask the user (or read the plan) for the hard limits of the run: the time the handoff must be written, whether
   to spend the quota before a reset, and whether launches may run into the next window.

## At every heartbeat and every builder report

```
python .claude/skills/coordinator-pacing/scripts/pacing.py heartbeat --plan .work/run-<date>/plan.md \
    --builders <N running now> --baseline .work/imports.<sha>.json --handoff HH:MM \
    [--accept 0x47F300,0x7F0EC0]
```

`--accept` names addresses whose loss the user already accepted under D66 (the two land copies above, since
2026-10-27), so they do not block launches; the decided losses in HEAD's `docs/data/accepted-corrections.json`
(`moved_to` null: D175, and D240's entries) are skipped without it. Any other loss sets the allowance to 0.

It prints and logs: both usage windows with reset times; host free memory, the pool's running and leased VMs;
whether HEAD's ledger (docs/data/imports) parses and which addresses are lost outright against the baseline (pairs that
reappear under another file are rename moves, D95(c), not losses); the burn rate observed since the previous
heartbeat line (per builder, per hour), or the defaults when there is none; the projection at the handoff time
with the builders running now; and the allowance: how many more builders may start.

The rules behind the allowance (defaults in the script, all overridable):

- **Memory:** one more builder per 2 GB free above a 3 GB floor. A stopped clone starts on lease and takes its
  startup memory, so count it before it exists.
- **Usage:** the coordinator costs about 0.6 % of the week per hour by itself and each Opus builder about 0.1 %
  more (Sonnet about a fifth of that, Haiku a twentieth; the fit measured below; `--coordinator-rate`,
  `--weekly-rate`); the session window is taken as eight times those (`--session-ratio`: assumed, not measured).
  With a previous heartbeat line in the plan, both parts are scaled to the burn observed since. Launch only while
  the projection at the handoff stays under the cap (92 %). Never launch under 5 % of the week. Seven Opus
  builders burned about 1 % of the session window per minute at their heaviest. An "allowance 0" from usage now
  means the coordinator's own hours to the handoff do not fit: shorten the run, do not override it.
- **Health:** no launch while HEAD's ledger does not parse or an address is lost outright. Fix first
  (usually a builder's commit script: see workflow.md §3.8).
- **Harness check (D182):** at a heartbeat after any landed commit that rebuilds a file clienttest or udpreplay links
  (app code under app/, wlib / wnet, their stubs), run them at HEAD on a quiet copy: a worktree at HEAD (`python
  tools/vc6/wt.py new hc`, `build.py build --lib app --allow-dirty` there, copy build/art/MSS32.DLL) or the main tree when no
  builder has uncommitted app edits; then `clienttest.py build` + `run` (102 checks, exit 0, trace equal to expected.txt) and
  `udpreplay.py build`, `run alex3`, `handshake` (54/54). Log the result; a failure is a health item: give it to one bounded
  builder (Sonnet: tests/ stand-ins only, never app code) before the next launches. Always once more before the handoff.

Observed on 2026-10-27: seven builders at a time on a seven-VM pool left 3 to 4 GB free on the host.
Usage, measured 2026-11-08 over every Claude-builder run's heartbeat lines 2026-10-30..11-08b (`scripts/burnrate.py`,
agy / API runs left out): 106 h, 223 builder-hours, 104 % of the week, so **0.47 % per builder-hour with the
coordinator included** (runs 0.34-0.63 %). A fit splitting the two gives the coordinator ~0.6 %/h and each builder
~0.1 %/h, loosely (whole-percent readings, coordinator and builders always overlap): extra builders cost less than
the all-in rate. The single 2026-10-27 run's 1.3-2.5 % was the old default and overstated it about fourfold.
Rerun `python .claude/skills/coordinator-pacing/scripts/burnrate.py` from the repo root to refresh the figure.
Measured on the night of 2026-11-10: Fable builders cost about 2.5-3 % of the week per million builder tokens with the
coordinator in (4 % -> 15 % in 3.3 h with two to six running), five times the assumed 1.2 + 0.3 per builder; Opus builders
on known-pattern files moved the meter about 1 point an hour with two to four running.

## Launching

- **Claim the builder's functions first:** `python tools/run_branch.py claim UNIT --builder <id> --model <m>`
  (`--split` for a file over 30 not-yet-exact functions: one claim per 30). It adds a line `claim: UNIT (ID, MODEL)`
  to the run PR's claims block, granted at once: no issue, no email. A claim that is not granted means someone else
  (a contributor's issue, another run, this run's other builder) holds part of it: give the builder another item.
  Put the granted ranges in the brief and tell the builder they are claimed (it checks only outside them); a
  builder that finds its work leading into a claimed range stops and reports.
- **The GitHub API budget** (the maintainer's 5,000 calls an hour; a 19-builder run hit the limit on 2026-10-31):
  `claims.py`/`run_branch.py` stop below 500 remaining calls and print the reset time. If they do, launch nothing
  that needs a claim until then, and do not retry in a loop. `claims.py list`/`check` answer from a 5-minute cache.
- Give every brief a hard stop time and a report time, both earlier than the handoff by the time you need to
  log the result and file its traps (about 15 minutes per report).
- Model by item (D72 as revised by D96): the table in docs/builders.md §4. A short, bounded item (one trial, one batch, three functions) is
  worth 30 to 60 minutes; a file is worth 2 to 2.5 hours.
- Log the launch: time, builder id, item, stop time, how many builders are now running.
- Push only at a heartbeat that found builders' work brought into the run branch since the last push: `python
  tools/run_branch.py push` (the pre-push check takes about 2.5 minutes). Contributors see the work before master
  does; the run's claims live while its PR is open, pushed or not, and the hosted checks skip the draft.
- Landing (D223): give a finished branch to the `lander` subagent (Agent tool, `subagent_type: lander`; Sonnet)
  with the worktree names in order, the target `run/<date>` and the addresses whose loss the user accepted,
  rather than running `wt.py bring-over` yourself; several finished at once go to one lander as one batch, and
  only one lander runs at a time. It returns one line per branch; a refusal names who acts next (resume that
  builder with the line).
- Checks and filing (D226): the harness check below and a client run or replay go to the `checker` subagent
  (`subagent_type: checker`; Sonnet) with the commit or worktree, which checks, and for the client the input, the
  seconds and the question; it returns one line per program, and a failure is still your health item. At a
  drain, the builders' traps and leftovers go to the `doc-filer` subagent (`subagent_type:
  doc-filer`; Sonnet) with the reports and the run branch; it returns their calls and proposals to you, and
  the log entry, the decisions and progress.md §3 stay yours.
- When a report arrives: log the result line (pairs before and after, what is parked, the builder's calls), file
  the levers and traps in workflow.md §3, **decide its proposals** (below), then run the heartbeat command again
  (the report changes the builder count and the memory).
- **Proposals are yours to decide (D246), not to relay.** For each one: if client.exe's evidence, the verify or a
  measurement settles it (a name, a retype, a layout, a placement, a file split, a D66 / D240 loss, a crediting
  rule, a harness or tool change), decide it: carry it out or queue it as a §4 item, or reject it, and write one
  line in the plan log's `Calls` list (id, the call, the evidence) for the log entry; a call that makes a rule
  also gets a §2 row with `coordinator (D246)`. Evidence on both sides: pick one, mark it provisional, list it.
  A builder's "needs ratifying" or "for the user" does not make it the user's. Only these go to progress.md §3:
  an input from outside the app tree (an SDK, a DLL, data, a VM, credits, a model), safety (D69), `master`, a
  change to CLAUDE.md's hard rules, a branch the loss valve stopped. A question about the client the user might
  simply know goes in the handoff's report, and the work goes on without the answer.
- **Parking (D246 (f)):** a function not exact after two builder rounds goes to §4's parked item with its
  attempts.csv rows and is not relaunched until new evidence or a new lever turns up.
- Filing a trap (D223; the 2026-11-10 rewrite cut §3 from 332 KB to 196 KB, most of it repeats filed per run):
  `grep -n` its key terms in workflow.md first. Already said: file nothing, or add the one missing fact to that
  bullet. A VC6 form goes under its `explain.py` class in §3.1.2 (a table row or a bullet under 900 characters,
  which `variants.py` cuts at); a one-file note under that file's `####` heading in §3.9; a landing, push, claim or
  pacing trap in this skill, not in workflow.md. §3.0, §3.1.1 and §3.3.1 are every builder's startup reading: add
  there only what a builder must know before its first edit. Write the rule, how to recognise the case and at most
  one example: no run date, builder id, commit hash or pair count, and never a bullet titled after a run. A trap a
  tool now refuses is one line naming the tool; a trap whose cause was fixed is deleted.
- In the same pass, prune progress.md §4 (Next steps): delete each item the report completes, and cut a part-done
  item down to what is left (its remaining addresses / functions). Never annotate an item as done ("made exact
  tonight", "done in run X"): what landed belongs in the plan log and the handoff's log entry, not in §4. Add the
  report's new leads to §4 only as open work, each filed under its numbered category (near misses in "Parked
  leftovers", interim placements in "Provisional placements", tool items in "Tools", the rest in "Work items" under its
  file), never as a dated or per-run bullet ("Leads of <run>", "Near misses of <date>"). No builder edits progress.md during a run, so this is safe at any time.

## Draining to a handoff

- Decide the last launch from the projection: once the budget to the handoff is spoken for, say in the log
  that the window is closed, and keep it closed unless the user reopens it.
- While the last builders run, draft the progress.md entry and the §4 refresh as scripts in `.work/coord/`
  (the Write tool, never a heredoc) with slots for the last results; run them after the final report.
- The D294 re-measure (`residue.py run --pool 7`) is a long job: start it detached (PowerShell Start-Process), never
  `run_in_background`, and stop idle VMs first. Started in the background with seven VMs and 5.6 GB free it was killed
  by the memory reaper and its `importer-<pid>` leases stayed (release them by hand once the pid is gone).
  A detached `Start-Process` needs `-RedirectStandardInput` on an empty file (with stdout / stderr redirected): with
  stdin left open, Windows OpenSSH never exits after the VM's command finishes and the job hangs with the pool idle
  (the log stops; the VMs show no compile). Recognise it by an idle host and a log with no new line for 10+ minutes.
  It stops itself when HEAD moves ("the tree moved off the measured commit"): commit nothing and land nothing until it
  ends (about 32 minutes on seven VMs), then `residue.py write` and commit pad-held.json.
- A pad sweep is good only for the co.cpp / sclient.cpp source it measured: a later landing that edits co.cpp can move
  co's window (57..59 became 2..4 after one function's rework). Sweep after the last landing that touches either file,
  or sweep again after it.
- **Measure the handoff figures alone on the host:** a main-tree build that runs beside another host compile (a
  checker's) can hit a VC6 internal compiler error (C1001) that build.py still counts as "0 failed" (the object is
  simply missing): the link then refuses unresolved symbols of a sound head. grep the build's cl*.log for C1001,
  rebuild alone and measure again.
- Also at the drain, on a fresh build of the final head (the checker's worktree): `python tools/re/budgetdev.py scan`
  then `nearmiss` (the register, committed), and `python tools/re/unwind.py audit --named --by-lib` (the unwind-map
  differences per library: log the count; a new difference is a §4 item).
- After a landing that renamed classes or methods, and once more at the drain: `python tools/re/thunknames/sigpass.py run`
  (the signature pass on current names: wrong access, const, parameter types and calling conventions show as slots
  that land only in a changed form). Its proven and probable rows are one Sonnet applier's item (read the code first,
  D290); a row the verify or the code contradicts is refused and listed, never forced.
- Then: `python tools/vc6/pool.py stop-idle --minutes 0`, `python tools/harness/clientrun.py clean --all` (client
  instances; a running client's is kept), `git status` clean except `.claude/settings.json`,
  HEAD's ledger parses, `python tools/vc6/wt.py list --unlanded` is empty, or each one is named in the log with
  why (the heartbeat's `unlanded` line counts them; `wt.py remove` refuses such a branch without `--force`), delete
  the heartbeat cron, log the end with the final usage figures.
- Claims: `python tools/run_branch.py release <builder id>` (or `release UNIT`) for each claim whose builder
  brought nothing in; the others end when the run's PR merges. An old issue claim: `release N` (it drops the
  `Claims #N` line too). At handoff `run_branch.py ready --summary FILE
  --co-author 'NAME <EMAIL>'` (the handoff skill; first `python tools/re/names.py` and `tools/re/notexact.py`, and commit
  what they change: the PR check 'Generated documents are up to date' fails on any line shift a builder left unregenerated) regenerates and commits the README's progress card
  (tools/progress.py), takes the PR out of draft; the verify service verifies it and the maintainer merges it.
- Cleanup, once no builder is running (at handoff, and again at the next run's start, after the previous PR merged):
  `python tools/run_branch.py cleanup` deletes the local branches and worktrees whose every commit is already in
  origin/master (merged, or landed by wt.py's test: same author time, author and subject, or the same patch), keeps and lists the ones with commits of their own (say in the log
  which, and why they are kept), fast-forwards local master and lists remote branches other than master and the
  current run's (GitHub deletes a merged PR's branch; a leftover one is deleted with the user's say-so). Never
  while a builder works: a fresh builder worktree with no commits yet looks merged.
- If the user says to spend the quota before a reset, keep launching bounded items up to the allowance and
  let them run into the next window; the handoff then gets an addendum after the last report. If the user says
  nothing new starts, close the window at once and log it.

## Landing and run-branch traps

Landing and bring-over (the lander does the landing; these are what you see around it):
- **Preflight before the lock:** `wt.py bring-over NAMES --target run/<date> --preflight-only` (seconds, no lock, no VM; bring-over runs it first anyway) refuses naming, conflicts, merges, dirty trees, record losses and stand-ins with one line per branch naming who acts; have builders run it before reporting, `--skip-naming NAME` for a branch you waived.
- **A batch can lose a function no builder lost alone** (one new declaration in a widely included header flips
  it): the landing's verify is the check that matters. D202: bring-over refuses an address lost outright; D66
  moves and shared holders land, printed, and still need the maintainer's `/accept-d66`.
- **A checker leases its VM from the pool** like a builder (`pool.py lease`, release after): one that takes the shared
  default VM without a lease runs on a builder's leased VM (vm_lock serialises it; the builder's measurement stalls).
  Check at the drain that no VM was used outside its lease.
- **Run tools from a builder's own worktree, never the main tree:** a `budgetdev.py scan` / `measure` from the main tree
  writes `docs/data/budget-devices.*` and dirties it, and the next landing refuses at the fast-forward. Discard the
  generated files (`git checkout --`), tell the builder, regenerate at the drain.
- **A landing refused at preflight for a conflict in `budgetdev.py`'s EVIDENCE table** (a branch's rows against landed
  rows): send it back to rebase `--onto` the head and keep both sides' rows; the lander does not resolve it.
- **D240 losses are the coordinator's call, not the user's:** when a builder reports a client-evidenced form with
  losses it could not regain (its D240 rows: address, file, form, evidence), check that the evidence is client.exe's
  own (a string, RTTI, a symbol, bytes; not EA's later code), then commit one `accepted-corrections.json` entry per
  address (`"decision": "D240"`, `moved_to` null, the note naming form and evidence) on the run branch, and only then
  hand the branch to the lander with those addresses as accepted. Name them in the log entry. A loss without such
  evidence is yours inside D246's valve: the landing gains more pairs than it loses, at most 5 such addresses in
  the landing and 40 open in accepted-corrections.json (`"decision": "D246"`), and one regain round was tried;
  then the same entry-first steps, with the note saying what was gained for it. Past the valve leave the branch
  unlanded, list it in progress.md §3 and go on with the run. An entry is deleted when its address is regained (the match audit's queue, §4).
- **If you run `wt.py bring-over` yourself, run it in the background**, never in a foreground call (a 600 s
  timeout moved one to the background, and stopping that task left its python, the importer lock and lease
  `importer-<pid>` running). Wait on the log's `landed:` line or `tasklist //FI "PID eq N"` (Git Bash can't see
  Windows processes); a wait loop on the verify log hangs if the batch stops at a conflict. `--dry` still runs the full verify.
- **During a landing:** a second bring-over refuses cleanly ("run moved while landing ... nothing landed, rerun");
  a run-branch commit made meanwhile is replayed under it when it touches none of the landing's paths and no
  generated file, otherwise rerun. Read a landing's exit before removing its worktree: the branch survives, the
  worktree's drafts do not.
- **Landing from the main tree instead:** a D66(i) COMDAT move (P-CS1-2), a D119 ambiguity move (not
  re-verified: no D119 handling found in wt.py) and a landing blocked by another builder's uncommitted hunk in
  names-review.md or library-matching.md go through commit_mine from the main tree with the worktree-verified
  shards (after a D119 move master's `in_tree_total` is one high until the next verify).
- **docs/imports.md on HEAD can be stale:** `report.py` regenerates ~100 unrelated lines; builders leave it out,
  you regenerate it.
- **The pads are tuned once, at the handoff (D279):** pairs_cmp prints the nine pairs of `docs/data/pad-held.json` as
  `pad-held`, never lost; no landing retunes (`wt.py bring-over --sendpad` is off), no builder sweeps, no
  accepted-corrections entry during the run. When draining, with no builder running: `tools/vc6/keyshift.py sweep
  both --pool 2` (both pads at once, lock-free and with no tree edit, so from the main tree too; it prints per pad the
  windows where every watched and pad-held address of co.cpp / sclient.cpp is exact, whether the current value is in
  one, and the value to set; FAITHFUL MISMATCH means its text disagreed with the real compile: fall back to
  `auxpad.py sweep --lockfree` / `sendpad.py --lockfree` in a worktree), then `keyshift.py set co|send N` only for a
  pad outside every window, one verify, commit. Before the sweep, re-measure the list (D294): `tools/vc6/residue.py run
  --pool 7 --match-jobs 10`, `report`, `write` (35-45 min; the pool must be quiet: no builder, no verify service
  run; it aborts if HEAD moves, so commit nothing meanwhile), then drop each accepted-corrections entry the list
  now holds. The pad bullets below predate D279 and apply only
  to that one sweep or to a landing run with `--sendpad`.
- **A branch that commits its own SEND_SYMBOL_PAD cannot land once that value does not hold on the run head:** the
  landing's retune leaves tools/re/auxroots.py dirty and wt.py's regen_and_commit refuses ("regenerating changed other
  files as well"). Repair: `wt.py rebase ID`, commit in the branch the pad that holds on the run head, land. Briefs
  should forbid committing a pad, or say this.
- **A pad-only loss in a branch's committed ledger record is refused at the record check, whether or not the target
  moved:** bring-over reads the committed record before any retune (the fast-forward path, target still at the base,
  and a moved target alike), so a branch whose header change needs a new pad is refused "lost outright" and a pad
  commit alone does not fix it (the record still says lost). Remedy: `wt.py rebase ID`, then if the three pad
  addresses are still lost `tools/vc6/sendpad.py --watch-from run/<date>` (the target branch, or the last commit
  before the loss; not HEAD: after the rebase HEAD is the rebase record, which already recorded the loss, and a sweep
  watching it, like a plain sweep, picks a wrong value), then verify and commit the shards. Or land a
  pad-neutral branch first. Every later branch leaves the pad uncommitted and the landing retunes it.
- **A link check refused for "D2022 cannot open ...stubs.rsp", "Failed to open ...sync.tar" or a burst of unresolved
  symbols the branches do not touch is a VM sync flake:** the identical batch rerun once has passed each time. Tell the
  lander to retry once before treating such a refusal as real.
- **A landing that adds a definition to a library (wwlib/_mono.cpp) needs that library rebuilt in the main tree before the next landing's link check:** the check copies the main tree's built libraries, and a stale one refuses the next branch for an unresolved symbol it does not touch (`build.py build --lib wwlib` at the run head).
- **Bring-over retunes only the send pad:** an aux-pad loss (aux_roots' padded constructors) needs a builder's `auxpad.py sweep` before the landing.
- **A builder may file a send-pad address (0x758210, 0x702240, 0x74D990) as a D240 loss:** those are the pad, retuned at the landing, never `accepted-corrections.json` entries: say so in the brief.
- **A verify that reports "0 client functions" is a tool failure, never a loss:** a bring-over that then reports
  thousands lost outright compared against an empty app. The cause was app's `cl` command line passing Windows'
  32767-character limit (664 sources); `tools/vc6/vc6.py` now uses a response file over 8000 characters.
- **The importer lock is per worktree for builders, global only for the main tree and landings (TL2, 2026-11-30):**
  a verify, report.py or sweep in a linked worktree on its own lease (`--pool K`) takes only its tree's lock, so
  builders' verifies and bring-over's own verify (in `NAME.bo`) run side by side; the global lock (D238's first-come
  queue, `importer.py lock-status` lists both kinds) is taken by main-tree runs, runs without a lease and wt.py's
  landing step (seconds). Measured: an `app` verify alone 333 s (compile 105 s on one VM + match 227 s on the host),
  two at once 366-370 s each (+10 %), `--pool 2` 271 s (compile split, 56 s). The host's match (one core per verify,
  ~0.8 GB) and the pool cap are the limits now, not the lock. A worktree made before TL2 landed keeps the old code
  (global lock for everything, safe) until rebased: tell builders started earlier to `wt.py rebase`. Builders must
  pass `--pool` (an unleased verify takes the global lock and shares VMs). Briefs still point at the lock-free loops
  (workflow.md §3.4) and one verify per commit.
- **A landing's pad sweep holds the lock for the whole sweep** (`sendpad.py` / `auxpad.py --hold`, and
  `--first-window` for the send pad: the current pad first, then outward). Without `--hold` a sweep re-queued per
  value behind a round of builders (the landing had to be stopped). It saves no per-value sets
  JSON, so the match audit's class 1 needs a full sweep now and then. **Builders run no pad sweeps** (briefs say so):
  a loss of only the three send pad addresses (0x758210, 0x702240, 0x74D990) is the pad, and the landing's retune
  confirms it. The lone-file sweep and the full verify can disagree for a branch (the audio branch: a window found,
  the verify after it still lost a pad address): the landing refuses that branch.
- **A local fast-forward `git push . A:B` runs the pre-push check (2026-11-27):** use `git update-ref` with the old value, or `git branch -f` when B is not checked out.
- **Run `linkgate.py check --tree .` (it needs a path) after any rebase of a header-changing branch** (the rebase's verify builds app
  only). A rename in one branch breaks files landed meanwhile that call the old names: it shows as "N lost outright"
  after the rebase; grep the rebased tree for the old names. A rebase stopped at a conflict keeps its start-time base;
  generated-file conflicts stay UU until `--continue`; a rebase whose verify hit compile errors leaves the generated
  files unregenerated.
- **symbols_named.json conflicts and wrong `replaces` are wt.py's (no hand merge, no merge_named.py / check_replaces.py):**
  rebase and bring-over merge its rows by address (`tools/re/namedrows.py`) and run `symbols.py --apply-named`; they
  refuse only a row both sides renamed differently (listed: the later branch's builder picks one), and the preflight
  refuses rows whose `replaces` is not what symbols.json holds (`namedrows.py check --since <base>` names them).
- **After every landing that changes the client's behaviour run the end-to-end smoke set** (the checker: clienttest,
  udpreplay, `e2e.py run`); client checks build `--lib binkmovie` first. The link gate shows that the one client
  build links whole (no unresolved symbol, no stand-in object); only the e2e run shows what it does.
- **A branch that rebuilds a function clienttest stands in for must drop what names it:** a generated or hand
  stand-in that clienttest's trace prints (`gen Class::Function` lines in tests/clienttest/expected.txt): the lines go
  in the same branch, else only clienttest's trace compare fails (the landing's link and stand-in checks pass). The
  client itself has no stand-in (one client build, `build.py link --program client`): a branch that renames or drops
  a function another app file still calls fails the client's link (an unresolved symbol, refused by linkgate). Briefs
  say: grep expected.txt for the retired names before reporting.
- **e2e on a client linked without `build.py build --lib binkmovie` fails every scenario at `_login:11`** (wait-event
  VERSION_RESPONSE not seen): without the movie library the client connects at once, before the scenario's
  movie-skip step starts its wait. A worktree's own stale build/binkmovie lib does the same (a generated stand-in for
  BINKMovie::Play in the stand-in builds; the one client build's link fails on it instead). Build binkmovie first for every e2e or client run, in that tree (Tools item: e2e.py should refuse or
  warn when the linked client has no movie library).
- **Stacked builders (`--base wt/P`) pay a rebase with its own verify** after P lands, and conflict when another landed
  branch touched the same file (a shared header's users): prefer landing P first when the lock is free.
- **`wt.py rebase` of a worktree stacked on a branch that was itself rebased before it landed refuses for good** (the parent's commits differ from the landed ones): make a fresh worktree on the run head and re-apply the stacked commits by script. (Without the refusal it replays the parent's dropped commits: stack only for measuring.)
- **A `wt.py rebase` record goes stale when another branch lands after it** (the next bring-over refuses the branch
  for the newly landed functions, "lost outright"): rebase immediately before the landing, and only a branch that
  needs it (a conflict, a landed parent); bring-over cherry-picks unrebased branches itself. Read the whole rebase
  log, not its last line: `grep WARNING` shows "the branch loses N address(es) outright", which names a real
  interaction with landed code and would refuse the whole batch that branch is in. bring-over has no accept flag: a
  user-accepted address must be an entry in `docs/data/accepted-corrections.json` on the target first. An entry
  the builder committed in its own branch does not count: cherry-pick that commit onto the target, `wt.py rebase`
  (the duplicate drops), then land.
- **The naming check refuses retyped lines:** a retype across many files touches lines carrying old untagged
  declarations, and bring-over refuses them all. Brief such builders to run `declcensus.py --changed <run head>`
  before reporting.
- **Parallel items on one tree need fence lists** (each item's files, written once; a re-derive script that
  rewrites the item lists shifts the sets). Two items sharing a file conflict at landing: the later one rebases and
  takes the landed side.
- **After `wt.py rebase`, HEAD's ledger is the record commit that already recorded sclient.cpp's loss,** so sendpad.py's
  watch set misses the lost addresses and its printed window is wrong: read the per-value table in
  `.work/log/sendpad.log` for the values where 0x758210, 0x702240 and 0x74D990 are all exact, and set the middle of that window.
  The watch set also misses a pad address that moved files in the branch (0x702240 went from aux_roots to sclient): `--first-window`
  or the middle of a window then picks a value that loses it. Read `.work/log/sendpad-sets.json` (every value's whole exact set) for the window where all three are exact.
- **A checker's logs vanish with its worktree:** tell it to keep its check logs in the main tree's `.work/log`, not under the worktree it removes.
- **A checker that removes its worktree while e2e still runs kills the client exe:** the scenario then fails 'client exited' and the rest report 'client.exe missing'. Say in the brief: remove the worktree only after e2e's count line and live.py's lock release.
- **A stale `%TEMP%\enb_vc6_synccache_<ip>.json` left by an older worktree of the same name fails every compile of the new one:** delete the file (workflow.md §3.5).
- **A worktree with uncommitted generated files (names-review.md, imports.md) makes the lander refuse at step 1:**
  discard them (`git checkout -- FILE`); the landing regenerates them.
- **A check in a reused worktree name or a shared build dir can link another builder's objects** (a clienttest link failure and e2e crashes that the baseline did not show): use a fresh worktree name and a private lease, and compare against the baseline before calling a regression.
- **A finished subagent (lander, checker) can keep re-sending its report:** stop it; the landing is intact. But a lander
  you queued more branches on by SendMessage is still landing them: `TaskStop` kills its bring-over mid-verify (nothing
  lands, an `importer-<pid>` lease stays, a `batch-*.bo` worktree is left). Check `.work/log/land-*.log` for a running
  verify before stopping one; give a new batch to a new lander instead of queuing it on a finished one. A lander that
  hands back while its rebase still waits on the lock cannot report again (each later handback is refused, and a
  SendMessage asking for one only loops): read the landing log's `landed:` line yourself and stop it then. Briefs say
  "report once, when landed; wait without reporting".
- **A builder that stops a verify still waiting for the lock leaves its `importer-<pid>` lease** recorded under the
  coordinator's pid (its own release is refused unattended): check the pid is gone, release it from the coordinator.
  Briefs say "never stop a verify that waits for the lock".
- **One live server, several builders:** live e2e runs (`--live`) share one Net-7 server and one character, so they
  run one at a time under a host lock (`.work/coord/live.py ID --wait M -- CMD`). It has no queue: with six or more
  builders a waiter lost the lock for 10-20 minutes at a time, and a 45-minute wait gave up. Briefs say: batch the
  scenarios into one `e2e.py run A B C` per lock hold, retail and ours from one script under one hold.
- **Tell a lander which refusals to retry:** "retry once" makes it re-run a real link refusal (a compile error in a
  branch's file) as a flake, holding the lock for a verify that fails the same way. Name the flake signs (stubs.rsp,
  sync.tar, unresolved symbols the branches do not touch) and say "any other refusal: skip that branch, go on". A
  refused batch lands nothing: re-batch the branches the error does not name.
- **Several branches whose committed records show the send pad lost** (each verified against an older head): one lander,
  one at a time, each `wt.py rebase` first; often only the first needs the `sendpad.py --watch-from run/<date>` sweep,
  and the later rebases show no pad warning once its pad landed.
- **A worktree dirty only by line endings** (the Write tool's CRLF against `eol=lf`, an empty `git diff`) makes the
  lander refuse at step 1: `git checkout --` those files in the worktree (the commit holds the content), relaunch.
- **A safety-classifier outage** ("no verdict", transient) blocks every shell call for the coordinator and every builder
  at once, and ten in a row end an agent's run without a report. Briefs say "hand back before 5 such failures". After
  it: read `.work/log/land-<ID>.log` for a `landed:` line, `importer.py lock-status`, and `pool.py list` for
  `importer-<pid>` leases whose pid is gone (`pool.py release --agent importer-<pid>`), commit or discard a builder's
  verified but uncommitted edit by its pairs_cmp, then resume the cut-off builders by SendMessage.
- **Landing capacity:** since TL2 a landing holds the global lock only for its compare-and-swap; its verify, report
  and any pad sweep run in the `.bo` worktree under that tree's lock, in parallel with builders' verifies. Landings
  still go one after another (a target moved by a landing that touched generated files refuses the next: rerun); a
  batch with a pad sweep takes 25-40 minutes
  of VM and host time. Close the launch window when the queue of unlanded branches will fill the time to the drain.
- **Log the real clock:** take the time from `Get-Date` at each entry; times guessed between heartbeats drifted 25-35
  minutes.
- **Lander and builder subagents leave `tail -f LOG | grep` monitors and `until ...; do sleep; done` loops running
  after they finish,** which keeps a finished agent "waiting on its own background work" and re-notifying. Briefs say
  bounded waits and stop your loops; the coordinator kills leftovers by their log name.
- **Two branches editing one e2e scenario file conflict at the rebase:** the lander stops; the builder merges the
  steps by hand.
- **linkgate run while another build runs in the same worktree races on build/programs:** a false "REFUSED:
  clienttest: N unresolved". Run it alone.
- **A main-tree build/ can be days old:** rebuild every library at HEAD before linking the client there (a stale
  app.lib gave 60 unresolved symbols and a crash at world entry).
- **A lander that hands back while its rebase or verify still runs cannot report a second time** (the harness refuses
  it): read `.work/log/land-ID.log`'s `landed:` line.
- **After a host reboot:** the pool VMs are Off and start on lease; run `vc6.py discover`, resume cut-off builders from
  their transcripts with SendMessage, and read the landing logs for what completed before relaunching a lander.

Stacked branches and merges:
- **A builder on another's unlanded branch:** `wt.py new C --base wt/P`; land P first or `bring-over P C` in that
  order (`A..B` for a range). After P lands, `wt.py list` says "parent landed: rebase" and `wt.py rebase C`
  replays C's own commits (no hand `git rebase --onto`); when they conflict with what landed, make a net-diff
  commit on a fresh worktree. A branch with merge commits is refused: `wt.py rebase ID --onto run/<date>`
  (the merge is dropped); a worktree reset onto a new base needs its wt base file updated, or bring-over refuses
  'merge commits'.
- **Never resolve a C++ source conflict by keeping both sides** (it duplicated gd_slider's code); appended new
  functions on both sides is the one safe case. `symbols.py` needs `--objs` for every verify-* folder and a good
  symbols.json as input (it reads its own output); commit_mine's library totals: `--refresh-totals` at a quiet
  tree.

PRs and the verify service:
- **A failed vc6-verify: check where and how often it ran before blaming the PR.** Two verifies of one PR at once
  share `.work/wt/prN.vf`: the second drops the first's worktree mid-build and both fail (reported once; not
  rechecked against verify_watch.py). verify_pr.py refuses to run off origin/master: run it from
  `.work/wt/verifier`.
- **A stopped lander, a killed verify or a `TaskStop` on a sweep leaves `importer-<pid>` (or `appfile-<pid>`)
  leases:** check the pid, then release. **A lease named `importer-<pid>` with no holder pid may be live** (the hosted verify: verify_watch.py ->
  verify_pr.py -> verify): check the pid's command line (`tasklist`, `Get-CimInstance Win32_Process`) before
  releasing a lease you did not take.

- **Verify waits and lease refusals (2026-11-16):** verify / report give up after 600 s on the lock, and `verify.py --pool K`
  exits at once on a host-memory lease refusal ("4 GB must stay free"): briefs say `--lock-wait 6000` and a bounded
  lease-retry loop. A verify waiting for the lock rmtrees its verify-<lib> scratch when it starts: builders copy objects
  aside before offline analyses beside a queued verify. `verify.py --pool K` also waits for K free VMs at the pool cap (K = 3 waited about 25 minutes with the pool leased).
- **`TaskStop` on a background `sh` retry loop does not kill the loop** (a second verify ran): track PIDs and kill them.
- **A bring-over that fast-forwards skips the automatic pad retune.
- **Parallel builders on one tool file invent the same switch under one name** (three USE_CALL_TIES): give parallel tool
  builders disjoint rule names / phases in the briefs.

Claims and briefs:
- **`run_branch.py claim FILE` counts only functions its index thinks not exact** (a file came back "all exact"
  with four NOT EXACT functions): claim near misses by address range. It can hang minutes after a GitHub API rate
  limit ends; `claims.py check` shows the grant first. In PowerShell unquoted `0x...` arguments arrive as integers
  (`.work/coord/claim_many.ps1` normalises them).
- **Check a §4 item's addresses against the ledger and attempts.py before briefing it** (five items of one brief
  were all done or at LIMIT).
- **Queue rows go stale: an "open" or "new" row can name a file already in the tree and exact.** Claim the range
  first (`run_branch.py claim` says "nothing left to rebuild") and `ls` / `git log` the file; refresh the whole queue
  with `.work/coord/open_rows.py` (it counts not-exact functions per open row read-only) and mark the stale ones.
- **An object is often larger than its queue row** (its constructor or a PermStringInit static before the range,
  thunks or heap helpers after it): briefs say "confirm where the object starts and ends"; claim the extra range for
  the builder after the fact when `claims.py check` showed it free.
- **A branch that starts calling a real method can clash with a clienttest local stub of it** (LNK2005 at the
  landing's link check only; the verify and the builder's own checks pass): briefs for code that makes a stand-in's
  caller real say "grep tests/clienttest for local stubs of the classes you now link"; the fix is the builder's (tests/).
  The same clash comes from a data change that pulls a new app object into clienttest's link (a table moved into
  chat_defs.cpp): either the stand-in goes with expected.txt's lines, or the test gets its own copy of the data so the
  object stays out.
- **A branch that turns a function a harness stand-in defines into a template or a real link fails the link check in udpreplay / clienttest** (Add -> Add_Pointer): the stand-in goes in the same branch.

Stop times, launchers and POC checks:
- **Stop times carry the zone** (the clock fell back an hour at 02:00 PDT on 2026-11-01; next change 2027-03-14).
  Budget the importer lock's queue into them (agy's 75-minute timeout expired in it three times).
- **Claude Code's memory reaper kills `run_in_background` launchers:** start headless builders detached
  (PowerShell Start-Process). Burn-rate readings move in whole-percent steps: measure over an hour or more, not
  5-15 minutes.
- **`poc_check.sh NAME COMMIT LOG`:** LOG must be absolute (the script cds into .work/wt/NAME; leave it out for
  .work/poc-check-NAME.log); a leftover `wt/NAME` branch stops it at once (`wt.py remove NAME --delete-branch`);
  start it as a tracked background task (behind `&` it failed silently). With CHECK_HARNESS=1 it runs clienttest
  and udpreplay: lease first and set ENB_VC6_HOST(S). `.work/coord/pocfull.sh` is the coordinator's (instance
  coord). `clientrun.py clean --all` / `--older HOURS` unlinks instances' junctions into ClientPOC\Data (CLIENT_DATA_ROOT) and keeps
  an instance whose client.exe still runs. For character select in the 44 s input3-quit replay, shoot at ~290000
  frames, not 2400 (menus run ~7,000 Presents a second).
- **A checker in a fresh worktree builds wlib and wnet (and binkmovie) before clienttest:** otherwise 87 unresolved Wstring / TCPCon / CritSec externals look like a regression. A fresh
  worktree can also carry a stale `.work/vc6_hosts.json` (an old VM IP: every build times out over ssh): `vc6.py discover`
  in the main tree, then in the worktree.
- **Briefs for stuck-function builders say "dead reads: no cap (D272)"** and give attempts.py's latest score for each function as "check first": two builders read D272 as a six-read cap and parked early, and `parked_bytes.py` ranks by size, not by residue (a brief's 0.63 was stale).
- **A landing batch that stops on generated-file conflicts** (ghidra_symbols.py, symbols.json, symbols_named.json) lands its first branch alone and rebases the rest (target's side for the generated files, both sides' appended symbols_named.json rows kept); a branch that loses an exact function from the same night is refused, not landed, and a fixer bisects its header hunks.
- **Builder briefs say: run trybatch from inside the worktree and never wrap a verify in `timeout`** (workflow.md §3.4,
  §3.6); a builder that hands back "told to stop early" without a coordinator message is resumable by SendMessage.
- **bring-over refuses "the commits record other pairs than the verify gives"** when an order-only flip toggles (a D246 entry's address) or another branch's landing regained an address: rerun as a batch of one (`--batch-name ID`).
- **`wt.py remove NAME` leaves the `wt/NAME` branch behind** (add `--delete-branch`); `clientrun.py run` copies the
  exe it runs into C:\EnBDevelopment\ClientPOC\release (CLIENT_DATA_ROOT, outside git).
- **agy:** `--mode auto` is not available on the account (`--dangerously-skip-permissions` suffices); under Git
  Bash set `MSYS_NO_PATHCONV=1` (also for `agy -p /usage`); agy runs its commands in PowerShell whatever the brief
  says; the stream's `usage` is per turn: sum the lines for a running item. `tools/agy/launch.sh` wants `RUN_DIR`
  relative to the repo.
- **The preflight budget gate (2026-12-03, T1, C11, C62):** `wt.py bring-over` / `--preflight-only` runs `budgetdev.py check --since <base>` from the *target's* tree and refuses new or more dead reads (`--skip-budget UNIT` waives it). A branch that carries its own EVIDENCE row for client code (F4's 0x6CA0C0 Get_Length calls) is refused by the target's older table: land it with `--skip-budget UNIT` and name the row in the log. A `check --since` from a stale base counts others' devices: use the base commit. Run the preflight from the main tree: a worktree runs its own budgetdev.py, (the target's is the one that counts).
- **`wt.py rebase` after a landing by cherry-pick keeps a ledger-only copy plus a cancelling record commit (PH6):** read `git log run..wt/X` and squash before landing.
- **`run_branch.py release BUILDER` releases every claim the builder holds** (F3: all four, including the three it had worked and landed); `release UNIT` is the form for one claim.
- **Builders' `declcensus --changed run/<date>` counts others' landed lines once the run head moved** (D10 reported 52 untagged in 33 files, the head had 0): run it at the builder's base commit; at the drain check it on the run head.

## agy builders (D187)

Gemini 3.8 Flash (high) through the Antigravity CLI runs on the user's Google subscription, outside the Claude windows;
`tools/agy/README.md` has the steps. `pacing.py` cannot see agy's quota (no CLI or API figure), so:

- **Read the agy window yourself**, never ask: `python .work/coord/agyquota.py sample` (agy `/usage`; the Gemini group's
  5h and weekly buckets, shared by every Gemini model) at the start and every heartbeat. Calibrate with the streams:
  about 1-1.2 % of the 5-hour window per 100k `result.usage.total_tokens`; one 5h window is about a third of the agy week.
  **Gemini 4 Hydrogen (high)** (`gemini-4-hydrogen-high`, the user's model from 2026-11-14 on, replacing 3.8 Flash): an
  item of three small new files or five files' untried functions costs 0.2-2.3M tokens and 20-50 minutes; four starting
  at once took 14 points of the window in 11 minutes (start-up reads). Plan the launches so the window is spent by its
  reset, the last ones ending before it or running into the next window.
- **Detached launch** (the memory reaper kills `run_in_background` launchers): PowerShell `Start-Process` of Git Bash
  `bash.exe -lc` with the whole command as one quoted argument (`'"cd /c/... && RUN_DIR=... sh tools/agy/launch.sh ID
  MODEL 100m"'`): unquoted, the shell starts and does nothing. Read a finished builder's report with
  `.work/coord/agy_report.py RUN_DIR ID`. A stream's final `status: ERROR` with a complete report is not a failure.
- **agy's Claude / GPT bucket (Opus through agy) burns far faster than Gemini's:** two Opus builders took 44 points of
  its 5-hour window in 20 minutes and its whole week in about two windows. A builder cut off at the quota hands back
  without a report and can leave uncommitted rows or edits: read `git log run..wt/ID` and `git status` in its
  worktree, commit its attempts rows yourself, save an unverified source diff under the run folder and remove the
  worktree, release its claims.
- **A 429** (`RESOURCE_EXHAUSTED`, "Individual quota reached", with a reset time) in a stream stops agy launches until the
  reset. Quotas are per model: Flash only (Opus through agy ran out in one short item).
- **A hung shell background task holds an agy builder to its print timeout** (a grep left running kept one for over an hour; exit 3): its committed work survives, so read its branch and report before declaring the item lost; with the stream silent for hours and its commits already final, read `git log run..wt/ID` before waiting on the timeout, land the commits and stop its `agy.exe` (the process you started); briefs say to run long commands in the foreground with a timeout.
- **A monitor or wait loop that uses `pgrep` fires early on Windows** (Git Bash does not see Windows processes): lander and builder briefs say `tasklist`.
- **Memory and VMs** count as for any builder (3-4 at a time on this host); each works in its own `wt.py` worktree.
- **Each exit:** log `result.usage` (never the builder's own token figure), land with `wt.py bring-over ID --target
  run/<date>` (several finished at once: `wt.py bring-over A B C --target run/<date>`, one verify;
  both resolve and regenerate generated-file conflicts; another file's conflict: `wt.py rebase ID`, which stops on it
  for the builder), run the heartbeat; after client code lands, the client
  check is yours (`tools/agy/poc_check.sh`): agy builders' own client runs crash at startup and prove nothing.
- **Briefs** name every WinMain stand-in that opens a dialog (0x847D20, 0x846C90) and say it stays (D69).

## Session caps

If the model's usage credits run out (HTTP 429 "out of usage credits"), the builders and the coordinator stop
together although the weekly meter reads far from its cap (64 % at the cut): the meter does not show the credit
balance. Check the credits before a night run; no heartbeat runs while the session is cut off, so a drain and a
handoff set by the clock are missed.

If the session window caps mid-run, the builders stop where they are with their leases intact; nothing is lost.
At the reset, check HEAD's health, then resume each one from its transcript (SendMessage) with a new stop time.
Plan the run so this does not happen: the projection above exists for that.
