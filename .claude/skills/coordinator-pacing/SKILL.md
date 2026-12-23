---
name: coordinator-pacing
description: Pace an unattended coordinator run of parallel builders by API usage and host memory. Use at the start of a coordinator session, at every heartbeat, at every builder report, and when draining to a handoff; also when the user asks about usage, quota, memory or "how many builders".
---

# Coordinator pacing

The two real limits on parallel builders are the account's usage windows (a five-hour session window and a
weekly window, both with reset times) and the host's memory (each pool VM takes about 1.1 GB once running,
2 GB at startup). Unspent quota is not a problem to solve (D333); the user wants a session to end cleanly,
with the handoff written, before a cap. This skill makes both measurable in one command and turns the numbers
into a launch allowance. Everything else about a run (briefs, disjoint files, shared records, the plan log) is in
`docs/builders.md` and `docs/workflow.md`.

The script: `.claude/skills/coordinator-pacing/scripts/pacing.py` (reads the local Claude Code login token
from `~/.claude/.credentials.json` for the usage figures; needs the pool, `tools/vc6/pool.py`, and
`tools/vc6/pairs_cmp.py`).

**When to use this at all** (D333, 2026-12-21): only for an unattended run of several builders. One or two investigations
and a contributor's pull requests need no pacing, heartbeat or allowance.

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
3. Create an hourly heartbeat cron whose prompt tells you to run the heartbeat command, log any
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
- **Usage:** the coordinator costs about 0.6 % of the week per hour by itself and each builder about 0.1 %
  more (measured on Opus; Sonnet costs less; `--coordinator-rate`,
  `--weekly-rate`); the session window is taken as eight times those (`--session-ratio`: assumed, not measured).
  With a previous heartbeat line in the plan, both parts are scaled to the burn observed since. Launch only while
  the projection at the handoff stays under the cap (92 %). Never launch under 5 % of the week. Seven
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
- **Every brief of a parallel run says `--pool 1`, and none sets `ENB_VC6_LOCAL=1`** (tools/vc6/README.md, "When to use it"):
  verify, the exact image (`build.py build` + `build.py link --program client-exact`) and the lander's `wt.py bring-over` all
  run on VMs. The workstation takes one compile job at a time for everybody; keep it for the coordinator's own quick loop.
  One VM per running builder plus one for the lander, as the heartbeat's memory allowance permits. A tool log full of
  "in use by another process ... waiting" means the run is on the wrong side: move the builders to the pool.
- Give every brief a hard stop time and a report time, both earlier than the handoff by the time you need to
  log the result and file its traps (about 15 minutes per report).
- Model by item (D333): the table in docs/builders.md §4. A short, bounded item (one trial, one batch, three functions) is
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
- Then: `python tools/vc6/pool.py stop-idle --minutes 0`, `python tools/tests/testbench.py clientrun.py clean --all` (client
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

## When you need more

- A landing or a run branch refuses something: `grep` `references/landing.md`.
- Builders through the Antigravity CLI: `references/agy.md`.

## Session caps

If the model's usage credits run out (HTTP 429 "out of usage credits"), the builders and the coordinator stop
together although the weekly meter reads far from its cap (64 % at the cut): the meter does not show the credit
balance. Check the credits before a night run; no heartbeat runs while the session is cut off, so a drain and a
handoff set by the clock are missed.

If the session window caps mid-run, the builders stop where they are with their leases intact; nothing is lost.
At the reset, check HEAD's health, then resume each one from its transcript (SendMessage) with a new stop time.
Plan the run so this does not happen: the projection above exists for that.
